/*
	OmniaFramework - A collection of useful functionality
	Copyright (C) 2026  OmniaX-Dev

	This file is part of OmniaFramework.

	OmniaFramework is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, either version 3 of the License, or
	(at your option) any later version.

	OmniaFramework is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with OmniaFramework.  If not, see <https://www.gnu.org/licenses/>.
*/

#pragma once

#include <ostd/data/Types.hpp>
#include <ostd/string/String.hpp>
#include <deque>
#include <functional>
#include <memory>
#include <mutex>

// RtMidi's own type, kept out of this header (MidiInput.cpp includes <RtMidi.h>).
class RtMidiIn;

namespace osnd
{
	// A MIDI input device (an input port of the system), as MidiInput::getDevices() lists them.
	struct MidiDevice
	{
		// The index the system gives it right now: it changes when devices come and go.
		u32 index { 0 };
		// The name to show, and to save in a config file. On Linux the system's names carry the
		// ALSA client twice and its numbers, which change between boots ("Digital Piano:Digital
		// Piano MIDI 1 28:0"): this is the stable part ("Digital Piano MIDI 1"). Two devices
		// with the same stable name keep their full system names, so they can be told apart.
		String name;
		// The name exactly as the system (RtMidi) gives it.
		String systemName;
	};

	// One complete MIDI message: the status byte (never left out: no running status), then its
	// data bytes.
	struct MidiMessage
	{
		enum class Type
		{
			Unknown = 0x00,
			NoteOff = 0x80, NoteOn = 0x90, PolyPressure = 0xA0, ControlChange = 0xB0,
			ProgramChange = 0xC0, ChannelPressure = 0xD0, PitchBend = 0xE0, System = 0xF0
		};

		stdvec<u8> data;
		// Seconds since the previous message of this input (0 for the first one).
		f64 deltaTime { 0.0 };

		Type getType(void) const;
		inline u8 getStatus(void) const { return byte(0); }
		// 0-15 (meaningless for System messages).
		inline u8 getChannel(void) const { return byte(0) & 0x0F; }
		inline u8 getData1(void) const { return byte(1); }	// the note, the controller, ...
		inline u8 getData2(void) const { return byte(2); }	// the velocity, the value, ...
		// A NoteOn with velocity 0 is a note off (many keyboards send that).
		inline bool isNoteOn(void) const { return getType() == Type::NoteOn && getData2() > 0; }
		inline bool isNoteOff(void) const { return getType() == Type::NoteOff || (getType() == Type::NoteOn && getData2() == 0); }

		private:
			inline u8 byte(size_t index) const { return index < data.size() ? data[index] : 0; }
	};

	// Live MIDI input, through RtMidi (ALSA / JACK on Linux, CoreMIDI on macOS, WinMM on Windows):
	//
	//     for (const auto& device : osnd::MidiInput::getDevices())
	//         out.p(device.name).nl();
	//     osnd::MidiInput input;
	//     if (!input.open("Digital Piano MIDI 1"))
	//         out.p(input.getLastError()).nl();
	//     osnd::MidiMessage message;
	//     while (input.read(message)) { ... }		// e.g. once per frame
	//
	// The messages arrive on a thread of RtMidi's. Without a callback they wait in a queue for
	// read(); with one (setCallback()) they go to it instead, on that thread, as they arrive.
	class MidiInput
	{
		public:
			using Callback = std::function<void(const MidiMessage&)>;

		public:
			MidiInput(void);
			~MidiInput(void);
			MidiInput(const MidiInput&) = delete;
			MidiInput& operator=(const MidiInput&) = delete;

			// The input devices there are now. Empty when there are none, or the system has no MIDI
			// support (outError, if given, then says why).
			static stdvec<MidiDevice> getDevices(String* outError = nullptr);
			// The device a name means: its name or its systemName, then the systemName without the
			// ALSA numbers, then (ignoring the case) the only device whose name contains it. False
			// if there is none, or more than one.
			static bool findDevice(const String& name, MidiDevice& outDevice, String* outError = nullptr);

			// Opens a device (closing the one open before). False on failure: see getLastError().
			bool open(const String& name);
			bool open(const MidiDevice& device);
			void close(void);
			inline bool isOpen(void) const { return m_open; }
			// The open device (the last one opened, after close()).
			inline const MidiDevice& getDevice(void) const { return m_device; }
			inline const String& getLastError(void) const { return m_lastError; }

			// Which messages to leave out: by default all three (SysEx; timing clock and time code;
			// active sensing). Can be called at any time.
			void setIgnored(bool sysEx, bool timing, bool activeSensing);

			// nullptr: back to the queue. The callback runs on RtMidi's thread, and must not call
			// this object's open(), close() or setCallback().
			void setCallback(Callback callback);
			// The oldest message waiting. False if there is none.
			bool read(MidiMessage& outMessage);
			size_t getPendingCount(void) const;
			void clearPending(void);

			// Messages the queue keeps when nobody reads them (then the oldest ones are dropped).
			static constexpr size_t MaxPendingMessages = 4096;

		private:
			static void rtmidi_callback(double deltaTime, std::vector<unsigned char>* data, void* userData);
			bool fail(const String& error);

		private:
			std::unique_ptr<RtMidiIn> m_input;
			bool m_open { false };
			bool m_ignoreSysEx { true };
			bool m_ignoreTiming { true };
			bool m_ignoreSensing { true };
			MidiDevice m_device;
			String m_lastError;

			mutable std::mutex m_mutex;		// guards m_callback and m_pending
			Callback m_callback;
			std::deque<MidiMessage> m_pending;
	};
}

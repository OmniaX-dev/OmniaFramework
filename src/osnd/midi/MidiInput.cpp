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

#include "MidiInput.hpp"
#include <RtMidi.h>
#include <algorithm>
#include <cctype>
#include <string>

namespace osnd
{
	namespace
	{
		// RtMidi prints its warnings to stderr unless it has an error callback. The errors that
		// matter are thrown by the calls that fail, or reported by the result.
		void ignore_rtmidi_warnings(RtMidiError::Type, const std::string&, void*) {  }

		std::unique_ptr<RtMidiIn> create_input(void)
		{
			auto input = std::make_unique<RtMidiIn>();		// (throws RtMidiError)
			input->setErrorCallback(&ignore_rtmidi_warnings);
			return input;
		}

		std::string to_lower(std::string text)
		{
			std::transform(text.begin(), text.end(), text.begin(), [](unsigned char c) { return cast<char>(std::tolower(c)); });
			return text;
		}

		// "Client:Port 28:0" -> "Client:Port" (ALSA's numbers; other systems don't add them).
		std::string without_numbers(const std::string& name)
		{
			size_t i = name.size();
			auto l_digits = [&]() -> bool {
				const size_t end = i;
				while (i > 0 && std::isdigit(cast<unsigned char>(name[i - 1])))
					i--;
				return i != end;
			};
			if (!l_digits() || i == 0 || name[--i] != ':')
				return name;
			if (!l_digits() || i < 2 || name[--i] != ' ')
				return name;
			return name.substr(0, i);
		}

		// "Digital Piano:Digital Piano MIDI 1" -> "Digital Piano MIDI 1": the client's name once.
		std::string without_client(const std::string& name)
		{
			for (size_t colon = name.find(':'); colon != std::string::npos; colon = name.find(':', colon + 1))
			{
				const std::string client = name.substr(0, colon);
				if (!client.empty() && name.compare(colon + 1, client.size(), client) == 0)
					return name.substr(colon + 1);
			}
			return name;
		}

		stdvec<MidiDevice> list_devices(RtMidiIn& input)
		{
			stdvec<MidiDevice> devices;
			const u32 count = input.getPortCount();
			for (u32 i = 0; i < count; i++)
			{
				const std::string systemName = input.getPortName(i);
				if (systemName.empty())
					continue;	// (it went away meanwhile)
				devices.push_back({ i, without_client(without_numbers(systemName)), systemName });
			}
			stdvec<bool> duplicate(devices.size(), false);
			for (size_t i = 0; i < devices.size(); i++)
			{
				for (size_t j = 0; j < devices.size(); j++)
				{
					if (i != j && devices[i].name == devices[j].name)
						duplicate[i] = true;
				}
			}
			for (size_t i = 0; i < devices.size(); i++)
			{
				if (duplicate[i])
					devices[i].name = devices[i].systemName;
			}
			return devices;
		}
	}



	MidiMessage::Type MidiMessage::getType(void) const
	{
		const u8 status = getStatus();
		if (status < 0x80)
			return Type::Unknown;
		return cast<Type>(status & 0xF0);
	}



	MidiInput::MidiInput(void)
	{
	}

	MidiInput::~MidiInput(void)
	{
		close();
	}

	stdvec<MidiDevice> MidiInput::getDevices(String* outError)
	{
		try
		{
			return list_devices(*create_input());
		}
		catch (const RtMidiError& error)
		{
			if (outError != nullptr)
				*outError = error.getMessage();
		}
		return {};
	}

	bool MidiInput::findDevice(const String& name, MidiDevice& outDevice, String* outError)
	{
		auto l_error = [&](const String& error) -> bool {
			if (outError != nullptr)
				*outError = error;
			return false;
		};
		if (name.empty())
			return l_error("No MIDI device name given");
		String error = "";
		const auto devices = getDevices(&error);
		if (devices.empty())
			return l_error(error.empty() ? String("No MIDI input devices found") : error);

		for (const auto& device : devices)
		{
			if (device.name == name || device.systemName == name)
			{
				outDevice = device;
				return true;
			}
		}

		// Without the numbers (a full system name saved before they changed), then a part of it.
		const std::string wanted = without_numbers(name.cpp_str());
		const std::string wantedLower = to_lower(wanted);
		for (const bool partial : { false, true })
		{
			const MidiDevice* found = nullptr;
			u32 count = 0;
			for (const auto& device : devices)
			{
				const bool matches = partial
					? to_lower(device.systemName.cpp_str()).find(wantedLower) != std::string::npos
					: without_numbers(device.systemName.cpp_str()) == wanted || without_client(wanted) == device.name.cpp_str();
				if (!matches)
					continue;
				found = &device;
				count++;
			}
			if (count == 1)
			{
				outDevice = *found;
				return true;
			}
			if (count > 1)
				return l_error(String("More than one MIDI input device matches: ").add(name));
		}
		return l_error(String("MIDI input device not found: ").add(name));
	}

	bool MidiInput::open(const String& name)
	{
		close();
		MidiDevice device;
		String error = "";
		if (!findDevice(name, device, &error))
			return fail(error);
		return open(device);
	}

	bool MidiInput::open(const MidiDevice& device)
	{
		close();
		clearPending();
		try
		{
			m_input = create_input();
			// The index may have changed since the list was made: the name decides.
			const auto devices = list_devices(*m_input);
			const auto it = std::find_if(devices.begin(), devices.end(), [&](const MidiDevice& d) { return d.systemName == device.systemName; });
			if (it == devices.end())
			{
				m_input.reset();
				return fail(String("MIDI input device not found: ").add(device.name));
			}
			m_input->ignoreTypes(m_ignoreSysEx, m_ignoreTiming, m_ignoreSensing);
			m_input->setCallback(&MidiInput::rtmidi_callback, this);
			m_input->openPort(it->index, "OmniaFramework MIDI input");
			if (!m_input->isPortOpen())
			{
				m_input.reset();
				return fail(String("Unable to open the MIDI input device: ").add(device.name));
			}
			m_device = *it;
		}
		catch (const RtMidiError& error)
		{
			m_input.reset();
			return fail(error.getMessage());
		}
		m_lastError = "";
		m_open = true;
		return true;
	}

	void MidiInput::close(void)
	{
		// RtMidiIn's destructor stops its thread (so no callback runs after this).
		m_input.reset();
		m_open = false;
	}

	void MidiInput::setIgnored(bool sysEx, bool timing, bool activeSensing)
	{
		m_ignoreSysEx = sysEx;
		m_ignoreTiming = timing;
		m_ignoreSensing = activeSensing;
		if (m_input)
			m_input->ignoreTypes(sysEx, timing, activeSensing);
	}

	void MidiInput::setCallback(Callback callback)
	{
		std::lock_guard<std::mutex> lock(m_mutex);
		m_callback = std::move(callback);
	}

	bool MidiInput::read(MidiMessage& outMessage)
	{
		std::lock_guard<std::mutex> lock(m_mutex);
		if (m_pending.empty())
			return false;
		outMessage = std::move(m_pending.front());
		m_pending.pop_front();
		return true;
	}

	size_t MidiInput::getPendingCount(void) const
	{
		std::lock_guard<std::mutex> lock(m_mutex);
		return m_pending.size();
	}

	void MidiInput::clearPending(void)
	{
		std::lock_guard<std::mutex> lock(m_mutex);
		m_pending.clear();
	}

	void MidiInput::rtmidi_callback(double deltaTime, std::vector<unsigned char>* data, void* userData)
	{
		auto* self = static_cast<MidiInput*>(userData);
		if (data == nullptr || data->empty())
			return;
		MidiMessage message;
		message.data.assign(data->begin(), data->end());
		message.deltaTime = deltaTime;

		// (Called with the lock held: setCallback() returning means the old one isn't running.)
		std::lock_guard<std::mutex> lock(self->m_mutex);
		if (self->m_callback)
		{
			self->m_callback(message);
			return;
		}
		if (self->m_pending.size() >= MaxPendingMessages)
			self->m_pending.pop_front();
		self->m_pending.push_back(std::move(message));
	}

	bool MidiInput::fail(const String& error)
	{
		m_lastError = error;
		return false;
	}
}

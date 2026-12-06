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

#include "FocusManager.hpp"
#include "Window.hpp"
#include "widgets/SubWindow.hpp"
#include "../utils/Keycodes.hpp"

namespace ogfx
{
	namespace gui
	{
		FocusManager::FocusManager(Window& window) : m_window(window)
		{

		}

		bool FocusManager::requestFocus(Widget& widget)
		{
			if (&widget == m_focused) return true;
			if (!widget.isFocusEnabled()) return false;
			if (m_window.getToolBar().isVisible())
			{
				if (requestFocus(widget, m_window.getToolBar()))
					return true;
			}
			if (m_window.getStatusBar().isVisible())
			{
				if (requestFocus(widget, m_window.getStatusBar()))
					return true;
			}
			return requestFocus(widget, m_window.m_rootWidget);
		}

		bool FocusManager::requestFocus(Widget& widget, Widget& root)
		{
			if (&widget == m_focused) return true;
			if (!widget.isFocusEnabled()) return false;
			if (widget.isInvalid()) return false;
			if (!widget.isVisible()) return false;
			if (!root.hasChildren() || !root.isChildrenEnabled())
				return false;
			if (!root.getChildren().hasWidget(widget))
			{
				for (auto& child : root.getChildren().m_widgetList)
				{
					if (child && requestFocus(widget, *child))
						return true;
				}
				return false;
			}

			if (m_focused)
			{
				m_focused->m_focused = false;
				if (m_focused->callback_onFocusLost)
					m_focused->callback_onFocusLost(Event(m_window));
				m_focused->onFocusLost(Event(m_window));
				m_focused->setThemeQualifier("focused", false);
			}

			widget.m_focused = true;
			if (widget.callback_onFocusGained)
				widget.callback_onFocusGained(Event(m_window));
			widget.onFocusGained(Event(m_window));
			widget.setThemeQualifier("focused", true);
			m_focused = &widget;
			return true;
		}

		Widget* FocusManager::getTabGroupOf(const Widget& widget)
		{
			const Widget* w = widget.getParent();
			while (w != nullptr)
			{
				if (w->isTabGroupEnabled())
					return const_cast<Widget*>(w);
				w = w->getParent();
			}
			return nullptr;
		}

		bool FocusManager::is_reachable(const Widget& widget)
		{
			const Widget* w = &widget;
			while (w != nullptr)
			{
				if (w->isInvalid() || !w->isVisible() || !w->isEnabled())
					return false;
				if (w->isRootChild())
					return true;
				w = w->getParent();
			}
			return true;
		}

		Widget* FocusManager::focusNext(bool backwards)
		{
			if (m_tabIndexMap.empty())
				return nullptr;

			// The group Tab moves in.
			Widget* scope = nullptr;
			if (SubWindow* modal = m_window.getModalSubWindow())
				scope = modal;
			else if (m_focused)
				scope = getTabGroupOf(*m_focused);

			const bool focusedInScope = m_focused && m_tabIndexMap.count(m_focused) > 0 && getTabGroupOf(*m_focused) == scope;
			const i32 current = focusedInScope ? m_focused->m_tabIndex : (backwards ? i32Range::max() : i32Range::min());

			// Next: the smallest index after the current one, wrapping to the smallest.
			// Previous: the largest index before it, wrapping to the largest.
			Widget* step = nullptr;
			Widget* wrap = nullptr;
			for (auto&[wptr, index] : m_tabIndexMap)
			{
				if (wptr == nullptr || wptr == m_focused || !wptr->isFocusEnabled())
					continue;
				if (getTabGroupOf(*wptr) != scope || !is_reachable(*wptr))
					continue;
				if (!backwards)
				{
					if (index > current && (!step || index < step->m_tabIndex))
						step = wptr;
					if (!wrap || index < wrap->m_tabIndex)
						wrap = wptr;
				}
				else
				{
					if (index < current && (!step || index > step->m_tabIndex))
						step = wptr;
					if (!wrap || index > wrap->m_tabIndex)
						wrap = wptr;
				}
			}

			Widget* w = step ? step : wrap;
			if (!w)
				return nullptr;
			requestFocus(*w);
			return w;
		}

		bool FocusManager::registerTabIndex(Widget& widget, i32 index)
		{
			if (index >= 0)
			{
				m_tabIndexMap[&widget] = index;
				return true;
			}
			return false;
		}

		void FocusManager::unregisterTabIndex(Widget& widget)
		{
			if (m_tabIndexMap.count(&widget) > 0)
				m_tabIndexMap.erase(m_tabIndexMap.find(&widget));
		}

		void FocusManager::clearFocus(void)
		{
			if (m_focused)
			{
				m_focused->m_focused = false;
				m_focused = nullptr;
			}
		}

		void FocusManager::onKeyReleased(const Event& event)
		{
			if (isTabNavigationEnabled() && event.keyboard->keyCode == KeyCode::Tab)
				focusNext(event.keyboard->modifiers.anyShift());
			else if (event.keyboard->keyCode == KeyCode::Space || event.keyboard->keyCode == KeyCode::Return || event.keyboard->keyCode == KeyCode::Return2 || event.keyboard->keyCode == KeyCode::KpEnter)
			{
				if (!m_focused)
					return;
				if (m_focused->callback_onActionPerformed)
					m_focused->callback_onActionPerformed(event);
			}
		}
	}
}

#pragma once

// Telling Windows' own menu items apart by their titles, where the title as it
// stands isn't enough (issue #39). Standard library only, so settings_tests
// can include it.

#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace Nilesoft::Shell::MenuMatch
{
	// Shell's own string, as text. Its c_str() is null when it is empty (an
	// owner-drawn item's title, an item with no shortcut), which a
	// std::wstring_view must not be built from. Never pass c_str() to the
	// functions here: pass the string, or this.
	template<typename String>
	std::wstring_view view(const String &text)
	{
		const wchar_t *data = text.c_str();
		return data ? std::wstring_view(data, text.length()) : std::wstring_view(L"", 0);
	}

	// East Asian Windows writes an accelerator after the title, "编辑(&E)", and
	// the letter need not be the same in the menu and in the resource it is
	// matched with. Returns the title without it (a trailing "..." stays), or ""
	// when there is none. Only for titles with East Asian text, so that an
	// English "Name (&X)" is matched as before.
	inline std::wstring strip_accelerator(std::wstring_view title)
	{
		size_t end = title.size();
		while(end > 0 && (title[end - 1] == L'.' || title[end - 1] == L'\u2026' || title[end - 1] == L' '))
			end--;

		if(end < 4)
			return {};

		const wchar_t open = title[end - 4], key = title[end - 2], close = title[end - 1];
		if((open != L'(' && open != L'\uFF08') || title[end - 3] != L'&' || (close != L')' && close != L'\uFF09'))
			return {};

		if(!((key >= L'A' && key <= L'Z') || (key >= L'a' && key <= L'z') || (key >= L'0' && key <= L'9')))
			return {};

		size_t head = end - 4;
		while(head > 0 && title[head - 1] == L' ')
			head--;

		for(size_t i = 0; i < head; i++)
		{
			if(title[i] >= 0x2E80)
				return std::wstring(title.substr(0, head)).append(title.substr(end));
		}
		return {};
	}

	template<typename String, typename = decltype(std::declval<const String &>().c_str())>
	std::wstring strip_accelerator(const String &title)
	{
		return strip_accelerator(view(title));
	}

	// lookup(title) for the title as it is, then without its accelerator.
	template<typename Lookup>
	auto find(std::wstring_view title, Lookup lookup) -> decltype(lookup(title))
	{
		if(auto found = lookup(title))
			return found;

		if(const auto plain = strip_accelerator(title); !plain.empty())
			return lookup(std::wstring_view(plain));

		return {};
	}

	template<typename String, typename Lookup, typename = decltype(std::declval<const String &>().c_str())>
	auto find(const String &title, Lookup lookup)
	{
		return find(view(title), lookup);
	}

	// L'Z' for the shortcut of Undo (Ctrl+Z), L'Y' for that of Redo (Ctrl+Y),
	// otherwise 0. Their titles name the action ("Undo Delete"), so no one
	// resource string is the whole title. German Windows writes Strg.
	inline wchar_t undo_redo_key(std::wstring_view keys)
	{
		if(keys.size() != 6 || keys[4] != L'+')
			return 0;

		auto is = [keys](const wchar_t *lower)
		{
			for(size_t i = 0; i < 4; i++)
			{
				if((keys[i] | 0x20) != lower[i])
					return false;
			}
			return true;
		};

		if(!is(L"ctrl") && !is(L"strg"))
			return 0;

		return keys[5] == L'Z' || keys[5] == L'Y' ? keys[5] : 0;
	}

	template<typename String, typename = decltype(std::declval<const String &>().c_str())>
	wchar_t undo_redo_key(const String &keys)
	{
		return undo_redo_key(view(keys));
	}

	// Items of one menu whose titles all read as the same Windows command, though
	// they need not be it: Russian Windows calls both Delete and an installer's
	// Uninstall "Удалить". Which of them are the command, going by the title as
	// its resource has it, '&' included: the one written exactly so. When none
	// is and they differ, none can be told to be it.
	inline std::vector<bool> same_command(const std::vector<std::wstring_view> &titles, std::wstring_view resource)
	{
		std::vector<bool> is(titles.size(), true);
		if(titles.size() < 2)
			return is;

		bool exact = false, differ = false;
		for(auto title : titles)
		{
			exact |= title == resource;
			differ |= title != titles.front();
		}

		if(exact || differ)
		{
			for(size_t i = 0; i < titles.size(); i++)
				is[i] = titles[i] == resource;
		}
		return is;
	}

	template<typename String, typename = decltype(std::declval<const String &>().c_str())>
	std::vector<bool> same_command(const std::vector<std::wstring_view> &titles, const String &resource)
	{
		return same_command(titles, view(resource));
	}
}

#include "DarkMode.h"

#include <dwmapi.h>
#include <uxtheme.h>
#include <cwchar>

namespace DarkMode
{
	namespace
	{
		constexpr COLORREF kDarkBgColor = RGB(32, 32, 32);
		constexpr COLORREF kDarkControlBgColor = RGB(45, 45, 45);
		constexpr COLORREF kDarkTextColor = RGB(240, 240, 240);

		HBRUSH gDarkBgBrush = nullptr;
		HBRUSH gDarkControlBrush = nullptr;

		HBRUSH GetDarkBgBrush()
		{
			if (!gDarkBgBrush)
			{
				gDarkBgBrush = CreateSolidBrush(kDarkBgColor);
			}
			return gDarkBgBrush;
		}

		HBRUSH GetDarkControlBrush()
		{
			if (!gDarkControlBrush)
			{
				gDarkControlBrush = CreateSolidBrush(kDarkControlBgColor);
			}
			return gDarkControlBrush;
		}

		BOOL CALLBACK ApplyChildThemeProc(HWND child, LPARAM lParam)
		{
			const bool isDark = (lParam != 0);
			wchar_t className[64] = {};
			if (GetClassNameW(child, className, 64) <= 0)
			{
				return TRUE;
			}

			if (_wcsicmp(className, L"Button") == 0)
			{
				const LONG_PTR btnType = GetWindowLongPtrW(child, GWL_STYLE) & BS_TYPEMASK;
				if (btnType == BS_GROUPBOX || btnType == BS_AUTOCHECKBOX || btnType == BS_CHECKBOX)
				{
					// 深色模式下移除 visual theme，避免系统强制用深色字覆盖 WM_CTLCOLORSTATIC
					SetWindowTheme(child, isDark ? L"" : L"Explorer", isDark ? L"" : nullptr);
				}
				else
				{
					SetWindowTheme(child, isDark ? L"DarkMode_Explorer" : L"Explorer", nullptr);
				}
			}
			else if (_wcsicmp(className, L"ComboBox") == 0)
			{
				SetWindowTheme(child, isDark ? L"DarkMode_CFD" : L"Explorer", nullptr);
				COMBOBOXINFO cbi = {};
				cbi.cbSize = sizeof(cbi);
				if (GetComboBoxInfo(child, &cbi) && cbi.hwndList)
				{
					SetWindowTheme(cbi.hwndList, isDark ? L"DarkMode_Explorer" : L"Explorer", nullptr);
				}
			}

			return TRUE;
		}
	}

	bool IsSystemDarkMode()
	{
		DWORD value = 1;
		DWORD size = sizeof(value);
		const LSTATUS status = RegGetValueW(
			HKEY_CURRENT_USER,
			L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
			L"AppsUseLightTheme",
			RRF_RT_REG_DWORD,
			nullptr,
			&value,
			&size);
		return status == ERROR_SUCCESS && value == 0;
	}

	void RefreshAppMode()
	{
		using FnSetPreferredAppMode = int(WINAPI*)(int);
		using FnFlushMenuThemes = void(WINAPI*)();

		static bool sLoaded = false;
		static FnSetPreferredAppMode sSetPreferredAppMode = nullptr;
		static FnFlushMenuThemes sFlushMenuThemes = nullptr;

		if (!sLoaded)
		{
			if (const HMODULE hUx = LoadLibraryW(L"uxtheme.dll"))
			{
				sSetPreferredAppMode = reinterpret_cast<FnSetPreferredAppMode>(
					reinterpret_cast<void*>(GetProcAddress(hUx, MAKEINTRESOURCEA(135))));
				sFlushMenuThemes = reinterpret_cast<FnFlushMenuThemes>(
					reinterpret_cast<void*>(GetProcAddress(hUx, MAKEINTRESOURCEA(136))));
			}
			sLoaded = true;
		}

		if (sSetPreferredAppMode)
		{
			sSetPreferredAppMode(1); // AllowDark
		}
		if (sFlushMenuThemes)
		{
			sFlushMenuThemes();
		}
	}

	void ApplyToDialog(HWND hwnd)
	{
		if (!hwnd)
		{
			return;
		}

		const bool isDark = IsSystemDarkMode();
		const BOOL useDark = isDark ? TRUE : FALSE;

		// 20 = DWMWA_USE_IMMERSIVE_DARK_MODE（Win10 20H1+ / Win11），失败回退 19（Win10 1809/1903）
		if (FAILED(DwmSetWindowAttribute(hwnd, 20, &useDark, sizeof(useDark))))
		{
			DwmSetWindowAttribute(hwnd, 19, &useDark, sizeof(useDark));
		}

		EnumChildWindows(hwnd, ApplyChildThemeProc, isDark ? 1 : 0);

		SetWindowPos(hwnd, nullptr, 0, 0, 0, 0,
			SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED);
		RedrawWindow(hwnd, nullptr, nullptr, RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN);
	}

	bool HandleDialogMessage(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam, INT_PTR& outResult)
	{
		switch (msg)
		{
		case WM_SETTINGCHANGE:
			if (lParam != 0 && wcscmp(reinterpret_cast<const wchar_t*>(lParam), L"ImmersiveColorSet") == 0)
			{
				RefreshAppMode();
				ApplyToDialog(hwnd);
				outResult = TRUE;
				return true;
			}
			return false;

		case WM_ERASEBKGND:
			if (IsSystemDarkMode())
			{
				RECT rc = {};
				GetClientRect(hwnd, &rc);
				FillRect(reinterpret_cast<HDC>(wParam), &rc, GetDarkBgBrush());
				outResult = TRUE;
				return true;
			}
			return false;

		case WM_CTLCOLORDLG:
			if (IsSystemDarkMode())
			{
				outResult = reinterpret_cast<INT_PTR>(GetDarkBgBrush());
				return true;
			}
			return false;

		case WM_CTLCOLORSTATIC:
		case WM_CTLCOLORBTN:
			if (IsSystemDarkMode())
			{
				const auto hdc = reinterpret_cast<HDC>(wParam);
				SetTextColor(hdc, kDarkTextColor);
				SetBkColor(hdc, kDarkBgColor);
				outResult = reinterpret_cast<INT_PTR>(GetDarkBgBrush());
				return true;
			}
			return false;

		case WM_CTLCOLOREDIT:
		case WM_CTLCOLORLISTBOX:
			if (IsSystemDarkMode())
			{
				const auto hdc = reinterpret_cast<HDC>(wParam);
				SetTextColor(hdc, kDarkTextColor);
				SetBkColor(hdc, kDarkControlBgColor);
				outResult = reinterpret_cast<INT_PTR>(GetDarkControlBrush());
				return true;
			}
			return false;

		default:
			return false;
		}
	}

	void ReleaseResources()
	{
		if (gDarkBgBrush)
		{
			DeleteObject(gDarkBgBrush);
			gDarkBgBrush = nullptr;
		}
		if (gDarkControlBrush)
		{
			DeleteObject(gDarkControlBrush);
			gDarkControlBrush = nullptr;
		}
	}
}

#pragma once

#include <windows.h>

namespace DarkMode
{
	// 判断系统应用主题当前是否为深色模式
	bool IsSystemDarkMode();

	// 启用并刷新原生菜单深色主题支持（uxtheme.dll）
	void RefreshAppMode();

	// 将深浅色标题栏与子控件视觉样式应用到对话框
	void ApplyToDialog(HWND hwnd);

	// 统一处理对话框的深色模式绘制与 WM_SETTINGCHANGE 实时切换消息
	bool HandleDialogMessage(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam, INT_PTR& outResult);

	// 释放深色模式缓存的 GDI 画刷
	void ReleaseResources();
}

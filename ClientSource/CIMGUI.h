#pragma once

#include "imgui/imgui.h"
#include "imgui/imgui_impl_dx9.h"
#include "imgui/imgui_impl_win32.h"
#include "imgui//imgui_internal.h"

class CIMGUI
{
public:
	static void Begin();
	static void Render();
	static void End();
	static void TestDraw();
};
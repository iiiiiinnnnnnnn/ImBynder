#pragma once

#include <windows.h>

#include "Player.h"

class Framework
{
public:
	Framework(HWND hWnd);
	~Framework();

private:
	void Update(float elapsedTime);
	void Render(float elapsedTime);

public:
	int Run();
	LRESULT CALLBACK HandleMessage(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

private:
	const HWND				hWnd;
	HDC						hDC;

	// TODO: 2. ’²®‘ÎÛ‚ğ“K“–‚É’Ç‰Á
	Player player;
};


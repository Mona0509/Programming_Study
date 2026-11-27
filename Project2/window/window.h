#pragma once

#include <Windows.h>
#include <string>

class Window final
{
public:

	Window() = default;
	~Window() = default;

	[[nodiscar]] HRESULT create(HINSTANCE instance, int width, int height, std::string_view name) noexcept;
	[[nodiscar]] bool messageLoop() const noexcept;
	[[nodiscar]] HWND handle() const noexcept;
	[[nodiscar]] std::pair<int, int> size() const noexcept;

private:
	HWND _handle{};
	int _witdh{};
	int _height{};
};


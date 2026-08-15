export module Event;

import <format>;
import <optional>;
import <string>;
import <Windows.h>;

export class Event
{
	HANDLE _event;

public:
	Event(const bool manual_reset, const bool initial_state, const std::optional<std::wstring>& name) :
		_event(CreateEventW(nullptr, manual_reset, initial_state, name.has_value() ? name->c_str() : nullptr))
	{
		if (nullptr == _event)
		{
			throw std::runtime_error{ std::format("CreateEventW failed with status: {}", GetLastError()) };
		}
	}
	~Event()
	{
		CloseHandle(_event);
	}
	Event(const Event& other) = delete;
	Event(Event&&) = delete;
	Event& operator=(const Event& other) = delete;
	Event& operator=(Event&& other) = delete;

	void wait(const uint32_t timeout)
	{
		switch (const auto wait_result = WaitForSingleObject(_event, timeout))
		{
		case WAIT_FAILED:
			throw std::runtime_error{ std::format("WaitForSingleObject failed with status: {}", wait_result) };
		default:
			break;
		}
	}
};

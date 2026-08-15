#include <Windows.h>

import Event;

int main()
{
	Event event{ true, false, L"Global\\SleeperShutdown" };

	event.wait(INFINITE);

	return 0;
}

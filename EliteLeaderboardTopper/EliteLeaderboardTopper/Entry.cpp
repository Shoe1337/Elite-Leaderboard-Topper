#include "stdafx.h"

VOID PatchInJump(DWORD* Address, void* Dest, BOOL Linked) {
	Address[0] = 0x3C000000 + (((DWORD)Dest >> 16) & 0xFFFF);
	Address[1] = 0x60000000 + ((DWORD)Dest & 0xFFFF);
	Address[2] = 0x7C0903A6;
	Address[3] = 0x4E800420 + (Linked ? 1 : 0);
	doSync(Address);
}

DWORD LastNotify = 0;
DWORD XSessionWriteStatsHook(
	HANDLE hSession,
	XUID xuid,
	DWORD dwNumViews,
	XSESSION_VIEW_PROPERTIES* pViews,
	XOVERLAPPED* pXOverlapped)
{
	if (pViews && pViews->dwNumProperties)
	{
		if (GetTickCount() - LastNotify > 5000)
		{
			LastNotify = GetTickCount();

			XNotifyQueueUI(
				XNOTIFYUI_TYPE_GENERIC,
				XUSER_INDEX_ANY,
				XNOTIFYUI_PRIORITY_HIGH,
				L"EliteLBT - Entry Edited!",
				0
			);
		}

		char buf[256];

		for (DWORD viewIndex = 0; viewIndex < dwNumViews; viewIndex++) {

			XSESSION_VIEW_PROPERTIES* view = &pViews[viewIndex];

			if (!view->pProperties)
				continue;

			for (DWORD propIndex = 0; propIndex < view->dwNumProperties; propIndex++) {

				XUSER_PROPERTY* prop = &view->pProperties[propIndex];

				// Debug print for View 0 / 0x20000024
				if (viewIndex == 0 &&
					prop->dwPropertyId == 0x20000024 &&
					prop->value.type == XUSER_DATA_TYPE_INT64)
				{
					sprintf(
						buf,
						"0x20000024 = %lld\r\n",
						prop->value.i64Data
					);

					OutputDebugStringA(buf);
				}
				//time played
				if (viewIndex == 1 &&
					propIndex == 3 &&
					prop->dwPropertyId == 0x10000020 &&
					prop->value.type == XUSER_DATA_TYPE_INT32)
				{
					prop->value.nData = 0;
				}                     //8639913600
				//score
				if (viewIndex == 1 &&
					prop->dwPropertyId == 0x20000001 &&
					prop->value.type == XUSER_DATA_TYPE_INT64)
				{
					prop->value.i64Data = INT64_MAX;
				}/*
				if (viewIndex == 0 &&
					prop->dwPropertyId == 0x20000021 &&
					prop->value.type == XUSER_DATA_TYPE_INT64)
				{
					prop->value.i64Data = INT64_MAX;
				}
				if (viewIndex == 1 &&
					prop->dwPropertyId == 0x20000021 &&
					prop->value.type == XUSER_DATA_TYPE_INT64)
				{
					prop->value.i64Data = INT64_MAX;
				}
				if (viewIndex == 2 &&
					prop->dwPropertyId == 0x20000021 &&
					prop->value.type == XUSER_DATA_TYPE_INT64)
				{
					prop->value.i64Data = INT64_MAX;
				}
				if (viewIndex == 3 &&
					prop->dwPropertyId == 0x20000021 &&
					prop->value.type == XUSER_DATA_TYPE_INT64)
				{
					prop->value.i64Data = INT64_MAX;
				}*/
				//wins
				if (viewIndex == 2 &&
					prop->dwPropertyId == 0x2000001C &&
					prop->value.type == XUSER_DATA_TYPE_INT64)
				{
					prop->value.i64Data = INT64_MAX;
				}
				// kills
				if (viewIndex == 3 &&
					prop->dwPropertyId == 0x20000001 &&
					prop->value.type == XUSER_DATA_TYPE_INT64)
				{
					prop->value.i64Data = INT64_MAX;
				}
				//accuracy
				if (viewIndex == 0 &&
					prop->dwPropertyId == 0x20000024 &&
					prop->value.type == XUSER_DATA_TYPE_INT64)
				{
					prop->value.i64Data = INT64_MAX;
				}
			}
		}
	}

	return XSessionWriteStats(
		hSession,
		xuid,
		dwNumViews,
		pViews,
		pXOverlapped
	);
}

/*DWORD XSessionWriteStatsHook(
	HANDLE hSession,
	XUID xuid,
	DWORD dwNumViews,
	XSESSION_VIEW_PROPERTIES* pViews,
	XOVERLAPPED* pXOverlapped)
{
	if (pViews) {
		char buf[256];

		OutputDebugStringA("---- XSessionWriteStats dump ----\r\n");

		sprintf(buf, "dwNumViews:%lu\r\n", dwNumViews);
		OutputDebugStringA(buf);

		for (DWORD viewIndex = 0; viewIndex < dwNumViews; viewIndex++) {
			XSESSION_VIEW_PROPERTIES* view = &pViews[viewIndex];

			sprintf(buf, "View:%lu Props:%lu\r\n",
				viewIndex,
				view->dwNumProperties
			);
			OutputDebugStringA(buf);

			if (!view->pProperties)
				continue;

			for (DWORD propIndex = 0; propIndex < view->dwNumProperties; propIndex++) {
				XUSER_PROPERTY* prop = &view->pProperties[propIndex];

				switch (prop->value.type) {
				case XUSER_DATA_TYPE_INT32:
					sprintf(buf, "View:%lu Index:%lu ID:0x%08X INT32:%d\r\n",
						viewIndex, propIndex, prop->dwPropertyId, prop->value.nData);
					break;

				case XUSER_DATA_TYPE_INT64:
					sprintf(buf, "View:%lu Index:%lu ID:0x%08X INT64:%lld\r\n",
						viewIndex, propIndex, prop->dwPropertyId, prop->value.i64Data);
					break;

				case XUSER_DATA_TYPE_FLOAT:
					sprintf(buf, "View:%lu Index:%lu ID:0x%08X FLOAT:%f\r\n",
						viewIndex, propIndex, prop->dwPropertyId, prop->value.fData);
					break;

				case XUSER_DATA_TYPE_DOUBLE:
					sprintf(buf, "View:%lu Index:%lu ID:0x%08X DOUBLE:%f\r\n",
						viewIndex, propIndex, prop->dwPropertyId, prop->value.dblData);
					break;

				default:
					sprintf(buf, "View:%lu Index:%lu ID:0x%08X Type:%u\r\n",
						viewIndex, propIndex, prop->dwPropertyId, prop->value.type);
					break;
				}

				OutputDebugStringA(buf);
			}
		}

		OutputDebugStringA("---------------------------------\r\n");
	}

	return XSessionWriteStats(hSession, xuid, dwNumViews, pViews, pXOverlapped);
}
*/
DWORD FindXSessionWriteStatsPtr(byte* Buffer, byte* Pattern, size_t PatternLength, size_t Range) {
	DWORD Return = 0;

	for (int j = 0; j < Range; j++) {
		BYTE* Current = (BYTE*)((DWORD)Buffer + j);

		if (!memcmp((void*)Current, Pattern, PatternLength)) {
			if (*(DWORD*)(DWORD)(Current - 0x68) == 0x7D8802A6) { // most games
				Return = (DWORD)(Current - 0x68);
				break;
			}
			else if (*(DWORD*)(DWORD)(Current - 0x6C) == 0x7D8802A6) { // from what I've seen games like COD4 or from the same time have this offset for XSessionWriteStats
				Return = (DWORD)(Current - 0x6C);
				break;
			}
		}
	}

	return Return;
}

bool Unloading = false, MainThreadFinished = false;
DWORD CurrentTitleId = 0;
void MainThread() {
	XNotifyQueueUI(XNOTIFYUI_TYPE_GENERIC, XUSER_INDEX_ANY, XNOTIFYUI_PRIORITY_HIGH, L"EliteLBT - Loaded!", 0);

	while (!Unloading) {
		if (CurrentTitleId != XamGetCurrentTitleId()) {
			Sleep(4000);
			CurrentTitleId = XamGetCurrentTitleId();

			PLDR_DATA_TABLE_ENTRY pTable = (PLDR_DATA_TABLE_ENTRY)*XexExecutableModuleHandle;
			if (pTable) {
				BYTE Marker[4] = { 0x60, 0x84, 0x0, 0x25 };
				DWORD HookAddress = FindXSessionWriteStatsPtr((byte*)pTable->ImageBase, Marker, 4, pTable->SizeOfFullImage);

				if (HookAddress) {
					PatchInJump((DWORD*)HookAddress, XSessionWriteStatsHook, false);
					XNotifyQueueUI(XNOTIFYUI_TYPE_GENERIC, XUSER_INDEX_ANY, XNOTIFYUI_PRIORITY_HIGH, L"EliteLBT - Attached to current title!", 0);
				}
			}
		}
		
		Sleep(1000);
	}

	MainThreadFinished = true;
}

BOOL APIENTRY DllMain(HANDLE hModule, DWORD ul_reason_for_call, LPVOID lpReserved) {
	if (ul_reason_for_call == DLL_PROCESS_ATTACH) {
		HANDLE Handle = 0;

		ExCreateThread(&Handle, 0, 0, XapiThreadStartup, (LPTHREAD_START_ROUTINE)MainThread, 0, (EX_CREATE_FLAG_SUSPENDED | EX_CREATE_FLAG_SYSTEM | 0x18000424));
		XSetThreadProcessor(Handle, 4);
		SetThreadPriority(Handle, THREAD_PRIORITY_ABOVE_NORMAL);
		ResumeThread(Handle);
		CloseHandle(Handle);
	}
	else if (ul_reason_for_call == DLL_PROCESS_DETACH) {
		Unloading = true;

		while (!MainThreadFinished) {
			Sleep(69);
		}
	}

	return TRUE;
}
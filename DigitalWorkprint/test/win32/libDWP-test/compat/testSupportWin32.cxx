// COPYRIGHT_BEGIN
//
// The MIT License (MIT)
//
// Copyright (c) 2026 Wizzer Works
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in all
// copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.
//
//  For information concerning this header file, contact Mark S. Millard,
//  of Wizzer Works at msm@wizzerworks.com.
//
//  More information concerning Wizzer Works may be found at
//
//      http://www.wizzerworks.com
//
// COPYRIGHT_END

// Report a failed assertion or a crash on standard error instead of in a
// dialog, which would hang an unattended test run.

#include <crtdbg.h>
#include <stdlib.h>
#include <windows.h>

namespace {

struct NoDialogs {
    NoDialogs() {
        SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);
        _set_error_mode(_OUT_TO_STDERR);
        _set_abort_behavior(0, _WRITE_ABORT_MSG | _CALL_REPORTFAULT);
        const int reports[] = { _CRT_WARN, _CRT_ERROR, _CRT_ASSERT };
        for (int report : reports) {
            _CrtSetReportMode(report, _CRTDBG_MODE_FILE);
            _CrtSetReportFile(report, _CRTDBG_FILE_STDERR);
        }
    }
} g_noDialogs;

} // namespace

namespace {

HANDLE g_alarm = NULL;

void CALLBACK alarmExpired(void *, BOOLEAN) {
    TerminateProcess(GetCurrentProcess(), 3);
}

} // namespace

unsigned int alarm(unsigned int seconds) {
    if (g_alarm != NULL) {
        DeleteTimerQueueTimer(NULL, g_alarm, NULL);
        g_alarm = NULL;
    }
    if (seconds != 0)
        CreateTimerQueueTimer(&g_alarm, NULL, alarmExpired, NULL, seconds * 1000, 0, WT_EXECUTEDEFAULT);
    return 0;
}

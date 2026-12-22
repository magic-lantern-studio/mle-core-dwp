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

// The parts of <unistd.h> (and of <stdlib.h> on Linux) that the libdwp tests
// use, for Windows.

#ifndef _DWPTEST_COMPAT_UNISTD_H_
#define _DWPTEST_COMPAT_UNISTD_H_

#include <direct.h>
#include <errno.h>
#include <process.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define getpid _getpid
#define popen _popen
#define pclose _pclose

// Stop the process if it is still running after this many seconds; zero cancels.
unsigned int alarm(unsigned int seconds);

inline int setenv(const char *name, const char *value, int overwrite) {
    if (! overwrite && getenv(name) != NULL)
        return 0;
    return _putenv_s(name, value) ? -1 : 0;
}

inline int unsetenv(const char *name) {
    return _putenv_s(name, "") ? -1 : 0;
}

// Replace the trailing XXXXXX of the pattern and create the directory.
inline char *mkdtemp(char *pattern) {
    size_t length = strlen(pattern);
    if (length < 6 || strcmp(pattern + length - 6, "XXXXXX") != 0)
        return NULL;
    static unsigned int next = 0;
    for (int attempt = 0; attempt < 1000; attempt++) {
        char suffix[7];
        snprintf(suffix, sizeof(suffix), "%03x%03x",
            static_cast<unsigned int>(_getpid()) & 0xfffu, next++ & 0xfffu);
        memcpy(pattern + length - 6, suffix, 6);
        if (_mkdir(pattern) == 0)
            return pattern;
        if (errno != EEXIST)
            break;
    }
    return NULL;
}

#endif /* _DWPTEST_COMPAT_UNISTD_H_ */

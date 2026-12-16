/*
 * mock filesystem failures for testing
 *
 * Copyright (C) 2014-2024 LastPass.
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program; if not, write to the Free Software Foundation, Inc.,
 * 51 Franklin Street, Fifth Floor, Boston, MA 02110-1301 USA.
 *
 * In addition, as a special exception, the copyright holders give
 * permission to link the code of portions of this program with the
 * OpenSSL library under certain conditions as described in each
 * individual source file, and distribute linked combinations
 * including the two.
 *
 * You must obey the GNU General Public License in all respects
 * for all of the code used other than OpenSSL.  If you modify
 * file(s) with this exception, you may extend this exception to your
 * version of the file(s), but you are not obligated to do so.  If you
 * do not wish to do so, delete this exception statement from your
 * version.  If you delete this exception statement from all source
 * files in the program, then also delete it here.
 *
 * See LICENSE.OpenSSL for more details regarding this exception.
 */
#include <ctype.h>
#include <fcntl.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>

/*
 * LPASS_TEST_UQ_DROP_FAIL=1 makes rename() and unlink() of upload queue
 * entries fail, as if the queue directory went bad mid-run.  The real
 * calls go through renameat()/unlinkat(), which these do not override.
 */
static bool is_failing_queue_entry(const char *path)
{
	const char *base = strrchr(path, '/');

	if (!getenv("LPASS_TEST_UQ_DROP_FAIL") || !base ||
	    base - path < 13 || strncmp(base - 13, "/upload-queue", 13))
		return false;
	for (++base; *base; ++base) {
		if (!isdigit((unsigned char) *base))
			return false;
	}
	return true;
}

int rename(const char *oldpath, const char *newpath)
{
	if (is_failing_queue_entry(oldpath)) {
		errno = EIO;
		return -1;
	}
	return renameat(AT_FDCWD, oldpath, AT_FDCWD, newpath);
}

int unlink(const char *path)
{
	if (is_failing_queue_entry(path)) {
		errno = EIO;
		return -1;
	}
	return unlinkat(AT_FDCWD, path, 0);
}

/*
 * Functions for testing
 *
 * Copyright (C) 2009-2027, Joachim Metz <joachim.metz@gmail.com>
 *
 * Refer to AUTHORS for acknowledgements.
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Lesser General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

#if !defined( _BFIO_TEST_FUNCTIONS_H )
#define _BFIO_TEST_FUNCTIONS_H

#include <common.h>
#include <types.h>

#include "bfio_test_libbfio.h"
#include "bfio_test_libcerror.h"

#if defined( __cplusplus )
extern "C" {
#endif

/* Flags to define which functions of the test IO handle fail
 */
#define BFIO_TEST_IO_HANDLE_FAIL_FREE		0x0001
#define BFIO_TEST_IO_HANDLE_FAIL_OPEN		0x0002
#define BFIO_TEST_IO_HANDLE_FAIL_CLOSE		0x0004
#define BFIO_TEST_IO_HANDLE_FAIL_READ		0x0008
#define BFIO_TEST_IO_HANDLE_FAIL_WRITE		0x0010
#define BFIO_TEST_IO_HANDLE_FAIL_SEEK_OFFSET	0x0020
#define BFIO_TEST_IO_HANDLE_FAIL_EXISTS		0x0040
#define BFIO_TEST_IO_HANDLE_FAIL_IS_OPEN	0x0080
#define BFIO_TEST_IO_HANDLE_FAIL_GET_SIZE	0x0100

typedef struct bfio_test_io_handle bfio_test_io_handle_t;

/* An IO handle without storage of which the functions can be made to fail
 */
struct bfio_test_io_handle
{
	/* Flags to define which functions fail
	 */
	int fail_flags;

	/* Value to indicate the IO handle is open
	 */
	int is_open;

	/* The current offset
	 */
	off64_t offset;
};

int bfio_test_io_handle_initialize(
     bfio_test_io_handle_t **io_handle,
     libcerror_error_t **error );

int bfio_test_io_handle_free(
     bfio_test_io_handle_t **io_handle,
     libcerror_error_t **error );

int bfio_test_io_handle_clone(
     bfio_test_io_handle_t **destination_io_handle,
     bfio_test_io_handle_t *source_io_handle,
     libcerror_error_t **error );

int bfio_test_io_handle_open(
     bfio_test_io_handle_t *io_handle,
     int access_flags,
     libcerror_error_t **error );

int bfio_test_io_handle_close(
     bfio_test_io_handle_t *io_handle,
     libcerror_error_t **error );

ssize_t bfio_test_io_handle_read(
         bfio_test_io_handle_t *io_handle,
         uint8_t *buffer,
         size_t size,
         libcerror_error_t **error );

ssize_t bfio_test_io_handle_write(
         bfio_test_io_handle_t *io_handle,
         const uint8_t *buffer,
         size_t size,
         libcerror_error_t **error );

off64_t bfio_test_io_handle_seek_offset(
         bfio_test_io_handle_t *io_handle,
         off64_t offset,
         int whence,
         libcerror_error_t **error );

int bfio_test_io_handle_exists(
     bfio_test_io_handle_t *io_handle,
     libcerror_error_t **error );

int bfio_test_io_handle_is_open(
     bfio_test_io_handle_t *io_handle,
     libcerror_error_t **error );

int bfio_test_io_handle_get_size(
     bfio_test_io_handle_t *io_handle,
     size64_t *size,
     libcerror_error_t **error );

int bfio_test_io_handle_create_handle(
     libbfio_handle_t **handle,
     bfio_test_io_handle_t **io_handle,
     uint8_t flags,
     libcerror_error_t **error );

int bfio_test_get_narrow_source(
     const system_character_t *source,
     char *narrow_string,
     size_t narrow_string_size,
     libcerror_error_t **error );

#if defined( HAVE_WIDE_CHARACTER_TYPE )

int bfio_test_get_wide_source(
     const system_character_t *source,
     wchar_t *wide_string,
     size_t wide_string_size,
     libcerror_error_t **error );

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

int bfio_test_get_temporary_filename(
     char *temporary_filename,
     size_t temporary_filename_size,
     libcerror_error_t **error );

#if defined( HAVE_WIDE_CHARACTER_TYPE )

int bfio_test_get_temporary_filename_wide(
     wchar_t *temporary_filename,
     size_t temporary_filename_size,
     libcerror_error_t **error );

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

int bfio_test_remove_temporary_file(
     char *temporary_filename,
     libcerror_error_t **error );

#if defined( HAVE_WIDE_CHARACTER_TYPE )

int bfio_test_remove_temporary_file_wide(
     wchar_t *temporary_filename,
     libcerror_error_t **error );

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

#if defined( __cplusplus )
}
#endif

#endif /* !defined( _BFIO_TEST_FUNCTIONS_H ) */


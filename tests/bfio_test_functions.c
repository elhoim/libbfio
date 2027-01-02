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

#include <common.h>
#include <file_stream.h>
#include <memory.h>
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>
#include <wide_string.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#if defined( HAVE_UNISTD_H )
#include <unistd.h>
#endif

#include <errno.h>

#include "bfio_test_functions.h"
#include "bfio_test_libbfio.h"
#include "bfio_test_libcerror.h"
#include "bfio_test_libclocale.h"
#include "bfio_test_libuna.h"
#include "bfio_test_unused.h"

/* Retrieves source as a narrow string
 * Returns 1 if successful or -1 on error
 */
int bfio_test_get_narrow_source(
     const system_character_t *source,
     char *narrow_string,
     size_t narrow_string_size,
     libcerror_error_t **error )
{
	static char *function     = "bfio_test_get_narrow_source";
	size_t narrow_source_size = 0;
	size_t source_length      = 0;

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	int result                = 0;
#endif

	if( source == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid source.",
		 function );

		return( -1 );
	}
	if( narrow_string == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid narrow string.",
		 function );

		return( -1 );
	}
	if( narrow_string_size > (size_t) SSIZE_MAX )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_VALUE_EXCEEDS_MAXIMUM,
		 "%s: invalid narrow string size value exceeds maximum.",
		 function );

		return( -1 );
	}
	source_length = system_string_length(
	                 source );

	if( source_length > (size_t) ( SSIZE_MAX - 1 ) )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_VALUE_OUT_OF_BOUNDS,
		 "%s: invalid source length value out of bounds.",
		 function );

		return( -1 );
	}
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	if( libclocale_codepage == 0 )
	{
#if SIZEOF_WCHAR_T == 4
		result = libuna_utf8_string_size_from_utf32(
		          (libuna_utf32_character_t *) source,
		          source_length + 1,
		          &narrow_source_size,
		          error );
#elif SIZEOF_WCHAR_T == 2
		result = libuna_utf8_string_size_from_utf16(
		          (libuna_utf16_character_t *) source,
		          source_length + 1,
		          &narrow_source_size,
		          error );
#endif
	}
	else
	{
#if SIZEOF_WCHAR_T == 4
		result = libuna_byte_stream_size_from_utf32(
		          (libuna_utf32_character_t *) source,
		          source_length + 1,
		          libclocale_codepage,
		          &narrow_source_size,
		          error );
#elif SIZEOF_WCHAR_T == 2
		result = libuna_byte_stream_size_from_utf16(
		          (libuna_utf16_character_t *) source,
		          source_length + 1,
		          libclocale_codepage,
		          &narrow_source_size,
		          error );
#endif
	}
	if( result != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_CONVERSION,
		 LIBCERROR_CONVERSION_ERROR_GENERIC,
		 "%s: unable to determine narrow string size.",
		 function );

		return( -1 );
	}
#else
	narrow_source_size = source_length + 1;

#endif /* defined( HAVE_WIDE_SYSTEM_CHARACTER ) */

	if( narrow_string_size < narrow_source_size )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_VALUE_TOO_SMALL,
		 "%s: narrow string too small.",
		 function );

		return( -1 );
	}
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	if( libclocale_codepage == 0 )
	{
#if SIZEOF_WCHAR_T == 4
		result = libuna_utf8_string_copy_from_utf32(
		          (libuna_utf8_character_t *) narrow_string,
		          narrow_string_size,
		          (libuna_utf32_character_t *) source,
		          source_length + 1,
		          error );
#elif SIZEOF_WCHAR_T == 2
		result = libuna_utf8_string_copy_from_utf16(
		          (libuna_utf8_character_t *) narrow_string,
		          narrow_string_size,
		          (libuna_utf16_character_t *) source,
		          source_length + 1,
		          error );
#endif
	}
	else
	{
#if SIZEOF_WCHAR_T == 4
		result = libuna_byte_stream_copy_from_utf32(
		          (uint8_t *) narrow_string,
		          narrow_string_size,
		          libclocale_codepage,
		          (libuna_utf32_character_t *) source,
		          source_length + 1,
		          error );
#elif SIZEOF_WCHAR_T == 2
		result = libuna_byte_stream_copy_from_utf16(
		          (uint8_t *) narrow_string,
		          narrow_string_size,
		          libclocale_codepage,
		          (libuna_utf16_character_t *) source,
		          source_length + 1,
		          error );
#endif
	}
	if( result != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_CONVERSION,
		 LIBCERROR_CONVERSION_ERROR_GENERIC,
		 "%s: unable to set narrow string.",
		 function );

		return( -1 );
	}
#else
	if( system_string_copy(
	     narrow_string,
	     source,
	     source_length ) == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_MEMORY,
		 LIBCERROR_MEMORY_ERROR_COPY_FAILED,
		 "%s: unable to set narrow string.",
		 function );

		return( -1 );
	}
	narrow_string[ source_length ] = 0;

#endif /* defined( HAVE_WIDE_SYSTEM_CHARACTER ) */

	return( 1 );
}

#if defined( HAVE_WIDE_CHARACTER_TYPE )

/* Retrieves source as a wide string
 * Returns 1 if successful or -1 on error
 */
int bfio_test_get_wide_source(
     const system_character_t *source,
     wchar_t *wide_string,
     size_t wide_string_size,
     libcerror_error_t **error )
{
	static char *function   = "bfio_test_get_wide_source";
	size_t wide_source_size = 0;
	size_t source_length    = 0;

#if !defined( HAVE_WIDE_SYSTEM_CHARACTER )
	int result              = 0;
#endif

	if( source == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid source.",
		 function );

		return( -1 );
	}
	if( wide_string == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid wide string.",
		 function );

		return( -1 );
	}
	if( wide_string_size > (size_t) SSIZE_MAX )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_VALUE_EXCEEDS_MAXIMUM,
		 "%s: invalid wide string size value exceeds maximum.",
		 function );

		return( -1 );
	}
	source_length = system_string_length(
	                 source );

	if( source_length > (size_t) ( SSIZE_MAX - 1 ) )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_VALUE_OUT_OF_BOUNDS,
		 "%s: invalid source length value out of bounds.",
		 function );

		return( -1 );
	}
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	wide_source_size = source_length + 1;
#else
	if( libclocale_codepage == 0 )
	{
#if SIZEOF_WCHAR_T == 4
		result = libuna_utf32_string_size_from_utf8(
		          (libuna_utf8_character_t *) source,
		          source_length + 1,
		          &wide_source_size,
		          error );
#elif SIZEOF_WCHAR_T == 2
		result = libuna_utf16_string_size_from_utf8(
		          (libuna_utf8_character_t *) source,
		          source_length + 1,
		          &wide_source_size,
		          error );
#endif
	}
	else
	{
#if SIZEOF_WCHAR_T == 4
		result = libuna_utf32_string_size_from_byte_stream(
		          (uint8_t *) source,
		          source_length + 1,
		          libclocale_codepage,
		          &wide_source_size,
		          error );
#elif SIZEOF_WCHAR_T == 2
		result = libuna_utf16_string_size_from_byte_stream(
		          (uint8_t *) source,
		          source_length + 1,
		          libclocale_codepage,
		          &wide_source_size,
		          error );
#endif
	}
	if( result != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_CONVERSION,
		 LIBCERROR_CONVERSION_ERROR_GENERIC,
		 "%s: unable to determine wide string size.",
		 function );

		return( -1 );
	}
#endif /* defined( HAVE_WIDE_SYSTEM_CHARACTER ) */

	if( wide_string_size < wide_source_size )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_VALUE_TOO_SMALL,
		 "%s: wide string too small.",
		 function );

		return( -1 );
	}
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	if( system_string_copy(
	     wide_string,
	     source,
	     source_length ) == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_MEMORY,
		 LIBCERROR_MEMORY_ERROR_COPY_FAILED,
		 "%s: unable to set wide string.",
		 function );

		return( -1 );
	}
	wide_string[ source_length ] = 0;
#else
	if( libclocale_codepage == 0 )
	{
#if SIZEOF_WCHAR_T == 4
		result = libuna_utf32_string_copy_from_utf8(
		          (libuna_utf32_character_t *) wide_string,
		          wide_string_size,
		          (uint8_t *) source,
		          source_length + 1,
		          error );
#elif SIZEOF_WCHAR_T == 2
		result = libuna_utf16_string_copy_from_utf8(
		          (libuna_utf16_character_t *) wide_string,
		          wide_string_size,
		          (uint8_t *) source,
		          source_length + 1,
		          error );
#endif
	}
	else
	{
#if SIZEOF_WCHAR_T == 4
		result = libuna_utf32_string_copy_from_byte_stream(
		          (libuna_utf32_character_t *) wide_string,
		          wide_string_size,
		          (uint8_t *) source,
		          source_length + 1,
		          libclocale_codepage,
		          error );
#elif SIZEOF_WCHAR_T == 2
		result = libuna_utf16_string_copy_from_byte_stream(
		          (libuna_utf16_character_t *) wide_string,
		          wide_string_size,
		          (uint8_t *) source,
		          source_length + 1,
		          libclocale_codepage,
		          error );
#endif
	}
	if( result != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_CONVERSION,
		 LIBCERROR_CONVERSION_ERROR_GENERIC,
		 "%s: unable to set wide string.",
		 function );

		return( -1 );
	}

#endif /* defined( HAVE_WIDE_SYSTEM_CHARACTER ) */

	return( 1 );
}

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

/* Retrieves a temporary filename
 *
 * On entry temporary_filename should contain a template filename.
 *
 * Returns 1 if successful, 0 if not available or -1 on error
 */
int bfio_test_get_temporary_filename(
     char *temporary_filename,
     size_t temporary_filename_size,
     libcerror_error_t **error )
{
	static char *function = "bfio_test_get_temporary_filename";

#if defined( HAVE_MKSTEMP ) && defined( HAVE_CLOSE )
	int file_descriptor   = -1;
#endif

	if( temporary_filename == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid temporary filename.",
		 function );

		return( -1 );
	}
	if( temporary_filename_size > (size_t) SSIZE_MAX )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_VALUE_EXCEEDS_MAXIMUM,
		 "%s: invalid temporary filename size value exceeds maximum.",
		 function );

		return( -1 );
	}
#if defined( HAVE_MKSTEMP ) && defined( HAVE_CLOSE )
	file_descriptor = mkstemp(
	                   temporary_filename );

	if( file_descriptor == -1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_OPEN_FAILED,
		 "%s: unable to open temporary file.",
		 function );

		return( -1 );
	}
	if( close(
	     file_descriptor ) != 0 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_CLOSE_FAILED,
		 "%s: unable to close temporary file.",
		 function );

		return( -1 );
	}
	return( 1 );
#else
	return( 0 );

#endif /* defined( HAVE_MKSTEMP ) && defined( HAVE_CLOSE ) */
}

#if defined( HAVE_WIDE_CHARACTER_TYPE )

/* Retrieves a temporary filename
 *
 * On entry temporary_filename should contain a template filename.
 *
 * Returns 1 if successful, 0 if not available or -1 on error
 */
int bfio_test_get_temporary_filename_wide(
     wchar_t *temporary_filename,
     size_t temporary_filename_size,
     libcerror_error_t **error )
{
	static char *function     = "bfio_test_get_temporary_filename_wide";

#if defined( HAVE_MKSTEMP ) && defined( HAVE_CLOSE )
	char *narrow_string       = NULL;
	size_t narrow_string_size = 0;
	int file_descriptor       = -1;
	int result                = 0;
#endif

	if( temporary_filename == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid temporary filename.",
		 function );

		return( -1 );
	}
	if( temporary_filename_size > (size_t) SSIZE_MAX )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_VALUE_EXCEEDS_MAXIMUM,
		 "%s: invalid temporary filename size value exceeds maximum.",
		 function );

		return( -1 );
	}
#if defined( HAVE_MKSTEMP ) && defined( HAVE_CLOSE )
	if( libclocale_codepage == 0 )
	{
#if SIZEOF_WCHAR_T == 4
		result = libuna_utf8_string_size_from_utf32(
		          (libuna_utf32_character_t *) temporary_filename,
		          temporary_filename_size,
		          &narrow_string_size,
		          error );
#elif SIZEOF_WCHAR_T == 2
		result = libuna_utf8_string_size_from_utf16(
		          (libuna_utf16_character_t *) temporary_filename,
		          temporary_filename_size,
		          &narrow_string_size,
		          error );
#endif
	}
	else
	{
#if SIZEOF_WCHAR_T == 4
		result = libuna_byte_stream_size_from_utf32(
		          (libuna_utf32_character_t *) temporary_filename,
		          temporary_filename_size,
		          libclocale_codepage,
		          &narrow_string_size,
		          error );
#elif SIZEOF_WCHAR_T == 2
		result = libuna_byte_stream_size_from_utf16(
		          (libuna_utf16_character_t *) temporary_filename,
		          temporary_filename_size,
		          libclocale_codepage,
		          &narrow_string_size,
		          error );
#endif
	}
	if( result != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_CONVERSION,
		 LIBCERROR_CONVERSION_ERROR_GENERIC,
		 "%s: unable to determine narrow string size.",
		 function );

		return( -1 );
	}
	narrow_string = narrow_string_allocate(
	                 narrow_string_size );

	if( narrow_string == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_MEMORY,
		 LIBCERROR_MEMORY_ERROR_INSUFFICIENT,
		 "%s: unable to create narrow string.",
		 function );

		goto on_error;
	}
	if( libclocale_codepage == 0 )
	{
#if SIZEOF_WCHAR_T == 4
		result = libuna_utf8_string_copy_from_utf32(
		          (libuna_utf8_character_t *) narrow_string,
		          narrow_string_size,
		          (libuna_utf32_character_t *) temporary_filename,
		          temporary_filename_size,
		          error );
#elif SIZEOF_WCHAR_T == 2
		result = libuna_utf8_string_copy_from_utf16(
		          (libuna_utf8_character_t *) narrow_string,
		          narrow_string_size,
		          (libuna_utf16_character_t *) temporary_filename,
		          temporary_filename_size,
		          error );
#endif
	}
	else
	{
#if SIZEOF_WCHAR_T == 4
		result = libuna_byte_stream_copy_from_utf32(
		          (uint8_t *) narrow_string,
		          narrow_string_size,
		          libclocale_codepage,
		          (libuna_utf32_character_t *) temporary_filename,
		          temporary_filename_size,
		          error );
#elif SIZEOF_WCHAR_T == 2
		result = libuna_byte_stream_copy_from_utf16(
		          (uint8_t *) narrow_string,
		          narrow_string_size,
		          libclocale_codepage,
		          (libuna_utf16_character_t *) temporary_filename,
		          temporary_filename_size,
		          error );
#endif
	}
	if( result != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_CONVERSION,
		 LIBCERROR_CONVERSION_ERROR_GENERIC,
		 "%s: unable to set narrow string.",
		 function );

		return( -1 );
	}
	file_descriptor = mkstemp(
	                   narrow_string );

	if( file_descriptor == -1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_OPEN_FAILED,
		 "%s: unable to open temporary file.",
		 function );

		goto on_error;
	}
	if( close(
	     file_descriptor ) != 0 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_CLOSE_FAILED,
		 "%s: unable to close temporary file.",
		 function );

		goto on_error;
	}
	if( libclocale_codepage == 0 )
	{
#if SIZEOF_WCHAR_T == 4
		result = libuna_utf32_string_copy_from_utf8(
		          (libuna_utf32_character_t *) temporary_filename,
		          temporary_filename_size,
		          (uint8_t *) narrow_string,
		          narrow_string_size,
		          error );
#elif SIZEOF_WCHAR_T == 2
		result = libuna_utf16_string_copy_from_utf8(
		          (libuna_utf16_character_t *) temporary_filename,
		          temporary_filename_size,
		          (uint8_t *) narrow_string,
		          narrow_string_size,
		          error );
#endif
	}
	else
	{
#if SIZEOF_WCHAR_T == 4
		result = libuna_utf32_string_copy_from_byte_stream(
		          (libuna_utf32_character_t *) temporary_filename,
		          temporary_filename_size,
		          (uint8_t *) narrow_string,
		          narrow_string_size,
		          libclocale_codepage,
		          error );
#elif SIZEOF_WCHAR_T == 2
		result = libuna_utf16_string_copy_from_byte_stream(
		          (libuna_utf16_character_t *) temporary_filename,
		          temporary_filename_size,
		          (uint8_t *) narrow_string,
		          narrow_string_size,
		          libclocale_codepage,
		          error );
#endif
	}
	if( result != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_CONVERSION,
		 LIBCERROR_CONVERSION_ERROR_GENERIC,
		 "%s: unable to set temporary filename.",
		 function );

		return( -1 );
	}
	memory_free(
	 narrow_string );

	narrow_string = NULL;

	return( 1 );

on_error:
	if( narrow_string != NULL )
	{
		memory_free(
		 narrow_string );
	}
	return( -1 );
#else
	return( 0 );

#endif /* defined( HAVE_MKSTEMP ) && defined( HAVE_CLOSE ) */
}

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

#if defined( WINAPI )

/* Removes a temporary file
 * This function uses the WINAPI function for Windows XP (0x0501) or later
 * Returns 1 if successful or -1 on error
 */
int bfio_test_remove_temporary_file(
     char *temporary_filename,
     libcerror_error_t **error )
{
	static char *function = "bfio_test_remove_temporary_file";
	DWORD error_code      = 0;
	BOOL result           = FALSE;

	if( temporary_filename == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid temporary filename.",
		 function );

		return( -1 );
	}
	result = DeleteFileA(
	          temporary_filename );

	if( result == 0 )
	{
		error_code = GetLastError();

		libcerror_system_set_error(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_UNLINK_FAILED,
		 error_code,
		 "%s: unable to remove temporary file.",
		 function );

		return( -1 );
	}
	return( 1 );
}

#elif defined( HAVE_UNLINK )

/* Removes a temporary file
 * This function uses the POSIX unlink function or equivalent
 * Returns 1 if successful or -1 on error
 */
int bfio_test_remove_temporary_file(
     char *temporary_filename,
     libcerror_error_t **error )
{
	static char *function = "bfio_test_remove_temporary_file";

	if( temporary_filename == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid temporary filename.",
		 function );

		return( -1 );
	}
	if( unlink(
	     temporary_filename ) != 0 )
	{
		libcerror_system_set_error(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_UNLINK_FAILED,
		 errno,
		 "%s: unable to unlink file.",
		 function );

		return( -1 );
	}
	return( 1 );
}

#else
#error Missing file remove function
#endif

#if defined( HAVE_WIDE_CHARACTER_TYPE )

#if defined( WINAPI )

/* Removes a temporary file
 * This function uses the WINAPI function for Windows XP (0x0501) or later
 * Returns 1 if successful or -1 on error
 */
int bfio_test_remove_temporary_file_wide(
     wchar_t *temporary_filename,
     libcerror_error_t **error )
{
	static char *function = "bfio_test_remove_temporary_file_wide";
	DWORD error_code      = 0;
	BOOL result           = FALSE;

	if( temporary_filename == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid temporary filename.",
		 function );

		return( -1 );
	}
	result = DeleteFileW(
	          temporary_filename );

	if( result == 0 )
	{
		error_code = GetLastError();

		libcerror_system_set_error(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_UNLINK_FAILED,
		 error_code,
		 "%s: unable to remove file.",
		 function );

		return( -1 );
	}
	return( 1 );
}

#elif defined( HAVE_UNLINK )

/* Removes a temporary file
 * This function uses the POSIX unlink function or equivalent
 * Returns 1 if successful or -1 on error
 */
int bfio_test_remove_temporary_file_wide(
     wchar_t *temporary_filename,
     libcerror_error_t **error )
{
	static char *function       = "bfio_test_remove_temporary_file_wide";
	char *narrow_filename       = NULL;
	size_t filename_size        = 0;
	size_t narrow_filename_size = 0;
	int result                  = 0;

	if( temporary_filename == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid temporary filename.",
		 function );

		return( -1 );
	}
	filename_size = 1 + wide_string_length(
	                     temporary_filename );

	/* Convert the filename to a narrow string
	 * if the platform has no wide character open function
	 */
	if( libclocale_codepage == 0 )
	{
#if SIZEOF_WCHAR_T == 4
		result = libuna_utf8_string_size_from_utf32(
		          (libuna_utf32_character_t *) temporary_filename,
		          filename_size,
		          &narrow_filename_size,
		          error );
#elif SIZEOF_WCHAR_T == 2
		result = libuna_utf8_string_size_from_utf16(
		          (libuna_utf16_character_t *) temporary_filename,
		          filename_size,
		          &narrow_filename_size,
		          error );
#else
#error Unsupported size of wchar_t
#endif /* SIZEOF_WCHAR_T */
	}
	else
	{
#if SIZEOF_WCHAR_T == 4
		result = libuna_byte_stream_size_from_utf32(
		          (libuna_utf32_character_t *) temporary_filename,
		          filename_size,
		          libclocale_codepage,
		          &narrow_filename_size,
		          error );
#elif SIZEOF_WCHAR_T == 2
		result = libuna_byte_stream_size_from_utf16(
		          (libuna_utf16_character_t *) temporary_filename,
		          filename_size,
		          libclocale_codepage,
		          &narrow_filename_size,
		          error );
#else
#error Unsupported size of wchar_t
#endif /* SIZEOF_WCHAR_T */
	}
	if( result != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_CONVERSION,
		 LIBCERROR_CONVERSION_ERROR_GENERIC,
		 "%s: unable to determine narrow character filename size.",
		 function );

		goto on_error;
	}
	narrow_filename = narrow_string_allocate(
	                   narrow_filename_size );

	if( narrow_filename == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_MEMORY,
		 LIBCERROR_MEMORY_ERROR_INSUFFICIENT,
		 "%s: unable to create narrow character filename.",
		 function );

		goto on_error;
	}
	if( libclocale_codepage == 0 )
	{
#if SIZEOF_WCHAR_T == 4
		result = libuna_utf8_string_copy_from_utf32(
		          (libuna_utf8_character_t *) narrow_filename,
		          narrow_filename_size,
		          (libuna_utf32_character_t *) temporary_filename,
		          filename_size,
		          error );
#elif SIZEOF_WCHAR_T == 2
		result = libuna_utf8_string_copy_from_utf16(
		          (libuna_utf8_character_t *) narrow_filename,
		          narrow_filename_size,
		          (libuna_utf16_character_t *) temporary_filename,
		          filename_size,
		          error );
#else
#error Unsupported size of wchar_t
#endif /* SIZEOF_WCHAR_T */
	}
	else
	{
#if SIZEOF_WCHAR_T == 4
		result = libuna_byte_stream_copy_from_utf32(
		          (uint8_t *) narrow_filename,
		          narrow_filename_size,
		          libclocale_codepage,
		          (libuna_utf32_character_t *) temporary_filename,
		          filename_size,
		          error );
#elif SIZEOF_WCHAR_T == 2
		result = libuna_byte_stream_copy_from_utf16(
		          (uint8_t *) narrow_filename,
		          narrow_filename_size,
		          libclocale_codepage,
		          (libuna_utf16_character_t *) temporary_filename,
		          filename_size,
		          error );
#else
#error Unsupported size of wchar_t
#endif /* SIZEOF_WCHAR_T */
	}
	if( result != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_CONVERSION,
		 LIBCERROR_CONVERSION_ERROR_GENERIC,
		 "%s: unable to set narrow character filename.",
		 function );

		goto on_error;
	}
	if( unlink(
	     narrow_filename ) != 0 )
	{
		libcerror_system_set_error(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_UNLINK_FAILED,
		 errno,
		 "%s: unable to unlink file.",
		 function );

		goto on_error;
	}
	memory_free(
	 narrow_filename );

	return( 1 );

on_error:
	if( narrow_filename != NULL )
	{
		memory_free(
		 narrow_filename );
	}
	return( -1 );
}

#else
#error Missing file remove wide function
#endif

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

/* Creates a test IO handle
 * Returns 1 if successful or -1 on error
 */
int bfio_test_io_handle_initialize(
     bfio_test_io_handle_t **io_handle,
     libcerror_error_t **error BFIO_TEST_ATTRIBUTE_UNUSED )
{
	BFIO_TEST_UNREFERENCED_PARAMETER( error )

	*io_handle = memory_allocate_structure(
	              bfio_test_io_handle_t );

	if( *io_handle == NULL )
	{
		return( -1 );
	}
	( *io_handle )->fail_flags = 0;
	( *io_handle )->is_open    = 0;
	( *io_handle )->offset     = 0;

	return( 1 );
}

/* Frees a test IO handle
 * The memory is freed also when the function is set to fail
 * Returns 1 if successful or -1 on error
 */
int bfio_test_io_handle_free(
     bfio_test_io_handle_t **io_handle,
     libcerror_error_t **error BFIO_TEST_ATTRIBUTE_UNUSED )
{
	int result = 1;

	BFIO_TEST_UNREFERENCED_PARAMETER( error )

	if( *io_handle != NULL )
	{
		if( ( ( *io_handle )->fail_flags & BFIO_TEST_IO_HANDLE_FAIL_FREE ) != 0 )
		{
			result = -1;
		}
		memory_free(
		 *io_handle );

		*io_handle = NULL;
	}
	return( result );
}

/* Clones a test IO handle
 * Returns 1 if successful or -1 on error
 */
int bfio_test_io_handle_clone(
     bfio_test_io_handle_t **destination_io_handle,
     bfio_test_io_handle_t *source_io_handle,
     libcerror_error_t **error )
{
	if( bfio_test_io_handle_initialize(
	     destination_io_handle,
	     error ) != 1 )
	{
		return( -1 );
	}
	( *destination_io_handle )->fail_flags = source_io_handle->fail_flags;

	return( 1 );
}

/* Opens a test IO handle
 * Returns 1 if successful or -1 on error
 */
int bfio_test_io_handle_open(
     bfio_test_io_handle_t *io_handle,
     int access_flags BFIO_TEST_ATTRIBUTE_UNUSED,
     libcerror_error_t **error BFIO_TEST_ATTRIBUTE_UNUSED )
{
	BFIO_TEST_UNREFERENCED_PARAMETER( access_flags )
	BFIO_TEST_UNREFERENCED_PARAMETER( error )

	if( ( io_handle->fail_flags & BFIO_TEST_IO_HANDLE_FAIL_OPEN ) != 0 )
	{
		return( -1 );
	}
	io_handle->is_open = 1;
	io_handle->offset  = 0;

	return( 1 );
}

/* Closes a test IO handle
 * Returns 0 if successful or -1 on error
 */
int bfio_test_io_handle_close(
     bfio_test_io_handle_t *io_handle,
     libcerror_error_t **error BFIO_TEST_ATTRIBUTE_UNUSED )
{
	BFIO_TEST_UNREFERENCED_PARAMETER( error )

	if( ( io_handle->fail_flags & BFIO_TEST_IO_HANDLE_FAIL_CLOSE ) != 0 )
	{
		return( -1 );
	}
	io_handle->is_open = 0;

	return( 0 );
}

/* Reads from a test IO handle, the buffer is not changed
 * Returns the number of bytes read or -1 on error
 */
ssize_t bfio_test_io_handle_read(
         bfio_test_io_handle_t *io_handle,
         uint8_t *buffer BFIO_TEST_ATTRIBUTE_UNUSED,
         size_t size,
         libcerror_error_t **error BFIO_TEST_ATTRIBUTE_UNUSED )
{
	BFIO_TEST_UNREFERENCED_PARAMETER( buffer )
	BFIO_TEST_UNREFERENCED_PARAMETER( error )

	if( ( io_handle->fail_flags & BFIO_TEST_IO_HANDLE_FAIL_READ ) != 0 )
	{
		return( -1 );
	}
	io_handle->offset += (off64_t) size;

	return( (ssize_t) size );
}

/* Writes to a test IO handle, the data is discarded
 * Returns the number of bytes written or -1 on error
 */
ssize_t bfio_test_io_handle_write(
         bfio_test_io_handle_t *io_handle,
         const uint8_t *buffer BFIO_TEST_ATTRIBUTE_UNUSED,
         size_t size,
         libcerror_error_t **error BFIO_TEST_ATTRIBUTE_UNUSED )
{
	BFIO_TEST_UNREFERENCED_PARAMETER( buffer )
	BFIO_TEST_UNREFERENCED_PARAMETER( error )

	if( ( io_handle->fail_flags & BFIO_TEST_IO_HANDLE_FAIL_WRITE ) != 0 )
	{
		return( -1 );
	}
	io_handle->offset += (off64_t) size;

	return( (ssize_t) size );
}

/* Seeks an offset in a test IO handle
 * Returns the offset if successful or -1 on error
 */
off64_t bfio_test_io_handle_seek_offset(
         bfio_test_io_handle_t *io_handle,
         off64_t offset,
         int whence,
         libcerror_error_t **error BFIO_TEST_ATTRIBUTE_UNUSED )
{
	BFIO_TEST_UNREFERENCED_PARAMETER( error )

	if( ( io_handle->fail_flags & BFIO_TEST_IO_HANDLE_FAIL_SEEK_OFFSET ) != 0 )
	{
		return( -1 );
	}
	if( whence == SEEK_CUR )
	{
		offset += io_handle->offset;
	}
	io_handle->offset = offset;

	return( offset );
}

/* Determines if a test IO handle exists
 * Returns 1 if it exists or -1 on error
 */
int bfio_test_io_handle_exists(
     bfio_test_io_handle_t *io_handle,
     libcerror_error_t **error BFIO_TEST_ATTRIBUTE_UNUSED )
{
	BFIO_TEST_UNREFERENCED_PARAMETER( error )

	if( ( io_handle->fail_flags & BFIO_TEST_IO_HANDLE_FAIL_EXISTS ) != 0 )
	{
		return( -1 );
	}
	return( 1 );
}

/* Determines if a test IO handle is open
 * Returns 1 if open, 0 if not or -1 on error
 */
int bfio_test_io_handle_is_open(
     bfio_test_io_handle_t *io_handle,
     libcerror_error_t **error BFIO_TEST_ATTRIBUTE_UNUSED )
{
	BFIO_TEST_UNREFERENCED_PARAMETER( error )

	if( ( io_handle->fail_flags & BFIO_TEST_IO_HANDLE_FAIL_IS_OPEN ) != 0 )
	{
		return( -1 );
	}
	return( io_handle->is_open );
}

/* Retrieves the size of a test IO handle
 * Returns 1 if successful or -1 on error
 */
int bfio_test_io_handle_get_size(
     bfio_test_io_handle_t *io_handle,
     size64_t *size,
     libcerror_error_t **error BFIO_TEST_ATTRIBUTE_UNUSED )
{
	BFIO_TEST_UNREFERENCED_PARAMETER( error )

	if( ( io_handle->fail_flags & BFIO_TEST_IO_HANDLE_FAIL_GET_SIZE ) != 0 )
	{
		return( -1 );
	}
	*size = 64;

	return( 1 );
}

/* Creates a handle for a new test IO handle
 * The IO handle is owned by the handle if flags contains LIBBFIO_FLAG_IO_HANDLE_MANAGED
 * Returns 1 if successful or -1 on error
 */
int bfio_test_io_handle_create_handle(
     libbfio_handle_t **handle,
     bfio_test_io_handle_t **io_handle,
     uint8_t flags,
     libcerror_error_t **error )
{
	if( bfio_test_io_handle_initialize(
	     io_handle,
	     error ) != 1 )
	{
		return( -1 );
	}
	if( libbfio_handle_initialize(
	     handle,
	     (intptr_t *) *io_handle,
	     (int (*)(intptr_t **, libcerror_error_t **)) bfio_test_io_handle_free,
	     (int (*)(intptr_t **, intptr_t *, libcerror_error_t **)) bfio_test_io_handle_clone,
	     (int (*)(intptr_t *, int, libcerror_error_t **)) bfio_test_io_handle_open,
	     (int (*)(intptr_t *, libcerror_error_t **)) bfio_test_io_handle_close,
	     (ssize_t (*)(intptr_t *, uint8_t *, size_t, libcerror_error_t **)) bfio_test_io_handle_read,
	     (ssize_t (*)(intptr_t *, const uint8_t *, size_t, libcerror_error_t **)) bfio_test_io_handle_write,
	     (off64_t (*)(intptr_t *, off64_t, int, libcerror_error_t **)) bfio_test_io_handle_seek_offset,
	     (int (*)(intptr_t *, libcerror_error_t **)) bfio_test_io_handle_exists,
	     (int (*)(intptr_t *, libcerror_error_t **)) bfio_test_io_handle_is_open,
	     (int (*)(intptr_t *, size64_t *, libcerror_error_t **)) bfio_test_io_handle_get_size,
	     flags,
	     error ) != 1 )
	{
		bfio_test_io_handle_free(
		 io_handle,
		 NULL );

		return( -1 );
	}
	return( 1 );
}

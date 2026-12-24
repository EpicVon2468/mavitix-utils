#pragma once
#include <internal/__defs.h>

/*
 * The implementation of `va_arg` in this file is based upon chibicc's
 * implementation(s). You can view their licence at
 * https://github.com/rui314/chibicc/blob/main/LICENSE. At the time of writing,
 * the notice was:
 * -----------------------------------------------------------------------------
 * MIT License
 * Copyright (c) 2019 Rui Ueyama
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in
 * all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 * -----------------------------------------------------------------------------
 */

__EXT_CXX_BEGIN__

#include <internal/__size_t.h>
#include <internal/__va_list.h>

__RETURNS_NONNULL__ __MUST_USE__ __PURE__ __INLINE__ static
void *__va_arg_mem(va_list ap, const size_t size, const size_t align) {
	void *ptr = ap->overflow_arg_area;
	if (align > 8) {
		ptr = (void *) (((size_t) ptr + 15) / 16 * 16);
	};
	ap->overflow_arg_area = (void *) (((size_t) ptr + size + 7) / 8 * 8);
	return ptr;
}

__RETURNS_NONNULL__ __MUST_USE__ __PURE__ __INLINE__ static
void *__va_arg_gp(va_list ap, const size_t size, const size_t align) {
	if (ap->gp_offset >= 48) {
		return __va_arg_mem(ap, size, align);
	};
	void *const ptr = (void *) ((size_t) ap->reg_save_area + ap->gp_offset);
	ap->gp_offset += 8;
	return ptr;
}

__RETURNS_NONNULL__ __MUST_USE__ __PURE__ __INLINE__ static
void *__va_arg_fp(va_list ap, const size_t size, const size_t align) {
	if (ap->fp_offset >= 176) {
		return __va_arg_mem(ap, size, align);
	};
	void *const ptr = (void *) ((size_t) ap->reg_save_area + ap->fp_offset);
	ap->fp_offset += 16;
	return ptr;
}

#define __x86_64_va_arg(ap, type) _Generic( \
	*((type *) 0), \
	signed char: __va_arg_gp, \
	unsigned char: __va_arg_gp, \
	signed short int: __va_arg_gp, \
	unsigned short int: __va_arg_gp, \
	signed int: __va_arg_gp, \
	unsigned int: __va_arg_gp, \
	signed long int: __va_arg_gp, \
	unsigned long int: __va_arg_gp, \
	signed long long int: __va_arg_gp, \
	unsigned long long int: __va_arg_gp, \
	float: __va_arg_fp, \
	double: __va_arg_fp, \
	long double: __va_arg_fp, \
	default: __va_arg_mem \
)

#undef __x86_64_va_arg_bool
#if __C23__
#define __x86_64_va_arg_bool bool
#elif __C99__
#define __x86_64_va_arg_bool _Bool
#endif

#ifdef __x86_64_va_arg_bool
#define va_arg(ap, type) *((type *) (_Generic( \
	*((type *) 0), \
	__x86_64_va_arg_bool: __va_arg_gp, \
	default: __x86_64_va_arg(ap, type) \
)(ap, sizeof(type), _Alignof(type))))
#else
#define va_arg(ap, type) *((type *) (__x86_64_va_arg(ap, type)(ap, sizeof(type), _Alignof(type))))
#endif

__EXT_CXX_END__

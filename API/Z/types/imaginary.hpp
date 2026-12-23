/* Zeta API - Z/types/imaginary.h
 ______  ______________  ___
|__   / |  ___|___  ___|/   \
  /  /__|  __|   |  |  /  -  \
 /______|_____|  |__| /__/ \__\
Copyright (C) 2006-2026 Manuel Sainz de Baranda y Goñi.
Released under the terms of the GNU Lesser General Public License v3. */

#ifndef Z_types_imaginary_HPP
#define Z_types_imaginary_HPP

#include <Z/types/imaginary.h>

namespace Zeta {

	// MARK: - Imaginary versions of the standard types

#	ifdef Z_CHAR_IMAGINARY
		typedef zchar_imaginary CharImaginary;
#	endif

#	ifdef Z_UCHAR_IMAGINARY
		typedef zuchar_imaginary UCharImaginary;
#	endif

#	ifdef Z_SCHAR_IMAGINARY
		typedef zuchar_imaginary UCharImaginary;
#	endif

#	ifdef Z_USHORT_IMAGINARY
		typedef zushort_imaginary UShortImaginary;
#	endif

#	ifdef Z_SSHORT_IMAGINARY
		typedef zsshort_imaginary SShortImaginary;
#	endif

#	ifdef Z_UINT_IMAGINARY
		typedef zuint_imaginary UIntImaginary;
#	endif

#	ifdef Z_IMAGINARY_HAS_TYPE(SINT)
		typedef zsint_imaginary SIntImaginary;
#	endif

#	ifdef Z_ULONG_IMAGINARY
		typedef zulong_imaginary ULongImaginary;
#	endif

#	ifdef Z_SLONG_IMAGINARY
		typedef zslong_imaginary SLongImaginary;
#	endif

#	ifdef Z_ULLONG_IMAGINARY
		typedef zullong_imaginary ULLongImaginary;
	#endif

#	ifdef Z_SLLONG_IMAGINARY
		typedef zsllong_imaginary SLLongImaginary;
#	endif

#	if Z_DIALECT_HAS_TYPE(CPP98, WCHAR_T) && Z_IMAGINARY_HAS_TYPE(WCHAR)
		typedef wchar_t Z_IMAGINARY WCharImaginary;
#	endif

#	if Z_DIALECT_HAS_TYPE(CPP20, CHAR8_T) && Z_IMAGINARY_HAS_TYPE(CHAR8)
		typedef char8_t Z_IMAGINARY Char8Imaginary;
#	endif

#	if Z_DIALECT_HAS_TYPE(CPP11, CHAR16_T) && Z_IMAGINARY_HAS_TYPE(CHAR16)
		typedef char16_t Z_IMAGINARY Char16Imaginary;
#	endif

#	if Z_DIALECT_HAS_TYPE(CPP11, CHAR32_T) && Z_IMAGINARY_HAS_TYPE(CHAR32)
		typedef char32_t Char32;
#	endif

#	ifdef Z_FLOAT_IMAGINARY
		typedef zfloat_imaginary FloatImaginary;
#	endif

#	ifdef Z_DOUBLE_IMAGINARY
		typedef zdouble_imaginary DoubleImaginary;
#	endif

#	ifdef Z_LDOUBLE_IMAGINARY
		typedef zldouble_imaginary LDoubleImaginary;
#	endif

#	ifdef Z_FLOAT16_IMAGINARY
		typedef zfloat16_imaginary Float16Imaginary;
#	endif

#	ifdef Z_FLOAT32_IMAGINARY
		typedef zfloat32_imaginary Float32Imaginary;
#	endif

#	ifdef Z_FLOAT64_IMAGINARY
		typedef zfloat64_imaginary FLoat64Imaginary;
#	endif

#	ifdef Z_FLOAT128_IMAGINARY
		typedef zfloat128_imaginary Float128Imaginary;
#	endif

#	ifdef Z_FLOAT32X_IMAGINARY
		typedef zfloat32x_imaginary Float32xImaginary;
#	endif

#	ifdef Z_FLOAT64X_IMAGINARY
		typedef zfloat64x_imaginary Float64xImaginary;
#	endif

#	ifdef Z_FLOAT128X_IMAGINARY
		typedef zfloat128x_imaginary Float128xImaginary;
#	endif

#	ifdef Z_DECIMAL32_IMAGINARY
		typedef zdecimal32_imaginary Decimal32Imaginary;
#	endif

#	ifdef Z_DECIMAL64_IMAGINARY
		typedef zdecimal64_imaginary Decimal64Imaginary;
#	endif

#	ifdef Z_DECIMAL128_IMAGINARY
		typedef zdecimal128_imaginary Decimal128Imaginary;
#	endif

#	ifdef Z_DECIMAL64X_IMAGINARY
		typedef zdecimal64x_imaginary Decimal64xImaginary;
#	endif

#	ifdef Z_DECIMAL128X_IMAGINARY
		typedef zdecimal128x_imaginary Decimal128xImaginary;
#	endif

	// MARK: - Imaginary versions of the fixed-width integral types

#	ifdef Z_UINT8_IMAGINARY
		typedef zuint8_imaginary UInt8Imaginary;
#	endif

#	ifdef Z_SINT8_IMAGINARY
		typedef zsint8_imaginary SInt8Imaginary;
#	endif

#	ifdef Z_UINT16_IMAGINARY
		typedef zuint16_imaginary UInt16Imaginary;
#	endif

#	ifdef Z_SINT16_IMAGINARY
		typedef zsint16_imaginary SInt16Imaginary;
#	endif

#	ifdef Z_UINT24_IMAGINARY
		typedef zuint24_imaginary UInt24Imaginary;
#	endif

#	ifdef Z_SINT24_IMAGINARY
		typedef zsint24_imaginary SInt24Imaginary;
#	endif

#	ifdef Z_UINT32_IMAGINARY
		typedef zuint32_imaginary UInt32Imaginary;
#	endif

#	ifdef Z_SINT32_IMAGINARY
		typedef zsint32_imaginary SInt32Imaginary;
#	endif

#	ifdef Z_UINT40_IMAGINARY
		typedef zuint40_imaginary UInt40Imaginary;
#	endif

#	ifdef Z_SINT40_IMAGINARY
		typedef zsint40_imaginary SInt40Imaginary;
#	endif

#	ifdef Z_UINT48_IMAGINARY
		typedef zuint48_imaginary UInt48Imaginary;
#	endif

#	ifdef Z_SINT48_IMAGINARY
		typedef zsint48_imaginary SInt48Imaginary;
#	endif

#	ifdef Z_UINT56_IMAGINARY
		typedef zuint56_imaginary UInt56Imaginary;
#	endif

#	ifdef Z_SINT56_IMAGINARY
		typedef zsint56_imaginary SInt56Imaginary;
#	endif

#	ifdef Z_UINT64_IMAGINARY
		typedef zuint64_imaginary UInt64Imaginary;
#	endif

#	ifdef Z_SINT64_IMAGINARY
		typedef zsint64_imaginary SInt64Imaginary;
#	endif

#	ifdef Z_UINT128_IMAGINARY
		typedef zuint128_imaginary UInt128Imaginary;
#	endif

#	ifdef Z_SINT128_IMAGINARY
		typedef zsint128_imaginary SInt128Imaginary;
#	endif

	// MARK: - Imaginary versions of the fixed-format real types

#	ifdef Z_BFP16_IMAGINARY
		typedef zbfp16_imaginary BFP16Imaginary;
#	endif

#	ifdef Z_BFP32_IMAGINARY
		typedef zbfp32_imaginary BFP32Imaginary;
#	endif

#	ifdef Z_BFP64_IMAGINARY
		typedef zbfp64_imaginary ZBFP64Imaginary;
#	endif

#	ifdef Z_BFP128_IMAGINARY
		typedef zbfp128_imaginary BFP128Imaginary;
#	endif

#	ifdef Z_DFP32_IMAGINARY
		typedef zdfp32_imaginary DFP32Imaginary;
#	endif

#	ifdef Z_DFP64_IMAGINARY
		typedef zdfp64_imaginary DFP64CImaginary;
#	endif

#	ifdef Z_DFP128_IMAGINARY
		typedef zdfp128_imaginary DFP128Imaginary;
#	endif

#	ifdef Z_X87_DE80_IMAGINARY
		typedef zx87_de80_imaginary x87DE80Imaginary;
#	endif

#	ifdef Z_X87_DE96_IMAGINARY
		typedef zx87_de96_imaginary x87DE96Imaginary;
#	endif

#	ifdef Z_X87_DE128_IMAGINARY
		typedef zx87_de128_imaginary x87DE128Imaginary;
#	endif

#	ifdef Z_IBM_ED_IMAGINARY
		typedef zibm_ed_imaginary IBMEDImaginary;
#	endif

#	ifdef Z_BFLOAT16_IMAGINARY
		typedef zbfloat16_imaginary BFloat16Imaginary;
#	endif
}

#endif /* Z_types_imaginary_HPP */

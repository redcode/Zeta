/* Zeta API - Z/types/complex.h
 ______  ______________  ___
|__   / |  ___|___  ___|/   \
  /  /__|  __|   |  |  /  -  \
 /______|_____|  |__| /__/ \__\
Copyright (C) 2006-2026 Manuel Sainz de Baranda y Goñi.
Released under the terms of the GNU Lesser General Public License v3. */

#ifndef Z_types_complex_HPP
#define Z_types_complex_HPP

#include <Z/types/complex.h>

namespace Zeta {

	// MARK: - Complex versions of the standard types

#	ifdef Z_CHAR_COMPLEX
		typedef zchar_complex CharComplex;
#	endif

#	ifdef Z_UCHAR_COMPLEX
		typedef zuchar_complex UCharComplex;
#	endif

#	ifdef Z_SCHAR_COMPLEX
		typedef zuchar_complex UCharComplex;
#	endif

#	ifdef Z_USHORT_COMPLEX
		typedef zushort_complex UShortComplex;
#	endif

#	ifdef Z_SSHORT_COMPLEX
		typedef zsshort_complex SShortComplex;
#	endif

#	ifdef Z_UINT_COMPLEX
		typedef zuint_complex UIntComplex;
#	endif

#	ifdef Z_COMPLEX_HAS_TYPE(SINT)
		typedef zsint_complex SIntComplex;
#	endif

#	ifdef Z_ULONG_COMPLEX
		typedef zulong_complex ULongComplex;
#	endif

#	ifdef Z_SLONG_COMPLEX
		typedef zslong_complex SLongComplex;
#	endif

#	ifdef Z_ULLONG_COMPLEX
		typedef zullong_complex ULLongComplex;
	#endif

#	ifdef Z_SLLONG_COMPLEX
		typedef zsllong_complex SLLongComplex;
#	endif

#	if Z_DIALECT_HAS_TYPE(CPP98, WCHAR_T) && Z_COMPLEX_HAS_TYPE(WCHAR)
		typedef wchar_t Z_COMPLEX WCharComplex;
#	endif

#	if Z_DIALECT_HAS_TYPE(CPP20, CHAR8_T) && Z_COMPLEX_HAS_TYPE(CHAR8)
		typedef char8_t Z_COMPLEX Char8Complex;
#	endif

#	if Z_DIALECT_HAS_TYPE(CPP11, CHAR16_T) && Z_COMPLEX_HAS_TYPE(CHAR16)
		typedef char16_t Z_COMPLEX Char16Complex;
#	endif

#	if Z_DIALECT_HAS_TYPE(CPP11, CHAR32_T) && Z_COMPLEX_HAS_TYPE(CHAR32)
		typedef char32_t Char32;
#	endif

#	ifdef Z_FLOAT_COMPLEX
		typedef zfloat_complex FloatComplex;
#	endif

#	ifdef Z_DOUBLE_COMPLEX
		typedef zdouble_complex DoubleComplex;
#	endif

#	ifdef Z_LDOUBLE_COMPLEX
		typedef zldouble_complex LDoubleComplex;
#	endif

#	ifdef Z_FLOAT16_COMPLEX
		typedef zfloat16_complex Float16Complex;
#	endif

#	ifdef Z_FLOAT32_COMPLEX
		typedef zfloat32_complex Float32Complex;
#	endif

#	ifdef Z_FLOAT64_COMPLEX
		typedef zfloat64_complex FLoat64Complex;
#	endif

#	ifdef Z_FLOAT128_COMPLEX
		typedef zfloat128_complex Float128Complex;
#	endif

#	ifdef Z_FLOAT32X_COMPLEX
		typedef zfloat32x_complex Float32xComplex;
#	endif

#	ifdef Z_FLOAT64X_COMPLEX
		typedef zfloat64x_complex Float64xComplex;
#	endif

#	ifdef Z_FLOAT128X_COMPLEX
		typedef zfloat128x_complex Float128xComplex;
#	endif

#	ifdef Z_DECIMAL32_COMPLEX
		typedef zdecimal32_complex Decimal32Complex;
#	endif

#	ifdef Z_DECIMAL64_COMPLEX
		typedef zdecimal64_complex Decimal64Complex;
#	endif

#	ifdef Z_DECIMAL128_COMPLEX
		typedef zdecimal128_complex Decimal128Complex;
#	endif

#	ifdef Z_DECIMAL64X_COMPLEX
		typedef zdecimal64x_complex Decimal64xComplex;
#	endif

#	ifdef Z_DECIMAL128X_COMPLEX
		typedef zdecimal128x_complex Decimal128xComplex;
#	endif

	// MARK: - Complex versions of the fixed-width integral types

#	ifdef Z_UINT8_COMPLEX
		typedef zuint8_complex UInt8Complex;
#	endif

#	ifdef Z_SINT8_COMPLEX
		typedef zsint8_complex SInt8Complex;
#	endif

#	ifdef Z_UINT16_COMPLEX
		typedef zuint16_complex UInt16Complex;
#	endif

#	ifdef Z_SINT16_COMPLEX
		typedef zsint16_complex SInt16Complex;
#	endif

#	ifdef Z_UINT24_COMPLEX
		typedef zuint24_complex UInt24Complex;
#	endif

#	ifdef Z_SINT24_COMPLEX
		typedef zsint24_complex SInt24Complex;
#	endif

#	ifdef Z_UINT32_COMPLEX
		typedef zuint32_complex UInt32Complex;
#	endif

#	ifdef Z_SINT32_COMPLEX
		typedef zsint32_complex SInt32Complex;
#	endif

#	ifdef Z_UINT40_COMPLEX
		typedef zuint40_complex UInt40Complex;
#	endif

#	ifdef Z_SINT40_COMPLEX
		typedef zsint40_complex SInt40Complex;
#	endif

#	ifdef Z_UINT48_COMPLEX
		typedef zuint48_complex UInt48Complex;
#	endif

#	ifdef Z_SINT48_COMPLEX
		typedef zsint48_complex SInt48Complex;
#	endif

#	ifdef Z_UINT56_COMPLEX
		typedef zuint56_complex UInt56Complex;
#	endif

#	ifdef Z_SINT56_COMPLEX
		typedef zsint56_complex SInt56Complex;
#	endif

#	ifdef Z_UINT64_COMPLEX
		typedef zuint64_complex UInt64Complex;
#	endif

#	ifdef Z_SINT64_COMPLEX
		typedef zsint64_complex SInt64Complex;
#	endif

#	ifdef Z_UINT128_COMPLEX
		typedef zuint128_complex UInt128Complex;
#	endif

#	ifdef Z_SINT128_COMPLEX
		typedef zsint128_complex SInt128Complex;
#	endif

	// MARK: - Complex versions of the fixed-format real types

#	ifdef Z_BFP16_COMPLEX
		typedef zbfp16_complex BFP16Complex;
#	endif

#	ifdef Z_BFP32_COMPLEX
		typedef zbfp32_complex BFP32Complex;
#	endif

#	ifdef Z_BFP64_COMPLEX
		typedef zbfp64_complex ZBFP64Complex;
#	endif

#	ifdef Z_BFP128_COMPLEX
		typedef zbfp128_complex BFP128Complex;
#	endif

#	ifdef Z_DFP32_COMPLEX
		typedef zdfp32_complex DFP32Complex;
#	endif

#	ifdef Z_DFP64_COMPLEX
		typedef zdfp64_complex DFP64CComplex;
#	endif

#	ifdef Z_DFP128_COMPLEX
		typedef zdfp128_complex DFP128Complex;
#	endif

#	ifdef Z_X87_DE80_COMPLEX
		typedef zx87_de80_complex x87DE80Complex;
#	endif

#	ifdef Z_X87_DE96_COMPLEX
		typedef zx87_de96_complex x87DE96Complex;
#	endif

#	ifdef Z_X87_DE128_COMPLEX
		typedef zx87_de128_complex x87DE128Complex;
#	endif

#	ifdef Z_IBM_ED_COMPLEX
		typedef zibm_ed_complex IBMEDComplex;
#	endif

#	ifdef Z_BFLOAT16_COMPLEX
		typedef zbfloat16_complex BFloat16Complex;
#	endif
}

#endif /* Z_types_complex_HPP */

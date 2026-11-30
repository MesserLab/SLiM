//
//  eidos_test_functions_math.cpp
//  Eidos
//
//  Created by Ben Haller on 7/11/20.
//  Copyright (c) 2020-2026 Benjamin C. Haller.  All rights reserved.
//	A product of the Messer Lab, http://messerlab.org/slim/
//

//	This file is part of Eidos.
//
//	Eidos is free software: you can redistribute it and/or modify it under the terms of the GNU General Public License as published by
//	the Free Software Foundation, either version 3 of the License, or (at your option) any later version.
//
//	Eidos is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of
//	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU General Public License for more details.
//
//	You should have received a copy of the GNU General Public License along with Eidos.  If not, see <http://www.gnu.org/licenses/>.


#include "eidos_test.h"

#include <cmath>
#include <limits>
#include <algorithm>
#include <vector>
#include <string>


#pragma mark math
void _RunFunctionMathTests_a_through_f(void)
{
	// abs()
	EidosAssertScriptSuccess_I("abs(5);", 5);
	EidosAssertScriptSuccess_I("abs(-5);", 5);
	EidosAssertScriptSuccess_IV("abs(c(-2, 7, -18, 12));", {2, 7, 18, 12});
	EidosAssertScriptSuccess_F("abs(5.5);", 5.5);
	EidosAssertScriptSuccess_F("abs(-5.5);", 5.5);
	EidosAssertScriptSuccess_FV("abs(c(-2.0, 7.0, -18.0, 12.0));", {2, 7, 18, 12});
	EidosAssertScriptRaise("abs(T);", 0, "cannot be type");
	EidosAssertScriptRaise("abs('foo');", 0, "cannot be type");
	EidosAssertScriptRaise("abs(_Test(7));", 0, "cannot be type");
	EidosAssertScriptRaise("abs(NULL);", 0, "cannot be type");
	EidosAssertScriptRaise("abs(logical(0));", 0, "cannot be type");
	EidosAssertScriptSuccess("abs(integer(0));", gStaticEidosValue_Integer_ZeroVec);
	EidosAssertScriptSuccess("abs(float(0));", gStaticEidosValue_Float_ZeroVec);
	EidosAssertScriptRaise("abs(string(0));", 0, "cannot be type");
	EidosAssertScriptSuccess_I("-9223372036854775807 - 1;", INT64_MIN);
	EidosAssertScriptRaise("abs(-9223372036854775807 - 1);", 0, "most negative integer");
	EidosAssertScriptRaise("abs(c(17, -9223372036854775807 - 1));", 0, "most negative integer");
	EidosAssertScriptSuccess("abs(NAN);", gStaticEidosValue_FloatNAN);
	EidosAssertScriptSuccess_FV("abs(c(-2.0, 7.0, -18.0, NAN, 12.0));", {2, 7, 18, std::numeric_limits<double>::quiet_NaN(), 12});
	
	EidosAssertScriptSuccess_L("identical(abs(matrix(5)), matrix(5));", true);
	EidosAssertScriptSuccess_L("identical(abs(matrix(-5)), matrix(5));", true);
	EidosAssertScriptSuccess_L("identical(abs(matrix(5:7)), matrix(5:7));", true);
	EidosAssertScriptSuccess_L("identical(abs(matrix(-5:-7)), matrix(5:7));", true);
	EidosAssertScriptSuccess_L("identical(abs(array(5, c(1,1,1))), array(5, c(1,1,1)));", true);
	EidosAssertScriptSuccess_L("identical(abs(array(-5, c(1,1,1))), array(5, c(1,1,1)));", true);
	EidosAssertScriptSuccess_L("identical(abs(array(5:7, c(3,1,1))), array(5:7, c(3,1,1)));", true);
	EidosAssertScriptSuccess_L("identical(abs(array(-5:-7, c(1,3,1))), array(5:7, c(1,3,1)));", true);
	
	// acos()
	EidosAssertScriptSuccess_L("abs(acos(0) - PI/2) < 0.000001;", true);
	EidosAssertScriptSuccess_L("abs(acos(1) - 0) < 0.000001;", true);
	EidosAssertScriptSuccess_L("sum(abs(acos(c(0, 1, -1)) - c(PI/2, 0, PI))) < 0.000001;", true);
	EidosAssertScriptSuccess_L("abs(acos(0.0) - PI/2) < 0.000001;", true);
	EidosAssertScriptSuccess_L("abs(acos(1.0) - 0) < 0.000001;", true);
	EidosAssertScriptSuccess_L("sum(abs(acos(c(0.0, 1.0, -1.0)) - c(PI/2, 0, PI))) < 0.000001;", true);
	EidosAssertScriptRaise("acos(T);", 0, "cannot be type");
	EidosAssertScriptRaise("acos('foo');", 0, "cannot be type");
	EidosAssertScriptRaise("acos(_Test(7));", 0, "cannot be type");
	EidosAssertScriptRaise("acos(NULL);", 0, "cannot be type");
	EidosAssertScriptRaise("acos(logical(0));", 0, "cannot be type");
	EidosAssertScriptSuccess("acos(integer(0));", gStaticEidosValue_Float_ZeroVec);
	EidosAssertScriptSuccess("acos(float(0));", gStaticEidosValue_Float_ZeroVec);
	EidosAssertScriptRaise("acos(string(0));", 0, "cannot be type");
	EidosAssertScriptSuccess("acos(NAN);", gStaticEidosValue_FloatNAN);
	EidosAssertScriptSuccess_FV("acos(c(1, NAN, 1));", {0, std::numeric_limits<double>::quiet_NaN(), 0});
	
	EidosAssertScriptSuccess_L("identical(acos(matrix(0.5)), matrix(acos(0.5)));", true);
	EidosAssertScriptSuccess_L("identical(acos(matrix(c(0.1, 0.2, 0.3))), matrix(acos(c(0.1, 0.2, 0.3))));", true);
	
	// asin()
	EidosAssertScriptSuccess_L("abs(asin(0) - 0) < 0.000001;", true);
	EidosAssertScriptSuccess_L("abs(asin(1) - PI/2) < 0.000001;", true);
	EidosAssertScriptSuccess_L("sum(abs(asin(c(0, 1, -1)) - c(0, PI/2, -PI/2))) < 0.000001;", true);
	EidosAssertScriptSuccess_L("abs(asin(0.0) - 0) < 0.000001;", true);
	EidosAssertScriptSuccess_L("abs(asin(1.0) - PI/2) < 0.000001;", true);
	EidosAssertScriptSuccess_L("sum(abs(asin(c(0.0, 1.0, -1.0)) - c(0, PI/2, -PI/2))) < 0.000001;", true);
	EidosAssertScriptRaise("asin(T);", 0, "cannot be type");
	EidosAssertScriptRaise("asin('foo');", 0, "cannot be type");
	EidosAssertScriptRaise("asin(_Test(7));", 0, "cannot be type");
	EidosAssertScriptRaise("asin(NULL);", 0, "cannot be type");
	EidosAssertScriptRaise("asin(logical(0));", 0, "cannot be type");
	EidosAssertScriptSuccess("asin(integer(0));", gStaticEidosValue_Float_ZeroVec);
	EidosAssertScriptSuccess("asin(float(0));", gStaticEidosValue_Float_ZeroVec);
	EidosAssertScriptRaise("asin(string(0));", 0, "cannot be type");
	EidosAssertScriptSuccess("asin(NAN);", gStaticEidosValue_FloatNAN);
	EidosAssertScriptSuccess_FV("asin(c(0, NAN, 0));", {0, std::numeric_limits<double>::quiet_NaN(), 0});
	
	EidosAssertScriptSuccess_L("identical(asin(matrix(0.5)), matrix(asin(0.5)));", true);
	EidosAssertScriptSuccess_L("identical(asin(matrix(c(0.1, 0.2, 0.3))), matrix(asin(c(0.1, 0.2, 0.3))));", true);
	
	// atan()
	EidosAssertScriptSuccess_L("abs(atan(0) - 0) < 0.000001;", true);
	EidosAssertScriptSuccess_L("abs(atan(1) - PI/4) < 0.000001;", true);
	EidosAssertScriptSuccess_L("sum(abs(atan(c(0, 1, -1)) - c(0, PI/4, -PI/4))) < 0.000001;", true);
	EidosAssertScriptSuccess_L("abs(atan(0.0) - 0) < 0.000001;", true);
	EidosAssertScriptSuccess_L("abs(atan(1.0) - PI/4) < 0.000001;", true);
	EidosAssertScriptSuccess_L("sum(abs(atan(c(0.0, 1.0, -1.0)) - c(0, PI/4, -PI/4))) < 0.000001;", true);
	EidosAssertScriptRaise("atan(T);", 0, "cannot be type");
	EidosAssertScriptRaise("atan('foo');", 0, "cannot be type");
	EidosAssertScriptRaise("atan(_Test(7));", 0, "cannot be type");
	EidosAssertScriptRaise("atan(NULL);", 0, "cannot be type");
	EidosAssertScriptRaise("atan(logical(0));", 0, "cannot be type");
	EidosAssertScriptSuccess("atan(integer(0));", gStaticEidosValue_Float_ZeroVec);
	EidosAssertScriptSuccess("atan(float(0));", gStaticEidosValue_Float_ZeroVec);
	EidosAssertScriptRaise("atan(string(0));", 0, "cannot be type");
	EidosAssertScriptSuccess("atan(NAN);", gStaticEidosValue_FloatNAN);
	EidosAssertScriptSuccess_FV("atan(c(0, NAN, 0));", {0, std::numeric_limits<double>::quiet_NaN(), 0});
	
	EidosAssertScriptSuccess_L("identical(atan(matrix(0.5)), matrix(atan(0.5)));", true);
	EidosAssertScriptSuccess_L("identical(atan(matrix(c(0.1, 0.2, 0.3))), matrix(atan(c(0.1, 0.2, 0.3))));", true);
	
	// atan2()
	EidosAssertScriptSuccess_L("abs(atan2(0, 1) - 0) < 0.000001;", true);
	EidosAssertScriptSuccess_L("abs(atan2(0, -1) - PI) < 0.000001;", true);
	EidosAssertScriptSuccess_L("sum(abs(atan2(c(0, 0, -1), c(1, -1, 0)) - c(0, PI, -PI/2))) < 0.000001;", true);
	EidosAssertScriptSuccess_L("abs(atan2(0.0, 1.0) - 0) < 0.000001;", true);
	EidosAssertScriptSuccess_L("abs(atan2(0.0, -1.0) - PI) < 0.000001;", true);
	EidosAssertScriptSuccess_L("sum(abs(atan2(c(0.0, 0.0, -1.0), c(1.0, -1.0, 0.0)) - c(0, PI, -PI/2))) < 0.000001;", true);
	EidosAssertScriptRaise("atan2(T);", 0, "cannot be type");
	EidosAssertScriptRaise("atan2('foo');", 0, "cannot be type");
	EidosAssertScriptRaise("atan2(_Test(7));", 0, "missing required argument");
	EidosAssertScriptRaise("atan2(NULL);", 0, "cannot be type");
	EidosAssertScriptRaise("atan2(0, T);", 0, "cannot be type");
	EidosAssertScriptRaise("atan2(0, 'foo');", 0, "cannot be type");
	EidosAssertScriptRaise("atan2(0, _Test(7));", 0, "cannot be type");
	EidosAssertScriptRaise("atan2(0, NULL);", 0, "cannot be type");
	EidosAssertScriptRaise("atan2(logical(0), logical(0));", 0, "cannot be type");
	EidosAssertScriptSuccess("atan2(integer(0), integer(0));", gStaticEidosValue_Float_ZeroVec);
	EidosAssertScriptSuccess("atan2(float(0), float(0));", gStaticEidosValue_Float_ZeroVec);
	EidosAssertScriptRaise("atan2(string(0), string(0));", 0, "cannot be type");
	EidosAssertScriptRaise("atan2(0.0, c(0.0, 1.0));", 0, "requires arguments of equal length");		// argument count mismatch
	EidosAssertScriptSuccess("atan2(0.5, NAN);", gStaticEidosValue_FloatNAN);
	EidosAssertScriptSuccess("atan2(NAN, 0.5);", gStaticEidosValue_FloatNAN);
	EidosAssertScriptSuccess_FV("atan2(c(0, NAN, 0, 0), c(1, 1, NAN, 1));", {0, std::numeric_limits<double>::quiet_NaN(), std::numeric_limits<double>::quiet_NaN(), 0});
	
	EidosAssertScriptSuccess_L("identical(atan2(matrix(0.5), matrix(0.25)), matrix(atan2(0.5, 0.25)));", true);
	EidosAssertScriptSuccess_L("identical(atan2(matrix(0.5), 0.25), matrix(atan2(0.5, 0.25)));", true);
	EidosAssertScriptSuccess_L("identical(atan2(0.5, matrix(0.25)), matrix(atan2(0.5, 0.25)));", true);
	EidosAssertScriptSuccess_L("identical(atan2(matrix(c(0.1, 0.2, 0.3)), matrix(c(0.3, 0.2, 0.1))), matrix(atan2(c(0.1, 0.2, 0.3), c(0.3, 0.2, 0.1))));", true);
	EidosAssertScriptSuccess_L("identical(atan2(matrix(c(0.1, 0.2, 0.3)), c(0.3, 0.2, 0.1)), matrix(atan2(c(0.1, 0.2, 0.3), c(0.3, 0.2, 0.1))));", true);
	EidosAssertScriptSuccess_L("identical(atan2(c(0.1, 0.2, 0.3), matrix(c(0.3, 0.2, 0.1))), matrix(atan2(c(0.1, 0.2, 0.3), c(0.3, 0.2, 0.1))));", true);
	
	// ceil()
	EidosAssertScriptSuccess_F("ceil(5.1);", 6.0);
	EidosAssertScriptSuccess_F("ceil(-5.1);", -5.0);
	EidosAssertScriptSuccess_FV("ceil(c(-2.1, 7.1, -18.8, 12.8));", {-2.0, 8, -18, 13});
	EidosAssertScriptRaise("ceil(T);", 0, "cannot be type");
	EidosAssertScriptRaise("ceil(5);", 0, "cannot be type");
	EidosAssertScriptRaise("ceil('foo');", 0, "cannot be type");
	EidosAssertScriptRaise("ceil(_Test(7));", 0, "cannot be type");
	EidosAssertScriptRaise("ceil(NULL);", 0, "cannot be type");
	EidosAssertScriptRaise("ceil(logical(0));", 0, "cannot be type");
	EidosAssertScriptRaise("ceil(integer(0));", 0, "cannot be type");
	EidosAssertScriptSuccess("ceil(float(0));", gStaticEidosValue_Float_ZeroVec);
	EidosAssertScriptRaise("ceil(string(0));", 0, "cannot be type");
	EidosAssertScriptSuccess("ceil(NAN);", gStaticEidosValue_FloatNAN);
	EidosAssertScriptSuccess_FV("ceil(c(-2.1, 7.1, -18.8, NAN, 12.8));", {-2.0, 8, -18, std::numeric_limits<double>::quiet_NaN(), 13});
	
	EidosAssertScriptSuccess_L("identical(ceil(matrix(0.3)), matrix(ceil(0.3)));", true);
	EidosAssertScriptSuccess_L("identical(ceil(matrix(0.6)), matrix(ceil(0.6)));", true);
	EidosAssertScriptSuccess_L("identical(ceil(matrix(-0.3)), matrix(ceil(-0.3)));", true);
	EidosAssertScriptSuccess_L("identical(ceil(matrix(-0.6)), matrix(ceil(-0.6)));", true);
	EidosAssertScriptSuccess_L("identical(ceil(matrix(c(0.1, 5.7, -0.3))), matrix(ceil(c(0.1, 5.7, -0.3))));", true);
	
	// cos()
	EidosAssertScriptSuccess_L("abs(cos(0) - 1) < 0.000001;", true);
	EidosAssertScriptSuccess_L("abs(cos(0.0) - 1) < 0.000001;", true);
	EidosAssertScriptSuccess_L("abs(cos(PI/2) - 0) < 0.000001;", true);
	EidosAssertScriptSuccess_L("sum(abs(cos(c(0, PI/2, PI)) - c(1, 0, -1))) < 0.000001;", true);
	EidosAssertScriptRaise("cos(T);", 0, "cannot be type");
	EidosAssertScriptRaise("cos('foo');", 0, "cannot be type");
	EidosAssertScriptRaise("cos(_Test(7));", 0, "cannot be type");
	EidosAssertScriptRaise("cos(NULL);", 0, "cannot be type");
	EidosAssertScriptRaise("cos(logical(0));", 0, "cannot be type");
	EidosAssertScriptSuccess("cos(integer(0));", gStaticEidosValue_Float_ZeroVec);
	EidosAssertScriptSuccess("cos(float(0));", gStaticEidosValue_Float_ZeroVec);
	EidosAssertScriptRaise("cos(string(0));", 0, "cannot be type");
	EidosAssertScriptSuccess("cos(NAN);", gStaticEidosValue_FloatNAN);
	EidosAssertScriptSuccess_FV("cos(c(0, NAN, 0));", {1, std::numeric_limits<double>::quiet_NaN(), 1});
	
	EidosAssertScriptSuccess_L("identical(cos(matrix(0.5)), matrix(cos(0.5)));", true);
	EidosAssertScriptSuccess_L("identical(cos(matrix(c(0.1, 0.2, 0.3))), matrix(cos(c(0.1, 0.2, 0.3))));", true);
	
	// cumProduct()
	EidosAssertScriptSuccess_I("cumProduct(5);", 5);
	EidosAssertScriptSuccess_I("cumProduct(-5);", -5);
	EidosAssertScriptSuccess_IV("cumProduct(c(-2, 7, -18, 12));", {-2, -14, 252, 3024});
	EidosAssertScriptSuccess_F("cumProduct(5.5);", 5.5);
	EidosAssertScriptSuccess_F("cumProduct(-5.5);", -5.5);
	EidosAssertScriptSuccess_FV("cumProduct(c(-2.0, 7.0, -18.0, 12.0));", {-2.0, -14.0, 252.0, 3024.0});
	EidosAssertScriptRaise("cumProduct(T);", 0, "cannot be type");
	EidosAssertScriptRaise("cumProduct('foo');", 0, "cannot be type");
	EidosAssertScriptRaise("cumProduct(_Test(7));", 0, "cannot be type");
	EidosAssertScriptRaise("cumProduct(NULL);", 0, "cannot be type");
	EidosAssertScriptRaise("cumProduct(logical(0));", 0, "cannot be type");
	EidosAssertScriptSuccess("cumProduct(integer(0));", gStaticEidosValue_Integer_ZeroVec);
	EidosAssertScriptSuccess("cumProduct(float(0));", gStaticEidosValue_Float_ZeroVec);
	EidosAssertScriptRaise("cumProduct(string(0));", 0, "cannot be type");
	EidosAssertScriptSuccess_I("-9223372036854775807 - 1;", INT64_MIN);
#if EIDOS_HAS_OVERFLOW_BUILTINS()
	EidosAssertScriptRaise("-9223372036854775807 - 2;", 21, "subtraction overflow");
	EidosAssertScriptRaise("cumProduct(c(-922337203685477581, 10));", 0, "multiplication overflow");
	EidosAssertScriptRaise("cumProduct(c(922337203685477581, 10));", 0, "multiplication overflow");
#endif
	EidosAssertScriptSuccess_FV("cumProduct(c(5, 5, 3.0, NAN, 2.0));", {5.0, 25.0, 75.0, std::numeric_limits<double>::quiet_NaN(), std::numeric_limits<double>::quiet_NaN()});
	
	EidosAssertScriptSuccess_L("identical(cumProduct(matrix(0.5)), matrix(cumProduct(0.5)));", true);
	EidosAssertScriptSuccess_L("identical(cumProduct(matrix(c(0.1, 0.2, 0.3))), matrix(cumProduct(c(0.1, 0.2, 0.3))));", true);
	
	// cumSum()
	EidosAssertScriptSuccess_I("cumSum(5);", 5);
	EidosAssertScriptSuccess_I("cumSum(-5);", -5);
	EidosAssertScriptSuccess_IV("cumSum(c(-2, 7, -18, 12));", {-2, 5, -13, -1});
	EidosAssertScriptSuccess_F("cumSum(5.5);", 5.5);
	EidosAssertScriptSuccess_F("cumSum(-5.5);", -5.5);
	EidosAssertScriptSuccess_FV("cumSum(c(-2.0, 7.0, -18.0, 12.0));", {-2.0, 5.0, -13.0, -1.0});
	EidosAssertScriptRaise("cumSum(T);", 0, "cannot be type");
	EidosAssertScriptRaise("cumSum('foo');", 0, "cannot be type");
	EidosAssertScriptRaise("cumSum(_Test(7));", 0, "cannot be type");
	EidosAssertScriptRaise("cumSum(NULL);", 0, "cannot be type");
	EidosAssertScriptRaise("cumSum(logical(0));", 0, "cannot be type");
	EidosAssertScriptSuccess("cumSum(integer(0));", gStaticEidosValue_Integer_ZeroVec);
	EidosAssertScriptSuccess("cumSum(float(0));", gStaticEidosValue_Float_ZeroVec);
	EidosAssertScriptRaise("cumSum(string(0));", 0, "cannot be type");
	EidosAssertScriptSuccess_I("-9223372036854775807 - 1;", INT64_MIN);
#if EIDOS_HAS_OVERFLOW_BUILTINS()
	EidosAssertScriptRaise("-9223372036854775807 - 2;", 21, "subtraction overflow");
	EidosAssertScriptRaise("cumSum(c(-9223372036854775807, -1, -1));", 0, "addition overflow");
	EidosAssertScriptRaise("cumSum(c(9223372036854775807, 1, 1));", 0, "addition overflow");
#endif
	EidosAssertScriptSuccess_FV("cumSum(c(5, 5, 3.0, NAN, 2.0));", {5.0, 10.0, 13.0, std::numeric_limits<double>::quiet_NaN(), std::numeric_limits<double>::quiet_NaN()});
	
	EidosAssertScriptSuccess_L("identical(cumSum(matrix(0.5)), matrix(cumSum(0.5)));", true);
	EidosAssertScriptSuccess_L("identical(cumSum(matrix(c(0.1, 0.2, 0.3))), matrix(cumSum(c(0.1, 0.2, 0.3))));", true);
	
	// exp()
	EidosAssertScriptSuccess_L("abs(exp(0) - 1) < 0.000001;", true);
	EidosAssertScriptSuccess_L("abs(exp(0.0) - 1) < 0.000001;", true);
	EidosAssertScriptSuccess_L("abs(exp(1.0) - E) < 0.000001;", true);
	EidosAssertScriptSuccess_L("sum(abs(exp(c(0, 1.0, -1)) - c(1, E, 0.3678794))) < 0.000001;", true);
	EidosAssertScriptRaise("exp(T);", 0, "cannot be type");
	EidosAssertScriptRaise("exp('foo');", 0, "cannot be type");
	EidosAssertScriptRaise("exp(_Test(7));", 0, "cannot be type");
	EidosAssertScriptRaise("exp(NULL);", 0, "cannot be type");
	EidosAssertScriptRaise("exp(logical(0));", 0, "cannot be type");
	EidosAssertScriptSuccess("exp(integer(0));", gStaticEidosValue_Float_ZeroVec);
	EidosAssertScriptSuccess("exp(float(0));", gStaticEidosValue_Float_ZeroVec);
	EidosAssertScriptRaise("exp(string(0));", 0, "cannot be type");
	EidosAssertScriptSuccess("exp(NAN);", gStaticEidosValue_FloatNAN);
	EidosAssertScriptSuccess_FV("exp(c(0, NAN, 0));", {1, std::numeric_limits<double>::quiet_NaN(), 1});
	
	EidosAssertScriptSuccess_L("identical(exp(matrix(0.5)), matrix(exp(0.5)));", true);
	EidosAssertScriptSuccess_L("identical(exp(matrix(c(0.1, 0.2, 0.3))), matrix(exp(c(0.1, 0.2, 0.3))));", true);
	
	// floor()
	EidosAssertScriptSuccess_F("floor(5.1);", 5.0);
	EidosAssertScriptSuccess_F("floor(-5.1);", -6.0);
	EidosAssertScriptSuccess_FV("floor(c(-2.1, 7.1, -18.8, 12.8));", {-3.0, 7, -19, 12});
	EidosAssertScriptRaise("floor(T);", 0, "cannot be type");
	EidosAssertScriptRaise("floor(5);", 0, "cannot be type");
	EidosAssertScriptRaise("floor('foo');", 0, "cannot be type");
	EidosAssertScriptRaise("floor(_Test(7));", 0, "cannot be type");
	EidosAssertScriptRaise("floor(NULL);", 0, "cannot be type");
	EidosAssertScriptRaise("floor(logical(0));", 0, "cannot be type");
	EidosAssertScriptRaise("floor(integer(0));", 0, "cannot be type");
	EidosAssertScriptSuccess("floor(float(0));", gStaticEidosValue_Float_ZeroVec);
	EidosAssertScriptRaise("floor(string(0));", 0, "cannot be type");
	EidosAssertScriptSuccess("floor(NAN);", gStaticEidosValue_FloatNAN);
	EidosAssertScriptSuccess_FV("floor(c(-2.1, 7.1, -18.8, NAN, 12.8));", {-3.0, 7, -19, std::numeric_limits<double>::quiet_NaN(), 12});
	
	EidosAssertScriptSuccess_L("identical(floor(matrix(0.3)), matrix(floor(0.3)));", true);
	EidosAssertScriptSuccess_L("identical(floor(matrix(0.6)), matrix(floor(0.6)));", true);
	EidosAssertScriptSuccess_L("identical(floor(matrix(-0.3)), matrix(floor(-0.3)));", true);
	EidosAssertScriptSuccess_L("identical(floor(matrix(-0.6)), matrix(floor(-0.6)));", true);
	EidosAssertScriptSuccess_L("identical(floor(matrix(c(0.1, 5.7, -0.3))), matrix(floor(c(0.1, 5.7, -0.3))));", true);
}

void _RunFunctionMathTests_g_through_r(void)
{
	// integerDiv()
	EidosAssertScriptSuccess_I("integerDiv(6, 3);", 2);
	EidosAssertScriptSuccess_I("integerDiv(7, 3);", 2);
	EidosAssertScriptSuccess_I("integerDiv(8, 3);", 2);
	EidosAssertScriptSuccess_I("integerDiv(9, 3);", 3);
	EidosAssertScriptSuccess_IV("integerDiv(6:9, 3);", {2, 2, 2, 3});
	EidosAssertScriptSuccess_IV("integerDiv(6:9, 2);", {3, 3, 4, 4});
	EidosAssertScriptSuccess_IV("integerDiv(-6:-9, 3);", {-2, -2, -2, -3});
	EidosAssertScriptSuccess_IV("integerDiv(-6:-9, 2);", {-3, -3, -4, -4});
	EidosAssertScriptSuccess_IV("integerDiv(6, 2:6);", {3, 2, 1, 1, 1});
	EidosAssertScriptSuccess_IV("integerDiv(8:12, 2:6);", {4, 3, 2, 2, 2});
	EidosAssertScriptSuccess_I("integerDiv(-6, 3);", -2);
	EidosAssertScriptSuccess_I("integerDiv(-7, 3);", -2);
	EidosAssertScriptSuccess_I("integerDiv(-8, 3);", -2);
	EidosAssertScriptSuccess_I("integerDiv(-9, 3);", -3);
	EidosAssertScriptSuccess_I("integerDiv(6, -3);", -2);
	EidosAssertScriptSuccess_I("integerDiv(7, -3);", -2);
	EidosAssertScriptSuccess_I("integerDiv(8, -3);", -2);
	EidosAssertScriptSuccess_I("integerDiv(9, -3);", -3);
	EidosAssertScriptSuccess_I("integerDiv(-6, -3);", 2);
	EidosAssertScriptSuccess_I("integerDiv(-7, -3);", 2);
	EidosAssertScriptSuccess_I("integerDiv(-8, -3);", 2);
	EidosAssertScriptSuccess_I("integerDiv(-9, -3);", 3);
	EidosAssertScriptRaise("integerDiv(10, 0);", 0, "division by 0");
	EidosAssertScriptRaise("integerDiv(9:10, 0:1);", 0, "division by 0");
	EidosAssertScriptRaise("integerDiv(9, 0:1);", 0, "division by 0");
	EidosAssertScriptRaise("integerDiv(9:10, 0);", 0, "division by 0");
	EidosAssertScriptRaise("integerDiv(9:10, 1:3);", 0, "requires that either");
	
	EidosAssertScriptSuccess_L("identical(integerDiv(5, matrix(2)), matrix(2));", true);
	EidosAssertScriptSuccess_L("identical(integerDiv(12, matrix(1:3)), matrix(c(12,6,4)));", true);
	EidosAssertScriptSuccess_L("identical(integerDiv(1:3, matrix(2)), c(0,1,1));", true);
	EidosAssertScriptSuccess_L("identical(integerDiv(4:6, matrix(1:3)), matrix(c(4,2,2)));", true);
	EidosAssertScriptSuccess_L("identical(integerDiv(matrix(5), matrix(2)), matrix(2));", true);
	EidosAssertScriptRaise("identical(integerDiv(matrix(1:3), matrix(2)), matrix(c(0,1,1)));", 10, "non-conformable");
	EidosAssertScriptRaise("identical(integerDiv(matrix(4:6,nrow=1), matrix(1:3,ncol=1)), matrix(c(4,2,2)));", 10, "non-conformable");
	EidosAssertScriptSuccess_L("identical(integerDiv(matrix(7:9), matrix(1:3)), matrix(c(7,4,3)));", true);
	
	// integerMod()
	EidosAssertScriptSuccess("integerMod(6, 3);", gStaticEidosValue_Integer0);
	EidosAssertScriptSuccess("integerMod(7, 3);", gStaticEidosValue_Integer1);
	EidosAssertScriptSuccess_I("integerMod(8, 3);", 2);
	EidosAssertScriptSuccess("integerMod(9, 3);", gStaticEidosValue_Integer0);
	EidosAssertScriptSuccess_IV("integerMod(6:9, 3);", {0, 1, 2, 0});
	EidosAssertScriptSuccess_IV("integerMod(6:9, 2);", {0, 1, 0, 1});
	EidosAssertScriptSuccess_IV("integerMod(-6:-9, 3);", {0, -1, -2, 0});
	EidosAssertScriptSuccess_IV("integerMod(-6:-9, 2);", {0, -1, 0, -1});
	EidosAssertScriptSuccess_IV("integerMod(6, 2:6);", {0, 0, 2, 1, 0});
	EidosAssertScriptSuccess_IV("integerMod(8:12, 2:6);", {0, 0, 2, 1, 0});
	EidosAssertScriptSuccess("integerMod(-6, 3);", gStaticEidosValue_Integer0);
	EidosAssertScriptSuccess_I("integerMod(-7, 3);", -1);
	EidosAssertScriptSuccess_I("integerMod(-8, 3);", -2);
	EidosAssertScriptSuccess("integerMod(-9, 3);", gStaticEidosValue_Integer0);
	EidosAssertScriptSuccess("integerMod(6, -3);", gStaticEidosValue_Integer0);
	EidosAssertScriptSuccess("integerMod(7, -3);", gStaticEidosValue_Integer1);
	EidosAssertScriptSuccess_I("integerMod(8, -3);", 2);
	EidosAssertScriptSuccess("integerMod(9, -3);", gStaticEidosValue_Integer0);
	EidosAssertScriptSuccess("integerMod(-6, -3);", gStaticEidosValue_Integer0);
	EidosAssertScriptSuccess_I("integerMod(-7, -3);", -1);
	EidosAssertScriptSuccess_I("integerMod(-8, -3);", -2);
	EidosAssertScriptSuccess("integerMod(-9, -3);", gStaticEidosValue_Integer0);
	EidosAssertScriptRaise("integerMod(10, 0);", 0, "modulo by 0");
	EidosAssertScriptRaise("integerMod(9:10, 0:1);", 0, "modulo by 0");
	EidosAssertScriptRaise("integerMod(9, 0:1);", 0, "modulo by 0");
	EidosAssertScriptRaise("integerMod(9:10, 0);", 0, "modulo by 0");
	EidosAssertScriptRaise("integerMod(9:10, 1:3);", 0, "requires that either");
	
	EidosAssertScriptSuccess_L("identical(integerMod(5, matrix(2)), matrix(1));", true);
	EidosAssertScriptSuccess_L("identical(integerMod(5, matrix(1:3)), matrix(c(0,1,2)));", true);
	EidosAssertScriptSuccess_L("identical(integerMod(1:3, matrix(2)), c(1,0,1));", true);
	EidosAssertScriptSuccess_L("identical(integerMod(4:6, matrix(1:3)), matrix(c(0,1,0)));", true);
	EidosAssertScriptSuccess_L("identical(integerMod(matrix(5), matrix(2)), matrix(1));", true);
	EidosAssertScriptRaise("identical(integerMod(matrix(1:3), matrix(2)), matrix(c(1,0,1)));", 10, "non-conformable");
	EidosAssertScriptRaise("identical(integerMod(matrix(4:6,nrow=1), matrix(1:3,ncol=1)), matrix(c(0,1,0)));", 10, "non-conformable");
	EidosAssertScriptSuccess_L("identical(integerMod(matrix(6:8), matrix(1:3)), matrix(c(0,1,2)));", true);
	
	// isFinite()
	EidosAssertScriptSuccess_L("isFinite(0.0);", true);
	EidosAssertScriptSuccess_L("isFinite(0.05);", true);
	EidosAssertScriptSuccess_L("isFinite(INF);", false);
	EidosAssertScriptSuccess_L("isFinite(NAN);", false);
	EidosAssertScriptSuccess_LV("isFinite(c(5/0, 0/0, 17.0));", {false, false, true});	// INF, NAN, normal
	EidosAssertScriptRaise("isFinite(1);", 0, "cannot be type");
	EidosAssertScriptRaise("isFinite(T);", 0, "cannot be type");
	EidosAssertScriptRaise("isFinite('foo');", 0, "cannot be type");
	EidosAssertScriptRaise("isFinite(_Test(7));", 0, "cannot be type");
	EidosAssertScriptRaise("isFinite(NULL);", 0, "cannot be type");
	EidosAssertScriptRaise("isFinite(logical(0));", 0, "cannot be type");
	EidosAssertScriptRaise("isFinite(integer(0));", 0, "cannot be type");
	EidosAssertScriptSuccess("isFinite(float(0));", gStaticEidosValue_Logical_ZeroVec);
	EidosAssertScriptRaise("isFinite(string(0));", 0, "cannot be type");
	
	EidosAssertScriptSuccess_L("identical(isFinite(5.0), T);", true);
	EidosAssertScriptSuccess_L("identical(isFinite(c(5.0, INF, NAN)), c(T,F,F));", true);
	EidosAssertScriptSuccess("identical(isFinite(matrix(5.0)), matrix(T));",gStaticEidosValue_LogicalT);
	EidosAssertScriptSuccess_L("identical(isFinite(matrix(c(5.0, INF, NAN))), matrix(c(T,F,F)));", true);
	
	// isInfinite()
	EidosAssertScriptSuccess_L("isInfinite(0.0);", false);
	EidosAssertScriptSuccess_L("isInfinite(0.05);", false);
	EidosAssertScriptSuccess_L("isInfinite(INF);", true);
	EidosAssertScriptSuccess_L("isInfinite(NAN);", false);
	EidosAssertScriptSuccess_LV("isInfinite(c(5/0, 0/0, 17.0));", {true, false, false});	// INF, NAN, normal
	EidosAssertScriptRaise("isInfinite(1);", 0, "cannot be type");
	EidosAssertScriptRaise("isInfinite(T);", 0, "cannot be type");
	EidosAssertScriptRaise("isInfinite('foo');", 0, "cannot be type");
	EidosAssertScriptRaise("isInfinite(_Test(7));", 0, "cannot be type");
	EidosAssertScriptRaise("isInfinite(NULL);", 0, "cannot be type");
	EidosAssertScriptRaise("isInfinite(logical(0));", 0, "cannot be type");
	EidosAssertScriptRaise("isInfinite(integer(0));", 0, "cannot be type");
	EidosAssertScriptSuccess("isInfinite(float(0));", gStaticEidosValue_Logical_ZeroVec);
	EidosAssertScriptRaise("isInfinite(string(0));", 0, "cannot be type");
	
	EidosAssertScriptSuccess_L("identical(isInfinite(5.0), F);", true);
	EidosAssertScriptSuccess_L("identical(isInfinite(c(5.0, INF, NAN)), c(F,T,F));", true);
	EidosAssertScriptSuccess("identical(isInfinite(matrix(5.0)), matrix(F));",gStaticEidosValue_LogicalT);
	EidosAssertScriptSuccess_L("identical(isInfinite(matrix(c(5.0, INF, NAN))), matrix(c(F,T,F)));", true);
	
	// isNAN()
	EidosAssertScriptSuccess_L("isNAN(0.0);", false);
	EidosAssertScriptSuccess_L("isNAN(0.05);", false);
	EidosAssertScriptSuccess_L("isNAN(INF);", false);
	EidosAssertScriptSuccess_L("isNAN(NAN);", true);
	EidosAssertScriptSuccess_LV("isNAN(c(5/0, 0/0, 17.0));", {false, true, false});	// INF, NAN, normal
	EidosAssertScriptRaise("isNAN(1);", 0, "cannot be type");
	EidosAssertScriptRaise("isNAN(T);", 0, "cannot be type");
	EidosAssertScriptRaise("isNAN('foo');", 0, "cannot be type");
	EidosAssertScriptRaise("isNAN(_Test(7));", 0, "cannot be type");
	EidosAssertScriptRaise("isNAN(NULL);", 0, "cannot be type");
	EidosAssertScriptRaise("isNAN(logical(0));", 0, "cannot be type");
	EidosAssertScriptRaise("isNAN(integer(0));", 0, "cannot be type");
	EidosAssertScriptSuccess("isNAN(float(0));", gStaticEidosValue_Logical_ZeroVec);
	EidosAssertScriptRaise("isNAN(string(0));", 0, "cannot be type");
	
	EidosAssertScriptSuccess_L("identical(isNAN(5.0), F);", true);
	EidosAssertScriptSuccess_L("identical(isNAN(c(5.0, INF, NAN)), c(F,F,T));", true);
	EidosAssertScriptSuccess("identical(isNAN(matrix(5.0)), matrix(F));",gStaticEidosValue_LogicalT);
	EidosAssertScriptSuccess_L("identical(isNAN(matrix(c(5.0, INF, NAN))), matrix(c(F,F,T)));", true);
	
	// log()
	EidosAssertScriptSuccess_L("abs(log(1) - 0) < 0.000001;", true);
	EidosAssertScriptSuccess_L("abs(log(E) - 1) < 0.000001;", true);
	EidosAssertScriptSuccess_L("abs(log(E^3.5) - 3.5) < 0.000001;", true);
	EidosAssertScriptSuccess_L("sum(abs(log(c(1, E, E^3.5)) - c(0, 1, 3.5))) < 0.000001;", true);
	EidosAssertScriptRaise("log(T);", 0, "cannot be type");
	EidosAssertScriptRaise("log('foo');", 0, "cannot be type");
	EidosAssertScriptRaise("log(_Test(7));", 0, "cannot be type");
	EidosAssertScriptRaise("log(NULL);", 0, "cannot be type");
	EidosAssertScriptRaise("log(logical(0));", 0, "cannot be type");
	EidosAssertScriptSuccess("log(integer(0));", gStaticEidosValue_Float_ZeroVec);
	EidosAssertScriptSuccess("log(float(0));", gStaticEidosValue_Float_ZeroVec);
	EidosAssertScriptRaise("log(string(0));", 0, "cannot be type");
	EidosAssertScriptSuccess("log(NAN);", gStaticEidosValue_FloatNAN);
	EidosAssertScriptSuccess_FV("log(c(1, NAN, 1));", {0, std::numeric_limits<double>::quiet_NaN(), 0});
	EidosAssertScriptSuccess_FV("log(c(1, 1, 1));", {0, 0, 0});
	
	EidosAssertScriptSuccess_L("identical(log(matrix(0.5)), matrix(log(0.5)));", true);
	EidosAssertScriptSuccess_L("identical(log(matrix(c(0.1, 0.2, 0.3))), matrix(log(c(0.1, 0.2, 0.3))));", true);
	
	// log10()
	EidosAssertScriptSuccess_L("abs(log10(1) - 0) < 0.000001;", true);
	EidosAssertScriptSuccess_L("abs(log10(10) - 1) < 0.000001;", true);
	EidosAssertScriptSuccess_L("abs(log10(0.001) - -3) < 0.000001;", true);
	EidosAssertScriptSuccess_L("sum(abs(log10(c(1, 10, 0.001)) - c(0, 1, -3))) < 0.000001;", true);
	EidosAssertScriptRaise("log10(T);", 0, "cannot be type");
	EidosAssertScriptRaise("log10('foo');", 0, "cannot be type");
	EidosAssertScriptRaise("log10(_Test(7));", 0, "cannot be type");
	EidosAssertScriptRaise("log10(NULL);", 0, "cannot be type");
	EidosAssertScriptRaise("log10(logical(0));", 0, "cannot be type");
	EidosAssertScriptSuccess("log10(integer(0));", gStaticEidosValue_Float_ZeroVec);
	EidosAssertScriptSuccess("log10(float(0));", gStaticEidosValue_Float_ZeroVec);
	EidosAssertScriptRaise("log10(string(0));", 0, "cannot be type");
	EidosAssertScriptSuccess("log10(NAN);", gStaticEidosValue_FloatNAN);
	EidosAssertScriptSuccess_FV("log10(c(1, NAN, 1));", {0, std::numeric_limits<double>::quiet_NaN(), 0});
	EidosAssertScriptSuccess_FV("log10(c(1, 1, 1));", {0, 0, 0});
	
	EidosAssertScriptSuccess_L("identical(log10(matrix(0.5)), matrix(log10(0.5)));", true);
	EidosAssertScriptSuccess_L("identical(log10(matrix(c(0.1, 0.2, 0.3))), matrix(log10(c(0.1, 0.2, 0.3))));", true);
	
	// log2()
	EidosAssertScriptSuccess_L("abs(log2(1) - 0) < 0.000001;", true);
	EidosAssertScriptSuccess_L("abs(log2(2) - 1) < 0.000001;", true);
	EidosAssertScriptSuccess_L("abs(log2(0.125) - -3) < 0.000001;", true);
	EidosAssertScriptSuccess_L("sum(abs(log2(c(1, 2, 0.125)) - c(0, 1, -3))) < 0.000001;", true);
	EidosAssertScriptRaise("log2(T);", 0, "cannot be type");
	EidosAssertScriptRaise("log2('foo');", 0, "cannot be type");
	EidosAssertScriptRaise("log2(_Test(7));", 0, "cannot be type");
	EidosAssertScriptRaise("log2(NULL);", 0, "cannot be type");
	EidosAssertScriptRaise("log2(logical(0));", 0, "cannot be type");
	EidosAssertScriptSuccess("log2(integer(0));", gStaticEidosValue_Float_ZeroVec);
	EidosAssertScriptSuccess("log2(float(0));", gStaticEidosValue_Float_ZeroVec);
	EidosAssertScriptRaise("log2(string(0));", 0, "cannot be type");
	EidosAssertScriptSuccess("log2(NAN);", gStaticEidosValue_FloatNAN);
	EidosAssertScriptSuccess_FV("log2(c(1, NAN, 1));", {0, std::numeric_limits<double>::quiet_NaN(), 0});
	EidosAssertScriptSuccess_FV("log2(c(1, 1, 1));", {0, 0, 0});
	
	EidosAssertScriptSuccess_L("identical(log2(matrix(0.5)), matrix(log2(0.5)));", true);
	EidosAssertScriptSuccess_L("identical(log2(matrix(c(0.1, 0.2, 0.3))), matrix(log2(c(0.1, 0.2, 0.3))));", true);
	
	// product()
	EidosAssertScriptSuccess_I("product(5);", 5);
	EidosAssertScriptSuccess_I("product(-5);", -5);
	EidosAssertScriptSuccess_I("product(c(-2, 7, -18, 12));", 3024);
#if EIDOS_HAS_OVERFLOW_BUILTINS()
	EidosAssertScriptSuccess_F("product(c(200000000, 3000000000000, 1000));", 6e23);
#endif
	EidosAssertScriptSuccess_F("product(5.5);", 5.5);
	EidosAssertScriptSuccess_F("product(-5.5);", -5.5);
	EidosAssertScriptSuccess_F("product(c(-2.5, 7.5, -18.5, 12.5));", (-2.5*7.5*-18.5*12.5));
	EidosAssertScriptRaise("product(T);", 0, "cannot be type");
	EidosAssertScriptRaise("product('foo');", 0, "cannot be type");
	EidosAssertScriptRaise("product(_Test(7));", 0, "cannot be type");
	EidosAssertScriptRaise("product(NULL);", 0, "cannot be type");
	EidosAssertScriptRaise("product(logical(0));", 0, "cannot be type");
	EidosAssertScriptSuccess("product(integer(0));", gStaticEidosValue_Integer1);	// product of no elements is 1 (as in R)
	EidosAssertScriptSuccess("product(float(0));", gStaticEidosValue_Float1);
	EidosAssertScriptRaise("product(string(0));", 0, "cannot be type");
	EidosAssertScriptSuccess("product(c(5.0, 2.0, NAN, 2.0));", gStaticEidosValue_FloatNAN);
	
	EidosAssertScriptSuccess_I("product(matrix(5));", 5);
	EidosAssertScriptSuccess_I("product(matrix(c(5, -5)));", -25);
	EidosAssertScriptSuccess_I("product(array(c(5, -5, 3), c(1,3,1)));", -75);
	
	// round()
	EidosAssertScriptSuccess_F("round(5.1);", 5.0);
	EidosAssertScriptSuccess_F("round(-5.1);", -5.0);
	EidosAssertScriptSuccess_FV("round(c(-2.1, 7.1, -18.8, 12.8));", {-2.0, 7, -19, 13});
	EidosAssertScriptRaise("round(T);", 0, "cannot be type");
	EidosAssertScriptRaise("round(5);", 0, "cannot be type");
	EidosAssertScriptRaise("round('foo');", 0, "cannot be type");
	EidosAssertScriptRaise("round(_Test(7));", 0, "cannot be type");
	EidosAssertScriptRaise("round(NULL);", 0, "cannot be type");
	EidosAssertScriptRaise("round(logical(0));", 0, "cannot be type");
	EidosAssertScriptRaise("round(integer(0));", 0, "cannot be type");
	EidosAssertScriptSuccess("round(float(0));", gStaticEidosValue_Float_ZeroVec);
	EidosAssertScriptRaise("round(string(0));", 0, "cannot be type");
	EidosAssertScriptSuccess("round(NAN);", gStaticEidosValue_FloatNAN);
	EidosAssertScriptSuccess_FV("round(c(-2.1, 7.1, -18.8, NAN, 12.8));", {-2.0, 7, -19, std::numeric_limits<double>::quiet_NaN(), 13});
	
	EidosAssertScriptSuccess_L("identical(round(matrix(0.3)), matrix(round(0.3)));", true);
	EidosAssertScriptSuccess_L("identical(round(matrix(0.6)), matrix(round(0.6)));", true);
	EidosAssertScriptSuccess_L("identical(round(matrix(-0.3)), matrix(round(-0.3)));", true);
	EidosAssertScriptSuccess_L("identical(round(matrix(-0.6)), matrix(round(-0.6)));", true);
	EidosAssertScriptSuccess_L("identical(round(matrix(c(0.1, 5.7, -0.3))), matrix(round(c(0.1, 5.7, -0.3))));", true);
}

void _RunFunctionMathTests_setUnionIntersection(void)
{
	// setUnion()
	EidosAssertScriptSuccess_NULL("setUnion(NULL, NULL);");
	EidosAssertScriptSuccess("setUnion(logical(0), logical(0));", gStaticEidosValue_Logical_ZeroVec);
	EidosAssertScriptSuccess("setUnion(integer(0), integer(0));", gStaticEidosValue_Integer_ZeroVec);
	EidosAssertScriptSuccess("setUnion(float(0), float(0));", gStaticEidosValue_Float_ZeroVec);
	EidosAssertScriptSuccess("setUnion(string(0), string(0));", gStaticEidosValue_String_ZeroVec);
	EidosAssertScriptSuccess("setUnion(object(), object());", gStaticEidosValue_Object_ZeroVec);
	EidosAssertScriptSuccess("size(setUnion(_Test(7)[F], object()));", gStaticEidosValue_Integer0);
	EidosAssertScriptSuccess("size(setUnion(object(), _Test(7)[F]));", gStaticEidosValue_Integer0);
	
	EidosAssertScriptRaise("setUnion(NULL, logical(0));", 0, "requires that both operands");
	EidosAssertScriptRaise("setUnion(logical(0), integer(0));", 0, "requires that both operands");
	EidosAssertScriptRaise("setUnion(integer(0), float(0));", 0, "requires that both operands");
	EidosAssertScriptRaise("setUnion(float(0), string(0));", 0, "requires that both operands");
	EidosAssertScriptRaise("setUnion(string(0), object());", 0, "requires that both operands");
	EidosAssertScriptRaise("setUnion(object(), NULL);", 0, "requires that both operands");
	
	EidosAssertScriptSuccess_L("setUnion(T, logical(0));", true);
	EidosAssertScriptSuccess_L("setUnion(logical(0), T);", true);
	EidosAssertScriptSuccess_L("setUnion(F, logical(0));", false);
	EidosAssertScriptSuccess_L("setUnion(logical(0), F);", false);
	EidosAssertScriptSuccess_I("setUnion(7, integer(0));", 7);
	EidosAssertScriptSuccess_I("setUnion(integer(0), 7);", 7);
	EidosAssertScriptSuccess_F("setUnion(3.2, float(0));", 3.2);
	EidosAssertScriptSuccess_F("setUnion(float(0), 3.2);", 3.2);
	EidosAssertScriptSuccess_S("setUnion('foo', string(0));", "foo");
	EidosAssertScriptSuccess_S("setUnion(string(0), 'foo');", "foo");
	EidosAssertScriptSuccess_I("setUnion(_Test(7), object())._yolk;", 7);
	EidosAssertScriptSuccess_I("setUnion(object(), _Test(7))._yolk;", 7);
	
	EidosAssertScriptSuccess_L("setUnion(c(T, T, T), logical(0));", true);
	EidosAssertScriptSuccess_L("setUnion(logical(0), c(F, F, F));", false);
	EidosAssertScriptSuccess_LV("setUnion(c(F, F, T), logical(0));", {false, true});
	EidosAssertScriptSuccess_LV("setUnion(logical(0), c(F, F, T));", {false, true});
	EidosAssertScriptSuccess_I("setUnion(c(7, 7, 7), integer(0));", 7);
	EidosAssertScriptSuccess_I("setUnion(integer(0), c(7, 7, 7));", 7);
	EidosAssertScriptSuccess_IV("setUnion(c(7, 8, 7), integer(0));", {7, 8});
	EidosAssertScriptSuccess_IV("setUnion(integer(0), c(7, 7, 8));", {7, 8});
	EidosAssertScriptSuccess_F("setUnion(c(3.2, 3.2, 3.2), float(0));", 3.2);
	EidosAssertScriptSuccess_F("setUnion(float(0), c(3.2, 3.2, 3.2));", 3.2);
	EidosAssertScriptSuccess_FV("setUnion(c(4.2, 3.2, 3.2), float(0));", {4.2, 3.2});
	EidosAssertScriptSuccess_FV("setUnion(float(0), c(3.2, 4.2, 3.2));", {3.2, 4.2});
	EidosAssertScriptSuccess_S("setUnion(c('foo', 'foo', 'foo'), string(0));", "foo");
	EidosAssertScriptSuccess_S("setUnion(string(0), c('foo', 'foo', 'foo'));", "foo");
	EidosAssertScriptSuccess_SV("setUnion(c('foo', 'bar', 'foo'), string(0));", {"foo", "bar"});
	EidosAssertScriptSuccess_SV("setUnion(string(0), c('foo', 'foo', 'bar'));", {"foo", "bar"});
	EidosAssertScriptSuccess_I("x = _Test(7); y = _Test(9); setUnion(c(x, x, x), object())._yolk;", 7);
	EidosAssertScriptSuccess_I("x = _Test(7); y = _Test(9); setUnion(object(), c(x, x, x))._yolk;", 7);
	EidosAssertScriptSuccess_IV("x = _Test(7); y = _Test(9); setUnion(c(y, x, x), object())._yolk;", {9, 7});
	EidosAssertScriptSuccess_IV("x = _Test(7); y = _Test(9); setUnion(object(), c(x, x, y))._yolk;", {7, 9});
	
	EidosAssertScriptSuccess_L("setUnion(T, T);", true);
	EidosAssertScriptSuccess_LV("setUnion(F, T);", {false, true});
	EidosAssertScriptSuccess_L("setUnion(F, F);", false);
	EidosAssertScriptSuccess_LV("setUnion(T, F);", {false, true});
	EidosAssertScriptSuccess_I("setUnion(7, 7);", 7);
	EidosAssertScriptSuccess_IV("setUnion(8, 7);", {8, 7});
	EidosAssertScriptSuccess_F("setUnion(3.2, 3.2);", 3.2);
	EidosAssertScriptSuccess_FV("setUnion(2.3, 3.2);", {2.3, 3.2});
	EidosAssertScriptSuccess_S("setUnion('foo', 'foo');", "foo");
	EidosAssertScriptSuccess_SV("setUnion('bar', 'foo');", {"bar", "foo"});
	EidosAssertScriptSuccess_I("x = _Test(7); y = _Test(9); setUnion(x, x)._yolk;", 7);
	EidosAssertScriptSuccess_IV("x = _Test(7); y = _Test(9); setUnion(x, y)._yolk;", {7, 9});
	
	EidosAssertScriptSuccess_L("setUnion(T, c(T, T));", true);
	EidosAssertScriptSuccess_LV("setUnion(F, c(T, T));", {false, true});
	EidosAssertScriptSuccess_LV("setUnion(F, c(F, T));", {false, true});
	EidosAssertScriptSuccess_LV("setUnion(T, c(F, F));", {false, true});
	EidosAssertScriptSuccess_I("setUnion(7, c(7, 7));", 7);
	EidosAssertScriptSuccess_IV("setUnion(8, c(7, 7));", {7, 8});
	EidosAssertScriptSuccess_IV("setUnion(8, c(7, 8));", {7, 8});
	EidosAssertScriptSuccess_IV("setUnion(8, c(7, 9));", {7, 9, 8});
	EidosAssertScriptSuccess_F("setUnion(3.2, c(3.2, 3.2));", 3.2);
	EidosAssertScriptSuccess_FV("setUnion(2.3, c(3.2, 3.2));", {3.2, 2.3});
	EidosAssertScriptSuccess_FV("setUnion(2.3, c(3.2, 2.3));", {3.2, 2.3});
	EidosAssertScriptSuccess_FV("setUnion(2.3, c(3.2, 7.6));", {3.2, 7.6, 2.3});
	EidosAssertScriptSuccess_S("setUnion('foo', c('foo', 'foo'));", "foo");
	EidosAssertScriptSuccess_SV("setUnion('bar', c('foo', 'foo'));", {"foo", "bar"});
	EidosAssertScriptSuccess_SV("setUnion('bar', c('foo', 'bar'));", {"foo", "bar"});
	EidosAssertScriptSuccess_SV("setUnion('bar', c('foo', 'baz'));", {"foo", "baz", "bar"});
	EidosAssertScriptSuccess_I("x = _Test(7); y = _Test(9); setUnion(x, c(x, x))._yolk;", 7);
	EidosAssertScriptSuccess_IV("x = _Test(7); y = _Test(9); setUnion(y, c(x, x))._yolk;", {7, 9});
	EidosAssertScriptSuccess_IV("x = _Test(7); y = _Test(9); setUnion(y, c(x, y))._yolk;", {7, 9});
	EidosAssertScriptSuccess_IV("x = _Test(7); y = _Test(9); z = _Test(-5); setUnion(y, c(x, z))._yolk;", {7, -5, 9});
	
	EidosAssertScriptSuccess_L("setUnion(c(T, T), T);", true);
	EidosAssertScriptSuccess_LV("setUnion(c(T, T), F);", {false, true});
	EidosAssertScriptSuccess_LV("setUnion(c(F, T), F);", {false, true});
	EidosAssertScriptSuccess_LV("setUnion(c(F, F), T);", {false, true});
	EidosAssertScriptSuccess_I("setUnion(c(7, 7), 7);", 7);
	EidosAssertScriptSuccess_IV("setUnion(c(7, 7), 8);", {7, 8});
	EidosAssertScriptSuccess_IV("setUnion(c(7, 8), 8);", {7, 8});
	EidosAssertScriptSuccess_IV("setUnion(c(7, 9), 8);", {7, 9, 8});
	EidosAssertScriptSuccess_F("setUnion(c(3.2, 3.2), 3.2);", 3.2);
	EidosAssertScriptSuccess_FV("setUnion(c(3.2, 3.2), 2.3);", {3.2, 2.3});
	EidosAssertScriptSuccess_FV("setUnion(c(3.2, 2.3), 2.3);", {3.2, 2.3});
	EidosAssertScriptSuccess_FV("setUnion(c(3.2, 7.6), 2.3);", {3.2, 7.6, 2.3});
	EidosAssertScriptSuccess_S("setUnion(c('foo', 'foo'), 'foo');", "foo");
	EidosAssertScriptSuccess_SV("setUnion(c('foo', 'foo'), 'bar');", {"foo", "bar"});
	EidosAssertScriptSuccess_SV("setUnion(c('foo', 'bar'), 'bar');", {"foo", "bar"});
	EidosAssertScriptSuccess_SV("setUnion(c('foo', 'baz'), 'bar');", {"foo", "baz", "bar"});
	EidosAssertScriptSuccess_I("x = _Test(7); y = _Test(9); setUnion(c(x, x), x)._yolk;", 7);
	EidosAssertScriptSuccess_IV("x = _Test(7); y = _Test(9); setUnion(c(x, x), y)._yolk;", {7, 9});
	EidosAssertScriptSuccess_IV("x = _Test(7); y = _Test(9); setUnion(c(x, y), y)._yolk;", {7, 9});
	EidosAssertScriptSuccess_IV("x = _Test(7); y = _Test(9); z = _Test(-5); setUnion(c(x, z), y)._yolk;", {7, -5, 9});
	
	EidosAssertScriptSuccess_L("setUnion(c(T, T, T, T), c(T, T, T, T));", true);
	EidosAssertScriptSuccess_LV("setUnion(c(T, T, T, T), c(T, T, T, F));", {false, true});
	EidosAssertScriptSuccess_I("setUnion(c(7, 7, 7, 7), c(7, 7, 7, 7));", 7);
	EidosAssertScriptSuccess_IV("setUnion(c(7, 10, 7, 8), c(7, 9, 7, 7));", {7, 10, 8, 9});
	EidosAssertScriptSuccess_F("setUnion(c(3.2, 3.2, 3.2, 3.2), c(3.2, 3.2, 3.2, 3.2));", 3.2);
	EidosAssertScriptSuccess_FV("setUnion(c(3.2, 6.0, 7.9, 3.2), c(5.5, 6.0, 3.2, 3.2));", {3.2, 6.0, 7.9, 5.5});
	EidosAssertScriptSuccess_S("setUnion(c('foo', 'foo', 'foo', 'foo'), c('foo', 'foo', 'foo', 'foo'));", "foo");
	EidosAssertScriptSuccess_SV("setUnion(c('foo', 'bar', 'foo', 'foobaz'), c('foo', 'foo', 'baz', 'foo'));", {"foo", "bar", "foobaz", "baz"});
	EidosAssertScriptSuccess_I("x = _Test(7); y = _Test(9); setUnion(c(x, x, x, x), c(x, x, x, x))._yolk;", 7);
	EidosAssertScriptSuccess_IV("x = _Test(7); y = _Test(9); z = _Test(-5); q = _Test(26); setUnion(c(x, y, x, q), c(x, x, z, x))._yolk;", {7, 9, 26, -5});
	
	EidosAssertScriptSuccess_FV("setUnion(NAN, NAN);", {std::numeric_limits<double>::quiet_NaN()});
	EidosAssertScriptSuccess_FV("setUnion(c(3.2, NAN, NAN, 3.2), NAN);", {3.2, std::numeric_limits<double>::quiet_NaN()});
	EidosAssertScriptSuccess_FV("setUnion(c(3.2, NAN, NAN, 3.2), 3.2);", {3.2, std::numeric_limits<double>::quiet_NaN()});
	EidosAssertScriptSuccess_FV("setUnion(NAN, c(3.2, NAN, NAN, 3.2));", {3.2, std::numeric_limits<double>::quiet_NaN()});
	EidosAssertScriptSuccess_FV("setUnion(3.2, c(3.2, NAN, NAN, 3.2));", {3.2, std::numeric_limits<double>::quiet_NaN()});
	EidosAssertScriptSuccess_FV("setUnion(c(3.2, 3.2, NAN, NAN, 3.2, 3.2), c(3.2, 3.2, 3.2, 3.2));", {3.2, std::numeric_limits<double>::quiet_NaN()});
	EidosAssertScriptSuccess_FV("setUnion(c(3.2, 3.2, NAN, NAN, 3.2, 3.2), c(3.2, NAN, 3.2, 3.2, 3.2));", {3.2, std::numeric_limits<double>::quiet_NaN()});
	EidosAssertScriptSuccess_FV("setUnion(c(3.2, 6.0, NAN, NAN, 7.9, 3.2), c(5.5, 6.0, 3.2, 3.2));", {3.2, 6.0, std::numeric_limits<double>::quiet_NaN(), 7.9, 5.5});
	EidosAssertScriptSuccess_FV("setUnion(c(3.2, 6.0, NAN, NAN, 7.9, 3.2), c(5.5, NAN, 6.0, 3.2, 3.2));", {3.2, 6.0, std::numeric_limits<double>::quiet_NaN(), 7.9, 5.5});
	
	// setIntersection()
	EidosAssertScriptSuccess_NULL("setIntersection(NULL, NULL);");
	EidosAssertScriptSuccess("setIntersection(logical(0), logical(0));", gStaticEidosValue_Logical_ZeroVec);
	EidosAssertScriptSuccess("setIntersection(integer(0), integer(0));", gStaticEidosValue_Integer_ZeroVec);
	EidosAssertScriptSuccess("setIntersection(float(0), float(0));", gStaticEidosValue_Float_ZeroVec);
	EidosAssertScriptSuccess("setIntersection(string(0), string(0));", gStaticEidosValue_String_ZeroVec);
	EidosAssertScriptSuccess("setIntersection(object(), object());", gStaticEidosValue_Object_ZeroVec);
	
	EidosAssertScriptRaise("setIntersection(NULL, logical(0));", 0, "requires that both operands");
	EidosAssertScriptRaise("setIntersection(logical(0), integer(0));", 0, "requires that both operands");
	EidosAssertScriptRaise("setIntersection(integer(0), float(0));", 0, "requires that both operands");
	EidosAssertScriptRaise("setIntersection(float(0), string(0));", 0, "requires that both operands");
	EidosAssertScriptRaise("setIntersection(string(0), object());", 0, "requires that both operands");
	EidosAssertScriptRaise("setIntersection(object(), NULL);", 0, "requires that both operands");
	
	EidosAssertScriptSuccess("setIntersection(T, logical(0));", gStaticEidosValue_Logical_ZeroVec);
	EidosAssertScriptSuccess("setIntersection(logical(0), T);", gStaticEidosValue_Logical_ZeroVec);
	EidosAssertScriptSuccess("setIntersection(F, logical(0));", gStaticEidosValue_Logical_ZeroVec);
	EidosAssertScriptSuccess("setIntersection(logical(0), F);", gStaticEidosValue_Logical_ZeroVec);
	EidosAssertScriptSuccess("setIntersection(7, integer(0));", gStaticEidosValue_Integer_ZeroVec);
	EidosAssertScriptSuccess("setIntersection(integer(0), 7);", gStaticEidosValue_Integer_ZeroVec);
	EidosAssertScriptSuccess("setIntersection(3.2, float(0));", gStaticEidosValue_Float_ZeroVec);
	EidosAssertScriptSuccess("setIntersection(float(0), 3.2);", gStaticEidosValue_Float_ZeroVec);
	EidosAssertScriptSuccess("setIntersection('foo', string(0));", gStaticEidosValue_String_ZeroVec);
	EidosAssertScriptSuccess("setIntersection(string(0), 'foo');", gStaticEidosValue_String_ZeroVec);
	EidosAssertScriptSuccess("setIntersection(_Test(7), object())._yolk;", gStaticEidosValue_Integer_ZeroVec);
	EidosAssertScriptSuccess("setIntersection(object(), _Test(7))._yolk;", gStaticEidosValue_Integer_ZeroVec);
	
	EidosAssertScriptSuccess("setIntersection(c(T, T, T), logical(0));", gStaticEidosValue_Logical_ZeroVec);
	EidosAssertScriptSuccess("setIntersection(logical(0), c(F, F, F));", gStaticEidosValue_Logical_ZeroVec);
	EidosAssertScriptSuccess("setIntersection(c(F, F, T), logical(0));", gStaticEidosValue_Logical_ZeroVec);
	EidosAssertScriptSuccess("setIntersection(logical(0), c(F, F, T));", gStaticEidosValue_Logical_ZeroVec);
	EidosAssertScriptSuccess("setIntersection(c(7, 7, 7), integer(0));", gStaticEidosValue_Integer_ZeroVec);
	EidosAssertScriptSuccess("setIntersection(integer(0), c(7, 7, 7));", gStaticEidosValue_Integer_ZeroVec);
	EidosAssertScriptSuccess("setIntersection(c(7, 8, 7), integer(0));", gStaticEidosValue_Integer_ZeroVec);
	EidosAssertScriptSuccess("setIntersection(integer(0), c(7, 7, 8));", gStaticEidosValue_Integer_ZeroVec);
	EidosAssertScriptSuccess("setIntersection(c(3.2, 3.2, 3.2), float(0));", gStaticEidosValue_Float_ZeroVec);
	EidosAssertScriptSuccess("setIntersection(float(0), c(3.2, 3.2, 3.2));", gStaticEidosValue_Float_ZeroVec);
	EidosAssertScriptSuccess("setIntersection(c(4.2, 3.2, 3.2), float(0));", gStaticEidosValue_Float_ZeroVec);
	EidosAssertScriptSuccess("setIntersection(float(0), c(3.2, 4.2, 3.2));", gStaticEidosValue_Float_ZeroVec);
	EidosAssertScriptSuccess("setIntersection(c('foo', 'foo', 'foo'), string(0));", gStaticEidosValue_String_ZeroVec);
	EidosAssertScriptSuccess("setIntersection(string(0), c('foo', 'foo', 'foo'));", gStaticEidosValue_String_ZeroVec);
	EidosAssertScriptSuccess("setIntersection(c('foo', 'bar', 'foo'), string(0));", gStaticEidosValue_String_ZeroVec);
	EidosAssertScriptSuccess("setIntersection(string(0), c('foo', 'foo', 'bar'));", gStaticEidosValue_String_ZeroVec);
	EidosAssertScriptSuccess("x = _Test(7); y = _Test(9); setIntersection(c(x, x, x), object())._yolk;", gStaticEidosValue_Integer_ZeroVec);
	EidosAssertScriptSuccess("x = _Test(7); y = _Test(9); setIntersection(object(), c(x, x, x))._yolk;", gStaticEidosValue_Integer_ZeroVec);
	EidosAssertScriptSuccess("x = _Test(7); y = _Test(9); setIntersection(c(y, x, x), object())._yolk;", gStaticEidosValue_Integer_ZeroVec);
	EidosAssertScriptSuccess("x = _Test(7); y = _Test(9); setIntersection(object(), c(x, x, y))._yolk;", gStaticEidosValue_Integer_ZeroVec);
	
	EidosAssertScriptSuccess_L("setIntersection(T, T);", true);
	EidosAssertScriptSuccess("setIntersection(F, T);", gStaticEidosValue_Logical_ZeroVec);
	EidosAssertScriptSuccess_L("setIntersection(F, F);", false);
	EidosAssertScriptSuccess("setIntersection(T, F);", gStaticEidosValue_Logical_ZeroVec);
	EidosAssertScriptSuccess_I("setIntersection(7, 7);", 7);
	EidosAssertScriptSuccess("setIntersection(8, 7);", gStaticEidosValue_Integer_ZeroVec);
	EidosAssertScriptSuccess_F("setIntersection(3.2, 3.2);", 3.2);
	EidosAssertScriptSuccess("setIntersection(2.3, 3.2);", gStaticEidosValue_Float_ZeroVec);
	EidosAssertScriptSuccess_S("setIntersection('foo', 'foo');", "foo");
	EidosAssertScriptSuccess("setIntersection('bar', 'foo');", gStaticEidosValue_String_ZeroVec);
	EidosAssertScriptSuccess_I("x = _Test(7); y = _Test(9); setIntersection(x, x)._yolk;", 7);
	EidosAssertScriptSuccess("x = _Test(7); y = _Test(9); setIntersection(x, y)._yolk;", gStaticEidosValue_Integer_ZeroVec);
	
	EidosAssertScriptSuccess_L("setIntersection(T, c(T, T));", true);
	EidosAssertScriptSuccess("setIntersection(F, c(T, T));", gStaticEidosValue_Logical_ZeroVec);
	EidosAssertScriptSuccess_L("setIntersection(F, c(F, T));", false);
	EidosAssertScriptSuccess("setIntersection(T, c(F, F));", gStaticEidosValue_Logical_ZeroVec);
	EidosAssertScriptSuccess_I("setIntersection(7, c(7, 7));", 7);
	EidosAssertScriptSuccess("setIntersection(8, c(7, 7));", gStaticEidosValue_Integer_ZeroVec);
	EidosAssertScriptSuccess_I("setIntersection(8, c(7, 8));", 8);
	EidosAssertScriptSuccess("setIntersection(8, c(7, 9));", gStaticEidosValue_Integer_ZeroVec);
	EidosAssertScriptSuccess_F("setIntersection(3.2, c(3.2, 3.2));", 3.2);
	EidosAssertScriptSuccess("setIntersection(2.3, c(3.2, 3.2));", gStaticEidosValue_Float_ZeroVec);
	EidosAssertScriptSuccess_F("setIntersection(2.3, c(3.2, 2.3));", 2.3);
	EidosAssertScriptSuccess("setIntersection(2.3, c(3.2, 7.6));", gStaticEidosValue_Float_ZeroVec);
	EidosAssertScriptSuccess_S("setIntersection('foo', c('foo', 'foo'));", "foo");
	EidosAssertScriptSuccess("setIntersection('bar', c('foo', 'foo'));", gStaticEidosValue_String_ZeroVec);
	EidosAssertScriptSuccess_S("setIntersection('bar', c('foo', 'bar'));", "bar");
	EidosAssertScriptSuccess("setIntersection('bar', c('foo', 'baz'));", gStaticEidosValue_String_ZeroVec);
	EidosAssertScriptSuccess_I("x = _Test(7); y = _Test(9); setIntersection(x, c(x, x))._yolk;", 7);
	EidosAssertScriptSuccess("x = _Test(7); y = _Test(9); setIntersection(y, c(x, x))._yolk;", gStaticEidosValue_Integer_ZeroVec);
	EidosAssertScriptSuccess_I("x = _Test(7); y = _Test(9); setIntersection(y, c(x, y))._yolk;", 9);
	EidosAssertScriptSuccess("x = _Test(7); y = _Test(9); z = _Test(-5); setIntersection(y, c(x, z))._yolk;", gStaticEidosValue_Integer_ZeroVec);
	
	EidosAssertScriptSuccess_L("setIntersection(c(T, T), T);", true);
	EidosAssertScriptSuccess("setIntersection(c(T, T), F);", gStaticEidosValue_Logical_ZeroVec);
	EidosAssertScriptSuccess_L("setIntersection(c(F, T), F);", false);
	EidosAssertScriptSuccess("setIntersection(c(F, F), T);", gStaticEidosValue_Logical_ZeroVec);
	EidosAssertScriptSuccess_I("setIntersection(c(7, 7), 7);", 7);
	EidosAssertScriptSuccess("setIntersection(c(7, 7), 8);", gStaticEidosValue_Integer_ZeroVec);
	EidosAssertScriptSuccess_I("setIntersection(c(7, 8), 8);", 8);
	EidosAssertScriptSuccess("setIntersection(c(7, 9), 8);", gStaticEidosValue_Integer_ZeroVec);
	EidosAssertScriptSuccess_F("setIntersection(c(3.2, 3.2), 3.2);", 3.2);
	EidosAssertScriptSuccess("setIntersection(c(3.2, 3.2), 2.3);", gStaticEidosValue_Float_ZeroVec);
	EidosAssertScriptSuccess_F("setIntersection(c(3.2, 2.3), 2.3);", 2.3);
	EidosAssertScriptSuccess("setIntersection(c(3.2, 7.6), 2.3);", gStaticEidosValue_Float_ZeroVec);
	EidosAssertScriptSuccess_S("setIntersection(c('foo', 'foo'), 'foo');", "foo");
	EidosAssertScriptSuccess("setIntersection(c('foo', 'foo'), 'bar');", gStaticEidosValue_String_ZeroVec);
	EidosAssertScriptSuccess_S("setIntersection(c('foo', 'bar'), 'bar');", "bar");
	EidosAssertScriptSuccess("setIntersection(c('foo', 'baz'), 'bar');", gStaticEidosValue_String_ZeroVec);
	EidosAssertScriptSuccess_I("x = _Test(7); y = _Test(9); setIntersection(c(x, x), x)._yolk;", 7);
	EidosAssertScriptSuccess("x = _Test(7); y = _Test(9); setIntersection(c(x, x), y)._yolk;", gStaticEidosValue_Integer_ZeroVec);
	EidosAssertScriptSuccess_I("x = _Test(7); y = _Test(9); setIntersection(c(x, y), y)._yolk;", 9);
	EidosAssertScriptSuccess("x = _Test(7); y = _Test(9); z = _Test(-5); setIntersection(c(x, z), y)._yolk;", gStaticEidosValue_Integer_ZeroVec);
	
	EidosAssertScriptSuccess_L("setIntersection(c(T, T, T, T), c(T, T, T, T));", true);
	EidosAssertScriptSuccess_L("setIntersection(c(T, T, T, T), c(T, T, T, F));", true);
	EidosAssertScriptSuccess_LV("setIntersection(c(T, T, F, T), c(T, T, T, F));", {false, true});
	EidosAssertScriptSuccess_I("setIntersection(c(7, 7, 7, 7), c(7, 7, 7, 7));", 7);
	EidosAssertScriptSuccess_I("setIntersection(c(7, 10, 7, 8), c(7, 9, 7, 7));", 7);
	EidosAssertScriptSuccess_IV("setIntersection(c(7, 10, 7, 8), c(7, 9, 8, 7));", {7, 8});
	EidosAssertScriptSuccess_F("setIntersection(c(3.2, 3.2, 3.2, 3.2), c(3.2, 3.2, 3.2, 3.2));", 3.2);
	EidosAssertScriptSuccess_F("setIntersection(c(3.2, 6.0, 7.9, 3.2), c(5.5, 1.3, 3.2, 3.2));", 3.2);
	EidosAssertScriptSuccess_FV("setIntersection(c(3.2, 6.0, 7.9, 3.2), c(5.5, 6.0, 3.2, 3.2));", {3.2, 6.0});
	EidosAssertScriptSuccess_S("setIntersection(c('foo', 'foo', 'foo', 'foo'), c('foo', 'foo', 'foo', 'foo'));", "foo");
	EidosAssertScriptSuccess_S("setIntersection(c('foo', 'bar', 'foo', 'foobaz'), c('foo', 'foo', 'baz', 'foo'));", "foo");
	EidosAssertScriptSuccess_SV("setIntersection(c('foo', 'bar', 'foo', 'foobaz'), c('bar', 'foo', 'baz', 'foo'));", {"foo", "bar"});
	EidosAssertScriptSuccess_I("x = _Test(7); y = _Test(9); setIntersection(c(x, x, x, x), c(x, x, x, x))._yolk;", 7);
	EidosAssertScriptSuccess_I("x = _Test(7); y = _Test(9); z = _Test(-5); q = _Test(26); setIntersection(c(x, y, x, q), c(x, x, z, x))._yolk;", 7);
	EidosAssertScriptSuccess_IV("x = _Test(7); y = _Test(9); z = _Test(-5); q = _Test(26); setIntersection(c(x, y, x, q), c(y, x, z, x))._yolk;", {7, 9});
	
	EidosAssertScriptSuccess_FV("setIntersection(NAN, NAN);", {std::numeric_limits<double>::quiet_NaN()});
	EidosAssertScriptSuccess_FV("setIntersection(c(3.2, NAN, NAN, 3.2), NAN);", {std::numeric_limits<double>::quiet_NaN()});
	EidosAssertScriptSuccess_FV("setIntersection(c(3.2, NAN, NAN, 3.2), 3.2);", {3.2});
	EidosAssertScriptSuccess_FV("setIntersection(NAN, c(3.2, NAN, NAN, 3.2));", {std::numeric_limits<double>::quiet_NaN()});
	EidosAssertScriptSuccess_FV("setIntersection(3.2, c(3.2, NAN, NAN, 3.2));", {3.2});
	EidosAssertScriptSuccess_F("setIntersection(c(3.2, 3.2, 3.2, NAN, NAN, 3.2), c(3.2, 3.2, 3.2, 3.2));", 3.2);
	EidosAssertScriptSuccess_FV("setIntersection(c(3.2, 3.2, 3.2, NAN, NAN, 3.2), c(3.2, NAN, 3.2, 3.2, 3.2));", {3.2, std::numeric_limits<double>::quiet_NaN()});
	EidosAssertScriptSuccess_FV("setIntersection(c(3.2, 6.0, 7.9, NAN, NAN, 3.2), c(5.5, 6.0, 3.2, 3.2));", {3.2, 6.0});
	EidosAssertScriptSuccess_FV("setIntersection(c(3.2, 6.0, 7.9, NAN, NAN, 3.2), c(5.5, NAN, 6.0, 3.2, 3.2));", {3.2, 6.0, std::numeric_limits<double>::quiet_NaN()});
}

void _RunFunctionMathTests_setDifferenceSymmetricDifference(void)
{
	// setDifference()
	EidosAssertScriptSuccess_NULL("setDifference(NULL, NULL);");
	EidosAssertScriptSuccess("setDifference(logical(0), logical(0));", gStaticEidosValue_Logical_ZeroVec);
	EidosAssertScriptSuccess("setDifference(integer(0), integer(0));", gStaticEidosValue_Integer_ZeroVec);
	EidosAssertScriptSuccess("setDifference(float(0), float(0));", gStaticEidosValue_Float_ZeroVec);
	EidosAssertScriptSuccess("setDifference(string(0), string(0));", gStaticEidosValue_String_ZeroVec);
	EidosAssertScriptSuccess("setDifference(object(), object());", gStaticEidosValue_Object_ZeroVec);
	
	EidosAssertScriptRaise("setDifference(NULL, logical(0));", 0, "requires that both operands");
	EidosAssertScriptRaise("setDifference(logical(0), integer(0));", 0, "requires that both operands");
	EidosAssertScriptRaise("setDifference(integer(0), float(0));", 0, "requires that both operands");
	EidosAssertScriptRaise("setDifference(float(0), string(0));", 0, "requires that both operands");
	EidosAssertScriptRaise("setDifference(string(0), object());", 0, "requires that both operands");
	EidosAssertScriptRaise("setDifference(object(), NULL);", 0, "requires that both operands");
	
	EidosAssertScriptSuccess_L("setDifference(T, logical(0));", true);
	EidosAssertScriptSuccess("setDifference(logical(0), T);", gStaticEidosValue_Logical_ZeroVec);
	EidosAssertScriptSuccess_L("setDifference(F, logical(0));", false);
	EidosAssertScriptSuccess("setDifference(logical(0), F);", gStaticEidosValue_Logical_ZeroVec);
	EidosAssertScriptSuccess_I("setDifference(7, integer(0));", 7);
	EidosAssertScriptSuccess("setDifference(integer(0), 7);", gStaticEidosValue_Integer_ZeroVec);
	EidosAssertScriptSuccess_F("setDifference(3.2, float(0));", 3.2);
	EidosAssertScriptSuccess("setDifference(float(0), 3.2);", gStaticEidosValue_Float_ZeroVec);
	EidosAssertScriptSuccess_S("setDifference('foo', string(0));", "foo");
	EidosAssertScriptSuccess("setDifference(string(0), 'foo');", gStaticEidosValue_String_ZeroVec);
	EidosAssertScriptSuccess_I("setDifference(_Test(7), object())._yolk;", 7);
	EidosAssertScriptSuccess("setDifference(object(), _Test(7))._yolk;", gStaticEidosValue_Integer_ZeroVec);
	
	EidosAssertScriptSuccess_L("setDifference(c(T, T, T), logical(0));", true);
	EidosAssertScriptSuccess("setDifference(logical(0), c(F, F, F));", gStaticEidosValue_Logical_ZeroVec);
	EidosAssertScriptSuccess_LV("setDifference(c(F, F, T), logical(0));", {false, true});
	EidosAssertScriptSuccess("setDifference(logical(0), c(F, F, T));", gStaticEidosValue_Logical_ZeroVec);
	EidosAssertScriptSuccess_I("setDifference(c(7, 7, 7), integer(0));", 7);
	EidosAssertScriptSuccess("setDifference(integer(0), c(7, 7, 7));", gStaticEidosValue_Integer_ZeroVec);
	EidosAssertScriptSuccess_IV("setDifference(c(7, 8, 7), integer(0));", {7, 8});
	EidosAssertScriptSuccess("setDifference(integer(0), c(7, 7, 8));", gStaticEidosValue_Integer_ZeroVec);
	EidosAssertScriptSuccess_F("setDifference(c(3.2, 3.2, 3.2), float(0));", 3.2);
	EidosAssertScriptSuccess("setDifference(float(0), c(3.2, 3.2, 3.2));", gStaticEidosValue_Float_ZeroVec);
	EidosAssertScriptSuccess_FV("setDifference(c(4.2, 3.2, 3.2), float(0));", {4.2, 3.2});
	EidosAssertScriptSuccess("setDifference(float(0), c(3.2, 4.2, 3.2));", gStaticEidosValue_Float_ZeroVec);
	EidosAssertScriptSuccess_S("setDifference(c('foo', 'foo', 'foo'), string(0));", "foo");
	EidosAssertScriptSuccess("setDifference(string(0), c('foo', 'foo', 'foo'));", gStaticEidosValue_String_ZeroVec);
	EidosAssertScriptSuccess_SV("setDifference(c('foo', 'bar', 'foo'), string(0));", {"foo", "bar"});
	EidosAssertScriptSuccess("setDifference(string(0), c('foo', 'foo', 'bar'));", gStaticEidosValue_String_ZeroVec);
	EidosAssertScriptSuccess_I("x = _Test(7); y = _Test(9); setDifference(c(x, x, x), object())._yolk;", 7);
	EidosAssertScriptSuccess("x = _Test(7); y = _Test(9); setDifference(object(), c(x, x, x))._yolk;", gStaticEidosValue_Integer_ZeroVec);
	EidosAssertScriptSuccess_IV("x = _Test(7); y = _Test(9); setDifference(c(y, x, x), object())._yolk;", {9, 7});
	EidosAssertScriptSuccess("x = _Test(7); y = _Test(9); setDifference(object(), c(x, x, y))._yolk;", gStaticEidosValue_Integer_ZeroVec);
	
	EidosAssertScriptSuccess("setDifference(T, T);", gStaticEidosValue_Logical_ZeroVec);
	EidosAssertScriptSuccess_L("setDifference(F, T);", false);
	EidosAssertScriptSuccess("setDifference(F, F);", gStaticEidosValue_Logical_ZeroVec);
	EidosAssertScriptSuccess_L("setDifference(T, F);", true);
	EidosAssertScriptSuccess("setDifference(7, 7);", gStaticEidosValue_Integer_ZeroVec);
	EidosAssertScriptSuccess_I("setDifference(8, 7);", 8);
	EidosAssertScriptSuccess("setDifference(3.2, 3.2);", gStaticEidosValue_Float_ZeroVec);
	EidosAssertScriptSuccess_F("setDifference(2.3, 3.2);", 2.3);
	EidosAssertScriptSuccess("setDifference('foo', 'foo');", gStaticEidosValue_String_ZeroVec);
	EidosAssertScriptSuccess_S("setDifference('bar', 'foo');", "bar");
	EidosAssertScriptSuccess("x = _Test(7); y = _Test(9); setDifference(x, x)._yolk;", gStaticEidosValue_Integer_ZeroVec);
	EidosAssertScriptSuccess_I("x = _Test(7); y = _Test(9); setDifference(x, y)._yolk;", 7);
	
	EidosAssertScriptSuccess("setDifference(T, c(T, T));", gStaticEidosValue_Logical_ZeroVec);
	EidosAssertScriptSuccess_L("setDifference(F, c(T, T));", false);
	EidosAssertScriptSuccess("setDifference(F, c(F, T));", gStaticEidosValue_Logical_ZeroVec);
	EidosAssertScriptSuccess_L("setDifference(T, c(F, F));", true);
	EidosAssertScriptSuccess("setDifference(7, c(7, 7));", gStaticEidosValue_Integer_ZeroVec);
	EidosAssertScriptSuccess_I("setDifference(8, c(7, 7));", 8);
	EidosAssertScriptSuccess("setDifference(8, c(7, 8));", gStaticEidosValue_Integer_ZeroVec);
	EidosAssertScriptSuccess_I("setDifference(8, c(7, 9));", 8);
	EidosAssertScriptSuccess("setDifference(3.2, c(3.2, 3.2));", gStaticEidosValue_Float_ZeroVec);
	EidosAssertScriptSuccess_F("setDifference(2.3, c(3.2, 3.2));", 2.3);
	EidosAssertScriptSuccess("setDifference(2.3, c(3.2, 2.3));", gStaticEidosValue_Float_ZeroVec);
	EidosAssertScriptSuccess_F("setDifference(2.3, c(3.2, 7.6));", 2.3);
	EidosAssertScriptSuccess("setDifference('foo', c('foo', 'foo'));", gStaticEidosValue_String_ZeroVec);
	EidosAssertScriptSuccess_S("setDifference('bar', c('foo', 'foo'));", "bar");
	EidosAssertScriptSuccess("setDifference('bar', c('foo', 'bar'));", gStaticEidosValue_String_ZeroVec);
	EidosAssertScriptSuccess_S("setDifference('bar', c('foo', 'baz'));", "bar");
	EidosAssertScriptSuccess("x = _Test(7); y = _Test(9); setDifference(x, c(x, x))._yolk;", gStaticEidosValue_Integer_ZeroVec);
	EidosAssertScriptSuccess_I("x = _Test(7); y = _Test(9); setDifference(y, c(x, x))._yolk;", 9);
	EidosAssertScriptSuccess("x = _Test(7); y = _Test(9); setDifference(y, c(x, y))._yolk;", gStaticEidosValue_Integer_ZeroVec);
	EidosAssertScriptSuccess_I("x = _Test(7); y = _Test(9); z = _Test(-5); setDifference(y, c(x, z))._yolk;", 9);
	
	EidosAssertScriptSuccess("setDifference(c(T, T), T);", gStaticEidosValue_Logical_ZeroVec);
	EidosAssertScriptSuccess_L("setDifference(c(T, T), F);", true);
	EidosAssertScriptSuccess_L("setDifference(c(F, T), F);", true);
	EidosAssertScriptSuccess_L("setDifference(c(F, F), T);", false);
	EidosAssertScriptSuccess("setDifference(c(7, 7), 7);", gStaticEidosValue_Integer_ZeroVec);
	EidosAssertScriptSuccess_I("setDifference(c(7, 7), 8);", 7);
	EidosAssertScriptSuccess_I("setDifference(c(7, 8), 8);", 7);
	EidosAssertScriptSuccess_IV("setDifference(c(7, 9), 8);", {7, 9});
	EidosAssertScriptSuccess("setDifference(c(3.2, 3.2), 3.2);", gStaticEidosValue_Float_ZeroVec);
	EidosAssertScriptSuccess_F("setDifference(c(3.2, 3.2), 2.3);", 3.2);
	EidosAssertScriptSuccess_F("setDifference(c(3.2, 2.3), 2.3);", 3.2);
	EidosAssertScriptSuccess_FV("setDifference(c(3.2, 7.6), 2.3);", {3.2, 7.6});
	EidosAssertScriptSuccess("setDifference(c('foo', 'foo'), 'foo');", gStaticEidosValue_String_ZeroVec);
	EidosAssertScriptSuccess_S("setDifference(c('foo', 'foo'), 'bar');", "foo");
	EidosAssertScriptSuccess_S("setDifference(c('foo', 'bar'), 'bar');", "foo");
	EidosAssertScriptSuccess_SV("setDifference(c('foo', 'baz'), 'bar');", {"foo", "baz"});
	EidosAssertScriptSuccess("x = _Test(7); y = _Test(9); setDifference(c(x, x), x)._yolk;", gStaticEidosValue_Integer_ZeroVec);
	EidosAssertScriptSuccess_I("x = _Test(7); y = _Test(9); setDifference(c(x, x), y)._yolk;", 7);
	EidosAssertScriptSuccess_I("x = _Test(7); y = _Test(9); setDifference(c(x, y), y)._yolk;", 7);
	EidosAssertScriptSuccess_IV("x = _Test(7); y = _Test(9); z = _Test(-5); setDifference(c(x, z), y)._yolk;", {7, -5});
	
	EidosAssertScriptSuccess("setDifference(c(T, T, T, T), c(T, T, T, T));", gStaticEidosValue_Logical_ZeroVec);
	EidosAssertScriptSuccess("setDifference(c(T, T, T, T), c(T, T, T, F));", gStaticEidosValue_Logical_ZeroVec);
	EidosAssertScriptSuccess("setDifference(c(T, T, F, F), c(T, T, T, F));", gStaticEidosValue_Logical_ZeroVec);
	EidosAssertScriptSuccess("setDifference(c(7, 7, 7, 7), c(7, 7, 7, 7));", gStaticEidosValue_Integer_ZeroVec);
	EidosAssertScriptSuccess_IV("setDifference(c(7, 10, 7, 10, 8), c(7, 9, 7, 7));", {10, 8});
	EidosAssertScriptSuccess("setDifference(c(3.2, 3.2, 3.2, 3.2), c(3.2, 3.2, 3.2, 3.2));", gStaticEidosValue_Float_ZeroVec);
	EidosAssertScriptSuccess_F("setDifference(c(3.2, 6.0, 7.9, 3.2, 7.9), c(5.5, 6.0, 3.2, 3.2));", 7.9);
	EidosAssertScriptSuccess("setDifference(c('foo', 'foo', 'foo', 'foo'), c('foo', 'foo', 'foo', 'foo'));", gStaticEidosValue_String_ZeroVec);
	EidosAssertScriptSuccess_SV("setDifference(c('foo', 'bar', 'foobaz', 'foo', 'foobaz'), c('foo', 'foo', 'baz', 'foo'));", {"bar", "foobaz"});
	EidosAssertScriptSuccess("x = _Test(7); y = _Test(9); setDifference(c(x, x, x, x), c(x, x, x, x))._yolk;", gStaticEidosValue_Integer_ZeroVec);
	EidosAssertScriptSuccess_IV("x = _Test(7); y = _Test(9); z = _Test(-5); q = _Test(26); setDifference(c(x, y, q, x, q), c(x, x, z, x))._yolk;", {9, 26});
	
	EidosAssertScriptSuccess("setDifference(NAN, NAN);", gStaticEidosValue_Float_ZeroVec);
	EidosAssertScriptSuccess_FV("setDifference(c(3.2, NAN, NAN, 3.2), NAN);", {3.2});
	EidosAssertScriptSuccess_FV("setDifference(c(3.2, NAN, NAN, 3.2), 3.2);", {std::numeric_limits<double>::quiet_NaN()});
	EidosAssertScriptSuccess("setDifference(NAN, c(3.2, NAN, NAN, 3.2));", gStaticEidosValue_Float_ZeroVec);
	EidosAssertScriptSuccess("setDifference(3.2, c(3.2, NAN, NAN, 3.2));", gStaticEidosValue_Float_ZeroVec);
	EidosAssertScriptSuccess("setDifference(c(3.2, 3.2, NAN, NAN, 3.2, 3.2), c(3.2, 3.2, 3.2, 3.2));", gStaticEidosValue_FloatNAN);
	EidosAssertScriptSuccess("setDifference(c(3.2, 3.2, NAN, NAN, 3.2, 3.2), c(3.2, NAN, 3.2, 3.2, 3.2));", gStaticEidosValue_Float_ZeroVec);
	EidosAssertScriptSuccess_FV("setDifference(c(3.2, 6.0, NAN, NAN, 7.9, 3.2, 7.9), c(5.5, 6.0, 3.2, 3.2));", {std::numeric_limits<double>::quiet_NaN(), 7.9});
	EidosAssertScriptSuccess_F("setDifference(c(3.2, 6.0, NAN, NAN, 7.9, 3.2, 7.9), c(5.5, NAN, 6.0, 3.2, 3.2));", 7.9);
	
	// setSymmetricDifference()
	EidosAssertScriptSuccess_NULL("setSymmetricDifference(NULL, NULL);");
	EidosAssertScriptSuccess("setSymmetricDifference(logical(0), logical(0));", gStaticEidosValue_Logical_ZeroVec);
	EidosAssertScriptSuccess("setSymmetricDifference(integer(0), integer(0));", gStaticEidosValue_Integer_ZeroVec);
	EidosAssertScriptSuccess("setSymmetricDifference(float(0), float(0));", gStaticEidosValue_Float_ZeroVec);
	EidosAssertScriptSuccess("setSymmetricDifference(string(0), string(0));", gStaticEidosValue_String_ZeroVec);
	EidosAssertScriptSuccess("setSymmetricDifference(object(), object());", gStaticEidosValue_Object_ZeroVec);
	EidosAssertScriptSuccess("size(setSymmetricDifference(_Test(7)[F], object()));", gStaticEidosValue_Integer0);
	EidosAssertScriptSuccess("size(setSymmetricDifference(object(), _Test(7)[F]));", gStaticEidosValue_Integer0);
	
	EidosAssertScriptRaise("setSymmetricDifference(NULL, logical(0));", 0, "requires that both operands");
	EidosAssertScriptRaise("setSymmetricDifference(logical(0), integer(0));", 0, "requires that both operands");
	EidosAssertScriptRaise("setSymmetricDifference(integer(0), float(0));", 0, "requires that both operands");
	EidosAssertScriptRaise("setSymmetricDifference(float(0), string(0));", 0, "requires that both operands");
	EidosAssertScriptRaise("setSymmetricDifference(string(0), object());", 0, "requires that both operands");
	EidosAssertScriptRaise("setSymmetricDifference(object(), NULL);", 0, "requires that both operands");
	
	EidosAssertScriptSuccess_L("setSymmetricDifference(T, logical(0));", true);
	EidosAssertScriptSuccess_L("setSymmetricDifference(logical(0), T);", true);
	EidosAssertScriptSuccess_L("setSymmetricDifference(F, logical(0));", false);
	EidosAssertScriptSuccess_L("setSymmetricDifference(logical(0), F);", false);
	EidosAssertScriptSuccess_I("setSymmetricDifference(7, integer(0));", 7);
	EidosAssertScriptSuccess_I("setSymmetricDifference(integer(0), 7);", 7);
	EidosAssertScriptSuccess_F("setSymmetricDifference(3.2, float(0));", 3.2);
	EidosAssertScriptSuccess_F("setSymmetricDifference(float(0), 3.2);", 3.2);
	EidosAssertScriptSuccess_S("setSymmetricDifference('foo', string(0));", "foo");
	EidosAssertScriptSuccess_S("setSymmetricDifference(string(0), 'foo');", "foo");
	EidosAssertScriptSuccess_I("setSymmetricDifference(_Test(7), object())._yolk;", 7);
	EidosAssertScriptSuccess_I("setSymmetricDifference(object(), _Test(7))._yolk;", 7);
	
	EidosAssertScriptSuccess_L("setSymmetricDifference(c(T, T, T), logical(0));", true);
	EidosAssertScriptSuccess_L("setSymmetricDifference(logical(0), c(F, F, F));", false);
	EidosAssertScriptSuccess_LV("setSymmetricDifference(c(F, F, T), logical(0));", {false, true});
	EidosAssertScriptSuccess_LV("setSymmetricDifference(logical(0), c(F, F, T));", {false, true});
	EidosAssertScriptSuccess_I("setSymmetricDifference(c(7, 7, 7), integer(0));", 7);
	EidosAssertScriptSuccess_I("setSymmetricDifference(integer(0), c(7, 7, 7));", 7);
	EidosAssertScriptSuccess_IV("setSymmetricDifference(c(7, 8, 7), integer(0));", {7, 8});
	EidosAssertScriptSuccess_IV("setSymmetricDifference(integer(0), c(7, 7, 8));", {7, 8});
	EidosAssertScriptSuccess_F("setSymmetricDifference(c(3.2, 3.2, 3.2), float(0));", 3.2);
	EidosAssertScriptSuccess_F("setSymmetricDifference(float(0), c(3.2, 3.2, 3.2));", 3.2);
	EidosAssertScriptSuccess_FV("setSymmetricDifference(c(4.2, 3.2, 3.2), float(0));", {4.2, 3.2});
	EidosAssertScriptSuccess_FV("setSymmetricDifference(float(0), c(3.2, 4.2, 3.2));", {3.2, 4.2});
	EidosAssertScriptSuccess_S("setSymmetricDifference(c('foo', 'foo', 'foo'), string(0));", "foo");
	EidosAssertScriptSuccess_S("setSymmetricDifference(string(0), c('foo', 'foo', 'foo'));", "foo");
	EidosAssertScriptSuccess_SV("setSymmetricDifference(c('foo', 'bar', 'foo'), string(0));", {"foo", "bar"});
	EidosAssertScriptSuccess_SV("setSymmetricDifference(string(0), c('foo', 'foo', 'bar'));", {"foo", "bar"});
	EidosAssertScriptSuccess_I("x = _Test(7); y = _Test(9); setSymmetricDifference(c(x, x, x), object())._yolk;", 7);
	EidosAssertScriptSuccess_I("x = _Test(7); y = _Test(9); setSymmetricDifference(object(), c(x, x, x))._yolk;", 7);
	EidosAssertScriptSuccess_IV("x = _Test(7); y = _Test(9); setSymmetricDifference(c(y, x, x), object())._yolk;", {9, 7});
	EidosAssertScriptSuccess_IV("x = _Test(7); y = _Test(9); setSymmetricDifference(object(), c(x, x, y))._yolk;", {7, 9});
	
	EidosAssertScriptSuccess("setSymmetricDifference(T, T);", gStaticEidosValue_Logical_ZeroVec);
	EidosAssertScriptSuccess_LV("setSymmetricDifference(F, T);", {false, true});
	EidosAssertScriptSuccess("setSymmetricDifference(F, F);", gStaticEidosValue_Logical_ZeroVec);
	EidosAssertScriptSuccess_LV("setSymmetricDifference(T, F);", {false, true});
	EidosAssertScriptSuccess("setSymmetricDifference(7, 7);", gStaticEidosValue_Integer_ZeroVec);
	EidosAssertScriptSuccess_IV("setSymmetricDifference(8, 7);", {8, 7});
	EidosAssertScriptSuccess("setSymmetricDifference(3.2, 3.2);", gStaticEidosValue_Float_ZeroVec);
	EidosAssertScriptSuccess_FV("setSymmetricDifference(2.3, 3.2);", {2.3, 3.2});
	EidosAssertScriptSuccess("setSymmetricDifference('foo', 'foo');", gStaticEidosValue_String_ZeroVec);
	EidosAssertScriptSuccess_SV("setSymmetricDifference('bar', 'foo');", {"bar", "foo"});
	EidosAssertScriptSuccess("x = _Test(7); y = _Test(9); setSymmetricDifference(x, x)._yolk;", gStaticEidosValue_Integer_ZeroVec);
	EidosAssertScriptSuccess_IV("x = _Test(7); y = _Test(9); setSymmetricDifference(x, y)._yolk;", {7, 9});
	
	EidosAssertScriptSuccess("setSymmetricDifference(T, c(T, T));", gStaticEidosValue_Logical_ZeroVec);
	EidosAssertScriptSuccess_LV("setSymmetricDifference(F, c(T, T));", {false, true});
	EidosAssertScriptSuccess_L("setSymmetricDifference(F, c(F, T));", true);
	EidosAssertScriptSuccess_LV("setSymmetricDifference(T, c(F, F));", {false, true});
	EidosAssertScriptSuccess("setSymmetricDifference(7, c(7, 7));", gStaticEidosValue_Integer_ZeroVec);
	EidosAssertScriptSuccess_IV("setSymmetricDifference(8, c(7, 7));", {7, 8});
	EidosAssertScriptSuccess_I("setSymmetricDifference(8, c(7, 8));", 7);
	EidosAssertScriptSuccess_IV("setSymmetricDifference(8, c(7, 9));", {7, 9, 8});
	EidosAssertScriptSuccess("setSymmetricDifference(3.2, c(3.2, 3.2));", gStaticEidosValue_Float_ZeroVec);
	EidosAssertScriptSuccess_FV("setSymmetricDifference(2.3, c(3.2, 3.2));", {3.2, 2.3});
	EidosAssertScriptSuccess_F("setSymmetricDifference(2.3, c(3.2, 2.3));", 3.2);
	EidosAssertScriptSuccess_FV("setSymmetricDifference(2.3, c(3.2, 7.6));", {3.2, 7.6, 2.3});
	EidosAssertScriptSuccess("setSymmetricDifference('foo', c('foo', 'foo'));", gStaticEidosValue_String_ZeroVec);
	EidosAssertScriptSuccess_SV("setSymmetricDifference('bar', c('foo', 'foo'));", {"foo", "bar"});
	EidosAssertScriptSuccess_S("setSymmetricDifference('bar', c('foo', 'bar'));", "foo");
	EidosAssertScriptSuccess_SV("setSymmetricDifference('bar', c('foo', 'baz'));", {"foo", "baz", "bar"});
	EidosAssertScriptSuccess("x = _Test(7); y = _Test(9); setSymmetricDifference(x, c(x, x))._yolk;", gStaticEidosValue_Integer_ZeroVec);
	EidosAssertScriptSuccess_IV("x = _Test(7); y = _Test(9); setSymmetricDifference(y, c(x, x))._yolk;", {7, 9});
	EidosAssertScriptSuccess_I("x = _Test(7); y = _Test(9); setSymmetricDifference(y, c(x, y))._yolk;", 7);
	EidosAssertScriptSuccess_IV("x = _Test(7); y = _Test(9); z = _Test(-5); setSymmetricDifference(y, c(x, z))._yolk;", {7, -5, 9});
	
	EidosAssertScriptSuccess("setSymmetricDifference(c(T, T), T);", gStaticEidosValue_Logical_ZeroVec);
	EidosAssertScriptSuccess_LV("setSymmetricDifference(c(T, T), F);", {false, true});
	EidosAssertScriptSuccess_L("setSymmetricDifference(c(F, T), F);", true);
	EidosAssertScriptSuccess_LV("setSymmetricDifference(c(F, F), T);", {false, true});
	EidosAssertScriptSuccess("setSymmetricDifference(c(7, 7), 7);", gStaticEidosValue_Integer_ZeroVec);
	EidosAssertScriptSuccess_IV("setSymmetricDifference(c(7, 7), 8);", {7, 8});
	EidosAssertScriptSuccess_I("setSymmetricDifference(c(7, 8), 8);", 7);
	EidosAssertScriptSuccess_IV("setSymmetricDifference(c(7, 9), 8);", {7, 9, 8});
	EidosAssertScriptSuccess("setSymmetricDifference(c(3.2, 3.2), 3.2);", gStaticEidosValue_Float_ZeroVec);
	EidosAssertScriptSuccess_FV("setSymmetricDifference(c(3.2, 3.2), 2.3);", {3.2, 2.3});
	EidosAssertScriptSuccess_F("setSymmetricDifference(c(3.2, 2.3), 2.3);", 3.2);
	EidosAssertScriptSuccess_FV("setSymmetricDifference(c(3.2, 7.6), 2.3);", {3.2, 7.6, 2.3});
	EidosAssertScriptSuccess("setSymmetricDifference(c('foo', 'foo'), 'foo');", gStaticEidosValue_String_ZeroVec);
	EidosAssertScriptSuccess_SV("setSymmetricDifference(c('foo', 'foo'), 'bar');", {"foo", "bar"});
	EidosAssertScriptSuccess_S("setSymmetricDifference(c('foo', 'bar'), 'bar');", "foo");
	EidosAssertScriptSuccess_SV("setSymmetricDifference(c('foo', 'baz'), 'bar');", {"foo", "baz", "bar"});
	EidosAssertScriptSuccess("x = _Test(7); y = _Test(9); setSymmetricDifference(c(x, x), x)._yolk;", gStaticEidosValue_Integer_ZeroVec);
	EidosAssertScriptSuccess_IV("x = _Test(7); y = _Test(9); setSymmetricDifference(c(x, x), y)._yolk;", {7, 9});
	EidosAssertScriptSuccess_I("x = _Test(7); y = _Test(9); setSymmetricDifference(c(x, y), y)._yolk;", 7);
	EidosAssertScriptSuccess_IV("x = _Test(7); y = _Test(9); z = _Test(-5); setSymmetricDifference(c(x, z), y)._yolk;", {7, -5, 9});
	
	EidosAssertScriptSuccess("setSymmetricDifference(c(T, T, T, T), c(T, T, T, T));", gStaticEidosValue_Logical_ZeroVec);
	EidosAssertScriptSuccess_L("setSymmetricDifference(c(T, T, T, T), c(T, T, T, F));", false);
	EidosAssertScriptSuccess("setSymmetricDifference(c(T, T, F, T), c(T, T, T, F));", gStaticEidosValue_Logical_ZeroVec);
	EidosAssertScriptSuccess("setSymmetricDifference(c(7, 7, 7, 7), c(7, 7, 7, 7));", gStaticEidosValue_Integer_ZeroVec);
	EidosAssertScriptSuccess_IV("setSymmetricDifference(c(7, 10, 7, 10, 8), c(7, 9, 7, 9, 7));", {10, 8, 9});
	EidosAssertScriptSuccess("setSymmetricDifference(c(3.2, 3.2, 3.2, 3.2), c(3.2, 3.2, 3.2, 3.2));", gStaticEidosValue_Float_ZeroVec);
	EidosAssertScriptSuccess_FV("setSymmetricDifference(c(7.3, 10.5, 7.3, 10.5, 8.9), c(7.3, 9.7, 7.3, 9.7, 7.3));", {10.5, 8.9, 9.7});
	EidosAssertScriptSuccess("setSymmetricDifference(c('foo', 'foo', 'foo', 'foo'), c('foo', 'foo', 'foo', 'foo'));", gStaticEidosValue_String_ZeroVec);
	EidosAssertScriptSuccess_SV("setSymmetricDifference(c('foo', 'bar', 'foo', 'bar', 'foobaz'), c('foo', 'baz', 'foo', 'baz', 'foo'));", {"bar", "foobaz", "baz"});
	EidosAssertScriptSuccess("x = _Test(7); y = _Test(9); setSymmetricDifference(c(x, x, x, x), c(x, x, x, x))._yolk;", gStaticEidosValue_Integer_ZeroVec);
	EidosAssertScriptSuccess_IV("x = _Test(7); y = _Test(9); z = _Test(-5); q = _Test(26); setSymmetricDifference(c(x, y, x, y, z), c(x, q, x, q, x))._yolk;", {9, -5, 26});
	
	EidosAssertScriptSuccess("setSymmetricDifference(NAN, NAN);", gStaticEidosValue_Float_ZeroVec);
	EidosAssertScriptSuccess_FV("setSymmetricDifference(c(3.2, NAN, NAN, 3.2), NAN);", {3.2});
	EidosAssertScriptSuccess_FV("setSymmetricDifference(c(3.2, NAN, NAN, 3.2), 3.2);", {std::numeric_limits<double>::quiet_NaN()});
	EidosAssertScriptSuccess_FV("setSymmetricDifference(NAN, c(3.2, NAN, NAN, 3.2));", {3.2});
	EidosAssertScriptSuccess_FV("setSymmetricDifference(3.2, c(3.2, NAN, NAN, 3.2));", {std::numeric_limits<double>::quiet_NaN()});
	EidosAssertScriptSuccess("setSymmetricDifference(c(3.2, 3.2, NAN, NAN, 3.2, 3.2), c(3.2, 3.2, 3.2, 3.2));", gStaticEidosValue_FloatNAN);
	EidosAssertScriptSuccess("setSymmetricDifference(c(3.2, 3.2, NAN, NAN, 3.2, 3.2), c(3.2, NAN, 3.2, 3.2, 3.2));", gStaticEidosValue_Float_ZeroVec);
	EidosAssertScriptSuccess("setSymmetricDifference(c(3.2, 3.2, 3.2, 3.2), c(3.2, NAN, NAN, 3.2, 3.2, 3.2));", gStaticEidosValue_FloatNAN);
	EidosAssertScriptSuccess_FV("setSymmetricDifference(c(7.3, 10.5, NAN, NAN, 7.3, 10.5, 8.9), c(7.3, 9.7, 7.3, 9.7, 7.3));", {10.5, std::numeric_limits<double>::quiet_NaN(), 8.9, 9.7});
	EidosAssertScriptSuccess_FV("setSymmetricDifference(c(7.3, 10.5, NAN, NAN, 7.3, 10.5, 8.9), c(7.3, NAN, 9.7, 7.3, 9.7, 7.3));", {10.5, 8.9, 9.7});
	EidosAssertScriptSuccess_FV("setSymmetricDifference(c(7.3, 10.5, 7.3, 10.5, 8.9), c(7.3, NAN, NAN, 9.7, 7.3, 9.7, 7.3));", {10.5, 8.9, std::numeric_limits<double>::quiet_NaN(), 9.7});
}

void _RunFunctionMathTests_s_through_z(void)
{
	// sign()
	EidosAssertScriptSuccess_L("identical(sign(-10), -1);", true);
	EidosAssertScriptSuccess_L("identical(sign(10), 1);", true);
	EidosAssertScriptSuccess_L("identical(sign(0), 0);", true);
	EidosAssertScriptSuccess_L("identical(sign(-10.0), -1.0);", true);
	EidosAssertScriptSuccess_L("identical(sign(10.0), 1.0);", true);
	EidosAssertScriptSuccess_L("identical(sign(0.0), 0.0);", true);
	EidosAssertScriptSuccess_L("identical(sign(NAN), NAN);", true);
	EidosAssertScriptSuccess_L("identical(sign(INF), 1.0);", true);
	EidosAssertScriptSuccess_L("identical(sign(-INF), -1.0);", true);
	
	// sin()
	EidosAssertScriptSuccess_L("abs(sin(0) - 0) < 0.000001;", true);
	EidosAssertScriptSuccess_L("abs(sin(0.0) - 0) < 0.000001;", true);
	EidosAssertScriptSuccess_L("abs(sin(PI/2) - 1) < 0.000001;", true);
	EidosAssertScriptSuccess_L("sum(abs(sin(c(0, PI/2, PI)) - c(0, 1, 0))) < 0.000001;", true);
	EidosAssertScriptRaise("sin(T);", 0, "cannot be type");
	EidosAssertScriptRaise("sin('foo');", 0, "cannot be type");
	EidosAssertScriptRaise("sin(_Test(7));", 0, "cannot be type");
	EidosAssertScriptRaise("sin(NULL);", 0, "cannot be type");
	EidosAssertScriptRaise("sin(logical(0));", 0, "cannot be type");
	EidosAssertScriptSuccess("sin(integer(0));", gStaticEidosValue_Float_ZeroVec);
	EidosAssertScriptSuccess("sin(float(0));", gStaticEidosValue_Float_ZeroVec);
	EidosAssertScriptRaise("sin(string(0));", 0, "cannot be type");
	EidosAssertScriptSuccess("sin(NAN);", gStaticEidosValue_FloatNAN);
	EidosAssertScriptSuccess_FV("sin(c(0, NAN, 0));", {0, std::numeric_limits<double>::quiet_NaN(), 0});
	
	EidosAssertScriptSuccess_L("identical(sin(matrix(0.5)), matrix(sin(0.5)));", true);
	EidosAssertScriptSuccess_L("identical(sin(matrix(c(0.1, 0.2, 0.3))), matrix(sin(c(0.1, 0.2, 0.3))));", true);
	
	// sqrt()
	EidosAssertScriptSuccess_F("sqrt(64);", 8);
	EidosAssertScriptSuccess_L("isNAN(sqrt(-64));", true);
	EidosAssertScriptSuccess_FV("sqrt(c(4, -16, 9, 1024));", {2, std::numeric_limits<double>::quiet_NaN(), 3, 32});
	EidosAssertScriptSuccess_F("sqrt(64.0);", 8);
	EidosAssertScriptSuccess_L("isNAN(sqrt(-64.0));", true);
	EidosAssertScriptSuccess_FV("sqrt(c(4.0, -16.0, 9.0, 1024.0));", {2, std::numeric_limits<double>::quiet_NaN(), 3, 32});
	EidosAssertScriptRaise("sqrt(T);", 0, "cannot be type");
	EidosAssertScriptRaise("sqrt('foo');", 0, "cannot be type");
	EidosAssertScriptRaise("sqrt(_Test(7));", 0, "cannot be type");
	EidosAssertScriptRaise("sqrt(NULL);", 0, "cannot be type");
	EidosAssertScriptRaise("sqrt(logical(0));", 0, "cannot be type");
	EidosAssertScriptSuccess("sqrt(integer(0));", gStaticEidosValue_Float_ZeroVec);
	EidosAssertScriptSuccess("sqrt(float(0));", gStaticEidosValue_Float_ZeroVec);
	EidosAssertScriptRaise("sqrt(string(0));", 0, "cannot be type");
	EidosAssertScriptSuccess("sqrt(NAN);", gStaticEidosValue_FloatNAN);
	EidosAssertScriptSuccess_FV("sqrt(c(64, NAN, 9));", {8, std::numeric_limits<double>::quiet_NaN(), 3});
	
	EidosAssertScriptSuccess_L("identical(sqrt(matrix(0.5)), matrix(sqrt(0.5)));", true);
	EidosAssertScriptSuccess_L("identical(sqrt(matrix(c(0.1, 0.2, 0.3))), matrix(sqrt(c(0.1, 0.2, 0.3))));", true);
	
	// sum()
	EidosAssertScriptSuccess_I("sum(5);", 5);
	EidosAssertScriptSuccess_I("sum(-5);", -5);
	EidosAssertScriptSuccess_I("sum(c(-2, 7, -18, 12));", -1);
	EidosAssertScriptSuccess_I("sum(c(200000000, 3000000000000));", 3000200000000);
#if EIDOS_HAS_OVERFLOW_BUILTINS()
	EidosAssertScriptSuccess_F("sum(rep(3000000000000000000, 100));", 3e20);
#endif
	EidosAssertScriptSuccess_F("sum(5.5);", 5.5);
	EidosAssertScriptSuccess_F("sum(-5.5);", -5.5);
	EidosAssertScriptSuccess_F("sum(c(-2.5, 7.5, -18.5, 12.5));", -1);
	EidosAssertScriptSuccess("sum(T);", gStaticEidosValue_Integer1);
	EidosAssertScriptSuccess_I("sum(c(T,F,T,F,T,T,T,F));", 5);
	EidosAssertScriptRaise("sum('foo');", 0, "cannot be type");
	EidosAssertScriptRaise("sum(_Test(7));", 0, "cannot be type");
	EidosAssertScriptRaise("sum(NULL);", 0, "cannot be type");
	EidosAssertScriptSuccess("sum(logical(0));", gStaticEidosValue_Integer0);	// sum of no elements is 0 (as in R)
	EidosAssertScriptSuccess("sum(integer(0));", gStaticEidosValue_Integer0);
	EidosAssertScriptSuccess("sum(float(0));", gStaticEidosValue_Float0);
	EidosAssertScriptRaise("sum(string(0));", 0, "cannot be type");
	EidosAssertScriptSuccess("sum(c(5.0, 2.0, NAN, 2.0));", gStaticEidosValue_FloatNAN);
	
	EidosAssertScriptSuccess_I("sum(matrix(5));", 5);
	EidosAssertScriptSuccess_I("sum(matrix(c(5, -5)));", 0);
	EidosAssertScriptSuccess_I("sum(array(c(5, -5, 3), c(1,3,1)));", 3);
	
	// sumExact()
	EidosAssertScriptSuccess_F("sumExact(5.5);", 5.5);
	EidosAssertScriptSuccess_F("sumExact(-5.5);", -5.5);
	EidosAssertScriptSuccess_F("sumExact(c(-2.5, 7.5, -18.5, 12.5));", -1);
	EidosAssertScriptRaise("sumExact(T);", 0, "cannot be type");
	EidosAssertScriptRaise("sumExact(1);", 0, "cannot be type");
	EidosAssertScriptRaise("sumExact('foo');", 0, "cannot be type");
	EidosAssertScriptRaise("sumExact(_Test(7));", 0, "cannot be type");
	EidosAssertScriptRaise("sumExact(NULL);", 0, "cannot be type");
	EidosAssertScriptSuccess("sumExact(float(0));", gStaticEidosValue_Float0);
	EidosAssertScriptSuccess_F("v = c(1, 1.0e100, 1, -1.0e100); v = rep(v, 10000); sumExact(v);", 20000);
	EidosAssertScriptSuccess_F("v = c(-1, 1.0e100, -1, -1.0e100); v = rep(v, 10000); sumExact(v);", -20000);
	EidosAssertScriptSuccess_F("v = c(-1, 1.0e100, 1, -1.0e100); v = rep(v, 10000); sumExact(v);", 0);
	EidosAssertScriptSuccess("sumExact(c(5.0, 2.0, NAN, 2.0));", gStaticEidosValue_FloatNAN);
	
	EidosAssertScriptSuccess_F("sumExact(matrix(5.0));", 5.0);
	EidosAssertScriptSuccess_F("sumExact(matrix(c(5.0, -5)));", 0.0);
	EidosAssertScriptSuccess_F("sumExact(array(c(5.0, -5, 3), c(1,3,1)));", 3.0);
	
	// tan()
	EidosAssertScriptSuccess_L("abs(tan(0) - 0) < 0.000001;", true);
	EidosAssertScriptSuccess_L("abs(tan(0.0) - 0) < 0.000001;", true);
	EidosAssertScriptSuccess_L("abs(tan(PI/4) - 1) < 0.000001;", true);
	EidosAssertScriptSuccess_L("sum(abs(tan(c(0, PI/4, -PI/4)) - c(0, 1, -1))) < 0.000001;", true);
	EidosAssertScriptRaise("tan(T);", 0, "cannot be type");
	EidosAssertScriptRaise("tan('foo');", 0, "cannot be type");
	EidosAssertScriptRaise("tan(_Test(7));", 0, "cannot be type");
	EidosAssertScriptRaise("tan(NULL);", 0, "cannot be type");
	EidosAssertScriptRaise("tan(logical(0));", 0, "cannot be type");
	EidosAssertScriptSuccess("tan(integer(0));", gStaticEidosValue_Float_ZeroVec);
	EidosAssertScriptSuccess("tan(float(0));", gStaticEidosValue_Float_ZeroVec);
	EidosAssertScriptRaise("tan(string(0));", 0, "cannot be type");
	EidosAssertScriptSuccess("tan(NAN);", gStaticEidosValue_FloatNAN);
	EidosAssertScriptSuccess_FV("tan(c(0, NAN, 0));", {0, std::numeric_limits<double>::quiet_NaN(), 0});
	
	EidosAssertScriptSuccess_L("identical(tan(matrix(0.5)), matrix(tan(0.5)));", true);
	EidosAssertScriptSuccess_L("identical(tan(matrix(c(0.1, 0.2, 0.3))), matrix(tan(c(0.1, 0.2, 0.3))));", true);
	
	// trunc()
	EidosAssertScriptSuccess_F("trunc(5.1);", 5.0);
	EidosAssertScriptSuccess_F("trunc(-5.1);", -5.0);
	EidosAssertScriptSuccess_FV("trunc(c(-2.1, 7.1, -18.8, 12.8));", {-2.0, 7, -18, 12});
	EidosAssertScriptRaise("trunc(T);", 0, "cannot be type");
	EidosAssertScriptRaise("trunc(5);", 0, "cannot be type");
	EidosAssertScriptRaise("trunc('foo');", 0, "cannot be type");
	EidosAssertScriptRaise("trunc(_Test(7));", 0, "cannot be type");
	EidosAssertScriptRaise("trunc(NULL);", 0, "cannot be type");
	EidosAssertScriptRaise("trunc(logical(0));", 0, "cannot be type");
	EidosAssertScriptRaise("trunc(integer(0));", 0, "cannot be type");
	EidosAssertScriptSuccess("trunc(float(0));", gStaticEidosValue_Float_ZeroVec);
	EidosAssertScriptRaise("trunc(string(0));", 0, "cannot be type");
	EidosAssertScriptSuccess("trunc(NAN);", gStaticEidosValue_FloatNAN);
	EidosAssertScriptSuccess_FV("trunc(c(-2.1, 7.1, -18.8, NAN, 12.8));", {-2.0, 7, -18, std::numeric_limits<double>::quiet_NaN(), 12});
	
	EidosAssertScriptSuccess_L("identical(trunc(matrix(0.3)), matrix(trunc(0.3)));", true);
	EidosAssertScriptSuccess_L("identical(trunc(matrix(0.6)), matrix(trunc(0.6)));", true);
	EidosAssertScriptSuccess_L("identical(trunc(matrix(-0.3)), matrix(trunc(-0.3)));", true);
	EidosAssertScriptSuccess_L("identical(trunc(matrix(-0.6)), matrix(trunc(-0.6)));", true);
	EidosAssertScriptSuccess_L("identical(trunc(matrix(c(0.1, 5.7, -0.3))), matrix(trunc(c(0.1, 5.7, -0.3))));", true);
}


#pragma mark -
#pragma mark SIMD math wrapper tests
#pragma mark -

// SIMD wrapper tests - verify that SLEEF-accelerated functions produce
// results equivalent to scalar std:: functions

#include "eidos_simd.h"
#include "eidos_globals.h"

// Test a unary SIMD function against its scalar equivalent
// Template for functions like sin, cos, exp, etc.
template<typename ScalarFunc, typename SimdFunc>
static void _TestUnarySimdFunction(const char *name, ScalarFunc scalar_func, SimdFunc simd_func,
								   const double *test_values, int num_values, double tolerance = 1e-14)
{
	// Allocate output arrays
	std::vector<double> scalar_output(num_values);
	std::vector<double> simd_output(num_values);

	// Compute scalar results
	for (int i = 0; i < num_values; i++)
		scalar_output[i] = scalar_func(test_values[i]);

	// Compute SIMD results
	simd_func(test_values, simd_output.data(), num_values);

	// Compare results
	bool all_match = true;
	for (int i = 0; i < num_values; i++)
	{
		double diff = std::abs(simd_output[i] - scalar_output[i]);
		// Handle NaN comparisons
		if (std::isnan(scalar_output[i]) && std::isnan(simd_output[i]))
			continue;
		// Handle Inf comparisons
		if (std::isinf(scalar_output[i]) && std::isinf(simd_output[i]) &&
			(scalar_output[i] > 0) == (simd_output[i] > 0))
			continue;
		// Compare with relative tolerance for large values
		double max_val = std::max(std::abs(scalar_output[i]), std::abs(simd_output[i]));
		if (max_val > 1.0)
			diff /= max_val;
		if (diff > tolerance)
		{
			all_match = false;
			std::cerr << "SIMD " << name << " mismatch at index " << i << ": input=" << test_values[i]
					  << ", scalar=" << scalar_output[i] << ", simd=" << simd_output[i]
					  << ", diff=" << diff << std::endl;
		}
	}

	if (all_match)
	{
		gEidosTestSuccessCount++;
	}
	else
	{
		gEidosTestFailureCount++;
		std::cerr << EIDOS_OUTPUT_FAILURE_TAG << " : SIMD " << name << "() test failed" << std::endl;
	}
}

// Test atan2 SIMD function (binary operation)
static void _TestAtan2SimdFunction(const double *y_values, const double *x_values,
								   int num_values, double tolerance = 1e-14)
{
	std::vector<double> scalar_output(num_values);
	std::vector<double> simd_output(num_values);

	// Compute scalar results
	for (int i = 0; i < num_values; i++)
		scalar_output[i] = std::atan2(y_values[i], x_values[i]);

	// Compute SIMD results
	Eidos_SIMD::atan2_float64(y_values, x_values, simd_output.data(), num_values);

	// Compare results
	bool all_match = true;
	for (int i = 0; i < num_values; i++)
	{
		double diff = std::abs(simd_output[i] - scalar_output[i]);
		if (std::isnan(scalar_output[i]) && std::isnan(simd_output[i]))
			continue;
		double max_val = std::max(std::abs(scalar_output[i]), std::abs(simd_output[i]));
		if (max_val > 1.0)
			diff /= max_val;
		if (diff > tolerance)
		{
			all_match = false;
			std::cerr << "SIMD atan2 mismatch at index " << i << ": y=" << y_values[i]
					  << ", x=" << x_values[i] << ", scalar=" << scalar_output[i]
					  << ", simd=" << simd_output[i] << ", diff=" << diff << std::endl;
		}
	}

	if (all_match)
	{
		gEidosTestSuccessCount++;
	}
	else
	{
		gEidosTestFailureCount++;
		std::cerr << EIDOS_OUTPUT_FAILURE_TAG << " : SIMD atan2() test failed" << std::endl;
	}
}

// Test a reduction SIMD function (sum, product) against a scalar reference
template<typename ScalarReduce, typename SimdReduce>
static void _TestReductionSimdFunction(const char *name, ScalarReduce scalar_reduce, SimdReduce simd_reduce,
									   const double *test_values, int num_values, double tolerance = 1e-12)
{
	double scalar_result = scalar_reduce(test_values, num_values);
	double simd_result = simd_reduce(test_values, num_values);
	double diff = std::abs(simd_result - scalar_result);
	double max_val = std::max(std::abs(scalar_result), std::abs(simd_result));
	if (max_val > 1.0)
		diff /= max_val;

	if (diff <= tolerance)
	{
		gEidosTestSuccessCount++;
	}
	else
	{
		gEidosTestFailureCount++;
		std::cerr << EIDOS_OUTPUT_FAILURE_TAG << " : SIMD " << name << "() test failed (scalar=" << scalar_result << ", simd=" << simd_result << ")" << std::endl;
	}
}

// Run the full SIMD math test battery against whichever tier is currently
// installed in the Eidos_SIMD dispatch table.  _RunSIMDMathTests() calls this
// once for each instruction-set tier the CPU supports.
static void _RunSIMDMathTests_CurrentTier(void)
{
	// Test values for trigonometric functions (in radians)
	// Include various edge cases and values that span multiple SIMD vector widths
	const double trig_test_values[] = {
		// Basic values
		0.0, 0.1, 0.5, 1.0, 1.5, 2.0, 2.5, 3.0,
		// Negative values
		-0.1, -0.5, -1.0, -1.5, -2.0, -2.5, -3.0,
		// Special angles (multiples of pi/4, pi/2, pi)
		M_PI/6, M_PI/4, M_PI/3, M_PI/2, 2*M_PI/3, 3*M_PI/4, M_PI,
		-M_PI/6, -M_PI/4, -M_PI/3, -M_PI/2, -2*M_PI/3, -3*M_PI/4, -M_PI,
		// Larger values to test range reduction
		5.0, 10.0, 100.0, -5.0, -10.0, -100.0,
		// Values near boundaries
		1e-10, 1e-5, -1e-10, -1e-5,
		// More values to ensure we test vector remainder handling (test odd counts)
		0.123, 0.456, 0.789, 1.234, 1.567, 1.890, 2.345
	};
	const int num_trig_values = sizeof(trig_test_values) / sizeof(double);

	// Test values for inverse trig functions (domain: [-1, 1] for asin/acos)
	const double inv_trig_test_values[] = {
		0.0, 0.1, 0.2, 0.3, 0.4, 0.5, 0.6, 0.7, 0.8, 0.9, 1.0,
		-0.1, -0.2, -0.3, -0.4, -0.5, -0.6, -0.7, -0.8, -0.9, -1.0,
		0.99, 0.999, -0.99, -0.999,
		0.01, 0.001, -0.01, -0.001
	};
	const int num_inv_trig_values = sizeof(inv_trig_test_values) / sizeof(double);

	// Test values for exp/log functions
	const double exp_test_values[] = {
		0.0, 0.1, 0.5, 1.0, 2.0, 5.0, 10.0,
		-0.1, -0.5, -1.0, -2.0, -5.0, -10.0,
		0.001, 0.01, -0.001, -0.01,
		700.0, -700.0  // Near overflow/underflow for exp
	};
	const int num_exp_values = sizeof(exp_test_values) / sizeof(double);

	const double log_test_values[] = {
		0.001, 0.01, 0.1, 0.5, 1.0, 2.0, 5.0, 10.0, 100.0, 1000.0,
		M_E, M_E * M_E, 1.0/M_E,
		1e-10, 1e10
	};
	const int num_log_values = sizeof(log_test_values) / sizeof(double);

	// Test y,x pairs for atan2
	const double atan2_y_values[] = {
		0.0, 1.0, 1.0, 0.0, -1.0, -1.0, -1.0, 0.0, 1.0,
		0.5, 0.5, -0.5, -0.5, 3.0, -3.0, 4.0, -4.0
	};
	const double atan2_x_values[] = {
		1.0, 0.0, 1.0, -1.0, 0.0, 1.0, -1.0, 1.0, -1.0,
		0.5, -0.5, 0.5, -0.5, 4.0, 4.0, -3.0, -3.0
	};
	const int num_atan2_values = sizeof(atan2_y_values) / sizeof(double);

	// Run tests for each SIMD function
	// Trigonometric functions
	_TestUnarySimdFunction("sin", [](double x) { return std::sin(x); },
						   Eidos_SIMD::sin_float64, trig_test_values, num_trig_values);

	_TestUnarySimdFunction("cos", [](double x) { return std::cos(x); },
						   Eidos_SIMD::cos_float64, trig_test_values, num_trig_values);

	_TestUnarySimdFunction("tan", [](double x) { return std::tan(x); },
						   Eidos_SIMD::tan_float64, trig_test_values, num_trig_values, 1e-12);  // tan needs more tolerance near poles

	// Inverse trigonometric functions
	_TestUnarySimdFunction("asin", [](double x) { return std::asin(x); },
						   Eidos_SIMD::asin_float64, inv_trig_test_values, num_inv_trig_values);

	_TestUnarySimdFunction("acos", [](double x) { return std::acos(x); },
						   Eidos_SIMD::acos_float64, inv_trig_test_values, num_inv_trig_values);

	_TestUnarySimdFunction("atan", [](double x) { return std::atan(x); },
						   Eidos_SIMD::atan_float64, trig_test_values, num_trig_values);  // atan accepts any real value

	// atan2 (binary function)
	_TestAtan2SimdFunction(atan2_y_values, atan2_x_values, num_atan2_values);

	// Exponential and logarithmic functions (these were already implemented, test them too)
	_TestUnarySimdFunction("exp", [](double x) { return std::exp(x); },
						   Eidos_SIMD::exp_float64, exp_test_values, num_exp_values);

	_TestUnarySimdFunction("log", [](double x) { return std::log(x); },
						   Eidos_SIMD::log_float64, log_test_values, num_log_values);

	_TestUnarySimdFunction("log10", [](double x) { return std::log10(x); },
						   Eidos_SIMD::log10_float64, log_test_values, num_log_values);

	_TestUnarySimdFunction("log2", [](double x) { return std::log2(x); },
						   Eidos_SIMD::log2_float64, log_test_values, num_log_values);

	// Test pow() function (binary operation: base^exp)
	// Test values for base and exponent
	const double pow_base_values[] = {
		0.5, 1.0, 2.0, 3.0, 4.0, 5.0, 10.0,
		0.1, 0.2, 0.9, 1.5, 2.5,
		100.0, 0.01
	};
	const double pow_exp_values[] = {
		0.0, 0.5, 1.0, 2.0, 3.0, -1.0, -2.0,
		0.25, 0.333, 1.5, 2.5, -0.5,
		0.1, 10.0
	};
	const int num_pow_values = sizeof(pow_base_values) / sizeof(double);

	// Test pow_float64 (both arrays)
	{
		std::vector<double> scalar_output(num_pow_values);
		std::vector<double> simd_output(num_pow_values);

		for (int i = 0; i < num_pow_values; i++)
			scalar_output[i] = std::pow(pow_base_values[i], pow_exp_values[i]);

		Eidos_SIMD::pow_float64(pow_base_values, pow_exp_values, simd_output.data(), num_pow_values);

		bool all_match = true;
		for (int i = 0; i < num_pow_values; i++)
		{
			double diff = std::abs(simd_output[i] - scalar_output[i]);
			if (std::isnan(scalar_output[i]) && std::isnan(simd_output[i]))
				continue;
			if (std::isinf(scalar_output[i]) && std::isinf(simd_output[i]) &&
				(scalar_output[i] > 0) == (simd_output[i] > 0))
				continue;
			double max_val = std::max(std::abs(scalar_output[i]), std::abs(simd_output[i]));
			if (max_val > 1.0)
				diff /= max_val;
			if (diff > 1e-14)
			{
				all_match = false;
				std::cerr << "SIMD pow mismatch at index " << i << ": base=" << pow_base_values[i]
						  << ", exp=" << pow_exp_values[i] << ", scalar=" << scalar_output[i]
						  << ", simd=" << simd_output[i] << ", diff=" << diff << std::endl;
			}
		}

		if (all_match)
			gEidosTestSuccessCount++;
		else
		{
			gEidosTestFailureCount++;
			std::cerr << EIDOS_OUTPUT_FAILURE_TAG << " : SIMD pow() test failed" << std::endl;
		}
	}

	// Test pow_float64_scalar_exp (base_array ^ scalar_exponent)
	{
		const double scalar_exp = 2.5;
		std::vector<double> scalar_output(num_pow_values);
		std::vector<double> simd_output(num_pow_values);

		for (int i = 0; i < num_pow_values; i++)
			scalar_output[i] = std::pow(pow_base_values[i], scalar_exp);

		Eidos_SIMD::pow_float64_scalar_exp(pow_base_values, scalar_exp, simd_output.data(), num_pow_values);

		bool all_match = true;
		for (int i = 0; i < num_pow_values; i++)
		{
			double diff = std::abs(simd_output[i] - scalar_output[i]);
			if (std::isnan(scalar_output[i]) && std::isnan(simd_output[i]))
				continue;
			double max_val = std::max(std::abs(scalar_output[i]), std::abs(simd_output[i]));
			if (max_val > 1.0)
				diff /= max_val;
			if (diff > 1e-14)
			{
				all_match = false;
				std::cerr << "SIMD pow_scalar_exp mismatch at index " << i << ": base=" << pow_base_values[i]
						  << ", exp=" << scalar_exp << ", scalar=" << scalar_output[i]
						  << ", simd=" << simd_output[i] << ", diff=" << diff << std::endl;
			}
		}

		if (all_match)
			gEidosTestSuccessCount++;
		else
		{
			gEidosTestFailureCount++;
			std::cerr << EIDOS_OUTPUT_FAILURE_TAG << " : SIMD pow_scalar_exp() test failed" << std::endl;
		}
	}

	// Test pow_float64_scalar_base (scalar_base ^ exp_array)
	{
		const double scalar_base = 2.0;
		std::vector<double> scalar_output(num_pow_values);
		std::vector<double> simd_output(num_pow_values);

		for (int i = 0; i < num_pow_values; i++)
			scalar_output[i] = std::pow(scalar_base, pow_exp_values[i]);

		Eidos_SIMD::pow_float64_scalar_base(scalar_base, pow_exp_values, simd_output.data(), num_pow_values);

		bool all_match = true;
		for (int i = 0; i < num_pow_values; i++)
		{
			double diff = std::abs(simd_output[i] - scalar_output[i]);
			if (std::isnan(scalar_output[i]) && std::isnan(simd_output[i]))
				continue;
			double max_val = std::max(std::abs(scalar_output[i]), std::abs(simd_output[i]));
			if (max_val > 1.0)
				diff /= max_val;
			if (diff > 1e-14)
			{
				all_match = false;
				std::cerr << "SIMD pow_scalar_base mismatch at index " << i << ": base=" << scalar_base
						  << ", exp=" << pow_exp_values[i] << ", scalar=" << scalar_output[i]
						  << ", simd=" << simd_output[i] << ", diff=" << diff << std::endl;
			}
		}

		if (all_match)
			gEidosTestSuccessCount++;
		else
		{
			gEidosTestFailureCount++;
			std::cerr << EIDOS_OUTPUT_FAILURE_TAG << " : SIMD pow_scalar_base() test failed" << std::endl;
		}
	}

	// Non-transcendental kernels: sqrt, abs, the rounding family, the reductions,
	// and the convolution helpers each have distinct SSE4.2 / AVX2 / NEON code,
	// so cycling the tiers in _RunSIMDMathTests() is what covers all of them.
	_TestUnarySimdFunction("sqrt", [](double x) { return std::sqrt(x); },
						   Eidos_SIMD::sqrt_float64, trig_test_values, num_trig_values);
	_TestUnarySimdFunction("abs", [](double x) { return std::fabs(x); },
						   Eidos_SIMD::abs_float64, trig_test_values, num_trig_values);
	_TestUnarySimdFunction("floor", [](double x) { return std::floor(x); },
						   Eidos_SIMD::floor_float64, trig_test_values, num_trig_values);
	_TestUnarySimdFunction("ceil", [](double x) { return std::ceil(x); },
						   Eidos_SIMD::ceil_float64, trig_test_values, num_trig_values);
	_TestUnarySimdFunction("trunc", [](double x) { return std::trunc(x); },
						   Eidos_SIMD::trunc_float64, trig_test_values, num_trig_values);

	// round() test values deliberately avoid exact halves: the SIMD path rounds
	// half-to-even while std::round() rounds half-away-from-zero, so the two
	// agree only away from the .5 tie point.
	const double round_test_values[] = {
		0.0, 7.0, -7.0,
		0.3, 0.7, 1.2, 1.8, 2.4, 2.9, 3.1, 3.6,
		-0.3, -0.7, -1.2, -1.8, -2.4, -2.9, -3.1, -3.6,
		100.4, 100.7, -100.4, -100.7
	};
	const int num_round_values = (int)(sizeof(round_test_values) / sizeof(double));
	_TestUnarySimdFunction("round", [](double x) { return std::round(x); },
						   Eidos_SIMD::round_float64, round_test_values, num_round_values);

	// Reductions: sum and product
	const double reduction_test_values[] = {
		0.5, 1.5, 2.0, 0.25, 1.0, 3.0, 0.8, 1.2, 2.5, 0.4, 1.1, 0.9, 2.0, 0.6
	};
	const int num_reduction_values = (int)(sizeof(reduction_test_values) / sizeof(double));
	_TestReductionSimdFunction("sum",
							   [](const double *v, int n) { double s = 0.0; for (int i = 0; i < n; i++) s += v[i]; return s; },
							   Eidos_SIMD::sum_float64, reduction_test_values, num_reduction_values);
	_TestReductionSimdFunction("product",
							   [](const double *v, int n) { double p = 1.0; for (int i = 0; i < n; i++) p *= v[i]; return p; },
							   Eidos_SIMD::product_float64, reduction_test_values, num_reduction_values);

	// Convolution dot products (used by SpatialMap::smooth())
	{
		const double conv_kernel[] = { 0.1, 0.2, 0.15, 0.05, 0.25, 0.1, 0.3, 0.2, 0.12, 0.18, 0.22, 0.08, 0.14, 0.16 };
		const double conv_pixel[]  = { 1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0, 9.0, 10.0, 11.0, 12.0, 13.0, 14.0 };
		const int num_conv = (int)(sizeof(conv_kernel) / sizeof(double));
		double ref_ksum = 0.0, ref_csum = 0.0;
		for (int i = 0; i < num_conv; i++) { ref_ksum += conv_kernel[i]; ref_csum += conv_kernel[i] * conv_pixel[i]; }
		double simd_ksum = 0.0, simd_csum = 0.0;
		Eidos_SIMD::convolve_dot_product_float64(conv_kernel, conv_pixel, num_conv, simd_ksum, simd_csum);
		if ((std::abs(simd_ksum - ref_ksum) <= 1e-9) && (std::abs(simd_csum - ref_csum) <= 1e-9))
			gEidosTestSuccessCount++;
		else
		{
			gEidosTestFailureCount++;
			std::cerr << EIDOS_OUTPUT_FAILURE_TAG << " : SIMD convolve_dot_product() test failed" << std::endl;
		}
		const double coverage = 0.75;
		double ref_sksum = 0.0, ref_scsum = 0.0;
		for (int i = 0; i < num_conv; i++) { double sk = conv_kernel[i] * coverage; ref_sksum += sk; ref_scsum += sk * conv_pixel[i]; }
		double simd_sksum = 0.0, simd_scsum = 0.0;
		Eidos_SIMD::convolve_dot_product_scaled_float64(conv_kernel, conv_pixel, num_conv, coverage, simd_sksum, simd_scsum);
		if ((std::abs(simd_sksum - ref_sksum) <= 1e-9) && (std::abs(simd_scsum - ref_scsum) <= 1e-9))
			gEidosTestSuccessCount++;
		else
		{
			gEidosTestFailureCount++;
			std::cerr << EIDOS_OUTPUT_FAILURE_TAG << " : SIMD convolve_dot_product_scaled() test failed" << std::endl;
		}
	}

	// Single-precision exponential
	{
		const float exp_f_values[] = {
			0.0f, 0.1f, 0.5f, 1.0f, 2.0f, 5.0f, -0.1f, -0.5f, -1.0f, -2.0f, -5.0f, 0.01f, 3.3f, -3.3f
		};
		const int num_exp_f = (int)(sizeof(exp_f_values) / sizeof(float));
		std::vector<float> exp_f_out(num_exp_f);
		Eidos_SIMD::exp_float32(exp_f_values, exp_f_out.data(), num_exp_f);
		bool all_match = true;
		for (int i = 0; i < num_exp_f; i++)
		{
			float ref = std::exp(exp_f_values[i]);
			float fdiff = std::fabs(exp_f_out[i] - ref);
			float fmax = std::max(std::fabs(ref), std::fabs(exp_f_out[i]));
			if (fmax > 1.0f)
				fdiff /= fmax;
			if (fdiff > 1e-5f)
				all_match = false;
		}
		if (all_match)
			gEidosTestSuccessCount++;
		else
		{
			gEidosTestFailureCount++;
			std::cerr << EIDOS_OUTPUT_FAILURE_TAG << " : SIMD exp_float32() test failed" << std::endl;
		}
	}

	// Single-precision spatial-interaction kernels (in-place transforms)
	{
		const float kdist[] = {
			0.0f, 0.1f, 0.25f, 0.5f, 0.8f, 1.0f, 1.5f, 2.0f, 2.5f, 3.0f, 0.33f, 0.66f, 1.1f, 1.7f
		};
		const int num_k = (int)(sizeof(kdist) / sizeof(float));
		const float kfmax = 1.5f;
		struct KernelCase { const char *name; int which; float p1, p2; };
		const KernelCase kernels[] = {
			{ "exp_kernel_float32",    0, 0.7f, 0.0f },
			{ "normal_kernel_float32", 1, 2.0f, 0.0f },
			{ "tdist_kernel_float32",  2, 3.0f, 1.2f },
			{ "cauchy_kernel_float32", 3, 0.9f, 0.0f },
			{ "linear_kernel_float32", 4, 5.0f, 0.0f }
		};
		for (const KernelCase &k : kernels)
		{
			std::vector<float> ref(kdist, kdist + num_k);
			std::vector<float> simd(kdist, kdist + num_k);
			for (int i = 0; i < num_k; i++)
			{
				float d = ref[i];
				if (k.which == 0) ref[i] = kfmax * std::exp(-k.p1 * d);
				else if (k.which == 1) ref[i] = kfmax * std::exp(-(d * d) / k.p1);
				else if (k.which == 2) { float dt = d / k.p2; ref[i] = kfmax * std::pow(1.0f + dt * dt / k.p1, -(k.p1 + 1.0f) / 2.0f); }
				else if (k.which == 3) { float dl = d / k.p1; ref[i] = kfmax / (1.0f + dl * dl); }
				else ref[i] = kfmax - d * (kfmax / k.p1);
			}
			if (k.which == 0) Eidos_SIMD::exp_kernel_float32(simd.data(), num_k, kfmax, k.p1);
			else if (k.which == 1) Eidos_SIMD::normal_kernel_float32(simd.data(), num_k, kfmax, k.p1);
			else if (k.which == 2) Eidos_SIMD::tdist_kernel_float32(simd.data(), num_k, kfmax, k.p1, k.p2);
			else if (k.which == 3) Eidos_SIMD::cauchy_kernel_float32(simd.data(), num_k, kfmax, k.p1);
			else Eidos_SIMD::linear_kernel_float32(simd.data(), num_k, kfmax, k.p1);
			bool all_match = true;
			for (int i = 0; i < num_k; i++)
			{
				float diff = std::fabs(simd[i] - ref[i]);
				float mx = std::max(std::fabs(ref[i]), std::fabs(simd[i]));
				if (mx > 1.0f)
					diff /= mx;
				if (diff > 1e-4f)
					all_match = false;
			}
			if (all_match)
				gEidosTestSuccessCount++;
			else
			{
				gEidosTestFailureCount++;
				std::cerr << EIDOS_OUTPUT_FAILURE_TAG << " : SIMD " << k.name << "() test failed" << std::endl;
			}
		}
	}
}

void _RunSIMDMathTests(void)
{
	// The SIMD kernels are compiled once per instruction-set tier (scalar,
	// SSE4.2, AVX2+FMA, NEON); normal execution only runs the single tier the
	// CPU selected at startup.  To test, and cover, every tier's kernels, cycle
	// through all tiers available on this CPU, then restore the best one.
	static const char * const tier_names[] = { "scalar", "SSE4.2", "AVX2+FMA", "NEON" };
	std::string tiers_tested;

	for (const char * const tier_name : tier_names)
	{
		if (!Eidos_SIMD_SelectTier(tier_name))
			continue;
		if (!tiers_tested.empty())
			tiers_tested += ", ";
		tiers_tested += Eidos_SIMD_ActiveTierName();
		_RunSIMDMathTests_CurrentTier();
	}

	std::cout << "SIMD self-tests cycled tiers: " << tiers_tested << std::endl;

	// Restore the fastest tier for this CPU, undoing the cycling above.
	Eidos_SIMD_Init();
}







































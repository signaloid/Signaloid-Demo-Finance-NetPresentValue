/*
 *	Copyright (c) 2024-2026, Signaloid.
 *
 *	Permission is hereby granted, free of charge, to any person obtaining a copy
 *	of this software and associated documentation files (the "Software"), to deal
 *	in the Software without restriction, including without limitation the rights
 *	to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 *	copies of the Software, and to permit persons to whom the Software is
 *	furnished to do so, subject to the following conditions:
 *
 *	The above copyright notice and this permission notice shall be included in all
 *	copies or substantial portions of the Software.
 *
 *	THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 *	IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 *	FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 *	AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 *	LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 *	OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 *	SOFTWARE.
 */

#pragma once

#include <stddef.h>

#ifdef __cplusplus
extern "C"
{
#endif

/**
 *	@brief	Calculate the Net Present Value (NPV) of an investment with
 *		QuantLib. The initial investment is paid today and one net cash
 *		flow arrives at the end of each year. All cash flows are
 *		discounted with a fixed annually compounded discount rate.
 *
 *		This is the pure model shared by the UxHw and the Monte Carlo
 *		kernels. It is written in C++ because QuantLib is a C++ library,
 *		and it has C linkage so the C kernels can call it.
 *
 *	@param	initialInvestment	: The initial investment.
 *	@param	discountRate		: The fixed annual discount rate.
 *	@param	netCashFlows		: Array of `numberOfYears` yearly net cash flows.
 *	@param	numberOfYears		: Number of years of the investment.
 *	@return	double			: The Net Present Value.
 */
double
calculateNetPresentValue(
	double          initialInvestment,
	double          discountRate,
	const double *  netCashFlows,
	size_t          numberOfYears);

#ifdef __cplusplus
}
#endif

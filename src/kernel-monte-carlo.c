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

#include <stddef.h>
#include "kernel-monte-carlo.h"
#include "kernel.h"
#include "net-present-value.h"

/*
 *	This kernel does not use the UxHw distributional arithmetic API. Instead it
 *	draws scalar net cash flow samples and accumulates one Net Present Value
 *	sample per iteration into `monteCarloOutputSamples`.
 */
double
calculateNetPresentValueMonteCarlo(
	const KernelParameters *    parameters,
	double *                    monteCarloOutputSamples,
	size_t                      numberOfMonteCarloIterations)
{
	double netCashFlows[kDemoSpecificConstantMaxNumberOfYears];

	for (size_t ii = 0; ii < numberOfMonteCarloIterations; ii++)
	{
		setInputVariables(parameters, netCashFlows);

		monteCarloOutputSamples[ii] = calculateNetPresentValue(
			parameters->initialInvestment,
			parameters->discountRate,
			netCashFlows,
			parameters->numberOfYears
		);
	}

	return monteCarloOutputSamples[numberOfMonteCarloIterations - 1];
}

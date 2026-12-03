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

#include <stdbool.h>
#include <uxhw.h>
#include "kernel.h"
#include "kernel-uxhw.h"
#include "kernel-monte-carlo.h"
#include "common.h"

void
setInputVariables(
	const KernelParameters *    parameters,
	double *                    netCashFlows)
{
	for (size_t year = 0; year < parameters->numberOfYears; year++)
	{
		netCashFlows[year] = UxHwDoubleUniformDist(
			kDemoSpecificConstantNetCashFlowUniformMin,
			kDemoSpecificConstantNetCashFlowUniformMax
		);
	}

	return;
}

void
calculateOutputUxHw(
	const KernelParameters *    parameters,
	size_t                      outputSelect,
	double *                    outputVariables)
{
	bool    calculateAllOutputs = (outputSelect == kOutputVariableIndexMax);
	double  netCashFlows[kDemoSpecificConstantMaxNumberOfYears];

	/*
	 *	Draw the (distributional) net cash flows once. When the net cash flow
	 *	distribution is provided by the caller (e.g. read from a file), it is
	 *	one distribution that every year reuses. Each year takes an
	 *	independent copy of it, so that the yearly cash flows are independent
	 *	as they are when drawn by `setInputVariables()`. Without the copy, a
	 *	dependency-tracking core would treat all years as the same value.
	 */
	if (parameters->isInputFromFileEnabled)
	{
		for (size_t year = 0; year < parameters->numberOfYears; year++)
		{
			netCashFlows[year] = UxHwDoubleGetIndependentCopy(parameters->inputVariables[kInputDistributionIndexNetCashFlow]);
		}
	}
	else
	{
		setInputVariables(parameters, netCashFlows);
	}

	if (calculateAllOutputs || (outputSelect == kOutputVariableIndexNetPresentValue))
	{
		outputVariables[kOutputVariableIndexNetPresentValue] = calculateNetPresentValueUxHw(parameters, netCashFlows);
	}

	return;
}

void
calculateOutputMonteCarlo(
	const KernelParameters *    parameters,
	size_t                      outputSelect,
	size_t                      numberOfMonteCarloIterations,
	double *                    outputVariables,
	double *                    monteCarloOutputSamples)
{
	/*
	 *	Monte Carlo mode always selects exactly one output (enforced by the
	 *	caller), so we dispatch to the matching per-output Monte Carlo kernel,
	 *	which runs the iteration loop internally.
	 */
	if (outputSelect == kOutputVariableIndexNetPresentValue)
	{
		/*
		 *	The Net Present Value is a distribution: keep the full sample buffer.
		 */
		outputVariables[kOutputVariableIndexNetPresentValue] = calculateNetPresentValueMonteCarlo(
			parameters,
			monteCarloOutputSamples,
			numberOfMonteCarloIterations
		);
	}

	return;
}

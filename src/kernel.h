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

#include <stdlib.h>
#include <stdbool.h>


typedef enum
{
	kInputDistributionIndexNetCashFlow = 0,
	kInputDistributionIndexMax,
} InputDistributionIndex;

typedef enum
{
	kOutputVariableIndexNetPresentValue = 0,
	kOutputVariableIndexMax,
} OutputVariableIndex;

typedef enum
{
	kDemoSpecificConstantMaxNumberOfYears = 100,
} DemoSpecificConstant;

#define kDemoSpecificConstantNetCashFlowUniformMin  (250.0)
#define kDemoSpecificConstantNetCashFlowUniformMax  (350.0)

/**
 *	@brief	Model parameters consumed by the kernels. The command-line parser
 *		populates it directly, and the caller loads `inputVariables` into
 *		it when reading inputs from a file, so the kernels do not depend on
 *		the command-line handling.
 */
typedef struct
{
	/*
	 *	Number of years of the investment. One net cash flow per year.
	 */
	size_t numberOfYears;

	/*
	 *	Initial investment, paid out at the start of the first year.
	 */
	double initialInvestment;

	/*
	 *	Fixed annual discount rate.
	 */
	double discountRate;

	/*
	 *	Whether `inputVariables` holds the net cash flow distribution read
	 *	from the input CSV file (`-i`), in which case the UxHw kernel uses it
	 *	instead of drawing the default distribution.
	 */
	bool isInputFromFileEnabled;

	/*
	 *	Input distributions loaded from the input CSV file, indexed by
	 *	`InputDistributionIndex`. Only valid when `isInputFromFileEnabled`.
	 */
	double inputVariables[kInputDistributionIndexMax];
} KernelParameters;

/**
 *	@brief	Set the net cash flow of each year by drawing it from its input
 *		distribution via a UxHw call. Each year gets its own constructor
 *		call, so the yearly cash flows are independent. On the Signaloid
 *		platform the UxHw call returns a distributional `double`; when
 *		running natively it returns a single Monte Carlo sample. Shared by
 *		both the UxHw and Monte Carlo kernels.
 *
 *	@param	parameters	: The model parameters.
 *	@param	netCashFlows	: Array of `parameters->numberOfYears` doubles to populate.
 */
void
setInputVariables(
	const KernelParameters *    parameters,
	double *                    netCashFlows);

/**
 *	@brief	UxHw calculation kernel. Computes the selected output(s) with a
 *		single distributional evaluation, writing per-output results into
 *		`outputVariables`.
 *
 *		If `parameters->isInputFromFileEnabled`, the net cash flow
 *		distribution in `parameters->inputVariables` is used instead of
 *		being re-sampled.
 *
 *	@param	parameters	: The model parameters and any loaded input variables.
 *	@param	outputSelect	: Which output to compute, or `kOutputVariableIndexMax` for all.
 *	@param	outputVariables	: Array of size `kOutputVariableIndexMax` to fill.
 */
void
calculateOutputUxHw(
	const KernelParameters *    parameters,
	size_t                      outputSelect,
	double *                    outputVariables);

/**
 *	@brief	Monte Carlo calculation kernel. Runs `numberOfMonteCarloIterations`
 *		independent evaluations of the single selected output into
 *		`monteCarloOutputSamples`, and writes the resulting value into
 *		`outputVariables[outputSelect]`.
 *
 *	@param	parameters			: The model parameters.
 *	@param	outputSelect			: Which output to compute.
 *	@param	numberOfMonteCarloIterations	: Number of Monte Carlo samples to generate.
 *	@param	outputVariables			: Array of size `kOutputVariableIndexMax` to fill.
 *	@param	monteCarloOutputSamples		: Array of `numberOfMonteCarloIterations` doubles, filled with samples.
 */
void
calculateOutputMonteCarlo(
	const KernelParameters *    parameters,
	size_t                      outputSelect,
	size_t                      numberOfMonteCarloIterations,
	double *                    outputVariables,
	double *                    monteCarloOutputSamples);

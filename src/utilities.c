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

#include <math.h>
#include <ctype.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <getopt.h>
#include <errno.h>
#include <uxhw.h>
#include <assert.h>
#include "utilities.h"
#include "common.h"

static const size_t kDefaultNumberOfYears       = 5;
static const double kDefaultInitialInvestment   = 1000.0;
static const double kDefaultDiscountRate        = 0.05;

void
printUsage(void)
{
	fprintf(stderr, "Example: Net Present Value - Signaloid version\n");
	fprintf(stderr, "\n");
	printCommonUsage();
	fprintf(
		stderr,
		"	[-n, --numberOfYears <Number of Years of Investment : size_t in [1, %zu]> (Default: %zu)]\n"
		"	[-c, --initialInvestment <Initial Investment : double> (Default: %.1"SignaloidParticleModifier"lf)]\n"
		"	[-r, --discountRate <Discount Rate : double> (Default: %.3"SignaloidParticleModifier"lf)]\n"
		"\n"
		"	The net cash flow of each year is 'Uniform(%.1"SignaloidParticleModifier"lf, %.1"SignaloidParticleModifier"lf)',\n"
		"	or the distribution of the 'netCashFlow' column of the CSV file given with -i.\n",
		(size_t) kDemoSpecificConstantMaxNumberOfYears,
		kDefaultNumberOfYears,
		kDefaultInitialInvestment,
		kDefaultDiscountRate,
		kDemoSpecificConstantNetCashFlowUniformMin,
		kDemoSpecificConstantNetCashFlowUniformMax
	);
	fprintf(stderr, "\n");

	return;
}

CommonConstantReturnType
setDefaultCommandLineArguments(CommandLineArguments * arguments)
{
	if (arguments == NULL)
	{
		fprintf(stderr, "Error: The provided pointer to arguments is NULL.\n");

		return kCommonConstantReturnTypeError;
	}

	/*
	 *	Older GCC versions have a bug which gives a spurious warning for the C universal zero
	 *	initializer `{0}`. Any workaround makes the code less portable or prevents the common code
	 *	from adding new fields to the `CommonCommandLineArguments` struct. Therefore, we surpress
	 *	this warning.
	 *
	 *	See https://gcc.gnu.org/bugzilla/show_bug.cgi?id=53119.
	 */
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wmissing-braces"
	*arguments = (CommandLineArguments) {
		.common             = (CommonCommandLineArguments) { 0 },
		.kernelParameters   = (KernelParameters) {
			.numberOfYears      = kDefaultNumberOfYears,
			.initialInvestment  = kDefaultInitialInvestment,
			.discountRate       = kDefaultDiscountRate,
		},
	};
#pragma GCC diagnostic pop

	return kCommonConstantReturnTypeSuccess;
}

#ifdef NO_OS_AVAILABLE
CommonConstantReturnType
setNoOSCommandLineArguments(CommandLineArguments * arguments)
{
	if (arguments == NULL)
	{
		fprintf(stderr, "Error: The provided pointer to arguments is NULL.\n");

		return kCommonConstantReturnTypeError;
	}

	/*
	 *	Start from the defaults so that every demo-specific field is initialized,
	 *	then override the ones the no-OS build fixes. The `common` sub-struct is
	 *	zeroed by this call, so it is set explicitly below.
	 */
	if (setDefaultCommandLineArguments(arguments) != kCommonConstantReturnTypeSuccess)
	{
		return kCommonConstantReturnTypeError;
	}

	arguments->common.numberOfMonteCarloIterations  = 1;
	arguments->common.outputSelect                  = kOutputVariableIndexMax;
	arguments->common.isTimingEnabled               = false;
	arguments->common.isMonteCarloMode              = false;
	arguments->common.isOutputJSONMode              = false;
	arguments->common.isWriteToFileEnabled          = false;

	return kCommonConstantReturnTypeSuccess;
}
#endif

CommonConstantReturnType
getCommandLineArguments(int argc, char *  argv[], CommandLineArguments *  arguments)
{
#ifdef NO_OS_AVAILABLE
	/*
	 *	The no-OS build has no command line to parse, so ignore `argc` and `argv`
	 *	and use the hard-coded configuration instead.
	 */
	(void) argc;
	(void) argv;

	puts("Using hard coded command line arguments");

	return setNoOSCommandLineArguments(arguments);

#else
	const char *    numberOfYearsArg        = NULL;
	const char *    initialInvestmentArg    = NULL;
	const char *    discountRateArg         = NULL;

	if (arguments == NULL)
	{
		fprintf(stderr, "Error: The provided pointer to arguments is NULL.\n");

		return kCommonConstantReturnTypeError;
	}

	if (setDefaultCommandLineArguments(arguments) != kCommonConstantReturnTypeSuccess)
	{
		return kCommonConstantReturnTypeError;
	}

	DemoOption options[] = {
		{ .opt = "n", .optAlternative = "numberOfYears",     .hasArg = true, .foundArg = &numberOfYearsArg,     .foundOpt = NULL },
		{ .opt = "c", .optAlternative = "initialInvestment", .hasArg = true, .foundArg = &initialInvestmentArg, .foundOpt = NULL },
		{ .opt = "r", .optAlternative = "discountRate",      .hasArg = true, .foundArg = &discountRateArg,      .foundOpt = NULL },
		{ 0 },
	};

	if (parseArgs(argc, argv, &arguments->common, options) != kCommonConstantReturnTypeSuccess)
	{
		fprintf(stderr, "Error: Parsing command line arguments failed.\n");
		printUsage();

		return kCommonConstantReturnTypeError;
	}

	if (arguments->common.isHelpEnabled)
	{
		printUsage();

		exit(EXIT_SUCCESS);
	}

	/*
	 *	If no output is selected, set `outputSelect` to `kOutputVariableIndexMax`.
	 *	This triggers the demo to compute all outputs.
	 */
	if (!arguments->common.isOutputSelected)
	{
		arguments->common.outputSelect = kOutputVariableIndexMax;
	}

	/*
	 *	When `outputSelect` is set to `kOutputVariableIndexMax`, we cannot be
	 *	in Monte Carlo mode.
	 */
	if (arguments->common.outputSelect == kOutputVariableIndexMax)
	{
		if (arguments->common.isMonteCarloMode)
		{
			fprintf(stderr, "Error: Please select a single output when in Monte Carlo mode.\n");

			return kCommonConstantReturnTypeError;
		}
	}
	/*
	 *	Selected output can never be greater than `kOutputVariableIndexMax`.
	 */
	else if (arguments->common.outputSelect > kOutputVariableIndexMax)
	{
		fprintf(stderr, "Error: Wrong output selection.\n");

		return kCommonConstantReturnTypeError;
	}

	/*
	 *	Monte Carlo mode does not support input from file.
	 */
	if ((arguments->common.isMonteCarloMode) && (arguments->common.isInputFromFileEnabled))
	{
		fprintf(stderr, "Error: Monte Carlo mode does not support input from file.\n");

		return kCommonConstantReturnTypeError;
	}

	arguments->kernelParameters.isInputFromFileEnabled = arguments->common.isInputFromFileEnabled;

	if (arguments->common.isVerbose)
	{
		fprintf(stderr, "Warning: Verbose mode not supported. Continuing in non-verbose mode.\n");
	}

	if (numberOfYearsArg != NULL)
	{
		int numberOfYears;

		if (parseIntChecked(numberOfYearsArg, &numberOfYears) != kCommonConstantReturnTypeSuccess)
		{
			fprintf(stderr, "Error: The numberOfYears parameter (-n) must be an integer.\n");
			printUsage();

			return kCommonConstantReturnTypeError;
		}

		if ((numberOfYears <= 0) || (numberOfYears > kDemoSpecificConstantMaxNumberOfYears))
		{
			fprintf(
				stderr,
				"Error: The numberOfYears parameter (-n) must be in the range [1, %zu].\n",
				(size_t) kDemoSpecificConstantMaxNumberOfYears
			);
			printUsage();

			return kCommonConstantReturnTypeError;
		}

		arguments->kernelParameters.numberOfYears = (size_t) numberOfYears;
	}

	if (initialInvestmentArg != NULL)
	{
		double initialInvestment;

		if (parseDoubleChecked(initialInvestmentArg, &initialInvestment) != kCommonConstantReturnTypeSuccess)
		{
			fprintf(stderr, "Error: The initialInvestment parameter (-c) must be a real number.\n");
			printUsage();

			return kCommonConstantReturnTypeError;
		}

		if (initialInvestment <= 0.0)
		{
			fprintf(stderr, "Error: The initialInvestment parameter (-c) must be a positive real number.\n");
			printUsage();

			return kCommonConstantReturnTypeError;
		}

		arguments->kernelParameters.initialInvestment = initialInvestment;
	}

	if (discountRateArg != NULL)
	{
		double discountRate;

		if (parseDoubleChecked(discountRateArg, &discountRate) != kCommonConstantReturnTypeSuccess)
		{
			fprintf(stderr, "Error: The discountRate parameter (-r) must be a real number.\n");
			printUsage();

			return kCommonConstantReturnTypeError;
		}

		arguments->kernelParameters.discountRate = discountRate;
	}

	return kCommonConstantReturnTypeSuccess;

#endif
}

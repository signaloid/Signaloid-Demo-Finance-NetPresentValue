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

#include <ql/cashflows/cashflows.hpp>
#include <ql/cashflows/simplecashflow.hpp>
#include <ql/interestrate.hpp>
#include <ql/time/date.hpp>
#include <ql/time/period.hpp>
#include <ql/time/daycounters/actualactual.hpp>
#include "net-present-value.h"

using namespace QuantLib;

/*
 *	The net cash flows only enter QuantLib as amounts that are multiplied by
 *	scalar discount factors and summed. QuantLib branches on dates and on the
 *	discount rate, which are scalars, and never on an amount. So the same code
 *	is correct for distributional cash flows on the Signaloid platform and for
 *	scalar samples in the native Monte Carlo build.
 */
double
calculateNetPresentValue(
	double          initialInvestment,
	double          discountRate,
	const double *  netCashFlows,
	size_t          numberOfYears)
{
	const Date          date        = Date::todaysDate();
	const DayCounter    dayCounter  = ActualActual(ActualActual::ISMA);
	Leg                 cashFlows;

	cashFlows.push_back(boost::shared_ptr<CashFlow>(new SimpleCashFlow(-initialInvestment, date)));

	for (size_t year = 0; year < numberOfYears; year++)
	{
		cashFlows.push_back(boost::shared_ptr<CashFlow>(new SimpleCashFlow(netCashFlows[year], date + Period(year + 1, Years))));
	}

	return CashFlows::npv(cashFlows, InterestRate(discountRate, dayCounter, Compounded, Annual), true);
}

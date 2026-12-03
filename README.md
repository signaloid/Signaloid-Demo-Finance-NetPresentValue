[<img src="https://assets.signaloid.io/add-to-signaloid-cloud-logo-dark-latest.png#gh-dark-mode-only" alt="[Add to signaloid.io]" height="30">](https://signaloid.io/repositories?connect=https://github.com/signaloid/Signaloid-Demo-Finance-NetPresentValue#gh-dark-mode-only)
[<img src="https://assets.signaloid.io/add-to-signaloid-cloud-logo-light-latest.png#gh-light-mode-only" alt="[Add to signaloid.io]" height="30">](https://signaloid.io/repositories?connect=https://github.com/signaloid/Signaloid-Demo-Finance-NetPresentValue#gh-light-mode-only)

# Net Present Value

Net Present Value (NPV) is a financial metric used to evaluate the profitability
of an investment when compared to a known risk-free investment. It calculates the
present value of a series of cash flows, both incoming and outgoing, by discounting
them back to the present time with the rate of the compared known risk-free investment
(e.g., a government bond). The basic idea is to determine the current worth of future
cash flows that the evaluated investment is expected to provide (or require), while
considering the time value of money dictated by the available risk-free investment.
In this application, we assume that the interest rate of the available risk-free
investment, also known as the discount rate in the context of NPV, is known and fixed
over the duration of the evaluated investment.

For example, if you would like to make an initial investment of £1000 to an investment
that will return £300 every year for 5 years, and at the time of investment there is a
government bond available for 5 years with an interest rate fixed at 5% (0.05), then
the NPV of this investment would be $\sum_{n=1}^{5}300/(1+0.05)^{n}-1000=298.84$. The
fact that this number is positive signifies that the investment is a more profitable one
compared to the risk-free government bond. In contrast, if the investment generated £300
per year but incurred an additional cost of £100 each year, then the net cash flow per year
would be £200, yielding an NPV of -£134.11, which tells that the investment is less profitable
than the risk-free government bond.

This application uses QuantLib[^quantlib], an open-source library for quantitative finance.
It also assumes a fixed discount rate over the time period of consideration.

## Calculation of the net present value with Signaloid

When one invests in a financial asset, typically one does not know at the time of investment
what the future returns (i.e., cash flows) will be. Thus, setting the cash flows to specific
values one can only evaluate the NPV of the investment for a specific scenario. As the future
is rarely set in stone, to understand the distribution of the NPV under possible future scenarios,
financial institutions typically carry out large Monte Carlo simulations with millions or billions
of iterations where at each iteration they assume varying values for the future cash flows. Such
Monte Carlo simulations are expensive, especially when carried out for each potential investment
one might want to consider adding to their investment portfolio.

Signaloid's compute technology allows one to calculate the distribution of the NPV of an investment
**in a single shot** (i.e., without the iterations of a Monte Carlo simulation) by simply
specifying the assumed distributions for the future cash flows (e.g., `Uniform(250.0, 350.0)`).
This simplifies the evaluation as one does not need to implement the Monte Carlo
simulation. More importantly, thanks to the high efficiency of the distributional representations
Signaloid's compute technology uses, it also provides considerable reductions to the cost of
the evaluation.

## Getting started

The correct way to clone this repository to get the submodules is:
```sh
git clone --recursive git@github.com:signaloid/Signaloid-Demo-Finance-NetPresentValue.git
```

To update all submodules:
```sh
git pull --recurse-submodules
git submodule update --remote --recursive
```

If you forgot to clone with `--recursive` and end up with empty submodule directories, you can remedy this with:
```sh
git submodule update --init --recursive
```

## Running the application on the Signaloid Cloud Developer Platform
To run this application on the [Signaloid Cloud Developer Platform](https://signaloid.io),
you need a Signaloid account. You can sign up for a Signaloid account using [this link](https://get.signaloid.io).

Once you have a Signaloid account, you can click the "add to signaloid.io" button at the
top of this README to connect this repository to the Signaloid Cloud Developer Platform
and run the application.

## Running the application locally
Apart from using Signaloid's Cloud Compute Platform, you can compile and run this application
locally. Local execution is essentially a native Monte Carlo implementation,
that uses GNU Scientific Library[^2] to generate samples for the different input distributions.
In this mode the application stores the generated output samples, in a file called `data.out`.
The first line of `data.out` contains the execution time of the Monte Carlo implementation
in microseconds (μs), and each next line contains a floating-point value corresponding to an output sample value.

In order to compile and run this application in the native Monte Carlo mode:

0. Install dependencies (e.g., on Linux):
```
sudo apt-get install -y build-essential libgsl-dev libboost-dev libquantlib0-dev
```
1. Compile natively from the repository root:
```
make local-build
```
2. Run the application in the Monte Carlo mode, using the `-M` command-line option and selecting the output with `-S`:
```
./demo-native-mc -S 0 -M 10000
```
The above program runs 10000 Monte Carlo iterations.

3. See the output samples generated by the local Monte Carlo execution:
```
cat data.out
```

See [`src/README.md`](src/README.md) for macOS build instructions.

## Inputs
The inputs of this example are:
- $n$: The number of years the investment is over (`numberOfYears`), with a default value of 5 years.
- $I$: The initial investment (`initialInvestment`) with a default value of £1000.
- $C_i$: The annual net cash flow into the investment (`netCashFlow`) modelled as `Uniform(250, 350)`. Each year has its own independent net cash flow.
- $r$: The discount rate (`discountRate`) fixed over the years with a default value of 5% (0.05).

You can modify the inputs by modifying the relevant command-line options.
You can also give the net cash flow distribution as samples in a CSV file with `-i`.
See [`inputs/README.md`](inputs/README.md).

## Outputs
The output of the example is the Net Present Value (NPV) of the investment. Given an initial investment $I$, a discount rate per year $r$ and regular cash flows $C_i$ for $i=1,\dots,n$ where $n$ is the total number of years, then the Net Present Value, $NPV$ is

$$
NPV=\sum_{i=1}^{n}\frac{C_{i}}{\left(1+r\right)^i}-I.
$$

Following is an example output, using Signaloid's C0Pro-S+ core:

![Example output plot](./docs/plots/netPresentValue-C0-S-plus.png)

## Usage
```
Example: Net Present Value - Signaloid version

Usage: Valid command-line arguments are:
	[-i, --input <Path to input CSV file : str>] (Read inputs from file.)
	[-o, --output <Path to output CSV file : str>] (Specify the output file.)
	[-S, --select-output <output : int>] (Compute 0-indexed output, by default 0.)
	[-M, --multiple-executions <Number of executions : int (Default: 1)>] (Repeated execute kernel for benchmarking.)
	[-T, --time] (Timing mode: Times and prints the timing of the kernel execution.)
	[-v, --verbose] (Verbose mode: Prints extra information about demo execution.)
	[-j, --json] (Print output in JSON format.)
	[-h, --help] (Display this help message.)
	[-n, --numberOfYears <Number of Years of Investment : size_t in [1, 100]> (Default: 5)]
	[-c, --initialInvestment <Initial Investment : double> (Default: 1000.0)]
	[-r, --discountRate <Discount Rate : double> (Default: 0.050)]

	The net cash flow of each year is 'Uniform(250.0, 350.0)',
	or the distribution of the 'netCashFlow' column of the CSV file given with -i.
```


<br/>
<br/>
<br/>

[^quantlib]: [QuantLib](https://www.quantlib.org), an open-source library for quantitative finance.

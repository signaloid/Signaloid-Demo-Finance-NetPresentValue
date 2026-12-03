# Input Files

## `input.csv`
This CSV file contains 10000 samples of the yearly net cash flow, drawn from
`Uniform(250.0, 350.0)`. The demo reads these samples to generate the net cash
flow distribution when one provides the command-line argument `-i input.csv`.
Each year of the investment takes an independent copy of that distribution.

**Important Note:** The header in the CSV file (in this case `netCashFlow`)
should match the `expectedInputHeaders` specified in `src/main.c`.

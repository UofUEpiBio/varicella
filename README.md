

<!-- README.md is generated from README.qmd. Please edit that file -->

# varicella

<!-- badges: start -->

[![ForeSITE Group](https://github.com/EpiForeSITE/software/raw/e82ed88f75e0fe5c0a1a3b38c2b94509f122019c/docs/assets/foresite-software-badge.svg)](https://github.com/EpiForeSITE)
[![CRAN status](https://www.r-pkg.org/badges/version/varicella)](https://CRAN.R-project.org/package=varicella)
[![R-CMD-check](https://github.com/UofUEpiBio/varicella/actions/workflows/r.yml/badge.svg)](https://github.com/UofUEpiBio/varicella/actions/workflows/r.yml)
[![CRANlogs downloads](https://cranlogs.r-pkg.org/badges/grand-total/varicella)](https://cran.r-project.org/package=varicella)
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](https://github.com/UofUEpiBio/varicella/blob/master/LICENSE.md)
[![codecov](https://codecov.io/gh/UofUEpiBio/varicella/graph/badge.svg?token=ZB8FVLI7GN)](https://app.codecov.io/gh/UofUEpiBio/varicella)
[![status](https://tinyverse.netlify.app/badge/varicella)](https://CRAN.R-project.org/package=varicella)

<!-- badges: end -->

## Overview

The **varicella** package is a specialized spinoff from
[epiworldR](https://github.com/UofUEpiBio/epiworldR), focusing
exclusively on varicella epidemiological models. This package provides
fast, agent-based models (ABMs) for studying varicella transmission
dynamics, vaccination strategies, and intervention policies.

Built on the powerful [epiworld](https://github.com/UofUEpiBio/epiworld)
C++ library, these models leverage the speed and flexibility of
epiworldR while providing specialized functionality for varicella
outbreak modeling.

## Features

- **Fast simulation**: Leverages the high-performance C++ backend from
  epiworld
- **Specialized varicella models**: Three distinct models tailored for
  different scenarios
- **Flexible interventions**: Support for vaccination, quarantine,
  isolation, and contact tracing
- **Population mixing**: Models can account for different population
  groups with varying contact patterns
- **Risk-based strategies**: Advanced models support risk-stratified
  quarantine policies

## Models Included

Currently, the package includes three a single model:

1.  **ModelVaricellaSchool**: A SLIHR
    (Susceptible-Latent-Infectious-Hospitalized-Recovered) model
    designed for school settings with isolation and quarantine policies.

## Installation

You can install the varicella package from GitHub:

``` r
# install.packages("devtools")
devtools::install_github("UofUEpiBio/varicella")
```

Or from <a href="https://uofuepibio.r-universe.dev/"
target="_blank">R-universe</a> (recommended for the latest development
version):

``` r
install.packages(
  'varicella',
  repos = c(
    'https://uofuepibio.r-universe.dev',
    'https://cloud.r-project.org'
  )
)
```

## Quick Example

Here’s a simple example using the ModelVaricellaSchool:

``` r
library(varicella)
#> Loading required package: epiworldR
#> Thank you for using epiworldR! Please consider citing it in your work.
#> You can find the citation information by running
#>   citation("epiworldR")

# Create a varicella model for a school with 500 students
model_school <- ModelVaricellaSchool(
  n = 500,
  contact_rate = 10 / .9 / 4, # R0 of 10
  prevalence = 1,
  prop_vaccinated = 0.70,
  quarantine_period = -1,
  vax_efficacy = 0.97
)

# Run the simulation
run_multiple(
  model_school,
  ndays = 200,
  seed = 1912,
  nsims = 400,
  saver = make_saver("outbreak_size"),
  nthreads = 4L
)
#> Starting multiple runs (400) using 4 thread(s)
#> _________________________________________________________________________
#> _________________________________________________________________________
#> ||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||| done.
```

We can take a quick look at the last run using the `summary()` function:

``` r
# View results
summary(model_school)
#> ________________________________________________________________________________
#> ________________________________________________________________________________
#> SIMULATION STUDY
#> 
#> Name of the model   : (none)
#> Population size     : 500
#> Agents' data        : (none)
#> Number of entities  : 0
#> Days (duration)     : 200 (of 200)
#> Number of viruses   : 1
#> Last run elapsed t  : 1.00ms
#> Total elapsed t     : 228.00ms (400 runs)
#> Last run speed      : 64.94 million agents x day / second
#> Average run speed   : 175.36 million agents x day / second
#> Rewiring            : off
#> Last seed used      : 1264933217
#> 
#> Global events:
#>  - Quarantine process (runs daily)
#> 
#> Virus(es):
#>  - Varicella
#> 
#> Tool(s):
#>  - MMRV
#> 
#> Model parameters:
#>  - Contact rate                        : 2.7778
#>  - Days undetected                     : 2.0000
#>  - Hospitalization period              : 7.0000
#>  - Hospitalization rate (unvaccinated) : 0.2000
#>  - Hospitalization rate (vaccinated)   : 0.0500
#>  - Incubation period                   : 12.0000
#>  - Isolation period                    : 4.0000
#>  - Prodromal period                    : 4.0000
#>  - Quarantine period                   : -1.0000
#>  - Quarantine willingness              : 1.0000
#>  - Rash period                         : 3.0000
#>  - Transmission rate                   : 0.9000
#>  - Vaccination rate                    : 0.7000
#>  - Vax efficacy                        : 0.9700
#>  - Vax improved recovery               : 0.0e+00
#> 
#> Distribution of the population at time 200:
#>   - ( 0) Susceptible             : 499 -> 357
#>   - ( 1) Latent                  :   1 -> 0
#>   - ( 2) Prodromal               :   0 -> 0
#>   - ( 3) Rash                    :   0 -> 0
#>   - ( 4) Isolated                :   0 -> 0
#>   - ( 5) Isolated Recovered      :   0 -> 0
#>   - ( 6) Quarantined Latent      :   0 -> 0
#>   - ( 7) Quarantined Susceptible :   0 -> 0
#>   - ( 8) Quarantined Prodromal   :   0 -> 0
#>   - ( 9) Quarantined Recovered   :   0 -> 0
#>   - (10) Hospitalized            :   0 -> 0
#>   - (11) Recovered               :   0 -> 143
#> 
#> Transition Probabilities:
#>  - Susceptible              1.00  0.00     -     -     -     -     -     -     -     -     -     -
#>  - Latent                      -  0.92  0.08     -     -     -     -     -     -     -     -     -
#>  - Prodromal                   -     -  0.73  0.15  0.11     -     -     -     -     -     -     -
#>  - Rash                        -     -     -  0.24  0.19     -     -     -     -     -  0.17  0.40
#>  - Isolated                    -     -     -  0.07  0.47  0.26     -     -     -     -  0.17  0.03
#>  - Isolated Recovered          -     -     -     -     -  0.56     -     -     -     -     -  0.44
#>  - Quarantined Latent          -     -     -     -     -     -     -     -     -     -     -     -
#>  - Quarantined Susceptible     -     -     -     -     -     -     -     -     -     -     -     -
#>  - Quarantined Prodromal       -     -     -     -     -     -     -     -     -     -     -     -
#>  - Quarantined Recovered       -     -     -     -     -     -     -     -     -     -     -     -
#>  - Hospitalized                -     -     -     -     -     -     -     -     -     -  0.87  0.13
#>  - Recovered                   -     -     -     -     -     -     -     -     -     -     -  1.00
```

And we can extract the results (outbreak size in this case), using the
function `run_multiple_get_results()`:

``` r
ans <- run_multiple_get_results(model_school)[[1]]
ans <- subset(ans, date == max(date))$outbreak_size
table(ans) |>
  prop.table() |>
  knitr::kable(
    col.names = c("Outbreak Size", "Proportion of Simulations"),
    digits = 3,
    caption = "Distribution of outbreak sizes across 400 simulations"
  )
```

| Outbreak Size | Proportion of Simulations |
|:--------------|--------------------------:|
| 1             |                     0.195 |
| 2             |                     0.035 |
| 3             |                     0.007 |
| 4             |                     0.010 |
| 5             |                     0.005 |
| 136           |                     0.002 |
| 140           |                     0.005 |
| 141           |                     0.002 |
| 142           |                     0.005 |
| 143           |                     0.005 |
| 144           |                     0.002 |
| 145           |                     0.010 |
| 146           |                     0.013 |
| 147           |                     0.010 |
| 148           |                     0.015 |
| 149           |                     0.043 |
| 150           |                     0.035 |
| 151           |                     0.045 |
| 152           |                     0.055 |
| 153           |                     0.055 |
| 154           |                     0.070 |
| 155           |                     0.078 |
| 156           |                     0.062 |
| 157           |                     0.052 |
| 158           |                     0.050 |
| 159           |                     0.038 |
| 160           |                     0.032 |
| 161           |                     0.030 |
| 162           |                     0.018 |
| 163           |                     0.010 |
| 164           |                     0.002 |
| 165           |                     0.002 |

Distribution of outbreak sizes across 400 simulations

## Relationship to epiworldR

This package is a spinoff from epiworldR, which provides a comprehensive
framework for agent-based epidemiological models. While epiworldR
includes many different disease models (SIR, SEIR, SIS, etc.), the
varicella package focuses specifically on varicella-related models with
specialized features for:

- Varicella-specific disease progression (incubation, prodromal, and
  rash periods)
- School-based outbreak scenarios
- Vaccination coverage and efficacy
- Quarantine and isolation policies
- Contact tracing strategies
- Risk-stratified interventions

For general-purpose epidemiological modeling or other disease types,
please see the [epiworldR
package](https://github.com/UofUEpiBio/epiworldR).

## Citation

If you use the varicella package in your research, please cite both this
package and epiworldR:

``` r
citation("varicella")
citation("epiworldR")
```

## Contributing

Contributions are welcome! Please see the [`varicella` development
guidelines](https://github.com/UofUEpiBio/varicella/blob/main/DEVELOPMENT.md)
for information on how to contribute.

## Acknowledgments

This project was made possible by cooperative agreement
CDC-RFA-FT-23-0069 from the CDC’s Center for Forecasting and Outbreak
Analytics. Its contents are solely the responsibility of the authors and
do not necessarily represent the official views of the Centers for
Disease Control and Prevention.

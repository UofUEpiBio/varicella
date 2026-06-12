#' varicella: varicella Epidemiological Models
#'
#' A specialized collection of varicella epidemiological models built on the
#' epiworldR framework. This package provides models for studying varicella
#' transmission dynamics, including school settings with quarantine and
#' isolation policies, mixing models with population groups, and risk-based
#' quarantine strategies.
#'
#' @useDynLib varicella, .registration = TRUE
#' @import epiworldR
#' @importFrom graphics boxplot plot
#' @keywords internal
"_PACKAGE"

#' Version of the varicella C++ code
#'
#' Returns the version of the C++ library varicella. The code
#' is hosted on GitHub at <https://github.com/UofUEpiBio/epiworld>,
#' and it is part of the epiworld C++ library.
#'
#' @return
#' A character string representing the version of the C++ library.
#'
#' @examples
#' varicella_cpp_version()
#'
#' @export
#' @keywords internal
varicella_cpp_version <- function() {
  varicella_cpp_version_cpp()
}


#include "cpp11.hpp"
#include "cpp11/external_pointer.hpp"
#include "cpp11/matrix.hpp"
#include "epiworld/epiworld.hpp"
#include "varicella/varicella.hpp"

using namespace cpp11;

[[cpp11::register]]
std::string varicella_cpp_version_cpp()
{
    return varicella_version();
}

// Varicella Model definitions
// Based on epiworld library: https://github.com/UofUEpiBio/epiworld

[[cpp11::register]]
SEXP ModelVaricellaSchool_cpp(
  unsigned int n,
  unsigned int prevalence,
  double contact_rate,
  double transmission_rate,
  double vax_efficacy,
  double vax_reduction_recovery_rate,
  double incubation_period,
  double prodromal_period,
  double rash_period,
  double days_undetected,
  double hospitalization_rate_unvax,
  double hospitalization_rate_vax,
  double hospitalization_period,
  double prop_vaccinated,
  int quarantine_period,
  double quarantine_willingness,
  int isolation_period
) {

  // Creating a pointer to a ModelVaricellaSchool model
  cpp11::external_pointer<varicella::ModelVaricellaSchool<>> ptr(
      new varicella::ModelVaricellaSchool<>(
          n,
          prevalence,
          contact_rate,
          transmission_rate,
          vax_efficacy,
          vax_reduction_recovery_rate,
          incubation_period,
          prodromal_period,
          rash_period,
          days_undetected,
          hospitalization_rate_unvax,
          hospitalization_rate_vax,
          hospitalization_period,
          prop_vaccinated,
          quarantine_period,
          quarantine_willingness,
          isolation_period
      )
  );

  return ptr;

}


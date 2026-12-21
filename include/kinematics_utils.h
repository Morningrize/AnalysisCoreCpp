#ifndef KINEMATICS_UTILS_H
#define KINEMATICS_UTILS_H

/// @file
/// Kinematics utilities

namespace AnalysisCore {
/// Converts atomis mass from amu to the mass of the nucleus in MeV.
/// @param z_num The charge number, needed to subtract the mass of the
/// electrons. Electron binding energy is neglected.
[[nodiscard]] double atomic_mass_amu_to_mass_MeV(double amu,
                                                 unsigned int z_num);

} // namespace AnalysisCore
#endif
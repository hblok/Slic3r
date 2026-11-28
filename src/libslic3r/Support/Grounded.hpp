#ifndef slic3r_Support_Grounded_hpp_
#define slic3r_Support_Grounded_hpp_

#include <vector>

#include "Polygon.hpp"

namespace Slic3r { namespace Support {

/// For support on the build plate only: cut away whatever does not stand on it, directly or
/// through the support below. Both lists hold one entry per layer, bottom first.
/// A piece of base stays whole if it rests on something. Roof (contact and interface) stays
/// within `reach` mm of the base under it, or where roof is under it. Something beside a
/// piece, but not under it (such as across a wall of the model), does not hold it.
void keep_grounded(std::vector<Polygons> &base, std::vector<Polygons> &roof, double reach);

}}

#endif

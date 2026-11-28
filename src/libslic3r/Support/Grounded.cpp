#include "Support/Grounded.hpp"

#include "ClipperUtils.hpp"
#include "ExPolygon.hpp"

namespace Slic3r { namespace Support {

void
keep_grounded(std::vector<Polygons> &base, std::vector<Polygons> &roof, double reach)
{
    // how far beside something still counts as resting on it: less than any wall and gap
    const float touch = scale_(0.5);
    const float span = scale_(reach);
    for (size_t i = 1; i < base.size(); ++i) {  // the first layer is on the plate
        Polygons under {base[i - 1]};
        append_to(under, roof[i - 1]);
        const Polygons near_under {offset(under, touch)};

        Polygons standing;
        for (const ExPolygon &piece : union_ex(base[i]))
            if (!intersection(Polygons(piece), near_under).empty())
                append_to(standing, Polygons(piece));

        Polygons held;
        for (const ExPolygon &piece : union_ex(roof[i])) {
            const Polygons around {offset(Polygons(piece), touch)};
            Polygons reached {offset(intersection(base[i - 1], around), span)};
            append_to(reached, offset(intersection(roof[i - 1], around), 2 * touch));
            append_to(held, intersection(Polygons(piece), reached));
        }
        base[i] = standing;
        roof[i] = held;
    }
}

}}

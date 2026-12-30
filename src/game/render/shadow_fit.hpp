#pragma once
#include "camera_geometry.hpp"

namespace engine::graphics {
struct Polygon_Point {float X,Y,Z;};

// Each edge emits at most two points. A quad clipped against six planes
// fits even without relying on convexity or exact floating point geometry.
struct Shadow_Polygons {
    static constexpr unsigned capacity=4u<<6;
    Polygon_Point points[4][capacity]{};
    unsigned counts[4]{};
};

// Value storage only. The ACT owner supplies the initialized target camera,
// the actual sampled view, the directional light and a candidate scene box.
struct Shadow_Fit {
    Camera_Geometry initial{},view{},output{};
    float direction[3]{},bounds[6]{},distance=0;
    bool fits=false;

    void Prepare() noexcept;
    // ACT only, after the completed job and its inputs have been validated.
    bool Matches(bool actual_fit,const Camera_Geometry& actual) const noexcept;
    void Publish() const;
private:
    Shadow_Polygons clipped;
};
}

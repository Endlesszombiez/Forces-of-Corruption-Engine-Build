#pragma once

namespace engine::application {
struct Space_Stop_Trial {
    unsigned Candidates{}, Cleared{}, Queued{};
    float InitialSpeed{}, CruiseSpeed{};
    int Predecessor{-1};
};
void Observe_Space_Stop(const void* object,const float* start,float heading,const float* goal,
                        unsigned used,unsigned limit,bool aligned,bool found,const Space_Stop_Trial& trial);
void Observe_Space_Path(const void* object,const float* goal,const float* last,unsigned keys,unsigned attempt,float distance_factor);
void Observe_Space_Destination(const void* object,const float* center,const float* result,
                               unsigned ring,float radius,unsigned mask,unsigned blocked);
}

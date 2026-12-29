#pragma once
#include "camera_geometry.hpp"
#include <cmath>
#include <cstring>

namespace engine::graphics::lasers {
// Data used by Project_Position_CB and Camera_Point_On_Near_Plane_BY.
// Keep their operation order. Compute the frustum limits just once per view.
struct View {
    float transform[12],inverse[12],projection[16];
    float left,right,bottom,top,near_z,far_z;
    bool perspective;

    static View Copy(const Camera_Geometry& c) noexcept {
        View v;
        std::memcpy(v.transform,c.Transform,sizeof v.transform);
        std::memcpy(v.inverse,c.Inverse,sizeof v.inverse);
        std::memcpy(v.projection,c.Projection,sizeof v.projection);
        v.near_z=c.Near;
        v.far_z=c.Far;
        v.perspective=c.Orthographic==0;
        if (v.perspective) {
            v.right=std::tan(c.Fov*.5f);
            v.top=v.right/c.Aspect;
            v.left=-v.right;
            v.bottom=-v.top;
        } else {
            v.left=c.Orthographic==1 ? c.Left : -1.f;
            v.right=c.Orthographic==1 ? c.Right : 1.f;
            v.top=c.Orthographic==1 ? c.Top : 1.f;
            v.bottom=c.Orthographic==1 ? c.Bottom : -1.f;
        }
        return v;
    }
    bool operator==(const View&) const = default;
    static float Row(const float* r,const float* p) noexcept {
        return (p[1]*r[1]+p[0]*r[0])+(p[2]*r[2]+r[3]);
    }
    void Project(const float* p,float* screen) const noexcept {
        const float eye[]={Row(inverse,p),Row(inverse+4,p),Row(inverse+8,p)};
        const float w=1.f/Row(projection+12,eye);
        screen[0]=Row(projection,eye)*w;
        screen[1]=Row(projection+4,eye)*w;
    }
    void Near_Point(const float* screen,float* out) const noexcept {
        float p[]={(screen[0]*.5f+.5f)*(right-left)+left,
                   (screen[1]*.5f+.5f)*(top-bottom)+bottom,-near_z};
        if (perspective) { p[0]*=near_z; p[1]*=near_z; }
        for (unsigned i=0;i<3;++i) out[i]=Row(transform+i*4,p);
    }
};

struct Shape {
    float start[3],end[3],width,length,attenuation;
    bool kite;
    template<class Laser>
    static Shape Copy(const Laser& laser,bool kite,float attenuation) noexcept {
        Shape s;
        std::memcpy(s.start,laser.Start,sizeof s.start);
        std::memcpy(s.end,laser.End,sizeof s.end);
        s.width=laser.Width;
        s.length=laser.Length;
        s.attenuation=attenuation;
        s.kite=kite;
        return s;
    }
    bool operator==(const Shape&) const = default;
};
struct Geometry {
    float xyz[6][3];
    static void Normalize(float* d) noexcept {
        const float n=std::sqrt(d[1]*d[1]+d[0]*d[0]+d[2]*d[2]);
        if (n>0) {
            const float inverse=1.f/n;
            for (unsigned i=0;i<3;++i) d[i]*=inverse;
        }
    }
    bool Build(const Shape& s,const View& v,const float* world) noexcept {
        if ((s.kite && !s.length) || v.far_z==v.near_z) return false;
        float a[3],b[3];
        for (unsigned i=0;i<3;++i) {
            const auto* m=world+4*i;
            a[i]=(m[1]*s.start[1]+m[0]*s.start[0])+m[2]*s.start[2]+m[3];
            b[i]=(m[1]*s.end[1]+m[0]*s.end[0])+m[2]*s.end[2]+m[3];
        }
        float pa[2],pb[2],na[3],nb[3],offset[3];
        v.Project(a,pa);
        v.Project(b,pb);
        v.Near_Point(pa,na);
        v.Near_Point(pb,nb);
        const auto* origin=s.kite ? pb : pa;
        const auto* target=s.kite ? pa : pb;
        const float side[]={-(target[1]-origin[1])+origin[0],(target[0]-origin[0])+origin[1]};
        v.Near_Point(side,offset);
        float direction[3],normal[3];
        for (unsigned i=0;i<3;++i) {
            direction[i]=-(na[i]-nb[i]);
            normal[i]=s.kite ? -(offset[i]-nb[i]) : -(na[i]-offset[i]);
        }
        Normalize(direction);
        Normalize(normal);
        const auto* m=v.inverse;
        const float depth=(((a[0]+b[0])*m[8]+(a[1]+b[1])*m[9]+(a[2]+b[2])*m[10])*.5f+
                           m[11]+v.near_z)/(v.far_z-v.near_z);
        const float factor=1.f-depth*s.attenuation;
        if (s.kite) {
            const float dx=a[0]-b[0],dy=a[1]-b[1],dz=a[2]-b[2];
            const float y=(dy*m[5]+dx*m[4])+dz*m[6], x=(dy*m[1]+dx*m[0])+dz*m[2];
            float ratio=std::sqrt(y*y+x*x);
            if (ratio<=1) ratio=1;
            const float scale=factor*s.width;
            for (unsigned i=0;i<3;++i) {
                const float center=world[i*4+3];
                xyz[0][i]=normal[i]*scale+center;
                xyz[1][i]=scale*direction[i]*ratio+center;
                xyz[2][i]=normal[i]*-scale+center;
                xyz[3][i]=-scale*direction[i]+center;
            }
        } else {
            for (unsigned i=0;i<3;++i) {
                const float along=direction[i]*s.width*factor, across=normal[i]*s.width*factor;
                xyz[0][i]=a[i]-along;
                xyz[1][i]=a[i]+across;
                xyz[2][i]=a[i]-across;
                xyz[3][i]=b[i]+across;
                xyz[4][i]=b[i]-across;
                xyz[5][i]=b[i]+along;
            }
        }
        for (unsigned i=0;i<(s.kite?4u:6u);++i)
            for (float coordinate:xyz[i]) if (!std::isfinite(coordinate)) return false;
        return true;
    }
};
}

#ifndef QUAD_H
#define QUAD_H

#include "hittable.h"

// A flat parallelogram in 3D space, defined by a corner point Q and two edge
// vectors u and v running along its sides.
class quad : public hittable {
  public:
    quad(const point3& Q, const vec3& u, const vec3& v, shared_ptr<material> mat)
      : Q(Q), u(u), v(v), mat(mat)
    {
        auto n = cross(u, v);
        normal = unit_vector(n);
        D = dot(normal, Q);
        w = n / dot(n,n);
    }

    bool hit(const ray& r, double ray_tmin, double ray_tmax, hit_record& rec) const override {
        auto denom = dot(normal, r.direction());

        // No hit if the ray is parallel to the plane.
        if (std::fabs(denom) < 1e-8)
            return false;

        // Return false if the hit point parameter t is outside the ray interval.
        auto t = (D - dot(normal, r.origin())) / denom;
        if (t <= ray_tmin || t >= ray_tmax)
            return false;

        // Determine if the hit point lies within the planar shape using its plane coordinates.
        auto intersection = r.at(t);
        vec3 planar_hitpt_vector = intersection - Q;
        auto alpha = dot(w, cross(planar_hitpt_vector, v));
        auto beta  = dot(w, cross(u, planar_hitpt_vector));

        if (!is_interior(alpha, beta))
            return false;

        rec.t = t;
        rec.p = intersection;
        rec.mat = mat;
        rec.set_face_normal(r, normal);

        return true;
    }

  protected:
    point3 Q;
    vec3 u, v;
    vec3 w;
    shared_ptr<material> mat;
    vec3 normal;
    double D;

    virtual bool is_interior(double a, double b) const {
        // A parallelogram's interior is exactly the unit square in plane coordinates.
        return (a >= 0 && a <= 1) && (b >= 0 && b <= 1);
    }
};

// A flat triangle in 3D space. Shares all the plane-intersection math with quad
// (same corner + two edge vectors), only the interior test differs.
class triangle : public quad {
  public:
    triangle(const point3& Q, const vec3& u, const vec3& v, shared_ptr<material> mat)
      : quad(Q, u, v, mat) {}

  protected:
    bool is_interior(double a, double b) const override {
        // Standard barycentric-style triangle test.
        return a >= 0 && b >= 0 && (a + b) <= 1;
    }
};

#endif

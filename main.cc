#include "camera.h"
#include "common.h"
#include "hittable.h"
#include "hittable_list.h"
#include "material.h"
#include "quad.h"
#include "sphere.h"

// Adds a 4-triangle pyramid (a square base plus an apex) to the world.
void add_pyramid(hittable_list& world, const point3& base_center, double half_width,
                  double height, shared_ptr<material> mat) {
    point3 A = base_center + vec3(-half_width, 0, -half_width);
    point3 B = base_center + vec3( half_width, 0, -half_width);
    point3 C = base_center + vec3( half_width, 0,  half_width);
    point3 D = base_center + vec3(-half_width, 0,  half_width);
    point3 T = base_center + vec3(0, height, 0);

    world.add(make_shared<triangle>(A, B-A, T-A, mat));
    world.add(make_shared<triangle>(B, C-B, T-B, mat));
    world.add(make_shared<triangle>(C, D-C, T-C, mat));
    world.add(make_shared<triangle>(D, A-D, T-D, mat));
}

// Adds a 6-quad box (an axis-aligned rectangular prism) to the world.
void add_box(hittable_list& world, const point3& base_center, double half_width,
             double height, shared_ptr<material> mat) {
    point3 min_c(base_center.x() - half_width, base_center.y(),          base_center.z() - half_width);
    point3 max_c(base_center.x() + half_width, base_center.y() + height, base_center.z() + half_width);

    auto dx = vec3(max_c.x() - min_c.x(), 0, 0);
    auto dy = vec3(0, max_c.y() - min_c.y(), 0);
    auto dz = vec3(0, 0, max_c.z() - min_c.z());

    world.add(make_shared<quad>(point3(min_c.x(), min_c.y(), max_c.z()),  dx,  dy, mat)); // front
    world.add(make_shared<quad>(point3(max_c.x(), min_c.y(), max_c.z()), -dz,  dy, mat)); // right
    world.add(make_shared<quad>(point3(max_c.x(), min_c.y(), min_c.z()), -dx,  dy, mat)); // back
    world.add(make_shared<quad>(point3(min_c.x(), min_c.y(), min_c.z()),  dz,  dy, mat)); // left
    world.add(make_shared<quad>(point3(min_c.x(), max_c.y(), max_c.z()),  dx, -dz, mat)); // top
    world.add(make_shared<quad>(point3(min_c.x(), min_c.y(), min_c.z()),  dx,  dz, mat)); // bottom
}

shared_ptr<material> random_material() {
    auto choose_mat = random_double();
    if (choose_mat < 0.75) {
        auto albedo = color::random() * color::random();
        return make_shared<lambertian>(albedo);
    } else if (choose_mat < 0.92) {
        auto albedo = color::random(0.6, 1);
        auto fuzz = random_double(0, 0.2);
        return make_shared<metal>(albedo, fuzz);
    } else {
        return make_shared<dielectric>(1.5);
    }
}

int main() {

    // World
    //
    // A different take on the same idea (not from the tutorial): a field mixing
    // three shape types -- spheres, pyramids (triangles), and boxes (quads) --
    // each randomly sized and materialed (diffuse, metal, or glass). Spacing and
    // jitter are kept small relative to spacing so adjacent objects don't clip
    // into each other.

    hittable_list world;

    auto ground_material = make_shared<lambertian>(color(0.35, 0.35, 0.4));
    world.add(make_shared<sphere>(point3(0, -1000, 0), 1000, ground_material));

    double spacing = 1.3;
    for (int a = -7; a <= 7; a++) {
        for (int b = -7; b <= 7; b++) {
            point3 base_center(a*spacing + 0.3*random_double() - 0.15, 0, b*spacing + 0.3*random_double() - 0.15);
            auto mat = random_material();
            auto choose_shape = random_double();

            if (choose_shape < 0.34) {
                auto radius = random_double(0.18, 0.33);
                world.add(make_shared<sphere>(point3(base_center.x(), radius, base_center.z()), radius, mat));
            } else if (choose_shape < 0.67) {
                auto half_width = random_double(0.18, 0.32);
                auto height = random_double(0.4, 1.2);
                add_pyramid(world, base_center, half_width, height, mat);
            } else {
                auto half_width = random_double(0.18, 0.3);
                auto height = random_double(0.35, 1.0);
                add_box(world, base_center, half_width, height, mat);
            }
        }
    }

    // Camera

    camera cam;

    cam.aspect_ratio      = 16.0 / 9.0;
    cam.image_width       = 600;
    cam.samples_per_pixel = 60;
    cam.max_depth         = 50;

    cam.vfov     = 55;
    cam.lookfrom = point3(3, 1.1, 9);
    cam.lookat   = point3(-2, 1.0, -2);
    cam.vup      = vec3(0, 1, 0);

    cam.defocus_angle = 0.5;
    cam.focus_dist    = 6.0;

    cam.render(world);
}

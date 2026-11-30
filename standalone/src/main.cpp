#include <4ZT/engine.h>

#include <cmath>
#include <cstdio>
#include <memory>
#include <random>
#include <utility>
#include <vector>

#include "parser.h"

void ShowHelp() {
    std::printf("4ZT Help\n");
    std::printf("Usage: ./4ZT [options]\n");
    std::printf("Options:\n");
    std::printf("  --help: Show this help message\n");
    std::printf("  --demo <index>: Select a demo scene to render (1 to 4 or 0 for ALL)\n");
    std::printf("  --gpu <device_index>: Use GPU for rendering (default is AUTO)\n");
    std::printf("  --cpu <num_threads>: Use CPU for rendering (default is 4 threads)\n");
}

FourZT::Settings GetEngineSettings(Parser parser) {
    FourZT::Settings settings;
    
    // FIX DEFAULT ARGUMENTS
    if (parser.HasArgument("--cpu")) {
        settings.backend = FourZT::Backend::CPU;
        auto threads = parser.GetArgumentValue("--cpu");
        if (threads != "")
            settings.targetThreads = toint(threads);

    }  else if (parser.HasArgument("--gpu")) {
        settings.backend = FourZT::Backend::Vulkan;
        auto gpu = parser.GetArgumentValue("--gpu");
        if (gpu != "")
            settings.targetDeviceIndex = toint(gpu);
    } 

    return settings;
}

void RunDemoCornellBox(FourZT::Settings& settings) {
    settings.outputHeight = 1000;
    settings.aspectRatio = 1;

    FourZT::Engine engine(settings);

    FourZT::World world;
    FourZT::Camera camera(
        Point3(278, 278, -800),
        Point3(278, 278, 0),
        40.0
    );
    camera.useSkybox = false;

    auto red = std::make_shared<FourZT::Lambertian>(Color(0.65, 0.05, 0.05));
    auto green = std::make_shared<FourZT::Lambertian>(Color(0.12, 0.45, 0.15));
    auto white = std::make_shared<FourZT::Lambertian>(Color(0.73, 0.73, 0.73));

    world.Add<FourZT::Quad>(Point3(555, 0, 0), Vec3(0, 555, 0), Vec3(0, 0, 555), green);
    world.Add<FourZT::Quad>(Point3(0, 0, 0), Vec3(0, 555, 0), Vec3(0, 0, 555), red);
    world.Add<FourZT::Quad>(Point3(0, 0, 0), Vec3(555, 0, 0), Vec3(0, 0, 555), white);
    world.Add<FourZT::Quad>(Point3(555, 555, 555), Vec3(-555, 0, 0), Vec3(0, 0, -555), white);
    world.Add<FourZT::Quad>(Point3(0, 0, 555), Vec3(555, 0, 0), Vec3(0, 555, 0), white);

    world.Add<FourZT::Box>(Point3(347.5, 165, 377.5), Vec3(165, 330, 165), Vec3(0, torads(15), 0), white);
    
    auto metal = std::make_shared<FourZT::Metal>(Color(0.8, 0.85, 0.88), 0.1);
    world.Add<FourZT::Sphere>(Point3(347.5, 330 + 82.5, 377.5), 82.5, metal);
    world.Add<FourZT::Box>(Point3(212.5, 82.5, 147.5), Vec3(165, 165, 165), Vec3(0, torads(-18), 0), white);
    // glass sphere on top of the small box
    auto glass = std::make_shared<FourZT::Dielectric>(1.6);
    world.Add<FourZT::Sphere>(Point3(212.5, 165 +82.5, 147.5), 82.5, glass);
    
    auto light = std::make_shared<FourZT::Emissive>(Color(30, 30, 30));
    world.Add<FourZT::Quad>(Point3(343, 554, 332), Vec3(-130, 0, 0), Vec3(0, 0, -105), light);

    FourZT::Image out = engine.Render(camera, world);
    out.Save("demo_1_output.jpg");
}

void RunDemoVoid(FourZT::Settings& settings) {
    settings.outputHeight = 600;
    settings.aspectRatio = 2;
    settings.samplesPerPixel = 700;

    FourZT::Camera camera(
        Point3(0, 0, -200),
        Point3(0, 0, 1000),
        40.0
    );
    camera.useSkybox = false;

    const double floorY    = -100.0;
    const double ceilY     =  100.0;
    const double tile      =  50.0;
    const double boxHeight =   40.0;
    const double maxJitter =   30.0;
    const int    halfCols  =   10;
    const int    zStart    =   -2;
    const int    zRows     =   25;

    std::mt19937 rng(1337);
    std::uniform_real_distribution<double> jitterDist(0.0, maxJitter);
    std::uniform_real_distribution<double> tintDist(-0.04, 0.04);
    auto mat = std::make_shared<FourZT::Lambertian>(Color(.1,.1,.1));
    
    FourZT::World world;
    for (int zi = zStart; zi < zStart + zRows; ++zi) {

        // Generate values only for the right half (xi >= 0) and reuse them
        // for the mirrored column (-xi), so the scene is symmetric in x.
        std::vector<double> floorJ(halfCols + 1), ceilJ(halfCols + 1), tint(halfCols + 1);
        for (int i = 0; i <= halfCols; ++i) {
            floorJ[i] = jitterDist(rng);
            ceilJ[i]  = jitterDist(rng);
            tint[i]   = tintDist(rng);
        }

        for (int xi = -halfCols; xi <= halfCols; ++xi) {
            int k = std::abs(xi);
            double cx = xi * tile;
            double cz = zi * tile;


            // floor: top surface slightly above floorY
            double fTop = floorY + floorJ[k];
            world.Add<FourZT::Box>(
                Point3(cx, fTop - boxHeight / 2.0, cz),
                Vec3(tile, boxHeight, tile),
                Vec3(0, 0, 0),
                mat);

            // ceiling: bottom surface slightly below ceilY
            double cBottom = ceilY - ceilJ[k];
            world.Add<FourZT::Box>(
                Point3(cx, cBottom + boxHeight / 2.0, cz),
                Vec3(tile, boxHeight, tile),
                Vec3(0, 0, 0),
                mat);
        }
    }

    auto light = std::make_shared<FourZT::Emissive>(Color(70,70,70));
    world.Add<FourZT::Sphere>(
        Point3(0, 0, -221),
        20,
        light);  

    // central sphere
    auto glass = std::make_shared<FourZT::Metal>(Color(0.8, 0.85, 0.88), 0.5);
    world.Add<FourZT::Sphere>(
        Point3(0, 0, 100),
        50,
        glass);

    FourZT::Engine engine(settings);
    FourZT::Image out = engine.Render(camera, world);
    out.Save("demo_2_output.jpg");
}

// From "Ray Tracing In One Weekend" (end of book 1) by Peter Shirley
void RunDemoRTIOW(FourZT::Settings& settings) {
    settings.aspectRatio = 16.0 / 9.0;
    settings.outputWidth = 1200;
    settings.samplesPerPixel = 500;

    FourZT::World world;
    auto groundMaterial = std::make_shared<FourZT::Lambertian>(Color(0.5, 0.5, 0.5));
    world.Add<FourZT::Sphere>(Point3(0, -1000, 0), 1000, groundMaterial);

    for (int a = -11; a < 11; a++) {
        for (int b = -11; b < 11; b++) {
            auto chooseMaterial = RandomDouble();
            Point3 center(a + 0.9*RandomDouble(), 0.2, b + 0.9*RandomDouble());

            if ((center - Point3(4, 0.2, 0)).length() > 0.9) {
                std::shared_ptr<FourZT::Material> sphereMaterial;

                if (chooseMaterial < 0.8) {
                    // diffuse
                    const Color randomColor1(RandomDouble(), RandomDouble(), RandomDouble());
                    const Color randomColor2(RandomDouble(), RandomDouble(), RandomDouble());
                    const auto albedo = hadamard(randomColor1, randomColor2);
                    sphereMaterial = std::make_shared<FourZT::Lambertian>(albedo);
                    world.Add<FourZT::Sphere>(center, 0.2, sphereMaterial);
                } else if (chooseMaterial < 0.95) {
                    // metal
                    const Color albedo(
                        0.5 + 0.5 * RandomDouble(),
                        0.5 + 0.5 * RandomDouble(),
                        0.5 + 0.5 * RandomDouble());
                    const auto fuzz = 0.5 * RandomDouble();
                    sphereMaterial = std::make_shared<FourZT::Metal>(albedo, fuzz);
                    world.Add<FourZT::Sphere>(center, 0.2, sphereMaterial);
                } else {
                    // glass
                    sphereMaterial = std::make_shared<FourZT::Dielectric>(1.5);
                    world.Add<FourZT::Sphere>(center, 0.2, sphereMaterial);
                }
            }
        }
    }

    auto material1 = std::make_shared<FourZT::Dielectric>(1.5);
    world.Add<FourZT::Sphere>(Point3(0, 1, 0), 1.0, material1);

    auto material2 = std::make_shared<FourZT::Lambertian>(Color(0.4, 0.2, 0.1));
    world.Add<FourZT::Sphere>(Point3(-4, 1, 0), 1.0, material2);

    auto material3 = std::make_shared<FourZT::Metal>(Color(0.7, 0.6, 0.5), 0.0);
    world.Add<FourZT::Sphere>(Point3(4, 1, 0), 1.0, material3);

    FourZT::Camera camera(Point3(13, 2, 3), Point3(0, 0, 0), 20.0);
    FourZT::Engine engine(settings);
    FourZT::Image out = engine.Render(camera, world);
    out.Save("demo_3_output.jpg");
}

void RunDemoVideo(FourZT::Settings& settings) {
    settings.aspectRatio = 16.0 / 9.0;
    settings.outputHeight = 800;
    settings.samplesPerPixel = 300;
    settings.maxDepth = 4;

    constexpr int fps = 24;
    constexpr int loopDurationSeconds = 15;
    constexpr int frameCount = fps * loopDurationSeconds;
    constexpr double pi = 3.14159265358979323846;
    constexpr double twoPi = 2.0 * pi;

    const std::shared_ptr<FourZT::Material> sunMaterial =
        std::make_shared<FourZT::Emissive>(Color(10.0, 6.0, 2.0));
    const std::shared_ptr<FourZT::Material> bodyMaterials[] = {
        std::make_shared<FourZT::Lambertian>(Color(0.75, 0.24, 0.12)),
        std::make_shared<FourZT::Lambertian>(Color(0.12, 0.58, 0.62)),
        std::make_shared<FourZT::Lambertian>(Color(0.48, 0.22, 0.68)),
        std::make_shared<FourZT::Lambertian>(Color(0.72, 0.56, 0.18)),
        std::make_shared<FourZT::Lambertian>(Color(0.2, 0.38, 0.78))
    };
    const std::shared_ptr<FourZT::Material> satelliteMaterials[] = {
        std::make_shared<FourZT::Lambertian>(Color(0.62, 0.5, 0.42)),
        std::make_shared<FourZT::Lambertian>(Color(0.68, 0.72, 0.62)),
        std::make_shared<FourZT::Lambertian>(Color(0.56, 0.48, 0.7)),
        std::make_shared<FourZT::Lambertian>(Color(0.72, 0.66, 0.5)),
        std::make_shared<FourZT::Lambertian>(Color(0.5, 0.64, 0.74))
    };
    const double orbitRadii[] = {3.8, 5.8, 7.8, 10.0, 12.2};
    const double bodySizes[] = {0.62, 0.52, 0.7, 0.86, 0.76};
    const double satelliteRadii[] = {1.0, 0.9, 1.15, 1.35, 1.25};
    const double satelliteSizes[] = {0.16, 0.14, 0.19, 0.22, 0.2};
    const int orbitSpeeds[] = {1, -1, 1, -2, 2};
    const int satelliteSpeeds[] = {1, 1, 1, 1, 1};

    FourZT::Camera camera(Point3(0, 3.0, -29.0), Point3(0, 0, 0), 42.0);
    camera.useSkybox = false;
    camera.background = Color(0.0, 0.0, 0.0);

    FourZT::Engine engine(settings);
    std::vector<FourZT::Image> frames;
    frames.reserve(frameCount);

    for (int frame = 0; frame < frameCount; ++frame) {
        const double phase = twoPi * frame / frameCount;
        FourZT::World world;
        world.Add<FourZT::Sphere>(Point3(0, 0, 0), 2.2, sunMaterial);

        for (int orbit = 0; orbit < 5; ++orbit) {
            const double radius = orbitRadii[orbit];
            const double angle = orbitSpeeds[orbit] * phase;
            const double x = radius * std::cos(angle);
            const double z = radius * std::sin(angle);
            const double y = orbit == 0 ? 0.9 * std::sin(2.0 * angle)
                            : orbit == 1 ? 0.8 * std::sin(angle)
                                         : 1.1 * std::cos(angle);
            const Point3 bodyCenter(x, y, z);
            world.Add<FourZT::Sphere>(bodyCenter, bodySizes[orbit], bodyMaterials[orbit]);

            const double satelliteAngle =
                (orbitSpeeds[orbit] + satelliteSpeeds[orbit]) * phase + pi / 3.0;
            const double satelliteX = satelliteRadii[orbit] * std::cos(satelliteAngle);
            const double satelliteZ = satelliteRadii[orbit] * std::sin(satelliteAngle);
            const Point3 satelliteCenter(
                x + satelliteX,
                y + 0.35 * std::sin(satelliteAngle),
                z + satelliteZ);
            world.Add<FourZT::Sphere>(
                satelliteCenter, satelliteSizes[orbit], satelliteMaterials[orbit]);
        }

        frames.push_back(engine.Render(camera, world));
    }

    FourZT::VideoSettings videoSettings;
    videoSettings.fps = fps;
    videoSettings.quality = 85;
    FourZT::Video video(std::move(frames), videoSettings);
    if (!video.Save("demo_4_orbital_clock.gif"))
        std::fprintf(stderr, "Failed to save demo_4_orbital_clock.gif\n");
}

int main(int argc, char** argv) {
    Parser parser(argc, argv);
    FourZT::Settings settings = GetEngineSettings(parser);
    
    if (parser.HasArgument("--help")) {
        ShowHelp();
        return 0;
    } 

    if (!parser.HasArgument("--demo")) {
        RunDemoCornellBox(settings);
        return 0;
    }

    switch (toint(parser.GetArgumentValue("--demo"))) {
    case 0:
        RunDemoCornellBox(settings);
        RunDemoVoid(settings);
        RunDemoRTIOW(settings);
        RunDemoVideo(settings);
        break;
    case 1:
        RunDemoCornellBox(settings);
        break;
    case 2:
        RunDemoVoid(settings);
        break;
    case 3:
        RunDemoRTIOW(settings);
        break;
    case 4: // video demo
        RunDemoVideo(settings);
        break;

    default:
        std::printf("Cannot find demo, rendering demo 1\n");
        RunDemoCornellBox(settings);
        break;
    }
}
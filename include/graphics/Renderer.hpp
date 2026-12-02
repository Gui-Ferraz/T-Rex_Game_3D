#include "graphics/Camera.hpp"
#include "graphics/Framebuffer.hpp"
#include "graphics/Material.hpp"
#include "graphics/Mesh.hpp"
#include "graphics/Scene.hpp"
#include "graphics/Transform.hpp"
#include "graphics/Viewport.hpp"
#include "graphics/ZBuffer.hpp"

class Renderer
{
public:
    static void renderMesh(
        Framebuffer& framebuffer, ZBuffer& zbuffer,
        const Mesh& mesh, const Transform& transform,
        const Material& material, const Camera& camera,
        const Viewport& viewport, const Scene& scene
    );

    // Solid color | no lighting
    static void renderMesh(
        Framebuffer& framebuffer, ZBuffer& zbuffer,
        const Mesh& mesh, const Transform& transform,
        const Camera& camera, const Viewport& viewport
    );
};
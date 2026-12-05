#pragma once
#include <ucsl/math.h>

namespace ucsl::resources::btmesh::v3 {
    struct Primitive {
        enum class Type : unsigned char {
            SPHERE,
            BOX,
            CAPSULE,
            CYLINDER
        };

        Type type;
        unsigned char layer;
        unsigned int material;
        math::Position position;
        math::Rotation rotation;
        math::Position dimensions;
    };

    struct Shape {
        struct Face {
            unsigned short a;
            unsigned short b;
            unsigned short c;
        };

        enum class Flags : unsigned char {
            U16_FACES,
            CONVEX_SHAPE
        };

        Flags flags;
        unsigned int layer;
        unsigned int vertexCount;
        unsigned int faceCount;
        unsigned int bvhSize;
        unsigned int materialCount;
        unsigned int unk0;
        unsigned int unk1;
        math::Vector3* vertices;
        Face* faces;
        void* bvh;
        unsigned int* materials;
    };

    struct BtMeshData {
        int unk0; // probably an empty signature
        unsigned int version;
        Shape* shapes;
        unsigned int shapeCount;
        unsigned int primitiveCount;
        Primitive* primitives;
    };
}

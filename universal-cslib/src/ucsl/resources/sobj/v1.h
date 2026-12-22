#pragma once
#include <ucsl/containers/arrays/tarray.h>
#include <ucsl/math.h>
#include <ucsl/object-id.h>

namespace ucsl::resources::sobj::v1 {
	struct ObjectTransformData {
		ucsl::math::Position position;
		ucsl::math::Position rotation;
	};

	enum ReplicationAlignment : unsigned char {
		NONE,
		GROUND,
		GUIDE,
		GRIND,
		SV,
		CIRCLE,
		UNK6,
		UNK7,
		UNK8,
		UNK9,
		UNK10,
		UNK11,
		UNK12,
		UNK13,
		UNK14,
		UNK15,
	};

	enum ReplicationLayout : unsigned char {
		FRONT,
		SIDE,
		UP,
	};

	template<typename AllocatorSystem>
	struct ObjectData {
		ucsl::objectids::ObjectIdV0 id;
		unsigned char replicationFlags;
		unsigned int objectClassId;
		unsigned int bvhNode;
		float replicationInterval;
		float m_distance;
		float m_range;
		containers::arrays::TArray<ObjectTransformData, AllocatorSystem> instances;
		// parameter data follows, aligned at 16
	};

	struct ObjectTypeData {
		const char* name;
		unsigned int objectIndexCount;
		unsigned short* objectIndices;
	};

	template<typename AllocatorSystem>
	struct SetObjectData {
		unsigned int magic;
		unsigned int version;
		unsigned int objectTypeCount;
		ObjectTypeData* objectTypes;
		int bvh;
		ObjectData<AllocatorSystem>** objects;
		unsigned int objectCount;
		unsigned int bvhNodeCount;
		unsigned int objectInstanceCount;
	};
}

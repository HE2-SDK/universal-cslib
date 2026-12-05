#pragma once
#include <ucsl/resources/asm/v103-miller.h>
#include <simple-reflection/simple-reflection.h>
#include <ucsl-reflection/operators.h>
#include <ucsl-reflection/reflections/basic-types.h>

namespace ucsl::resources::animation_state_machine::v103_miller::reflections {
	using namespace simplerfl;
	using namespace ucsl::reflection;

	namespace impl = ::ucsl::resources::animation_state_machine::v103_miller;

	struct ClipDataAnimationSettings : simplerfl::nominal<structure<impl::ClipData::AnimationSettings, "ClipDataAnimationSettings", void,
		field<const char*, "resourceName">,
		field<float, "start">,
		field<float, "end">,
		field<float, "speed">,
		field<bitfield<unsigned char,
			component<bool, "mirror", 0, 1>,
			component<bool, "playUntilAnimationEnded", 1, 1>,
			component<bool, "noAnimationResolution", 2, 1>
		>, "flags">,
		field<bool, "loops">
	>> {};

	struct ClipData : simplerfl::nominal<structure<impl::ClipData, "ClipData", void,
		field<const char*, "name">,
		field<ClipDataAnimationSettings, "animationSettings">,
		field<unsigned short, "triggerCount">,
		field<short, "triggerOffset">,
		field<short, "blendMaskIndex">,
		field<unsigned short, "childClipIndexCount">,
		field<short, "childClipIndexOffset">
	>> {};

	struct TransitionType : simplerfl::nominal<enumeration<impl::TransitionType, "TransitionType", unsigned char,
		option<"IMMEDIATE">,
		option<"FROZEN">,
		option<"SMOOTH">,
		option<"SYNCHRONIZE">,
		option<"HOLD_TO">,
		option<"HOLD_BOTH">,
		option<"WAIT_FROM">,
		option<"WAIT_FROM_HOLD_TO">,
		option<"USER_0">,
		option<"USER_1">,
		option<"USER_2">
	>> {};

	struct TransitionEasingType : simplerfl::nominal<enumeration<impl::TransitionEasingType, "TransitionEasingType", unsigned char,
		option<"LINEAR">,
		option<"CUBIC">
	>> {};

	struct TransitionDataTransitionInfo : simplerfl::nominal<structure<impl::TransitionData::TransitionInfo, "TransitionDataTransitionInfo", void,
		field<TransitionType, "type">,
		field<TransitionEasingType, "easingType">,
		field<short, "targetStateIndex">,
		field<float, "transitionTime">
	>> {};

	struct TransitionData : simplerfl::nominal<structure<impl::TransitionData, "TransitionData", void,
		field<TransitionDataTransitionInfo, "transitionInfo">,
		field<short, "transitionTimeVariableIndex">
	>> {};

	struct StateType : simplerfl::nominal<enumeration<impl::StateType, "StateType", char,
		fixed_option<"NULL_STATE", -1>,
		option<"CLIP">,
		option<"BLEND_TREE">,
		option<"NONE">
	>> {};

	struct StateData : simplerfl::nominal<structure<impl::StateData, "StateData", void,
		field<const char*, "name">,
		field<StateType, "type">,
		field<bool, "transitImmediately">,
		field<bitfield<unsigned char,
			component<bool, "loops", 0, 1>,
			component<bool, "unk1", 1, 1>,
			component<bool, "usePba", 2, 1>,
			component<bool, "usePbaBlendFactor", 3, 1>
		>, "flags">,
		field<char, "defaultLayerIndex">,
		field<short, "rootBlendNodeOrClipIndex">,
		field<short, "maxCycles">,
		field<float, "speed">,
		field<short, "speedVariableIndex">,
		field<unsigned short, "eventCount">,
		field<short, "eventOffset">,
		field<short, "transitionArrayIndex">,
		field<TransitionData, "stateEndTransition">,
		field<unsigned short, "flagIndexCount">,
		field<short, "flagIndexOffset">,
		field<float, "pbaBlendFactor">
	>> {};

	struct BlendNodeType : simplerfl::nominal<enumeration< impl::BlendNodeType, "BlendNodeType", unsigned char,
		option<"LERP">,
		option<"ADDITIVE">,
		option<"CLIP">,
		option<"OVERRIDE">,
		option<"LAYER">,
		option<"MULTIPLY">,
		option<"BLEND_SPACE">,
		option<"TWO_POINT_LERP">
	>> {};

	struct BlendNodeData : simplerfl::nominal<structure<impl::BlendNodeData, "BlendNodeData", void,
		field<BlendNodeType, "type">,
		field<short, "blendSpaceIndex">,
		field<short, "blendFactorVariableIndex">,
		field<float, "blendFactorTarget">,
		field<unsigned short, "childNodeArraySize">,
		field<short, "childNodeArrayOffset">
	>> {};

	struct TransitionArrayData : simplerfl::nominal<structure<impl::TransitionArrayData, "TransitionArrayData", void,
		field<int, "size">,
		field<int, "offset">
	>> {};

	struct EventData : simplerfl::nominal<structure<impl::EventData, "EventData", void,
		field<const char*, "name">,
		field<TransitionData, "transition">
	>> {};

	struct LayerData : simplerfl::nominal<structure<impl::LayerData, "LayerData", void,
		field<const char*, "name">,
		field<unsigned short, "layerId">,
		field<short, "blendMaskIndex">
	>> {};

	struct BlendMaskData : simplerfl::nominal<structure<impl::BlendMaskData, "BlendMaskData", void,
		field<const char*, "name">,
		field<unsigned short, "maskBoneCount">,
		field<short, "maskBoneOffset">
	>> {};

	struct TriggerType : simplerfl::nominal<enumeration<impl::TriggerType, "TriggerType", unsigned char,
		option<"HIT">,
		option<"ENTER_LEAVE">
	>> {};

	struct TriggerData : simplerfl::nominal<structure<impl::TriggerData, "TriggerData", void,
		field<TriggerType, "type">,
		field<float, "unknown2">,
		field<float, "unknown3">,
		field<unsigned short, "triggerTypeIndex">,
		field<short, "colliderIndex">,
		field<const char*, "name">
	>> {};

	struct BlendSpaceDataTriangle : simplerfl::nominal<structure<impl::BlendSpaceData::Triangle, "BlendSpaceDataTriangle", void,
		field<short[3], "nodeIndices">,
		field<short, "unused">
	>> {};

	struct BlendSpaceData : simplerfl::nominal<structure<impl::BlendSpaceData, "BlendSpaceData", void,
		field<short, "xVariableIndex">,
		field<short, "yVariableIndex">,
		field<float, "xMin">,
		field<float, "xMax">,
		field<float, "yMin">,
		field<float, "yMax">,
		field<unsigned short, "nodeCount">,
		field<unsigned short, "triangleCount">,
		field<dynamic_carray<ucsl::math::Vector2, field_resolver<unsigned short, "nodeCount">>*, "nodes">,
		field<dynamic_carray<short, field_resolver<unsigned short, "nodeCount">>*, "clipIndices">,
		field<dynamic_carray<BlendSpaceDataTriangle, field_resolver<unsigned short, "triangleCount">>*, "triangles">
	>> {};

	struct AsmData : simplerfl::nominal<structure<impl::AsmData, "AsmData", void,
		field<constant<unsigned int, 0x41534D46>, "magic">,
		field<constant<int, 0x103>, "version">,
		field<int, "clipCount">,
		field<dynamic_carray<ClipData, field_resolver<int, "clipCount">>*, "clips">,
		field<int, "stateCount">,
		field<dynamic_carray<StateData, field_resolver<int, "stateCount">>*, "states">,
		field<int, "blendNodeCount">,
		field<dynamic_carray<BlendNodeData, field_resolver<int, "blendNodeCount">>*, "blendNodes">,
		field<int, "eventCount">,
		field<dynamic_carray<EventData, field_resolver<int, "eventCount">>*, "events">,
		field<int, "transitionArrayCount">,
		field<dynamic_carray<TransitionArrayData, field_resolver<int, "transitionArrayCount">>*, "transitionArrays">,
		field<int, "transitionCount">,
		field<dynamic_carray<TransitionData, field_resolver<int, "transitionCount">>*, "transitions">,
		field<TransitionData, "nullTransition">,
		field<int, "flagIndexCount">,
		field<dynamic_carray<short, field_resolver<int, "flagIndexCount">>*, "flagIndices">,
		field<int, "flagCount">,
		field<dynamic_carray<const char*, field_resolver<int, "flagCount">>*, "flags">,
		field<int, "variableCount">,
		field<dynamic_carray<const char*, field_resolver<int, "variableCount">>*, "variables">,
		field<int, "layerCount">,
		field<dynamic_carray<LayerData, field_resolver<int, "layerCount">>*, "layers">,
		field<int, "blendMaskCount">,
		field<dynamic_carray<BlendMaskData, field_resolver<int, "blendMaskCount">>*, "blendMasks">,
		field<int, "maskBoneCount">,
		field<dynamic_carray<const char*, field_resolver<int, "maskBoneCount">>*, "maskBones">,
		field<int, "triggerCount">,
		field<dynamic_carray<TriggerData, field_resolver<int, "triggerCount">>*, "triggers">,
		field<int, "triggerTypeCount">,
		field<dynamic_carray<const char*, field_resolver<int, "triggerTypeCount">>*, "triggerTypes">,
		field<int, "colliderCount">,
		field<dynamic_carray<const char*, field_resolver<int, "colliderCount">>*, "colliders">,
		field<short, "blendTreeRootNodeId">,
		field<int, "blendSpaceCount">,
		field<dynamic_carray<BlendSpaceData, field_resolver<int, "blendSpaceCount">>*, "blendSpaces">,
		field<int, "childClipIndexCount">,
		field<dynamic_carray<short, field_resolver<int, "childClipIndexCount">>*, "childClipIndices">
	>> {};
}

namespace simplerfl {
	template<> struct canonical<ucsl::resources::animation_state_machine::v103_miller::ClipData::AnimationSettings> { using type = ucsl::resources::animation_state_machine::v103_miller::reflections::ClipDataAnimationSettings; };
	template<> struct canonical<ucsl::resources::animation_state_machine::v103_miller::ClipData> { using type = ucsl::resources::animation_state_machine::v103_miller::reflections::ClipData; };
	template<> struct canonical<ucsl::resources::animation_state_machine::v103_miller::TransitionType> { using type = ucsl::resources::animation_state_machine::v103_miller::reflections::TransitionType; };
	template<> struct canonical<ucsl::resources::animation_state_machine::v103_miller::TransitionEasingType> { using type = ucsl::resources::animation_state_machine::v103_miller::reflections::TransitionEasingType; };
	template<> struct canonical<ucsl::resources::animation_state_machine::v103_miller::TransitionData::TransitionInfo> { using type = ucsl::resources::animation_state_machine::v103_miller::reflections::TransitionDataTransitionInfo; };
	template<> struct canonical<ucsl::resources::animation_state_machine::v103_miller::TransitionData> { using type = ucsl::resources::animation_state_machine::v103_miller::reflections::TransitionData; };
	template<> struct canonical<ucsl::resources::animation_state_machine::v103_miller::StateType> { using type = ucsl::resources::animation_state_machine::v103_miller::reflections::StateType; };
	template<> struct canonical<ucsl::resources::animation_state_machine::v103_miller::StateData> { using type = ucsl::resources::animation_state_machine::v103_miller::reflections::StateData; };
	template<> struct canonical<ucsl::resources::animation_state_machine::v103_miller::BlendNodeType> { using type = ucsl::resources::animation_state_machine::v103_miller::reflections::BlendNodeType; };
	template<> struct canonical<ucsl::resources::animation_state_machine::v103_miller::BlendNodeData> { using type = ucsl::resources::animation_state_machine::v103_miller::reflections::BlendNodeData; };
	template<> struct canonical<ucsl::resources::animation_state_machine::v103_miller::TransitionArrayData> { using type = ucsl::resources::animation_state_machine::v103_miller::reflections::TransitionArrayData; };
	template<> struct canonical<ucsl::resources::animation_state_machine::v103_miller::EventData> { using type = ucsl::resources::animation_state_machine::v103_miller::reflections::EventData; };
	template<> struct canonical<ucsl::resources::animation_state_machine::v103_miller::LayerData> { using type = ucsl::resources::animation_state_machine::v103_miller::reflections::LayerData; };
	template<> struct canonical<ucsl::resources::animation_state_machine::v103_miller::BlendMaskData> { using type = ucsl::resources::animation_state_machine::v103_miller::reflections::BlendMaskData; };
	template<> struct canonical<ucsl::resources::animation_state_machine::v103_miller::TriggerType> { using type = ucsl::resources::animation_state_machine::v103_miller::reflections::TriggerType; };
	template<> struct canonical<ucsl::resources::animation_state_machine::v103_miller::TriggerData> { using type = ucsl::resources::animation_state_machine::v103_miller::reflections::TriggerData; };
	template<> struct canonical<ucsl::resources::animation_state_machine::v103_miller::BlendSpaceData::Triangle> { using type = ucsl::resources::animation_state_machine::v103_miller::reflections::BlendSpaceDataTriangle; };
	template<> struct canonical<ucsl::resources::animation_state_machine::v103_miller::BlendSpaceData> { using type = ucsl::resources::animation_state_machine::v103_miller::reflections::BlendSpaceData; };
	template<> struct canonical<ucsl::resources::animation_state_machine::v103_miller::AsmData> { using type = ucsl::resources::animation_state_machine::v103_miller::reflections::AsmData; };
}

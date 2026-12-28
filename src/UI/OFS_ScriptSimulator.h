#pragma once

#include "imgui.h"
#include "OFS_Reflection.h"
#include "OFS_BinarySerialization.h"
#include "OFS_Event.h"

#include <memory>
#include <string>
#include <vector>

class ScriptSimulator {
private:
	ImVec2 startDragP1;
	ImVec2 startDragP2;
	ImVec2* dragging = nullptr;
	float mouseValue;
	uint32_t stateHandle = 0xFFFF'FFFF;
	bool IsMovingSimulator = false;
	// Which part of the simulator is being dragged: its body moves it, its
	// ends (2D) or the edges and corners of its frame (3D) resize it.
	enum class SimHandle : int32_t
	{
		None, Move, End1, End2,
		// The long sides of the 2D bar, which set its width.
		Side1, Side2,
		Top, Bottom, Left, Right, TopLeft, TopRight, BottomLeft, BottomRight
	};
	SimHandle activeHandle = SimHandle::None;
	float dragStartWidth = 0.f;
	ImVec2 dragStartFrameMin;
	ImVec2 dragStartFrameMax;
	// Turning the camera by holding Alt and dragging over the 3D model.
	bool orbiting = false;
	// The 3D frame relative to the model's centre, in its own units, as last
	// drawn, which fitting to the player sizes the model from.
	ImVec2 fitRelMin;
	ImVec2 fitRelMax;
	bool fitRelValid = false;
	float orbitStartYaw = 0.f;
	float orbitStartElevation = 0.f;
	bool EnableVanilla = false;
	bool MouseOnSimulator = false;
public:
	static constexpr const char* WindowId = "###SIMULATOR";

	// What the simulator draws. Stored as ShowMultiAxis in the saved state and
	// EnableVanilla here, as it always was, so existing configs load unchanged;
	// this is only the one place that reads them as a single choice.
	enum class Mode : int32_t
	{
		Bar,
		Model3D,
		Slider,
		Count
	};
	Mode CurrentMode() noexcept;
	void SetMode(Mode mode) noexcept;
	void CycleMode() noexcept;

	float positionOverride = -1.f;

	// The frame the simulator is moved and resized by, on screen, updated
	// every frame. For the 3D model, the largest box it can take up whatever
	// its axes do, from the current camera, set while drawing it.
	ImVec2 FrameMin;
	ImVec2 FrameMax;
	ImVec2 ModelDrawnMin;
	ImVec2 ModelDrawnMax;
	bool ModelDrawnValid = false;
	inline uint32_t StateHandle() const noexcept { return stateHandle; }
	// The frame the simulator was last drawn on.
	int32_t LastDrawnFrame = -1;

	// Set when the default layout is built. The video window does not exist
	// yet at that point, so centring then puts the simulator in the middle of
	// the whole window, across the timeline; this centres it over the video
	// the first time the video is on screen instead.
	bool CenterWhenVideoShows = false;

	void MouseMovement(const OFS_SDL_Event* ev) noexcept;

	inline float getMouseValue() const { return mouseValue; }

	// One bar of the simulator. Used for the ordinary single axis view.
	struct AxisBar
	{
		ImVec2 p1;
		ImVec2 p2;
		float position = 0.f;
		// Non-const: the action lookups used for the indicators are non-const.
		class Funscript* script = nullptr;
		ImColor frontColor;
		std::string label;
		bool isActive = false;
	};
	void drawAxisBar(struct ImDrawList* drawList, const struct SimulatorState& state,
		const AxisBar& axis, float currentTime, bool showLabel) noexcept;

	// The six TCode axes, in the order they are laid out for the readout.
	enum class Axis : int32_t
	{
		Stroke = 0, // L0
		Surge,      // L1
		Sway,       // L2
		Twist,      // R0
		Roll,       // R1
		Pitch,      // R2
		Count
	};
	struct MultiAxisValues
	{
		// Live position of each axis, 0..100, 50 being neutral.
		float value[(int32_t)Axis::Count];
		// Whether a script is actually driving that axis.
		bool mapped[(int32_t)Axis::Count];
		MultiAxisValues() noexcept
		{
			for(int32_t i = 0; i < (int32_t)Axis::Count; i += 1) {
				value[i] = 50.f;
				mapped[i] = false;
			}
		}
	};
	// Ribs inside the canal are dragged along by the rod rather than sitting
	// still, so they need to persist between frames: how far they are currently
	// pulled, and where the rod was last frame to work out which way it moved.
	float ribDrag = 0.f;
	// Flesh in motion: how fast the ridges are being dragged, in ridge periods
	// a second; how far the soft sleeve about the opening is jiggling as the
	// case strokes, and how fast; how far the cervix is squashed and how fast
	// that is changing; and how fast the uterus is distending.
	float ribDragVel = 0.f;
	float fleshJiggle = 0.f;
	float fleshJiggleVel = 0.f;
	float fleshLastStroke = 0.f;
	float fleshLastStrokeVel = 0.f;
	bool fleshPrimed = false;
	float cervixPress = 0.f;
	float cervixPressVel = 0.f;
	float uterusDistensionVel = 0.f;
	float lastInsertion = -1.f;
	// How far each ring of the lips is held open beyond its rest, and how fast
	// that is changing: the lips open to the rod as a spring, so they lag a
	// touch behind it going in and settle back as it withdraws.
	std::vector<float> lipGape;
	std::vector<float> lipGapeVel;

	// Easter egg for the 3D model: stroke hard and fast for long enough and the
	// rod finishes inside the sleeve. Off by default and deliberately not
	// saved, so it never turns up in a session that did not ask for it.
	bool FinishEasterEgg = false;
	// 0 to 1. Fills with how fast the rod is moving while it is inside, and
	// drains on its own, so slow strokes never get there.
	float FinishStimulation = 0.f;
	int32_t FinishCount = 0;
	struct FinishDrop
	{
		// Along the body's own axis and across it, in the body's frame, so the
		// fluid rides with the sleeve as it strokes rather than hanging in the air.
		float y = 0.f;
		float x = 0.f;
		float z = 0.f;
		float vy = 0.f;
		float vx = 0.f;
		float vz = 0.f;
		float life = 1.f;
		float size = 1.f;
		bool settled = false;
		// Which rope this node belongs to. Nodes of one rope are released in
		// order and stay next to each other in the list, which is what the
		// strands between them are drawn from.
		int32_t rope = 0;
		// 0 flying up the canal, 1 clinging to the closed end of the reservoir,
		// 2 falling to the pool, 3 merging into it, 4 spent short of the
		// reservoir and sliding back down the canal, 5 sitting on the tip of
		// the rod, from where a hard enough thrust throws it up again. How
		// long it has left to cling.
		int32_t phase = 0;
		float timer = 0.f;
		// Where it stuck, and how far it has since drooped from there on a
		// thread.
		float anchorY = 0.f;
		float sag = 0.f;
	};
	std::vector<FinishDrop> FinishDrops;
	float finishLastInsertion = -1.f;
	// The rope currently being let out: how far through its nodes, how long
	// since it started, how hard, and the phase of its curl.
	int32_t finishEmitIndex = 0;
	float finishEmitTimer = 0.f;
	float finishEmitStrength = 0.f;
	int32_t finishRopeId = 0;
	float finishRopeWobble = 0.f;
	// How far the opening at the tip of the rod is dilated as a spurt comes out
	// of it, 0 to 1, and how fast that is changing: flesh, so it springs.
	float meatusDilate = 0.f;
	float meatusDilateVel = 0.f;
	// Everything let out gathers into one pile at the closed end of the canal
	// and stays there, so it fills a finish at a time. The volume is in the
	// model's own units; the fraction is how full the canal is.
	float FinishPileVolume = 0.f;
	float FinishPileFraction = 0.f;
	// How far the uterus has distended, 0 collapsed and empty to 1 at its most,
	// which it reaches holding ten finishes. It follows what it holds, easing
	// out after each spurt.
	float UterusDistension = 0.f;
	// Set to finish at once rather than waiting to be stroked up to it, for
	// trying the easter egg out.
	bool FinishRequested = false;
	// For the UI tests: an axis held at a position, 0 to 100, as if a script
	// drove it, or below zero to leave it to its script. Lets a test tilt the
	// model with no roll or pitch script loaded.
	float TestAxisOverride[(int32_t)Axis::Count] = { -1.f, -1.f, -1.f, -1.f, -1.f, -1.f };

	// Posing the 3D model with handles, an experimental setting: the case for
	// stroke, a ring for twist, the tip for roll and pitch, and a square on
	// the floor for surge and sway. Dragging one previews the pose, and
	// letting go puts a point at the playhead on each axis that moved.
	enum class PoseHandle : int32_t
	{
		None = -1,
		Case,
		Ring,
		Tip,
		Floor,
		// The tip again, in its place seen from the front, for stroke and
		// roll, and from the side, for stroke and pitch.
		Front,
		Side,
		Count
	};
	// Where each handle was drawn last frame, for the UI tests to aim at.
	ImVec2 PoseHandleScreen[(int32_t)PoseHandle::Count];
	bool PoseHandlesShown = false;
	PoseHandle PoseHovered = PoseHandle::None;
	PoseHandle PoseDragging = PoseHandle::None;
	// "Pause to pose" is showing under the model: handles on, but playing.
	bool PoseHintShown = false;
	// The pose being dragged to on an axis, or below zero when none is.
	inline float PoseValue(int32_t axis) const noexcept { return poseOverride[axis]; }
	// The same for whichever axis a script drives, or below zero.
	float PoseValueFor(const class Funscript* script) const noexcept;

	// Puppet recording. Armed, the handles stay up while the video plays, and
	// holding one records the axes it moves for as long as it is held: a take.
	// Letting go writes the take, simplified, over the points it covers.
	bool PuppetArmed = false;
	inline bool PuppetTaking() const noexcept { return takeActive; }
	// Where the record button under the model was drawn, for the UI tests.
	ImVec2 PuppetButtonCenter = ImVec2(0.f, 0.f);
	bool PuppetButtonShown = false;
	// The top and side views are showing, for the UI tests.
	bool InsetViewsShown = false;
	// Where each handle was drawn in the top and side views last frame.
	ImVec2 InsetHandleScreen[2][(int32_t)PoseHandle::Count];

	// One frame of the simulator for a preview video: the model, or the bar
	// in 2D, at a time in the scripts, fitted into an area of an image being
	// drawn off screen. The model's springs and pools are stepped by dt, a
	// frame of the video, with motion of their own, kept apart from what is
	// on screen; restart starts that motion afresh, for a new video.
	void DrawExportFrame(struct ImDrawList* drawList, ImVec2 areaMin, ImVec2 areaMax,
		float time, float dt, bool restart) noexcept;
private:
	// Everything about the model that moves on from one frame to the next:
	// the springs in the flesh and the slosh of the pools, listed once, so the
	// copy the preview video keeps and the live one cannot drift apart.
#define OFS_MODEL_MOTION(X) \
	X(float, ribDrag, 0.f) X(float, ribDragVel, 0.f) \
	X(float, fleshJiggle, 0.f) X(float, fleshJiggleVel, 0.f) \
	X(float, fleshLastStroke, 0.f) X(float, fleshLastStrokeVel, 0.f) X(bool, fleshPrimed, false) \
	X(float, cervixPress, 0.f) X(float, cervixPressVel, 0.f) \
	X(float, UterusDistension, 0.f) X(float, uterusDistensionVel, 0.f) \
	X(float, lastInsertion, -1.f) \
	X(std::vector<float>, lipGape, {}) X(std::vector<float>, lipGapeVel, {}) \
	X(float, poolTiltX, 0.f) X(float, poolTiltZ, 0.f) X(float, poolTiltVelX, 0.f) X(float, poolTiltVelZ, 0.f) \
	X(float, poolBob, 0.f) X(float, poolBobVel, 0.f) X(float, canalBob, 0.f) X(float, canalBobVel, 0.f) \
	X(float, poolLastStroke, 0.f) X(float, poolLastStrokeVel, 0.f) \
	X(float, poolLastSway, 0.f) X(float, poolLastSwayVel, 0.f) \
	X(float, poolLastSurge, 0.f) X(float, poolLastSurgeVel, 0.f) \
	X(float, poolLastTipVel, 0.f) X(bool, poolMotionPrimed, false)
	struct ModelMotion {
#define OFS_MOTION_FIELD(type, name, init) type name = init;
		OFS_MODEL_MOTION(OFS_MOTION_FIELD)
#undef OFS_MOTION_FIELD
	};
	ModelMotion captureMotion() const noexcept;
	// The top and side views, drawn after the model itself.
	void drawInsetViews(struct ImDrawList* drawList, const struct SimulatorState& state,
		const MultiAxisValues& axes, ImVec2 modelCenter, float modelScale,
		const bool* hasTrack, bool posing) noexcept;
	// Where inset v, 0 the top view and 1 the side, sits and how it looks:
	// its box, its camera, and the model's centre and scale in it. False
	// when the views are off or not measured yet.
	bool insetLayout(int32_t v, const struct SimulatorState& state, ImVec2 modelCenter, float modelScale,
		ImVec2& boxMin, ImVec2& boxMax, struct SimulatorState& view, ImVec2& centre, float& scale) const noexcept;
	bool insetMeasured = false;
	// Which view the pose handle under the mouse or being dragged is in: 0
	// the model itself, 1 the top view, 2 the side. The handles are drawn in
	// each, and only the one the mouse is in shows them lit.
	int32_t poseView = 0;
	int32_t poseViewDrawing = 0;
	// The view whose handles are being tested for the mouse.
	int32_t poseViewTesting = 0;
	// Each inset's extent at a unit size, measured now and then rather than
	// every frame, and how many frames ago.
	ImVec2 insetRelMin[2] = { ImVec2(-1.f, -1.f), ImVec2(-1.f, -1.f) };
	ImVec2 insetRelMax[2] = { ImVec2(1.f, 1.f), ImVec2(1.f, 1.f) };
	int32_t insetMeasuredFrame = -1000;
	// The main model's extent at rest, at a unit size, which the views are
	// placed beside: placed beside its extent as drawn, they moved whenever
	// a guide swung out with the pose.
	ImVec2 insetAnchorMin = ImVec2(-1.f, -1.f);
	ImVec2 insetAnchorMax = ImVec2(1.f, 1.f);
	void restoreMotion(const ModelMotion& motion) noexcept;
	// The preview video's own motion, and how its model is fitted.
	ModelMotion exportMotion;
	ImVec2 exportRelMin = ImVec2(0.f, 0.f);
	ImVec2 exportRelMax = ImVec2(0.f, 0.f);
	// The frame time the model steps by: the preview video's while one is
	// drawn, otherwise the app's.
	float motionDtOverride = -1.f;
	float modelDeltaTime() const noexcept;

	// The take being recorded: each axis's samples, time and value.
	bool takeActive = false;
	std::vector<std::pair<float, float>> takeSamples[(int32_t)Axis::Count];
	void startTake(const bool* hasTrack) noexcept;
	void sampleTake(const bool* hasTrack) noexcept;
	void commitTake(const bool* hasTrack) noexcept;
	void drawPuppetButton(struct ImDrawList* drawList, ImGuiID simId, bool playing) noexcept;
	// The pose being dragged to: each axis as dragged, before any snapping,
	// and where it started, so letting go writes only the axes that moved.
	float poseRaw[(int32_t)Axis::Count] = {};
	float poseStart[(int32_t)Axis::Count] = {};
	float poseOverride[(int32_t)Axis::Count] = { -1.f, -1.f, -1.f, -1.f, -1.f, -1.f };
	ImVec2 poseLastMouse = ImVec2(0.f, 0.f);
	float poseLastRingAngle = 0.f;
	// Each axis's mode and direction when the handle being dragged was taken.
	bool poseModeEndOn[2] = { false, false };
	ImVec2 poseModeDir[2] = { ImVec2(0.f, 0.f), ImVec2(0.f, 0.f) };
	// How far each handle has grown under the mouse, eased, 0 to 1.
	float poseGrow[(int32_t)PoseHandle::Count] = {};
	// Whether a handle has the mouse this frame, which keeps the frame's own
	// move and resize from taking it too.
	bool poseTookMouse = false;
	// The handles are up this frame, which the model's own twist marker
	// makes way for.
	bool posingThisFrame = false;
	// The axes of the pose handle under the mouse or being dragged, whose
	// guides light up.
	bool poseLitAxis[(int32_t)Axis::Count] = {};
	void updatePoseHandles(const struct SimulatorState& state, const MultiAxisValues& axes,
		const bool* hasTrack, ImVec2 center, float scale, ImGuiID simId) noexcept;
	void drawPoseHandles(struct ImDrawList* drawList, const struct SimulatorState& state,
		const MultiAxisValues& axes, const bool* hasTrack, ImVec2 center, float scale) noexcept;
	void commitPose(const bool* hasTrack) noexcept;
	void cancelPose(ImGuiID simId) noexcept;
	void poseDirections(PoseHandle handle, const struct SimulatorState& state, const float* value,
		const bool* hasTrack, ImVec2 center, float scale, ImVec2* outDir, bool* outEndOn) noexcept;
public:
	// What the tip holds up in the canal, fallen back onto it short of the
	// cervix, in the same units as the pile.
	float FinishCanalVolume = 0.f;
	// The pools slosh. How far the surface of each is tipped across the body, as
	// a slope along its x and z, and how fast; how far the pool in the uterus
	// bobs along the body and the pool on the tip bobs on it, and how fast; and
	// what the body and the tip were doing last frame, to tell how they are
	// being thrown about.
	float poolTiltX = 0.f;
	float poolTiltZ = 0.f;
	float poolTiltVelX = 0.f;
	float poolTiltVelZ = 0.f;
	float poolBob = 0.f;
	float poolBobVel = 0.f;
	float canalBob = 0.f;
	float canalBobVel = 0.f;
	float poolLastStroke = 0.f;
	float poolLastStrokeVel = 0.f;
	float poolLastSway = 0.f;
	float poolLastSwayVel = 0.f;
	float poolLastSurge = 0.f;
	float poolLastSurgeVel = 0.f;
	float poolLastTipVel = 0.f;
	bool poolMotionPrimed = false;
	// How much pile one rope node is worth, set at the start of each finish
	// so that a whole finish adds the same share of the canal.
	float finishNodeVolume = 0.f;
	float finishDripTimer = 0.f;
	// Seconds since the current finish began, or below zero when none is under way.
	float finishClock = -1.f;
	int32_t finishPulsesFired = 0;
	// A film of what has been let out: on the wall of the canal, ring by ring,
	// and on the rod, band by band, 0 to 1. Laid down where the ropes pass and
	// where the pool stands, carried between wall and rod as the rod strokes
	// through the wet canal, and drying off slowly.
	std::vector<float> finishCanalCoat;
	std::vector<float> finishRodCoat;
	// The pool heaves as each part of a rope lands in it, and settles.
	float finishPileHeave = 0.f;
	float finishRodDripTimer = 0.f;
	// A twitch of the rod: seconds since it started, or below zero for none,
	// and how hard. Every spurt comes with one, and close to finishing the rod
	// trembles now and then.
	float finishTwitchTime = -1.f;
	float finishTwitchStrength = 0.f;
	// Where the tip was last frame, along the body, for how fast it is moving.
	float finishLastTipY = -1e9f;
	float finishTremorTimer = 0.f;

	void drawMultiAxisModel(struct ImDrawList* drawList, const struct SimulatorState& state,
		const MultiAxisValues& axes, ImVec2 center, float scale) noexcept;

	void Init() noexcept;
	void CenterSimulator() noexcept;
	// Bar | 3D | Slider, shared by the panel and the toolbar.
	void DrawModeSelector(const char* id) noexcept;
	void ShowSimulator(bool* open, std::shared_ptr<class Funscript>& activeScript, float currentTime, bool splineMode) noexcept;
};


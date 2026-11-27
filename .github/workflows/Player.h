#pragma once
#include <cstdint>

typedef int8_t int8;
typedef uint8_t uint8;
typedef int16_t int16;
typedef uint16_t uint16;
typedef int32_t int32;
typedef uint32_t uint32;
typedef int64_t int64;
typedef uint64_t uint64;
typedef uint32_t bool32;

struct Vector2 {
    int32 x;
    int32 y;
};

struct Hitbox {
    int16 left;
    int16 top;
    int16 right;
    int16 bottom;
};

struct Animator {
    void *frames;
    int32 frameID;
    int16 animationID;
    int16 prevAnimationID;
    int16 speed;
    int16 timer;
    int16 frameDuration;
    int16 frameCount;
    uint8 loopIndex;
    uint8 rotationStyle;
};

struct StateMachine {
    void (*state)(void);
    int32 timer;
    uint8 priority;
};

// Base exata de toda entidade na engine RSDKv5
struct EntityBase {
    Vector2 position;
    Vector2 scale;
    Vector2 velocity;
    Vector2 updateRange;
    int32 angle;
    int32 alpha;
    int32 rotation;
    int32 groundVel;
    int32 zdepth;
    uint16 group;
    uint16 classID;
    bool32 inRange;
    bool32 visible;
    bool32 active;
    bool32 onGround;
    uint8 direction;
    uint8 drawGroup;
    uint8 collisionLayers;
    uint8 collisionPlane;
    uint8 collisionMode;
    uint8 drawFX;
    uint8 inkEffect;
    uint8 filter;
};

enum PlayerCharacterIDs {
    ID_NONE     = 0 << 0,
    ID_SONIC    = 1 << 0,
    ID_TAILS    = 1 << 1,
    ID_KNUCKLES = 1 << 2,
    ID_AMY      = 1 << 3,
};

struct EntityPlayer : EntityBase {
    StateMachine state;
    StateMachine nextAirState;
    StateMachine nextGroundState;
    StateMachine stateGravity;
    EntityBase *camera;
    Animator animator;
    Animator tailAnimator;
    int32 minJogVelocity;
    int32 minRunVelocity;
    int32 minDashVelocity;
    int32 unused;
    int32 tailRotation;
    int32 tailDirection;
    void *tailFrames;
    uint16 aniFrames;
    uint16 tailFramesID;
    uint16 jumpAbilityState;
    int32 jumpOffset;
    int32 topSpeed;
    int32 acceleration;
    int32 deceleration;
    int32 airAcceleration;
    int32 airDeceleration;
    int32 skidSpeed;
    int32 rollingFriction;
    int32 rollingDeceleration;
    int32 gravityStrength;
    int32 abilityTimer;
    int32 jumpStrength;
    int32 jumpCap;
    int32 flailing;
    int32 sensorX;
    int32 sensorY;
    Vector2 moveLayerPosition;
    Vector2 lastMoveLayerPosition;
    int32 physicalMode;
    int32 controlMode;
    int32 characterID;
    int32 playerID;
    int32 rings;
    int32 ringExtraLife;
    int32 shield;
    int32 lives;
    int32 score;
    int32 score1UP;
    bool32 hyperRing;
    bool32 timerActive;
    int32 timer;
    int32 deathType;
    bool32 forceRespawn;
    int32 superState;
    int32 superTime;
    int32 superRingLossTimer;
    int32 superBlendTimer;
    int32 superBlendState;
    bool32 sidekick;
    int32 scoreBonus;
    int32 waterState;
    int32 drownTimer;
    int32 invincibilityTimer;
    int32 speedShoesTimer;
    int32 blinkTimer;
    int32 scrollDelay;
    int32 skidding;
    int32 pushing;
    int32 underwater;
    bool32 groundedStore;
    bool32 invertGravity;
    bool32 isChibi;
    bool32 isTransforming;
    bool32 disableGravity;
    bool32 disablePushing;
    bool32 disableDamage;
    bool32 disableTileCollisions;
    bool32 disableObjectInteractions;
    bool32 disableGroundMovement;
    bool32 onGroundPlayer;
    int32 slopeGravity;
    int32 anglePlayer;
    int32 rotationPlayer;
    int32 groundVelPlayer;
    int32 speed;
    int32 chargeTimer;
    bool32 up;
    bool32 down;
    bool32 left;
    bool32 right;
    bool32 jumpPress;
    bool32 jumpHold;
    bool32 applyJumpCap;
    int32 outerboxLeft;
    int32 outerboxTop;
    int32 outerboxRight;
    int32 outerboxBottom;
    int32 innerboxLeft;
    int32 innerboxTop;
    int32 innerboxRight;
    int32 innerboxBottom;
    int32 depthLow;
    int32 depthHigh;
    int32 debugMode;
    int32 debugItem;
    int32 debugObject;
};

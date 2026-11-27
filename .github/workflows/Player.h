#pragma once
#include "ModAPI.hpp"

enum PlayerCharacterIDs {
    ID_NONE     = 0 << 0,
    ID_SONIC    = 1 << 0,
    ID_TAILS    = 1 << 1,
    ID_KNUCKLES = 1 << 2,
    ID_AMY      = 1 << 3,
};

struct ObjectPlayer : RSDK::GameObject::Entity {
    // Variáveis estáticas do objeto Player (se necessário)
};

struct EntityPlayer : RSDK::GameObject::Entity {
    RSDK::StateMachine<EntityPlayer> state;
    RSDK::StateMachine<EntityPlayer> nextAirState;
    RSDK::StateMachine<EntityPlayer> nextGroundState;
    RSDK::StateMachine<EntityPlayer> stateGravity;
    RSDK::GameObject::Entity *camera;
    RSDK::Animator animator;
    RSDK::Animator tailAnimator;
    RSDK::int32 minJogVelocity;
    RSDK::int32 minRunVelocity;
    RSDK::int32 minDashVelocity;
    RSDK::int32 unused;
    RSDK::int32 tailRotation;
    RSDK::int32 tailDirection;
    RSDK::SpriteFrame *tailFrames;
    RSDK::uint16 aniFrames;
    RSDK::uint16 tailFramesID;
    RSDK::uint16 jumpAbilityState;
    RSDK::int32 jumpOffset;
    RSDK::int32 topSpeed;
    RSDK::int32 acceleration;
    RSDK::int32 deceleration;
    RSDK::int32 airAcceleration;
    RSDK::int32 airDeceleration;
    RSDK::int32 skidSpeed;
    RSDK::int32 rollingFriction;
    RSDK::int32 rollingDeceleration;
    RSDK::int32 gravityStrength;
    RSDK::int32 abilityTimer;
    RSDK::int32 jumpStrength;
    RSDK::int32 jumpCap;
    RSDK::int32 flailing;
    RSDK::int32 sensorX[5];
    RSDK::int32 sensorY;
    RSDK::Vector2 moveLayerPosition;
    RSDK::Vector2 lastMoveLayerPosition;
    RSDK::int32 physicalMode;
    RSDK::int32 controlMode;
    RSDK::int32 characterID;
    RSDK::int32 playerID;
    RSDK::int32 rings;
    RSDK::int32 ringExtraLife;
    RSDK::int32 shield;
    RSDK::int32 lives;
    RSDK::int32 score;
    RSDK::int32 score1UP;
    bool32 hyperRing;
    bool32 timerActive;
    RSDK::int32 timer;
    RSDK::int32 deathType;
    bool32 forceRespawn;
    RSDK::int32 superState;
    RSDK::int32 superTime;
    RSDK::int32 superRingLossTimer;
    RSDK::int32 superBlendTimer;
    RSDK::int32 superBlendState;
    bool32 sidekick;
    RSDK::int32 scoreBonus;
    RSDK::int32 waterState;
    RSDK::int32 drownTimer;
    RSDK::int32 invincibilityTimer;
    RSDK::int32 speedShoesTimer;
    RSDK::int32 blinkTimer;
    RSDK::int32 scrollDelay;
    RSDK::int32 skidding;
    RSDK::int32 pushing;
    RSDK::int32 underwater;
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
    bool32 onGround;
    RSDK::int32 slopeGravity;
    RSDK::int32 angle;
    RSDK::int32 rotation;
    RSDK::int32 groundVel;
    RSDK::int32 speed;
    RSDK::int32 chargeTimer;
    bool32 up;
    bool32 down;
    bool32 left;
    bool32 right;
    bool32 jumpPress;
    bool32 jumpHold;
    bool32 applyJumpCap;
    RSDK::int32 outerboxLeft;
    RSDK::int32 outerboxTop;
    RSDK::int32 outerboxRight;
    RSDK::int32 outerboxBottom;
    RSDK::int32 innerboxLeft;
    RSDK::int32 innerboxTop;
    RSDK::int32 innerboxRight;
    RSDK::int32 innerboxBottom;
    RSDK::int32 depthLow;
    RSDK::int32 depthHigh;
    RSDK::int32 debugMode;
    RSDK::int32 debugItem;
    RSDK::int32 debugObject;
};

extern ObjectPlayer *Player;

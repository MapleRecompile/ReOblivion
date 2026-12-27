"""Verify NiStream type registration and dispatch for reviewed NIF blocks."""
from tools.analyze.pe import BASE, require
from tools.analyze.evidence import RDATA, TEXT, inside, word
from tools.analyze.renderer import verify_ni_type, verify_destructor, deleting_destructor


# Registration, factory, allocation size, constructor call, vptr store, RTTI
# initializer, and slots selected by the stream loader. Several registrations
# alias NiNode. Match the string pointer in its CRT initializer as well.
TYPES={
    'NiAdditionalGeometryData':(0x38b86f,0x3459b0,44,0x3459e1,0x3455f0,0x345610,0x5cc2d0,
        (0xb7670,0xb7660,0x3461f0,0x28f0d0,0x65800)),
    'NiPSysColliderManager':(0x32185c,0x3ade80,0x1c,0x3ade93,0x3a6c10,0x3ade98,0x5d67d0,
        (0x3adc10,0x3add50,0x3add30,0x3adeb0,0x65800)),
    'NiPSysPlanarCollider':(0x321a1b,0x3a9d60,0x100,0x3a9dc8,0x3a9bb0,0x3a9c22,0x5d4250,
        (0x3a8760,0x3a9c80,0x3a9de0,0x3a9820,0x65800)),
    'NiMeshPSysData':(0x3217c3,0x3b0d90,0x84,0x3b0da9,0x3acf80,0x3b0dae,0x5d7450,
        (0x3b0f30,0x3b0b90,0x3b1230,0x3b0df0,0x65800)),
    'NiPSysMeshUpdateModifier':(0x3219fa,0x363160,0x28,0x363176,0x3a6c10,0x36317b,0x5cd120,
        (0x363330,0x362f70,0x362b00,0x3631b0,0x3632b0)),
    'NiPSysResetOnLoopCtlr':(0x321a48,0x3a8980,0x40,0x3a8993,0x3250b0,0x3a8998,0x5d3da0,
        (0x3a7870,0x3a8970,0x3a89c0,0x32a250,0x65800)),
    'BSPSysArrayEmitter':(0x30617b,0x3a0190,0x68,0x3a01c1,0x39ffa0,0x39ffc2,0x5d3340,
        (0x3a0270,0x3a0000,0x39fbd0,0x3621b0,0x3a0620)),
    'NiPSysBombModifier':(0x32182f,0x3aea00,0x38,0x3aea16,0x3a6c10,0x3aea1e,0x5d6af0,
        (0x3af520,0x3ae9f0,0x3aefe0,0x411480,0x65800)),
    'NiCamera':(0x38b908,0x308060,0x280,0x308094,0x307ee0,0x307f13,0x5ca7d0,
        (0x307c60,0x306b20,0x3080c0,0x307da0,0x2f2260)),
    'NiMeshParticleSystem':(0x3217ad,0x364130,0x380,0x364146,0x330470,0x36414b,0x5cd440,
        (0x3641c0,0x3640b0,0x363c70,0x363d10,0x342070)),
    'NiAmbientLight':(0x38b89c,0x3e7580,0x300,0x3e75b6,0x338300,0x3e75bb,0x5d9320,
        (0x3e3f70,0x3e7570,0x3e75e0,0x3e75f0,0x2f2260)),
    'NiWireframeProperty':(0x38bc74,0x2fc670,0x180,0x2fc6a8,0x2f1dd0,0x2fc6ad,0x5ca310,
        (0x3e4210,0x5360,0x3dd920,0x2fffb0,0x2f2260)),
    'NiBooleanExtraData':(0x38b8ea,0x3e7300,0x10,0x3e7335,0x33f560,0x3e733a,0x5d9300,
        (0x3e73a0,0x3e72f0,0x3e7450,0x3e7370,0x65800)),
    'NiIntegerExtraData':(0x38b9b0,0x3a2300,0x10,0x3a2335,0x33f560,0x3a233a,0x5d3400,
        (0x318960,0x3188d0,0x3a2410,0x3e7370,0x65800)),
    'NiDitherProperty':(0x38b965,0x3e6ae0,0x180,0x3e6b18,0x2f1dd0,0x3e6b1d,0x5d92b0,
        (0x3e4210,0x3e6a40,0x3dd920,0x2fffb0,0x2f2260)),
    'bhkNiTriStripsShape':(0x2f5fdb,0x397390,0x14,0x3973c5,0x32acc0,0x3973f0,0x5d2fd0,
        (0x397670,0x397320,0x398580,0x398c90,0x65800)),
    'bhkMultiSphereShape':(0x2f5fbd,0x3662d0,0x14,0x366305,0x32acc0,0x366330,0x5cd7c0,
        (0x157b30,0x157b20,0x366440,0x334790,0x65800)),
    'bhkHingeConstraint':(0x2f6086,0x393ad0,0x10,0x393b05,0x32acc0,0x393b1d,0x5d2ef0,
        (0x393c20,0x3939b0,0x332d40,0x332760,0x65800)),
    'bhkStiffSpringConstraint':(0x2f60d1,0x391b10,0x10,0x391b45,0x32acc0,0x391b5d,0x5d2e70,
        (0x391c60,0x391960,0x332d40,0x332760,0x65800)),
    'NiPSysEmitterSpeedCtlr':(0x321934,0x3ab4f0,0x48,0x3ab503,0x412150,0x3ab508,0x5d5510,
        (0x3b0910,0x3ab4d0,0x3b0a70,0x3b0a80,0x3b4ba0)),
    'NiPSysEmitterInitialRadiusCtlr':(0x3218f5,0x3ab8d0,0x48,0x3ab8e3,0x412150,0x3ab8e8,0x5d5b50,
        (0x3b0910,0x3ab8a0,0x3b0a70,0x3b0a80,0x3b4ba0)),
    'NiPSysEmitterLifeSpanCtlr':(0x321904,0x3ab7d0,0x48,0x3ab7e3,0x412150,0x3ab7e8,0x5d59c0,
        (0x3b0910,0x3ab7a0,0x3b0a70,0x3b0a80,0x3b4ba0)),
    'NiPSysEmitterDeclinationCtlr':(0x3218d7,0x3abab0,0x48,0x3abac3,0x412150,0x3abac8,0x5d5e70,
        (0x3b0910,0x3aba90,0x3b0a70,0x3b0a80,0x3b4ba0)),
    'bhkTransformShape':(0x2f6047,0x333e50,0x14,0x333e85,0x32acc0,0x333ea4,0x5cbda0,
        (0x157be0,0x157bc0,0x334050,0x334090,0x65800)),
    'BSFurnitureMarker':(0x306169,0x343ff0,0x1c,0x344023,0x343f60,0x343f84,0x5cc290,
        (0x343fd0,0x343da0,0x344100,0x3e7370,0x65800)),
    'bhkBlendController':(0x2f61a9,0x352400,0x64,0x352431,0x3522d0,0x3522f4,0x5cc470,
        (0x352700,0x352340,0x353200,0x32a250,0x65800)),
    'bhkBlendCollisionObject':(0x2f619a,0x3108b0,0x28,0x3108e4,0x319080,0x3108e9,0x5ca8b0,
        (0x310740,0x310620,0x310e20,0x310860,0x65800)),
    'bhkSphereShape':(0x2f601a,0x356c60,0x14,0x356c91,0x356bb0,0x356be4,0x5cc530,
        (0x126f70,0x126f60,0x356460,0x334790,0x65800)),
    'bhkConvexTransformShape':(0x2f5f90,0x39a300,0x14,0x39a331,0x39a240,0x39a274,0x5d3050,
        (0x39a760,0x39a290,0x39a580,0x39a5c0,0x65800)),
    'NiAlphaController':(0x2f053d,0x343a80,0x40,0x343ab3,0x3bbc50,0x343ab8,0x5cc270,
        (0x3439e0,0x3439d0,0x374930,0x343910,0x65800)),
    'NiSpecularProperty':(0x38bb60,0x3e42c0,0x180,0x3e42f8,0x2f1dd0,0x3e42fd,0x5d9190,
        (0x3e4210,0x3e4200,0x3dd920,0x2fffb0,0x2f2260)),
    'NiMaterialColorController':(0x2f07ba,0x37ed90,0x44,0x37edc5,0x3de1a0,0x37edca,0x5cfcf0,
        (0x37ecf0,0x37ec70,0x37ec80,0x37eba0,0x65800)),
    'NiPoint3Interpolator':(0x2f0805,0x37abe0,0x20,0x37ac15,0x3dbc10,0x37ac1a,0x5cf6f0,
        (0x37ad90,0x37a6d0,0x37ac70,0x35e970,0x65800)),
    'NiBlendPoint3Interpolator':(0x2f058f,0x38a860,0x40,0x38a895,0x325b10,0x38a89a,0x5d2870,
        (0x35e9c0,0x38a840,0x38ac70,0x35e970,0x65800)),
    'bhkLimitedHingeConstraint':(0x2f60a4,0x35a3d0,0x10,0x35a405,0x32acc0,0x35a41d,0x5cc610,
        (0x12e990,0x12e970,0x332d40,0x332760,0x65800)),
    'bhkRagdollConstraint':(0x2f60c2,0x391ef0,0x10,0x391f25,0x32acc0,0x391f3d,0x5d2e90,
        (0x392040,0x391e10,0x332d40,0x332760,0x65800)),
    'bhkMalleableConstraint':(0x2f6101,0x390490,0x10,0x3904c5,0x32acc0,0x3904dd,0x5d2e10,
        (0x3906b0,0x3902b0,0x3905e0,0x390860,0x65800)),
    'hkPackedNiTriStripsData':(0x2f5ffc,0x395b10,0x20,0x395b43,0x2f10b0,0x395b48,0x5d2f90,
        (0x395ab0,0x395aa0,0x396110,0x65800,0x65800)),
    'bhkPackedNiTriStripsShape':(0x2f5fed,0x396330,0x14,0x396365,0x32acc0,0x396390,0x5d2fb0,
        (0x396780,0x396260,0x396980,0x396850,0x65800)),
    'bhkMoppBvTreeShape':(0x2f6038,0x394800,0x14,0x394835,0x32acc0,0x394860,0x5d2f30,
        (0x394c00,0x394790,0x394a50,0x394ad0,0x65800)),
    'NiGeomMorpherController':(0x2f073f,0x32f540,0x5c,0x32f574,0x32a1f0,0x32f579,0x5cbab0,
        (0x32f730,0x32f2e0,0x32ee10,0x32f5e0,0x65800)),
    'NiMorphData':(0x2f07c9,0x37e000,0x18,0x37e034,0x2f10b0,0x37e045,0x5cfb70,
        (0x37e730,0x37dff0,0x37e330,0x28f0d0,0x65800)),
    'BSBound':(0x30612d,0x351d80,0x24,0x351db3,0x351c10,0x351c1d,0x5cc450,
        (0x14b810,0x351c60,0x351c70,0x3e7370,0x65800)),
    'NiBSBoneLODController':(0x30611e,0x36f9b0,0x54,0x36f9e1,0x36f810,0x36f832,0x5cda90,
        (0x370110,0x36f870,0x36fed0,0x36fa10,0x36fa80)),
    'bhkBoxShape':(0x2f5f6d,0x366c10,0x14,0x366c41,0x366b60,0x366b94,0x5cd7e0,
        (0x158580,0x158560,0x35e240,0x334790,0x65800)),
    'bhkRigidBodyT':(0x2f61c7,0x36ee60,0x50,0x36eea6,0x3361f0,0x36eeaf,0x5cda50,
        (0x36e880,0x36e610,0x336540,0x337080,0x65800)),
    'bhkPrismaticConstraint':(0x2f60b3,0x392d10,0x10,0x392d45,0x32acc0,0x392d5d,0x5d2eb0,
        (0x392eb0,0x392c30,0x332d40,0x332760,0x65800)),
    'bhkCapsuleShape':(0x2f6056,0x35e000,0x14,0x35e031,0x35dee0,0x35df14,0x5cc630,
        (0x157cb0,0x157c90,0x35e240,0x334790,0x65800)),
    'bhkListShape':(0x2f6068,0x333280,0x14,0x3332b5,0x32acc0,0x3332e0,0x5cbd80,
        (0x31a4d0,0x31a4b0,0x3333f0,0x3338d0,0x65800)),
    'bhkRigidBody':(0x2f61b8,0x336280,0x1c,0x3362b1,0x3361f0,0x336236,0x5cbde0,
        (0x128340,0x128320,0x336540,0x337080,0x65800)),
    'bhkCollisionObject':(0x2f616d,0x32d440,0x14,0x32d473,0x319080,0x32d478,0x5cb8f0,
        (0x158000,0x127c10,0x32d3f0,0x32d400,0x65800)),
    'NiBSplineCompFloatInterpolator':(0x2f063a,0x3863a0,0x2c,0x3863da,0x3856a0,0x3863df,0x5d1970,
        (0x384e20,0x386230,0x386410,0x385aa0,0x65800)),
    'NiBSplineCompTransformInterpolator':(0x2f0658,0x385de0,0x60,0x385e24,0x385b00,0x385b23,0x5d1670,
        (0x384e20,0x385a90,0x385e50,0x385aa0,0x65800)),
    'NiBSplineData':(0x2f060a,0x387280,0x18,0x3872b4,0x2f10b0,0x3872c6,0x5d1df0,
        (0x387330,0x387240,0x387690,0x28f0d0,0x65800)),
    'NiBSplineBasisData':(0x2f05fb,0x3879c0,0x28,0x3879f5,0x2f10b0,0x3879fa,0x5d1f70,
        (0x387a70,0x387910,0x387a90,0x28f0d0,0x65800)),
    'NiSkinInstance':(0x38bb12,0x367ee0,0x2c,0x367f14,0x2f10b0,0x367f19,0x5cd820,
        (0x1609e0,0x1609d0,0x367c70,0x367f70,0x368050)),
    'NiSkinData':(0x38bb03,0x36ad80,0x48,0x36adb5,0x2f10b0,0x36adba,0x5cd860,
        (0x36ae40,0x36acf0,0x36af80,0x36ae00,0x65800)),
    'NiSkinPartition':(0x38bb21,0x368860,0x10,0x368895,0x2f10b0,0x36889a,0x5cd840,
        (0x368d90,0x368770,0x369bb0,0x28f0d0,0x65800)),
    'NiBlendBoolInterpolator':(0x2f0562,0x38b3c0,0x34,0x38b3f3,0x325b10,0x38b3f8,0x5d2b70,
        (0x35e9c0,0x38b3a0,0x38b700,0x35e970,0x65800)),
    'NiPathInterpolator':(0x2f07f6,0x37c850,0x5c,0x37c885,0x37c400,0x37c42e,0x5cf870,
        (0x37bd30,0x37b1c0,0x37c170,0x37c240,0x65800)),
    'NiPosData':(0x2f0814,0x37a260,0x18,0x37a294,0x2f10b0,0x37a2a5,0x5cf570,
        (0x373cc0,0x373cb0,0x37a4d0,0x28f0d0,0x65800)),
    'NiPSysGravityStrengthCtlr':(0x32198e,0x3aaa60,0x48,0x3aaa73,0x412150,0x3aaa78,0x5d4d40,
        (0x3b0910,0x3aaa40,0x3b0a70,0x3b0a80,0x3b4ba0)),
    'NiPSysSphereEmitter':(0x321a75,0x362250,0x58,0x362263,0x3dbe00,0x362268,0x5ccde0,
        (0x3af520,0x3621f0,0x362280,0x3621b0,0x65800)),
    'bhkConvexVerticesShape':(0x2f5f9f,0x3998f0,0x14,0x399921,0x399830,0x399864,0x5d3030,
        (0x399a50,0x399880,0x399a00,0x334790,0x65800)),
    'bhkSimpleShapePhantom':(0x2f61d9,0x356930,0x14,0x356961,0x3568e0,0x356917,0x5cc510,
        (0x126e90,0x126e70,0x32e320,0x32dd90,0x65800)),
    'bhkSPCollisionObject':(0x2f618b,0x366040,0x14,0x366073,0x319080,0x366078,0x5cd7a0,
        (0x158000,0x157a90,0x365ff0,0x366000,0x65800)),
    'NiPSysCylinderEmitter':(0x32187a,0x361ef0,0x5c,0x361f03,0x3dbe00,0x361f08,0x5ccc50,
        (0x3af520,0x361e80,0x361f30,0x3621b0,0x65800)),
    'NiBillboardNode':(0x38b8c9,0x341300,0x300,0x34133a,0x302600,0x34133f,0x5cc070,
        (0x3e7100,0xb1290,0x341380,0x3e6cf0,0x2f2260)),
    'NiTriShape':(0x38bbea,0x32bff0,0x280,0x32c026,0x341530,0x32c02b,0x5cb880,
        (0x5349f0,0x32bf90,0x32c050,0x32c060,0x342070)),
    'NiTriShapeData':(0x38bbf9,0x33d980,0x58,0x33d9b4,0x365e50,0x33d9ca,0x5cbe50,
        (0x33da40,0x33d7f0,0x33da60,0x3ad480,0x65800)),
    'BSParentVelocityModifier':(0x30615a,0x3a0770,0x3c,0x3a07a1,0x3a0640,0x3a0648,0x5d3380,
        (0x3a0800,0x3a06a0,0x3a0a60,0x363720,0x65800)),
    'NiVisController':(0x2f08ec,0x374b60,0x40,0x374b93,0x3ddbb0,0x374b98,0x5ce370,
        (0x3439e0,0x374ad0,0x374930,0x374a10,0x65800)),
    'NiPSysMeshEmitter':(0x3219eb,0x360ee0,0x84,0x360ef3,0x3601e0,0x3601ea,0x5ccac0,
        (0x361030,0x360280,0x360f00,0x361ce0,0x65800)),
    'NiStencilProperty':(0x38bb7e,0x330ad0,0x180,0x330b08,0x2f1dd0,0x330b0d,0x5cbc60,
        (0x7b350,0x7b340,0x330c60,0x2fffb0,0x2f2260)),
    'NiTextureTransformController':(0x2f088f,0x377740,0x58,0x377777,0x3775b0,0x3775ea,0x5ce970,
        (0x3776a0,0x377440,0x377480,0x377350,0x65800)),
    'NiPSysRotationModifier':(0x321a57,0x363700,0x38,0x363710,0x363430,0x363446,0x5cd2b0,
        (0x3af520,0x363420,0x363850,0x363720,0x363780)),
    'NiZBufferProperty':(0x38bc83,0x2fc960,0x180,0x2fc996,0x2f1dd0,0x2fc99b,0x5ca340,
        (0x3e4210,0x5390,0x2fcab0,0x2fffb0,0x2f2260)),
    'NiParticleSystem':(0x3217d2,0x330570,0x300,0x330583,0x330470,0x33047a,0x5cbc40,
        (0x330430,0x330420,0x330180,0x3301d0,0x342070)),
    'NiPSysEmitterCtlr':(0x3218b9,0x365200,0x64,0x365216,0x3b4a40,0x36521b,0x5cd760,
        (0x365440,0x364ee0,0x364d20,0x365250,0x3b4ba0)),
    'NiPSysUpdateCtlr':(0x321aa5,0x3a7830,0x3c,0x3a7843,0x3250b0,0x3a7848,0x5d38f0,
        (0x3a7870,0x3a7820,0x3a89c0,0x32a250,0x65800)),
    'NiBoolInterpolator':(0x2f05dd,0x388360,0x18,0x388395,0x3dbc10,0x38839a,0x5d2270,
        (0x388470,0x387fb0,0x388520,0x35e970,0x65800)),
    'NiBoolData':(0x2f05ce,0x3886f0,0x18,0x388724,0x2f10b0,0x388735,0x5d23f0,
        (0x364bb0,0x364ba0,0x3889d0,0x28f0d0,0x65800)),
    'NiPSysData':(0x321889,0x3ad440,0x68,0x3ad456,0x3dc660,0x3ad46a,0x5d64b0,
        (0x3ad550,0x3acfe0,0x3ad5f0,0x3ad480,0x65800)),
    'NiPSysAgeDeathModifier':(0x32181d,0x3af450,0x20,0x3af463,0x3a6c10,0x3af468,0x5d6c80,
        (0x3af520,0x3af340,0x3af5f0,0x3af490,0x65800)),
    'NiPSysBoxEmitter':(0x32184d,0x362530,0x60,0x362543,0x3dbe00,0x362548,0x5ccf70,
        (0x3af520,0x3624c0,0x362570,0x3621b0,0x65800)),
    'NiPSysSpawnModifier':(0x321a66,0x370a40,0x34,0x370a56,0x3a6c10,0x370a79,0x5cdc40,
        (0x3af520,0x370a30,0x371400,0x363720,0x65800)),
    'NiPSysGrowFadeModifier':(0x3219a0,0x3aa6a0,0x28,0x3aa6b6,0x3a6c10,0x3aa6ca,0x5d4bb0,
        (0x3af520,0x3aa5b0,0x3aa7b0,0x363720,0x65800)),
    'NiPSysColorModifier':(0x32186b,0x3adb20,0x24,0x3adb33,0x3a6c10,0x3adb38,0x5d6640,
        (0x3adc10,0x3ada10,0x3add30,0x3adc40,0x65800)),
    'NiColorData':(0x2f0694,0x384720,0x18,0x384754,0x2f10b0,0x384763,0x5d1070,
        (0x384810,0x384660,0x3849a0,0x28f0d0,0x65800)),
    'NiPSysGravityModifier':(0x321970,0x36b480,0x3c,0x36b490,0x36b430,0x36b43d,0x5cd9f0,
        (0x3af520,0x36b420,0x36bf70,0x411480,0x65800)),
    'NiPSysPositionModifier':(0x321a2a,0x3a9180,0x18,0x3a9193,0x3a6c10,0x3a9198,0x5d40c0,
        (0x3af520,0x3a90f0,0x3a91b0,0x363720,0x65800)),
    'NiPSysBoundUpdateModifier':(0x32183e,0x3ae1e0,0x20,0x3ae1f3,0x3a6c10,0x3ae1f8,0x5d6960,
        (0x3ae250,0x3ae1d0,0x3ae8a0,0x363720,0x65800)),
    'NiPSysModifierActiveCtlr':(0x321a09,0x3aa090,0x48,0x3aa0a3,0x411f00,0x3aa0a8,0x5d43e0,
        (0x3b0910,0x3aa050,0x3b0a70,0x3aa0c0,0x3b4ba0)),
    'NiBoolTimelineInterpolator':(0x2f05ec,0x387e80,0x20,0x387eb7,0x387f70,0x387ebc,0x5d20f0,
        (0x387dd0,0x387c10,0x387b60,0x385aa0,0x65800)),
    'NiPSysDragModifier':(0x3218aa,0x3ac1d0,0x34,0x3ac1e0,0x3ac180,0x3ac188,0x5d6190,
        (0x3af520,0x3ac170,0x3ac570,0x411480,0x65800)),
    'NiTransformController':(0x2f08a1,0x2ffad0,0x40,0x2ffb03,0x3276f0,0x2ffb08,0x5ca580,
        (0x3439e0,0x2ffa30,0x2ff1e0,0x2ff950,0x65800)),
    'NiBlendTransformInterpolator':(0x2f05ad,0x323cb0,0x30,0x323ce3,0x325b10,0x323ce8,0x5cafa0,
        (0x329b50,0x323c70,0x323d00,0x35e970,0x65800)),
    'NiFloatInterpolator':(0x2f070f,0x35f230,0x18,0x35f265,0x3dbc10,0x35f26a,0x5cc930,
        (0x35f310,0x35ee30,0x35f430,0x35e970,0x65800)),
    'NiFloatData':(0x2f06f1,0x3835c0,0x18,0x3835f4,0x2f10b0,0x383605,0x5d0bf0,
        (0x33df60,0x33df50,0x383830,0x28f0d0,0x65800)),
    'NiFlipController':(0x2f06e2,0x33e800,0x5c,0x33e831,0x33e710,0x33e740,0x5cbfd0,
        (0x33e770,0x33e280,0x33e390,0x33e5d0,0x65800)),
    'NiBlendFloatInterpolator':(0x2f0580,0x35e910,0x34,0x35e943,0x325b10,0x35e948,0x5cc7b0,
        (0x35e9c0,0x35e8f0,0x35ec90,0x35e970,0x65800)),
    'NiDirectionalLight':(0x38b956,0x3313a0,0x380,0x3313d4,0x331300,0x33133d,0x5cbc90,
        (0x3e3f70,0x331350,0x3e75e0,0x3e75f0,0x2f2260)),
    'NiControllerManager':(0x2f06c4,0x304c70,0x80,0x304ca4,0x304610,0x304636,0x5ca790,
        (0x304330,0x303e70,0x304290,0x304cd0,0x303150)),
    'NiMultiTargetTransformController':(0x2f07d8,0x329c90,0x48,0x329cc4,0x32a1f0,0x329cd4,0x5cb600,
        (0x311940,0x311930,0x329d80,0x3276e0,0x65800)),
    'NiControllerSequence':(0x2f06d3,0x313020,0x68,0x313051,0x311e40,0x311e59,0x5caa30,
        (0x316810,0x311ef0,0x314590,0x3132a0,0x316480)),
    'NiTransformInterpolator':(0x2f08bf,0x376ac0,0x38,0x376af3,0x375f70,0x375f78,0x5ce7f0,
        (0x376c40,0x376000,0x376b20,0x35e970,0x65800)),
    'NiTransformData':(0x2f08b0,0x381ca0,0x2c,0x381cd4,0x2f10b0,0x381d00,0x5d05f0,
        (0x3821f0,0x381b30,0x382210,0x28f0d0,0x65800)),
    'NiStringPalette':(0x2f0871,0x377e80,0x14,0x377eb4,0x2f10b0,0x377ec3,0x5cec70,
        (0x311b60,0x3117d0,0x377fd0,0x28f0d0,0x65800)),
    'NiTextKeyExtraData':(0x2f0880,0x377870,0x14,0x3778a5,0x33f560,0x3778aa,0x5ceaf0,
        (0x377a60,0x377860,0x377b70,0x3e7370,0x65800)),
    'NiDefaultAVObjectPalette':(0x38b944,0x3293c0,0x20,0x3293f3,0x304480,0x3044a5,0x5cb480,
        (0x304590,0x304520,0x329040,0x3e51d0,0x65800)),
    'BSXFlags':(0x30613c,0x318a40,0x10,0x318a73,0x318980,0x3189ad,0x5caa60,
                (0x318960,0x3189d0,0x3188f0,0x318900,0x65800)),
    'NiNode':(0x38ba0d,0x3028c0,0x280,0x3028f6,0x302600,0x302636,0x5ca5f0,
              (0x302a90,0x1581d0,0x300700,0x3023d0,0x2f2260)),
    'NiTriStrips':(0x38bc17,0x3315b0,0x280,0x3315e6,0x341530,0x3315eb,0x5cbcb0,
                   (0x5349f0,0x331580,0x32c050,0x32c060,0x342070)),
    'NiMaterialProperty':(0x38b9fe,0x2fff50,0x180,0x2fff84,0x2ffd60,0x2ffd6b,0x5ca5a0,
                          (0x2fffd0,0x2ffe40,0x3001f0,0x2fffb0,0x2f2260)),
    'NiTriStripsData':(0x38bc26,0x331920,0x50,0x331954,0x365e50,0x331964,0x5cbcd0,
                       (0x331c00,0x331830,0x331c20,0x3ad480,0x65800)),
    'NiStringExtraData':(0x38bb8d,0x329f70,0x10,0x329fa5,0x33f560,0x329faa,0x5cb620,
                         (0x32a090,0x329ee0,0x329fe0,0x3e7370,0x65800)),
    'NiBinaryExtraData':(0x38b8db,0x347520,0x14,0x347555,0x33f560,0x34755a,0x5cc310,
                         (0xb7710,0xb7700,0x347660,0x3e7370,0x65800)),
    'NiVertexColorProperty':(0x38bc56,0x2fc220,0x180,0x2fc256,0x2f1dd0,0x2fc25b,0x5ca2e0,
                             (0x3e4210,0x5330,0x2fc370,0x2fffb0,0x2f2260)),
    'NiAlphaProperty':(0x38b88d,0x32cf20,0x180,0x32cf58,0x2f1dd0,0x32cf5d,0x5cb8c0,
                       (0x3e4210,0x785e0,0x32d090,0x2fffb0,0x2f2260)),
    'NiTexturingProperty':(0x38bbdb,0x2fa730,0x180,0x2fa764,0x2fa150,0x2fa176,0x5ca2b0,
                           (0x2fa2b0,0x2f9a60,0x2fa790,0x2f9be0,0x2f2260)),
    'NiSourceTexture':(0x38bb42,0x2f3b40,0x200,0x2f3b74,0x2f3680,0x2f36d0,0x5ca230,
                       (0x2f3d70,0x2f3700,0x2f3e50,0x2f3ba0,0x2f3620)),
}


# Explicit reviewed bounds only. More code pointers can follow a table.
STREAM_TABLES={
    'NiCamera':(0xa3b528,33,0x2edbe6ff,
        '3b99f0192f6aa85d7dc27f1da8b7e83f06eea34453a7af5e9173fa81bbe24fe6'),
    'NiAmbientLight':(0xa4d3e8,34,0x7e7ac0,
        '5a2844e0678b9511cb2d27faa15e7340585b8d312f51f675a6b2a57bf245280e'),
    'NiWireframeProperty':(0x9eb7e4,21,0xa66df0,
        'f867ba4af011306b46fa1534798e9e72db6df0e8b212d77adaa732bcb71f2d82'),
    'NiDitherProperty':(0xa4d278,21,0x44625f6d,
        '190d166b8aa93825c9107a69e7a44a9231de0db3a3bb3ffd2f7a45e7511b2851'),
    'NiBooleanExtraData':(0xa4d388,21,0x56625f6d,
        '42872c451bb279c2b5ff79c730543d026d5918735e190f8ab914da090633b505'),
    'NiIntegerExtraData':(0xa3ccc8,21,0,
        '00020a050333ef46a9329dee1f4abeebec1d68f735e96edb7e0798bd15be3005'),
    'BSFurnitureMarker':(0xa3f7b0,21,0x61654820,
        'bc954938d61fcd4ca76b873bb1e7d1bfc101a463eec65aba09aebb7138d9e6de'),
    'bhkBlendController':(0xa40830,29,0x2579654b,
        'bb9915d89cf1a597f77277b407e75fcf40b5f1a623d31e0f4529472af203bbc4'),
    'bhkBlendCollisionObject':(0xa3c680,32,0x505c3a43,
        '0458f93bf0126d08275da2e46dfb09bdaa9bc26ffeaf282401c47d1b81325e33'),
    'NiAlphaController':(0xa3f6f8,43,0x4e5246,
        '58fdd6d2c429128c3af49d865d14f0300cdb09340216a9c4e4ee22b19721ee07'),
    'NiSpecularProperty':(0xa4ce98,21,0x53625f6d,
        '2dbf9bb9bbeb924855fa3239b912d017ee55fd7ff663ff1cf1508df1df3860f7'),
    'NiMaterialColorController':(0xa42bc0,43,0,
        'f80c31f82e6666ad7f9f7007b0f852039ee31ca89d870b166863269018a6f461'),
    'NiPoint3Interpolator':(0xa42908,45,0x70735f6d,
        '912e1c829088a218bffec3cf000c27e858dd3d5a27a2bc1deed88d07caf7f7f9'),
    'NiBlendPoint3Interpolator':(0xa43ef8,42,0x75e9c0,
        '14fed2dc7c55aa05d265917abff94c1612b3ad99ba739cb1fbe998b2529a9cf4'),
    'hkPackedNiTriStripsData':(0xa45538,19,0x796230,
        'a2acacce85be65c997437ab6de16df85f1862c348248c3d68a3379dbc87c23f7'),
    'bhkPackedNiTriStripsShape':(0xa455c8,41,0x74726150,
        'c5aeb400d1ad8862c8ba897b734734f81c845937cf5f846cc2eff4d1859d2c0e'),
    'bhkMoppBvTreeShape':(0xa451a0,39,0x794c90,
        'aaa71923aa9a12da81dd68967208734e6333cab418e5ce8d68ee10832dbd2ad5'),
    'NiGeomMorpherController':(0xa3e478,44,0x961362,
        'd809ae119a5d999ed9e11074f1493334ce8ab69992b275cadb6fdb08f72e7f80'),
    'NiMorphData':(0xa42b10,19,0x2520544d,
        '07cd45b006f5186895e9b0cd5abfc6b7d60fa222525bb532b4c34b15eb3339cc'),
    'NiBSBoneLODController':(0xa41cf8,30,0x69755f6d,
        'f877b68fab9bb94499718058ffbd43f09817dc2054c184e56a2d4e969e3f99af'),
}


def stream_methods(image,name,table):
    import hashlib
    addr,count,after,digest=STREAM_TABLES[name]
    end=table+count*4
    require(BASE+table==addr and inside(RDATA,table,4*count+4) and word(image.data,end)==after and
            hashlib.sha256(image.data[table:end]).hexdigest()==digest,'bad stream table '+name)
    slots=[word(image.data,i)-BASE for i in range(table,end,4)]
    require(all(inside(TEXT,r) and r%16==0 for r in slots),'bad stream method '+name)
    # Some leaf types delegate straight to the base destructor, without
    # restoring a leaf vptr. Verify the actual branch behind slot zero.
    tails={'NiAlphaController':(0x2ffa40,0x6ff600),
           'NiAmbientLight':(0x3e7630,0x7383b0),
           'NiWireframeProperty':(0x43e0,0x6f1e20),
           'NiDitherProperty':(0x43e0,0x6f1e20),
           'NiSpecularProperty':(0x43e0,0x6f1e20),
           'NiBlendPoint3Interpolator':(0x35e9e0,0x726530)}
    if name in tails:
        start,target=tails[name]
        require(deleting_destructor(image,slots[0])==start and
                [(m,o) for _,_,m,o in image.md.disasm_lite(image.data[start:start+5],BASE+start)]
                ==[('jmp',hex(target))],'bad stream base destructor')
    elif name=='NiPoint3Interpolator':
        start=deleting_destructor(image,slots[0])
        code={a:(m,o) for a,_,m,o in image.md.disasm_lite(image.data[start:start+103],BASE+start)}
        require(start==0x37adb0 and code.get(0x77ade1)==('call','dword ptr [0x9eb07c]') and
                code.get(0x77adf5)==('call','dword ptr [edx]') and
                code.get(0x77ae01)==('call','0x7dbc40') and code.get(0x77ae16)==('ret',''),
                'bad point interpolator release')
    else:
        verify_destructor(image,slots[0],addr)
    # Adjacent tables belong to native Havok objects, not the stream wrappers.
    # Both dispatch GetAabb through slot 3. The tree delegates to its child.
    if name in ('bhkMoppBvTreeShape','hkPackedNiTriStripsData'):
        if name=='bhkMoppBvTreeShape':
            stores=(0x394c39,)
            methods=(0x794c90,0x806320,0x806050,0x805cf0,0x7d6e40,0x805d60,0x805de0,
                     0x805b90,0x805c00,0x805c80)
            fence=0x505c3a43
            tail=list(image.md.disasm_lite(image.data[0x417cd0:0x417cd8],0x817cd0))
            require([(m,o) for _,_,m,o in tail]==[('mov','ecx, dword ptr [ecx + 0xc]'),
                    ('mov','eax, dword ptr [ecx]'),('jmp','dword ptr [eax + 0xc]')] and
                    image.data[0x405d1b:0x405d20]==bytes.fromhex('e8 b0 1f 01 00'),
                    'bad MOPP child dispatch')
        else:
            stores=(0x395b84,0x395c7f)
            methods=(0x796230,0x8073a0,0x807960,0x795f00,0x8076d0,0x8073e0,0x8077e0,
                     0x807370,0x818730,0x795d00,0x795d60,0x795ed0)
            fence=0x3eaaaaaa
        require(all(image.data[p:p+6]==b'\xc7\x06'+(BASE+end).to_bytes(4,'little') for p in stores)
                and tuple(word(image.data,end+i*4) for i in range(len(methods)+1))==(*methods,fence),
                'bad native collision table '+name)
        slots.extend(m-BASE for m in methods)
    return slots


def stream_receiver(name):
    return {'NiTexturingProperty':'edi','bhkRigidBodyT':'ebx',
            'NiPSysPlanarCollider':'ebx'}.get(name,'esi')


def stream_types(image,row,ins):
    lookup=int(row['sourceRva'],16)
    call=int(row['callRva'],16)
    require(ins(0x30da6a)==ins(lookup-20)==('mov','ecx, dword ptr [0xb48580]') and
            ins(0x30da70)==('call','0x6e3b90') and ins(lookup)==('call','0x6e0f60') and
            ins(lookup+19)==('add','edi, 4') and ins(call-8)==('movzx','eax, word ptr [esp + 0x34]') and
            ins(call)==('call','dword ptr [ebp + eax*4]'),'NiStream type dispatch')
    require(all(ins(site)==('call',f'dword ptr [eax + {slot*4:#x}]')
                for site,slot in [(0x30f9bf,7),(0x30fa27,8),(0x30fa8f,15)]),'NiStream method slots')
    require(row['types'] and len(row['types'])==len(set(row['types'])) and
            set(row['types'])<=TYPES.keys(),'unknown or duplicate stream class')
    entries=[]
    for name in row['types']:
        site,factory,size,ctor,target,store,init,methods=TYPES[name]
        label=word(image.data,init+6)
        registration=site+10
        if name=='NiMeshParticleSystem':
            require(ins(registration)==('mov','byte ptr [0xb488d0], 1'),'bad mesh system flag')
            registration+=7
        if name=='NiAlphaController':
            require(ins(registration)==('mov','byte ptr [0xae7abc], 1'),'bad alpha registration flag')
            registration+=7
        if name=='bhkBoxShape':
            require(ins(registration)==('mov','dword ptr [0xb48084], eax'),'bad box registration store')
            registration+=5
        require(ins(site)==('push',hex(BASE+factory)) and ins(site+5)==('push',hex(label)) and
                ins(registration)==('call','0x70da60'),'unverified NiStream registration')
        verify_ni_type(image,name,ins,init,methods[1])
        def decode(start,end):
            require(inside(TEXT,start,end-start),'bad factory extent')
            return {a-BASE:(m,x) for a,_,m,x in image.md.disasm_lite(image.data[start:end],BASE+start)}
        body=decode(factory,max(ctor+5,store+6))
        ops=list(body.values())
        if name=='bhkRigidBodyT':
            require([body.get(r) for r in (0x36ee77,0x36ee79,0x36ee7b,0x36ee80,0x36ee85,0x36ee87,
                    0x36ee89,0x36ee8c,0x36ee8e,0x36ee90,0x36ee93,0x36ee95,0x36ee9c)]==[
                ('push','1'),('push',hex(size)),('mov','ecx, 0xaae940'),('call','0x401db0'),
                ('mov','ebx, eax'),('mov','cl, bl'),('and','cl, 0xf'),('mov','al, 0x10'),
                ('sub','al, cl'),('movzx','edx, al'),('add','ebx, edx'),
                ('mov','byte ptr [ebx - 1], al'),('mov','ecx, ebx')],'bad rigid body alignment')
        else:
            require(('call','0x401ea0') in ops,'missing NiStream allocator')
            alloc=ops.index(('call','0x401ea0'))
            require(alloc>0 and ops[alloc-1]==('push',hex(size)),'bad NiStream allocation size')
        if name in ('NiParticleSystem','NiPSysGravityModifier','NiPSysDragModifier',
                     'NiPSysRotationModifier','NiPSysMeshEmitter'):
            require(ops[1:]==[('call','0x401ea0'),('add','esp, 4'),('test','eax, eax'),
                              ('je',hex(BASE+ctor+5)),('mov','ecx, eax'),('jmp',hex(BASE+target))] and
                    image.data[ctor+5:ctor+8]==b'\x33\xc0\xc3','bad NiStream tail constructor')
        else:
            if name=='NiPSysPlanarCollider':
                require(ops[:5]==[('push','0x100'),('call','0x401ea0'),('add','esp, 4'),
                        ('test','eax, eax'),('je','0x7a9dce')] and
                        [o for m,o in ops if m=='push'][1:]==['0x3f800000']*2+['0']*4+['0x3f800000'] and
                        body.get(ctor-2)==('mov','ecx, eax') and
                        decode(target,store+6).get(target+16)==('mov','ebx, ecx'),
                        'bad planar collider defaults or receiver')
            elif name.startswith('NiPSys') or name in ('NiMeshPSysData','NiMeshParticleSystem'):
                require(ops[:alloc-1] in [[('push','esi')],[('push','ebx'),('push','esi')],
                                         [('push','esi'),('push','edi')]] and
                        ops[alloc+1]==('mov','esi, eax') and
                        body.get(ctor-2)==('mov','ecx, esi') and body.get(ctor-4,('',))[0]=='je',
                        'bad particle constructor receiver')
            else:
                require(ops[0]==('push','-1') and ops[2]==('mov','eax, dword ptr fs:[0]'),
                        'bad NiStream exception setup')
            require(body.get(ctor)==('call',hex(BASE+target)),'bad NiStream constructor')
        table=word(image.data,store+2)-BASE
        install=body.get(store) if store>ctor else decode(target,store+6).get(store)
        receiver=stream_receiver(name)
        require(install==('mov',f'dword ptr [{receiver}], {BASE+table:#x}') and
                table%4==0 and inside(RDATA,table,64) and
                tuple(word(image.data,table+4*k)-BASE for k in (0,1,7,8,15))==methods,
                'bad NiStream object methods')
        if name=='NiAdditionalGeometryData':
            loader=decode(methods[2],0x34635a)
            require([loader.get(r) for r in (0x346261,0x34627d,0x346282,0x346283,
                    0x346285,0x346286,0x3462ba,0x346354)]==[
                ('imul','edx, edx, 0x1c'),('push','0x5327c0'),('push','edi'),
                ('push','0x1c'),('push','eax'),('call','0x401080'),('call','0x745b20'),
                ('call','dword ptr [eax + 0x50]')] and word(image.data,table+80)==0x7455c0,
                'bad additional geometry streams')
            entries.extend([0x1327c0,0x3455c0])
        entries.extend([factory,*methods])
        if name in STREAM_TABLES:
            entries.extend(stream_methods(image,name,table))
    return sorted(set(entries))


def color_array(image,row,ins):
    a=int(row['sourceRva'],16)
    ctor=int(row['ctorVA'],16)-BASE
    require(ins(a-36)==('movzx','ebp, word ptr [esi + 8]') and
            ins(a-32)==('mov','eax, ebp') and ins(a-30)==('shl','eax, 4') and
            ins(a-27)==('push','eax') and ins(a-26)==('call','0x401ea0') and
            ins(a-21)==('mov','ebx, eax') and ins(a-2)==('je','0x748d61') and
            ins(a)==('push',hex(BASE+ctor)) and ins(a+5)==('push','ebp') and
            ins(a+6)==('push','0x10') and ins(a+8)==('push','ebx') and
            ins(a+9)==('call','0x401080'),'bad color array allocation')
    require(ins(0x1088)==('mov','ebx, dword ptr [esp + 0x14]') and
            ins(0x108d)==('mov','ebp, dword ptr [esp + 0x10]') and
            ins(0x1092)==('mov','esi, dword ptr [esp + 0x10]') and
            ins(0x10a0)==('mov','ecx, esi') and ins(0x10a2)==('call','ebx') and
            ins(0x10a4)==('add','esi, ebp') and ins(0x10a7)==('jne','0x4010a0'),
            'bad array constructor dispatch')
    require(inside(TEXT,ctor,14) and [(m,x) for _,_,m,x in image.md.disasm_lite(
            image.data[ctor:ctor+14],BASE+ctor)]==[('xor','eax, eax'),('mov','dword ptr [ecx], eax'),
            ('mov','dword ptr [ecx + 4], eax'),('mov','dword ptr [ecx + 8], eax'),
            ('mov','dword ptr [ecx + 0xc], eax'),('ret','')],'wrong element initializer')
    return [ctor]


def stream_callback(image,row,ins):
    site=int(row['sourceRva'],16)
    call=int(row['callRva'],16)
    entry=int(row['callbackVA'],16)-BASE
    require(ins(site)==('push',hex(BASE+entry)) and ins(site+5)==('call','0x70fc00') and
            ins(0x30fc00)==ins(call+2)==('mov','ecx, dword ptr [0xb48584]') and
            ins(0x30fc06)==('lea','eax, [esp + 4]') and ins(0x30fc0a)==('push','eax') and
            ins(0x30fc0b)==('call','0x6e2480'),'bad stream callback registration')
    require(ins(call-12)==('mov','eax, dword ptr [ecx + 4]') and
            ins(call-9)==('mov','eax, dword ptr [eax + edi*4]') and
            ins(call-6)==('test','eax, eax') and ins(call-4)==('je','0x70fb6c') and
            ins(call-2)==('push','ebp') and ins(call-1)==('push','esi') and
            ins(call)==('call','eax') and ins(call+8)==('add','esp, 8') and
            ins(call+11)==('movzx','edx, word ptr [ecx + 0xa]') and
            ins(call+18)==('jb','0x70fb55'),'bad stream callback iteration')
    require(entry==0x3748c0 and [(m,x) for _,_,m,x in image.md.disasm_lite(
            image.data[entry:entry+17],BASE+entry)]==[('push','edi'),('mov','edi, dword ptr [esp + 8]'),
            ('cmp','dword ptr [edi + 0xd8], 0xa010068'),('jae','0x774901')] and
            image.data[0x374901:0x374903]==b'\x5f\xc3','bad NIF version guard')
    return [entry]


def stream_release(image,row,ins):
    source=int(row['sourceRva'],16)
    call=int(row['callRva'],16)
    t=int(row['tableVA'],16)-BASE
    require(inside(RDATA,t,4) and ins(source-5)==('call','0x6f8250') and
            ins(0x2f8254)==('mov','dword ptr [eax], 0xa3a468') and
            ins(source)==('mov',f'dword ptr [esi], {BASE+t:#x}') and
            ins(call-14)==('mov','ecx, dword ptr [esi + 0x1e8]') and
            ins(call-4)==('mov','eax, dword ptr [ecx]') and ins(call-2)==('push','1') and
            ins(call)==('call','dword ptr [eax]'),'bad stream disposal')
    entry=word(image.data,t)-BASE
    def code(r,n):
        return [(m,x) for _,_,m,x in image.md.disasm_lite(image.data[r:r+n],BASE+r)]
    require(entry==0x31280 and code(entry,30)==[
            ('push','esi'),('mov','esi, ecx'),('call','0x4312a0'),('test','byte ptr [esp + 8], 1'),
            ('je','0x431298'),('push','esi'),('call','0x401ec0'),('add','esp, 4'),
            ('mov','eax, esi'),('pop','esi'),('ret','4')] and
            code(0x312a0,5)==[('jmp','0x6f8270')] and
            code(0x2f8270,7)==[('mov','dword ptr [ecx], 0xa3a468'),('ret','')],
            'bad stream destructor or base table')
    # NiSourceTexture uses the very same +1E8 object to enumerate names.
    require(inside(RDATA,t,12) and word(image.data,t+4)==0x469b30 and
            word(image.data,t+8)==0x4311f0 and
            ins(0x2f3f97)==('mov','ebp, dword ptr [esi + 0x1e8]') and
            ins(0x2f3fa0)==('call','0x6f8280') and ins(0x2f3fa5)==('mov','edx, dword ptr [ebp]') and
            ins(0x2f3faa)==('call','dword ptr [edx + 4]') and
            ins(0x2f3fb0)==('mov','eax, dword ptr [ebp]') and ins(0x2f3fb3)==('push','0x104') and
            ins(0x2f3fbd)==('mov','ecx, ebp') and ins(0x2f3fbf)==('call','dword ptr [eax + 8]') and
            code(0x69b30,8)==[('mov','dword ptr [ecx + 4], 0'),('ret','')] and
            code(0x311f0,7)==[('mov','eax, dword ptr [ecx + 4]'),('test','eax, eax'),('je','0x4311fc')] and
            code(0x31210,9)==[('inc','dword ptr [ecx + 4]'),('mov','al, 1'),('pop','esi'),('ret','8')],
            'bad texture name enumeration')
    return [entry,0x69b30,0x311f0]


def texture_map(image,row,ins):
    site=int(row['sourceRva'],16)
    call=int(row['callRva'],16)
    table=int(row['tableVA'],16)
    t=table-BASE
    require(t%4==0 and inside(RDATA,t,16) and
            ins(site)==('mov',f'dword ptr [eax], {table:#x}') and
            ins(site+6)==('mov','dword ptr [eax + 8], ebx') and
            ins(site+13)==('mov','dword ptr [eax + 0xc], ebx') and
            ins(site+32)==('jmp',hex(BASE+call-9)) and
            ins(call-5)==('mov','edx, dword ptr [eax]') and
            ins(call-3)==('push','edi') and ins(call-2)==('mov','ecx, eax') and
            ins(call)==('call','dword ptr [edx + 4]'),'bad texture map dispatch')
    methods=[word(image.data,t+4*k)-BASE for k in range(4)]
    require(methods==[0x2fafc0,0x2fafe0,0x2fb1b0,0x2fafc0],'bad texture map slots')
    verify_destructor(image,methods[0],table)
    return methods[:3]


def sequence_arrays(image,row,ins):
    # NiControllerSequence owns two parallel arrays. The count is stored
    # immediately before element 0 and recovered again on normal teardown.
    require(int(row['sourceRva'],16)==0x314877 and
            ins(0x562f7f)==ins(0x560ac9)==('call','dword ptr [ebp + 0x14]') and
            ins(0x562f82)==('add','esi, dword ptr [ebp + 0xc]') and
            ins(0x560ac3)==('sub','dword ptr [ebp + 8], esi'),'bad sequence loops')
    for at,put,release,field,ctor,dtor,count in [
            (0x314877,0x314899,0x314bc3,0x14,0x711c10,0x711dc0,'ecx'),
            (0x3148ca,0x3148e9,0x314be7,0x18,0x711ca0,0x6d1500,'edx')]:
        require(ins(at-5)==('push',hex(dtor)) and ins(at)==('push',hex(ctor)) and
                ins(at+5)==('push','ebx') and ins(at+6)==('mov','dword ptr [eax], ebx') and
                ins(at+8)==('add','eax, 4') and ins(at+11)==('push','0x10') and
                ins(at+13)==('push','eax') and ins(at+18)==('call','0x962f5b') and
                ins(put)==('mov',f'dword ptr [esi + {field:#x}], eax'),'bad sequence construction')
        require(ins(release-13)==('mov',f'eax, dword ptr [edi + {field:#x}]') and
                ins(release-6)==('mov',count+', dword ptr [eax - 4]') and
                ins(release)==('push',hex(dtor)) and ins(release+5)==('push',count) and
                ins(release+6)==('push','0x10') and ins(release+8)==('push','eax') and
                ins(release+9)==('call','0x960a9e'),'bad sequence teardown')
    def code(start,n):
        return [i[2:] for i in image.md.disasm_lite(image.data[start:start+n],BASE+start)]
    require(code(0x311c10,26)==[('mov','eax, ecx'),('xor','ecx, ecx'),
            ('mov','dword ptr [eax], ecx'),('mov','dword ptr [eax + 4], ecx'),
            ('mov','dword ptr [eax + 8], ecx'),('mov','cl, byte ptr [0xa3dadc]'),
            ('mov','byte ptr [eax + 0xc], cl'),('mov','byte ptr [eax + 0xd], 0xff'),('ret','')] and
            code(0x311ca0,34)==[('mov','eax, ecx'),('mov','ecx, 0xffff'),('mov','dword ptr [eax], 0'),
            *[('mov',f'word ptr [eax + {i if i<10 else hex(i)}], cx') for i in range(4,14,2)],
            ('ret','')],'bad sequence elements')
    return [0x311c10,0x311ca0,0x311dc0,0x2d1500]


# NiTransformData stream readers. Group, key type, registration, factory,
# array setup and stride. Type 4 (three independent axes) is rotation only.
KEY_READERS=(
    (0,1,0x2ecbe3,0x2ecb20,0x2ecb5d,8),
    (0,2,0x2e95a3,0x2e9420,0x2e9463,16),
    (0,3,0x2ef143,0x2ef050,0x2ef08e,28),
    (0,5,0x2efc93,0x2efba0,0x2efbdd,8),
    (1,1,0x2ed087,0x2ecf70,0x2ecfae,16),
    (1,2,0x2ea837,0x2ea6d0,0x2ea70e,64),
    (1,3,0x2ee1a7,0x2ee0c0,0x2ee0fe,76),
    (1,5,0x2f0137,0x2efff0,0x2f002e,16),
    (2,1,0x2ed3f3,0x2ed330,0x2ed370,20),
    (2,2,0x2eb413,0x2eb320,0x2eb360,36),
    (2,3,0x2eea53,0x2ee960,0x2ee99e,64),
    (2,4,0x2ec423,0x2ec330,0x2ec370,72),
    (2,5,0x2f04c3,0x2f03d0,0x2f0410,20),
    (3,1,0x2ec898,0x2ec7a0,0x2ec7e0,20),
    (3,5,0x2ef8b8,0x2ef7f0,0x2ef830,20),
    (5,5,0x2ef4f3,0x2ef400,0x2ef43d,8),
)


def transform_keys(image,row,ins):
    require(int(row['sourceRva'],16)==0x382286 and
            ins(0x562f7f)==('call','dword ptr [ebp + 0x14]') and
            ins(0x562f82)==('add','esi, dword ptr [ebp + 0xc]'),'bad key construction loop')
    for group,(width,lookup,call) in enumerate(((0x3823b9,0x3823bf,0x3823cc),
                                                (0x382316,0x38231c,0x382329),
                                                (0x38226f,0x38227e,0x382286))):
        reg='al' if group==2 else 'dl'
        require(ins(width)==('mov',f'{reg}, byte ptr [edi + {0xb4a2f0+group*6:#x}]') and
                ins(lookup)==('mov',f'eax, dword ptr [edi*4 + {0xb49f90+group*24:#x}]') and
                ins(call)==('call','eax'),'bad transform key dispatch')
    # After reading, NiTransformData invokes a parallel table with
    # (keys, count, stride). Position registers via a shared index helper.
    for group,call in enumerate((0x3823db,0x382338,0x382295)):
        require(ins(call)==('call',f'dword ptr [edi*4 + {0xb4a318+24*group:#x}]'),
                'bad key post-read dispatch')
    require(ins(0x384860)==('mov','dl, byte ptr [eax + 0xb4a302]') and
            ins(0x384a00)==('mov','eax, dword ptr [ebx*4 + 0xb49fd8]') and
            ins(0x384a09)==('call','eax') and ins(0x384a17)==('call','0x784830') and
            ins(0x388a45)==('mov','al, byte ptr [esi + 0xb4a30e]') and
            ins(0x388a53)==('mov','eax, dword ptr [esi*4 + 0xb4a008]') and
            ins(0x388a5b)==('call','eax') and
            ins(0x388a6b)==('call','dword ptr [esi*4 + 0xb4a390]'),'bad particle key dispatch')
    callbacks=({1:0x463110,2:0x463110,3:0x6eec60,5:0x463110},
               {1:0x463110,2:0x6e9f80,3:0x6ed940,5:0x463110},
               {1:0x6f0190,2:0x6eafd0,3:0x6ee5b0,4:0x6ec090,5:0x6f0190},
               {},{},{5:0x463110})
    for site,reg,table in [(0x2e8ed7,'ecx',0xb49f00),(0x2e97d7,'ecx',0xb49f18),
                           (0x2ea8f1,'edx',0xb49f30),(0x2eaa99,'ecx',0xb49f30)]:
        require(ins(site)==('call',f'dword ptr [{reg}*4 + {table:#x}]'),'bad interpolation call')
    # The particle update graph is separate from the reader graph. Inspect
    # its stack argument and dispatch without rooting either caller here.
    for site,table in [(0x2eba97,0xb49f48),(0x2eb637,0xb49f78)]:
        require([(m,x) for _,_,m,x in image.md.disasm_lite(image.data[site-3:site+7],BASE+site-3)]
                ==[('fstp','dword ptr [esp]'),('call',f'dword ptr [ecx*4 + {table:#x}]')],
                'bad particle interpolation call')
    samples=({1:0x6ec900,2:0x6e9120,3:0x6eeb40,5:0x6ef930},
             {1:0x6ecc80,2:0x6e9da0,3:0x6ed5a0,5:0x6efd10},
             {1:0x6ed0d0,2:0x6eaf80,3:0x6ee300,4:0x6ebd20,5:0x6ef570},
             {1:0x6ec4e0,5:0x6ef570},{},{5:0x6ef1c0})
    helpers={1:0x2ed010,2:0x2ea7c0,3:0x2edf60,5:0x2f00c0}
    entries=set()
    for group,key,site,factory,setup,size in KEY_READERS:
        i=group*6+key
        require(ins(site)==('mov',f'dword ptr [{0xb49f90+4*i:#x}], {BASE+factory:#x}') and
                ins(site+50)==('mov',f'byte ptr [{0xb4a2f0+i:#x}], {size if size<10 else hex(size)}'),
                'bad key factory or stride')
        ctor=(0x2ebca0 if key==4 else 0x2ee1f0) if group==2 else 0x2ef560 if group==3 else 0xcd130
        ops={a-BASE:(op,arg) for a,_,op,arg in image.md.disasm_lite(
            image.data[factory:setup+24],BASE+factory)}
        count=ops.get(setup+10,('',''))[1]
        first=ops.get(setup+16,('',''))[1]
        require(count in ('edi','ebx','esi') and first in ('edi','esi') and count!=first and
                ('call','0x401ea0') in ops.values() and
                [ops.get(setup+i) for i in (0,5,10,11,14,16,17,19)]==[
                    ('push','0x463110'),('push',hex(BASE+ctor)),('push',count),
                    ('lea',first+', [eax + 4]'),('push',str(size) if size<10 else hex(size)),
                    ('push',first),('mov','dword ptr [eax], '+count),('call','0x962f5b')],
                'bad transform key array')
        sample=samples[group][key]
        if group==3:
            # NiColorData calls its setter directly. There is no post-read call.
            require(ins(site+57)==('mov',f'dword ptr [{0xb49f00+4*i:#x}], {sample:#x}'),
                    'bad color key sample')
            entries.update((factory,ctor,sample-BASE))
            continue
        callback=callbacks[group][key]
        if group==1:
            helper=helpers[key]
            require(ins(site-11)==('push',str(key)) and ins(site-9)==('push','1') and
                    ins(site+57)==('call',hex(BASE+helper)) and
                    ins(helper)==('mov','eax, dword ptr [esp + 4]') and
                    ins(helper+4)==('mov','ecx, dword ptr [esp + 8]') and
                    ins(helper+8)==('lea','eax, [eax + eax*2]') and
                    ins(helper+11)==('lea','eax, [ecx + eax*2]') and
                    ins(helper+14)==('shl','eax, 2') and
                    ins(helper+27)==('mov',f'dword ptr [eax + 0xb49f00], {sample:#x}') and
                    ins(helper+67)==('mov',f'dword ptr [eax + 0xb4a318], {callback:#x}'),
                    'bad indexed position key callback')
        else:
            require(ins(site+57)==('mov',f'dword ptr [{0xb49f00+4*i:#x}], {sample:#x}') and
                    ins(site+77)==('mov',f'dword ptr [{0xb4a318+4*i:#x}], {callback:#x}'),
                    'bad rotation or scale key callback')
        entries.update((factory,ctor,callback-BASE,sample-BASE))
    return sorted(entries)


def palette_objects(image,row,ins):
    require(ins(0x3293f3)==('call','0x704480') and
            ins(0x3044a5)==('mov','dword ptr [esi], 0xa3b270') and
            ins(0x3044bb)==('mov','dword ptr [esi + 0xc], 0x25') and
            ins(0x3044ed)==('mov','dword ptr [esi + 8], 0xa3b238') and
            word(image.data,0x63b270+28)==0x729040,'bad object palette constructor')
    require(int(row['sourceRva'],16)==0x3290c6 and ins(0x329048)==('mov','edi, ecx') and
            ins(0x3290a8)==('call','0x70ef60') and ins(0x3290af)==('call','0x70e4a0') and
            ins(0x3290ba)==ins(0x3290be)==('je','0x7290cd') and
            ins(0x3290c0)==('mov','edx, dword ptr [edi]') and
            ins(0x3290c2)==('push','eax') and ins(0x3290c3)==('push','ecx') and
            ins(0x3290c4)==('mov','ecx, edi') and ins(0x3290c6)==('call','dword ptr [edx + 0x50]') and
            ins(0x314d3a)==('mov','esi, dword ptr [eax + 0x7c]') and
            ins(0x314d4c)==('mov','edx, dword ptr [esi]') and ins(0x314d4e)==('push','eax') and
            ins(0x314d4f)==('mov','ecx, esi') and ins(0x314d51)==('call','dword ptr [edx + 0x4c]') and
            ins(0x314d54)==('mov','dword ptr [ebp + 0x60], eax'),'bad object palette dispatch')
    slots=[word(image.data,0x63b270+offset)-BASE for offset in (0x4c,0x50)]
    require(slots==[0x304530,0x304560],'bad object palette methods')
    for start,end,add,call,target in [(slots[0],0x304557,0x30453a,0x304545,('call','0x6e0f60')),
                                      (slots[1],0x304581,0x304564,0x30457c,('jmp','0x6e3b90'))]:
        run={a-BASE:(op,arg) for a,_,op,arg in image.md.disasm_lite(
            image.data[start:end],BASE+start)}
        require(run.get(add)==('add','ecx, 8') and run.get(call)==target,'bad palette map access')
    return slots


def controller_updates(image,row,ins):
    require(int(row['sourceRva'],16)==0x755c9 and
            ins(0x755bd)==('mov','esi, dword ptr [edi + 0xc]') and
            ins(0x755c0)==('test','esi, esi') and ins(0x755c2)==('je','0x4755d3') and
            ins(0x755c4)==('mov','edx, dword ptr [esi]') and ins(0x755c6)==('push','ebx') and
            ins(0x755c7)==('mov','ecx, esi') and ins(0x755c9)==('call','dword ptr [edx + 0x54]') and
            ins(0x755cc)==('mov','esi, dword ptr [esi + 0x34]') and
            ins(0x755d1)==('jne','0x4755c4'),'bad controller list')
    entries=[]
    def decode(a,n):
        return [i[2:] for i in image.md.disasm_lite(image.data[a:a+n],BASE+a)]
    for name,table,r,done in [('NiControllerManager',0xa3b1c0,0x3030f0,0x303143),
                              ('NiMultiTargetTransformController',0xa3c828,0x3294a0,0x3295fd)]:
        store=TYPES[name][5]
        require(ins(store)==('mov',f'dword ptr [esi], {table:#x}') and
                word(image.data,table-BASE+84)==BASE+r,'bad controller update slot')
        frame=r==0x3294a0
        prologue=[('sub','esp, 0x20')] if frame else []
        cleanup=[('add','esp, 0x20')] if frame else []
        require(decode(r,20 if frame else 13)==prologue+[
                ('push','esi'),('mov','esi, ecx'),('mov','al, byte ptr [esi + 8]'),
                ('shr','al, 3'),('test','al, 1'),('je',hex(BASE+done))] and
                decode(done,7 if frame else 4)==[('pop','esi'),*cleanup,('ret','4')],
                'bad controller update frame')
        entries.append(r)
    # Particle controllers, visibility and animated texture coordinates use
    # the same list walk, with float/boolean sampling and modifier setters.
    for name,table,update,tick,sample,offset in [
            ('NiPSysEmitterCtlr',0xa41608,0x765640,0x7656c4,0x76581d,96),
            ('NiPSysUpdateCtlr',0xa486d8,0x7a7890,0x7a793a,None,None),
            ('NiPSysGravityStrengthCtlr',0xa48e08,0x812260,0x81227f,0x8122b1,92),
            ('NiPSysModifierActiveCtlr',0xa489d8,0x812000,0x81201f,0x812051,96),
            ('NiVisController',0xa42230,0x774990,0x7749af,0x7749e1,96),
            ('NiTextureTransformController',0xa42518,0x777070,0x7770a7,0x7770e5,92)]:
        require(ins(TYPES[name][5])==('mov',f'dword ptr [esi], {table:#x}') and
                word(image.data,table-BASE+84)==update and
                decode(tick-BASE,5)==[('call','0x6ff2a0')],'bad controller time update '+name)
        if sample:
            require(decode(sample-BASE,3)==[('call',f'dword ptr [edx + {offset:#x}]')],
                    'bad controller sample '+name)
        entries.append(update-BASE)
    for name,table,offset,method in [
            ('NiBoolInterpolator',0xa43d00,96,0x788230),
            ('NiBoolTimelineInterpolator',0xa43c48,96,0x787c20),
            ('NiBlendBoolInterpolator',0xa44048,96,0x78b620),
            ('NiPSysGravityStrengthCtlr',0xa48e08,176,0x7ab5d0),
            ('NiPSysModifierActiveCtlr',0xa489d8,176,0x7aa070)]:
        require(ins(TYPES[name][5])==('mov',f'dword ptr [esi], {table:#x}') and
                word(image.data,table-BASE+offset)==method,'bad controller target '+name)
        entries.append(method-BASE)
    for name,table,setter,field in [
            ('NiPSysEmitterSpeedCtlr',0xa49148,0x3ab4e0,0x18),
            ('NiPSysEmitterInitialRadiusCtlr',0xa49428,0x3ab8c0,0x40),
            ('NiPSysEmitterLifeSpanCtlr',0xa49370,0x3ab7c0,0x48),
            ('NiPSysEmitterDeclinationCtlr',0xa49598,0x3abaa0,0x20)]:
        require(ins(TYPES[name][5])==('mov',f'dword ptr [esi], {table:#x}') and
                word(image.data,table-BASE+84)==0x812260 and
                word(image.data,table-BASE+176)==BASE+setter and decode(setter,13)==[
                    ('mov','eax, dword ptr [ecx + 0x44]'),('mov','ecx, dword ptr [esp + 4]'),
                    ('mov',f'dword ptr [eax + {field:#x}], ecx'),('ret','4')],
                'bad emitter parameter '+name)
        entries.append(setter)
    require(decode(0x412061,6)==decode(0x4122c1,6)==[('call','dword ptr [edx + 0xb0]')],
            'bad particle modifier setter')
    return entries


def transform_updates(image,row,ins):
    require(int(row['sourceRva'],16)==0x329545 and
            ins(0x323c88)==('mov','dword ptr [esi], 0xa3d8b0') and
            ins(0x375f78)==('mov','dword ptr [esi], 0xa423f8') and
            word(image.data,0x63d8b0+76)==0x724350 and
            word(image.data,0x6423f8+76)==0x776430,'bad transform interpolators')
    require(ins(0x329532)==('mov','edx, dword ptr [esi + 0x3c]') and
            ins(0x329539)==('push','ebp') and ins(0x32953a)==ins(0x329544)==('push','eax') and
            ins(0x32953f)==('lea','ecx, [edx + ebx]') and ins(0x329542)==('mov','edx, dword ptr [ecx]') and
            ins(0x329545)==('call','dword ptr [edx + 0x4c]') and
            ins(0x329548)==('test','al, al') and ins(0x32954a)==('je','0x7295ea') and
            ins(0x3295ef)==('add','ebx, 0x30') and ins(0x3295f4)==('jl','0x729513'),
            'bad transform dispatch')
    def block(a,b):
        return {r-BASE:(op,arg) for r,_,op,arg in image.md.disasm_lite(image.data[a:b],BASE+a)}
    blend=block(0x324350,0x3243aa)
    single=block(0x323e00,0x323e18)
    many=block(0x32417a,0x324192)
    require(blend.get(0x324353)==('mov','cl, byte ptr [esi + 0xe]') and
            blend.get(0x324358)==('cmp','cl, 1') and blend.get(0x32435b)==('jne','0x72437e') and
            blend.get(0x32436e)==('call','0x723db0') and blend.get(0x32439a)==('call','0x723e90') and
            blend.get(0x32437b)==blend.get(0x3243a7)==('ret','0xc') and
            single.get(0x323e04)==('mov','ecx, dword ptr [ecx + 0x18]') and
            single.get(0x323e15)==('call','dword ptr [edx + 0x4c]') and
            many.get(0x32418f)==('call','dword ptr [eax + 0x4c]'),'bad blend inputs')
    return [0x324350,0x376430]


def blend_inputs(image,row,ins):
    require(int(row['sourceRva'],16)==0x326d5a and
            ins(0x326d55)==('push','0x6d1500') and ins(0x326d5a)==('push','0x726400') and
            ins(0x326d5f)==('push','ebx') and ins(0x326d60)==('mov','dword ptr [eax], ebx') and
            ins(0x326d62)==('add','eax, 4') and ins(0x326d65)==('push','0x18') and
            ins(0x326d67)==('push','eax') and ins(0x326d6c)==('call','0x962f5b') and
            ins(0x326d79)==('mov','dword ptr [edi + 0x14], eax') and
            ins(0x562f7f)==('call','dword ptr [ebp + 0x14]'),'bad blend array')
    code={a-BASE:(op,arg) for a,_,op,arg in image.md.disasm_lite(
        image.data[0x326400:0x32643e],0x726400)}
    require(code.get(0x326416)==('mov','eax, ecx') and code.get(0x326418)==('xor','ecx, ecx') and
            code.get(0x32641a)==('mov','dword ptr [eax], ecx') and
            code.get(0x326425)==('mov','dword ptr [eax + 0x10], ecx') and
            code.get(0x32642c)==('mov','dword ptr [eax + 0x14], 0xff7fffff') and
            code.get(0x32643d)==('ret',''),'bad blend input initializer')
    return [0x326400]


def flip_updates(image,row,ins):
    require(int(row['sourceRva'],16)==0x755c9 and
            ins(0x755c9)==('call','dword ptr [edx + 0x54]'),'bad attached controller call')
    entries=[]
    for name,t,slot,method in [
            ('NiTransformController',0xa3ad38,84,0x6ff7e0),
            ('NiFlipController',0xa3f128,84,0x73e090),
            ('NiBlendFloatInterpolator',0xa40cb0,92,0x75ebb0),
            ('NiFloatInterpolator',0xa40d68,92,0x75f110)]:
        require(ins(TYPES[name][5])==('mov',f'dword ptr [esi], {t:#x}') and
                word(image.data,t-BASE+slot)==method,'bad update method '+name)
        entries.append(method-BASE)
    def code(a,b):
        return {r-BASE:(op,arg) for r,_,op,arg in image.md.disasm_lite(image.data[a:b],BASE+a)}
    transform=code(0x2ff7e0,0x2ff910)
    flip=code(0x33e090,0x33e18f)
    blend=code(0x35ebb0,0x35ec0a)
    require(transform.get(0x2ff826)==flip.get(0x33e0d3)==('mov','ecx, dword ptr [esi + 0x3c]') and
            transform.get(0x2ff88c)==('call','dword ptr [edx + 0x4c]') and
            flip.get(0x33e0e5)==('mov','eax, dword ptr [esi + 0x30]') and
            flip.get(0x33e0e9)==('mov','eax, dword ptr [esi + 0x28]') and
            flip.get(0x33e0ed)==('call','dword ptr [edx + 0x5c]') and
            flip.get(0x33e107)==('call','0x9610c4'),'bad controller interpolation')
    require(blend.get(0x35ebce)==('call','0x75e9f0') and
            blend.get(0x35ebfa)==('call','0x75ea70') and
            code(0x35e9f0,0x35ea34).get(0x35ea31)==code(0x35ea70,0x35eb27).get(0x35eb24)==
            ('call','dword ptr [edx + 0x5c]'),'bad float blend')
    return entries


def sequence_bindings(image,row,ins):
    calls=[(0x315074,'eax',0x8c),(0x31510c,'edx',0x58),(0x3151d7,'edx',0x7c),
           (0x3151ea,'eax',0x80),(0x31524a,'edx',0x84),(0x31523c,'edx',0x98)]
    require(int(row['sourceRva'],16)==calls[0][0] and all(
        ins(site-2)==('mov','ecx, esi') and ins(site)==('call',f'dword ptr [{reg} + {slot:#x}]')
        for site,reg,slot in calls),'bad sequence binding calls')
    d=image.data
    common=(0x7253b0,0x7276c0,0x727720,0x727730)
    methods=set()
    for name,table,expected in [
            ('NiVisController',0xa42230,(0x818730,*common,0x7ddad0)),
            ('NiTextureTransformController',0xa42518,(0x776ea0,0x776f80,*common[1:],0x7bbb70)),
            ('NiPSysEmitterCtlr',0xa41608,(0x4a7af0,0x7b4ab0,0x764c10,0x7650a0,0x7650d0,0x764cb0)),
            ('NiPSysGravityStrengthCtlr',0xa48e08,(0x4a7af0,0x7b4ab0,*common[1:],0x8121a0)),
            ('NiTransformController',0xa3ad38,(0x818730,*common,0x6ff730)),
            ('NiFlipController',0xa3f128,(0x73e000,*common,0x73df80)),
            ('NiMultiTargetTransformController',0xa3c828,
             (0x818730,0x7253b0,0x729640,0x7296c0,0x597010,0x729880))]:
        require(ins(TYPES[name][5])==('mov',f'dword ptr [esi], {table:#x}') and
                tuple(word(d,table-BASE+slot) for _,_,slot in calls)==expected,
                'bad sequence slots for '+name)
        methods.update(va-BASE for va in expected)
    code={r-BASE:(op,arg) for r,_,op,arg in image.md.disasm_lite(d[0x33e000:0x33e02d],0x73e000)}
    require(code.get(0x33e003)==code.get(0x33e025)==('mov','eax, dword ptr [esi + 0x58]') and
            code.get(0x33e008)==('jne','0x73e02b') and code.get(0x33e00a)==('push','0xf') and
            code.get(0x33e011)==('mov','ecx, dword ptr [esi + 0x54]') and
            code.get(0x33e015)==('push','0x9eb468') and d[0x5eb468:0x5eb46b]==b'%d\0' and
            code.get(0x33e01d)==('mov','dword ptr [esi + 0x58], eax') and
            code.get(0x33e020)==('call','0x6a5830'),'bad flip ID formatting')
    return sorted(methods)


def blend_slots(image,row,ins):
    require(int(row['sourceRva'],16)==0x312398 and
            ins(0x312368)==('mov','esi, dword ptr [edi + 0x14]') and
            ins(0x312374)==('mov','ecx, dword ptr [esi + 8]') and
            ins(0x31238d)==('mov','ebx, dword ptr [ecx]') and
            [ins(r) for r in (0x31238f,0x312394,0x312395,0x312397)]==
            [('push',arg) for arg in ('0x3f800000','edx','0','eax')] and
            ins(0x312398)==('call','dword ptr [ebx + 0x98]') and
            ins(0x31239e)==('mov','byte ptr [esi + 0xc], al') and
            ins(0x3123d5)==('mov','ecx, dword ptr [eax + ebx + 8]') and
            ins(0x3123df)==('movzx','eax, byte ptr [eax + 0xc]') and
            ins(0x3123eb)==('call','dword ptr [edx + 0x9c]'),'bad blend slot calls')
    for name,t in [('NiBlendFloatInterpolator',0xa40cb0),('NiBlendTransformInterpolator',0xa3d8b0),
                   ('NiBlendBoolInterpolator',0xa44048)]:
        require(ins(TYPES[name][5])==('mov',f'dword ptr [esi], {t:#x}') and
                [word(image.data,t-BASE+i) for i in (152,156,164)]==[0x725be0,0x725d00,0x7265a0],
                'bad blend slot table')
    run={a-BASE:(op,arg) for a,_,op,arg in image.md.disasm_lite(
        image.data[0x325be0:0x325c20],0x725be0)}
    require(run.get(0x325bf4)==('lea','eax, [eax + eax*2]') and
            run.get(0x325bf7)==('cmp','dword ptr [ecx + eax*8], 0') and
            run.get(0x325c06)==('cmp','bl, dl') and
            run.get(0x325c0e)==('call','dword ptr [edx + 0xa4]') and
            run.get(0x325c1a)==('or','al, 0xff') and run.get(0x325c1c)==('pop','ebx') and
            run.get(0x325c1d)==('ret','0x10'),
            'bad blend capacity check')
    return [0x325be0,0x325d00,0x3265a0]


def sequence_states(image,graph,ins):
    from tools.analyze.cfg import TABLE
    site,table=0x31619f,0x3163dc
    require(ins(0x30311b)==('call','0x716130') and
            ins(0x316136)==('mov','ecx, dword ptr [esi + 0x44]') and
            ins(0x316139)==('test','ecx, ecx') and ins(0x31613b)==('je','0x7163d4') and
            ins(0x316183)==('lea','eax, [ecx - 1]') and ins(0x316186)==('cmp','eax, 5') and
            ins(0x316189)==('mov','dword ptr [esp + 4], 0x3f800000') and
            ins(0x316191)==('mov','dword ptr [esp + 8], 0x3f800000') and
            ins(0x316199)==('ja','0x71633a') and
            ins(site)==('jmp','dword ptr [eax*4 + 0x7163dc]') and
            not any(0x316186<r<=site for r in graph.direct),'bad sequence state guard')
    targets=[0x316334,0x3161a6,0x316255,0x3162ea,0x3161e5,0x3162a2]
    require(not any(graph.sizes[table:table+24]) and not any(graph.leaders[table:table+24]) and
            [word(image.data,table+4*i)-BASE for i in range(6)]==targets and
            ins(0x31633a)==('mov','al, byte ptr [esp + 0x14]') and
            ins(0x316340)==('je','0x7163d4') and ins(0x3163d8)==('ret','8'),
            'bad sequence states or shared return')
    graph.sizes[table:table+24]=bytes([TABLE])*24
    for r in targets:
        graph.add(r,'sequence-states',site)


def collision_shapes(image,row,ins):
    import hashlib
    call=int(row['sourceRva'],16)
    require(ins(call-10)==('mov','eax, dword ptr [esi]') and
            ins(call-7)==('lea','ecx, [esp + 0xb]') and ins(call-3)==('push','ecx') and
            ins(call-2)==('mov','ecx, esi') and ins(call)==('call','dword ptr [eax + 0x74]') and
            ins(call+7)==('test','edi, edi') and ins(call+9)==('je','0x72ab0b') and
            ins(call+11)==('mov','edx, dword ptr [esi]') and ins(call+13)==('mov','ecx, esi') and
            ins(call+15)==('call','dword ptr [edx + 0x68]'),'bad shape buffer dispatch')
    entries=set()
    require(ins(0x32aac3)==('call','dword ptr [eax + 0x6c]') and
            ins(0x334766)==('call','dword ptr [edx + 0x74]') and
            ins(0x333410)==ins(0x336558)==('call','dword ptr [eax + 0x74]'),
            'bad collision reader dispatch')
    # The list table abuts another table of aligned text entries. The next
    # constructor installs that table separately at 00A3D0D0.
    require([(op,arg) for _,_,op,arg in image.md.disasm_lite(
            image.data[0x31e99b:0x31e9a3],0x71e99b)]==[('mov','dword ptr [esp + 0x50], 0xa3d0d0')],
            'bad list table boundary')
    # Buffer constructor slot 29, payload vptr, trailing word, six methods.
    constraints={
        'bhkHingeConstraint':(0x3941a0,0xa450c4,0x34000000,
            [0x393c40,0x3939c0,0x393e90,0x393d30,0x393a10,0x393f10]),
        'bhkStiffSpringConstraint':(0x391d80,0xa44cb4,0x34000000,
            [0x391970,0x391c80,0x391ce0,0x332650,0x391a50,0x413230]),
        'bhkPrismaticConstraint':(0x3931c0,0xa44ea4,0x34000000,
            [0x392ed0,0x393030,0x3930e0,0x332650,0x392c40,0x413230]),
        'bhkLimitedHingeConstraint':(0x35ad50,0xa127a0,0x70616557,
            [0x35a530,0x35a650,0x35a700,0x35a7c0,0x35a300,0x35aa10]),
        'bhkRagdollConstraint':(0x392ba0,0xa44d6c,0x73697754,
            [0x392060,0x392190,0x392440,0x392540,0x391e20,0x392730]),
        'bhkMalleableConstraint':(0x390a70,0xa44a14,0x756154,
            [0x390300,0x3906d0,0x390780,0x3907f0,0x3903a0,0x390960]),
    }
    for name,count,size,before,after,digest in (
            ('bhkNiTriStripsShape',40,48,0,0x797d20,
             '593725140e8567bee6f45c522f37884caac0b441f2c90491819e70c34a63622f'),
            ('bhkMultiSphereShape',39,16,0xa729a0,0xa729f8,
             '56bb1c97685a28d13231d7e9472a90fd753817e6e80b2ce9d07f2b236e4ae1db'),
            ('bhkHingeConstraint',37,20,0x40490fdb,0x793c40,
             'a0922ee77cea5f0b9ca690a70e69f27d46d8bbe42ac7dade7e61f347b1367aba'),
            ('bhkStiffSpringConstraint',37,20,0x40490fdb,0x791970,
             'd2a50f827cb150a8598ba08f8024057ec995863d43ebb35c22076c8fe9441cd9'),
            ('bhkTransformShape',39,80,0xa729f8,0xa72a58,
             '6aa64e8aa447af580c0e72a916cb7462f5228ea8eac83681e9e79f5ad1417261'),
            ('bhkSphereShape',39,8,0xa712f0,0xa71338,
             '732983af86c439d29899fb38160cc29fb8b96beb7a879f7c2d1c0a99cc6709df'),
            ('bhkConvexTransformShape',39,80,0,0x34000000,
             '340eb3050c3c965a093bf677a43999ccfa378443830684e9cfef98f548feca5f'),
            ('bhkLimitedHingeConstraint',37,20,0xa71c28,0xa71c9c,
             '14fa7ff453ac0621967ac1875be3353c8bf5f53ce2be241ecd5df6fbfbc6bf5d'),
            ('bhkRagdollConstraint',37,20,0x40490fdb,0x792060,
             'd976a4b9686b2f707e7f2795816d2337f35b9449a9562a83b8fc754c25ffe880'),
            ('bhkMalleableConstraint',37,20,0x802220,0x790300,
             '61698f5bef5dca85148a7a000ad1343f9243786c1359e00e7e48a1484c5c6d2a'),
            ('bhkBoxShape',39,32,0xa72b10,0x7661654c,
             '305ca9c7f1280aafaa65b269967d498364c12c8087236615e9cbb5f38e779f57'),
            ('bhkRigidBodyT',45,224,0,0x61636f4c,
             'd608f35ddf0f3fa33583207d864b0369b67d55bec22584cbe8fbaf903487d8a3'),
            ('bhkPrismaticConstraint',37,20,0x40490fdb,0x792ed0,
             '4106db905050c58ebb60d5e2ded7fbd8418f57224912533cec67e2e2158c3e2e'),
            ('bhkCapsuleShape',39,48,0xa72a58,0xa72ab0,
             'b152e06e32ec073fae4726818fc1dcc09b759c45479ff2303a6b155b4d185851'),
            ('bhkListShape',40,28,0x961362,0x71aa20,
             '4c1125476ee9322df1bca05af61dbe6666464b1b4b4410a2d26c030f3f03c6a1'),
            ('bhkRigidBody',45,224,0xa71568,0xa715b0,
             'b24116d7cb0b75066e0d466fa74b806893f3fcd6752531b18cd67a017d9ac6ea'),
            ('bhkConvexVerticesShape',39,32,0x40490fdb,0x34000000,
             'f97c80a754f927d2ad91333595da7b5b7239e0ea3a3a8d40b51c8de1abf62bb5'),
            ('bhkSimpleShapePhantom',35,96,0xa71290,0xa712f0,
             'ee41f82efb2fbf0ad12b297ec5cf48e29186df26f5c5f33015a130dc88e65db1')):
        _,_,_,_,_,store,init,methods=TYPES[name]
        t=word(image.data,store+2)-BASE
        end=t+4*count
        require(t%4==0 and inside(RDATA,t-4,4*count+8) and word(image.data,t-4)==before and
                word(image.data,end)==after and hashlib.sha256(image.data[t:end]).hexdigest()==digest,
                'wrong shape table or fence')
        slots=[word(image.data,i)-BASE for i in range(t,end,4)]
        reader=0x332710 if name in constraints else (
            0x338130 if name in ('bhkRigidBody','bhkRigidBodyT') else 0x32aad0)
        if name=='bhkNiTriStripsShape':
            reader=0x3975f0
            ops={a:(m,o) for a,_,m,o in image.md.disasm_lite(
                image.data[reader:reader+0x4a],BASE+reader)}
            require(slots[29]==0x397d70 and [ops.get(p) for p in (0x7975fe,0x79760d,
                    0x797616,0x79761a,0x79761f,0x79762c,0x797632)]==[
                ('call','dword ptr [eax + 0x74]'),('call','dword ptr [edx + 0x68]'),
                ('cmp','dword ptr [eax + 4], 4'),('jae','0x79761f'),
                ('mov','eax, dword ptr [eax + 0x21c]'),('call','dword ptr [eax + 4]'),
                ('mov','eax, esi')] and word(image.data,0x397dc2)==BASE+end,
                'bad strip payload reader or nested table')
            entries.add(after-BASE)
        require(all(inside(TEXT,m) and m%16==0 for m in slots) and
                tuple(slots[k] for k in (0,1,7,8,15))==methods and slots[27]==reader and
                image.data[slots[26]:slots[26]+6]==b'\xb8'+size.to_bytes(4,'little')+b'\xc3',
                'wrong shape stream methods')
        verify_ni_type(image,name,ins,init,slots[1])
        if name=='bhkRigidBodyT':
            ops={a:(m,o) for a,_,m,o in image.md.disasm_lite(image.data[0x36e880:0x36e8ac],0x76e880)}
            require([ops.get(a) for a in (0x76e883,0x76e888,0x76e893,0x76e899,0x76e89b,0x76e89c,
                    0x76e8a1,0x76e8a9)]==[('call','0x76e5b0'),('test','byte ptr [esp + 8], 1'),
                ('movzx','eax, byte ptr [esi - 1]'),('sub','ecx, eax'),('push','ecx'),
                ('mov','ecx, 0xaae940'),('call','0x401dd0'),('ret','4')],'bad motion object free')
        else:
            verify_destructor(image,slots[0],BASE+t)
        if name in constraints:
            start,vptr,fence,expected=constraints[name]
            code={a-BASE-start:(m,o) for a,_,m,o in image.md.disasm_lite(
                image.data[start:start+0x48],BASE+start)}
            table=vptr-BASE
            payload=[word(image.data,table+4*i)-BASE for i in range(6)]
            require(slots[29]==start and code.get(0x18)==('lea','ecx, [eax + 4]') and
                    code.get(0x36)==('mov',f'dword ptr [eax], {vptr:#x}') and
                    code.get(0x45)==('mov','dword ptr [esi + 0xc], ecx') and payload==expected and
                    word(image.data,table+24)==fence,'bad constraint payload')
            entries.update(payload)
        entries.update(slots)
    return sorted(entries)


def path_sampling(image,row,ins):
    require(int(row['sourceRva'],16)==0x37b9c5 and
            ins(0x37b99b)==('mov','edx, dword ptr [eax + 0x10]') and
            ins(0x37b99e)==('mov','bl, byte ptr [eax + 0x14]') and
            ins(0x37b9aa)==('movzx','eax, bl') and
            ins(0x37b9b4)==('imul','eax, ebp') and ins(0x37b9b7)==('imul','ebx, edi') and
            ins(0x37b9c5)==('call','dword ptr [edx*4 + 0xb4a158]') and
            ins(0x37b9d3)==('add','esp, 0x10'),'bad position derivative dispatch')
    require(ins(0x37c2fd)==('mov','edx, dword ptr [eax + 0x10]') and
            ins(0x37c305)==('mov','edx, dword ptr [edx*4 + 0xb4a038]') and
            ins(0x37c30d)==('mov','dword ptr [esp + 0x18], edx') and
            ins(0x37c312)==('call','dword ptr [esp + 0x1c]') and
            ins(0x37c316)==('fstp','dword ptr [esi + 0x34]'),'bad path scalar dispatch')
    entries=set()
    # Curvature uses both derivatives of the same segment. ESI is
    # preserved over the first call. The second output follows the first.
    ops={pc:(op,args) for pc,_,op,args in image.md.disasm_lite(image.data[0x2e9960:0x2e9997],0x6e9960)}
    require(ops.get(0x6e9963)==('mov','eax, dword ptr [esp + 0x40]') and
            ops.get(0x6e9972)==('mov','esi, dword ptr [eax*4 + 0xb4a570]') and
            [ops.get(pc) for pc in (0x6e997e,0x6e9982,0x6e9983,0x6e9984,0x6e9985,0x6e9986,
                                    0x6e998d,0x6e9991,0x6e9992,0x6e9993,0x6e9994,0x6e9995)]==[
                ('lea','ecx, [esp + 0x10]'),('push','ecx'),('push','edi'),('push','ebx'),('push','ebp'),
                ('call','dword ptr [eax*4 + 0xb4a158]'),('lea','edx, [esp + 0x2c]'),('push','edx'),
                ('push','edi'),('push','ebx'),('push','ebp'),('call','esi')],'bad curvature dispatch')
    for key,site,helper,derivative,scalar,second in (
            (1,0x2ed087,0x2ed010,0x6ecd10,0x8155c0,0x6e9610),
            (2,0x2ea837,0x2ea7c0,0x6e9e60,0x6ea0b0,0x6e9f00),
            (3,0x2ee1a7,0x2edf60,0x6ed660,0x6edb70,0x6ed700),
            (5,0x2f0137,0x2f00c0,0x6efd60,0x8155c0,0x6e9610)):
        require(ins(site-11)==('push',str(key)) and ins(site-9)==('push','1') and
                ins(site+57)==('call',hex(BASE+helper)) and
                ins(helper+8)==('lea','eax, [eax + eax*2]') and
                ins(helper+11)==('lea','eax, [ecx + eax*2]') and
                ins(helper+14)==('shl','eax, 2') and
                ins(helper+17)==('mov',f'dword ptr [eax + 0xb4a020], {scalar:#x}') and
                ins(helper+37)==('mov',f'dword ptr [eax + 0xb4a140], {derivative:#x}') and
                ins(helper+47)==('mov',f'dword ptr [eax + 0xb4a558], {second:#x}'),
                'bad path table registration')
        entries.update((derivative-BASE,scalar-BASE,second-BASE))
    return sorted(entries)


def strip_submissions(image,row,ins):
    site=int(row['sourceRva'],16)
    require(site==0x3b6bc3 and ins(site-12)==('mov','ecx, dword ptr [ecx + eax*4]') and
            ins(site-3)==('mov','edx, dword ptr [ecx]') and ins(site-1)==('push','edi') and
            ins(site)==('call','dword ptr [edx + 0x84]') and
            ins(site+6)==('mov','eax, dword ptr [esi + 0x30]'),'bad geometry submission')
    d=image.data
    entries=[]
    for name,table,first,offset in [('NiTriShape',0xa3e100,0x32c100,0x160),
                                    ('NiTriStrips',0xa3e830,0x331680,0x164)]:
        require(ins(TYPES[name][5])==('mov',f'dword ptr [esi], {table:#x}'),'bad triangle constructor')
        for i in range(2):
            start=first+64*i
            target=offset+8*i
            code={a-BASE-start:(op,arg) for a,_,op,arg in
                  image.md.disasm_lite(d[start:start+61],BASE+start)}
            require(word(d,table-BASE+132+4*i)==BASE+start and
                    code.get(1)==('mov','esi, dword ptr [esp + 8]') and
                    code.get(7)==('mov','edi, ecx') and code.get(9)==('call','0x7417c0') and
                    code.get(14)==('mov','ecx, dword ptr [esi + 0x200]') and
                    code.get(27)==('je',hex(BASE+start+37)) and
                    code.get(29)==('cmp','dword ptr [esi + 0x204], eax') and
                    code.get(37)==('cmp','byte ptr [esi + 0x20c], al') and
                    code.get(35)==code.get(43)==('jne',hex(BASE+start+56)) and
                    code.get(50)==('call',f'dword ptr [eax + {target:#x}]') and
                    code.get(58)==('ret','4') and
                    word(d,0x636bf0+target)==(0x6cdf80 if not i else
                        (0x6ce090 if name=='NiTriShape' else 0x6ce2a0)),'bad geometry renderer gate')
            if name=='NiTriStrips':
                for a,b in ((0,10),(14,52),(56,61)):
                    ref=0x32c100+64*i
                    require(d[start+a:start+b]==d[ref+a:ref+b],'different strip wrapper')
                entries.append(start)
    return entries


def scene_list_release(image,row,ins):
    site=int(row['sourceRva'],16)
    d=image.data
    require(site==0x46709b and
            [ins(r) for r in (0x467064,0x467067,0x46706c,0x467079,0x467084,0x467088,
                              0x46708e,0x467090,0x467091,site,site+3,site+6,site+9)]==[
                ('mov','ebp, dword ptr [edi + 4]'),('mov','eax, dword ptr [ebp]'),
                ('mov','dword ptr [edi + 4], eax'),('mov','esi, dword ptr [ebp + 8]'),
                ('lea','eax, [esi + 4]'),('call','dword ptr [0x9eb078]'),
                ('mov','edx, dword ptr [edi]'),('push','ebp'),('mov','ecx, edi'),
                ('call','dword ptr [edx + 8]'),('mov','ecx, dword ptr [edi + 0xc]'),
                ('dec','ecx'),('mov','dword ptr [edi + 0xc], ecx')],'bad list pop')
    for base,store,table,dtor in [(0xe4,0x46b124,0xa58d98,0x8671c0),(0x134,0x46b15e,0xa58db0,0x8671e0)]:
        require(ins(store)==('mov',f'dword ptr [esi + {base:#x}], {table:#x}') and
                [ins(store-18+6*i) for i in range(3)]==[
                    ('mov',f'dword ptr [esi + {base+offset:#x}], ebx') for offset in (12,4,8)] and
                [word(d,table-BASE+i) for i in (0,4,8)]==[dtor,0x4f1fe0,0x86a430],
                'bad scene list table')
    start=0x46a430
    code={a-BASE-start:(op,arg) for a,_,op,arg in
          image.md.disasm_lite(d[start:start+64],BASE+start)}
    require([code.get(i) for i in (3,7,12,14,16,20,28,36,40,42,49,50,53,61)]==[
        ('mov','edi, dword ptr [esp + 0x10]'),('mov','esi, dword ptr [edi + 8]'),
        ('mov','ebx, ecx'),('je','0x86a461'),('lea','eax, [esi + 4]'),
        ('call','dword ptr [0x9eb07c]'),('jne','0x86a45a'),('push','1'),
        ('call','dword ptr [edx]'),('mov','dword ptr [edi + 8], 0'),('push','edi'),
        ('lea','ecx, [ebx + 0xc]'),('call','0x444d40'),('ret','4')],'bad scene list release')
    return [start]


def shape_entries(image,row,ins):
    site=int(row['sourceRva'],16)
    require(site==0x33db76 and
            [ins(r) for r in (0x33db40,0x33db43,0x33db49,0x33db4c,0x33db53,0x33db54,
                              0x33db58,0x33db5d,0x33db66,0x33db70,0x33db72,site,
                              site+5,site+6,site+8,site+9,site+14,0x33db9c)]==[
                ('test','ax, ax'),('je','0x73dd1e'),('movzx','eax, ax'),('lea','edx, [eax*8]'),
                ('push','edx'),('mov','dword ptr [esp + 0x18], eax'),('call','0x401ea0'),
                ('mov','esi, eax'),('test','esi, esi'),('je','0x73db90'),
                ('mov','eax, dword ptr [esp + 0x14]'),('push','0x73d740'),('push','eax'),
                ('push','8'),('push','esi'),('call','0x401080'),('jmp','0x73db92'),
                ('mov','dword ptr [ebp + 0x4c], esi')],'bad triangle shape array')
    pc=0x33d740
    require([i[2:] for i in image.md.disasm_lite(image.data[pc:pc+15],BASE+pc)]==[
                ('mov','eax, ecx'),('mov','word ptr [eax], 0'),('mov','dword ptr [eax + 4], 0'),
                ('ret','')],'bad triangle entry')
    return [pc]


def skin_parts(image,row,ins):
    require(int(row['sourceRva'],16)==0x369c1d and
            [ins(i) for i in (0x562f7a,0x562f7d,0x562f7f,0x562f82,0x562f85)]==[
                ('mov','esi, dword ptr [ebp + 8]'),('mov','ecx, esi'),
                ('call','dword ptr [ebp + 0x14]'),('add','esi, dword ptr [ebp + 0xc]'),
                ('mov','dword ptr [ebp + 8], esi')],'bad skin element loop')
    for start,reg,step in [(0x369c18,'ebx',14),(0x36a958,'edi',18)]:
        require(ins(start)==('push','0x7685d0') and ins(start+5)==('push','0x7685a0') and
                ins(start+10)==('push',reg) and ins(start+5+step)==('call','0x962f5b'),
                'bad skin array callbacks')
    require([ins(i) for i in (0x369c23,0x369c26,0x369c28,0x369c29,0x369c3e,
                              0x36a963,0x36a965,0x36a968,0x36a96a)]==[
        ('lea','ebp, [eax + 4]'),('push','0x2c'),('push','ebp'),('mov','dword ptr [eax], ebx'),
        ('mov','dword ptr [esi + 0xc], ebp'),('mov','dword ptr [eax], edi'),('add','eax, 4'),
        ('push','0x2c'),('push','eax')],'bad skin array stride')
    def ops(a,b):
        return [i[2:] for i in image.md.disasm_lite(image.data[a:b],BASE+a)]
    fields=[4,8,12,16,20,24]
    def disp(n):
        return str(n) if n<10 else hex(n)
    require(ops(0x3685a0,0x3685c4)==[
        ('mov','eax, ecx'),('xor','ecx, ecx'),('mov','dword ptr [eax], 0xa417e4'),
        *[('mov',f'dword ptr [eax + {disp(n)}], ecx') for n in fields],
        ('mov','word ptr [eax + 0x22], cx'),('mov','dword ptr [eax + 0x28], ecx'),('ret','')],
        'bad skin partition initialization')
    release=[('push','esi'),('mov','esi, ecx')]
    for offset,reg in zip(fields,['eax','ecx','edx']*2):
        release.extend([('mov',f'{reg}, dword ptr [esi + {disp(offset)}]'),('push',reg)])
        if offset==4:
            release.append(('mov','dword ptr [esi], 0xa417e4'))
        release.append(('call','0x401ec0'))
    require(ops(0x3685d0,0x368614)==release+[('add','esp, 0x18'),('pop','esi'),('ret','')] and
            word(image.data,0x6417e4)==0x768800 and ops(0x36880d,0x368822)==[
                ('mov','eax, dword ptr [esi - 4]'),('push','edi'),('push','0x7685d0'),
                ('lea','edi, [esi - 4]'),('push','eax'),('push','0x2c'),('push','esi'),
                ('call','0x960a9e')],'bad skin partition release')
    return [0x3685a0,0x3685d0,0x368800]


def triangle_clones(image,row,ins):
    site=int(row['sourceRva'],16)
    require(site==0x2f13c6 and [ins(r) for r in (0x2f13b5,0x2f13b7,0x2f13bb,0x2f13bc,site,
            0x2f13c9,0x2f13cb,0x2f13cd,0x2f13d1,0x2f13d2,0x2f13d4,0x3718f0,0x341e61)]==[
        ('mov','eax, dword ptr [esi]'),('lea','ecx, [esp + 8]'),('push','ecx'),('mov','ecx, esi'),
        ('call','dword ptr [eax + 0x18]'),('mov','edx, dword ptr [esi]'),('mov','edi, eax'),
        ('lea','eax, [esp + 8]'),('push','eax'),('mov','ecx, esi'),('call','dword ptr [edx + 0x38]'),
        ('jmp','0x741e00'),('call','0x6e0f60')],'bad clone dispatch')
    result=[]
    for name,table,start in [('NiTriShape',0xa3e100,0x32c180),('NiTriStrips',0xa3e830,0x331700)]:
        require(ins(TYPES[name][5])==('mov',f'dword ptr [esi], {table:#x}') and
                word(image.data,table-BASE+24)==BASE+start and
                word(image.data,table-BASE+56)==0x741e30,'bad triangle clone table')
        ops={a-BASE-start:(op,arg) for a,_,op,arg in
             image.md.disasm_lite(image.data[start:start+116],BASE+start)}
        require([ops.get(i) for i in (24,29,31,36,55,57,59,64,74,78,79,80,90,100,113)]==[
            ('push','0x280'),('mov','edi, ecx'),('call','0x401ea0'),('mov','esi, eax'),
            ('je',hex(BASE+start+72)),('mov','ecx, esi'),('call','0x741530'),
            ('mov',f'dword ptr [esi], {table:#x}'),('mov','eax, dword ptr [esp + 0x1c]'),
            ('push','eax'),('push','esi'),('mov','ecx, edi'),('call','0x7718f0'),
            ('mov','eax, esi'),('ret','4')],'bad triangle clone body')
        result.append(start)
    return result


def property_clones(image,row,ins):
    site=int(row['sourceRva'],16)
    require(site==0x2f11e7 and [ins(a) for a in (0x2f11c2,0x2f11ca,0x2f11cc,0x2f11d0,0x2f11d7,
            0x2f11d9,0x2f11e2,0x2f11e4,0x2f11e5,site)]==[
        ('mov','edi, dword ptr [esp + 0xc]'),('mov','esi, ecx'),('mov','ecx, dword ptr [edi]'),
        ('call','0x6e0f60'),('je','0x6f11e2'),('mov','eax, dword ptr [esp + 0xc]'),
        ('mov','edx, dword ptr [esi]'),('push','edi'),('mov','ecx, esi'),
        ('call','dword ptr [edx + 0x18]')],'bad property clone lookup')
    entries=[]
    for kind,table,start,copy,helper,end in [
        ('Material',0xa3ae20,0x2ffff0,0x4e,0x6ffeb0,0x65),
        ('Texturing',0xa3a690,0x2fc000,0x4e,0x6fb4d0,0x65),
        ('VertexColor',0x9eb78c,0x2fc190,0x63,0x6f0fa0,0x88),
        ('ZBuffer',0x9eb83c,0x2fc8d0,0x63,0x6f0fa0,0x88),
        ('Alpha',0x9f9294,0x32ce80,0x6a,0x6f0fa0,0x9b),
        ('Stencil',0x9f93dc,0x330a10,0x77,0x6f0fa0,0xb4)]:
        _,_,size,_,ctor,store,_,_=TYPES['Ni'+kind+'Property']
        reg='edi' if kind=='Texturing' else 'esi'
        require(ins(store)==('mov',f'dword ptr [{reg}], {table:#x}') and size==384 and
                word(image.data,table-BASE+24)==BASE+start and word(image.data,table-BASE+56)==0x6f1ec0,
                'bad property clone table')
        ops={a-BASE-start:(m,o) for a,_,m,o in
             image.md.disasm_lite(image.data[start:start+end+3],BASE+start)}
        require([ops.get(i) for i in (24,29,31,copy-16,copy-12,copy-11,copy-10,copy,end)]==[
            ('push','0x180'),('mov','edi, ecx'),('call','0x401ea0'),
            ('mov','eax, dword ptr [esp + 0x1c]'),('push','eax'),('push','esi'),
            ('mov','ecx, edi'),('call',hex(helper)),('ret','4')],'bad property clone transfer')
        if helper==0x6f0fa0:
            require(ops.get(59)==('call',hex(BASE+ctor)) and
                    ops.get(64)==('mov',f'dword ptr [esi], {table:#x}') and
                    ops.get(copy+12)==('mov','word ptr [esi + 0x100], cx'),'bad property flags')
        else:
            require(ops.get(55)==('call',hex(BASE+ctor)) and ops.get(60)==('mov','esi, eax'),
                    'bad full property constructor')
        entries.append(start)
    return sorted(entries)


def stream_registration(image,row,ins):
    site=int(row['sourceRva'],16)
    require(site==0x30dc0c and [ins(a) for a in (0x30dbf1,0x30dbf3,0x30dbfa,0x30dbfe,
            0x30dc00,0x30dc06,0x30dc09,0x30dc0b,site,site+3,site+9,site+10,site+12,site+16)]==[
        ('mov','esi, ecx'),('mov','eax, dword ptr [esi + 0x210]'),('xor','edi, edi'),
        ('jbe','0x70dc1a'),('mov','eax, dword ptr [esi + 0x208]'),
        ('mov','ecx, dword ptr [eax + edi*4]'),('mov','edx, dword ptr [ecx]'),('push','esi'),
        ('call','dword ptr [edx + 0x24]'),('mov','eax, dword ptr [esi + 0x210]'),
        ('inc','edi'),('cmp','edi, eax'),('jb','0x70dc00'),('ret','')],'bad stream registration loop')
    groups={
        0x3a9840:'NiPSysPlanarCollider',
        0x3b0e50:'NiMeshPSysData',
        0x362c80:'NiPSysMeshUpdateModifier',
        0x2fe850:'NiCamera',
        0x363d20:'NiMeshParticleSystem',
        0x351ca0:'BSBound',0x36f7a0:'NiBSBoneLODController',
        0x3327d0:('bhkHingeConstraint bhkStiffSpringConstraint '
                  'bhkPrismaticConstraint bhkLimitedHingeConstraint '
                  'bhkRagdollConstraint bhkMalleableConstraint'),
        0x39a610:'bhkConvexTransformShape',0x3340e0:'bhkTransformShape',
        0x397690:'bhkNiTriStripsShape',
        0x3af4b0:'bhkCapsuleShape bhkBoxShape bhkSphereShape bhkMultiSphereShape NiPSysBombModifier',0x333650:'bhkListShape',
        0x3365f0:'bhkRigidBody bhkRigidBodyT',0x32d410:'bhkCollisionObject',
        0x3864f0:'NiBSplineCompTransformInterpolator NiBSplineCompFloatInterpolator',
        0x32ab40:'NiBSplineData NiBSplineBasisData NiMorphData hkPackedNiTriStripsData',
        0x394ae0:'bhkMoppBvTreeShape',0x3968c0:'bhkPackedNiTriStripsShape',
        0x32ea50:'NiGeomMorpherController',
        0x3ad490:'NiTriShapeData NiTriStripsData NiPSysData',
        0x35e980:'NiBlendBoolInterpolator NiBlendTransformInterpolator NiBlendFloatInterpolator NiBlendPoint3Interpolator',
        0x37bb40:'NiPathInterpolator',0x3b0a90:('NiPSysGravityStrengthCtlr NiPSysModifierActiveCtlr '
                  'NiPSysEmitterSpeedCtlr NiPSysEmitterInitialRadiusCtlr '
                  'NiPSysEmitterLifeSpanCtlr NiPSysEmitterDeclinationCtlr'),
        0x361e10:'NiPSysSphereEmitter NiPSysCylinderEmitter NiPSysBoxEmitter BSPSysArrayEmitter',
        0x374960:'NiVisController NiAlphaController',
        0x376fa0:'NiTextureTransformController NiMaterialColorController',
        0x3e7600:'NiAmbientLight NiDirectionalLight',
        0x2fffc0:'NiSpecularProperty NiWireframeProperty NiDitherProperty',0x37acd0:'NiPoint3Interpolator',
        0x32fc90:'NiParticleSystem',0x3653c0:'NiPSysEmitterCtlr',0x380d70:'NiPSysUpdateCtlr bhkBlendController NiPSysResetOnLoopCtlr',
        0x366010:'bhkBlendCollisionObject',0x328dd0:'BSFurnitureMarker NiBooleanExtraData NiIntegerExtraData',
        0x3883e0:'NiBoolInterpolator NiFloatInterpolator',0x3adf10:'NiPSysColorModifier NiPSysColliderManager',
        0x387b70:'NiBoolTimelineInterpolator',0x2ff210:'NiTransformController',
        0x33e1a0:'NiFlipController',0x304b80:'NiControllerManager',
        0x3298f0:'NiMultiTargetTransformController',0x376b80:'NiTransformInterpolator',
        0x318910:'BSXFlags',0x2f9d50:'NiTexturingProperty'}
    entries=stream_slots(image,ins,groups,9)
    for start,target in [(0x3ad490,0x7b3ca0),(0x3b3ca0,0x7484b0)]:
        require([(m,o) for _,_,m,o in image.md.disasm_lite(image.data[start:start+5],BASE+start)]
                ==[('jmp',hex(target))],'bad geometry registration thunk')
    return entries


def stream_slots(image,ins,groups,slot):
    for entry,names in groups.items():
        for name in names.split():
            *_,store,init,methods=TYPES[name]
            table=word(image.data,store+2)-BASE
            reg=stream_receiver(name)
            require(inside(RDATA,table,max(64,4*(slot+1))) and ins(store)==('mov',f'dword ptr [{reg}], {table+BASE:#x}')
                    and tuple(word(image.data,table+4*k)-BASE for k in (0,1,7,8,15))==methods
                    and word(image.data,table+4*slot)==BASE+entry,'bad stream object slot')
    return sorted(groups)


def memory_io(image,row,ins):
    site=int(row['sourceRva'],16)
    require(site==0x30c5a4 and [ins(a) for a in (0x30eaf8,0x30eafe,0x30eb01,0x30eb03,
            0x30eb06,0x30eb0c,0x30eb11,0x30c58d,0x30c598,0x30c59a,0x30c59b,site,site+3,site+7)]==[
        ('mov','ecx, dword ptr [esi + 0x220]'),('mov','eax, dword ptr [ecx]'),('push','0'),
        ('call','dword ptr [eax + 8]'),('mov','ecx, dword ptr [esi + 0x220]'),
        ('push','0xa3c510'),('call','0x70c580'),('mov','edi, ecx'),('push','1'),('push','esi'),
        ('push','edi'),('call','dword ptr [edi + 8]'),('add','esp, 0x14'),('cmp','eax, 1')],
        'bad memory stream header write')
    require([ins(a) for a in (0x411150,0x411154,0x411156,0x411169,0x411170,0x411177)]==[
        ('mov','al, byte ptr [esp + 4]'),('test','al, al'),('je','0x811169'),
        ('mov','dword ptr [ecx + 4], 0x811070'),('mov','dword ptr [ecx + 8], 0x811090'),
        ('ret','4')],'bad memory callbacks')
    for entry,target in [(0x411070,0x7a2180),(0x411090,0x7a21c0)]:
        require([(m,o) for _,_,m,o in image.md.disasm_lite(image.data[entry:entry+20],BASE+entry)]==[
            ('mov','eax, dword ptr [esp + 0xc]'),('mov','ecx, dword ptr [esp + 8]'),
            ('push','eax'),('push','ecx'),('mov','ecx, dword ptr [esp + 0xc]'),
            ('call',hex(target)),('ret','')],'bad native memory adapter')
    return [0x411070,0x411090]


def stream_writers(image,row,ins):
    site=int(row['sourceRva'],16)
    require(site==0x31000d and [ins(a) for a in (0x30ffd1,0x30ffd6,0x30ffdd,0x30fff5,
            0x30fffb,0x30ffff,0x310001,0x310007,0x31000a,0x31000c,site,site+3,site+9,
            site+10,site+12,0x31001f)]==[
        ('mov','esi, ecx'),('call','dword ptr [eax + 0x44]'),('call','dword ptr [edx + 0x38]'),
        ('mov','eax, dword ptr [esi + 0x1f8]'),('xor','edi, edi'),('jbe','0x71001b'),
        ('mov','eax, dword ptr [esi + 0x1f0]'),('mov','ecx, dword ptr [eax + edi*4]'),
        ('mov','edx, dword ptr [ecx]'),('push','esi'),('call','dword ptr [edx + 0x28]'),
        ('mov','eax, dword ptr [esi + 0x1f8]'),('inc','edi'),('cmp','edi, eax'),
        ('jb','0x710001'),('call','dword ptr [eax + 0x4c]')],'bad object writer loop')
    return stream_slots(image,ins,{
        0x3a9e50:'NiPSysPlanarCollider',
        0x3b1390:'NiMeshPSysData',
        0x363240:'NiPSysMeshUpdateModifier',
        0x39fbe0:'BSPSysArrayEmitter',
        0x3af090:'NiPSysBombModifier',
        0x3082f0:'NiCamera',
        0x363d30:'NiMeshParticleSystem',
        0x32d420:'bhkCollisionObject',
        0x398dc0:'bhkNiTriStripsShape',0x366620:'bhkMultiSphereShape',
        0x352720:'bhkBlendController',0x310ec0:'bhkBlendCollisionObject',
        0x344190:'BSFurnitureMarker',
        0x333b40:'bhkListShape',
        0x32ef60:'NiGeomMorpherController',0x37e630:'NiMorphData',
        0x396020:'hkPackedNiTriStripsData',0x394af0:'bhkMoppBvTreeShape',
        0x396a00:'bhkPackedNiTriStripsShape',
        0x351cc0:'BSBound',0x36fe10:'NiBSBoneLODController',
        0x332810:('bhkHingeConstraint bhkStiffSpringConstraint '
                  'bhkPrismaticConstraint bhkLimitedHingeConstraint '
                  'bhkRagdollConstraint bhkMalleableConstraint'),
        0x36e6b0:'bhkRigidBodyT',
        0x39a650:'bhkConvexTransformShape',0x334120:'bhkTransformShape',
        0x3347a0:'bhkCapsuleShape bhkBoxShape bhkSphereShape',
        0x3370c0:'bhkRigidBody',
        0x2f4230:'NiSourceTexture',
        0x2fac40:'NiTexturingProperty',
        0x2fc450:'NiVertexColorProperty',
        0x2fcb60:'NiZBufferProperty',
        0x2ff220:'NiTransformController',
        0x300280:'NiMaterialProperty',
        0x302520:'NiNode',
        0x3041f0:'NiControllerManager',
        0x314400:'NiControllerSequence',
        0x318930:'BSXFlags',
        0x323d80:'NiBlendTransformInterpolator',
        0x3290f0:'NiDefaultAVObjectPalette',
        0x329df0:'NiMultiTargetTransformController',
        0x32a000:'NiStringExtraData',
        0x32a260:'NiPSysUpdateCtlr NiPSysResetOnLoopCtlr',
        0x32c080:'NiTriShape NiTriStrips',
        0x32d110:'NiAlphaProperty',
        0x32e3e0:'bhkSimpleShapePhantom',
        0x330210:'NiParticleSystem',
        0x330e90:'NiStencilProperty',
        0x331d70:'NiTriStripsData',
        0x33dd40:'NiTriShapeData',
        0x33e690:'NiFlipController',
        0x341420:'NiBillboardNode',
        0x346420:'NiAdditionalGeometryData',
        0x3476d0:'NiBinaryExtraData',
        0x35ecd0:'NiBlendFloatInterpolator',
        0x35f4b0:'NiFloatInterpolator',
        0x360f80:'NiPSysMeshEmitter',
        0x361f90:'NiPSysCylinderEmitter',
        0x3622c0:'NiPSysSphereEmitter',
        0x3625f0:'NiPSysBoxEmitter',
        0x363950:'NiPSysRotationModifier',
        0x3653f0:'NiPSysEmitterCtlr',
        0x366020:'bhkSPCollisionObject',
        0x368290:'NiSkinInstance',
        0x369c80:'NiSkinPartition',
        0x36b230:'NiSkinData',
        0x36c040:'NiPSysGravityModifier',
        0x371500:'NiPSysSpawnModifier',
        0x374970:'NiVisController NiAlphaController',
        0x3dd980:'NiSpecularProperty NiWireframeProperty NiDitherProperty',0x380bd0:'NiMaterialColorController',
        0x37ad00:'NiPoint3Interpolator',0x38a8f0:'NiBlendPoint3Interpolator',
        0x376bb0:'NiTransformInterpolator',
        0x377530:'NiTextureTransformController',
        0x377c50:'NiTextKeyExtraData',
        0x377f40:'NiStringPalette',
        0x37a580:'NiPosData',
        0x37c330:'NiPathInterpolator',
        0x382420:'NiTransformData',
        0x3838e0:'NiFloatData',
        0x384a30:'NiColorData',
        0x385e90:'NiBSplineCompTransformInterpolator',
        0x386450:'NiBSplineCompFloatInterpolator',
        0x387770:'NiBSplineData',
        0x387ad0:'NiBSplineBasisData',
        0x387b80:'NiBoolTimelineInterpolator',
        0x3885a0:'NiBoolInterpolator',
        0x388a90:'NiBoolData',
        0x38b740:'NiBlendBoolInterpolator',
        0x399df0:'bhkConvexVerticesShape',
        0x3a0a80:'BSParentVelocityModifier',
        0x3a91c0:'NiPSysPositionModifier',
        0x3aa850:'NiPSysGrowFadeModifier',
        0x3ac600:'NiPSysDragModifier',
        0x3ad7e0:'NiPSysData',
        0x3adf40:'NiPSysColorModifier NiPSysColliderManager',
        0x3ae920:'NiPSysBoundUpdateModifier',
        0x3af640:'NiPSysAgeDeathModifier',
        0x3b0aa0:('NiPSysGravityStrengthCtlr NiPSysModifierActiveCtlr '
                  'NiPSysEmitterSpeedCtlr NiPSysEmitterInitialRadiusCtlr '
                  'NiPSysEmitterLifeSpanCtlr NiPSysEmitterDeclinationCtlr'),
        0x3a2450:'NiIntegerExtraData',0x3e74a0:'NiBooleanExtraData',
        0x3e7610:'NiDirectionalLight NiAmbientLight'},10)


def stream_indices(image,row,ins):
    site=int(row['sourceRva'],16)
    require(site==0x30fe0d and [ins(a) for a in (0x30fd8e,0x30fd9d,0x30fdb4,0x30fdbf,
            0x30fdc3,0x30fdeb,0x30fdee,0x30fdfa,0x30fe03,0x30fe07,0x30fe08,0x30fe09,site,
            0x2e3bd4,0x2e3bd6,0x2e3bd7,0x2e3bd8,0x2e3bda,0x2e3c0c)]==[
        ('push','0x94'),('mov','dword ptr [esp + 0x24], 0x25'),('xor','eax, eax'),
        ('mov','byte ptr [esp + 0x2c], al'),('mov','dword ptr [esp + 0x1c], 0xa3c5a8'),
        ('call','dword ptr [edx + 4]'),('mov','edi, dword ptr [eax]'),('call','0x70d820'),
        ('mov','ecx, dword ptr [esp + 0x28]'),('push','ecx'),('push','edi'),
        ('lea','ecx, [esp + 0x24]'),('call','0x6e3b90'),('mov','eax, dword ptr [esi]'),
        ('push','ebx'),('push','edi'),('mov','ecx, esi'),('call','dword ptr [eax + 0xc]'),
        ('call','dword ptr [eax + 0xc]')],'bad type index map')
    require([ins(a) for a in (0x30ffaa,0x30e0ee,0x30e0fe,0x460f15,0x460f17,0x460f18,0x460f1a)]==[
        ('call','0x70e090'),('mov','dword ptr [edi], 0xa3c42c'),('call','0x860ee0'),
        ('mov','edx, dword ptr [esi]'),('push','edi'),('mov','ecx, esi'),
        ('call','dword ptr [edx + 0x18]')],'bad index map cleanup')
    require(word(image.data,0x63c5b4)==0x70e140 and
            word(image.data,0x63c5c0)==word(image.data,0x63c444)==0x70e050,'bad index methods')
    def decode(start,end):
        return {a-BASE:(m,x) for a,_,m,x in image.md.disasm_lite(image.data[start:end],BASE+start)}
    put=decode(0x30e140,0x30e1be)
    free=decode(0x30e050,0x30e087)
    require([put.get(a) for a in (0x30e140,0x30e145,0x30e1af,0x30e1b4,0x30e1b7,0x30e1bb)]==[
        ('mov','al, byte ptr [ecx + 0x10]'),('je','0x70e1a7'),('mov','dx, word ptr [esp + 0xc]'),
        ('mov','dword ptr [eax + 4], ecx'),('mov','word ptr [eax + 8], dx'),('ret','0xc')]
        and free.get(0x30e05a)==('mov','word ptr [esi + 8], 0')
        and free.get(0x30e078)==('mov','dword ptr [0xad7ef0], esi'),'bad pooled type index')
    return [0x30e050,0x30e140]


def triangle_indices(image,row,ins):
    site=int(row['sourceRva'],16)
    require(site==0x45019f and [ins(a) for a in (0x450183,0x450189,0x45018b,0x45018f,0x450190,
            0x450194,0x450195,0x450199,0x45019a,0x45019e,site,site+3,site+7,site+11,site+15)]==[
        ('mov','ecx, dword ptr [eax + 0x208]'),('mov','edx, dword ptr [ecx]'),
        ('lea','eax, [esp + 0x18]'),('push','eax'),('lea','eax, [esp + 0x30]'),('push','eax'),
        ('lea','eax, [esp + 0x30]'),('push','eax'),('mov','eax, dword ptr [esp + 0x40]'),
        ('push','eax'),('call','dword ptr [edx + 0x60]'),('mov','ecx, dword ptr [esp + 0x18]'),
        ('mov','edi, dword ptr [esp + 0x2c]'),('mov','eax, dword ptr [esp + 0x28]'),
        ('cmp','ax, di')],'bad triangle index dispatch')
    entries=stream_slots(image,ins,{0x33d910:'NiTriShapeData',0x331860:'NiTriStripsData'},24)
    def decode(start,end):
        return {a-BASE:(m,x) for a,_,m,x in image.md.disasm_lite(image.data[start:end],BASE+start)}
    shape=decode(0x33d910,0x33d949)
    strip=decode(0x331860,0x3318d9)
    require([shape.get(a) for a in (0x33d910,0x33d913,0x33d918,0x33d91b,0x33d92a,0x33d939,0x33d946)]==[
        ('mov','edx, dword ptr [ecx + 0x48]'),('movzx','eax, word ptr [esp + 4]'),
        ('lea','eax, [eax + eax*2]'),('mov','dx, word ptr [edx + eax*2]'),
        ('mov','dx, word ptr [edx + eax*2 + 2]'),('mov','dx, word ptr [ecx + eax*2 + 4]'),
        ('ret','0x10')],'bad list triplet')
    require([strip.get(a) for a in (0x331860,0x331864,0x331874,0x331880,0x331886,0x331898,0x33189a,
            0x3318a4,0x3318a6,0x3318b4,0x3318c7,0x3318d6)]==[
        ('mov','edx, dword ptr [ecx + 0x4c]'),('mov','ebx, dword ptr [ecx + 0x48]'),
        ('lea','eax, [esi - 2]'),('sub','ecx, eax'),('lea','edx, [edx + eax*2]'),
        ('jae','0x731880'),('test','cl, 1'),('je','0x7318b4'),
        ('mov','cx, word ptr [edx + eax*2 + 2]'),('mov','cx, word ptr [edx + eax*2]'),
        ('mov','dx, word ptr [edx + eax*2 + 4]'),('ret','0x10')],'bad strip winding')
    return entries


def face_arrays(image,row,ins):
    require(int(row['sourceRva'],16)==0x14636d and
            [ins(a) for a in (0x560aae,0x560ac3,0x560ac6,0x560ac9,0x560acc)]==[
        ('mov','esi, dword ptr [ebp + 0xc]'),('sub','dword ptr [ebp + 8], esi'),
        ('mov','ecx, dword ptr [ebp + 8]'),('call','dword ptr [ebp + 0x14]'),
        ('jmp','0x960abe')],'bad reverse array callback')
    for site,entry,count,stride,reg,offset,call in [
            (0x14636d,0x546310,'0x14','0x18','eax','0xa54',0x146385),
            (0x14638a,0x546340,'0x19','0x38','ecx','0x4dc',0x14639f),
            (0x1463a4,0x546310,'0x14','0x20','edx','0x25c',0x1463b9),
            (0x1463be,0x546280,'5','0x78','esi','4',0x1463d3)]:
        base=('add','esi, 4') if reg=='esi' else ('lea',f'{reg}, [esi + {offset}]')
        require([ins(a) for a in (site,site+5,site+7,site+9,site+(12 if reg=='esi' else 15),call)]==[
            ('push',hex(entry)),('push',count),('push',stride),base,('push',reg),('call','0x960a9e')],
            'bad face array extent')
    def ops(a,b):
        return [(m,o) for _,_,m,o in image.md.disasm_lite(image.data[a:b],BASE+a)]
    pair=[('push','0x546310'),('push','2'),('push','0x18')]
    require(ops(0x146340,0x146350)==pair+[('push','ecx'),('call','0x960a9e'),('ret','')] and
            ops(0x14629d,0x1462aa)==pair+[('lea','eax, [esi + 0x48]'),('push','eax')] and
            ops(0x1462c7,0x1462d1)==pair+[('push','esi')] and
            ops(0x1462b2,0x1462b7)==ops(0x1462ee,0x1462f3)==[('call','0x960a9e')],
            'bad nested face array cleanup')
    require(ops(0x146310,0x14633a)==[('push','esi'),('mov','esi, ecx'),
        ('mov','eax, dword ptr [esi + 0xc]'),('test','eax, eax'),('je','0x546323'),
        ('push','eax'),('call','0x401ec0'),('add','esp, 4'),
        *[('mov',f'dword ptr [esi + {off:#x}], 0') for off in (12,16,20)],
        ('pop','esi'),('ret','')],'bad face array element release')
    return [0x146280,0x146310,0x146340]


def byte_vectors(image,row,ins):
    require(int(row['sourceRva'],16)==0x14c7af and
            [ins(a) for a in (0x14c7a4,0x14c7af,0x14c7b4,0x14c7bc,0x14c7be,0x14c7c4,0x14c7c5,
                              0x14c7c8,0x14c7c9)]==[
        ('push','0x94fba0'),('push','0x54c2c0'),('push','3'),('push','0x10'),
        ('add','ecx, 0x10'),('push','ecx'),('add','eax, 0x10'),('push','eax'),('call','0x9639ca')]
        and [ins(a) for a in (0x55895c,0x558963,0x558968,0x558976,0x558978,0x55897b,
                              0x55897c,0x55897f,0x558986)]==[
        ('push','0x94fba0'),('push','0x54c2c0'),('push','3'),('push','0x10'),
        ('add','eax, 0x10'),('push','eax'),('lea','eax, [ebp - 0x48]'),('push','eax'),
        ('call','0x9639ca')],'bad byte vector copy sites')
    require([ins(a) for a in (0x5639e9,0x5639ec,0x5639ef,0x5639f2,0x5639f5,0x5639f8,0x563a15)]==[
        ('push','dword ptr [ebp + 0xc]'),('mov','ecx, dword ptr [ebp + 8]'),
        ('call','dword ptr [ebp + 0x18]'),('mov','eax, dword ptr [ebp + 0x10]'),
        ('add','dword ptr [ebp + 8], eax'),('add','dword ptr [ebp + 0xc], eax'),('ret','0x18')],
        'bad forward copy iterator')
    ops={a-BASE:(m,o) for a,_,m,o in image.md.disasm_lite(image.data[0x14c2c0:0x14c35b],0x54c2c0)}
    require([ops.get(a) for a in (0x14c2dc,0x14c2df,0x14c2e3,0x14c2f6,0x14c2f9,0x14c306,0x14c314,
            0x14c315,0x14c31e,0x14c322,0x14c328,0x14c33b,0x14c343,0x14c358)]==[
        ('mov','ebx, dword ptr [ebp + 8]'),('mov','eax, dword ptr [ebx + 4]'),('mov','esi, ecx'),
        ('mov','edi, dword ptr [ebx + 8]'),('sub','edi, eax'),('je','0x54c346'),('push','edi'),
        ('call','0x401ea0'),('lea','ecx, [eax + edi]'),('mov','dword ptr [esi + 4], eax'),
        ('mov','dword ptr [esi + 0xc], ecx'),('call','0x54bb80'),('mov','dword ptr [esi + 8], eax'),
        ('ret','4')],'bad byte vector copy constructor')
    return [0x14c2c0]


def fallback_textures(image,row,ins):
    site=int(row['sourceRva'],16)
    require(site==0x2f2eb4 and [ins(a) for a in (0x2f2e90,0x2f2e94,0x2f2e96,0x2f2e98,
            0x2f2e9a,0x2f2e9b,0x2f2ea0,0x2f2ea2,0x2f2ea4,0x2f2ea9,0x2f2eae,0x2f2eaf,
            0x2f2eb3,site,site+2,site+5)]==[
        ('mov','ecx, dword ptr [esp + 8]'),('test','ecx, ecx'),('js','0x6f2e9b'),
        ('xor','eax, eax'),('ret',''),('mov','eax, dword ptr [0xacf760]'),('test','eax, eax'),
        ('jne','0x6f2eae'),('mov','eax, 0x6f2a60'),('mov','dword ptr [0xacf760], eax'),
        ('push','ecx'),('mov','ecx, dword ptr [esp + 8]'),('push','ecx'),('call','eax'),
        ('add','esp, 8'),('ret','')],'bad fallback texture callback')
    def decode(start,end):
        return {a-BASE:(m,o) for a,_,m,o in image.md.disasm_lite(image.data[start:end],BASE+start)}
    head=decode(0x2f2a60,0x2f2aa5)
    require([head.get(a) for a in (0x2f2a60,0x2f2a64,0x2f2a66,0x2f2a6e,0x2f2a71,
            0x2f2a7a,0x2f2a81,0x2f2a89,0x2f2a8f,0x2f2a95,0x2f2a98,0x2f2a9e)]==[
        ('mov','edx, dword ptr [esp + 8]'),('mov','eax, edx'),('and','eax, 0x7fffffff'),
        ('cmp','eax, 0xa'),('jb','0x6f2a79'),('lea','esi, [eax*4 + 0xae7d8c]'),
        ('cmp','dword ptr [esi], 0'),('jne','0x6f2e02'),('lea','eax, [edx + 0x7fffffff]'),
        ('cmp','eax, 8'),('ja','0x6f2d62'),('jmp','dword ptr [eax*4 + 0x6f2e0c]')],
        'bad fallback texture selector')
    require([word(image.data,0x2f2e0c+i*4) for i in range(9)]==[
        0x6f2aa5,0x6f2b2a,0x6f2b43,0x6f2b5d,0x6f2d62,0x6f2b9a,0x6f2bdf,0x6f2c69,0x6f2cf3],
        'bad fallback texture colors')
    tail=decode(0x2f2de2,0x2f2e09)
    require([tail.get(a) for a in (0x2f2de3,0x2f2df2,0x2f2dfd,0x2f2e02)]==[
        ('push','0xae7dc0'),('call','0x6f2750'),('call','0x6ff250'),('mov','eax, dword ptr [esi]')],
        'bad fallback texture cache update')
    return [0x2f2a60]


def spline_transform(image,row,ins):
    require(int(row['sourceRva'],16)==0x323e15 and
            ins(0x323e04)==('mov','ecx, dword ptr [ecx + 0x18]') and
            ins(0x323e15)==('call','dword ptr [edx + 0x4c]') and
            ins(0x32418f)==('call','dword ptr [eax + 0x4c]'),'bad spline blend calls')
    ops={a-BASE:(m,o) for a,_,m,o in image.md.disasm_lite(image.data[0x385b70:0x385d34],0x785b70)}
    require([ops.get(a) for a in (0x385b70,0x385b7a,0x385b86,0x385b8c,0x385bf2,0x385bf5,0x385bfb,
            0x385c1f,0x385c6b,0x385cc5,0x385d31)]==[
        ('fld','dword ptr [esp + 4]'),('fld','dword ptr [ebx + 8]'),('jp','0x785be6'),
        ('lea','edx, [ebx + 0x1c]'),('fsub','dword ptr [ebx + 0xc]'),
        ('fld','dword ptr [ebx + 0x10]'),('fdivp','st(1)'),
        *[('call','0x7874d0')]*3,('ret','0xc')],'bad compressed transform update')
    path={a-BASE:(m,o) for a,_,m,o in image.md.disasm_lite(image.data[0x37c4e0:0x37c692],0x77c4e0)}
    require([path.get(a) for a in (0x37c4e0,0x37c4ea,0x37c4f5,0x37c501,0x37c568,0x37c57d,
             0x37c589,0x37c58c,0x37c5ba,0x37c5cc,0x37c664,0x37c67a,0x37c68f)]==[
        ('fld','dword ptr [esp + 4]'),('fld','dword ptr [esi + 8]'),('jp','0x77c58c'),
        ('lea','ecx, [esi + 0x4c]'),('call','0x46a300'),('call','0x46a3a0'),('ret','0xc'),
        ('mov','eax, dword ptr [esi + 0x1c]'),('call','0x77b080'),('ret','0xc'),
        ('call','0x46a300'),('call','0x46a3a0'),('ret','0xc')],'bad path transform update')
    return stream_slots(image,ins,{0x385b70:'NiBSplineCompTransformInterpolator',
                                  0x37c4e0:'NiPathInterpolator'},19)


def spline_float(image,row,ins):
    def blend(start,end):
        return {a-BASE:(m,o) for a,_,m,o in image.md.disasm_lite(image.data[start:end],BASE+start)}
    require(int(row['sourceRva'],16)==0x35ea31 and
            blend(0x35e9f0,0x35ea34).get(0x35ea31)==blend(0x35ea70,0x35eb27).get(0x35eb24)==
            ('call','dword ptr [edx + 0x5c]'),'bad float blend calls')
    ops={a-BASE:(m,o) for a,_,m,o in image.md.disasm_lite(image.data[0x386290:0x386300],0x786290)}
    require([ops.get(a) for a in (0x386297,0x3862a1,0x3862b2,0x3862b5,0x3862ba,0x3862c0,
            0x3862c3,0x3862c6,0x3862c9,0x3862d0,0x3862d4,0x3862d8,0x3862da,0x3862df,
            0x3862e5,0x3862f7,0x3862fd)]==[
        ('fld','dword ptr [esi + 8]'),('jp','0x7862b2'),('mov','eax, dword ptr [esi + 0x20]'),
        ('cmp','eax, 0xffff'),('je','0x7862ea'),('mov','edx, dword ptr [esi + 0x28]'),
        ('fsub','dword ptr [esi + 0xc]'),('mov','ecx, dword ptr [esi + 0x24]'),
        ('fld','dword ptr [esi + 0x10]'),('mov','edx, dword ptr [esi + 0x18]'),
        ('fdivp','st(1)'),('push','1'),('lea','eax, [esi + 0x1c]'),
        ('mov','ecx, dword ptr [esi + 0x14]'),('call','0x7874d0'),
        ('mov','dword ptr [esi + 8], eax'),('ret','0xc')],'bad compressed scalar update')
    return stream_slots(image,ins,{0x386290:'NiBSplineCompFloatInterpolator'},23)


def list_children(image,row,ins):
    require(int(row['sourceRva'],16)==0x3335bb and
            [ins(a) for a in (0x33355d,0x33357c,0x33358f,0x3335b1,0x3335bb,0x3335c1,
                              0x3b609e,0x3b60a5,0x3b60a8,0x3b60ba,0x3b5f4b)]==[
        ('push','0x1c'),('call','0x7b6090'),('call','dword ptr [edx + 0x20]'),
        ('call','0x7b5f40'),('call','dword ptr [eax + 0x24]'),('jb','0x7335a3'),
        ('mov','dword ptr [esi], 0xa4b0ac'),('mov','dword ptr [esi + 0x10], eax'),
        ('mov','dword ptr [esi + 0x14], eax'),('call','0x7b5f60'),
        ('mov','dword ptr [eax + edx*8 + 4], ecx')],'bad list child filter loop')
    slots=[word(image.data,0x64b0ac+4*i)-BASE for i in range(12)]
    require(slots==[0x3b5e30,0x3b5ff0,0x402360,0x3b5e80,0x4076d0,0x4073e0,
                    0x4077e0,0x1300c0,0x418730,0x3b5f00,0x3b5f20,0x3b5f30] and
            image.data[0x64b0dc:0x64b0ee]==b'hkConvexListShape\0','bad runtime shape list table')
    ops={a-BASE:(m,o) for a,_,m,o in image.md.disasm_lite(image.data[0x3b5f00:0x3b5f3e],0x7b5f00)}
    require([ops.get(a) for a in (0x3b5f04,0x3b5f07,0x3b5f08,0x3b5f0a,0x3b5f0c,0x3b5f0f,
                                 0x3b5f27,0x3b5f2a,0x3b5f37,0x3b5f3b)]==[
        ('mov','edx, dword ptr [ecx + 0x14]'),('inc','eax'),('cmp','eax, edx'),('jl','0x7b5f0f'),
        ('or','eax, 0xffffffff'),('ret','4'),('mov','eax, dword ptr [eax + ecx*8]'),
        ('ret','8'),('mov','eax, dword ptr [eax + ecx*8 + 4]'),('ret','4')],'bad shape list access')
    return sorted(slots)


def capsule_methods(image,row,ins):
    require(int(row['sourceRva'],16)==0x35e1fc and
            [ins(a) for a in (0x35e1d2,0x35e1d4,0x35e1d6,0x35e1fc,0x35e210,
                              0x3d9e8a,0x3d9e9e,0x3d9eab,0x3d9eb2,0x3d9eb8,0x3d9ebb)]==[
        ('push','0x24'),('push','0x30'),('call','dword ptr [eax + 0x10]'),
        ('call','0x7d9e80'),('call','dword ptr [edx + 0x4c]'),
        ('mov','dword ptr [eax + 0xc], ecx'),('mov','dword ptr [eax], 0xa4c088'),
        ('movaps','xmmword ptr [eax + 0x10], xmm0'),('movaps','xmmword ptr [eax + 0x20], xmm0'),
        ('mov','dword ptr [eax + 0x1c], edx'),('mov','dword ptr [eax + 0x2c], ecx')],
        'bad runtime capsule constructor')
    slots=[word(image.data,0x64c088+4*i)-BASE for i in range(13)]
    require(slots==[0x4427e0,0x3d9e40,0x402b80,0x3da890,0x406450,0x3da230,0x4064b0,
                    0x3d9e20,0x3d9f60,0x3d9ed0,0x4065a0,0x3d9f50,0x400fa0] and
            image.data[0x64c078:0x64c085]==b'CapsuleShape\0' and
            word(image.data,0x64c0bc)==0x63727454,'bad runtime capsule table')
    for slot,value in ((2,8),(12,2)):
        start=slots[slot]
        require(image.data[start:start+6]==b'\xb8'+value.to_bytes(4,'little')+b'\xc3',
                'bad capsule type or vertex count')
    return sorted(slots)


def collision_visit(image,row,ins):
    site=int(row['sourceRva'],16)
    require(site==0x3f75a and ins(site)==('mov','dword ptr [0xacf7a4], 0x4d30d0') and
            [ins(p) for p in (0x2f7959,0x2f7962,0x2f7964,0x2f797e,0x2f7980,0x2f7981,
                 0x2f7985,0x2f7986,0x2f7987,0x2f798c)]==[
                ('mov','eax, dword ptr [0xacf7a4]'),('xor','ecx, ecx'),('cmp','eax, ecx'),
                ('je','0x6f798f'),('push','eax'),('lea','eax, [esp + 0x34]'),
                ('push','eax'),('push','edi'),('call','0x6f5680'),('add','esp, 0xc')],
            'bad collision visitor registration')
    require([ins(p) for p in (0x2f568f,0x2f5694,0x2f56bb,0x2f56be,0x2f56c2,0x2f56c4,
                0x2f56c5,0x2f56c6,0x2f56c8,0x2f56fe,0x2f56ff,0x2f5700,0x2f5701)]==[
                ('call','0x498b10'),('mov','ebx, dword ptr [esp + 0x14]'),('test','eax, eax'),
                ('mov','ebp, dword ptr [esp + 0x18]'),('je','0x6f56cb'),('push','ebx'),
                ('push','eax'),('call','ebp'),('add','esp, 8'),('push','ebp'),('push','ebx'),
                ('push','eax'),('call','0x6f5680')],'bad collision visitor recursion')
    return [0xd30d0]


def extra_clones(image,row,ins):
    site=int(row['sourceRva'],16)
    require(site==0x2f250d and [ins(i) for i in (0x2f24f0,0x2f24f6,0x2f24fd,0x2f2501,
            0x2f2504,0x2f2506,0x2f2508,0x2f250a,0x2f250b,site,0x2f2514,0x2f2515)]==[
        ('mov','ecx, dword ptr [ebx + 0x10]'),('mov','esi, dword ptr [ecx + eax*4]'),
        ('mov','edx, dword ptr [esi]'),('call','dword ptr [edx + 0x50]'),('test','al, al'),
        ('je','0x6f251a'),('mov','eax, dword ptr [esi]'),('push','ebp'),('mov','ecx, esi'),
        ('call','dword ptr [eax + 0x18]'),('push','eax'),('call','0x6f1920')],
        'bad extra data clone loop')
    entries=[]
    for kind,table,start,call,copy,base_call in [
            ('String',0xa3dd68,0x32a0e0,0x5e,0x729ef0,0x329efe),
            ('Binary',0xa01e1c,0x3475e0,0x65,0x7474c0,0x3474ce),
            ('TextKey',0xa425c8,0x377af0,0x65,0x777960,0x377985)]:
        _,_,size,_,ctor,store,_,_=TYPES['Ni'+kind+'ExtraData']
        require(ins(store)==('mov',f'dword ptr [esi], {table:#x}') and
                word(image.data,table-BASE+80)==0x775f20 and
                word(image.data,table-BASE+24)==BASE+start,'bad extra data clone table')
        ops={a-BASE-start:(m,o) for a,_,m,o in image.md.disasm_lite(
             image.data[start:start+call+26],BASE+start)}
        require([ops.get(i) for i in (24,28,56,61,call-16,call-12,call-11,call-10,call,call+23)]==[
            ('push',hex(size)),('call','0x401ea0'),('call',hex(BASE+ctor)),
            ('mov',f'dword ptr [esi], {table:#x}'),('mov','eax, dword ptr [esp + 0x1c]'),
            ('push','eax'),('push','esi'),('mov','ecx, ebx'),('call',hex(copy)),('ret','4')]
            and any(a==BASE+base_call and (m,o)==('call','0x73f6a0')
                    for a,_,m,o in image.md.disasm_lite(image.data[copy-BASE:base_call+5],copy)),
            'bad extra data clone transfer')
        entries.append(start)
    return entries


# Clone, post-clone, return offset and last direct helper in the clone.
SCENE_CLONES={
    'NiPSysColliderManager':(0x3adfb0,0x3ade60,0x39,0x7ade00),
    'NiPSysPlanarCollider':(0x3a9c90,0x3a9ac0,0xc0,0x811940),
    'NiMeshPSysData':(0x3b11b0,0x3b0d70,0x5e,0x7b0cf0),
    'NiPSysMeshUpdateModifier':(0x363360,0x362c40,0x52,0x7630f0),
    'NiPSysResetOnLoopCtlr':(0x3a8a30,0x325530,0x3d,0x725450),
    'BSPSysArrayEmitter':(0x3a0330,0x3a0060,0x62,0x7a0010),
    'NiPSysBombModifier':(0x3aee60,0x3aef00,0x94,0x7a6c60),
    'NiCamera':(0x307ff0,0x2fd8e0,0x65,0x7079f0),
    'NiMeshParticleSystem':(0x3640c0,0x32fb40,0x62,0x730090),
    'BSParentVelocityModifier':(0x3a09f0,0x3a6d70,0x62,0x7a0750),
    'NiBSplineBasisData':(0x387930,0x2f11f0,0x8d,0x6f1210),
    'NiBSplineCompFloatInterpolator':(0x386300,0x2f11f0,0x94,0x785730),
    'NiBSplineCompTransformInterpolator':(0x385d40,0x2f11f0,0x97,0x784d20),
    'NiBlendBoolInterpolator':(0x38b680,0x3261d0,0x7c,0x726950),
    'NiBlendFloatInterpolator':(0x35ec10,0x3261d0,0x7c,0x726950),
    'NiBlendTransformInterpolator':(0x3243b0,0x3261d0,0x6e,0x726950),
    'NiBoolInterpolator':(0x388490,0x2f11f0,0x84,0x7882e0),
    'NiBoolTimelineInterpolator':(0x387e00,0x2f11f0,0x7b,0x7882e0),
    'NiControllerManager':(0x304d60,0x304090,0x65,0x704ae0),
    'NiDefaultAVObjectPalette':(0x329350,0x328de0,0x63,0x7b70b0),
    'NiDirectionalLight':(0x331400,0x2fd8e0,0x81,0x738410),
    'NiFlipController':(0x33e790,0x327830,0x62,0x73e340),
    'NiFloatInterpolator':(0x35f3a0,0x2f11f0,0x84,0x75f1b0),
    'NiMultiTargetTransformController':(0x329d00,0x329c10,0x78,0x729bb0),
    'NiPSysAgeDeathModifier':(0x3af540,0x3af590,0x47,0x7a6c60),
    'NiPSysBoundUpdateModifier':(0x3ae490,0x3a6d70,0x57,0x7ae070),
    'NiPSysBoxEmitter':(0x3624d0,0x361e00,0x5d,0x7dbe30),
    'NiPSysColorModifier':(0x3adc70,0x3a6d70,0x56,0x7adb90),
    'NiPSysCylinderEmitter':(0x361e90,0x361e00,0x50,0x7dbe30),
    'NiPSysData':(0x3ad590,0x2f11f0,0x44,0x7ad0e0),
    'NiPSysDragModifier':(0x3ac480,0x3a8d00,0x58,0x7a6c60),
    'NiPSysEmitterCtlr':(0x3655d0,0x3651e0,0x50,0x765140),
    'NiPSysGravityModifier':(0x36be50,0x3a8d00,0x64,0x7a6c60),
    'NiPSysEmitterSpeedCtlr':(0x3ab520,0x3b4b50,0x32,0x811f80),
    'NiPSysEmitterInitialRadiusCtlr':(0x3ab900,0x3b4b50,0x32,0x811f80),
    'NiPSysEmitterLifeSpanCtlr':(0x3ab800,0x3b4b50,0x32,0x811f80),
    'NiPSysEmitterDeclinationCtlr':(0x3abb40,0x3b4b50,0x32,0x811f80),
    'NiPSysGravityStrengthCtlr':(0x3aaaf0,0x3b4b50,0x32,0x811f80),
    'NiPSysGrowFadeModifier':(0x3aa740,0x3a6d70,0x64,0x7a6c60),
    'NiPSysMeshEmitter':(0x361480,0x361c60,0x62,0x75fdf0),
    'NiPSysModifierActiveCtlr':(0x3aa110,0x3b4b50,0x32,0x811f80),
    'NiPSysPositionModifier':(0x3a91e0,0x3a6d70,0x32,0x7a6c60),
    'NiPSysRotationModifier':(0x363730,0x3a6d70,0x2c,0x7636a0),
    'NiPSysSpawnModifier':(0x371360,0x3a6d70,0x94,0x7a6c60),
    'NiPSysSphereEmitter':(0x362200,0x361e00,0x43,0x7dbe30),
    'NiPSysUpdateCtlr':(0x3a7a20,0x325530,0x40,0x725450),
    'NiParticleSystem':(0x330520,0x32fb40,0x2f,0x730090),
    'NiPathInterpolator':(0x37c900,0x37bb10,0x64,0x77c6a0),
    'NiTextureTransformController':(0x3776c0,0x327830,0x7d,0x7bbbe0),
    'NiTransformController':(0x2ffa50,0x327830,0x6e,0x7277d0),
    'NiTransformInterpolator':(0x376cd0,0x2f11f0,0x63,0x776a40),
    'NiVisController':(0x374ae0,0x327830,0x6e,0x7bbbe0),
}


def scene_clones(image,row,ins):
    site=int(row['sourceRva'],16)
    require(site==0x2f252d and [ins(a) for a in (0x2f2521,0x2f2528,0x2f252a,0x2f252b,site,
            0x2f2530,0x2f2561,0x2f256a,0x2f13c6,0x2f13c9,0x2f13cd,0x2f13d1,0x2f13d2,0x2f13d4)]==[
        ('mov','ebx, dword ptr [ebx + 0xc]'),('mov','edx, dword ptr [ebx]'),('push','ebp'),
        ('mov','ecx, ebx'),('call','dword ptr [edx + 0x18]'),('mov','edi, eax'),
        ('mov','dword ptr [eax + 0xc], edi'),('call','dword ptr [0x9eb078]'),
        ('call','dword ptr [eax + 0x18]'),('mov','edx, dword ptr [esi]'),
        ('lea','eax, [esp + 8]'),('push','eax'),('mov','ecx, esi'),
        ('call','dword ptr [edx + 0x38]')],'bad controller clone dispatch')
    entries=set()
    for name,(clone,post,end,helper) in SCENE_CLONES.items():
        _,_,size,_,_,store,_,methods=TYPES[name]
        table=word(image.data,store+2)-BASE
        require(inside(RDATA,table,64) and inside(TEXT,clone,end+3) and inside(TEXT,post,1) and
                ins(store)==('mov',f'dword ptr [{stream_receiver(name)}], {BASE+table:#x}') and
                tuple(word(image.data,table+i*4)-BASE for i in (0,1,7,8,15))==methods and
                word(image.data,table+24)==BASE+clone and word(image.data,table+56)==BASE+post,
                'bad scene clone table '+name)
        body=list(image.md.disasm_lite(image.data[clone:clone+end+3],BASE+clone))
        calls=[(i,o) for i,(_,_,m,o) in enumerate(body) if m=='call']
        require(calls and calls[0][1]=='0x401ea0' and calls[0][0]>=2 and
                body[calls[0][0]-2][2:]==('push',hex(size)) and
                body[calls[0][0]-1][2:] in (('mov','edi, ecx'),('mov','ebx, ecx')) and
                calls[-1][1]==hex(helper) and body[-1]==(BASE+clone+end,3,'ret','4'),
                'bad scene clone allocation or transfer '+name)
        entries.update((clone,post))
    return sorted(entries)


def particle_scene(image,row,ins):
    import hashlib
    site=int(row['sourceRva'],16)
    require(site==0x300909 and [ins(i) for i in (0x3008f2,0x3008f8,0x3008fb,0x3008fd,0x3008ff,
            0x300903,0x300905,0x300906,0x300907,site,0x300912)]==[
        ('mov','eax, dword ptr [edi + 0x204]'),('mov','esi, dword ptr [eax + ebp*4]'),
        ('test','esi, esi'),('je','0x700960'),('mov','eax, dword ptr [esp + 0x14]'),
        ('mov','edx, dword ptr [esi]'),('push','ebx'),('push','eax'),('mov','ecx, esi'),
        ('call','dword ptr [edx + 0x60]'),('fld','dword ptr [esi + 0x114]')],
        'bad particle scene traversal')
    table=0x63e5b8
    end=table+40*4
    require(ins(TYPES['NiParticleSystem'][5])==('mov','dword ptr [esi], 0xa3e5b8') and
            word(image.data,end)==0x3d207325 and hashlib.sha256(image.data[table:end]).hexdigest()
            =='74986aa0a98a3a6d8a8073243a934d30ddd2f4591c76f0681eb8c138ae682897',
            'bad particle scene table')
    slots=[word(image.data,p)-BASE for p in range(table,end,4)]
    require(all(inside(TEXT,r) and r%16==0 for r in slots) and
            [slots[k] for k in (0,24,29,30)]==[0x330430,0x32f810,0x32f860,0x32fab0],
            'bad particle update slots')
    def decode(slot,length):
        start=slots[slot]
        return {v-start-BASE:(m,o) for v,_,m,o in
                image.md.disasm_lite(image.data[start:start+length],BASE+start)}
    dtor=decode(0,32)
    step=decode(24,29)
    require([dtor.get(i) for i in (3,9,14,20,27)]==[
            ('lea','ecx, [esi + 0x294]'),('call','0x72fdc0'),('lea','ecx, [esi + 0x284]'),
            ('call','0x72fec0'),('call','0x741680')] and
            [step.get(i) for i in (5,20,26)]==[('call','dword ptr [eax + 0x74]'),
            ('call','0x6fd390'),('ret','8')] and decode(29,8).get(3)==('call','0x706ab0') and
            decode(30,11).get(6)==('call','0x741880'),'bad particle update methods')
    return sorted(set(slots))


# Particle data, emitters and modifiers. Counts stop before the first
# non-code word. Use the fixed lengths even if a later word looks like code.
PARTICLE_TABLES={
    'NiPSysColliderManager':(0xa49910,23,0x0,
        '055d9a3c3efe96633869c406ab9cb1f6d70bfc1f181c0785256f4ef2243507da'),
    'NiPSysPlanarCollider':(0xa48970,22,0x78412d59,
        'ab3dfbe02996db3bd3070b70c5eba77f9f1e634cca349c164f994ca9454404d1'),
    'NiMeshPSysData':(0xa49e18,24,0x0,
        '605c4f1eaf7f61a2bfe2ce8277b6dd2511ccaaa3950016b94539fbac0a10f518'),
    'NiPSysMeshUpdateModifier':(0xa411e0,23,0x0,
        'da16544908a1b93c56fd2b999a3505fafe3fe0008168ce3b80267a41f0da9d6d'),
    'NiPSysResetOnLoopCtlr':(0xa48828,29,0x0,
        'f0b1f84b3b22fc17c6e430dc16e0d0b6b07c7621ef2273ef7ef2e16f04c98bbd'),
    'BSPSysArrayEmitter':(0xa46008,27,0x61727241,
        '9cff6cd7af20782e4603cc23568bd3bf0ad46f03523f2bbaa941948a885d6285'),
    'NiPSysBombModifier':(0xa499d8,23,0x6d6d7953,
        '85c269770817581b5403a52c1b522bcd519041a95ce1cab598d96aa56c7a980e'),
    'NiMeshParticleSystem':(0xa413d8,40,0x7af520,
        'fc58a19d403aa41dad69db51bd93b62c7656ae608618935a8ecd48b76b88a735'),
    'BSParentVelocityModifier':(0xa460b0,23,0x0,
        '5e9245664f08ed8b5380623a64b7f15a8285f55179df0d58624926841822c4fc'),
    'NiPSysAgeDeathModifier':(0xa49aa8,23,0x77617053,
        '43ccb2ae6b744aa64abe1c07525e7f1241d31b8afaaa9fcfa099044deb2a2ac6'),
    'NiPSysBoundUpdateModifier':(0xa49970,23,0x61647055,
        '39128d074f152a8b38515e888d67e7a73e95d73ad38ea0254c4e4cf863d1af09'),
    'NiPSysBoxEmitter':(0xa410c0,27,0x74706544,
        '33c45a198162f972b205a16b564184f8a1b0c28a953b294b98d9d358d0903d4a'),
    'NiPSysColorModifier':(0xa498b0,23,0x0,
        'b1135dc8e16fbbfb4f08e28af5df473373280a1c6a1bd1c059e93a54421d7916'),
    'NiPSysCylinderEmitter':(0xa40fe0,27,0x0,
        'e1cfa3d605da7c19a768cbb0731902fdce0549f5ba90a73f49b8415f100d3c5b'),
    'NiPSysData':(0xa49800,24,0x65646441,
        '6e3a231cafc9a37b1e924854a1b8614513c0983c9c83b0727abf45b7bc3c7986'),
    'NiPSysDragModifier':(0xa496f8,23,0x41f0000f,
        'b76bca690f765a5d7a0cf6e766b9754902462d9bc74d0a289415203b749c1f15'),
    'NiPSysGravityModifier':(0xa41978,23,0x3fcccccd,
        'f087df814fca4e6a31f09d56ea3c9bea055a3c16a87f35aeca59c52b4d117cd1'),
    'NiPSysGrowFadeModifier':(0xa48d70,23,0x65646146,
        'a3116f3a47846d4399353f323e817daf19b3a4efa80eb0e8a40fc5008ec9f2fa'),
    'NiPSysMeshEmitter':(0xa40e38,25,0x456b5f6d,
        'd3a73a44278da6e9aa447564201a9eb488710f8bec5e86ccf4be51b676e3d066'),
    'NiPSysPositionModifier':(0xa48908,23,0x3a83126f,
        '6fc4543098cd3eea65dc6baa98ff20585890ef5a993b52120ea7bedb4423fd61'),
    'NiPSysRotationModifier':(0xa41240,23,0x74696e49,
        '75a37e81c27b76a52328f65544a5bc100ad6b008cd01a2a2c4762e724982d8a7'),
    'NiPSysSpawnModifier':(0xa41db8,25,0x77617053,
        'f82cc7d0ec3343f032538e76114c3a6851162a95e982ccf2f15b7b23da61b387'),
    'NiPSysSphereEmitter':(0xa41050,27,0x0,
        'e63ca5cf7fa07a7a08c290e30949c5cc1d98524ae99b8f10667b125b940a7da4'),
}


def particle_methods(image,row,ins):
    import hashlib
    site=int(row['sourceRva'],16)
    require(site==0x347ed1 and [ins(p) for p in (0x347ec3,0x347ec5,0x347ec9,0x347ecb,
            0x347ece,site,0x347ed4,0x347ed7,0x347ed9)]==[
        ('mov','eax, dword ptr [esi]'),('mov','word ptr [esi + 8], cx'),('mov','ecx, esi'),
        ('mov','dword ptr [esi + 0x1c], edx'),('mov','dword ptr [esi + 0x20], ebp'),
        ('call','dword ptr [eax + 0x50]'),('test','ax, ax'),('je','0x747eed'),
        ('mov','ecx, dword ptr [esi + 0x1c]')],'bad particle count lookup')
    entries=set()
    for name,(addr,count,after,digest) in PARTICLE_TABLES.items():
        table=addr-BASE
        end=table+count*4
        store=TYPES[name][5]
        require(ins(store)==('mov',f'dword ptr [{stream_receiver(name)}], {addr:#x}') and
                inside(RDATA,table,count*4+4) and word(image.data,end)==after and
                hashlib.sha256(image.data[table:end]).hexdigest()==digest,
                'bad particle table '+name)
        slots=[word(image.data,i)-BASE for i in range(table,end,4)]
        require(all(inside(TEXT,p) and p%16==0 for p in slots) and
                tuple(slots[i] for i in (0,1,7,8,15))==TYPES[name][-1] and
                (slots[6],slots[14])==SCENE_CLONES[name][:2],'bad particle methods '+name)
        if name=='NiPSysData':
            require(slots[19:]==[0x3acfb0,0x3acfd0,0x63110,0x3ad020,0x3ad070] and
                    image.data[slots[20]:slots[20]+5]==bytes.fromhex('66 8b 41 48 c3'),
                    'bad active particle count')
        entries.update(slots)
    return sorted(entries)


def blend_rotation(image,row,ins):
    # Constructed at runtime. This subclass has no NiStream factory record.
    import hashlib
    site=int(row['sourceRva'],16)
    require(site==0x2fdc07 and [ins(a) for a in (site-9,site-5,site-3,site-2,site)]==[
        ('mov','eax, dword ptr [esp + 0x18]'),('mov','edx, dword ptr [ebx]'),
        ('push','eax'),('mov','ecx, ebx'),('call','dword ptr [edx + 0x18]')],
        'bad collision object clone dispatch')
    require([ins(a) for a in (0x310375,0x31037a,0x31037d,0x310383,0x310388,0x5ca890,
                              0x5ca895,0x5ca89a,0x5ca89f)]==[
        ('call','0x710700'),('lea','edi, [ebx + 0x28]'),('mov','dword ptr [ebx], 0xa3c5d0'),
        ('mov','ecx, 9'),('mov','esi, 0xad0b10'),('push','0xb48690'),('push','0xa3c650'),
        ('mov','ecx, 0xb48684'),('call','0x708b40')] and ins(0x31038d)[0]=='rep movsd',
        'bad blend rotation constructor or RTTI')
    t=0x63c5d0
    name=b'bhkBlendCollisionObjectAddRotation\0'
    slots=[word(image.data,t+4*i)-BASE for i in range(32)]
    require(image.data[t+128:t+128+len(name)]==name and slots[1]==0x3103a0 and
            slots[6]==0x3104e0 and word(image.data,slots[1]+1)==0xb48684 and
            hashlib.sha256(image.data[t:t+128]).hexdigest()==
            '795180e0f28bcc3a651534b118a54d0be3258d3a63a59f94c5a6789c2dcf59c2',
            'bad blend rotation table')
    body={va:(op,arg) for va,_,op,arg in
          image.md.disasm_lite(image.data[slots[6]:0x310571],BASE+slots[6])}
    require([body.get(va) for va in (0x7104fa,0x7104fe,0x71051a,0x71052c,0x710548,
                                    0x71054d,0x710550,0x710553,0x710558,0x71056e)]==[
        ('push','0x4c'),('call','0x401ea0'),('call','0x710700'),
        ('mov','dword ptr [ebx], 0xa3c5d0'),('call','0x710630'),('lea','esi, [ebp + 0x28]'),
        ('lea','edi, [ebx + 0x28]'),('mov','ecx, 9'),
        ('rep movsd','dword ptr es:[edi], dword ptr [esi]'),('ret','4')],
        'bad blend rotation clone')
    return sorted(set(slots))


# Only include callbacks with direct loads and a verified recursive visitor call.
# Slot 0 is replaced during startup. Slots 9 and 11 have no such callers.
COLLISION_VISITORS=(
    (0x2f7ac4,0x2f7ae4,1),(0x2f7b34,0x2f7b56,2),(0x2f7c29,0x2f7c4f,3),(0x2f7d74,0x2f7d96,4),
    (0x2f7de8,0x2f7e0e,5),(0x2f800e,0x2f801e,6),(0x2f7e58,0x2f7e7e,7),(0x2f7ec4,0x2f7ee4,8),
    (0x2f7a03,0x2f7a1b,10),(0x2f7d09,0x2f7d2f,12),(0x2f7baf,0x2f7bd5,13),(0x2f7c99,0x2f7cbf,14),
)


def collision_callbacks(image,row,ins):
    import hashlib
    require(int(row['sourceRva'],16)==0x2f56c6 and
            ins(0x2f56be)==('mov','ebp, dword ptr [esp + 0x18]') and
            ins(0x2f56c6)==('call','ebp'),'bad visitor callback dispatch')
    digest=hashlib.sha256()
    targets=[]
    for load,call,index in COLLISION_VISITORS:
        slot=0xacf7a4+4*index
        target=word(image.data,slot-BASE)-BASE
        require(ins(load)==('mov',f'eax, dword ptr [{slot:#x}]') and
                ins(call-7)==('push','eax') and ins(call)==('call','0x6f5680') and
                inside(TEXT,target) and target%16==0,'bad collision visitor argument')
        digest.update(image.data[load:call+5])
        targets.append(target)
    require(digest.hexdigest()=='15bb4d1dc64fd2ed3928c1cfe3489f062bf3f2080a0af67ecae9ff3d95cb651e'
            and targets==[0x2f5810,0x2f4c00,0x2f4c10,0x2f5890,0x2f4c30,0x2f4c50,
                          0x2f5900,0x2f5920,0x2f5a40,0x2f5850,0x2f59f0,0x2f5830],
            'changed collision visitor registrations')
    return sorted(targets)


def blend_accum(image,row,ins):
    import hashlib
    site=int(row['sourceRva'],16)
    require(site==0x2ff483 and [ins(r) for r in (0x2ff3ee,0x2ff3f3,0x2ff462,0x2ff467,
            0x2ff46c,site,site+5,site+6,site+8,site+9,0x2ff495,0x1088,0x10a0,0x10a2,
            0x10a4,0x10a7)]==[
        ('call','0x726440'),('mov','dword ptr [esi], 0xa3ac88'),('movzx','ebp, al'),
        ('imul','edx, edx, 0x68'),('call','0x401ea0'),('push','0x6ff310'),('push','ebp'),
        ('push','0x68'),('push','edi'),('call','0x401080'),('mov','dword ptr [esi + 0x50], edi'),
        ('mov','ebx, dword ptr [esp + 0x14]'),('mov','ecx, esi'),('call','ebx'),
        ('add','esi, ebp'),('jne','0x4010a0')],'bad accumulator array')
    verify_ni_type(image,'NiBlendAccumTransformInterpolator',ins,0x5cb460,0x2ff4b0)
    t=0x63ac88
    slots=[word(image.data,t+4*i)-BASE for i in range(43)]
    require(word(image.data,t+172)==0 and hashlib.sha256(image.data[t:t+172]).hexdigest()==
            '18e8d059390cada1ae06422ab763ecd34acd19a8e1a8791c13e7e027692f7051' and
            hashlib.sha256(image.data[0x2ff310:0x2ff3ba]).hexdigest()==
            'ade64b64c38ee5828d05c2138430238d71bedc964e44fcebc2f151ae1bdff865',
            'bad accumulator methods or element initialization')
    return sorted({0x2ff310,*slots})


def array_elements(image,row,ins):
    import hashlib
    site=int(row['sourceRva'],16)
    require(site==0x10a2 and [ins(i) for i in (0x1088,0x108d,0x1092,0x10a0,site,
            0x10a4,0x10a7,0x10ad)]==[
        ('mov','ebx, dword ptr [esp + 0x14]'),('mov','ebp, dword ptr [esp + 0x10]'),
        ('mov','esi, dword ptr [esp + 0x10]'),('mov','ecx, esi'),('call','ebx'),
        ('add','esi, ebp'),('jne','0x4010a0'),('ret','0x10')],'bad forward array constructor')
    digest=hashlib.sha256()
    for start,end,target,count,stride,base in (
            (0x270f1b,0x270f33,0x4ea260,'6',48,'ecx'),
            (0x352b85,0x352b98,0x751f60,'3',12,'ecx'),
            (0x352d5a,0x352d6c,0x751f60,'ebx',12,'ecx'),
            (0x352f56,0x352f68,0x751f60,'ebx',12,'edx'),
            (0x3b464c,0x3b465f,0x7b4450,'esi',20,'ebx'),
            (0x5424d7,0x5424e5,0x93f7a0,'esi',72,'ebp')):
        body=image.data[start:end]
        pushes=[ins(va-BASE) for va,_,op,_ in image.md.disasm_lite(body,BASE+start) if op=='push']
        require(pushes==[('push',s) for s in (hex(target),count,hex(stride),base)]
                and ins(end-5)==('call','0x401080'),'bad array element registration')
        digest.update(body)
    spans=((0xea260,0xea26b),(0x351f60,0x351f6f),(0x3b4450,0x3b446d),(0x53f7a0,0x53f7d6))
    for start,end in spans:
        digest.update(image.data[start:end])
    require(digest.hexdigest()=='b0418e200e85d64e2e11e74a4dfb128702142901ef9b2bc5a90a6cb71e9bdfda',
            'changed array setup or element initialization')
    return [start for start,_ in spans]


def constraint_factory(image,row,ins):
    import hashlib
    from tools.analyze.evidence import switch
    site=int(row['sourceRva'],16)
    require(site==0x3b557d and [ins(p) for p in (0x3b5570,0x3b577f,0x3b5789,0x3b578d,
            0x3b5792,0x3b5795,0x3b57ac,0x3b57b2)]==[
        ('mov','eax, dword ptr [esp + 4]'),('call','0x7b5570'),('test','esi, esi'),
        ('mov','edx, dword ptr [esi]'),('call','dword ptr [edx + 4]'),
        ('mov','edi, dword ptr [esi + 4]'),('call','0x732660'),('call','0x401ec0')],
        'bad constraint factory or reader')
    dispatch=switch(image.data,[(p,*ins(p)) for p in (0x3b5574,0x3b5577,site)],lambda _:False)
    require(dispatch and dispatch['count']==14 and dispatch['default']==0x3b5698 and
            dispatch['table']==0x3b569c and dispatch['byteMap'] is None,
            'bad constraint tag range')
    digest=hashlib.sha256(image.data[0x3b5570:0x3b56d4])
    entries=set()
    for tag,arm in enumerate(dispatch['targets']):
        if tag in (5,11):
            require(arm==dispatch['default'],'bad constraint fallback')
            continue
        require(0x3b5584<=arm<0x3b5698,'bad constraint branch')
        code=list(image.md.disasm_lite(image.data[arm:arm+25],BASE+arm))
        require(len(code)>=7 and code[0][2:]==('push','0x14') and
                code[1][2:]==('call','0x401ea0') and code[6][2]=='jmp',
                'bad constraint allocation')
        ctor=int(code[6][3],16)-BASE
        require(inside(TEXT,ctor,27) and image.data[ctor+20:ctor+22]==b'\xc7\x00',
                'bad constraint constructor')
        table=word(image.data,ctor+22)-BASE
        require(inside(RDATA,table,24),'invalid constraint payload table')
        digest.update(image.data[ctor:ctor+27])
        digest.update(image.data[table:table+24])
        entries.update(word(image.data,table+4*i)-BASE for i in range(6))
    require(digest.hexdigest()=='c8e1396b35f001b47db9b8192f798e5a57fda77cfaa23561008318ff6c9ac8aa',
            'changed constraint table or methods')
    return sorted(entries)


def bool_pose(image,row,ins):
    site=int(row['sourceRva'],16)
    require(site==0x36586b and [ins(r) for r in (
            0x365865,0x365867,0x365869,site,0x365871,0x365873,0x36587c,0x365888)]==[
        ('mov','eax, dword ptr [edi]'),('push','0'),('mov','ecx, edi'),
        ('call','dword ptr [eax + 0xb0]'),('test','al, al'),('je','0x765a41'),
        ('mov','edx, dword ptr [edi]'),('call','dword ptr [edx + 0x60]')],
        'bad emitter pose check')
    for name,table,sample in [('NiBoolInterpolator',0xa43d00,0x788230),
                              ('NiBoolTimelineInterpolator',0xa43c48,0x787c20)]:
        require(ins(TYPES[name][5])==('mov',f'dword ptr [esi], {table:#x}') and
                word(image.data,table-BASE+96)==sample and
                word(image.data,table-BASE+176)==0x787ff0,'bad boolean pose slot')
    operations=[(m,op) for a,n,m,op in image.md.disasm_lite(image.data[0x387ff0:0x38800b],0x787ff0)]
    require(operations==[('mov','eax, dword ptr [ecx + 0x10]'),('test','eax, eax'),
        ('je','0x787ffc'),('xor','al, al'),('ret','4'),('mov','al, byte ptr [ecx + 0xc]'),
        ('cmp','al, byte ptr [0xa45d4c]'),('setne','al'),('ret','4')]
        and image.data[0x645d4c]==2,'bad boolean pose sentinel')
    return [0x387ff0]


def transform_range(image,row,ins):
    # The original code samples the transform at each end of the interval.
    require(int(row['sourceRva'],16)==0x3283fc and
            [ins(a) for a in (0x3283ee,0x3283f0,0x3283f4,0x3283f5,0x3283f9,0x3283fa,0x3283fc,
                              0x328412,0x328421,0x32842d,0x32843c)]==[
                ('mov','eax, dword ptr [ebx]'),('lea','ecx, [esp + 0x10]'),('push','ecx'),
                ('lea','edx, [esp + 0x18]'),('push','edx'),('mov','ecx, ebx'),
                ('call','dword ptr [eax + 0x80]'),('mov','edx, dword ptr [esp + 0x14]'),
                ('call','dword ptr [eax + 0x4c]'),('mov','edx, dword ptr [esp + 0x10]'),
                ('call','dword ptr [eax + 0x4c]')],'bad transform range call')
    ops={a-BASE:(m,o) for a,_,m,o in image.md.disasm_lite(image.data[0x376190:0x37633e],0x776190)}
    require([ops.get(a) for a in (0x3761b8,0x3761c4,0x37620e,0x376223,0x3762d3,
                                   0x376310,0x37631c,0x376323,0x37632f,0x37633b)]==[
                ('mov','eax, dword ptr [edi + 0x2c]'),('movzx','edx, word ptr [eax + 0xa]'),
                ('movzx','esi, word ptr [eax + 8]'),('cmp','ecx, 4'),
                ('movzx','ecx, word ptr [eax + 0xc]'),('ret','8'),('mov','dword ptr [esi], 0'),
                ('mov','dword ptr [ebp], 0'),('ret','8'),('ret','8')],'bad transform range keys')
    stream_slots(image,ins,{0x376430:'NiTransformInterpolator'},19)
    # The cavern patrol selects a compressed transform instead of a key track.
    # The same interval reader is inherited by the compressed float type.
    spline={a-BASE:(m,o) for a,_,m,o in image.md.disasm_lite(image.data[0x3ded50:0x3ded9b],0x7ded50)}
    require(word(image.data,0x63a9dc)==0x7f7fffff and
            [spline.get(a) for a in (0x3ded50,0x3ded56,0x3ded5d,0x3ded68,0x3ded6a,0x3ded70,0x3ded7b,
                                     0x3ded7d,0x3ded83,0x3ded8a,0x3ded8d,0x3ded90,0x3ded92,0x3ded95,0x3ded98)]==[
                ('fld','dword ptr [0xa3a9dc]'),('mov','edx, dword ptr [esp + 4]'),
                ('mov','esi, dword ptr [esp + 0xc]'),('jp','0x7ded8d'),('fld','dword ptr [0xa3a9dc]'),
                ('fchs',''),('jp','0x7ded8d'),('mov','dword ptr [edx], 0'),('mov','dword ptr [esi], 0'),
                ('ret','8'),('mov','eax, dword ptr [ecx + 0xc]'),('mov','dword ptr [edx], eax'),
                ('mov','ecx, dword ptr [ecx + 0x10]'),('mov','dword ptr [esi], ecx'),('ret','8')],
            'bad spline range reader')
    stream_slots(image,ins,{0x385b70:'NiBSplineCompTransformInterpolator'},19)
    return stream_slots(image,ins,{0x376190:'NiTransformInterpolator',
        0x3ded50:'NiBSplineCompTransformInterpolator NiBSplineCompFloatInterpolator'},32)


def geometry_release(image,row,ins):
    require(int(row['sourceRva'],16)==0x34582c and
            [ins(p) for p in (0x3455c0,0x3455c2,0x3455d0,0x3455d9,0x3455dc,0x345812,0x345815,
                              0x345818,0x345827,0x345829,0x34582a,0x34582c,0x34582f,0x345830)]==[
        ('push','0x10'),('call','0x401ea0'),('mov','dword ptr [eax], 0xa3f898'),
        ('mov','dword ptr [eax + 8], ecx'),('mov','byte ptr [eax + 0xc], cl'),
        ('mov','ecx, dword ptr [esi + 0x20]'),('mov','edi, dword ptr [ecx + ebp*4]'),
        ('xor','ebx, ebx'),('mov','edx, dword ptr [edi]'),('push','ebx'),('mov','ecx, edi'),
        ('call','dword ptr [edx + 0xc]'),('push','edi'),('call','0x401ec0')] and
        word(image.data,0x63f8a4)==0x7455a0,'bad additional geometry release')
    ops=[(op,arg) for _,_,op,arg in image.md.disasm_lite(image.data[0x3455a0:0x3455bc],0x7455a0)]
    require(ops==[('mov','eax, dword ptr [esp + 4]'),('test','eax, eax'),('jne','0x7455b2'),
        ('mov','dl, byte ptr [ecx + 0xc]'),('test','dl, dl'),('je','0x7455b2'),
        ('mov','eax, dword ptr [ecx + 8]'),('push','eax'),('call','0x401ec0'),('pop','ecx'),
        ('ret','4')],'bad geometry block ownership')
    return [0x3455a0]


def sequence_poses(image,row,ins):
    require(int(row['sourceRva'],16)==0x315877 and
            [ins(p) for p in (0x315858,0x31585e,0x315861,0x315863,0x315865,0x315867,0x315876,
                              0x315877,0x315882,0x315885)]==[
        ('call','dword ptr [eax + 0x80]'),('mov','ecx, dword ptr [edi + 8]'),
        ('mov','edx, dword ptr [esi]'),('cmp','eax, ecx'),('mov','ecx, esi'),('je','0x715876'),
        ('push','ebx'),('call','dword ptr [edx + 0x90]'),('push','eax'),('call','0x714c80')],
        'bad pose interpolator call')
    methods=set()
    for name,table,target in [
            ('NiTransformController',0xa3ad38,0x6ff110),
            ('NiMultiTargetTransformController',0xa3c828,0x7297b0),
            ('NiVisController',0xa42230,0x7dda60),
            ('NiTextureTransformController',0xa42518,0x7bbb00),
            ('NiPSysEmitterCtlr',0xa41608,0x764c60),
            ('NiPSysGravityStrengthCtlr',0xa48e08,0x812170),
            ('NiFlipController',0xa3f128,0x7bbb00)]:
        require(ins(TYPES[name][5])==('mov',f'dword ptr [esi], {table:#x}') and
                word(image.data,table-BASE+144)==target,'bad pose method for '+name)
        methods.add(target-BASE)
    code={r:(op,arg) for r,_,op,arg in image.md.disasm_lite(image.data[0x2ff110:0x2ff1da],0x6ff110)}
    require([code.get(p) for p in (0x6ff129,0x6ff12d,0x6ff138,0x6ff13d,0x6ff143,0x6ff175,
                                    0x6ff183,0x6ff1ad,0x6ff1c2)]==[
        ('mov','esi, dword ptr [ecx + 0x30]'),('lea','eax, [esi + 0x118]'),('call','0x7248c0'),
        ('fld','dword ptr [esi + 0x148]'),('add','esi, 0x13c'),('push','0x38'),('call','0x401ea0'),
        ('call','0x776010'),('ret','4')],'bad local transform pose')
    return sorted(methods)


def pose_values(image,row,ins):
    require(int(row['sourceRva'],16)==0x3dda7e and
            [ins(p) for p in (0x3dda7e,0x3ddaa4,0x3bbb1e,0x3bbb44,0x412177,0x412191)]==[
        ('call','dword ptr [eax + 0xa8]'),('call','0x787fc0'),('call','dword ptr [eax + 0xa8]'),
        ('call','0x75ee40'),('call','dword ptr [eax + 0xac]'),('call','0x75ee40')],
        'bad pose value call')
    getters=[word(image.data,t+slot) for t,slot in
             ((0x642230,168),(0x642518,168),(0x63f128,168),(0x648e08,172))]
    require(getters==[0x774910,0x777270,0x73dfe0,0x7aaa50] and
            [word(image.data,0x377338+4*i) for i in range(5)]==
            [0x7772ad,0x7772cb,0x7772e9,0x7772f9,0x777318],'bad controller values')
    return sorted(p-BASE for p in getters)


def pose_counts(image,row,ins):
    require(int(row['sourceRva'],16)==0x315847 and
            [ins(p) for p in (0x315841,0x315843,0x315845,0x315847,0x31584a,0x31584d,
                              0x315869,0x31586a,0x31586d,0x315870,0x315872)]==[
        ('mov','edx, dword ptr [esi]'),('mov','ecx, esi'),('xor','ebx, ebx'),
        ('call','dword ptr [edx + 0x74]'),('test','ax, ax'),('jbe','0x7158da'),
        ('inc','ebx'),('call','dword ptr [edx + 0x74]'),('movzx','eax, ax'),
        ('cmp','ebx, eax'),('jb','0x715853')],'bad pose scan')
    tables=(0x63c828,0x641608,0x63ad38,0x642230,0x642518,0x63f128,0x648e08)
    require([word(image.data,t+116) for t in tables]==[0x729610,0x77af90]+[0x787f50]*5,
            'bad pose count slots')
    for target,value in [(0x329610,'word ptr [ecx + 0x44]'),(0x37af90,'2'),(0x387f50,'1')]:
        ops=image.md.disasm_lite(image.data[target:target+5],BASE+target)
        require([(op,arg) for _,_,op,arg in ops]==[('mov','ax, '+value),('ret','')],
                'bad pose count return')
    return [0x329610,0x37af90,0x387f50]


def save_depth(image,row,ins):
    table=0x63b050
    require(int(row['sourceRva'],16)==0x302d30 and
            [ins(p) for p in (0x302cdb,0x302ce1,0x302cff,0x302d04,0x302d22,0x302d23,
                              0x302d30,0x302d33,0x302d35,0x302d3d,0x2cd209,0x2cd210,0x2cd237)]==[
        ('cmp','dword ptr [edi + 4], 0xf'),('push','0x18'),('call','0x772b90'),
        ('mov','dword ptr [esi], 0xa3b050'),('push','edi'),('mov','ecx, esi'),
        ('call','dword ptr [edx + 0x54]'),('test','al, al'),('jne','0x702d52'),
        ('call','dword ptr [eax]'),('call','dword ptr [eax + 4]'),('cmp','eax, 0xb48428'),
        ('call','0x6d2af0')],'bad save depth factory')
    require([word(image.data,table+4*i) for i in (0,1,21)]==[0x702db0,0x702c70,0x772c60] and
            word(image.data,0x642050+84)==0x772c60 and word(image.data,0x636bf0+284)==0x6cd1f0 and
            verify_ni_type(image,'NiDepthStencilBuffer',ins,0x5ca610,0x302c70)==0xb48428,
            'bad save depth tables')
    verify_destructor(image,0x302db0,0xa3b050)
    require([(m,s) for _,_,m,s in image.md.disasm_lite(image.data[0x372c60:0x372c8e],0x772c60)]==[
        ('mov','eax, dword ptr [ecx + 0x10]'),('test','eax, eax'),('jne','0x772c89'),
        ('mov','eax, dword ptr [0xae8000]'),('test','eax, eax'),('je','0x772c89'),
        ('mov','edx, dword ptr [eax]'),('push','esi'),('mov','esi, dword ptr [esp + 8]'),
        ('push','esi'),('push','ecx'),('mov','ecx, eax'),('call','dword ptr [edx + 0x11c]'),
        ('test','al, al'),('pop','esi'),('jne','0x772c89'),('ret','4'),('mov','al, 1'),
        ('ret','4')],'bad save depth renderer call')
    return [0x302c70,0x302db0,0x372c60]


def additional_depth(image,row,ins):
    table=0x637758
    methods=[word(image.data,table+4*i)-BASE for i in range(16)]
    require(int(row['sourceRva'],16)==0x2c94d7 and
            [ins(p) for p in (0x2d2a52,0x2d2a55,0x2d2a58,0x2d2a5e,0x2c94d7,
                              0x2c94e0,0x2c94eb,0x2c950b,0x5c8070)]==[
        ('mov','dword ptr [esi + 0xc], edi'),('mov','dword ptr [esi + 0x10], edi'),
        ('mov','dword ptr [esi], 0xa37758'),('mov','dword ptr [esi + 0x14], edi'),
        ('call','dword ptr [edx + 0x10]'),('cmp','eax, 0xae6fa4'),
        ('mov','eax, dword ptr [eax + 4]'),('call','dword ptr [edx + 0x38]'),
        ('push','0xae6fa4')] and
            methods==[0x2d2f00,0x2d1fe0,0x2d1ff0,0x9ea40,0x2d2ae0]+[0x418730]*4+
                     [0x2e2710,0x2e2710,0x2d20a0,0x2d21e0,0x2d2000,0x2d20b0,0x2d23f0] and
            image.data.startswith(b'NiDX9AdditionalDepthStencilBufferData::Create>',table+64) and
            verify_ni_type(image,'NiDX9AdditionalDepthStencilBufferData',ins,0x5c8070,methods[4])==0xae7080,
            'bad additional depth table')
    verify_destructor(image,methods[0],BASE+table)
    return sorted(methods[i] for i in (0,4,12,15))


def preview_release(image,row,ins):
    require(int(row['sourceRva'],16)==0x118e5 and
            [ins(p) for p in (0x118c0,0x118ca,0x118cd,0x118d1,0x118d5,0x118dd,
                              0x118df,0x118e1,0x118e3,0x118e5,0x47ab03,0x47ab05,
                              0x47ab08,0x47ab0f,0x47ab1a,0x47ab1f)]==[
        ('call','dword ptr [ecx + 0x38]'),('call','dword ptr [edx + 8]'),
        ('mov','esi, dword ptr [esp + 0x30]'),('lea','eax, [esi + 4]'),
        ('call','dword ptr [0x9eb07c]'),('jne','0x4118e7'),('mov','edx, dword ptr [esi]'),
        ('push','1'),('mov','ecx, esi'),('call','dword ptr [edx]'),
        ('push','6'),('lea','eax, [ebp + 8]'),('push','4'),('mov','dword ptr [ebp], 0xa5a3b4'),
        ('call','0x962f5b'),('mov','dword ptr [ebp + 0x20], ebx')],'bad preview owner')
    entry=word(image.data,0x65a3b4)-BASE
    require(entry==0x47b000 and deleting_destructor(image,entry)==0x47ad80,
            'bad preview deletion')
    verify_destructor(image,entry,0xa5a3b4)
    ops={p:(op,arg) for p,_,op,arg in image.md.disasm_lite(image.data[0x47adaf:0x47ae54],0x87adaf)}
    require([ops.get(p) for p in (0x87adaf,0x87adb2,0x87adc1,0x87add5,0x87add7,0x87addd,
                                   0x87ade1,0x87ade3,0x87ae04,0x87ae34,0x87ae41,0x87ae46)]==[
        ('lea','edi, [ebp + 8]'),('mov','ebx, 6'),('call','dword ptr [0x9eb07c]'),
        ('call','dword ptr [edx]'),('mov','dword ptr [edi], 0'),('add','edi, 4'),
        ('jne','0x87adb7'),('mov','esi, dword ptr [ebp + 0x20]'),
        ('call','dword ptr [edx]'),('push','6'),('call','0x960a9e'),('push','0xb493c8')],
        'bad preview member cleanup')
    return [entry]


def texture_buffer_release(image,row,ins):
    table=0x637610
    require(int(row['sourceRva'],16)==0x372c0e and
            [ins(p) for p in (0x372bfa,0x372c02,0x372c08,0x372c0a,0x372c0c,0x372c0e,
                              0x2d24e6,0x2d24f7,0x2d24fd,0x2d2502,0x2d2508,0x5c8010)]==[
        ('lea','eax, [esi + 4]'),('jne','0x772c10'),('mov','edx, dword ptr [esi]'),
        ('push','1'),('mov','ecx, esi'),('call','dword ptr [edx]'),
        ('mov','dword ptr [esi], 0xa37610'),('mov','dword ptr [esi + 0x14], edi'),
        ('call','dword ptr [eax + 4]'),('lea','ebx, [esi + 0xc]'),
        ('call','dword ptr [ecx + 0x48]'),('push','0xae6fbc')],'bad texture buffer setup')
    destructor,getter,release=[word(image.data,table+4*i)-BASE for i in (0,4,15)]
    require((destructor,getter,release)==(0x2d2490,0x2d2480,0x2d2690) and
            image.data.startswith(b'NiDX9TextureBufferData::Create>',table+64) and
            verify_ni_type(image,'NiDX9TextureBufferData',ins,0x5c8010,getter)==0xae7088,
            'bad texture buffer type')
    require(deleting_destructor(image,destructor)==0x2d2420,'bad texture destructor')
    verify_destructor(image,destructor,BASE+table)
    for start,end in [(0x2d2420,0x2d247d),(release,release+64)]:
        ops=image.md.disasm_lite(image.data[start:end],BASE+start)
        fields=[(op,arg) for _,_,op,arg in ops if op=='call' or arg.startswith('dword ptr [esi +')]
        receiver='ecx' if start==release else 'edx'
        cleanup=[('call',f'dword ptr [{receiver} + 8]'),('mov','dword ptr [esi + 0xc], 0'),
                 ('call','0x401ec0'),('mov','dword ptr [esi + 0x10], 0')]
        texture=[('call','dword ptr [ecx + 8]'),('mov','dword ptr [esi + 0x14], 0')]
        require(fields==(cleanup+texture if start==release else
                         texture+cleanup+[('call','dword ptr [0x9eb07c]')]),'bad texture cleanup')
    return [destructor,release]


def rendered_texture_release(image,row,ins):
    require(int(row['sourceRva'],16)==0x2de4f7 and
            [ins(p) for p in (0x2de4e3,0x2de4eb,0x2de4f3,0x2de4f5,0x2de4f7,
                              0x2c62e6,0x2c62ec,0x2c62fa,0x2c6317,0x2c631a,
                              0x2c61f8,0x2c61fe,0x2c6209,0x2c6216,0x2c6227)]==[
        ('mov','ecx, dword ptr [esi + 0x10c]'),('mov','dword ptr [esi], 0xa38630'),
        ('mov','eax, dword ptr [ecx]'),('push','1'),('call','dword ptr [eax]'),
        ('mov','dword ptr [esi], 0xa36210'),('mov','dword ptr [esi + 0x60], 0'),
        ('call','0x6c60b0'),('mov','eax, dword ptr [esi + 4]'),
        ('mov','dword ptr [eax + 0x10c], esi'),('mov','dword ptr [ebp + 0x60], eax'),
        ('add','dword ptr [0xae69fc], eax'),('and','eax, 0xfffff000'),('add','eax, 0x1000'),
        ('mov','dword ptr [0xae6a00], eax')],'bad rendered texture owner')
    entry=word(image.data,0x636210)-BASE
    require(entry==0x2c63d0 and image.data.startswith(b'NiDX9RenderedTextureData::CreateSurf>',0x636238)
            and word(image.data,0x636bf0+384)==0x6cd270 and
            [ins(p) for p in (0x2cd274,0x2cd282,0x2cd288,0x2d874c,0x2d8758)]==[
        ('mov','dword ptr [eax + 0x10c], 0'),('add','ecx, 0x8c0'),('jmp','0x6e2f60'),
        ('call','dword ptr [edx + 0xe8]'),('call','dword ptr [ecx + 8]')],
        'bad rendered texture unlink')
    ops=image.md.disasm_lite(image.data[entry:entry+93],BASE+entry)
    require([(m,s) for _,_,m,s in ops]==[
        ('push','esi'),('mov','esi, ecx'),('mov','eax, dword ptr [esi + 0x60]'),
        ('mov','dword ptr [esi], 0xa36210'),('sub','dword ptr [0xae69fc], eax'),
        ('mov','ecx, dword ptr [esi + 0x60]'),('mov','eax, ecx'),('and','eax, 0xfffff000'),
        ('xor','edx, edx'),('cmp','eax, ecx'),('je','0x6c63fb'),('sub','eax, ecx'),
        ('add','eax, 0x1000'),('mov','edx, eax'),('sub','dword ptr [0xae6a00], edx'),
        ('mov','ecx, dword ptr [esi + 8]'),('mov','eax, dword ptr [esi + 4]'),
        ('mov','edx, dword ptr [ecx]'),('push','eax'),('call','dword ptr [edx + 0x180]'),
        ('mov','ecx, esi'),('call','0x6d8730'),('test','byte ptr [esp + 8], 1'),
        ('je','0x6c6427'),('push','esi'),('call','0x401ec0'),('add','esp, 4'),
        ('mov','eax, esi'),('pop','esi'),('ret','4')],'bad rendered texture deletion')
    return [entry]


def save_collision_visitor(image,row,ins):
    require(int(row['sourceRva'],16)==0xd5640 and
            [ins(p) for p in (0xd5632,0xd5638,0xd563d,0xd5640,0xd5645,0xd5649,0xd564a,
                              0xd564b,0xd5653,0xd5658,0xd565c,0x2f568f,0x2f56be,
                              0x2f56c4,0x2f56c5,0x2f56c6,0x2f56c8,0x2f56fe,0x2f5701)]==[
        ('mov','dword ptr [esi + 8], ecx'),('call','0x498b10'),
        ('mov','dword ptr [esi + 0x10], eax'),('push','0x4d0850'),
        ('lea','eax, [esp + 0x2c]'),('push','eax'),('push','edi'),
        ('mov','dword ptr [esp + 0x3c], 0xf'),('mov','byte ptr [esp + 0x38], 1'),
        ('mov','dword ptr [esp + 0x40], esi'),('call','0x6f5680'),('call','0x498b10'),
        ('mov','ebp, dword ptr [esp + 0x18]'),('push','ebx'),('push','eax'),
        ('call','ebp'),('add','esp, 8'),('push','ebp'),('call','0x6f5680')],
        'bad collision count visitor')
    ops={p-BASE:(m,s) for p,_,m,s in image.md.disasm_lite(image.data[0xd0850:0xd092d],0x4d0850)}
    require(image.data[0x5f931c:0x5f9322]==b'Arrow\0' and
            [ops.get(p) for p in (0xd085e,0xd0873,0xd0883,0xd088f,0xd089f,0xd08a4,
                                  0xd08ad,0xd08b8,0xd08e7,0xd08fd,0xd091b,0xd0924,0xd092c)]==[
        ('mov','edi, dword ptr [eax + 0xc]'),('cmp','eax, 0xadc43c'),('or','byte ptr [edi], 8'),
        ('cmp','ebp, dword ptr [edi + 0x10]'),('mov','edi, 0x9f931c'),('mov','ecx, 6'),
        ('je','0x4d0928'),('call','dword ptr [edx + 0x190]'),('push','0xb492fc'),
        ('or','byte ptr [edi], 2'),('inc','word ptr [edi + 2]'),
        ('inc','word ptr [edi + 4]'),('ret','')],'bad collision count callback')
    return [0xd0850]


def collision_visitor_batch(image,row,ins):
    require(int(row['sourceRva'],16)==0x2f56c6 and
            [ins(p) for p in (0x2f56be,0x2f56c4,0x2f56c5,0x2f56c6,0x2f56c8,
                              0x2f56fe,0x2f56ff,0x2f5700,0x2f5701)]==[
        ('mov','ebp, dword ptr [esp + 0x18]'),('push','ebx'),('push','eax'),('call','ebp'),
        ('add','esp, 8'),('push','ebp'),('push','ebx'),('push','eax'),('call','0x6f5680')],
        'bad recursive collision callback')
    targets=[]
    for start,target,tmp,delta,node,stores in [
        (0x799c4,0x798e0,'eax','4','ecx',[]),
        (0x79ae2,0x799e0,'eax','4','ecx',[]),
        (0x79c0e,0x79b10,'eax','4','ecx',[]),
        (0xd56f7,0xd0930,'edx','0x10','ebx',[
            (11,'dword ptr [esp + 0x20], 0xf'),(19,'byte ptr [esp + 0x1c], 1'),
            (24,'dword ptr [esp + 0x24], esi')]),
        (0xd5893,0xd0cb0,'ecx','0x2c','edi',[
            (11,'dword ptr [esp + 0x44], esi'),(15,'dword ptr [esp + 0x48], eax'),
            (19,'dword ptr [esp + 0x4c], ebx')]),
        (0xd815e,0xd0a90,'eax','0x40','ebp',[])]:
        call=stores[-1][0]+4 if stores else 11
        require([ins(start+i) for i in (0,5,9,10,call)]==[
            ('push',hex(BASE+target)),('lea',f'{tmp}, [esp + {delta}]'),('push',tmp),
            ('push',node),('call','0x6f5680')] and
            all(ins(start+i)==('mov',op) for i,op in stores),'bad immediate visitor argument')
        targets.append(target)
    return sorted(targets)

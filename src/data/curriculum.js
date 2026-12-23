// The whole course: ten sheets of drawings (modules).
// Each module: [id, title, level, topics, what students build, lesson slug or null, Stack & Heap modules behind it]
// Add a lesson by writing src/pages/lessons/<slug>.mdx and putting <slug> in the sixth field.
// The seventh field lists Stack & Heap (the C/C++ course) module ids; lessons link to them as "The C++ behind this".
export const LEVELS = {
  b: ['Beginner', 'Beginner'],
  i: ['Intermediate', 'Intermediate'],
  a: ['Advanced', 'Advanced'],
};

// The companion C++ course, and the modules of it that Unreal lessons point to.
export const SH_URL = 'https://naturallmgw.github.io/stack-and-heap/';
export const PM_URL = 'https://naturallmgw.github.io/play-mode/';
// id: [title, lesson slug on Stack & Heap]
export const SH = {
  f1: ['How a program gets built and run', 'c-hello'],
  f5: ['Functions and scope', 'functions-and-scope'],
  f7: ['Pointers', 'pointers'],
  f9: ['Debugging and tooling', 'debugging-and-tooling'],
  c4: ['The preprocessor', 'the-preprocessor'],
  c5: ['Multi-file programs and build tools', 'multi-file-programs'],
  c6: ['Function pointers and callbacks', 'function-pointers'],
  p1: ['From C to C++', 'cpp-refs'],
  p2: ['Classes and objects', 'classes-and-objects'],
  p3: ['RAII and smart pointers', 'raii-and-smart-pointers'],
  p4: ['Operator overloading and value types', 'operator-overloading'],
  p5: ['Inheritance and polymorphism', 'inheritance-and-polymorphism'],
  p6: ['Templates, part 1', 'templates-part-1'],
  p7: ['Containers and algorithms', 'containers-and-algorithms'],
  p9: ['Move semantics', 'move-semantics'],
  p12: ['Modern C++: 17, 20 and 23', 'modern-cpp'],
  p13: ['Concurrency in C++', 'concurrency-in-cpp'],
  p14: ['Design, testing and tooling', 'design-and-testing'],
  p15: ['Performance', 'performance'],
  k2: ['Object files and linking', 'object-files-and-linking'],
  k3: ['Memory layout of a running program', 'core-memory'],
  k5: ['How malloc works', 'how-malloc-works'],
  k8: ['The C++ object model', 'cpp-object-model'],
  k12: ['Optimisation and the compiler', 'optimisation'],
};
export const shHref = (id) => `${SH_URL}lessons/${SH[id][1]}/`;

export const T = [
{id:'a',num:'1',name:'Foundations',tag:'Start here',blurb:'Install Unreal Engine 5, learn the editor, place actors, build a first level and wire up input. Every later sheet assumes these, so start here even if you have opened Unreal before.',mods:[
['a1','Install Unreal Engine and create your first project','b','The Epic Games Launcher, choosing an engine version, project templates and settings, what is inside a project folder, starter content, saving levels, source control with Git and Git LFS from day one','A tidy third-person project with its own level, a renamed default map and its first commit','new-project',[]],
['a2','The editor: viewport, Outliner, Details and Content Browser','b','Moving around the viewport, the Outliner and Details panels, the Content Browser and folder conventions, play in editor and simulate, editor preferences, the console','A small room laid out with basic shapes, organised in folders and Outliner groups','editor-basics',[]],
['a3','Actors, components and transforms','b','What an Actor is, components and the root component, scene vs actor components, location, rotation and scale, local and world space, mobility, attaching and sockets','A street lamp actor built from components that you can place many times','actors-components',['p2']],
['a4','Building a level: modeling tools, assets and Fab','b','Blocking out with geometry and Modeling Mode, importing FBX and glTF, Fab and Quixel Megascans assets, static mesh settings, collision on meshes, snapping and grids, level instances','A blocked-out courtyard turned into a dressed scene with imported assets','building-levels',[]],
['a5','Collision, overlaps and physics','b','Collision presets and channels, block, overlap and ignore, hit and overlap events, simulating physics, mass and damping, physical materials, Chaos destruction at a glance','A bowling lane where pins fall and a trigger counts them','collision-physics',[]],
['a6','Enhanced Input','b','Input Actions and Input Mapping Contexts, value types, triggers and modifiers, adding contexts at runtime, gamepad and keyboard together, rebinding keys','A pawn you can fly with keyboard, mouse and gamepad, with a sprint you hold','enhanced-input',[]],
]},
{id:'b',num:'2',name:'Blueprints',tag:'Visual scripting',blurb:'Unreal\'s visual scripting language. You can make whole games in Blueprints, and even C++ programmers use them every day, so learn them properly before the C++ sheet.',mods:[
['b1','Your first Blueprint: events, variables and functions','b','Blueprint classes and the Event Graph, BeginPlay and Tick, exec and data wires, variables and their types, Instance Editable, functions and macros, the Construction Script','A pickup that spins, bobs, and gives points when you touch it','first-blueprint',[]],
['b2','Blueprint logic: branches, loops, arrays, structs and enums','b','Branch, Sequence, Select and Switch, For Each Loop, arrays, maps and sets, structs and enums, pure and impure nodes, local variables, reroute nodes and comments','A traffic light and a scoreboard that sorts players','blueprint-logic',[]],
['b3','Blueprint communication','i','Object references, Get Actor of Class and why to avoid it, casting, Blueprint Interfaces, Event Dispatchers, direct references set in the level, choosing between them','A switch that opens doors, lights lamps and tells a scoreboard, with no casts','blueprint-communication',[]],
['b4','Timelines, timers and moving things','b','Timelines and curves, lerping location and rotation, Set Timer by Event, delays and why they surprise you, Interp To nodes, moving platforms on splines','A sliding door, a moving platform and a countdown timer','timelines-timers',[]],
['b5','Debugging Blueprints','b','Print String and the Output Log, breakpoints and stepping, watching values, the Blueprint debugger, common errors (accessed None, infinite loops), visual logger at a glance','Find and fix five planted bugs in a broken Blueprint level','debugging-blueprints',[]],
['b6','Blueprint project: a puzzle room','i','Planning a small game, pressure plates, keys and locked doors, a simple inventory in an array, saving the solved state, polishing with sound and light','A complete escape-room level made only with Blueprints','puzzle-room',[]],
]},
{id:'c',num:'3',name:'C++ in Unreal',tag:'The engine\'s language',blurb:'How Unreal\'s C++ works: modules, reflection, the garbage collector and the macros that tie code to the editor. Plain C++ is taught on Stack & Heap; this sheet teaches Unreal\'s dialect of it.',mods:[
['c1','Setting up C++ and your first class','i','Visual Studio or Rider, the .uproject and Build.cs files, modules, adding a C++ class from the editor, Live Coding, compiling, reading compiler errors','A C++ actor that spins, editable from the Details panel','cpp-setup',['f1','c5','p2']],
['c2','Reflection: UCLASS, UPROPERTY and UFUNCTION','i','What the Unreal Header Tool does, GENERATED_BODY, property specifiers (EditAnywhere, BlueprintReadWrite, Category, meta), function specifiers, USTRUCT and UENUM','A configurable turret whose settings show in the editor','reflection',['c4','p2']],
['c3','Actors and components in C++','i','Constructors and CreateDefaultSubobject, the root component, BeginPlay, Tick and EndPlay, spawning and destroying actors, writing your own actor component','A spawner actor and a reusable rotating component','cpp-actors',['p2','p5']],
['c4','Unreal\'s own types: strings, containers and logging','i','FString, FName and FText and when to use each, TArray, TMap and TSet, algorithms, UE_LOG and log categories, on-screen messages, check and ensure','A loot table that rolls items and logs what dropped','unreal-types',['p7','p6']],
['c5','Memory: the garbage collector and pointers','a','UObject garbage collection, UPROPERTY references, TObjectPtr, TWeakObjectPtr, TSharedPtr and TUniquePtr for non-UObjects, NewObject, IsValid, why raw pointers dangle','A pool of projectiles that never leaks or crashes','garbage-collection',['p3','k3','k5']],
['c6','C++ and Blueprints together','i','BlueprintCallable and BlueprintPure, BlueprintImplementableEvent and BlueprintNativeEvent, Blueprint subclasses of C++ classes, what belongs in C++ and what in Blueprints','A C++ weapon base class that designers extend in Blueprints','cpp-and-blueprints',['p5']],
['c7','Delegates, interfaces and gameplay tags','a','Single, multicast and dynamic delegates, binding and broadcasting, UINTERFACE in C++, Gameplay Tags and tag containers, tag queries','A pressure plate that broadcasts to anything listening, filtered by tags','delegates-interfaces',['c6','p5']],
['c8','Subsystems, data assets and data tables','a','Game Instance, World and Local Player subsystems, Primary Data Assets, Data Tables from CSV, soft object references and async loading','A quest subsystem fed by a data table of quests','subsystems-data',['p7']],
['c9','Game maths: vectors, rotations and transforms','i','FVector length and normalising, the dot product for facing and field of view, the cross product for left and right, FRotator and FQuat, transforms and local versus world space, interpolation and easing, random directions in a cone','A turret that tracks the player inside its field of view, turns smoothly and leads moving targets','game-maths',[]],
['c10','Async work and multithreading','a','The game thread and why it must never wait, AsyncTask and the Tasks system, ParallelFor, thread safety with locks and atomics, sending results back to the game thread, latent Blueprint nodes, async asset loading','A heavy level scan moved off the game thread, with a latent Blueprint node that waits for the result','async-threads',[]],
]},
{id:'g',num:'4',name:'Gameplay framework',tag:'Characters and guns',blurb:'Unreal\'s ready-made game structure, then the parts nearly every game needs: third- and first-person characters, health, guns, projectiles, pickups, saving, and the Gameplay Ability System.',mods:[
['g1','GameMode, PlayerController, Pawn and friends','i','Game Mode and Game State, Player Controller and Player State, Pawn and Character, HUD, Game Instance, what lives where and why it matters for multiplayer','A game mode with a score, a round timer and a respawning player','gameplay-framework',[]],
['g2','A third-person character in C++','i','ACharacter and the Character Movement Component, spring arm and camera, Enhanced Input in C++, moving relative to the camera, jumping, sprinting and crouching','A third-person hero you drive with keyboard and gamepad','third-person-character',['p5']],
['g3','A first-person character','i','First-person camera and arms, the First Person template, looking and moving, head bob, leaning, interacting with what you look at','A first-person player with arms, sprint, crouch and head bob','first-person-character',[]],
['g4','Health, damage and death','i','A health component, ApplyDamage and TakeDamage, damage types, invulnerability, regeneration, death and respawn, fall damage','A health system that works for players, enemies and crates','health-damage',['c6']],
['g5','A hitscan gun with line traces','i','Line traces and trace channels, firing from the camera, muzzle sockets, fire rate and automatic fire, ammo and reloading, hit effects and impact decals','A rifle with automatic fire, ammo, reload and impacts','hitscan-weapons',[]],
['g6','Projectiles and explosions','i','The Projectile Movement Component, bouncing and homing, radial damage and impulses, grenades with a fuse, object pooling for projectiles','A grenade launcher and a rocket that explode with falloff damage','projectiles',[]],
['g7','Interaction, pickups and inventory','i','Interaction by trace and by overlap, an interact interface, pickups as data assets, an inventory component with stacks, using and dropping items','A player who picks up, stacks, uses and drops items','interaction-inventory',['p7']],
['g8','Saving and loading','i','USaveGame, save slots, saving player and world state, async saving, versioning save files, what not to save','Save and load with three slots, including opened doors and picked-up items','save-games',[]],
['g9','The Gameplay Ability System','a','Ability System Component, Attribute Sets, Gameplay Abilities, Gameplay Effects, cues and tags, when GAS is worth it','A dash ability and a healing potion built with GAS','gameplay-ability-system',[]],
['g10','Vehicles with Chaos','a','The Chaos Vehicles plugin, the wheeled vehicle pawn, wheels, engine torque curve and gears, suspension and tyre friction, driving input, a chase camera, surface types and a simple lap timer','A rally car with a chase camera, a handbrake, surface grip and a lap timer','vehicles',[]],
['g11','Cameras: managers, shakes and lock-on','i','The Player Camera Manager, view targets and blends, camera shakes, field of view changes, camera collision, choosing a lock-on target by angle and distance, framing two characters','A lock-on that picks the best enemy, switches targets with a flick and keeps both in frame','cameras',[]],
['g12','Physics play: grabbing, constraints and destruction','i','The Physics Handle for picking things up and throwing, physics constraints for doors, bridges and chains, the Cable component, Chaos destruction with Geometry Collections and fields','A grab-and-throw tool, a swinging rope bridge and crates that shatter','physics-play',[]],
]},
{id:'n',num:'5',name:'Characters and animation',tag:'Bring them to life',blurb:'Skeletal meshes, Animation Blueprints, montages, IK and Control Rig, Motion Matching and ragdolls: everything between a static character and one that moves like it means it.',mods:[
['n1','Skeletal meshes, the Mannequins and retargeting','i','Skeletons, skeletal meshes and physics assets, importing characters, the UE5 Mannequins, IK Rigs and the IK Retargeter, sockets for attaching weapons','A downloaded character driven by the Mannequin\'s animations','skeletal-meshes',[]],
['n2','Animation Blueprints, blend spaces and state machines','i','The AnimGraph and Event Graph, blend spaces, state machines and transitions, reading speed and direction from the pawn, layered blend per bone, thread-safe updates','A character that idles, walks, runs, jumps and lands smoothly','animation-blueprints',[]],
['n3','Montages, notifies and root motion','i','Animation montages and slots, sections and branching, anim notifies and notify states, root motion vs in-place, playing montages from C++','A three-hit melee combo with a damage window','montages',[]],
['n4','Control Rig and IK','a','Control Rig basics, two-bone IK, foot IK on slopes and stairs, hand IK on a weapon, look-at, Full Body IK at a glance','Feet that plant on stairs and hands that hold a rifle','control-rig-ik',[]],
['n5','Motion Matching','a','How Motion Matching chooses poses, the Pose Search database, schemas and channels, trajectories, the Game Animation Sample, when it beats state machines','A character moving with Motion Matching instead of a state machine','motion-matching',[]],
['n6','Ragdolls and physical animation','a','Physics assets and constraints, switching to ragdoll on death, blending physics with animation, hit reactions, getting back up','Enemies that ragdoll on death and stagger when hit','ragdolls',[]],
['n7','MetaHuman and facial animation','i','Creating a MetaHuman, adding it to a project, its body and face rigs, using your gameplay animations on it, facial animation from video or audio, performance and LODs for games','A MetaHuman guide who turns to the player and speaks a line with lip sync','metahuman',[]],
]},
{id:'i',num:'6',name:'AI',tag:'Enemies that think',blurb:'Navigation, Behavior Trees, AI Perception, EQS and StateTree, ending with an enemy that hunts, takes cover and shoots back.',mods:[
['i1','Navigation and moving AI','i','The Nav Mesh Bounds Volume, AI Controllers, AI MoveTo and MoveToActor, nav modifiers and links, dynamic navmesh, crowds and avoidance','A guard that patrols waypoints and walks around obstacles','navigation',[]],
['i2','Behavior Trees and Blackboards','i','Blackboard keys, composites (Selector, Sequence), tasks, decorators and services, aborting, writing tasks in Blueprints and C++','A guard that patrols, chases and searches where it last saw you','behavior-trees',[]],
['i3','AI Perception','i','The AI Perception component, sight, hearing and damage senses, stimuli sources, teams and affiliation, forgetting, reporting noise','A guard that sees you, hears footsteps and reacts to being shot','ai-perception',[]],
['i4','EQS: choosing where to go','a','The Environment Query System, generators, contexts and tests, scoring and filtering, running queries from Behavior Trees, debugging with the EQS testing pawn','An enemy that finds cover out of your line of sight','eqs',[]],
['i5','StateTree','a','StateTree assets, states, transitions and tasks, evaluators and conditions, StateTree vs Behavior Trees, Smart Objects at a glance','A villager that works, eats and sleeps on a schedule','state-tree',[]],
['i6','An enemy that fights back','a','Combining perception, Behavior Trees and EQS, aiming and shooting with spread, taking cover, squad tokens so they don\'t all attack at once','A squad of soldiers that flank, take cover and shoot','enemy-combat',[]],
]},
{id:'u',num:'7',name:'User interface',tag:'HUDs and menus',blurb:'UMG widgets from a first health bar to full menus, settings, inventory screens and gamepad-friendly UI with CommonUI.',mods:[
['u1','UMG and a HUD','b','Widget Blueprints, the designer and the hierarchy, anchors and scaling, progress bars and text, updating with events instead of bindings, crosshairs and hit markers','A HUD with health, ammo, a crosshair and hit markers','umg-hud',[]],
['u2','Main menu, pause menu and settings','i','A main menu level, input modes and the mouse cursor, pausing, Game User Settings for resolution and quality, volume sliders with Sound Classes, saving settings','A main menu, a pause menu and a settings screen that remembers choices','menus-settings',[]],
['u3','Inventory UI and drag and drop','i','Uniform Grid and Tile View, list item objects, tooltips, drag and drop operations, refreshing from an inventory component','A grid inventory you can rearrange by dragging','inventory-ui',[]],
['u4','CommonUI and gamepad navigation','a','The CommonUI plugin, activatable widgets and stacks, input routing, button styles, focus and navigation on gamepad, platform button icons','Menus that work the same with mouse, keyboard and gamepad','common-ui',[]],
['u5','Localisation: other languages','i','FText and LOCTEXT, String Tables, the Localization Dashboard, gathering, translating and compiling text, switching language at runtime, fonts for other scripts such as Bangla, plurals and number formats','The menu and HUD in English and Bangla, switched from the settings menu','localisation',[]],
]},
{id:'l',num:'8',name:'Look and sound',tag:'Make it beautiful',blurb:'Materials, lighting with Lumen, landscapes and procedural worlds, Niagara effects, cinematics in Sequencer and sound with MetaSounds.',mods:[
['l1','Materials','b','The Material Editor, PBR inputs (base colour, metallic, roughness, normal), textures and texture coordinates, scalar and vector parameters, blend modes','A set of materials: painted metal, wet stone and glowing glass','materials',[]],
['l2','Material instances, functions and parameters','i','Material instances and parameter overrides, dynamic material instances from Blueprint and C++, material functions, material parameter collections, layered materials','A damage glow and a dissolve effect driven by gameplay','material-instances',[]],
['l3','Lighting with Lumen','i','Directional, sky and point lights, Sky Atmosphere and Volumetric Clouds, Lumen global illumination and reflections, exposure and post process, light mobility, Virtual Shadow Maps','A courtyard lit for morning, noon and night','lighting-lumen',[]],
['l4','Landscapes, foliage, Nanite and PCG','i','Landscape sculpting and painting, landscape materials, foliage painting, Nanite meshes and when to use them, the PCG framework for scattering','A valley with grass, trees and rocks scattered by PCG','landscapes-pcg',[]],
['l5','Niagara visual effects','i','Systems, emitters and modules, spawn and update, sprites, meshes and ribbons, user parameters, spawning effects from gameplay, GPU vs CPU sims','Muzzle flash, impact sparks, a campfire and a magic trail','niagara',[]],
['l6','Sequencer and cinematics','i','Level Sequences, tracks and keys, Cine Camera Actors, camera cuts, animating actors, triggering events, playing sequences in game, Movie Render Queue','A 20-second intro cutscene that hands over to gameplay','sequencer',[]],
['l7','Audio and MetaSounds','i','Sound waves and cues, attenuation and spatialisation, sound classes and mixes, MetaSounds graphs, footsteps by physical material, music that reacts to combat','Footsteps on different floors and music that swells in combat','audio-metasounds',[]],
['l8','Render targets, post process and decals','a','Scene Capture 2D and render targets, a minimap and a security camera, post process volumes and post process materials, outlines and damage effects, decals and decal components','A minimap, a working CCTV screen and a low-health screen effect','render-targets',[]],
]},
{id:'m',num:'9',name:'Multiplayer',tag:'Play together',blurb:'Unreal has networking built in. Learn how the server stays in charge, how replication and RPCs work, and how to host and join games.',mods:[
['m1','How Unreal networking works','a','Client and server, authority and roles, listen and dedicated servers, what replicates and what does not, testing with several players in the editor, net relevancy','A level you play with two clients in the editor, seeing what each knows','networking-basics',[]],
['m2','Replication: properties, RepNotify and RPCs','a','Replicated properties and GetLifetimeReplicatedProps, RepNotify, Server, Client and NetMulticast RPCs, reliable vs unreliable, validation','A door and a score that stay in sync for every player','replication',[]],
['m3','A multiplayer character, gun and health','a','Replicated movement, firing on the server, client-side effects, replicated health and death, respawning players, cheating and how the server prevents it','Two players who can shoot each other and respawn','multiplayer-combat',[]],
['m4','Sessions, listen and dedicated servers','a','The Online Subsystem, creating, finding and joining sessions, Steam and EOS at a glance, server travel and seamless travel, building a dedicated server','A lobby where friends host and join matches','sessions-servers',[]],
]},
{id:'s',num:'10',name:'Ship it',tag:'Finish and release',blurb:'Make it fast, package it, extend the editor, and finish two capstone games that use everything on the other sheets.',mods:[
['s1','Profiling with stats and Unreal Insights','a','stat fps, unit and gpu, the GPU Visualizer, Unreal Insights traces, finding game thread, render thread and GPU costs, memory reports','A profiling report on your own level, with its three worst costs found','profiling',['p15']],
['s2','Optimisation: scalability, LODs and World Partition','a','Scalability settings, LODs and HLODs, culling, cutting Tick costs, World Partition and data layers, level streaming, texture streaming','A heavy level brought from 30 to a steady 60 frames a second','optimisation',['p15','k12']],
['s3','Packaging for Windows and Android','i','Project settings for packaging, cooking and pak files, shipping vs development builds, Android SDK setup and APKs, crash reports, store uploads at a glance','A Windows build and an Android build of your game','packaging',[]],
['s4','Plugins, editor tools and automated tests','a','Writing a plugin, Editor Utility Widgets and Blueprints, Python scripting in the editor, the Automation framework and functional tests','An editor tool that checks your level and a test that runs in CI','plugins-tools',['p14']],
['s5','Capstone 1: a third-person action game','a','Planning scope, combining character, combat, AI, UI, saving and polish into one game, playtesting and fixing','A short third-person action level from menu to boss','capstone-action',[]],
['s6','Capstone 2: a multiplayer arena','a','Networked characters and weapons, a game mode with rounds and scores, a lobby, packaging and testing with friends','A small online arena shooter for up to eight players','capstone-arena',[]],
]},
];

export const ALL = T.flatMap((t) => t.mods.map((m) => ({ id: m[0], title: m[1], lesson: m[5], track: t.id })));

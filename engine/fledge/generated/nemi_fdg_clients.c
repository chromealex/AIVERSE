#include "nemi_fdg_start.h"
// Made by tools/fledge/generate.py from engine/fledge. Do not edit.
// 32-bit ARM and x86, where only Clang has integers of this size.
#ifndef __SIZEOF_INT128__
#define __int128 _BitInt(128)
#endif
// Android has no ucontext functions. Only coroutines on 32 bits call them, and code of the engine starts none.
#if defined(__ANDROID__) && !defined(__LP64__)
#define getcontext(c) abort()
#define makecontext(...) abort()
#define swapcontext(a, b) abort()
#endif
typedef struct S_game_data_TextSpot S_game_data_TextSpot;
typedef struct S_real_Fix S_real_Fix;
typedef struct S_real_Float S_real_Float;
typedef struct S_game_rows_Doc S_game_rows_Doc;
typedef struct S_game_rows_At S_game_rows_At;
typedef struct S_game_rows_Object S_game_rows_Object;
typedef struct S_actor_hands_ActorHands S_actor_hands_ActorHands;
typedef struct S_actor_hands_ActorSaid S_actor_hands_ActorSaid;
typedef struct S_actor_screen_ScreenMark S_actor_screen_ScreenMark;
typedef struct S_actor_screen__Pen S_actor_screen__Pen;
typedef struct S_actor_screen_ScreenHand S_actor_screen_ScreenHand;
typedef struct S_actor_screen_ScreenCircle S_actor_screen_ScreenCircle;
typedef struct S_actor_screen_ScreenZone S_actor_screen_ScreenZone;
typedef struct S_actor_screen_ScreenEvent S_actor_screen_ScreenEvent;
typedef struct S_actor_screen_ScreenPanel S_actor_screen_ScreenPanel;
typedef struct S_actor_screen_ScreenWall S_actor_screen_ScreenWall;
typedef struct S_actor_screen_ScreenFeel S_actor_screen_ScreenFeel;
typedef struct S_actor_touch_TouchSpot S_actor_touch_TouchSpot;
typedef struct S_actor_touch_TouchPlayer S_actor_touch_TouchPlayer;
typedef struct S_city_deals_DealDoor S_city_deals_DealDoor;
typedef struct S_city_deals_DealWare S_city_deals_DealWare;
typedef struct S_city_deals_Deal S_city_deals_Deal;
typedef struct S_city_deals__List S_city_deals__List;
typedef struct S_ecology_page_EcologyGround S_ecology_page_EcologyGround;
typedef struct S_ecology_page_EcologyTree S_ecology_page_EcologyTree;
typedef struct S_load_plan_LoadKind S_load_plan_LoadKind;
typedef struct S_load_plan_LoadThing S_load_plan_LoadThing;
typedef struct S_lobby_LobbySeat S_lobby_LobbySeat;
typedef struct S_lobby_LobbyRoom S_lobby_LobbyRoom;
typedef struct S_city_load_CityThumb S_city_load_CityThumb;
typedef struct S_hero_duel_DuelRules S_hero_duel_DuelRules;
typedef struct S_hero_duel_DuelThumbs S_hero_duel_DuelThumbs;
typedef struct S_match_file_MatchPlaces S_match_file_MatchPlaces;
typedef struct S_match_file__Reader S_match_file__Reader;
typedef struct S_pad_cursor_PadRules S_pad_cursor_PadRules;
typedef struct S_pad_cursor_PadHand S_pad_cursor_PadHand;
typedef struct S_pad_cursor_PadSticks S_pad_cursor_PadSticks;
typedef struct S_pad_cursor_PadSaid S_pad_cursor_PadSaid;
typedef struct S_pad_cursor_PadPan S_pad_cursor_PadPan;
typedef struct S_pad_cursor_PadWay S_pad_cursor_PadWay;
typedef struct S_place_bot_PlaceBot S_place_bot_PlaceBot;
typedef struct S_place_bot_PlaceBotView S_place_bot_PlaceBotView;
typedef struct S_place_bot_PlaceBotMove S_place_bot_PlaceBotMove;
typedef struct S_place_door_PlaceHello S_place_door_PlaceHello;
typedef struct S_place_door_PlaceReply S_place_door_PlaceReply;
typedef struct S_place_door_PlaceSource S_place_door_PlaceSource;
typedef struct S_place_door_PlaceBucket S_place_door_PlaceBucket;
typedef struct S_place_link_PlaceTrip S_place_link_PlaceTrip;
typedef struct S_place_link_PlacePatience S_place_link_PlacePatience;
typedef struct S_place_link_PlaceSight S_place_link_PlaceSight;
typedef struct S_pulse_route__Row S_pulse_route__Row;
typedef struct S_pulse_route__Way S_pulse_route__Way;
typedef struct S_zip_store__Out S_zip_store__Out;
typedef struct S_city_CityTold S_city_CityTold;
typedef struct S_plugin_text_PlugPart S_plugin_text_PlugPart;
typedef struct S_plugin_text__Text S_plugin_text__Text;
typedef struct S_replica_host_ReplicaPeerCounts S_replica_host_ReplicaPeerCounts;
typedef struct S_replica_host_ReplicaMore S_replica_host_ReplicaMore;
typedef struct S_replica_layout_ReplicaValue S_replica_layout_ReplicaValue;
typedef struct S_replica_server_ReplicaThing S_replica_server_ReplicaThing;
typedef struct S_replica_server_ReplicaTrack S_replica_server_ReplicaTrack;
typedef struct S_replica_server_ReplicaSpot S_replica_server_ReplicaSpot;
typedef struct S_replica_server_ReplicaPick S_replica_server_ReplicaPick;
typedef struct S_replica_server_ReplicaRank S_replica_server_ReplicaRank;
typedef struct S_replica_server_ReplicaEvent S_replica_server_ReplicaEvent;
typedef struct S_sound_mixer_MixField S_sound_mixer_MixField;
typedef struct S_sound_space_SoundGrid S_sound_space_SoundGrid;
typedef struct S_trees_Spot S_trees_Spot;
typedef struct S_random_Pcg S_random_Pcg;
typedef struct S_places__Split S_places__Split;
typedef struct S_hero_input_HeroStick S_hero_input_HeroStick;
typedef struct S_hero_input_HeroButton S_hero_input_HeroButton;
typedef struct S_vec2 S_vec2;
typedef struct S_vec3 S_vec3;
typedef struct S_0globals S_0globals;
typedef struct { int32_t tag; } tn_enum;
struct S_vec3 { float f0; float f1; float f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_vec3) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_vec3, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_vec3, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_vec3, f2) == 8, "layout");
_Static_assert(sizeof(struct S_vec3) == 12, "layout");
#endif
struct S_game_data_TextSpot { int32_t f0; int32_t f1; int32_t f2; int32_t f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_game_data_TextSpot) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_game_data_TextSpot, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_game_data_TextSpot, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_game_data_TextSpot, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_game_data_TextSpot, f3) == 12, "layout");
_Static_assert(sizeof(struct S_game_data_TextSpot) == 16, "layout");
#endif
struct S_real_Fix { int64_t f0; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_real_Fix) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(struct S_real_Fix, f0) == 0, "layout");
_Static_assert(sizeof(struct S_real_Fix) == 8, "layout");
#endif
struct S_real_Float { double f0; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_real_Float) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(struct S_real_Float, f0) == 0, "layout");
_Static_assert(sizeof(struct S_real_Float) == 8, "layout");
#endif
struct S_game_rows_At { int32_t f0; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_game_rows_At) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(struct S_game_rows_At, f0) == 0, "layout");
_Static_assert(sizeof(struct S_game_rows_At) == 4, "layout");
#endif
struct S_actor_hands_ActorHands { int32_t f0; int32_t f1; int32_t f2; int32_t f3; int32_t f4; int32_t f5; uint8_t f6; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_actor_hands_ActorHands) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_hands_ActorHands, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_hands_ActorHands, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_hands_ActorHands, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_hands_ActorHands, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_hands_ActorHands, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_hands_ActorHands, f5) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_hands_ActorHands, f6) == 24, "layout");
_Static_assert(sizeof(struct S_actor_hands_ActorHands) == 28, "layout");
#endif
struct S_actor_hands_ActorSaid { int32_t f0; int32_t f1; int32_t f2; int32_t f3; int32_t f4; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_actor_hands_ActorSaid) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_hands_ActorSaid, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_hands_ActorSaid, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_hands_ActorSaid, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_hands_ActorSaid, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_hands_ActorSaid, f4) == 16, "layout");
_Static_assert(sizeof(struct S_actor_hands_ActorSaid) == 20, "layout");
#endif
struct S_actor_screen_ScreenMark { int32_t f0; int32_t f1; uint32_t f2; uint32_t f3; int32_t f4; int32_t f5; int32_t f6; int32_t f7; float f8; float f9; float f10; float f11; float f12; float f13; float f14; float f15; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_actor_screen_ScreenMark) + 7) / 8 == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenMark, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenMark, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenMark, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenMark, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenMark, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenMark, f5) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenMark, f6) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenMark, f7) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenMark, f8) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenMark, f9) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenMark, f10) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenMark, f11) == 44, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenMark, f12) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenMark, f13) == 52, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenMark, f14) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenMark, f15) == 60, "layout");
_Static_assert(sizeof(struct S_actor_screen_ScreenMark) == 64, "layout");
#endif
struct S_actor_screen_ScreenHand { double f0; float f1; float f2; float f3; uint8_t f4; uint8_t f5; uint8_t f6; uint8_t f7; uint8_t f8; uint8_t f9; uint8_t f10; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_actor_screen_ScreenHand) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenHand, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenHand, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenHand, f2) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenHand, f3) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenHand, f4) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenHand, f5) == 21, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenHand, f6) == 22, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenHand, f7) == 23, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenHand, f8) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenHand, f9) == 25, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenHand, f10) == 26, "layout");
_Static_assert(sizeof(struct S_actor_screen_ScreenHand) == 32, "layout");
#endif
struct S_actor_screen_ScreenCircle { double f0; double f1; double f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_actor_screen_ScreenCircle) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenCircle, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenCircle, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenCircle, f2) == 16, "layout");
_Static_assert(sizeof(struct S_actor_screen_ScreenCircle) == 24, "layout");
#endif
struct S_actor_screen_ScreenZone { double f0; double f1; double f2; double f3; S_actor_screen_ScreenCircle f4; S_actor_screen_ScreenCircle f5; S_actor_screen_ScreenCircle f6; double f7; double f8; double f9; double f10; double f11; int32_t f12; int32_t f13; int32_t f14; int32_t f15; int32_t f16; int32_t f17; int32_t f18; int32_t f19; int32_t f20; int32_t f21; int32_t f22; uint8_t f23; uint8_t f24; uint8_t f25; uint8_t f26; uint8_t f27; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_actor_screen_ScreenZone) + 7) / 8 == 25, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenZone, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenZone, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenZone, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenZone, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenZone, f4) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenZone, f5) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenZone, f6) == 80, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenZone, f7) == 104, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenZone, f8) == 112, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenZone, f9) == 120, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenZone, f10) == 128, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenZone, f11) == 136, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenZone, f12) == 144, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenZone, f13) == 148, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenZone, f14) == 152, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenZone, f15) == 156, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenZone, f16) == 160, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenZone, f17) == 164, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenZone, f18) == 168, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenZone, f19) == 172, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenZone, f20) == 176, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenZone, f21) == 180, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenZone, f22) == 184, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenZone, f23) == 188, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenZone, f24) == 189, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenZone, f25) == 190, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenZone, f26) == 191, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenZone, f27) == 192, "layout");
_Static_assert(sizeof(struct S_actor_screen_ScreenZone) == 200, "layout");
#endif
struct S_actor_screen_ScreenEvent { int32_t f0; int32_t f1; int32_t f2; int32_t f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_actor_screen_ScreenEvent) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenEvent, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenEvent, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenEvent, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenEvent, f3) == 12, "layout");
_Static_assert(sizeof(struct S_actor_screen_ScreenEvent) == 16, "layout");
#endif
struct S_actor_screen_ScreenPanel { int32_t f0; int32_t f1; int32_t f2; int32_t f3; int32_t f4; int32_t f5; int32_t f6; int32_t f7; int32_t f8; int32_t f9; int32_t f10; int32_t f11; int32_t f12; uint8_t f13; uint8_t f14; uint8_t f15; uint8_t f16; uint8_t f17; uint8_t f18; uint8_t f19; uint8_t f20; uint8_t f21; uint8_t f22; uint8_t f23; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_actor_screen_ScreenPanel) + 7) / 8 == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenPanel, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenPanel, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenPanel, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenPanel, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenPanel, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenPanel, f5) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenPanel, f6) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenPanel, f7) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenPanel, f8) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenPanel, f9) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenPanel, f10) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenPanel, f11) == 44, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenPanel, f12) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenPanel, f13) == 52, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenPanel, f14) == 53, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenPanel, f15) == 54, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenPanel, f16) == 55, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenPanel, f17) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenPanel, f18) == 57, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenPanel, f19) == 58, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenPanel, f20) == 59, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenPanel, f21) == 60, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenPanel, f22) == 61, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenPanel, f23) == 62, "layout");
_Static_assert(sizeof(struct S_actor_screen_ScreenPanel) == 64, "layout");
#endif
struct S_actor_screen_ScreenWall { double f0; double f1; float f2; float f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_actor_screen_ScreenWall) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenWall, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenWall, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenWall, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenWall, f3) == 20, "layout");
_Static_assert(sizeof(struct S_actor_screen_ScreenWall) == 24, "layout");
#endif
struct S_actor_screen_ScreenFeel { double f0; double f1; double f2; uint32_t f3; uint32_t f4; uint32_t f5; uint32_t f6; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_actor_screen_ScreenFeel) + 7) / 8 == 5, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenFeel, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenFeel, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenFeel, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenFeel, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenFeel, f4) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenFeel, f5) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen_ScreenFeel, f6) == 36, "layout");
_Static_assert(sizeof(struct S_actor_screen_ScreenFeel) == 40, "layout");
#endif
struct S_actor_touch_TouchSpot { int32_t f0; float f1; float f2; float f3; float f4; float f5; float f6; uint8_t f7; uint8_t f8; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_actor_touch_TouchSpot) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_touch_TouchSpot, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_touch_TouchSpot, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_touch_TouchSpot, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_touch_TouchSpot, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_touch_TouchSpot, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_touch_TouchSpot, f5) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_touch_TouchSpot, f6) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_touch_TouchSpot, f7) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_touch_TouchSpot, f8) == 29, "layout");
_Static_assert(sizeof(struct S_actor_touch_TouchSpot) == 32, "layout");
#endif
struct S_actor_touch_TouchPlayer { int32_t f0; float f1; uint8_t f2; uint8_t f3; uint8_t f4; uint8_t f5; uint8_t f6; uint8_t f7; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_actor_touch_TouchPlayer) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_touch_TouchPlayer, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_touch_TouchPlayer, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_touch_TouchPlayer, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_touch_TouchPlayer, f3) == 9, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_touch_TouchPlayer, f4) == 10, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_touch_TouchPlayer, f5) == 11, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_touch_TouchPlayer, f6) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_touch_TouchPlayer, f7) == 13, "layout");
_Static_assert(sizeof(struct S_actor_touch_TouchPlayer) == 16, "layout");
#endif
struct S_city_deals_DealDoor { int64_t f0; int64_t f1; int64_t f2; int64_t f3; int64_t f4; int64_t f5; int64_t f6; int64_t f7; int64_t f8; int32_t f9; int32_t f10; int32_t f11; uint8_t f12; uint8_t f13; uint8_t f14; uint8_t f15; uint8_t f16; uint8_t f17; uint8_t f18; uint8_t f19; uint8_t f20; uint8_t f21; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_city_deals_DealDoor) + 7) / 8 == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_city_deals_DealDoor, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_city_deals_DealDoor, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_city_deals_DealDoor, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_city_deals_DealDoor, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_city_deals_DealDoor, f4) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_city_deals_DealDoor, f5) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_city_deals_DealDoor, f6) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_city_deals_DealDoor, f7) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_city_deals_DealDoor, f8) == 64, "layout");
_Static_assert(__builtin_offsetof(struct S_city_deals_DealDoor, f9) == 72, "layout");
_Static_assert(__builtin_offsetof(struct S_city_deals_DealDoor, f10) == 76, "layout");
_Static_assert(__builtin_offsetof(struct S_city_deals_DealDoor, f11) == 80, "layout");
_Static_assert(__builtin_offsetof(struct S_city_deals_DealDoor, f12) == 84, "layout");
_Static_assert(__builtin_offsetof(struct S_city_deals_DealDoor, f13) == 85, "layout");
_Static_assert(__builtin_offsetof(struct S_city_deals_DealDoor, f14) == 86, "layout");
_Static_assert(__builtin_offsetof(struct S_city_deals_DealDoor, f15) == 87, "layout");
_Static_assert(__builtin_offsetof(struct S_city_deals_DealDoor, f16) == 88, "layout");
_Static_assert(__builtin_offsetof(struct S_city_deals_DealDoor, f17) == 89, "layout");
_Static_assert(__builtin_offsetof(struct S_city_deals_DealDoor, f18) == 90, "layout");
_Static_assert(__builtin_offsetof(struct S_city_deals_DealDoor, f19) == 91, "layout");
_Static_assert(__builtin_offsetof(struct S_city_deals_DealDoor, f20) == 92, "layout");
_Static_assert(__builtin_offsetof(struct S_city_deals_DealDoor, f21) == 93, "layout");
_Static_assert(sizeof(struct S_city_deals_DealDoor) == 96, "layout");
#endif
struct S_city_deals_DealWare { int64_t f0; int32_t f1; int32_t f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_city_deals_DealWare) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_city_deals_DealWare, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_city_deals_DealWare, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_city_deals_DealWare, f2) == 12, "layout");
_Static_assert(sizeof(struct S_city_deals_DealWare) == 16, "layout");
#endif
struct S_city_deals_Deal { int64_t f0; int32_t f1; int32_t f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_city_deals_Deal) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_city_deals_Deal, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_city_deals_Deal, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_city_deals_Deal, f2) == 12, "layout");
_Static_assert(sizeof(struct S_city_deals_Deal) == 16, "layout");
#endif
struct S_ecology_page_EcologyGround { int64_t f0; int64_t f1; int64_t f2; int64_t f3; int64_t f4; int64_t f5; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_ecology_page_EcologyGround) + 7) / 8 == 6, "layout");
_Static_assert(__builtin_offsetof(struct S_ecology_page_EcologyGround, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_ecology_page_EcologyGround, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_ecology_page_EcologyGround, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_ecology_page_EcologyGround, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_ecology_page_EcologyGround, f4) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_ecology_page_EcologyGround, f5) == 40, "layout");
_Static_assert(sizeof(struct S_ecology_page_EcologyGround) == 48, "layout");
#endif
struct S_ecology_page_EcologyTree { int64_t f0; int64_t f1; uint8_t f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_ecology_page_EcologyTree) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_ecology_page_EcologyTree, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_ecology_page_EcologyTree, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_ecology_page_EcologyTree, f2) == 16, "layout");
_Static_assert(sizeof(struct S_ecology_page_EcologyTree) == 24, "layout");
#endif
struct S_load_plan_LoadKind { float f0; uint8_t f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_load_plan_LoadKind) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(struct S_load_plan_LoadKind, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_load_plan_LoadKind, f1) == 4, "layout");
_Static_assert(sizeof(struct S_load_plan_LoadKind) == 8, "layout");
#endif
struct S_load_plan_LoadThing { float f0; float f1; int32_t f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_load_plan_LoadThing) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_load_plan_LoadThing, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_load_plan_LoadThing, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_load_plan_LoadThing, f2) == 8, "layout");
_Static_assert(sizeof(struct S_load_plan_LoadThing) == 12, "layout");
#endif
struct S_lobby_LobbySeat { int32_t f0; int32_t f1; uint8_t f2; uint8_t f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_lobby_LobbySeat) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_lobby_LobbySeat, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_lobby_LobbySeat, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_lobby_LobbySeat, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_lobby_LobbySeat, f3) == 9, "layout");
_Static_assert(sizeof(struct S_lobby_LobbySeat) == 12, "layout");
#endif
struct S_lobby_LobbyRoom { int32_t f0; int32_t f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_lobby_LobbyRoom) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(struct S_lobby_LobbyRoom, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_lobby_LobbyRoom, f1) == 4, "layout");
_Static_assert(sizeof(struct S_lobby_LobbyRoom) == 8, "layout");
#endif
struct S_city_load_CityThumb { uint64_t f0; int64_t f1; int32_t f2; int32_t f3; uint8_t f4; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_city_load_CityThumb) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_city_load_CityThumb, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_city_load_CityThumb, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_city_load_CityThumb, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_city_load_CityThumb, f3) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_city_load_CityThumb, f4) == 24, "layout");
_Static_assert(sizeof(struct S_city_load_CityThumb) == 32, "layout");
#endif
struct S_hero_duel_DuelRules { int32_t f0; int32_t f1; uint32_t f2; uint32_t f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_hero_duel_DuelRules) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_duel_DuelRules, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_duel_DuelRules, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_duel_DuelRules, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_duel_DuelRules, f3) == 12, "layout");
_Static_assert(sizeof(struct S_hero_duel_DuelRules) == 16, "layout");
#endif
struct S_hero_duel_DuelThumbs { uint64_t f0; uint64_t f1; int64_t f2; float f3; float f4; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_hero_duel_DuelThumbs) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_duel_DuelThumbs, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_duel_DuelThumbs, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_duel_DuelThumbs, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_duel_DuelThumbs, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_duel_DuelThumbs, f4) == 28, "layout");
_Static_assert(sizeof(struct S_hero_duel_DuelThumbs) == 32, "layout");
#endif
struct S_match_file_MatchPlaces { uint64_t f0; uint64_t f1; int32_t f2; int32_t f3; int32_t f4; int32_t f5; int32_t f6; int32_t f7; int32_t f8; int32_t f9; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_match_file_MatchPlaces) + 7) / 8 == 6, "layout");
_Static_assert(__builtin_offsetof(struct S_match_file_MatchPlaces, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_match_file_MatchPlaces, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_match_file_MatchPlaces, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_match_file_MatchPlaces, f3) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_match_file_MatchPlaces, f4) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_match_file_MatchPlaces, f5) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_match_file_MatchPlaces, f6) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_match_file_MatchPlaces, f7) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_match_file_MatchPlaces, f8) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_match_file_MatchPlaces, f9) == 44, "layout");
_Static_assert(sizeof(struct S_match_file_MatchPlaces) == 48, "layout");
#endif
struct S_pad_cursor_PadRules { float f0; float f1; float f2; float f3; float f4; int32_t f5; uint8_t f6; uint8_t f7; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_pad_cursor_PadRules) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_pad_cursor_PadRules, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_pad_cursor_PadRules, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_pad_cursor_PadRules, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_pad_cursor_PadRules, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_pad_cursor_PadRules, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_pad_cursor_PadRules, f5) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_pad_cursor_PadRules, f6) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_pad_cursor_PadRules, f7) == 25, "layout");
_Static_assert(sizeof(struct S_pad_cursor_PadRules) == 28, "layout");
#endif
struct S_pad_cursor_PadHand { float f0; float f1; float f2; float f3; int32_t f4; int32_t f5; uint8_t f6; uint8_t f7; uint8_t f8; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_pad_cursor_PadHand) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_pad_cursor_PadHand, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_pad_cursor_PadHand, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_pad_cursor_PadHand, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_pad_cursor_PadHand, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_pad_cursor_PadHand, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_pad_cursor_PadHand, f5) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_pad_cursor_PadHand, f6) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_pad_cursor_PadHand, f7) == 25, "layout");
_Static_assert(__builtin_offsetof(struct S_pad_cursor_PadHand, f8) == 26, "layout");
_Static_assert(sizeof(struct S_pad_cursor_PadHand) == 28, "layout");
#endif
struct S_pad_cursor_PadSticks { float f0; float f1; float f2; float f3; float f4; float f5; int32_t f6; int32_t f7; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_pad_cursor_PadSticks) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_pad_cursor_PadSticks, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_pad_cursor_PadSticks, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_pad_cursor_PadSticks, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_pad_cursor_PadSticks, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_pad_cursor_PadSticks, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_pad_cursor_PadSticks, f5) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_pad_cursor_PadSticks, f6) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_pad_cursor_PadSticks, f7) == 28, "layout");
_Static_assert(sizeof(struct S_pad_cursor_PadSticks) == 32, "layout");
#endif
struct S_pad_cursor_PadSaid { int32_t f0; int32_t f1; float f2; float f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_pad_cursor_PadSaid) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_pad_cursor_PadSaid, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_pad_cursor_PadSaid, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_pad_cursor_PadSaid, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_pad_cursor_PadSaid, f3) == 12, "layout");
_Static_assert(sizeof(struct S_pad_cursor_PadSaid) == 16, "layout");
#endif
struct S_pad_cursor_PadPan { float f0; float f1; int32_t f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_pad_cursor_PadPan) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_pad_cursor_PadPan, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_pad_cursor_PadPan, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_pad_cursor_PadPan, f2) == 8, "layout");
_Static_assert(sizeof(struct S_pad_cursor_PadPan) == 12, "layout");
#endif
struct S_pad_cursor_PadWay { float f0; float f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_pad_cursor_PadWay) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(struct S_pad_cursor_PadWay, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_pad_cursor_PadWay, f1) == 4, "layout");
_Static_assert(sizeof(struct S_pad_cursor_PadWay) == 8, "layout");
#endif
struct S_place_bot_PlaceBot { uint64_t f0; uint64_t f1; uint64_t f2; uint64_t f3; uint64_t f4; float f5; float f6; uint8_t f7; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_place_bot_PlaceBot) + 7) / 8 == 7, "layout");
_Static_assert(__builtin_offsetof(struct S_place_bot_PlaceBot, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_place_bot_PlaceBot, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_place_bot_PlaceBot, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_place_bot_PlaceBot, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_place_bot_PlaceBot, f4) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_place_bot_PlaceBot, f5) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_place_bot_PlaceBot, f6) == 44, "layout");
_Static_assert(__builtin_offsetof(struct S_place_bot_PlaceBot, f7) == 48, "layout");
_Static_assert(sizeof(struct S_place_bot_PlaceBot) == 56, "layout");
#endif
struct S_place_bot_PlaceBotView { S_vec3 f0; S_vec3 f1; uint8_t f2; uint8_t f3; uint8_t f4; uint8_t f5; uint8_t f6; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_place_bot_PlaceBotView) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_place_bot_PlaceBotView, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_place_bot_PlaceBotView, f1) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_place_bot_PlaceBotView, f2) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_place_bot_PlaceBotView, f3) == 25, "layout");
_Static_assert(__builtin_offsetof(struct S_place_bot_PlaceBotView, f4) == 26, "layout");
_Static_assert(__builtin_offsetof(struct S_place_bot_PlaceBotView, f5) == 27, "layout");
_Static_assert(__builtin_offsetof(struct S_place_bot_PlaceBotView, f6) == 28, "layout");
_Static_assert(sizeof(struct S_place_bot_PlaceBotView) == 32, "layout");
#endif
struct S_place_bot_PlaceBotMove { float f0; uint8_t f1; uint8_t f2; uint8_t f3; uint8_t f4; uint8_t f5; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_place_bot_PlaceBotMove) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_place_bot_PlaceBotMove, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_place_bot_PlaceBotMove, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_place_bot_PlaceBotMove, f2) == 5, "layout");
_Static_assert(__builtin_offsetof(struct S_place_bot_PlaceBotMove, f3) == 6, "layout");
_Static_assert(__builtin_offsetof(struct S_place_bot_PlaceBotMove, f4) == 7, "layout");
_Static_assert(__builtin_offsetof(struct S_place_bot_PlaceBotMove, f5) == 8, "layout");
_Static_assert(sizeof(struct S_place_bot_PlaceBotMove) == 12, "layout");
#endif
struct S_place_door_PlaceHello { int32_t f0; int32_t f1; int32_t f2; uint8_t f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_place_door_PlaceHello) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_place_door_PlaceHello, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_place_door_PlaceHello, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_place_door_PlaceHello, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_place_door_PlaceHello, f3) == 12, "layout");
_Static_assert(sizeof(struct S_place_door_PlaceHello) == 16, "layout");
#endif
struct S_place_door_PlaceReply { int32_t f0; int32_t f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_place_door_PlaceReply) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(struct S_place_door_PlaceReply, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_place_door_PlaceReply, f1) == 4, "layout");
_Static_assert(sizeof(struct S_place_door_PlaceReply) == 8, "layout");
#endif
struct S_place_door_PlaceSource { int32_t f0; int32_t f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_place_door_PlaceSource) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(struct S_place_door_PlaceSource, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_place_door_PlaceSource, f1) == 4, "layout");
_Static_assert(sizeof(struct S_place_door_PlaceSource) == 8, "layout");
#endif
struct S_place_door_PlaceBucket { double f0; uint64_t f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_place_door_PlaceBucket) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_place_door_PlaceBucket, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_place_door_PlaceBucket, f1) == 8, "layout");
_Static_assert(sizeof(struct S_place_door_PlaceBucket) == 16, "layout");
#endif
struct S_place_link_PlaceTrip { uint64_t f0; uint64_t f1; uint64_t f2; uint64_t f3; uint64_t f4; uint64_t f5; uint64_t f6; uint32_t f7; uint32_t f8; uint32_t f9; uint32_t f10; uint32_t f11; uint32_t f12; uint32_t f13; uint32_t f14; uint32_t f15; int32_t f16; uint8_t f17; uint8_t f18; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_place_link_PlaceTrip) + 7) / 8 == 13, "layout");
_Static_assert(__builtin_offsetof(struct S_place_link_PlaceTrip, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_place_link_PlaceTrip, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_place_link_PlaceTrip, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_place_link_PlaceTrip, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_place_link_PlaceTrip, f4) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_place_link_PlaceTrip, f5) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_place_link_PlaceTrip, f6) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_place_link_PlaceTrip, f7) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_place_link_PlaceTrip, f8) == 60, "layout");
_Static_assert(__builtin_offsetof(struct S_place_link_PlaceTrip, f9) == 64, "layout");
_Static_assert(__builtin_offsetof(struct S_place_link_PlaceTrip, f10) == 68, "layout");
_Static_assert(__builtin_offsetof(struct S_place_link_PlaceTrip, f11) == 72, "layout");
_Static_assert(__builtin_offsetof(struct S_place_link_PlaceTrip, f12) == 76, "layout");
_Static_assert(__builtin_offsetof(struct S_place_link_PlaceTrip, f13) == 80, "layout");
_Static_assert(__builtin_offsetof(struct S_place_link_PlaceTrip, f14) == 84, "layout");
_Static_assert(__builtin_offsetof(struct S_place_link_PlaceTrip, f15) == 88, "layout");
_Static_assert(__builtin_offsetof(struct S_place_link_PlaceTrip, f16) == 92, "layout");
_Static_assert(__builtin_offsetof(struct S_place_link_PlaceTrip, f17) == 96, "layout");
_Static_assert(__builtin_offsetof(struct S_place_link_PlaceTrip, f18) == 97, "layout");
_Static_assert(sizeof(struct S_place_link_PlaceTrip) == 104, "layout");
#endif
struct S_place_link_PlacePatience { uint32_t f0; uint32_t f1; uint32_t f2; uint32_t f3; uint32_t f4; uint32_t f5; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_place_link_PlacePatience) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_place_link_PlacePatience, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_place_link_PlacePatience, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_place_link_PlacePatience, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_place_link_PlacePatience, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_place_link_PlacePatience, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_place_link_PlacePatience, f5) == 20, "layout");
_Static_assert(sizeof(struct S_place_link_PlacePatience) == 24, "layout");
#endif
struct S_place_link_PlaceSight { uint64_t f0; uint32_t f1; uint8_t f2; uint8_t f3; uint8_t f4; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_place_link_PlaceSight) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_place_link_PlaceSight, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_place_link_PlaceSight, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_place_link_PlaceSight, f2) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_place_link_PlaceSight, f3) == 13, "layout");
_Static_assert(__builtin_offsetof(struct S_place_link_PlaceSight, f4) == 14, "layout");
_Static_assert(sizeof(struct S_place_link_PlaceSight) == 16, "layout");
#endif
struct S_city_CityTold { uint64_t f0; int32_t f1; int32_t f2; int32_t f3; int32_t f4; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_city_CityTold) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_city_CityTold, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_city_CityTold, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_city_CityTold, f2) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_city_CityTold, f3) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_city_CityTold, f4) == 20, "layout");
_Static_assert(sizeof(struct S_city_CityTold) == 24, "layout");
#endif
struct S_plugin_text_PlugPart { int32_t f0; int32_t f1; int32_t f2; int32_t f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_plugin_text_PlugPart) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_plugin_text_PlugPart, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_plugin_text_PlugPart, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_plugin_text_PlugPart, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_plugin_text_PlugPart, f3) == 12, "layout");
_Static_assert(sizeof(struct S_plugin_text_PlugPart) == 16, "layout");
#endif
struct S_replica_host_ReplicaPeerCounts { uint64_t f0; uint64_t f1; uint64_t f2; uint64_t f3; uint64_t f4; int32_t f5; int32_t f6; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_replica_host_ReplicaPeerCounts) + 7) / 8 == 6, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_host_ReplicaPeerCounts, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_host_ReplicaPeerCounts, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_host_ReplicaPeerCounts, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_host_ReplicaPeerCounts, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_host_ReplicaPeerCounts, f4) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_host_ReplicaPeerCounts, f5) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_host_ReplicaPeerCounts, f6) == 44, "layout");
_Static_assert(sizeof(struct S_replica_host_ReplicaPeerCounts) == 48, "layout");
#endif
struct S_replica_host_ReplicaMore { uint64_t f0; uint64_t f1; uint64_t f2; int32_t f3; int32_t f4; uint8_t f5; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_replica_host_ReplicaMore) + 7) / 8 == 5, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_host_ReplicaMore, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_host_ReplicaMore, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_host_ReplicaMore, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_host_ReplicaMore, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_host_ReplicaMore, f4) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_host_ReplicaMore, f5) == 32, "layout");
_Static_assert(sizeof(struct S_replica_host_ReplicaMore) == 40, "layout");
#endif
struct S_replica_layout_ReplicaValue { int64_t f0; float f1; float f2; float f3; float f4; int32_t f5; int32_t f6; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_replica_layout_ReplicaValue) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_layout_ReplicaValue, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_layout_ReplicaValue, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_layout_ReplicaValue, f2) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_layout_ReplicaValue, f3) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_layout_ReplicaValue, f4) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_layout_ReplicaValue, f5) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_layout_ReplicaValue, f6) == 28, "layout");
_Static_assert(sizeof(struct S_replica_layout_ReplicaValue) == 32, "layout");
#endif
struct S_replica_server_ReplicaThing { uint64_t f0; float f1; float f2; float f3; float f4; float f5; int32_t f6; int32_t f7; int32_t f8; int32_t f9; uint8_t f10; uint8_t f11; uint8_t f12; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_replica_server_ReplicaThing) + 7) / 8 == 6, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaThing, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaThing, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaThing, f2) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaThing, f3) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaThing, f4) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaThing, f5) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaThing, f6) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaThing, f7) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaThing, f8) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaThing, f9) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaThing, f10) == 44, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaThing, f11) == 45, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaThing, f12) == 46, "layout");
_Static_assert(sizeof(struct S_replica_server_ReplicaThing) == 48, "layout");
#endif
struct S_replica_server_ReplicaTrack { uint64_t f0; uint64_t f1; float f2; float f3; int32_t f4; int32_t f5; uint32_t f6; int32_t f7; int32_t f8; int32_t f9; uint8_t f10; uint8_t f11; uint8_t f12; uint8_t f13; uint8_t f14; uint8_t f15; uint8_t f16; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_replica_server_ReplicaTrack) + 7) / 8 == 7, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaTrack, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaTrack, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaTrack, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaTrack, f3) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaTrack, f4) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaTrack, f5) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaTrack, f6) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaTrack, f7) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaTrack, f8) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaTrack, f9) == 44, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaTrack, f10) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaTrack, f11) == 49, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaTrack, f12) == 50, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaTrack, f13) == 51, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaTrack, f14) == 52, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaTrack, f15) == 53, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaTrack, f16) == 54, "layout");
_Static_assert(sizeof(struct S_replica_server_ReplicaTrack) == 56, "layout");
#endif
struct S_replica_server_ReplicaSpot { float f0; float f1; float f2; float f3; int32_t f4; int32_t f5; int32_t f6; int32_t f7; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_replica_server_ReplicaSpot) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaSpot, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaSpot, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaSpot, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaSpot, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaSpot, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaSpot, f5) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaSpot, f6) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaSpot, f7) == 28, "layout");
_Static_assert(sizeof(struct S_replica_server_ReplicaSpot) == 32, "layout");
#endif
struct S_replica_server_ReplicaPick { uint64_t f0; uint64_t f1; uint64_t f2; float f3; int32_t f4; int32_t f5; uint8_t f6; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_replica_server_ReplicaPick) + 7) / 8 == 5, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaPick, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaPick, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaPick, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaPick, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaPick, f4) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaPick, f5) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaPick, f6) == 36, "layout");
_Static_assert(sizeof(struct S_replica_server_ReplicaPick) == 40, "layout");
#endif
struct S_replica_server_ReplicaRank { float f0; int32_t f1; int32_t f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_replica_server_ReplicaRank) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaRank, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaRank, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaRank, f2) == 8, "layout");
_Static_assert(sizeof(struct S_replica_server_ReplicaRank) == 12, "layout");
#endif
struct S_replica_server_ReplicaEvent { uint64_t f0; int32_t f1; int32_t f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_replica_server_ReplicaEvent) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaEvent, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaEvent, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_replica_server_ReplicaEvent, f2) == 12, "layout");
_Static_assert(sizeof(struct S_replica_server_ReplicaEvent) == 16, "layout");
#endif
struct S_sound_space_SoundGrid { float f0; float f1; float f2; float f3; int32_t f4; int32_t f5; int32_t f6; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_sound_space_SoundGrid) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_sound_space_SoundGrid, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_sound_space_SoundGrid, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_sound_space_SoundGrid, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_sound_space_SoundGrid, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_sound_space_SoundGrid, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_sound_space_SoundGrid, f5) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_sound_space_SoundGrid, f6) == 24, "layout");
_Static_assert(sizeof(struct S_sound_space_SoundGrid) == 28, "layout");
#endif
struct S_sound_mixer_MixField { int64_t f0; int64_t f1; int64_t f2; int64_t f3; int64_t f4; float f5; float f6; int32_t f7; S_sound_space_SoundGrid f8; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_sound_mixer_MixField) + 7) / 8 == 10, "layout");
_Static_assert(__builtin_offsetof(struct S_sound_mixer_MixField, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_sound_mixer_MixField, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_sound_mixer_MixField, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_sound_mixer_MixField, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_sound_mixer_MixField, f4) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_sound_mixer_MixField, f5) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_sound_mixer_MixField, f6) == 44, "layout");
_Static_assert(__builtin_offsetof(struct S_sound_mixer_MixField, f7) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_sound_mixer_MixField, f8) == 52, "layout");
_Static_assert(sizeof(struct S_sound_mixer_MixField) == 80, "layout");
#endif
struct S_vec2 { float f0; float f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_vec2) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(struct S_vec2, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_vec2, f1) == 4, "layout");
_Static_assert(sizeof(struct S_vec2) == 8, "layout");
#endif
struct S_trees_Spot { int64_t f0; int64_t f1; int64_t f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_trees_Spot) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_trees_Spot, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_trees_Spot, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_trees_Spot, f2) == 16, "layout");
_Static_assert(sizeof(struct S_trees_Spot) == 24, "layout");
#endif
struct S_places__Split { uint64_t f0; int32_t f1; uint8_t f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_places__Split) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_places__Split, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_places__Split, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_places__Split, f2) == 12, "layout");
_Static_assert(sizeof(struct S_places__Split) == 16, "layout");
#endif
struct S_hero_input_HeroStick { int32_t f0; int32_t f1; int32_t f2; uint8_t f3; uint8_t f4; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_hero_input_HeroStick) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_input_HeroStick, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_input_HeroStick, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_input_HeroStick, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_input_HeroStick, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_input_HeroStick, f4) == 13, "layout");
_Static_assert(sizeof(struct S_hero_input_HeroStick) == 16, "layout");
#endif
struct S_hero_input_HeroButton { int32_t f0; int32_t f1; int32_t f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_hero_input_HeroButton) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_input_HeroButton, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_input_HeroButton, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_hero_input_HeroButton, f2) == 8, "layout");
_Static_assert(sizeof(struct S_hero_input_HeroButton) == 12, "layout");
#endif
struct S_game_rows_Doc { tn_arr * f0; tn_arr * f1; tn_arr * f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_game_rows_Doc) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_game_rows_Doc, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_game_rows_Doc, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_game_rows_Doc, f2) == 16, "layout");
#endif
struct S_game_rows_Object { S_game_rows_Doc * f0; tn_arr * f1; tn_arr * f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_game_rows_Object) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_game_rows_Object, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_game_rows_Object, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_game_rows_Object, f2) == 16, "layout");
#endif
struct S_actor_screen__Pen { tn_arr * f0; int32_t f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_actor_screen__Pen) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen__Pen, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_actor_screen__Pen, f1) == 8, "layout");
#endif
struct S_city_deals__List { tn_arr * f0; tn_arr * f1; int32_t f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_city_deals__List) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_city_deals__List, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_city_deals__List, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_city_deals__List, f2) == 16, "layout");
#endif
struct S_match_file__Reader { tn_arr * f0; int32_t f1; uint8_t f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_match_file__Reader) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_match_file__Reader, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_match_file__Reader, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_match_file__Reader, f2) == 12, "layout");
#endif
struct S_pulse_route__Row { tn_str * f0; tn_arr * f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_pulse_route__Row) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_pulse_route__Row, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_pulse_route__Row, f1) == 8, "layout");
#endif
struct S_pulse_route__Way { uint64_t f0; tn_str * f1; int32_t f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_pulse_route__Way) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_pulse_route__Way, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_pulse_route__Way, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_pulse_route__Way, f2) == 16, "layout");
#endif
struct S_zip_store__Out { tn_arr * f0; int32_t f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_zip_store__Out) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_zip_store__Out, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_zip_store__Out, f1) == 8, "layout");
struct S_plugin_text__Text { tn_str * f0; tn_arr * f2; int32_t f1; uint8_t f3; };
_Static_assert((sizeof(struct S_plugin_text__Text) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_plugin_text__Text, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_plugin_text__Text, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_plugin_text__Text, f1) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_plugin_text__Text, f3) == 20, "layout");
#else
struct S_plugin_text__Text { tn_str * f0; int32_t f1; tn_arr * f2; uint8_t f3; };
#endif
struct S_random_Pcg { uint64_t f0; uint64_t f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_random_Pcg) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_random_Pcg, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_random_Pcg, f1) == 8, "layout");
struct S_0globals { tn_arr * f0; tn_arr * f1; tn_arr * f2; tn_arr * f3; tn_arr * f4; tn_arr * f5; tn_arr * f6; tn_arr * f7; tn_arr * f8; tn_arr * f9; tn_map * f10; tn_arr * f11; tn_arr * f12; tn_arr * f13; tn_arr * f14; tn_arr * f15; tn_arr * f16; tn_arr * f17; tn_arr * f18; S_city_CityTold f19; tn_arr * f20; tn_arr * f21; tn_arr * f22; tn_arr * f23; tn_arr * f24; tn_arr * f25; tn_arr * f26; tn_arr * f27; tn_arr * f28; tn_arr * f29; tn_arr * f30; tn_arr * f31; tn_arr * f32; tn_arr * f33; tn_arr * f34; tn_arr * f35; tn_arr * f36; tn_arr * f37; tn_arr * f38; tn_arr * f39; tn_arr * f40; tn_arr * f41; tn_arr * f42; tn_arr * f43; tn_arr * f44; tn_arr * f45; tn_arr * f46; tn_arr * f47; tn_arr * f48; tn_arr * f49; tn_arr * f50; tn_arr * f51; tn_arr * f52; tn_arr * f53; tn_arr * f54; S_replica_layout_ReplicaValue f55; S_replica_server_ReplicaThing f56; S_replica_host_ReplicaMore f57; S_replica_server_ReplicaTrack f58; S_replica_host_ReplicaPeerCounts f59; S_replica_server_ReplicaPick f61; S_replica_server_ReplicaEvent f63; S_replica_layout_ReplicaValue f64; tn_arr * f65; tn_arr * f66; tn_arr * f67; S_sound_mixer_MixField f69; tn_arr * f70; tn_arr * f71; tn_arr * f72; tn_arr * f73; tn_arr * f74; tn_arr * f75; tn_arr * f76; tn_arr * f77; tn_arr * f78; tn_arr * f79; tn_arr * f80; tn_arr * f81; tn_arr * f82; tn_arr * f83; tn_arr * f84; tn_arr * f85; tn_arr * f86; tn_arr * f87; tn_arr * f88; tn_arr * f89; tn_arr * f90; tn_arr * f91; tn_arr * f92; tn_arr * f93; tn_arr * f94; tn_arr * f95; tn_arr * f96; tn_arr * f97; tn_arr * f98; tn_arr * f99; tn_arr * f100; tn_arr * f101; tn_arr * f102; tn_arr * f103; tn_arr * f105; tn_arr * f106; tn_arr * f107; tn_arr * f108; tn_arr * f109; tn_arr * f110; tn_arr * f111; tn_arr * f112; tn_str * f114; tn_arr * f116; tn_arr * f117; tn_arr * f118; tn_arr * f119; tn_arr * f120; tn_arr * f121; tn_str * f122; tn_arr * f123; tn_arr * f124; tn_arr * f125; int64_t f126; tn_arr * f127; tn_arr * f128; tn_arr * f129; tn_arr * f130; tn_arr * f131; tn_arr * f132; tn_arr * f133; tn_arr * f134; tn_arr * f135; S_trees_Spot f138; tn_arr * f139; tn_arr * f140; tn_arr * f141; tn_arr * f142; tn_arr * f143; tn_arr * f144; tn_arr * f145; tn_arr * f146; tn_arr * f147; tn_arr * f148; tn_arr * f149; tn_arr * f150; tn_arr * f151; tn_arr * f152; tn_arr * f153; tn_arr * f154; tn_arr * f155; tn_arr * f156; tn_arr * f157; tn_map * f158; tn_arr * f159; tn_arr * f160; tn_arr * f161; tn_arr * f162; tn_arr * f163; tn_arr * f164; tn_arr * f165; tn_arr * f166; tn_arr * f167; tn_arr * f168; tn_arr * f169; tn_arr * f170; tn_arr * f171; tn_arr * f172; tn_arr * f173; tn_arr * f174; tn_arr * f175; tn_arr * f176; tn_arr * f177; tn_arr * f178; tn_arr * f179; tn_arr * f180; tn_arr * f181; tn_arr * f182; tn_arr * f183; tn_arr * f184; tn_arr * f185; tn_arr * f186; tn_arr * f187; tn_map * f188; tn_arr * f189; tn_arr * f190; tn_arr * f191; tn_arr * f192; tn_arr * f193; tn_arr * f194; tn_arr * f195; tn_arr * f196; tn_arr * f197; tn_arr * f198; tn_arr * f199; tn_arr * f200; tn_arr * f201; int64_t f202; tn_u128 f204 TN_WIDE_MEMBER; tn_u128 f205 TN_WIDE_MEMBER; tn_arr * f206; tn_arr * f207; tn_arr * f208; tn_arr * f209; tn_arr * f210; tn_arr * f211; tn_arr * f212; tn_arr * f213; S_replica_server_ReplicaSpot f60; S_replica_server_ReplicaRank f62; S_sound_space_SoundGrid f68; int32_t f104; int32_t f113; int32_t f115; int32_t f136; int32_t f137; int32_t f203; };
_Static_assert((sizeof(struct S_0globals) + 7) / 8 == 263, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f4) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f5) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f6) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f7) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f8) == 64, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f9) == 72, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f10) == 80, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f11) == 88, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f12) == 96, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f13) == 104, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f14) == 112, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f15) == 120, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f16) == 128, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f17) == 136, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f18) == 144, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f19) == 152, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f20) == 176, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f21) == 184, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f22) == 192, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f23) == 200, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f24) == 208, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f25) == 216, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f26) == 224, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f27) == 232, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f28) == 240, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f29) == 248, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f30) == 256, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f31) == 264, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f32) == 272, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f33) == 280, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f34) == 288, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f35) == 296, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f36) == 304, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f37) == 312, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f38) == 320, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f39) == 328, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f40) == 336, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f41) == 344, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f42) == 352, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f43) == 360, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f44) == 368, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f45) == 376, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f46) == 384, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f47) == 392, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f48) == 400, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f49) == 408, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f50) == 416, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f51) == 424, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f52) == 432, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f53) == 440, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f54) == 448, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f55) == 456, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f56) == 488, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f57) == 536, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f58) == 576, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f59) == 632, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f61) == 680, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f63) == 720, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f64) == 736, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f65) == 768, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f66) == 776, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f67) == 784, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f69) == 792, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f70) == 872, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f71) == 880, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f72) == 888, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f73) == 896, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f74) == 904, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f75) == 912, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f76) == 920, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f77) == 928, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f78) == 936, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f79) == 944, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f80) == 952, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f81) == 960, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f82) == 968, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f83) == 976, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f84) == 984, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f85) == 992, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f86) == 1000, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f87) == 1008, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f88) == 1016, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f89) == 1024, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f90) == 1032, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f91) == 1040, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f92) == 1048, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f93) == 1056, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f94) == 1064, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f95) == 1072, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f96) == 1080, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f97) == 1088, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f98) == 1096, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f99) == 1104, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f100) == 1112, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f101) == 1120, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f102) == 1128, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f103) == 1136, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f105) == 1144, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f106) == 1152, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f107) == 1160, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f108) == 1168, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f109) == 1176, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f110) == 1184, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f111) == 1192, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f112) == 1200, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f114) == 1208, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f116) == 1216, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f117) == 1224, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f118) == 1232, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f119) == 1240, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f120) == 1248, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f121) == 1256, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f122) == 1264, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f123) == 1272, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f124) == 1280, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f125) == 1288, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f126) == 1296, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f127) == 1304, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f128) == 1312, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f129) == 1320, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f130) == 1328, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f131) == 1336, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f132) == 1344, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f133) == 1352, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f134) == 1360, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f135) == 1368, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f138) == 1376, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f139) == 1400, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f140) == 1408, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f141) == 1416, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f142) == 1424, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f143) == 1432, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f144) == 1440, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f145) == 1448, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f146) == 1456, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f147) == 1464, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f148) == 1472, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f149) == 1480, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f150) == 1488, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f151) == 1496, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f152) == 1504, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f153) == 1512, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f154) == 1520, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f155) == 1528, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f156) == 1536, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f157) == 1544, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f158) == 1552, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f159) == 1560, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f160) == 1568, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f161) == 1576, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f162) == 1584, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f163) == 1592, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f164) == 1600, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f165) == 1608, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f166) == 1616, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f167) == 1624, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f168) == 1632, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f169) == 1640, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f170) == 1648, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f171) == 1656, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f172) == 1664, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f173) == 1672, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f174) == 1680, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f175) == 1688, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f176) == 1696, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f177) == 1704, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f178) == 1712, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f179) == 1720, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f180) == 1728, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f181) == 1736, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f182) == 1744, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f183) == 1752, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f184) == 1760, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f185) == 1768, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f186) == 1776, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f187) == 1784, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f188) == 1792, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f189) == 1800, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f190) == 1808, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f191) == 1816, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f192) == 1824, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f193) == 1832, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f194) == 1840, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f195) == 1848, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f196) == 1856, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f197) == 1864, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f198) == 1872, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f199) == 1880, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f200) == 1888, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f201) == 1896, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f202) == 1904, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f204) == 1912, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f205) == 1928, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f206) == 1944, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f207) == 1952, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f208) == 1960, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f209) == 1968, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f210) == 1976, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f211) == 1984, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f212) == 1992, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f213) == 2000, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f60) == 2008, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f62) == 2040, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f68) == 2052, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f104) == 2080, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f113) == 2084, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f115) == 2088, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f136) == 2092, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f137) == 2096, "layout");
_Static_assert(__builtin_offsetof(struct S_0globals, f203) == 2100, "layout");
typedef struct { int32_t tag; tn_arr * f0; } V_caa9cd69_9;
_Static_assert((sizeof(V_caa9cd69_9) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_caa9cd69_9, f0) == 8, "layout");
typedef struct { int32_t tag; tn_str * f0; } V_93a359bc_10;
_Static_assert((sizeof(V_93a359bc_10) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_93a359bc_10, f0) == 8, "layout");
#else
struct S_0globals { S_city_CityTold f19; S_replica_layout_ReplicaValue f55; S_replica_server_ReplicaThing f56; S_replica_host_ReplicaMore f57; S_replica_server_ReplicaTrack f58; S_replica_host_ReplicaPeerCounts f59; S_replica_server_ReplicaPick f61; S_replica_server_ReplicaEvent f63; S_replica_layout_ReplicaValue f64; S_sound_mixer_MixField f69; int64_t f126; S_trees_Spot f138; int64_t f202; tn_u128 f204 TN_WIDE_MEMBER; tn_u128 f205 TN_WIDE_MEMBER; tn_arr * f0; tn_arr * f1; tn_arr * f2; tn_arr * f3; tn_arr * f4; tn_arr * f5; tn_arr * f6; tn_arr * f7; tn_arr * f8; tn_arr * f9; tn_map * f10; tn_arr * f11; tn_arr * f12; tn_arr * f13; tn_arr * f14; tn_arr * f15; tn_arr * f16; tn_arr * f17; tn_arr * f18; tn_arr * f20; tn_arr * f21; tn_arr * f22; tn_arr * f23; tn_arr * f24; tn_arr * f25; tn_arr * f26; tn_arr * f27; tn_arr * f28; tn_arr * f29; tn_arr * f30; tn_arr * f31; tn_arr * f32; tn_arr * f33; tn_arr * f34; tn_arr * f35; tn_arr * f36; tn_arr * f37; tn_arr * f38; tn_arr * f39; tn_arr * f40; tn_arr * f41; tn_arr * f42; tn_arr * f43; tn_arr * f44; tn_arr * f45; tn_arr * f46; tn_arr * f47; tn_arr * f48; tn_arr * f49; tn_arr * f50; tn_arr * f51; tn_arr * f52; tn_arr * f53; tn_arr * f54; S_replica_server_ReplicaSpot f60; S_replica_server_ReplicaRank f62; tn_arr * f65; tn_arr * f66; tn_arr * f67; S_sound_space_SoundGrid f68; tn_arr * f70; tn_arr * f71; tn_arr * f72; tn_arr * f73; tn_arr * f74; tn_arr * f75; tn_arr * f76; tn_arr * f77; tn_arr * f78; tn_arr * f79; tn_arr * f80; tn_arr * f81; tn_arr * f82; tn_arr * f83; tn_arr * f84; tn_arr * f85; tn_arr * f86; tn_arr * f87; tn_arr * f88; tn_arr * f89; tn_arr * f90; tn_arr * f91; tn_arr * f92; tn_arr * f93; tn_arr * f94; tn_arr * f95; tn_arr * f96; tn_arr * f97; tn_arr * f98; tn_arr * f99; tn_arr * f100; tn_arr * f101; tn_arr * f102; tn_arr * f103; int32_t f104; tn_arr * f105; tn_arr * f106; tn_arr * f107; tn_arr * f108; tn_arr * f109; tn_arr * f110; tn_arr * f111; tn_arr * f112; int32_t f113; tn_str * f114; int32_t f115; tn_arr * f116; tn_arr * f117; tn_arr * f118; tn_arr * f119; tn_arr * f120; tn_arr * f121; tn_str * f122; tn_arr * f123; tn_arr * f124; tn_arr * f125; tn_arr * f127; tn_arr * f128; tn_arr * f129; tn_arr * f130; tn_arr * f131; tn_arr * f132; tn_arr * f133; tn_arr * f134; tn_arr * f135; int32_t f136; int32_t f137; tn_arr * f139; tn_arr * f140; tn_arr * f141; tn_arr * f142; tn_arr * f143; tn_arr * f144; tn_arr * f145; tn_arr * f146; tn_arr * f147; tn_arr * f148; tn_arr * f149; tn_arr * f150; tn_arr * f151; tn_arr * f152; tn_arr * f153; tn_arr * f154; tn_arr * f155; tn_arr * f156; tn_arr * f157; tn_map * f158; tn_arr * f159; tn_arr * f160; tn_arr * f161; tn_arr * f162; tn_arr * f163; tn_arr * f164; tn_arr * f165; tn_arr * f166; tn_arr * f167; tn_arr * f168; tn_arr * f169; tn_arr * f170; tn_arr * f171; tn_arr * f172; tn_arr * f173; tn_arr * f174; tn_arr * f175; tn_arr * f176; tn_arr * f177; tn_arr * f178; tn_arr * f179; tn_arr * f180; tn_arr * f181; tn_arr * f182; tn_arr * f183; tn_arr * f184; tn_arr * f185; tn_arr * f186; tn_arr * f187; tn_map * f188; tn_arr * f189; tn_arr * f190; tn_arr * f191; tn_arr * f192; tn_arr * f193; tn_arr * f194; tn_arr * f195; tn_arr * f196; tn_arr * f197; tn_arr * f198; tn_arr * f199; tn_arr * f200; tn_arr * f201; int32_t f203; tn_arr * f206; tn_arr * f207; tn_arr * f208; tn_arr * f209; tn_arr * f210; tn_arr * f211; tn_arr * f212; tn_arr * f213; };
typedef struct { int32_t tag; tn_arr * f0; } V_9cbc26ad_9;
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9_10;
#endif
typedef struct { int32_t tag; int32_t f0; } V_c7488975;
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(V_c7488975) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(V_c7488975, f0) == 4, "layout");
typedef struct { int32_t tag; tn_str * f0; } V_93a359bc_11;
_Static_assert((sizeof(V_93a359bc_11) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_93a359bc_11, f0) == 8, "layout");
typedef struct { int32_t tag; tn_arr * f0; } V_caa9cd69_11;
_Static_assert((sizeof(V_caa9cd69_11) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_caa9cd69_11, f0) == 8, "layout");
typedef struct { int32_t tag; tn_str * f0; } V_93a359bc_12;
_Static_assert((sizeof(V_93a359bc_12) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_93a359bc_12, f0) == 8, "layout");
#else
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9_11;
typedef struct { int32_t tag; tn_arr * f0; } V_9cbc26ad_11;
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9_12;
#endif
typedef struct { int32_t tag; float f0; } V_78cd1142;
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(V_78cd1142) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(V_78cd1142, f0) == 4, "layout");
typedef struct { int32_t tag; tn_str * f0; } V_93a359bc_33;
_Static_assert((sizeof(V_93a359bc_33) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_93a359bc_33, f0) == 8, "layout");
#else
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9_33;
#endif
typedef struct { int32_t tag; S_vec3 f0; } V_81f28ee5;
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(V_81f28ee5) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_81f28ee5, f0) == 4, "layout");
typedef struct { int32_t tag; tn_str * f0; } V_93a359bc_89;
_Static_assert((sizeof(V_93a359bc_89) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_93a359bc_89, f0) == 8, "layout");
#else
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9_89;
#endif
#define TN_S2(x) #x
#define TN_S1(x) TN_S2(x)
extern double x_sin(double) __asm__(TN_S1(__USER_LABEL_PREFIX__) "sin") __attribute__((const));
extern double x_cos(double) __asm__(TN_S1(__USER_LABEL_PREFIX__) "cos") __attribute__((const));
#define x_atan2 atan2
#define x_round round
extern float x_sinf(float) __asm__(TN_S1(__USER_LABEL_PREFIX__) "sinf") __attribute__((const));
#define x_atan2f atan2f
#define x_roundf roundf
#define x_fdg_math_sin2 fdg_math_sin2
#define x_fdg_math_cos2 fdg_math_cos2
#define x_fdg_math_sin2f fdg_math_sin2f
#define x_fdg_math_cos2f fdg_math_cos2f
#define x_fdg_encoding_put fdg_encoding_put
#define x_fdg_encoding_bget fdg_encoding_bget
static tn_arr * f__crc_tables(void);
static inline int32_t f_crc32_digests(tn_arr * v0);
static inline int32_t f_crc32_start(tn_arr * v0, int32_t v1);
static inline int32_t f_door_guest(tn_arr * v0, tn_arr * v1);
static void f_door_head(int32_t v0, tn_arr * v1);
static inline int32_t f_door_hello(tn_arr * v0, tn_arr * v1, tn_arr * v2);
static inline S_place_door_PlaceHello f_door_read_hello(tn_arr * v0);
static inline uint8_t f_door_is_proof(tn_arr * v0, int32_t v1);
static inline S_place_door_PlaceReply f_door_reply(tn_arr * v0, uint8_t v1);
static inline S_place_door_PlaceSource f_door_source(tn_arr * v0);
static inline uint8_t f_door_may(tn_arr * v0, double v1, double v2, uint64_t v3);
static inline uint8_t f_door_full(S_place_door_PlaceBucket v0, double v1, double v2, uint64_t v3);
static inline S_place_link_PlaceTrip f_trip_start(uint64_t v0);
static void f_trip_dial(tn_arr * v0, uint64_t v1);
static void f_trip_lost(tn_arr * v0, S_place_link_PlacePatience v1, uint64_t v2, int32_t v3);
static inline int32_t f_trip_look(tn_arr * v0, S_place_link_PlacePatience v1, S_place_link_PlaceSight v2, uint64_t v3);
static void f_trip_suspend(tn_arr * v0, uint64_t v1);
static inline uint8_t f_trip_resume(tn_arr * v0, S_place_link_PlacePatience v1, uint64_t v2);
static inline int64_t f_trip_ping(S_place_link_PlaceTrip v0);
static void f_bot_start(tn_arr * v0);
static inline uint8_t f_bot_tick(tn_arr * v0, float v1, uint8_t v2);
static inline int32_t f_bot_choose(tn_arr * v0, int32_t v1);
static inline S_place_bot_PlaceBotMove f_bot_think(tn_arr * v0, S_place_bot_PlaceBotView v1);
static tn_arr * f_screen_texts(void);
static inline int32_t f_screen_over(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, float v5, float v6, float v7);
static inline int32_t f_screen_panel(tn_arr * v0, tn_arr * v1, tn_arr * v2);
static inline int32_t f_screen_wall(tn_arr * v0, S_actor_screen_ScreenCircle v1, double v2, double v3, double v4);
static inline int32_t f_screen_feel(tn_arr * v0, int64_t v1, int64_t v2, int64_t v3, int64_t v4, uint8_t v5, double v6);
static tn_arr * f_touch_names(void);
static inline int32_t f_touch_spots(tn_arr * v0, S_actor_touch_TouchPlayer v1);
static tn_str * f_duel_map(int32_t v0, int32_t v1, int32_t v2);
static inline int32_t f_duel_verdict(tn_arr * v0, S_hero_duel_DuelRules v1, int64_t v2);
static void f_duel_steer(tn_arr * v0, int64_t v1);
static void f_duel_home(tn_arr * v0, int32_t v1, int32_t v2, int64_t v3);
static void f_duel_press(tn_arr * v0, tn_arr * v1, int64_t v2, S_hero_duel_DuelRules v3);
static inline int32_t f_duel_step(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, int32_t v4, S_hero_duel_DuelRules v5, int64_t v6);
static inline int32_t f_duel_think(tn_arr * v0, tn_arr * v1, int32_t v2, uint64_t v3, tn_arr * v4, tn_arr * v5);
static void f_duel_home_float(tn_arr * v0, int32_t v1, int32_t v2, int64_t v3);
static void f_duel_press_float(tn_arr * v0, tn_arr * v1, int64_t v2, S_hero_duel_DuelRules v3);
static inline int32_t f_duel_step_float(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, int32_t v4, S_hero_duel_DuelRules v5, int64_t v6);
static inline int32_t f_duel_think_float(tn_arr * v0, tn_arr * v1, int32_t v2, uint64_t v3, tn_arr * v4, tn_arr * v5);
static void f_battle_times(tn_arr * v0, tn_arr * v1);
static tn_str * f_battle_line(tn_arr * v0, tn_arr * v1);
static tn_arr * f_hands_names(void);
static void f_hands_press(tn_arr * v0, int32_t v1);
static void f_hands_let_go(tn_arr * v0);
static void f_hands_forget(tn_arr * v0);
static inline S_actor_hands_ActorSaid f_hands_say(S_actor_hands_ActorHands v0, float v1, float v2, uint8_t v3, uint8_t v4);
static inline int32_t f_pad_kind(tn_str * v0);
static inline S_pad_cursor_PadPan f_pad_frame(tn_arr * v0, tn_arr * v1, S_pad_cursor_PadRules v2, S_pad_cursor_PadSticks v3, float v4, float v5, float v6, tn_arr * v7, tn_arr * v8, tn_arr * v9, tn_arr * v10);
static inline uint8_t f_match_file_name(tn_str * v0);
static inline int32_t f_match_file_kind(tn_str * v0, tn_str * v1, uint8_t v2);
static tn_arr * f_match_file_head(tn_str * v0, tn_str * v1, uint64_t v2, uint64_t v3, uint8_t v4, int32_t v5);
static inline S_match_file_MatchPlaces f_match_file_places(tn_arr * v0, uint8_t v1, tn_arr * v2);
static tn_str * f_pulse_route_read(tn_str * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3);
static inline int64_t f_city_chance(uint64_t v0, int32_t v1);
static inline uint8_t f_city_wander(tn_arr * v0, uint64_t v1);
static void f_city_times(tn_arr * v0, tn_arr * v1);
static tn_str * f_city_run(tn_str * v0, tn_arr * v1, tn_arr * v2);
static tn_str * f_city_top(tn_arr * v0, tn_arr * v1, int64_t v2);
static tn_str * f_city_state(tn_arr * v0, tn_arr * v1);
static tn_str * f_city_far(tn_arr * v0);
static tn_str * f_place_opening(tn_arr * v0, uint8_t v1, uint8_t v2);
static tn_str * f_place_state(tn_arr * v0, tn_arr * v1);
static tn_str * f_place_bots(tn_str * v0, tn_arr * v1, tn_arr * v2);
static tn_str * f_place_load(tn_arr * v0, tn_arr * v1, uint8_t v2);
static tn_str * f_match_ways(tn_str * v0, tn_arr * v1, tn_arr * v2);
static tn_str * f_match_solver(tn_str * v0, tn_arr * v1, tn_arr * v2);
static inline int32_t f_match_row(double v0);
static tn_str * f_match_rows(tn_arr * v0, tn_arr * v1);
static tn_str * f_match_profile(tn_arr * v0, tn_arr * v1, int64_t v2);
static tn_str * f_match_group(tn_str * v0, uint8_t v1, tn_arr * v2, double v3);
static tn_str * f_match_player(tn_str * v0, tn_arr * v1, tn_arr * v2);
static tn_arr * f_card_pages(tn_arr * v0, tn_str * v1);
static tn_str * f_card_name(tn_str * v0);
static tn_str * f_card_back(tn_str * v0);
static tn_arr * f_card_cells(int32_t v0, tn_arr * v1);
static tn_str * f_card_cell(int32_t v0, int32_t v1, int32_t v2);
static tn_str * f_card_size(int32_t v0);
static tn_str * f_mark_frame(float v0, float v1, float v2, float v3, float v4);
static tn_str * f_mark_counter(float v0, float v1, float v2);
static tn_str * f_mark_button(float v0, float v1, float v2, float v3, float v4);
static tn_arr * f_mark_flag(float v0, float v1, float v2, S_vec3 v3);
static tn_arr * f_mark_strokes(tn_arr * v0, float v1, S_vec3 v2);
static tn_str * f_mark_ring(float v0, float v1, float v2, uint8_t v3);
static tn_str * f_mark_sent(float v0, float v1, float v2, float v3, float v4, uint8_t v5, uint8_t v6);
static tn_str * f_mark_line(float v0, float v1, float v2, float v3, float v4);
static tn_str * f_mark_hint(float v0, float v1, float v2, float v3, float v4, float v5, uint8_t v6);
static S_game_rows_Doc * f__scene_clients(tn_arr * v0, tn_arr * v1);
static tn_enum * f_place_settings(tn_arr * v0, tn_arr * v1);
static tn_enum * f_place_delivery(tn_arr * v0, tn_arr * v1, int32_t v2);
static tn_arr * f_city_deals_at(tn_str * v0, tn_str * v1, S_city_deals_DealDoor v2, tn_arr * v3, tn_arr * v4, tn_arr * v5);
static inline int32_t f_city_door(tn_arr * v0, int64_t v1);
static tn_arr * f_zip_pack(tn_arr * v0, tn_arr * v1, tn_arr * v2);
static tn_arr * f_lobby_install(tn_str * v0, tn_arr * v1);
static tn_str * f_lobby_installed(uint64_t v0, tn_str * v1, tn_str * v2);
static tn_str * f_lobby_clock(int64_t v0);
static inline int32_t f_lobby_queue(int32_t v0, uint8_t v1);
static tn_str * f_lobby_note(int32_t v0, uint8_t v1);
static inline int32_t f_lobby_doors(int32_t v0, int32_t v1, int32_t v2, uint8_t v3);
static tn_arr * f_lobby_seats(S_lobby_LobbyRoom v0, uint8_t v1, tn_arr * v2, tn_arr * v3);
static inline float f_load_reach(float v0, float v1, float v2);
static inline float f_load_far(float v0, float v1, float v2);
static void f_load_marks(tn_arr * v0, tn_arr * v1, S_vec2 v2, float v3, float v4, uint8_t v5, tn_arr * v6);
static void f_load_tasks(tn_arr * v0, tn_arr * v1, float v2, uint8_t v3, uint8_t v4, tn_arr * v5);
static inline int32_t f_load_nearest(tn_arr * v0, tn_arr * v1, S_vec2 v2, tn_arr * v3);
static inline int32_t f_load_warmup(tn_str * v0, int32_t v1);
static inline float f_load_progress(float v0, float v1, int32_t v2, uint8_t v3);
static tn_str * f_ecology_page_of(tn_arr * v0, tn_arr * v1);
static inline S_real_Fix f___real(S_real_Fix v0, S_real_Fix v1);
static inline S_real_Fix f___real_n(S_real_Fix v0, S_real_Fix v1);
static inline S_real_Fix f___real_n_2(S_real_Fix v0, S_real_Fix v1);
static inline uint8_t f___real_n_4(S_real_Fix v0, S_real_Fix v1);
static inline int64_t f__wave_real(int64_t v0);
static inline S_real_Float f___real_n_5(S_real_Float v0, S_real_Float v1);
static inline S_real_Float f___real_n_6(S_real_Float v0, S_real_Float v1);
static inline S_real_Float f___real_n_7(S_real_Float v0, S_real_Float v1);
static inline S_real_Float f___real_n_8(S_real_Float v0, S_real_Float v1);
static inline uint8_t f___real_n_9(S_real_Float v0, S_real_Float v1);
static inline double f_sin(double v0);
static inline double f_cos(double v0);
static inline double f_atan2(double v0, double v1);
static inline double f_round(double v0);
static inline float f_sinf(float v0);
static inline float f_atan2f_math(float v0, float v1);
static inline float f_roundf_math(float v0);
static void f_put_le(tn_arr * v0, int32_t v1, uint64_t v2, int32_t v3);
static inline uint64_t f_get_le(tn_arr * v0, int32_t v1, int32_t v2);
static tn_str * f_decimal_amounts(double v0, int32_t v1);
static tn_str * f_short_amounts(double v0, int32_t v1);
static inline int32_t f_kind_of_game_rows(S_game_rows_Doc * v0, S_game_rows_At v1);
static inline uint8_t f_says(S_game_rows_Doc * v0, int32_t v1, tn_str * v2);
static tn_str * f_text_of_game_rows(S_game_rows_Doc * v0, int32_t v1);
static inline int32_t f_after_game_rows(S_game_rows_Doc * v0, int32_t v1);
static inline int32_t f__count_game_rows(S_game_rows_Doc * v0, S_game_rows_At v1, int32_t v2);
static tn_arr * f_list_of_game_rows(S_game_rows_Doc * v0, S_game_rows_At v1);
static S_game_rows_Object * f_object_of(S_game_rows_Doc * v0, S_game_rows_At v1);
static inline S_game_rows_At f_value_of_game_rows(S_game_rows_Doc * v0, S_game_rows_At v1, tn_str * v2);
static inline int32_t f_size_of_game_rows(S_game_rows_Doc * v0, S_game_rows_At v1);
static tn_str * f_word_game_rows(S_game_rows_Doc * v0, S_game_rows_At v1, tn_str * v2);
static inline double f_number_game_rows(S_game_rows_Doc * v0, S_game_rows_At v1);
static tn_arr * f_names_actor_hands(void);
static void f_press_actor_hands(tn_arr * v0, int32_t v1);
static void f_let_go_actor_hands(tn_arr * v0);
static void f_forget_actor_hands(tn_arr * v0);
static inline int32_t f__shift_actor_hands(float v0);
static inline S_actor_hands_ActorSaid f_say_actor_hands(S_actor_hands_ActorHands v0, float v1, float v2, uint8_t v3, uint8_t v4);
static tn_arr * f_texts_actor_screen(void);
static void f__put_actor_screen(S_actor_screen__Pen * v0, S_actor_screen_ScreenMark v1);
static inline int64_t f__rgba_actor_screen(int32_t v0, int32_t v1, int32_t v2, int32_t v3);
static inline S_actor_screen_ScreenMark f__shape_actor_screen(int32_t v0, int64_t v1, float v2, float v3, float v4, float v5, float v6, float v7, float v8, int32_t v9);
static void f__rect_actor_screen(S_actor_screen__Pen * v0, float v1, float v2, float v3, float v4, int64_t v5, float v6);
static void f__line_actor_screen(S_actor_screen__Pen * v0, float v1, float v2, float v3, float v4, int64_t v5, float v6);
static inline S_actor_screen_ScreenMark f__words_actor_screen(int32_t v0, int32_t v1, int64_t v2, int64_t v3, float v4, float v5, float v6, float v7, float v8, float v9, float v10, int32_t v11, int32_t v12, int32_t v13);
static void f__hand_actor_screen(S_actor_screen__Pen * v0, S_actor_screen_ScreenHand v1, float v2, float v3);
static inline float f__on_actor_screen(double v0, double v1, float v2, float v3);
static void f__zone_actor_screen(S_actor_screen__Pen * v0, S_actor_screen_ScreenZone v1, tn_arr * v2, tn_arr * v3, float v4, float v5, float v6);
static inline int32_t f_over_actor_screen(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, float v5, float v6, float v7);
static void f__row_actor_screen(S_actor_screen__Pen * v0, int32_t v1, int64_t v2, float v3, int32_t v4, int32_t v5, int32_t v6, int32_t v7);
static void f__say_actor_screen(S_actor_screen__Pen * v0, int32_t v1);
static inline int32_t f_panel(tn_arr * v0, tn_arr * v1, tn_arr * v2);
static inline int32_t f_wall(tn_arr * v0, S_actor_screen_ScreenCircle v1, double v2, double v3, double v4);
static inline int32_t f_feel_actor_screen(tn_arr * v0, int64_t v1, int64_t v2, int64_t v3, int64_t v4, uint8_t v5, double v6);
static tn_arr * f_names_actor_touch(void);
static inline S_actor_touch_TouchSpot f__spot_actor_touch(int32_t v0, float v1, float v2, float v3);
static inline int32_t f_spots(tn_arr * v0, S_actor_touch_TouchPlayer v1);
static void f_times_battle_report(tn_arr * v0, tn_arr * v1);
static tn_str * f_line_battle_report(tn_arr * v0, tn_arr * v1);
static void f__add_city_deals(S_city_deals__List * v0, tn_str * v1, int32_t v2, int64_t v3);
static tn_str * f__title_city_deals(tn_str * v0);
static void f__bank_city_deals(S_city_deals__List * v0, S_city_deals_DealDoor v1);
static void f__home_city_deals(S_city_deals__List * v0, S_city_deals_DealDoor v1);
static void f__business(S_city_deals__List * v0, S_city_deals_DealDoor v1);
static void f__wares(S_city_deals__List * v0, tn_arr * v1, tn_arr * v2, int32_t v3);
static tn_arr * f_choices(tn_str * v0, tn_str * v1, S_city_deals_DealDoor v2, tn_arr * v3, tn_arr * v4, tn_arr * v5);
static inline int32_t f_nearest_city_deals(tn_arr * v0, int64_t v1);
static inline double f__across_ecology_page(int64_t v0);
static inline double f__down_ecology_page(int64_t v0);
static tn_str * f__n_ecology_page(double v0);
static tn_str * f_page_ecology_page(tn_arr * v0, tn_arr * v1);
static inline float f__long_load_plan(float v0, float v1);
static inline float f_reach_load_plan(float v0, float v1, float v2);
static inline float f_far_load_plan(float v0, float v1, float v2);
static inline float f_ring_load_plan(float v0, float v1);
static void f_marks_load_plan(tn_arr * v0, tn_arr * v1, S_vec2 v2, float v3, float v4, uint8_t v5, tn_arr * v6);
static void f_tasks(tn_arr * v0, tn_arr * v1, float v2, uint8_t v3, uint8_t v4, tn_arr * v5);
static inline int32_t f_nearest_load_plan(tn_arr * v0, tn_arr * v1, S_vec2 v2, tn_arr * v3);
static inline int32_t f_warmup(tn_str * v0, int32_t v1);
static inline float f_progress_load_plan(float v0, float v1, int32_t v2, uint8_t v3);
static tn_arr * f_install(tn_str * v0, tn_arr * v1);
static inline uint64_t f__hex_lobby(tn_str * v0);
static tn_str * f_installed(uint64_t v0, tn_str * v1, tn_str * v2);
static tn_str * f_clock_lobby(int64_t v0);
static inline int32_t f_queue_state(int32_t v0, uint8_t v1);
static tn_str * f_queue_note(int32_t v0, uint8_t v1);
static inline int32_t f_room_doors(int32_t v0, int32_t v1, int32_t v2, uint8_t v3);
static tn_arr * f_seats_lobby(S_lobby_LobbyRoom v0, uint8_t v1, tn_arr * v2, tn_arr * v3);
static inline int64_t f__roll_city_load(tn_arr * v0, int64_t v1);
static inline int64_t f_chance_city_load(uint64_t v0, int32_t v1);
static inline uint8_t f_wander(tn_arr * v0, uint64_t v1);
static void f_times_city_load(tn_arr * v0, tn_arr * v1);
static inline double f__per(double v0, double v1);
static tn_str * f_run_city_load(tn_str * v0, tn_arr * v1, tn_arr * v2);
static tn_str * f_top(tn_arr * v0, tn_arr * v1, int64_t v2);
static tn_str * f_state_city_load(tn_arr * v0, tn_arr * v1);
static tn_str * f_far_city_load(tn_arr * v0);
static tn_str * f__parent_client_card(tn_str * v0);
static tn_str * f_name_client_card(tn_str * v0);
static tn_arr * f_pages_client_card(tn_arr * v0, tn_str * v1);
static inline uint8_t f__has_client_card(tn_arr * v0, tn_str * v1);
static tn_str * f_back_client_card(tn_str * v0);
static tn_arr * f_cells_client_card(int32_t v0, tn_arr * v1);
static inline uint8_t f__in_client_card(tn_arr * v0, int32_t v1);
static tn_str * f_cell_style(int32_t v0, int32_t v1, int32_t v2);
static tn_str * f_card_style(int32_t v0);
static tn_str * f__p_client_marks(float v0, int32_t v1);
static tn_str * f__rect_client_marks(float v0, float v1, float v2, float v3, float v4, int32_t v5);
static inline float f__far_client_marks(float v0, float v1);
static inline float f__turn_client_marks(float v0, float v1);
static inline int32_t f__byte_client_marks(float v0);
static tn_str * f__rgb_client_marks(int32_t v0, int32_t v1, int32_t v2);
static tn_str * f_frame_client_marks(float v0, float v1, float v2, float v3, float v4);
static tn_str * f_counter(float v0, float v1, float v2);
static tn_str * f_button_client_marks(float v0, float v1, float v2, float v3, float v4);
static tn_arr * f_flag_client_marks(float v0, float v1, float v2, S_vec3 v3);
static tn_arr * f_strokes_client_marks(tn_arr * v0, float v1, S_vec3 v2);
static tn_str * f_ring_client_marks(float v0, float v1, float v2, uint8_t v3);
static tn_str * f_sent_client_marks(float v0, float v1, float v2, float v3, float v4, uint8_t v5, uint8_t v6);
static tn_str * f_line_client_marks(float v0, float v1, float v2, float v3, float v4);
static tn_str * f_hint_client_marks(float v0, float v1, float v2, float v3, float v4, float v5, uint8_t v6);
static tn_str * f__fix_headless_report(double v0, int32_t v1, int32_t v2);
static tn_str * f__num_headless_report(int64_t v0, int32_t v1);
static tn_str * f_ways_headless_report(tn_str * v0, tn_arr * v1, tn_arr * v2);
static tn_str * f_solver(tn_str * v0, tn_arr * v1, tn_arr * v2);
static inline int32_t f_row_headless_report(double v0);
static tn_str * f_rows_headless_report(tn_arr * v0, tn_arr * v1);
static tn_str * f_profile_headless_report(tn_arr * v0, tn_arr * v1, int64_t v2);
static tn_str * f_group(tn_str * v0, uint8_t v1, tn_arr * v2, double v3);
static tn_str * f_player(tn_str * v0, tn_arr * v1, tn_arr * v2);
static inline uint8_t f__known_hero_duel(tn_arr * v0, int32_t v1, int32_t v2);
static inline int32_t f_verdict_hero_duel(tn_arr * v0, S_hero_duel_DuelRules v1, int64_t v2);
static void f_steer_hero_duel(tn_arr * v0, int64_t v1);
static inline int32_t f__of_hero_duel(tn_arr * v0, int32_t v1);
static tn_str * f_map_hero_duel(int32_t v0, int32_t v1, int32_t v2);
static inline uint8_t f_is_name_match_file(tn_str * v0);
static inline int32_t f_kind_of_match_file(tn_str * v0, tn_str * v1, uint8_t v2);
static void f__long_match_file(tn_arr * v0, uint64_t v1);
static void f__size_match_file(tn_arr * v0, int32_t v1);
static void f__text_match_file(tn_arr * v0, tn_str * v1);
static tn_arr * f_head_match_file(tn_str * v0, tn_str * v1, uint64_t v2, uint64_t v3, uint8_t v4, int32_t v5);
static inline int32_t f__next_match_file(S_match_file__Reader * v0, int32_t v1);
static inline int32_t f__byte_match_file(S_match_file__Reader * v0);
static inline int32_t f__word_match_file(S_match_file__Reader * v0);
static inline uint64_t f__wide_match_file(S_match_file__Reader * v0);
static inline S_match_file_MatchPlaces f_places_match_file(tn_arr * v0, uint8_t v1, tn_arr * v2);
static inline S_pad_cursor_PadWay f_live(float v0, float v1, float v2);
static inline int32_t f_kind_of_pad_cursor(tn_str * v0);
static inline int32_t f__toward_pad_cursor(S_pad_cursor_PadHand v0, tn_arr * v1, float v2, float v3);
static inline int32_t f__under_pad_cursor(S_pad_cursor_PadHand v0, tn_arr * v1, float v2);
static inline S_pad_cursor_PadHand f__move_pad_cursor(S_pad_cursor_PadHand v0, S_pad_cursor_PadRules v1, float v2, float v3, float v4, tn_arr * v5);
static inline uint8_t f__bit_pad_cursor(int32_t v0, int32_t v1);
static inline int32_t f__pair_pad_cursor(tn_arr * v0, int32_t v1, int32_t v2, float v3);
static inline uint8_t f__sends(tn_arr * v0, int32_t v1);
static inline S_pad_cursor_PadPan f_frame_pad_cursor(tn_arr * v0, tn_arr * v1, S_pad_cursor_PadRules v2, S_pad_cursor_PadSticks v3, float v4, float v5, float v6, tn_arr * v7, tn_arr * v8, tn_arr * v9, tn_arr * v10);
static S_random_Pcg * f__chance_place_bot(S_place_bot_PlaceBot v0);
static void f__keep_place_bot(tn_arr * v0, S_random_Pcg * v1);
static inline float f__between_place_bot(S_random_Pcg * v0, float v1, float v2);
static void f_start_place_bot(tn_arr * v0);
static inline uint8_t f_tick_place_bot(tn_arr * v0, float v1, uint8_t v2);
static inline int32_t f_choose_place_bot(tn_arr * v0, int32_t v1);
static inline float f__wrap_place_bot(float v0);
static inline S_place_bot_PlaceBotMove f_think(tn_arr * v0, S_place_bot_PlaceBotView v1);
static tn_enum * f__number_place_config(S_game_rows_Doc * v0, S_game_rows_At v1, tn_str * v2, float v3, float v4, float v5);
static tn_enum * f__whole_place_config(S_game_rows_Doc * v0, S_game_rows_At v1, tn_str * v2, int32_t v3, int32_t v4);
static tn_enum * f__count_place_config(S_game_rows_Doc * v0, S_game_rows_At v1, tn_str * v2, int32_t v3);
static tn_enum * f__vector_place_config(S_game_rows_Doc * v0, S_game_rows_At v1, tn_str * v2);
static void f__put_place_config(tn_arr * v0, S_vec3 v1);
static tn_enum * f_read_place_config(S_game_rows_Doc * v0);
static tn_enum * f_delivery(S_game_rows_Doc * v0, int32_t v1);
static void f_head_place_door(int32_t v0, tn_arr * v1);
static inline uint8_t f__is_place_door(tn_arr * v0, int32_t v1);
static inline int32_t f_guest(tn_arr * v0, tn_arr * v1);
static inline int32_t f_hello_place_door(tn_arr * v0, tn_arr * v1, tn_arr * v2);
static inline S_place_door_PlaceHello f_read_hello_place_door(tn_arr * v0);
static inline uint8_t f_is_proof(tn_arr * v0, int32_t v1);
static inline S_place_door_PlaceReply f_reply_place_door(tn_arr * v0, uint8_t v1);
static inline int32_t f__next_place_door(tn_arr * v0, int32_t v1, int32_t v2, int32_t v3);
static inline S_place_door_PlaceSource f_source_place_door(tn_arr * v0);
static inline double f__filled_place_door(S_place_door_PlaceBucket v0, double v1, uint64_t v2);
static inline uint8_t f_may_place_door(tn_arr * v0, double v1, double v2, uint64_t v3);
static inline uint8_t f_full_place_door(S_place_door_PlaceBucket v0, double v1, double v2, uint64_t v3);
static inline uint64_t f__roll_place_link(uint64_t v0);
static inline S_place_link_PlaceTrip f_start_place_link(uint64_t v0);
static inline uint8_t f_over_place_link(S_place_link_PlaceTrip v0);
static inline int32_t f_waiting_place_link(S_place_link_PlaceTrip v0);
static void f_dial(tn_arr * v0, uint64_t v1);
static void f_lost_place_link(tn_arr * v0, S_place_link_PlacePatience v1, uint64_t v2, int32_t v3);
static inline int32_t f_look_place_link(tn_arr * v0, S_place_link_PlacePatience v1, S_place_link_PlaceSight v2, uint64_t v3);
static void f_suspend(tn_arr * v0, uint64_t v1);
static inline uint8_t f_resume_place_link(tn_arr * v0, S_place_link_PlacePatience v1, uint64_t v2);
static inline int64_t f_best_ping(S_place_link_PlaceTrip v0);
static inline double f__share_place_report(double v0, double v1);
static tn_str * f_opening_place_report(tn_arr * v0, uint8_t v1, uint8_t v2);
static tn_str * f_state_place_report(tn_arr * v0, tn_arr * v1);
static tn_str * f_bots(tn_str * v0, tn_arr * v1, tn_arr * v2);
static tn_str * f_load_place_report(tn_arr * v0, tn_arr * v1, uint8_t v2);
static inline uint8_t f_is_number_pulse_route(tn_str * v0, int32_t v1, int32_t v2);
static inline int32_t f__digits_pulse_route(tn_str * v0, int32_t v1, int32_t v2);
static inline int32_t f__behind_pulse_route(S_pulse_route__Row * v0, int32_t v1);
static tn_str * f__said_pulse_route(S_pulse_route__Row * v0, int32_t v1);
static inline uint8_t f__is_pulse_route(S_pulse_route__Row * v0, int32_t v1, tn_str * v2);
static inline int32_t f__field_pulse_route(S_pulse_route__Row * v0, int32_t v1, tn_str * v2);
static inline uint8_t f__twice_pulse_route(S_pulse_route__Row * v0, int32_t v1);
static inline uint8_t f__is_sound_pulse_route(S_pulse_route__Row * v0);
static inline int32_t f__kind_pulse_route(S_pulse_route__Row * v0, int32_t v1);
static inline uint8_t f__natural(S_pulse_route__Row * v0, int32_t v1, tn_arr * v2, int32_t v3);
static inline uint8_t f__scalar_pulse_route(S_pulse_route__Row * v0, int32_t v1, tn_arr * v2, int32_t v3);
static inline uint8_t f__several_pulse_route(S_pulse_route__Row * v0, int32_t v1, int32_t v2, tn_arr * v3, int32_t v4);
static inline uint8_t f__in_pulse_route(float v0, float v1, float v2);
static inline uint8_t f__is_view(tn_arr * v0, int32_t v1);
static inline uint8_t f__pose_pulse_route(S_pulse_route__Row * v0, int32_t v1, tn_arr * v2, tn_arr * v3, int32_t v4);
static inline uint8_t f__is_region(tn_str * v0);
static inline int32_t f__line_pulse_route(S_pulse_route__Way * v0, tn_str * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4);
static tn_str * f_read_pulse_route(tn_str * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3);
static void f__put_zip_store(S_zip_store__Out * v0, int64_t v1, int32_t v2);
static void f__copy_zip_store(S_zip_store__Out * v0, tn_arr * v1, int32_t v2, int32_t v3);
static void f__record_zip_store(S_zip_store__Out * v0, int64_t v1, int64_t v2, int64_t v3);
static tn_arr * f_pack_zip_store(tn_arr * v0, tn_arr * v1, tn_arr * v2);
static inline uint8_t f__wrong_plugin_text(S_plugin_text__Text * v0, int32_t v1);
static void f__blank_plugin_text(S_plugin_text__Text * v0);
static inline int32_t f__digit_plugin_text(int32_t v0);
static inline int32_t f__four_plugin_text(tn_str * v0, int32_t v1);
static inline uint8_t f__four_fault(S_plugin_text__Text * v0, int32_t v1);
static inline uint8_t f__words_plugin_text(S_plugin_text__Text * v0, int32_t v1);
static inline uint8_t f__is_plugin_text(S_plugin_text__Text * v0, tn_str * v1);
static inline uint8_t f__several_plugin_text(S_plugin_text__Text * v0, int32_t v1, int32_t v2);
static inline uint8_t f__value_plugin_text(S_plugin_text__Text * v0, int32_t v1);
static tn_arr * f_read_plugin_text(tn_str * v0);
static void f__sign_plugin_text(tn_arr * v0, int32_t v1);
static tn_str * f_plain_plugin_text(tn_str * v0);
static inline int64_t f_draw_random(S_random_Pcg * v0);
static inline double f_sin2(double v0);
static inline double f_cos2(double v0);
static inline float f_sin2f(float v0);
static inline float f_cos2f(float v0);
static void f_put_core(tn_arr * v0, int64_t v1, uint64_t v2, int32_t v3, int32_t v4);
static inline uint64_t f_bget(tn_arr * v0, int64_t v1, int32_t v2, int32_t v3);
static inline S_places__Split f__split_places(double v0, int32_t v1);
static tn_str * f__tail_places(int32_t v0, int32_t v1);
static tn_str * f_fixed_places(double v0, int32_t v1);
static tn_str * f_right(tn_str * v0, int32_t v1);
static tn_str * f_left_places(tn_str * v0, int32_t v1);
static tn_str * f__gap_places(int32_t v0);
static S_random_Pcg * f_stream_chances(tn_arr * v0);
static inline int64_t f_below_chances(tn_arr * v0, int64_t v1);
static inline int64_t f_pack_hero_input(S_hero_input_HeroStick v0);
static inline S_hero_input_HeroStick f_unpack_hero_input(int64_t v0);
static inline int32_t f_sector(int64_t v0, int32_t v1);
static inline int32_t f_level_hero_input(int64_t v0, int32_t v1, int64_t v2);
static inline S_hero_input_HeroButton f_button_hero_input(int64_t v0);
static inline int32_t f_way_of(float v0, float v1);
static inline S_hero_input_HeroStick f_stick(float v0, float v1, float v2, float v3, uint8_t v4, int32_t v5, int32_t v6, float v7);
static inline int32_t f_get_byte_words(tn_arr * v0, int32_t v1);
static inline S_vec3 f_shader_new_vec3_float_float_float(float v0, float v1, float v2);
static inline S_real_Fix f_times_real(S_real_Fix v0, int64_t v1);
static inline S_real_Fix f_part_real(S_real_Fix v0, int64_t v1);
static inline S_real_Fix f_whole_real(S_real_Fix v0, int64_t v1);
static inline S_real_Fix f_from_steps_real(S_real_Fix v0, int64_t v1);
static inline S_real_Fix f_ratio_real(S_real_Fix v0, int64_t v1, int64_t v2);
static inline double f_float_real(S_real_Fix v0);
static inline S_real_Fix f_sine_real(S_real_Fix v0);
static inline S_real_Fix f_cosine_real(S_real_Fix v0);
static inline S_real_Float f_times_real_n(S_real_Float v0, int64_t v1);
static inline S_real_Float f_part_real_n(S_real_Float v0, int64_t v1);
static inline S_real_Float f_whole_real_n(S_real_Float v0, int64_t v1);
static inline S_real_Float f_from_steps_real_n(S_real_Float v0, int64_t v1);
static inline S_real_Float f_ratio_real_n(S_real_Float v0, int64_t v1, int64_t v2);
static inline double f_float_real_n(S_real_Float v0);
static inline S_real_Float f_sine_real_n(S_real_Float v0);
static inline S_real_Float f_cosine_real_n(S_real_Float v0);
static void f_home_real_Fix_(tn_arr * v0, int32_t v1, int32_t v2, int64_t v3);
static void f_press_real_Fix_(tn_arr * v0, tn_arr * v1, int64_t v2, S_hero_duel_DuelRules v3);
static inline int32_t f_step_real_Fix__hero_duel(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, int32_t v4, S_hero_duel_DuelRules v5, int64_t v6);
static inline int32_t f_think_real_Fix__hero_duel(tn_arr * v0, tn_arr * v1, int32_t v2, uint64_t v3, tn_arr * v4, tn_arr * v5);
static void f_home_real_Float_(tn_arr * v0, int32_t v1, int32_t v2, int64_t v3);
static void f_press_real_Float_(tn_arr * v0, tn_arr * v1, int64_t v2, S_hero_duel_DuelRules v3);
static inline int32_t f_step_real_Float__hero_duel(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, int32_t v4, S_hero_duel_DuelRules v5, int64_t v6);
static inline int32_t f_think_real_Float__hero_duel(tn_arr * v0, tn_arr * v1, int32_t v2, uint64_t v3, tn_arr * v4, tn_arr * v5);
static inline float f_clamp_f32_(float v0, float v1, float v2);
static inline int32_t f_clamp_int_(int32_t v0, int32_t v1, int32_t v2);
static inline S_real_Fix f_way_x_real_Fix_(int32_t v0, S_real_Fix v1);
static inline S_real_Fix f_way_z_real_Fix_(int32_t v0, S_real_Fix v1);
static void f__go_real_Fix__hero_duel(tn_arr * v0, int32_t v1, S_real_Fix v2, S_real_Fix v3, S_real_Fix v4);
static inline int32_t f__hit_real_Fix_(tn_arr * v0, tn_arr * v1, S_real_Fix v2, S_real_Fix v3, S_real_Fix v4, int32_t v5);
static inline S_real_Float f_way_x_real_Float_(int32_t v0, S_real_Float v1);
static inline S_real_Float f_way_z_real_Float_(int32_t v0, S_real_Float v1);
static void f__go_real_Float__hero_duel(tn_arr * v0, int32_t v1, S_real_Float v2, S_real_Float v3, S_real_Float v4);
static inline int32_t f__hit_real_Float_(tn_arr * v0, tn_arr * v1, S_real_Float v2, S_real_Float v3, S_real_Float v4, int32_t v5);
static inline S_real_Fix f__inside_real_Fix__hero_duel(S_real_Fix v0, S_real_Fix v1);
static inline S_real_Float f__inside_real_Float__hero_duel(S_real_Float v0, S_real_Float v1);
struct c_mesh_reduce_164 { int32_t * p_14; int64_t *o_14; tn_arr * v1; };
static void w_mesh_reduce_161(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_164 *c = c_;
int32_t * p_14 = c->p_14; int64_t *o_14 = c->o_14;
tn_arr * v1 = c->v1;
int32_t v7;
for (int64_t i_14 = lo; i_14 < hi; i_14++) {
v7 = p_14[i_14];
int64_t t_15 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v1->len, 0)) tn_panic(1, 469762106, t_15, v1->len);
int64_t t_16 = ((int64_t *)v1->p)[t_15];
o_14[i_14] = (- t_16);
}
}
static tn_arr * f__crc_tables(void) {
tn_arr * v0;
int32_t v1;
int64_t v2;
int32_t v3;
int32_t v4;
int32_t v5;
tn_arr * t_1 = tn_arr_fill((8 * 256), &(int32_t){ 0 }, 4, 115024593029);
v0 = t_1;
int64_t l_2 = v0->len; void *d_2 = (void *)v0->p;
{
for (v1 = 0; v1 < 256; v1++) { 
v2 = ((int64_t)((int64_t)v1));
{
for (v3 = 0; v3 < 8; v3++) { 
int64_t t_3;
uint8_t t_4 = ((v2 & INT64_C(1)) == INT64_C(1));
switch (t_4) {
case INT64_C(1):
{
t_3 = INT64_C(3988292384);
break;
}
default: {
t_3 = INT64_C(0);
break;
}
}
v2 = ((v2 >> (1 & 63)) ^ t_3);
}

}

int64_t t_5 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)l_2, 0)) tn_panic(1, 115024593033, t_5, l_2);
((int32_t *)d_2)[t_5] = ((int32_t)(v2));
}

}

int32_t t_6 = (8 * 256);
int64_t l_7 = v0->len; void *d_7 = (void *)v0->p;
int64_t t_8 = 256;
int64_t t_9 = INT64_C(0) - t_8;
if (__builtin_expect_with_probability(tn_fits(t_9, 256, t_6, l_7) && tn_fits(INT64_C(0), 256, t_6, l_7), 1, 1.0)) {
for (v4 = 256; v4 < t_6; v4++) { 
int32_t t_10 = ((int32_t *)d_7)[((int64_t)v4 - (int64_t)256)];
v5 = t_10;
int64_t t_11 = (int64_t)v4;
int64_t t_12 = (int64_t)(v5 & 255);
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)l_7, 0)) tn_panic(1, 115024593037, t_12, l_7);
int32_t t_13 = ((int32_t *)d_7)[t_12];
((int32_t *)d_7)[t_11] = (((v5 >> (8 & 31)) & 16777215) ^ t_13);
}
} else {
for (v4 = 256; v4 < t_6; v4++) { 
int64_t t_14 = ((int64_t)v4 - (int64_t)256);
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)l_7, 0)) tn_panic(1, 115024593036, t_14, l_7);
int32_t t_15 = ((int32_t *)d_7)[t_14];
v5 = t_15;
int64_t t_16 = (int64_t)v4;
int64_t t_17 = (int64_t)(v5 & 255);
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)l_7, 0)) tn_panic(1, 115024593037, t_17, l_7);
int32_t t_18 = ((int32_t *)d_7)[t_17];
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)l_7, 0)) tn_panic(1, 115024593037, t_16, l_7);
((int32_t *)d_7)[t_16] = (((v5 >> (8 & 31)) & 16777215) ^ t_18);
}

}

return v0;
}
static inline int32_t f_crc32_digests(tn_arr * v0) {
int32_t t_1 = v0->len;
int32_t t_2 = f_crc32_start(v0, t_1);
return t_2;
}
static inline int32_t f_crc32_start(tn_arr * v0, int32_t v1) {
tn_arr * v2;
int32_t v3;
int32_t v4;
int32_t v5;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
tn_arr * t_2 = f__crc_tables();
v2 = t_2;
v3 = (-1);
v4 = 0;
int64_t l_3 = v0->len; void *d_3 = (void *)v0->p;
int64_t l_4 = v2->len; void *d_4 = (void *)v2->p;
for (;;) { 
int32_t t_5; if (__builtin_expect(__builtin_add_overflow(v4, 8, &t_5), 0)) tn_panic(217, 115024593049, 0, 0);
if (!(t_5 <= v1)) break;
int64_t t_6 = (int64_t)v4;
int64_t i_7 = t_6;
if (__builtin_expect((uint64_t)i_7 >= (uint64_t)(l_3 > 3 ? l_3 - 3 : 0), 0)) { static const int64_t L[] = { 150995098, 150995098, 150995098, 150995098 }; int64_t k = i_7 < 0 || i_7 >= l_3 ? 0 : l_3 - i_7; tn_panic(1, L[k], i_7 + k, l_3); }
const uint8_t *p_7 = (const uint8_t *)d_3 + i_7;
int32_t t_8 = (int32_t)((uint64_t)p_7[0] << 0 | (uint64_t)p_7[1] << 8 | (uint64_t)p_7[2] << 16 | (uint64_t)p_7[3] << 24);
v5 = (v3 ^ t_8);
int64_t t_9 = (((int64_t)7 * (int64_t)256) + (int64_t)(v5 & 255));
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)l_4, 0)) tn_panic(1, 115024593051, t_9, l_4);
int32_t t_10 = ((int32_t *)d_4)[t_9];
int64_t t_11 = (((int64_t)6 * (int64_t)256) + (int64_t)((v5 >> (8 & 31)) & 255));
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)l_4, 0)) tn_panic(1, 115024593051, t_11, l_4);
int32_t t_12 = ((int32_t *)d_4)[t_11];
int64_t t_13 = (((int64_t)5 * (int64_t)256) + (int64_t)((v5 >> (16 & 31)) & 255));
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)l_4, 0)) tn_panic(1, 115024593051, t_13, l_4);
int32_t t_14 = ((int32_t *)d_4)[t_13];
int64_t t_15 = (((int64_t)4 * (int64_t)256) + (int64_t)((v5 >> (24 & 31)) & 255));
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)l_4, 0)) tn_panic(1, 115024593051, t_15, l_4);
int32_t t_16 = ((int32_t *)d_4)[t_15];
int32_t t_17; if (__builtin_expect(__builtin_add_overflow(v4, 4, &t_17), 0)) tn_panic(217, 115024593051, 0, 0);
int64_t t_18 = (int64_t)t_17;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)l_3, 0)) tn_panic(1, 115024593051, t_18, l_3);
int32_t t_19 = ((tn_u8 *)d_3)[t_18];
int64_t t_20 = (((int64_t)3 * (int64_t)256) + (int64_t)t_19);
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)l_4, 0)) tn_panic(1, 115024593051, t_20, l_4);
int32_t t_21 = ((int32_t *)d_4)[t_20];
int32_t t_22; if (__builtin_expect(__builtin_add_overflow(v4, 5, &t_22), 0)) tn_panic(217, 115024593051, 0, 0);
int64_t t_23 = (int64_t)t_22;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)l_3, 0)) tn_panic(1, 115024593051, t_23, l_3);
int32_t t_24 = ((tn_u8 *)d_3)[t_23];
int64_t t_25 = (((int64_t)2 * (int64_t)256) + (int64_t)t_24);
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)l_4, 0)) tn_panic(1, 115024593051, t_25, l_4);
int32_t t_26 = ((int32_t *)d_4)[t_25];
int32_t t_27; if (__builtin_expect(__builtin_add_overflow(v4, 6, &t_27), 0)) tn_panic(217, 115024593051, 0, 0);
int64_t t_28 = (int64_t)t_27;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)l_3, 0)) tn_panic(1, 115024593051, t_28, l_3);
int32_t t_29 = ((tn_u8 *)d_3)[t_28];
int64_t t_30 = ((int64_t)256 + (int64_t)t_29);
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)l_4, 0)) tn_panic(1, 115024593051, t_30, l_4);
int32_t t_31 = ((int32_t *)d_4)[t_30];
int32_t t_32; if (__builtin_expect(__builtin_add_overflow(v4, 7, &t_32), 0)) tn_panic(217, 115024593051, 0, 0);
int64_t t_33 = (int64_t)t_32;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)l_3, 0)) tn_panic(1, 115024593051, t_33, l_3);
int32_t t_34 = ((tn_u8 *)d_3)[t_33];
int64_t t_35 = (int64_t)t_34;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)l_4, 0)) tn_panic(1, 115024593051, t_35, l_4);
int32_t t_36 = ((int32_t *)d_4)[t_35];
v3 = (((((((t_10 ^ t_12) ^ t_14) ^ t_16) ^ t_21) ^ t_26) ^ t_31) ^ t_36);
int32_t t_37; if (__builtin_expect(__builtin_add_overflow(v4, 8, &t_37), 0)) tn_panic(217, 115024593052, 0, 0);
v4 = t_37;
}


int64_t l_38 = v0->len; void *d_38 = (void *)v0->p;
int64_t l_39 = v2->len; void *d_39 = (void *)v2->p;
for (;;) { 
if (!(v4 < v1)) break;
int64_t t_40 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)l_38, 0)) tn_panic(1, 115024593055, t_40, l_38);
int32_t t_41 = ((tn_u8 *)d_38)[t_40];
int64_t t_42 = (int64_t)((v3 ^ t_41) & 255);
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)l_39, 0)) tn_panic(1, 115024593055, t_42, l_39);
int32_t t_43 = ((int32_t *)d_39)[t_42];
v3 = (((v3 >> (8 & 31)) & 16777215) ^ t_43);
v4 = (v4 + 1);
}


int32_t t_44 = (~v3);
tn_release(mark); tn_del_out(dr_1); return t_44;
}
static inline int32_t f_door_guest(tn_arr * v0, tn_arr * v1) {
int32_t t_1 = f_guest(v0, v1);
return t_1;
}
static void f_door_head(int32_t v0, tn_arr * v1) {
f_head_place_door(v0, v1);
}
static inline int32_t f_door_hello(tn_arr * v0, tn_arr * v1, tn_arr * v2) {
int32_t t_1 = f_hello_place_door(v0, v1, v2);
return t_1;
}
static inline S_place_door_PlaceHello f_door_read_hello(tn_arr * v0) {
S_place_door_PlaceHello t_1 = f_read_hello_place_door(v0);
return t_1;
}
static inline uint8_t f_door_is_proof(tn_arr * v0, int32_t v1) {
uint8_t t_1 = f_is_proof(v0, v1);
return t_1;
}
static inline S_place_door_PlaceReply f_door_reply(tn_arr * v0, uint8_t v1) {
S_place_door_PlaceReply t_1 = f_reply_place_door(v0, v1);
return t_1;
}
static inline S_place_door_PlaceSource f_door_source(tn_arr * v0) {
S_place_door_PlaceSource t_1 = f_source_place_door(v0);
return t_1;
}
static inline uint8_t f_door_may(tn_arr * v0, double v1, double v2, uint64_t v3) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = 0;
uint8_t t_1 = f_may_place_door(v0, v1, v2, v3);
return t_1;
}
static inline uint8_t f_door_full(S_place_door_PlaceBucket v0, double v1, double v2, uint64_t v3) {
uint8_t t_1 = f_full_place_door(v0, v1, v2, v3);
return t_1;
}
static inline S_place_link_PlaceTrip f_trip_start(uint64_t v0) {
S_place_link_PlaceTrip t_1 = f_start_place_link(v0);
return t_1;
}
static void f_trip_dial(tn_arr * v0, uint64_t v1) {
f_dial(v0, v1);
}
static void f_trip_lost(tn_arr * v0, S_place_link_PlacePatience v1, uint64_t v2, int32_t v3) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = 0;
f_lost_place_link(v0, v1, v2, v3);
}
static inline int32_t f_trip_look(tn_arr * v0, S_place_link_PlacePatience v1, S_place_link_PlaceSight v2, uint64_t v3) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = 0;
int32_t t_1 = f_look_place_link(v0, v1, v2, v3);
return t_1;
}
static void f_trip_suspend(tn_arr * v0, uint64_t v1) {
f_suspend(v0, v1);
}
static inline uint8_t f_trip_resume(tn_arr * v0, S_place_link_PlacePatience v1, uint64_t v2) {
uint8_t t_1 = f_resume_place_link(v0, v1, v2);
return t_1;
}
static inline int64_t f_trip_ping(S_place_link_PlaceTrip v0) {
int64_t t_1 = f_best_ping(v0);
return t_1;
}
static void f_bot_start(tn_arr * v0) {
f_start_place_bot(v0);
}
static inline uint8_t f_bot_tick(tn_arr * v0, float v1, uint8_t v2) {
uint8_t t_1 = f_tick_place_bot(v0, v1, v2);
return t_1;
}
static inline int32_t f_bot_choose(tn_arr * v0, int32_t v1) {
int32_t t_1 = f_choose_place_bot(v0, v1);
return t_1;
}
static inline S_place_bot_PlaceBotMove f_bot_think(tn_arr * v0, S_place_bot_PlaceBotView v1) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = 0;
S_place_bot_PlaceBotMove t_1 = f_think(v0, v1);
return t_1;
}
static tn_arr * f_screen_texts(void) {
tn_arr * t_1 = f_texts_actor_screen();
return t_1;
}
static inline int32_t f_screen_over(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, float v5, float v6, float v7) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = 0;
int32_t t_1 = f_over_actor_screen(v0, v1, v2, v3, v4, v5, v6, v7);
return t_1;
}
static inline int32_t f_screen_panel(tn_arr * v0, tn_arr * v1, tn_arr * v2) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = 0;
int32_t t_1 = f_panel(v0, v1, v2);
return t_1;
}
static inline int32_t f_screen_wall(tn_arr * v0, S_actor_screen_ScreenCircle v1, double v2, double v3, double v4) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = 0;
int32_t t_1 = f_wall(v0, v1, v2, v3, v4);
return t_1;
}
static inline int32_t f_screen_feel(tn_arr * v0, int64_t v1, int64_t v2, int64_t v3, int64_t v4, uint8_t v5, double v6) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = 0;
int32_t t_1 = f_feel_actor_screen(v0, v1, v2, v3, v4, v5, v6);
return t_1;
}
static tn_arr * f_touch_names(void) {
tn_arr * t_1 = f_names_actor_touch();
return t_1;
}
static inline int32_t f_touch_spots(tn_arr * v0, S_actor_touch_TouchPlayer v1) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = 0;
int32_t t_1 = f_spots(v0, v1);
return t_1;
}
static tn_str * f_duel_map(int32_t v0, int32_t v1, int32_t v2) {
tn_str * t_1 = f_map_hero_duel(v0, v1, v2);
return t_1;
}
static inline int32_t f_duel_verdict(tn_arr * v0, S_hero_duel_DuelRules v1, int64_t v2) {
int32_t t_1 = f_verdict_hero_duel(v0, v1, v2);
return t_1;
}
static void f_duel_steer(tn_arr * v0, int64_t v1) {
f_steer_hero_duel(v0, v1);
}
static void f_duel_home(tn_arr * v0, int32_t v1, int32_t v2, int64_t v3) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = 0;
f_home_real_Fix_(v0, v1, v2, v3);
}
static void f_duel_press(tn_arr * v0, tn_arr * v1, int64_t v2, S_hero_duel_DuelRules v3) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = 0;
f_press_real_Fix_(v0, v1, v2, v3);
}
static inline int32_t f_duel_step(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, int32_t v4, S_hero_duel_DuelRules v5, int64_t v6) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = 0;
int32_t t_1 = f_step_real_Fix__hero_duel(v0, v1, v2, v3, v4, v5, v6);
return t_1;
}
static inline int32_t f_duel_think(tn_arr * v0, tn_arr * v1, int32_t v2, uint64_t v3, tn_arr * v4, tn_arr * v5) {
int32_t t_1 = f_think_real_Fix__hero_duel(v0, v1, v2, v3, v4, v5);
return t_1;
}
static void f_duel_home_float(tn_arr * v0, int32_t v1, int32_t v2, int64_t v3) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = 0;
f_home_real_Float_(v0, v1, v2, v3);
}
static void f_duel_press_float(tn_arr * v0, tn_arr * v1, int64_t v2, S_hero_duel_DuelRules v3) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = 0;
f_press_real_Float_(v0, v1, v2, v3);
}
static inline int32_t f_duel_step_float(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, int32_t v4, S_hero_duel_DuelRules v5, int64_t v6) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = 0;
int32_t t_1 = f_step_real_Float__hero_duel(v0, v1, v2, v3, v4, v5, v6);
return t_1;
}
static inline int32_t f_duel_think_float(tn_arr * v0, tn_arr * v1, int32_t v2, uint64_t v3, tn_arr * v4, tn_arr * v5) {
int32_t t_1 = f_think_real_Float__hero_duel(v0, v1, v2, v3, v4, v5);
return t_1;
}
static void f_battle_times(tn_arr * v0, tn_arr * v1) {
f_times_battle_report(v0, v1);
}
static tn_str * f_battle_line(tn_arr * v0, tn_arr * v1) {
tn_str * t_1 = f_line_battle_report(v0, v1);
return t_1;
}
static tn_arr * f_hands_names(void) {
tn_arr * t_1 = f_names_actor_hands();
return t_1;
}
static void f_hands_press(tn_arr * v0, int32_t v1) {
f_press_actor_hands(v0, v1);
}
static void f_hands_let_go(tn_arr * v0) {
f_let_go_actor_hands(v0);
}
static void f_hands_forget(tn_arr * v0) {
f_forget_actor_hands(v0);
}
static inline S_actor_hands_ActorSaid f_hands_say(S_actor_hands_ActorHands v0, float v1, float v2, uint8_t v3, uint8_t v4) {
S_actor_hands_ActorSaid t_1 = f_say_actor_hands(v0, v1, v2, v3, v4);
return t_1;
}
static inline int32_t f_pad_kind(tn_str * v0) {
int32_t t_1 = f_kind_of_pad_cursor(v0);
return t_1;
}
static inline S_pad_cursor_PadPan f_pad_frame(tn_arr * v0, tn_arr * v1, S_pad_cursor_PadRules v2, S_pad_cursor_PadSticks v3, float v4, float v5, float v6, tn_arr * v7, tn_arr * v8, tn_arr * v9, tn_arr * v10) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = 0;
S_pad_cursor_PadPan t_1 = f_frame_pad_cursor(v0, v1, v2, v3, v4, v5, v6, v7, v8, v9, v10);
return t_1;
}
static inline uint8_t f_match_file_name(tn_str * v0) {
uint8_t t_1 = f_is_name_match_file(v0);
return t_1;
}
static inline int32_t f_match_file_kind(tn_str * v0, tn_str * v1, uint8_t v2) {
int32_t t_1 = f_kind_of_match_file(v0, v1, v2);
return t_1;
}
static tn_arr * f_match_file_head(tn_str * v0, tn_str * v1, uint64_t v2, uint64_t v3, uint8_t v4, int32_t v5) {
tn_arr * t_1 = f_head_match_file(v0, v1, v2, v3, v4, v5);
return t_1;
}
static inline S_match_file_MatchPlaces f_match_file_places(tn_arr * v0, uint8_t v1, tn_arr * v2) {
S_match_file_MatchPlaces t_1 = f_places_match_file(v0, v1, v2);
return t_1;
}
static tn_str * f_pulse_route_read(tn_str * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3) {
tn_str * t_1 = f_read_pulse_route(v0, v1, v2, v3);
return t_1;
}
static inline int64_t f_city_chance(uint64_t v0, int32_t v1) {
int64_t t_1 = f_chance_city_load(v0, v1);
return t_1;
}
static inline uint8_t f_city_wander(tn_arr * v0, uint64_t v1) {
uint8_t t_1 = f_wander(v0, v1);
return t_1;
}
static void f_city_times(tn_arr * v0, tn_arr * v1) {
f_times_city_load(v0, v1);
}
static tn_str * f_city_run(tn_str * v0, tn_arr * v1, tn_arr * v2) {
tn_str * t_1 = f_run_city_load(v0, v1, v2);
return t_1;
}
static tn_str * f_city_top(tn_arr * v0, tn_arr * v1, int64_t v2) {
tn_str * t_1 = f_top(v0, v1, v2);
return t_1;
}
static tn_str * f_city_state(tn_arr * v0, tn_arr * v1) {
tn_str * t_1 = f_state_city_load(v0, v1);
return t_1;
}
static tn_str * f_city_far(tn_arr * v0) {
tn_str * t_1 = f_far_city_load(v0);
return t_1;
}
static tn_str * f_place_opening(tn_arr * v0, uint8_t v1, uint8_t v2) {
tn_str * t_1 = f_opening_place_report(v0, v1, v2);
return t_1;
}
static tn_str * f_place_state(tn_arr * v0, tn_arr * v1) {
tn_str * t_1 = f_state_place_report(v0, v1);
return t_1;
}
static tn_str * f_place_bots(tn_str * v0, tn_arr * v1, tn_arr * v2) {
tn_str * t_1 = f_bots(v0, v1, v2);
return t_1;
}
static tn_str * f_place_load(tn_arr * v0, tn_arr * v1, uint8_t v2) {
tn_str * t_1 = f_load_place_report(v0, v1, v2);
return t_1;
}
static tn_str * f_match_ways(tn_str * v0, tn_arr * v1, tn_arr * v2) {
tn_str * t_1 = f_ways_headless_report(v0, v1, v2);
return t_1;
}
static tn_str * f_match_solver(tn_str * v0, tn_arr * v1, tn_arr * v2) {
tn_str * t_1 = f_solver(v0, v1, v2);
return t_1;
}
static inline int32_t f_match_row(double v0) {
int32_t t_1 = f_row_headless_report(v0);
return t_1;
}
static tn_str * f_match_rows(tn_arr * v0, tn_arr * v1) {
tn_str * t_1 = f_rows_headless_report(v0, v1);
return t_1;
}
static tn_str * f_match_profile(tn_arr * v0, tn_arr * v1, int64_t v2) {
tn_str * t_1 = f_profile_headless_report(v0, v1, v2);
return t_1;
}
static tn_str * f_match_group(tn_str * v0, uint8_t v1, tn_arr * v2, double v3) {
tn_str * t_1 = f_group(v0, v1, v2, v3);
return t_1;
}
static tn_str * f_match_player(tn_str * v0, tn_arr * v1, tn_arr * v2) {
tn_str * t_1 = f_player(v0, v1, v2);
return t_1;
}
static tn_arr * f_card_pages(tn_arr * v0, tn_str * v1) {
tn_arr * t_1 = f_pages_client_card(v0, v1);
return t_1;
}
static tn_str * f_card_name(tn_str * v0) {
tn_str * t_1 = f_name_client_card(v0);
return t_1;
}
static tn_str * f_card_back(tn_str * v0) {
tn_str * t_1 = f_back_client_card(v0);
return t_1;
}
static tn_arr * f_card_cells(int32_t v0, tn_arr * v1) {
tn_arr * t_1 = f_cells_client_card(v0, v1);
return t_1;
}
static tn_str * f_card_cell(int32_t v0, int32_t v1, int32_t v2) {
tn_str * t_1 = f_cell_style(v0, v1, v2);
return t_1;
}
static tn_str * f_card_size(int32_t v0) {
tn_str * t_1 = f_card_style(v0);
return t_1;
}
static tn_str * f_mark_frame(float v0, float v1, float v2, float v3, float v4) {
tn_str * t_1 = f_frame_client_marks(v0, v1, v2, v3, v4);
return t_1;
}
static tn_str * f_mark_counter(float v0, float v1, float v2) {
tn_str * t_1 = f_counter(v0, v1, v2);
return t_1;
}
static tn_str * f_mark_button(float v0, float v1, float v2, float v3, float v4) {
tn_str * t_1 = f_button_client_marks(v0, v1, v2, v3, v4);
return t_1;
}
static tn_arr * f_mark_flag(float v0, float v1, float v2, S_vec3 v3) {
tn_arr * t_1 = f_flag_client_marks(v0, v1, v2, v3);
return t_1;
}
static tn_arr * f_mark_strokes(tn_arr * v0, float v1, S_vec3 v2) {
tn_arr * t_1 = f_strokes_client_marks(v0, v1, v2);
return t_1;
}
static tn_str * f_mark_ring(float v0, float v1, float v2, uint8_t v3) {
tn_str * t_1 = f_ring_client_marks(v0, v1, v2, v3);
return t_1;
}
static tn_str * f_mark_sent(float v0, float v1, float v2, float v3, float v4, uint8_t v5, uint8_t v6) {
tn_str * t_1 = f_sent_client_marks(v0, v1, v2, v3, v4, v5, v6);
return t_1;
}
static tn_str * f_mark_line(float v0, float v1, float v2, float v3, float v4) {
tn_str * t_1 = f_line_client_marks(v0, v1, v2, v3, v4);
return t_1;
}
static tn_str * f_mark_hint(float v0, float v1, float v2, float v3, float v4, float v5, uint8_t v6) {
tn_str * t_1 = f_hint_client_marks(v0, v1, v2, v3, v4, v5, v6);
return t_1;
}
static inline S_game_rows_Doc * f__scene_clients(tn_arr * v0, tn_arr * v1) {
S_game_rows_Doc * t_1 = tn_alloc(sizeof(S_game_rows_Doc));
t_1->f0 = v0;
t_1->f1 = v0;
t_1->f2 = v1;
return t_1;
}
static tn_enum * f_place_settings(tn_arr * v0, tn_arr * v1) {
S_game_rows_Doc * t_1 = f__scene_clients(v0, v1);
tn_enum * t_2 = f_read_place_config(t_1);
return t_2;
}
static tn_enum * f_place_delivery(tn_arr * v0, tn_arr * v1, int32_t v2) {
S_game_rows_Doc * t_1 = f__scene_clients(v0, v1);
tn_enum * t_2 = f_delivery(t_1, v2);
return t_2;
}
static tn_arr * f_city_deals_at(tn_str * v0, tn_str * v1, S_city_deals_DealDoor v2, tn_arr * v3, tn_arr * v4, tn_arr * v5) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = 0;
tn_arr * t_1 = f_choices(v0, v1, v2, v3, v4, v5);
return t_1;
}
static inline int32_t f_city_door(tn_arr * v0, int64_t v1) {
int32_t t_1 = f_nearest_city_deals(v0, v1);
return t_1;
}
static tn_arr * f_zip_pack(tn_arr * v0, tn_arr * v1, tn_arr * v2) {
tn_arr * t_1 = f_pack_zip_store(v0, v1, v2);
return t_1;
}
static tn_arr * f_lobby_install(tn_str * v0, tn_arr * v1) {
tn_arr * t_1 = f_install(v0, v1);
return t_1;
}
static tn_str * f_lobby_installed(uint64_t v0, tn_str * v1, tn_str * v2) {
tn_str * t_1 = f_installed(v0, v1, v2);
return t_1;
}
static tn_str * f_lobby_clock(int64_t v0) {
tn_str * t_1 = f_clock_lobby(v0);
return t_1;
}
static inline int32_t f_lobby_queue(int32_t v0, uint8_t v1) {
int32_t t_1 = f_queue_state(v0, v1);
return t_1;
}
static tn_str * f_lobby_note(int32_t v0, uint8_t v1) {
tn_str * t_1 = f_queue_note(v0, v1);
return t_1;
}
static inline int32_t f_lobby_doors(int32_t v0, int32_t v1, int32_t v2, uint8_t v3) {
int32_t t_1 = f_room_doors(v0, v1, v2, v3);
return t_1;
}
static tn_arr * f_lobby_seats(S_lobby_LobbyRoom v0, uint8_t v1, tn_arr * v2, tn_arr * v3) {
tn_arr * t_1 = f_seats_lobby(v0, v1, v2, v3);
return t_1;
}
static inline float f_load_reach(float v0, float v1, float v2) {
float t_1 = f_reach_load_plan(v0, v1, v2);
return t_1;
}
static inline float f_load_far(float v0, float v1, float v2) {
float t_1 = f_far_load_plan(v0, v1, v2);
return t_1;
}
static void f_load_marks(tn_arr * v0, tn_arr * v1, S_vec2 v2, float v3, float v4, uint8_t v5, tn_arr * v6) {
f_marks_load_plan(v0, v1, v2, v3, v4, v5, v6);
}
static void f_load_tasks(tn_arr * v0, tn_arr * v1, float v2, uint8_t v3, uint8_t v4, tn_arr * v5) {
f_tasks(v0, v1, v2, v3, v4, v5);
}
static inline int32_t f_load_nearest(tn_arr * v0, tn_arr * v1, S_vec2 v2, tn_arr * v3) {
int32_t t_1 = f_nearest_load_plan(v0, v1, v2, v3);
return t_1;
}
static inline int32_t f_load_warmup(tn_str * v0, int32_t v1) {
int32_t t_1 = f_warmup(v0, v1);
return t_1;
}
static inline float f_load_progress(float v0, float v1, int32_t v2, uint8_t v3) {
float t_1 = f_progress_load_plan(v0, v1, v2, v3);
return t_1;
}
static tn_str * f_ecology_page_of(tn_arr * v0, tn_arr * v1) {
tn_str * t_1 = f_page_ecology_page(v0, v1);
return t_1;
}
static inline S_real_Fix f___real(S_real_Fix v0, S_real_Fix v1) {
int64_t t_1 = v0.f0;
int64_t t_2 = v1.f0;
return ((S_real_Fix){ .f0 = (t_1 + t_2) });
}
static inline S_real_Fix f___real_n(S_real_Fix v0, S_real_Fix v1) {
int64_t t_1 = v0.f0;
int64_t t_2 = v1.f0;
return ((S_real_Fix){ .f0 = (t_1 - t_2) });
}
static inline S_real_Fix f___real_n_2(S_real_Fix v0, S_real_Fix v1) {
int64_t t_1 = v0.f0;
int64_t t_2 = v1.f0;
tn_i128 t_3 = (((tn_i128)((tn_i128)t_1)) * ((tn_i128)((tn_i128)t_2))) + ((tn_i128)((tn_u128)UINT64_C(0) << 64 | UINT64_C(32768)));
return ((S_real_Fix){ .f0 = ((int64_t)((t_3 >> (16 & 127)))) });
}
static inline uint8_t f___real_n_4(S_real_Fix v0, S_real_Fix v1) {
int64_t t_1 = v0.f0;
int64_t t_2 = v1.f0;
return (t_1 < t_2);
}
static inline int64_t f__wave_real(int64_t v0) {
int32_t v1;
int32_t v2;
int32_t v3;
int32_t v4;
int32_t v5;
int32_t v6;
int32_t v7;
int32_t v8;
v1 = ((int32_t)(v0 & INT64_C(65535)));
v2 = (v1 >> (14 & 31));
v3 = (- (v2 & 1));
int32_t t_1; if (__builtin_expect(__builtin_sub_overflow(((v1 & 16383) ^ v3), v3, &t_1), 0)) tn_panic(217, 124000403630, 0, 0);
int32_t t_2; if (__builtin_expect(__builtin_add_overflow(t_1, (v3 & 16384), &t_2), 0)) tn_panic(217, 124000403630, 0, 0);
v4 = t_2;
v5 = (v4 >> (4 & 31));
S_0globals * t_3 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_4 = t_3->f3;
int64_t t_5 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 124000403632, t_5, t_4->len);
int32_t t_6 = ((int32_t *)t_4->p)[t_5];
v6 = t_6;
S_0globals * t_7 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_8 = t_7->f3;
int64_t t_9 = ((int64_t)v5 + (int64_t)1);
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)t_8->len, 0)) tn_panic(1, 124000403633, t_9, t_8->len);
int32_t t_10 = ((int32_t *)t_8->p)[t_9];
int32_t t_11; if (__builtin_expect(__builtin_sub_overflow(t_10, v6, &t_11), 0)) tn_panic(217, 124000403633, 0, 0);
int32_t t_12; if (__builtin_expect(__builtin_mul_overflow(t_11, (v4 & 15), &t_12), 0)) tn_panic(217, 124000403633, 0, 0);
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(t_12, 8, &t_13), 0)) tn_panic(217, 124000403633, 0, 0);
int32_t t_14; if (__builtin_expect(__builtin_add_overflow(v6, (t_13 >> (4 & 31)), &t_14), 0)) tn_panic(217, 124000403633, 0, 0);
v7 = t_14;
v8 = (- (v2 >> (1 & 31)));
return ((((int64_t)v7) ^ ((int64_t)v8)) - ((int64_t)v8));
}
static inline S_real_Float f___real_n_5(S_real_Float v0, S_real_Float v1) {
double t_1 = v0.f0;
double t_2 = v1.f0;
return ((S_real_Float){ .f0 = (t_1 + t_2) });
}
static inline S_real_Float f___real_n_6(S_real_Float v0, S_real_Float v1) {
double t_1 = v0.f0;
double t_2 = v1.f0;
return ((S_real_Float){ .f0 = (t_1 - t_2) });
}
static inline S_real_Float f___real_n_7(S_real_Float v0, S_real_Float v1) {
double t_1 = v0.f0;
double t_2 = v1.f0;
return ((S_real_Float){ .f0 = (t_1 * t_2) });
}
static inline S_real_Float f___real_n_8(S_real_Float v0, S_real_Float v1) {
double t_1 = v1.f0;
if ((t_1 == (0.0))) {
double t_2;
double t_3 = v0.f0;
uint8_t t_4 = (t_3 >= (0.0));
switch (t_4) {
case INT64_C(1):
{
t_2 = (1.7976931348623157e308);
break;
}
default: {
t_2 = (-1.7976931348623157e308);
break;
}
}
return ((S_real_Float){ .f0 = t_2 });
}
double t_5 = v0.f0;
double t_6 = v1.f0;
return ((S_real_Float){ .f0 = (t_5 / t_6) });
}
static inline uint8_t f___real_n_9(S_real_Float v0, S_real_Float v1) {
double t_1 = v0.f0;
double t_2 = v1.f0;
return ((uint8_t)tn_lt_f64(t_1, t_2));
}
static inline double f_sin(double v0) { return x_sin(v0); }
static inline double f_cos(double v0) { return x_cos(v0); }
static inline double f_atan2(double v0, double v1) { return x_atan2(v0, v1); }
static inline double f_round(double v0) { return x_round(v0); }
static inline float f_sinf(float v0) { return x_sinf(v0); }
static inline float f_atan2f_math(float v0, float v1) { return x_atan2f(v0, v1); }
static inline float f_roundf_math(float v0) { return x_roundf(v0); }
static void f_put_le(tn_arr * v0, int32_t v1, uint64_t v2, int32_t v3) {
int32_t v4;
int32_t v5;
uint8_t t_1 = (v3 >= 1);
if (t_1) {
t_1 = (v3 <= 8);
}
if (__builtin_expect(!t_1, 0)) tn_panic(8, 41607495715, 0, 0);
int64_t t_2 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v0->len, 0)) tn_panic(1, 41607495716, t_2, v0->len);
int32_t t_3 = ((tn_u8 *)v0->p)[t_2];
v4 = t_3;
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(v1, v3, &t_4), 0)) tn_panic(217, 41607495717, 0, 0);
int32_t t_5; if (__builtin_expect(__builtin_sub_overflow(t_4, 1, &t_5), 0)) tn_panic(217, 41607495717, 0, 0);
int64_t t_6 = (int64_t)t_5;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v0->len, 0)) tn_panic(1, 41607495717, t_6, v0->len);
int32_t t_7 = ((tn_u8 *)v0->p)[t_6];
v5 = t_7;
f_put_core(v0, ((int64_t)((int64_t)v1)), v2, v3, 0);
}
static inline uint64_t f_get_le(tn_arr * v0, int32_t v1, int32_t v2) {
int32_t v3;
int32_t v4;
uint8_t t_1 = (v2 >= 1);
if (t_1) {
t_1 = (v2 <= 8);
}
if (__builtin_expect(!t_1, 0)) tn_panic(8, 41607495728, 0, 0);
int64_t t_2 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v0->len, 0)) tn_panic(1, 41607495729, t_2, v0->len);
int32_t t_3 = ((tn_u8 *)v0->p)[t_2];
v3 = t_3;
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(v1, v2, &t_4), 0)) tn_panic(217, 41607495730, 0, 0);
int32_t t_5; if (__builtin_expect(__builtin_sub_overflow(t_4, 1, &t_5), 0)) tn_panic(217, 41607495730, 0, 0);
int64_t t_6 = (int64_t)t_5;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v0->len, 0)) tn_panic(1, 41607495730, t_6, v0->len);
int32_t t_7 = ((tn_u8 *)v0->p)[t_6];
v4 = t_7;
uint64_t t_8 = f_bget(v0, ((int64_t)((int64_t)v1)), v2, 0);
return t_8;
}
static __attribute__((always_inline)) inline tn_str * f_decimal_amounts__4(double v0, int32_t v1) {
double v2;
int32_t v3;
int32_t v4;
int64_t v5;
double v6;
double v7;
double v8;
int32_t v9;
double v10;
tn_str * v11;
tn_str * v12;
if (((v0 - v0) != (0.0))) {
tn_str * t_1 = f_decimal_amounts((0.0), v1);
return t_1;
}
double t_2 = fabs(v0);
double t_3 = tn_min_f64(t_2, (9.223372036854775e18));
v2 = t_3;
v3 = 1;
int32_t t_4 = v1;
{
for (v4 = 0; v4 < t_4; v4++) { 
int32_t t_5; if (__builtin_expect(__builtin_mul_overflow(v3, 10, &t_5), 0)) tn_panic(217, 108078825482, 0, 0);
v3 = t_5;
}

}

int64_t t_6 = tn_f2i(v2);
v5 = t_6;
v6 = (v2 - ((double)v5));
double t_7 = floor((v6 * (67108864.0)));
v7 = (t_7 / (67108864.0));
v8 = ((v6 - v7) * ((double)v3));
int32_t t_8 = tn_f2i32((v7 * ((double)v3)));
v9 = t_8;
v10 = (((v7 * ((double)v3)) - ((double)v9)) - (0.5));
uint8_t t_9 = ((uint8_t)tn_lt_f64((- v8), v10));
if (!t_9) {
uint8_t t_10 = (v10 == (- v8));
if (t_10) {
int64_t t_11;
uint8_t t_12 = (v1 == 0);
switch (t_12) {
case INT64_C(1):
{
int64_t t_13 = INT64_C(2);
t_11 = (v5 % t_13);
break;
}
default: {
int64_t t_14 = ((int64_t)((int64_t)v9));
int64_t t_15 = INT64_C(2);
t_11 = (t_14 % t_15);
break;
}
}
t_10 = (t_11 == INT64_C(1));
}
t_9 = t_10;
}
if (t_9) {
int32_t t_16; if (__builtin_expect(__builtin_add_overflow(v9, 1, &t_16), 0)) tn_panic(217, 108078825490, 0, 0);
v9 = t_16;
}
if ((v9 == v3)) {
v9 = 0;
v5 = (v5 + INT64_C(1));
}
tn_str * t_17;
uint8_t t_18 = ((uint8_t)tn_lt_f64(v0, (0.0)));
switch (t_18) {
case INT64_C(1):
{
static const struct { int32_t len; char d[2]; } s_19 = { 1, { 45,0 } };
t_17 = ((tn_str *)&s_19);
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_20 = { 0, { 0 } };
t_17 = ((tn_str *)&s_20);
break;
}
}
v11 = t_17;
if ((v1 == 0)) {
_Alignas(8) char b_21[72];
tn_str * t_22 = tn_str_int_at(b_21, v5);
tn_str * t_23 = tn_concat(v11, t_22);
return t_23;
}
tn_str * t_24 = tn_str_int(v9);
v12 = t_24;
_Alignas(8) char b_25[72];
tn_str * t_26 = tn_str_int_at(b_25, v5);
static const struct { int32_t len; char d[2]; } s_27 = { 1, { 46,0 } };
static const struct { int32_t len; char d[7]; } s_28 = { 6, { 48,48,48,48,48,48,0 } };
int32_t t_29 = v12->len;
int32_t t_30; if (__builtin_expect(__builtin_sub_overflow(v1, t_29, &t_30), 0)) tn_panic(217, 108078825498, 0, 0);
tn_str * t_31 = tn_slice(((tn_str *)&s_28), 0, (int64_t)t_30, 108078825498);
tn_str * t_32 = tn_concat_n((tn_str *[]){ v11, t_26, ((tn_str *)&s_27), t_31, v12 }, 5);
return t_32;
}
static __attribute__((always_inline)) inline tn_str * f_decimal_amounts__3(double v0, int32_t v1) {
double v2;
int32_t v3;
int32_t v4;
int64_t v5;
double v6;
double v7;
double v8;
int32_t v9;
double v10;
tn_str * v11;
tn_str * v12;
if (((v0 - v0) != (0.0))) {
tn_str * t_1 = f_decimal_amounts__4((0.0), v1);
return t_1;
}
double t_2 = fabs(v0);
double t_3 = tn_min_f64(t_2, (9.223372036854775e18));
v2 = t_3;
v3 = 1;
int32_t t_4 = v1;
{
for (v4 = 0; v4 < t_4; v4++) { 
int32_t t_5; if (__builtin_expect(__builtin_mul_overflow(v3, 10, &t_5), 0)) tn_panic(217, 108078825482, 0, 0);
v3 = t_5;
}

}

int64_t t_6 = tn_f2i(v2);
v5 = t_6;
v6 = (v2 - ((double)v5));
double t_7 = floor((v6 * (67108864.0)));
v7 = (t_7 / (67108864.0));
v8 = ((v6 - v7) * ((double)v3));
int32_t t_8 = tn_f2i32((v7 * ((double)v3)));
v9 = t_8;
v10 = (((v7 * ((double)v3)) - ((double)v9)) - (0.5));
uint8_t t_9 = ((uint8_t)tn_lt_f64((- v8), v10));
if (!t_9) {
uint8_t t_10 = (v10 == (- v8));
if (t_10) {
int64_t t_11;
uint8_t t_12 = (v1 == 0);
switch (t_12) {
case INT64_C(1):
{
int64_t t_13 = INT64_C(2);
t_11 = (v5 % t_13);
break;
}
default: {
int64_t t_14 = ((int64_t)((int64_t)v9));
int64_t t_15 = INT64_C(2);
t_11 = (t_14 % t_15);
break;
}
}
t_10 = (t_11 == INT64_C(1));
}
t_9 = t_10;
}
if (t_9) {
int32_t t_16; if (__builtin_expect(__builtin_add_overflow(v9, 1, &t_16), 0)) tn_panic(217, 108078825490, 0, 0);
v9 = t_16;
}
if ((v9 == v3)) {
v9 = 0;
v5 = (v5 + INT64_C(1));
}
tn_str * t_17;
uint8_t t_18 = ((uint8_t)tn_lt_f64(v0, (0.0)));
switch (t_18) {
case INT64_C(1):
{
static const struct { int32_t len; char d[2]; } s_19 = { 1, { 45,0 } };
t_17 = ((tn_str *)&s_19);
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_20 = { 0, { 0 } };
t_17 = ((tn_str *)&s_20);
break;
}
}
v11 = t_17;
if ((v1 == 0)) {
_Alignas(8) char b_21[72];
tn_str * t_22 = tn_str_int_at(b_21, v5);
tn_str * t_23 = tn_concat(v11, t_22);
return t_23;
}
tn_str * t_24 = tn_str_int(v9);
v12 = t_24;
_Alignas(8) char b_25[72];
tn_str * t_26 = tn_str_int_at(b_25, v5);
static const struct { int32_t len; char d[2]; } s_27 = { 1, { 46,0 } };
static const struct { int32_t len; char d[7]; } s_28 = { 6, { 48,48,48,48,48,48,0 } };
int32_t t_29 = v12->len;
int32_t t_30; if (__builtin_expect(__builtin_sub_overflow(v1, t_29, &t_30), 0)) tn_panic(217, 108078825498, 0, 0);
tn_str * t_31 = tn_slice(((tn_str *)&s_28), 0, (int64_t)t_30, 108078825498);
tn_str * t_32 = tn_concat_n((tn_str *[]){ v11, t_26, ((tn_str *)&s_27), t_31, v12 }, 5);
return t_32;
}
static __attribute__((always_inline)) inline tn_str * f_decimal_amounts__2(double v0, int32_t v1) {
double v2;
int32_t v3;
int32_t v4;
int64_t v5;
double v6;
double v7;
double v8;
int32_t v9;
double v10;
tn_str * v11;
tn_str * v12;
if (((v0 - v0) != (0.0))) {
tn_str * t_1 = f_decimal_amounts__3((0.0), v1);
return t_1;
}
double t_2 = fabs(v0);
double t_3 = tn_min_f64(t_2, (9.223372036854775e18));
v2 = t_3;
v3 = 1;
int32_t t_4 = v1;
{
for (v4 = 0; v4 < t_4; v4++) { 
int32_t t_5; if (__builtin_expect(__builtin_mul_overflow(v3, 10, &t_5), 0)) tn_panic(217, 108078825482, 0, 0);
v3 = t_5;
}

}

int64_t t_6 = tn_f2i(v2);
v5 = t_6;
v6 = (v2 - ((double)v5));
double t_7 = floor((v6 * (67108864.0)));
v7 = (t_7 / (67108864.0));
v8 = ((v6 - v7) * ((double)v3));
int32_t t_8 = tn_f2i32((v7 * ((double)v3)));
v9 = t_8;
v10 = (((v7 * ((double)v3)) - ((double)v9)) - (0.5));
uint8_t t_9 = ((uint8_t)tn_lt_f64((- v8), v10));
if (!t_9) {
uint8_t t_10 = (v10 == (- v8));
if (t_10) {
int64_t t_11;
uint8_t t_12 = (v1 == 0);
switch (t_12) {
case INT64_C(1):
{
int64_t t_13 = INT64_C(2);
t_11 = (v5 % t_13);
break;
}
default: {
int64_t t_14 = ((int64_t)((int64_t)v9));
int64_t t_15 = INT64_C(2);
t_11 = (t_14 % t_15);
break;
}
}
t_10 = (t_11 == INT64_C(1));
}
t_9 = t_10;
}
if (t_9) {
int32_t t_16; if (__builtin_expect(__builtin_add_overflow(v9, 1, &t_16), 0)) tn_panic(217, 108078825490, 0, 0);
v9 = t_16;
}
if ((v9 == v3)) {
v9 = 0;
v5 = (v5 + INT64_C(1));
}
tn_str * t_17;
uint8_t t_18 = ((uint8_t)tn_lt_f64(v0, (0.0)));
switch (t_18) {
case INT64_C(1):
{
static const struct { int32_t len; char d[2]; } s_19 = { 1, { 45,0 } };
t_17 = ((tn_str *)&s_19);
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_20 = { 0, { 0 } };
t_17 = ((tn_str *)&s_20);
break;
}
}
v11 = t_17;
if ((v1 == 0)) {
_Alignas(8) char b_21[72];
tn_str * t_22 = tn_str_int_at(b_21, v5);
tn_str * t_23 = tn_concat(v11, t_22);
return t_23;
}
tn_str * t_24 = tn_str_int(v9);
v12 = t_24;
_Alignas(8) char b_25[72];
tn_str * t_26 = tn_str_int_at(b_25, v5);
static const struct { int32_t len; char d[2]; } s_27 = { 1, { 46,0 } };
static const struct { int32_t len; char d[7]; } s_28 = { 6, { 48,48,48,48,48,48,0 } };
int32_t t_29 = v12->len;
int32_t t_30; if (__builtin_expect(__builtin_sub_overflow(v1, t_29, &t_30), 0)) tn_panic(217, 108078825498, 0, 0);
tn_str * t_31 = tn_slice(((tn_str *)&s_28), 0, (int64_t)t_30, 108078825498);
tn_str * t_32 = tn_concat_n((tn_str *[]){ v11, t_26, ((tn_str *)&s_27), t_31, v12 }, 5);
return t_32;
}
static __attribute__((always_inline)) inline tn_str * f_decimal_amounts__1(double v0, int32_t v1) {
double v2;
int32_t v3;
int32_t v4;
int64_t v5;
double v6;
double v7;
double v8;
int32_t v9;
double v10;
tn_str * v11;
tn_str * v12;
if (((v0 - v0) != (0.0))) {
tn_str * t_1 = f_decimal_amounts__2((0.0), v1);
return t_1;
}
double t_2 = fabs(v0);
double t_3 = tn_min_f64(t_2, (9.223372036854775e18));
v2 = t_3;
v3 = 1;
int32_t t_4 = v1;
{
for (v4 = 0; v4 < t_4; v4++) { 
int32_t t_5; if (__builtin_expect(__builtin_mul_overflow(v3, 10, &t_5), 0)) tn_panic(217, 108078825482, 0, 0);
v3 = t_5;
}

}

int64_t t_6 = tn_f2i(v2);
v5 = t_6;
v6 = (v2 - ((double)v5));
double t_7 = floor((v6 * (67108864.0)));
v7 = (t_7 / (67108864.0));
v8 = ((v6 - v7) * ((double)v3));
int32_t t_8 = tn_f2i32((v7 * ((double)v3)));
v9 = t_8;
v10 = (((v7 * ((double)v3)) - ((double)v9)) - (0.5));
uint8_t t_9 = ((uint8_t)tn_lt_f64((- v8), v10));
if (!t_9) {
uint8_t t_10 = (v10 == (- v8));
if (t_10) {
int64_t t_11;
uint8_t t_12 = (v1 == 0);
switch (t_12) {
case INT64_C(1):
{
int64_t t_13 = INT64_C(2);
t_11 = (v5 % t_13);
break;
}
default: {
int64_t t_14 = ((int64_t)((int64_t)v9));
int64_t t_15 = INT64_C(2);
t_11 = (t_14 % t_15);
break;
}
}
t_10 = (t_11 == INT64_C(1));
}
t_9 = t_10;
}
if (t_9) {
int32_t t_16; if (__builtin_expect(__builtin_add_overflow(v9, 1, &t_16), 0)) tn_panic(217, 108078825490, 0, 0);
v9 = t_16;
}
if ((v9 == v3)) {
v9 = 0;
v5 = (v5 + INT64_C(1));
}
tn_str * t_17;
uint8_t t_18 = ((uint8_t)tn_lt_f64(v0, (0.0)));
switch (t_18) {
case INT64_C(1):
{
static const struct { int32_t len; char d[2]; } s_19 = { 1, { 45,0 } };
t_17 = ((tn_str *)&s_19);
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_20 = { 0, { 0 } };
t_17 = ((tn_str *)&s_20);
break;
}
}
v11 = t_17;
if ((v1 == 0)) {
_Alignas(8) char b_21[72];
tn_str * t_22 = tn_str_int_at(b_21, v5);
tn_str * t_23 = tn_concat(v11, t_22);
return t_23;
}
tn_str * t_24 = tn_str_int(v9);
v12 = t_24;
_Alignas(8) char b_25[72];
tn_str * t_26 = tn_str_int_at(b_25, v5);
static const struct { int32_t len; char d[2]; } s_27 = { 1, { 46,0 } };
static const struct { int32_t len; char d[7]; } s_28 = { 6, { 48,48,48,48,48,48,0 } };
int32_t t_29 = v12->len;
int32_t t_30; if (__builtin_expect(__builtin_sub_overflow(v1, t_29, &t_30), 0)) tn_panic(217, 108078825498, 0, 0);
tn_str * t_31 = tn_slice(((tn_str *)&s_28), 0, (int64_t)t_30, 108078825498);
tn_str * t_32 = tn_concat_n((tn_str *[]){ v11, t_26, ((tn_str *)&s_27), t_31, v12 }, 5);
return t_32;
}
static tn_str * f_decimal_amounts(double v0, int32_t v1) {
double v2;
int32_t v3;
int32_t v4;
int64_t v5;
double v6;
double v7;
double v8;
int32_t v9;
double v10;
tn_str * v11;
tn_str * v12;
if (((v0 - v0) != (0.0))) {
tn_str * t_1 = f_decimal_amounts__1((0.0), v1);
return t_1;
}
double t_2 = fabs(v0);
double t_3 = tn_min_f64(t_2, (9.223372036854775e18));
v2 = t_3;
v3 = 1;
int32_t t_4 = v1;
{
for (v4 = 0; v4 < t_4; v4++) { 
int32_t t_5; if (__builtin_expect(__builtin_mul_overflow(v3, 10, &t_5), 0)) tn_panic(217, 108078825482, 0, 0);
v3 = t_5;
}

}

int64_t t_6 = tn_f2i(v2);
v5 = t_6;
v6 = (v2 - ((double)v5));
double t_7 = floor((v6 * (67108864.0)));
v7 = (t_7 / (67108864.0));
v8 = ((v6 - v7) * ((double)v3));
int32_t t_8 = tn_f2i32((v7 * ((double)v3)));
v9 = t_8;
v10 = (((v7 * ((double)v3)) - ((double)v9)) - (0.5));
uint8_t t_9 = ((uint8_t)tn_lt_f64((- v8), v10));
if (!t_9) {
uint8_t t_10 = (v10 == (- v8));
if (t_10) {
int64_t t_11;
uint8_t t_12 = (v1 == 0);
switch (t_12) {
case INT64_C(1):
{
int64_t t_13 = INT64_C(2);
t_11 = (v5 % t_13);
break;
}
default: {
int64_t t_14 = ((int64_t)((int64_t)v9));
int64_t t_15 = INT64_C(2);
t_11 = (t_14 % t_15);
break;
}
}
t_10 = (t_11 == INT64_C(1));
}
t_9 = t_10;
}
if (t_9) {
int32_t t_16; if (__builtin_expect(__builtin_add_overflow(v9, 1, &t_16), 0)) tn_panic(217, 108078825490, 0, 0);
v9 = t_16;
}
if ((v9 == v3)) {
v9 = 0;
v5 = (v5 + INT64_C(1));
}
tn_str * t_17;
uint8_t t_18 = ((uint8_t)tn_lt_f64(v0, (0.0)));
switch (t_18) {
case INT64_C(1):
{
static const struct { int32_t len; char d[2]; } s_19 = { 1, { 45,0 } };
t_17 = ((tn_str *)&s_19);
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_20 = { 0, { 0 } };
t_17 = ((tn_str *)&s_20);
break;
}
}
v11 = t_17;
if ((v1 == 0)) {
_Alignas(8) char b_21[72];
tn_str * t_22 = tn_str_int_at(b_21, v5);
tn_str * t_23 = tn_concat(v11, t_22);
return t_23;
}
tn_str * t_24 = tn_str_int(v9);
v12 = t_24;
_Alignas(8) char b_25[72];
tn_str * t_26 = tn_str_int_at(b_25, v5);
static const struct { int32_t len; char d[2]; } s_27 = { 1, { 46,0 } };
static const struct { int32_t len; char d[7]; } s_28 = { 6, { 48,48,48,48,48,48,0 } };
int32_t t_29 = v12->len;
int32_t t_30; if (__builtin_expect(__builtin_sub_overflow(v1, t_29, &t_30), 0)) tn_panic(217, 108078825498, 0, 0);
tn_str * t_31 = tn_slice(((tn_str *)&s_28), 0, (int64_t)t_30, 108078825498);
tn_str * t_32 = tn_concat_n((tn_str *[]){ v11, t_26, ((tn_str *)&s_27), t_31, v12 }, 5);
return t_32;
}
static tn_str * f_short_amounts(double v0, int32_t v1) {
tn_str * v2;
int32_t v3;
tn_str * v4;
tn_str * t_1 = f_decimal_amounts(v0, v1);
v2 = t_1;
int32_t t_2 = v2->len;
v3 = t_2;
for (;;) { 
uint8_t t_3 = (v1 > 0);
if (t_3) {
int32_t t_4; if (__builtin_expect(__builtin_sub_overflow(v3, 1, &t_4), 0)) tn_panic(217, 108078825505, 0, 0);
int64_t t_5 = (int64_t)t_4;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v2->len, 0)) tn_panic(1, 108078825505, t_5, v2->len);
int32_t t_6 = (uint8_t)v2->d[t_5];
t_3 = (t_6 == 48);
}
if (!t_3) break;
int32_t t_7; if (__builtin_expect(__builtin_sub_overflow(v3, 1, &t_7), 0)) tn_panic(217, 108078825505, 0, 0);
v3 = t_7;
}


int32_t t_8; if (__builtin_expect(__builtin_sub_overflow(v3, 1, &t_8), 0)) tn_panic(217, 108078825506, 0, 0);
int64_t t_9 = (int64_t)t_8;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v2->len, 0)) tn_panic(1, 108078825506, t_9, v2->len);
int32_t t_10 = (uint8_t)v2->d[t_9];
if ((t_10 == 46)) {
int32_t t_11; if (__builtin_expect(__builtin_sub_overflow(v3, 1, &t_11), 0)) tn_panic(217, 108078825506, 0, 0);
v3 = t_11;
}
tn_str * t_12 = tn_slice(v2, 0, (int64_t)v3, 108078825507);
v4 = t_12;
tn_str * t_13;
static const struct { int32_t len; char d[3]; } s_14 = { 2, { 45,48,0 } };
uint8_t t_15 = ((uint8_t)tn_streq(v4, ((tn_str *)&s_14)));
switch (t_15) {
case INT64_C(1):
{
static const struct { int32_t len; char d[2]; } s_16 = { 1, { 48,0 } };
t_13 = ((tn_str *)&s_16);
break;
}
default: {
t_13 = v4;
break;
}
}
return t_13;
}
static inline int32_t f_kind_of_game_rows(S_game_rows_Doc * v0, S_game_rows_At v1) {
int32_t t_1;
int32_t t_2 = v1.f0;
uint8_t t_3 = (t_2 < 0);
switch (t_3) {
case INT64_C(1):
{
t_1 = 0;
break;
}
default: {
tn_arr * t_4 = v0->f2;
int32_t t_5 = v1.f0;
int64_t t_6 = (int64_t)t_5;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_4->len, 0)) tn_panic(1, 81570824209, t_6, t_4->len);
int32_t t_7 = ((S_game_data_TextSpot *)t_4->p)[t_6].f0;
t_1 = t_7;
break;
}
}
return t_1;
}
static inline uint8_t f_says(S_game_rows_Doc * v0, int32_t v1, tn_str * v2) {
S_game_data_TextSpot v3;
tn_arr * v4;
int32_t v5;
tn_arr * t_1 = v0->f2;
int64_t t_2 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 81570824212, t_2, t_1->len);
S_game_data_TextSpot t_3 = ((S_game_data_TextSpot *)t_1->p)[t_2];
v3 = t_3;
int32_t t_4 = v3.f2;
int32_t t_5 = v3.f1;
int32_t t_6; if (__builtin_expect(__builtin_sub_overflow(t_4, t_5, &t_6), 0)) tn_panic(217, 81570824213, 0, 0);
int32_t t_7 = v2->len;
if ((t_6 != t_7)) {
return 0;
}
tn_arr * t_8;
int32_t t_9 = v3.f3;
uint8_t t_10 = (t_9 > 0);
switch (t_10) {
case INT64_C(1):
{
tn_arr * t_11 = v0->f1;
t_8 = t_11;
break;
}
default: {
tn_arr * t_12 = v0->f0;
t_8 = t_12;
break;
}
}
v4 = t_8;
int32_t t_13 = v2->len;
int32_t t_14 = t_13;
int64_t l_15 = v4->len; void *d_15 = (void *)v4->p;
int64_t l_16 = v2->len; void *d_16 = (void *)v2->d;
{
for (v5 = 0; v5 < t_14; v5++) { 
int32_t t_17 = v3.f1;
int32_t t_18; if (__builtin_expect(__builtin_add_overflow(t_17, v5, &t_18), 0)) tn_panic(217, 81570824215, 0, 0);
int64_t t_19 = (int64_t)t_18;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)l_15, 0)) tn_panic(1, 81570824215, t_19, l_15);
int32_t t_20 = ((tn_u8 *)d_15)[t_19];
int64_t t_21 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)l_16, 0)) tn_panic(1, 81570824215, t_21, l_16);
int32_t t_22 = (uint8_t)((char *)d_16)[t_21];
if ((t_20 != t_22)) {
return 0;
}
}

}

return 1;
}
static inline tn_str * f_text_of_game_rows(S_game_rows_Doc * v0, int32_t v1) {
S_game_data_TextSpot v2;
tn_arr * t_1 = v0->f2;
int64_t t_2 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 81570824220, t_2, t_1->len);
S_game_data_TextSpot t_3 = ((S_game_data_TextSpot *)t_1->p)[t_2];
v2 = t_3;
tn_arr * t_4;
int32_t t_5 = v2.f3;
uint8_t t_6 = (t_5 > 0);
switch (t_6) {
case INT64_C(1):
{
tn_arr * t_7 = v0->f1;
t_4 = t_7;
break;
}
default: {
tn_arr * t_8 = v0->f0;
t_4 = t_8;
break;
}
}
int32_t t_9 = v2.f1;
int32_t t_10 = v2.f2;
tn_arr * t_11 = tn_arr_slice(t_4, t_9, (int64_t)t_10, 1, 81570824221);
tn_str * t_12 = tn_str_bytes(t_11);
return t_12;
}
static inline int32_t f_after_game_rows(S_game_rows_Doc * v0, int32_t v1) {
tn_arr * v2;
S_game_data_TextSpot v3;
int32_t v4;
int32_t v5;
S_game_data_TextSpot v6;
tn_arr * t_1 = v0->f2;
v2 = t_1;
int64_t t_2 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v2->len, 0)) tn_panic(1, 81570824227, t_2, v2->len);
S_game_data_TextSpot t_3 = ((S_game_data_TextSpot *)v2->p)[t_2];
v3 = t_3;
int32_t t_4 = v3.f0;
if ((t_4 < 4)) {
int32_t t_5; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_5), 0)) tn_panic(217, 81570824228, 0, 0);
return t_5;
}
int32_t t_6 = v3.f2;
if ((t_6 > v1)) {
int32_t t_7 = v3.f2;
return t_7;
}
v4 = v1;
v5 = 1;
int64_t l_8 = v2->len; void *d_8 = (void *)v2->p;
for (;;) { 
if (!(v5 > 0)) break;
int64_t t_9 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)l_8, 0)) tn_panic(1, 81570824233, t_9, l_8);
S_game_data_TextSpot t_10 = ((S_game_data_TextSpot *)d_8)[t_9];
v6 = t_10;
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_11), 0)) tn_panic(217, 81570824234, 0, 0);
v4 = t_11;
int32_t t_12 = v6.f0;
if ((t_12 == 6)) {
continue;
}
v5 = (v5 - 1);
int32_t t_13 = v6.f0;
if ((t_13 >= 4)) {
int32_t t_14 = v6.f3;
int32_t t_15; if (__builtin_expect(__builtin_add_overflow(v5, t_14, &t_15), 0)) tn_panic(217, 81570824237, 0, 0);
v5 = t_15;
}
}


return v4;
}
static inline int32_t f__count_game_rows(S_game_rows_Doc * v0, S_game_rows_At v1, int32_t v2) {
int32_t t_1;
int32_t t_2 = f_kind_of_game_rows(v0, v1);
uint8_t t_3 = (t_2 == v2);
switch (t_3) {
case INT64_C(1):
{
tn_arr * t_4 = v0->f2;
int32_t t_5 = v1.f0;
int64_t t_6 = (int64_t)t_5;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_4->len, 0)) tn_panic(1, 81570824242, t_6, t_4->len);
int32_t t_7 = ((S_game_data_TextSpot *)t_4->p)[t_6].f3;
t_1 = t_7;
break;
}
default: {
t_1 = 0;
break;
}
}
return t_1;
}
static tn_arr * f_list_of_game_rows(S_game_rows_Doc * v0, S_game_rows_At v1) {
tn_arr * v2;
int32_t v3;
int32_t v4;
int32_t t_1 = f__count_game_rows(v0, v1, 4);
tn_arr * t_2 = tn_arr_fill(t_1, (S_game_rows_At[]){ v1 }, sizeof(S_game_rows_At), 81570824245);
v2 = t_2;
int32_t t_3 = v1.f0;
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(t_3, 1, &t_4), 0)) tn_panic(217, 81570824246, 0, 0);
v3 = t_4;
int32_t t_5 = v2->len;
int32_t t_6 = t_5;
int64_t l_7 = v2->len; void *d_7 = (void *)v2->p;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t_6, l_7), 1, 1.0)) {
for (v4 = 0; v4 < t_6; v4++) { 
int64_t t_8 = (int64_t)v4;
((S_game_rows_At *)d_7)[t_8] = ((S_game_rows_At){ .f0 = v3 });
int32_t t_9 = f_after_game_rows(v0, v3);
v3 = t_9;
}
} else {
for (v4 = 0; v4 < t_6; v4++) { 
int64_t t_10 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)l_7, 0)) tn_panic(1, 81570824248, t_10, l_7);
((S_game_rows_At *)d_7)[t_10] = ((S_game_rows_At){ .f0 = v3 });
int32_t t_11 = f_after_game_rows(v0, v3);
v3 = t_11;
}

}

return v2;
}
static S_game_rows_Object * f_object_of(S_game_rows_Doc * v0, S_game_rows_At v1) {
int32_t v2;
tn_arr * v3;
tn_arr * v4;
int32_t v5;
int32_t v6;
int32_t t_1 = f__count_game_rows(v0, v1, 5);
v2 = t_1;
tn_arr * t_2 = tn_arr_fill(v2, &(int32_t){ 0 }, 4, 81570824259);
v3 = t_2;
tn_arr * t_3 = tn_arr_fill(v2, (S_game_rows_At[]){ v1 }, sizeof(S_game_rows_At), 81570824260);
v4 = t_3;
int32_t t_4 = v1.f0;
int32_t t_5; if (__builtin_expect(__builtin_add_overflow(t_4, 1, &t_5), 0)) tn_panic(217, 81570824261, 0, 0);
v5 = t_5;
int32_t t_6 = v2;
int64_t l_7 = v3->len; void *d_7 = (void *)v3->p;
int64_t l_8 = v4->len; void *d_8 = (void *)v4->p;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t_6, l_7) && tn_fits(INT64_C(0), 0, t_6, l_8), 1, 1.0)) {
for (v6 = 0; v6 < t_6; v6++) { 
int64_t t_9 = (int64_t)v6;
((int32_t *)d_7)[t_9] = v5;
int64_t t_10 = (int64_t)v6;
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(v5, 1, &t_11), 0)) tn_panic(217, 81570824264, 0, 0);
((S_game_rows_At *)d_8)[t_10] = ((S_game_rows_At){ .f0 = t_11 });
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(v5, 1, &t_12), 0)) tn_panic(217, 81570824265, 0, 0);
int32_t t_13 = f_after_game_rows(v0, t_12);
v5 = t_13;
}
} else {
for (v6 = 0; v6 < t_6; v6++) { 
int64_t t_14 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)l_7, 0)) tn_panic(1, 81570824263, t_14, l_7);
((int32_t *)d_7)[t_14] = v5;
int64_t t_15 = (int64_t)v6;
int32_t t_16; if (__builtin_expect(__builtin_add_overflow(v5, 1, &t_16), 0)) tn_panic(217, 81570824264, 0, 0);
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)l_8, 0)) tn_panic(1, 81570824264, t_15, l_8);
((S_game_rows_At *)d_8)[t_15] = ((S_game_rows_At){ .f0 = t_16 });
int32_t t_17; if (__builtin_expect(__builtin_add_overflow(v5, 1, &t_17), 0)) tn_panic(217, 81570824265, 0, 0);
int32_t t_18 = f_after_game_rows(v0, t_17);
v5 = t_18;
}

}

S_game_rows_Object * t_19 = tn_alloc(sizeof(S_game_rows_Object));
t_19->f0 = v0;
t_19->f1 = v3;
t_19->f2 = v4;
return t_19;
}
static inline S_game_rows_At f_value_of_game_rows(S_game_rows_Doc * v0, S_game_rows_At v1, tn_str * v2) {
tn_arr * v3;
int32_t v4;
int32_t v5;
tn_arr * v6;
int32_t v7;
int32_t v8;
S_game_data_TextSpot v9;
S_game_data_TextSpot v10;
int32_t t_1 = f_kind_of_game_rows(v0, v1);
if ((t_1 != 5)) {
return ((S_game_rows_At){ .f0 = (-1) });
}
tn_arr * t_2 = v0->f2;
v3 = t_2;
int32_t t_3 = v2->len;
v4 = t_3;
int32_t t_4;
uint8_t t_5 = (v4 > 0);
switch (t_5) {
case INT64_C(1):
{
int64_t t_6 = (int64_t)0;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v2->len, 0)) tn_panic(1, 81570824285, t_6, v2->len);
int32_t t_7 = (uint8_t)v2->d[t_6];
t_4 = t_7;
break;
}
default: {
t_4 = 0;
break;
}
}
v5 = t_4;
tn_arr * t_8 = v0->f0;
v6 = t_8;
int32_t t_9 = v1.f0;
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(t_9, 1, &t_10), 0)) tn_panic(217, 81570824287, 0, 0);
v7 = t_10;
int32_t t_11 = v1.f0;
int64_t t_12 = (int64_t)t_11;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v3->len, 0)) tn_panic(1, 81570824288, t_12, v3->len);
int32_t t_13 = ((S_game_data_TextSpot *)v3->p)[t_12].f3;
int32_t t_14 = t_13;
int64_t l_15 = v3->len; void *d_15 = (void *)v3->p;
int64_t l_16 = v6->len; void *d_16 = (void *)v6->p;
{
for (v8 = 0; v8 < t_14; v8++) { 
int64_t t_17 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)l_15, 0)) tn_panic(1, 81570824289, t_17, l_15);
S_game_data_TextSpot t_18 = ((S_game_data_TextSpot *)d_15)[t_17];
v9 = t_18;
int32_t t_19 = v9.f2;
int32_t t_20 = v9.f1;
int32_t t_21; if (__builtin_expect(__builtin_sub_overflow(t_19, t_20, &t_21), 0)) tn_panic(217, 81570824290, 0, 0);
uint8_t t_22 = (t_21 == v4);
if (t_22) {
uint8_t t_23 = (v4 == 0);
if (!t_23) {
int32_t t_24 = v9.f3;
t_23 = (t_24 > 0);
}
uint8_t t_25 = t_23;
if (!t_25) {
int32_t t_26 = v9.f1;
int64_t t_27 = (int64_t)t_26;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)l_16, 0)) tn_panic(1, 81570824290, t_27, l_16);
int32_t t_28 = ((tn_u8 *)d_16)[t_27];
t_25 = (t_28 == v5);
}
t_22 = t_25;
}
uint8_t t_29 = t_22;
if (t_29) {
uint8_t t_30 = f_says(v0, v7, v2);
t_29 = t_30;
}
if (t_29) {
int32_t t_31; if (__builtin_expect(__builtin_add_overflow(v7, 1, &t_31), 0)) tn_panic(217, 81570824290, 0, 0);
return ((S_game_rows_At){ .f0 = t_31 });
}
int32_t t_32; if (__builtin_expect(__builtin_add_overflow(v7, 1, &t_32), 0)) tn_panic(217, 81570824291, 0, 0);
int64_t t_33 = (int64_t)t_32;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)l_15, 0)) tn_panic(1, 81570824291, t_33, l_15);
S_game_data_TextSpot t_34 = ((S_game_data_TextSpot *)d_15)[t_33];
v10 = t_34;
int32_t t_35;
int32_t t_36 = v10.f0;
uint8_t t_37 = (t_36 < 4);
switch (t_37) {
case INT64_C(1):
{
int32_t t_38; if (__builtin_expect(__builtin_add_overflow(v7, 2, &t_38), 0)) tn_panic(217, 81570824292, 0, 0);
t_35 = t_38;
break;
}
default: {
int32_t t_39;
int32_t t_40 = v10.f2;
uint8_t t_41 = (t_40 > v7);
switch (t_41) {
case INT64_C(1):
{
int32_t t_42 = v10.f2;
t_39 = t_42;
break;
}
default: {
int32_t t_43; if (__builtin_expect(__builtin_add_overflow(v7, 1, &t_43), 0)) tn_panic(217, 81570824292, 0, 0);
int32_t t_44 = f_after_game_rows(v0, t_43);
t_39 = t_44;
break;
}
}
t_35 = t_39;
break;
}
}
v7 = t_35;
}

}

return ((S_game_rows_At){ .f0 = (-1) });
}
static inline int32_t f_size_of_game_rows(S_game_rows_Doc * v0, S_game_rows_At v1) {
int32_t t_1;
int32_t t_2 = f_kind_of_game_rows(v0, v1);
uint8_t t_3 = (t_2 >= 4);
switch (t_3) {
case INT64_C(1):
{
tn_arr * t_4 = v0->f2;
int32_t t_5 = v1.f0;
int64_t t_6 = (int64_t)t_5;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_4->len, 0)) tn_panic(1, 81570824338, t_6, t_4->len);
int32_t t_7 = ((S_game_data_TextSpot *)t_4->p)[t_6].f3;
t_1 = t_7;
break;
}
default: {
t_1 = 0;
break;
}
}
return t_1;
}
static tn_str * f_word_game_rows(S_game_rows_Doc * v0, S_game_rows_At v1, tn_str * v2) {
tn_str * t_1;
int32_t t_2 = f_kind_of_game_rows(v0, v1);
uint8_t t_3 = (t_2 == 3);
switch (t_3) {
case INT64_C(1):
{
int32_t t_4 = v1.f0;
tn_str * t_5 = f_text_of_game_rows(v0, t_4);
t_1 = t_5;
break;
}
default: {
t_1 = v2;
break;
}
}
return t_1;
}
static inline double f_number_game_rows(S_game_rows_Doc * v0, S_game_rows_At v1) {
S_game_data_TextSpot v2;
tn_arr * v3;
int64_t v4;
double v5;
uint8_t v6;
int32_t v7;
int32_t v8;
double v9;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
int32_t t_2 = f_kind_of_game_rows(v0, v1);
if ((t_2 != 2)) {
double t_3 = (0.0);
tn_release(mark); tn_del_out(dr_1); return t_3;
}
tn_arr * t_4 = v0->f2;
int32_t t_5 = v1.f0;
int64_t t_6 = (int64_t)t_5;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_4->len, 0)) tn_panic(1, 81570824351, t_6, t_4->len);
S_game_data_TextSpot t_7 = ((S_game_data_TextSpot *)t_4->p)[t_6];
v2 = t_7;
tn_arr * t_8 = v0->f0;
v3 = t_8;
int32_t t_9 = v2.f2;
int32_t t_10 = v2.f1;
int32_t t_11; if (__builtin_expect(__builtin_sub_overflow(t_9, t_10, &t_11), 0)) tn_panic(217, 81570824354, 0, 0);
if ((t_11 <= 16)) {
v4 = INT64_C(0);
v5 = (0.0);
v6 = 1;
int32_t t_12 = v2.f1;
int32_t t_13 = v2.f2;
int32_t t_14 = t_13;
int64_t l_15 = v3->len; void *d_15 = (void *)v3->p;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), t_12, t_14, l_15), 1, 1.0)) {
for (v7 = t_12; v7 < t_14; v7++) { 
int32_t t_16 = ((tn_u8 *)d_15)[(int64_t)v7];
v8 = t_16;
uint8_t t_17 = (v8 >= 48);
if (t_17) {
t_17 = (v8 <= 57);
}
if (t_17) {
v4 = ((v4 * INT64_C(10)) + (((int64_t)v8) - INT64_C(48)));
v5 = (v5 * (10.0));
} else {
uint8_t t_18 = (v8 == 46);
if (t_18) {
t_18 = (v5 == (0.0));
}
if (t_18) {
v5 = (1.0);
} else {
if ((v8 != 45)) {
v6 = 0;
}
}
}
}
} else {
for (v7 = t_12; v7 < t_14; v7++) { 
int64_t t_19 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)l_15, 0)) tn_panic(1, 81570824359, t_19, l_15);
int32_t t_20 = ((tn_u8 *)d_15)[t_19];
v8 = t_20;
uint8_t t_21 = (v8 >= 48);
if (t_21) {
t_21 = (v8 <= 57);
}
if (t_21) {
v4 = ((v4 * INT64_C(10)) + (((int64_t)v8) - INT64_C(48)));
v5 = (v5 * (10.0));
} else {
uint8_t t_22 = (v8 == 46);
if (t_22) {
t_22 = (v5 == (0.0));
}
if (t_22) {
v5 = (1.0);
} else {
if ((v8 != 45)) {
v6 = 0;
}
}
}
}

}

uint8_t t_23 = v6;
if (t_23) {
t_23 = (v5 <= (1000000000000000.0));
}
if (t_23) {
double t_24;
uint8_t t_25 = (v5 > (1.0));
switch (t_25) {
case INT64_C(1):
{
t_24 = (((double)v4) / v5);
break;
}
default: {
t_24 = ((double)v4);
break;
}
}
v9 = t_24;
double t_26;
int32_t t_27 = v2.f1;
int64_t t_28 = (int64_t)t_27;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)v3->len, 0)) tn_panic(1, 81570824371, t_28, v3->len);
int32_t t_29 = ((tn_u8 *)v3->p)[t_28];
uint8_t t_30 = (t_29 == 45);
switch (t_30) {
case INT64_C(1):
{
t_26 = (- v9);
break;
}
default: {
t_26 = v9;
break;
}
}
double t_31 = t_26;
tn_release(mark); tn_del_out(dr_1); return t_31;
}
}
int32_t t_32 = v1.f0;
tn_str * t_33 = f_text_of_game_rows(v0, t_32);
double t_34 = tn_parse_float(t_33, 81570824374);
double t_35 = t_34;
tn_release(mark); tn_del_out(dr_1); return t_35;
}
static tn_arr * f_names_actor_hands(void) {
static const struct { int32_t len; char d[5]; } s_1 = { 4, { 74,117,109,112,0 } };
static const struct { int32_t len; char d[5]; } s_2 = { 4, { 70,105,114,101,0 } };
static const struct { int32_t len; char d[6]; } s_3 = { 5, { 80,114,111,110,101,0 } };
static const struct { int32_t len; char d[4]; } s_4 = { 3, { 66,117,121,0 } };
static const struct { int32_t len; char d[8]; } s_5 = { 7, { 87,101,97,112,111,110,49,0 } };
static const struct { int32_t len; char d[8]; } s_6 = { 7, { 87,101,97,112,111,110,50,0 } };
static const struct { int32_t len; char d[8]; } s_7 = { 7, { 87,101,97,112,111,110,51,0 } };
static const struct { int32_t len; char d[8]; } s_8 = { 7, { 87,101,97,112,111,110,52,0 } };
static const struct { int32_t len; char d[8]; } s_9 = { 7, { 65,116,116,97,99,104,49,0 } };
static const struct { int32_t len; char d[8]; } s_10 = { 7, { 65,116,116,97,99,104,50,0 } };
static const struct { int32_t len; char d[8]; } s_11 = { 7, { 65,116,116,97,99,104,51,0 } };
static const struct { int32_t len; char d[5]; } s_12 = { 4, { 70,114,97,103,0 } };
static const struct { int32_t len; char d[6]; } s_13 = { 5, { 83,109,111,107,101,0 } };
static const struct { int32_t len; char d[6]; } s_14 = { 5, { 70,108,97,115,104,0 } };
static const struct { int32_t len; char d[5]; } s_15 = { 4, { 72,101,97,108,0 } };
static const struct { int32_t len; char d[9]; } s_16 = { 8, { 73,110,116,101,114,97,99,116,0 } };
static const struct { int32_t len; char d[5]; } s_17 = { 4, { 68,114,111,112,0 } };
static const struct { int32_t len; char d[6]; } s_18 = { 5, { 80,108,97,110,116,0 } };
static const struct { int32_t len; char d[6]; } s_19 = { 5, { 86,97,117,108,116,0 } };
static const struct { int32_t len; char d[4]; } s_20 = { 3, { 65,105,109,0 } };
static const struct { int32_t len; char d[7]; } s_21 = { 6, { 67,114,111,117,99,104,0 } };
static const struct { int32_t len; char d[7]; } s_22 = { 6, { 83,112,114,105,110,116,0 } };
static const struct { int32_t len; char d[7]; } s_23 = { 6, { 82,101,108,111,97,100,0 } };
static const struct { int32_t len; char d[6]; } s_24 = { 5, { 77,101,108,101,101,0 } };
static const struct { int32_t len; char d[6]; } s_25 = { 5, { 66,108,111,99,107,0 } };
static const struct { int32_t len; char d[7]; } s_26 = { 6, { 76,111,99,107,79,110,0 } };
static const struct { int32_t len; char d[5]; } s_27 = { 4, { 68,97,115,104,0 } };
static const struct { int32_t len; char d[8]; } s_28 = { 7, { 71,114,97,112,112,108,101,0 } };
static const struct { int32_t len; char d[6]; } s_29 = { 5, { 71,108,105,100,101,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_30 = tn_arr_new(29, 8, 105931341845);
#else
tn_arr * t_30 = tn_arr_new(29, 4, 105931341845);
#endif
((tn_str * *)t_30->p)[0] = ((tn_str *)&s_1);
((tn_str * *)t_30->p)[1] = ((tn_str *)&s_2);
((tn_str * *)t_30->p)[2] = ((tn_str *)&s_3);
((tn_str * *)t_30->p)[3] = ((tn_str *)&s_4);
((tn_str * *)t_30->p)[4] = ((tn_str *)&s_5);
((tn_str * *)t_30->p)[5] = ((tn_str *)&s_6);
((tn_str * *)t_30->p)[6] = ((tn_str *)&s_7);
((tn_str * *)t_30->p)[7] = ((tn_str *)&s_8);
((tn_str * *)t_30->p)[8] = ((tn_str *)&s_9);
((tn_str * *)t_30->p)[9] = ((tn_str *)&s_10);
((tn_str * *)t_30->p)[10] = ((tn_str *)&s_11);
((tn_str * *)t_30->p)[11] = ((tn_str *)&s_12);
((tn_str * *)t_30->p)[12] = ((tn_str *)&s_13);
((tn_str * *)t_30->p)[13] = ((tn_str *)&s_14);
((tn_str * *)t_30->p)[14] = ((tn_str *)&s_15);
((tn_str * *)t_30->p)[15] = ((tn_str *)&s_16);
((tn_str * *)t_30->p)[16] = ((tn_str *)&s_17);
((tn_str * *)t_30->p)[17] = ((tn_str *)&s_18);
((tn_str * *)t_30->p)[18] = ((tn_str *)&s_19);
((tn_str * *)t_30->p)[19] = ((tn_str *)&s_20);
((tn_str * *)t_30->p)[20] = ((tn_str *)&s_21);
((tn_str * *)t_30->p)[21] = ((tn_str *)&s_22);
((tn_str * *)t_30->p)[22] = ((tn_str *)&s_23);
((tn_str * *)t_30->p)[23] = ((tn_str *)&s_24);
((tn_str * *)t_30->p)[24] = ((tn_str *)&s_25);
((tn_str * *)t_30->p)[25] = ((tn_str *)&s_26);
((tn_str * *)t_30->p)[26] = ((tn_str *)&s_27);
((tn_str * *)t_30->p)[27] = ((tn_str *)&s_28);
((tn_str * *)t_30->p)[28] = ((tn_str *)&s_29);
return t_30;
}
static void f_press_actor_hands(tn_arr * v0, int32_t v1) {
uint8_t t_1 = (v1 < 0);
if (!t_1) {
t_1 = (v1 >= 19);
}
if (t_1) {
return;
}
uint8_t t_2 = (v1 == 0);
if (!t_2) {
t_2 = (v1 == 1);
}
if (t_2) {
int64_t t_3 = (int64_t)0;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 105931341881, t_3, v0->len);
int64_t t_4 = (int64_t)0;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 105931341881, t_4, v0->len);
int32_t t_5 = ((S_actor_hands_ActorHands *)v0->p)[t_4].f1;
((S_actor_hands_ActorHands *)v0->p)[t_3].f1 = (t_5 | ((int32_t)((uint32_t)1 << (v1 & 31))));
} else {
if ((v1 == 2)) {
int64_t t_6 = (int64_t)0;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v0->len, 0)) tn_panic(1, 105931341882, t_6, v0->len);
int64_t t_7 = (int64_t)0;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v0->len, 0)) tn_panic(1, 105931341882, t_7, v0->len);
uint8_t t_8 = ((S_actor_hands_ActorHands *)v0->p)[t_7].f6;
((S_actor_hands_ActorHands *)v0->p)[t_6].f6 = (!t_8);
} else {
if ((v1 == 3)) {
int64_t t_9 = (int64_t)0;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v0->len, 0)) tn_panic(1, 105931341884, t_9, v0->len);
((S_actor_hands_ActorHands *)v0->p)[t_9].f2 = 7;
int64_t t_10 = (int64_t)0;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v0->len, 0)) tn_panic(1, 105931341885, t_10, v0->len);
int64_t t_11 = (int64_t)0;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v0->len, 0)) tn_panic(1, 105931341885, t_11, v0->len);
int32_t t_12 = ((S_actor_hands_ActorHands *)v0->p)[t_11].f5;
((S_actor_hands_ActorHands *)v0->p)[t_10].f3 = t_12;
int64_t t_13 = (int64_t)0;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v0->len, 0)) tn_panic(1, 105931341886, t_13, v0->len);
int64_t t_14 = (int64_t)0;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v0->len, 0)) tn_panic(1, 105931341886, t_14, v0->len);
int32_t t_15 = ((S_actor_hands_ActorHands *)v0->p)[t_14].f5;
int32_t t_16; if (__builtin_expect(__builtin_add_overflow(t_15, 1, &t_16), 0)) tn_panic(217, 105931341886, 0, 0);
((S_actor_hands_ActorHands *)v0->p)[t_13].f4 = t_16;
} else {
if ((v1 < 8)) {
int64_t t_17 = (int64_t)0;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)v0->len, 0)) tn_panic(1, 105931341888, t_17, v0->len);
((S_actor_hands_ActorHands *)v0->p)[t_17].f5 = (v1 - 4);
int64_t t_18 = (int64_t)0;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v0->len, 0)) tn_panic(1, 105931341889, t_18, v0->len);
((S_actor_hands_ActorHands *)v0->p)[t_18].f4 = ((v1 - 4) + 1);
} else {
if ((v1 < 11)) {
int64_t t_19 = (int64_t)0;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v0->len, 0)) tn_panic(1, 105931341891, t_19, v0->len);
((S_actor_hands_ActorHands *)v0->p)[t_19].f2 = 9;
int64_t t_20 = (int64_t)0;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)v0->len, 0)) tn_panic(1, 105931341892, t_20, v0->len);
((S_actor_hands_ActorHands *)v0->p)[t_20].f3 = ((6 + v1) - 8);
} else {
int64_t t_21 = (int64_t)0;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)v0->len, 0)) tn_panic(1, 105931341893, t_21, v0->len);
S_0globals * t_22 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_23 = t_22->f13;
int64_t t_24 = ((int64_t)v1 - (int64_t)11);
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)t_23->len, 0)) tn_panic(1, 105931341893, t_24, t_23->len);
int32_t t_25 = ((int32_t *)t_23->p)[t_24];
((S_actor_hands_ActorHands *)v0->p)[t_21].f2 = t_25;
}
}
}
}
}
}
static void f_let_go_actor_hands(tn_arr * v0) {
int64_t t_1 = (int64_t)0;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 105931341898, t_1, v0->len);
((S_actor_hands_ActorHands *)v0->p)[t_1].f0 = 0;
f_forget_actor_hands(v0);
}
static inline void f_forget_actor_hands(tn_arr * v0) {
int64_t t_1 = (int64_t)0;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 105931341904, t_1, v0->len);
((S_actor_hands_ActorHands *)v0->p)[t_1].f1 = 0;
int64_t t_2 = (int64_t)0;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v0->len, 0)) tn_panic(1, 105931341905, t_2, v0->len);
((S_actor_hands_ActorHands *)v0->p)[t_2].f2 = 0;
int64_t t_3 = (int64_t)0;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 105931341906, t_3, v0->len);
((S_actor_hands_ActorHands *)v0->p)[t_3].f4 = 0;
}
static inline int32_t f__shift_actor_hands(float v0) {
float t_1 = tn_max_f32(v0, (-1.0f));
float t_2 = tn_min_f32(t_1, (1.0f));
int32_t t_3 = tn_f2i32((t_2 * (1000.0f)));
return t_3;
}
static inline S_actor_hands_ActorSaid f_say_actor_hands(S_actor_hands_ActorHands v0, float v1, float v2, uint8_t v3, uint8_t v4) {
int32_t v5;
int32_t v6;
int32_t v7;
int32_t t_1 = v0.f0;
int32_t t_2 = v0.f1;
int32_t t_3;
uint8_t t_4 = v0.f6;
uint8_t t_5 = t_4;
switch (t_5) {
case INT64_C(1):
{
t_3 = ((int32_t)((uint32_t)1 << (2 & 31)));
break;
}
default: {
t_3 = 0;
break;
}
}
v5 = (((t_1 & (~(((int32_t)((uint32_t)1 << (0 & 31))) | ((int32_t)((uint32_t)1 << (2 & 31)))))) | t_2) | t_3);
if ((!v3)) {
v5 = (v5 & (~((int32_t)((uint32_t)7 << (23 & 31)))));
}
if ((!v4)) {
v5 = (v5 & (~((int32_t)((uint32_t)7 << (26 & 31)))));
}
int32_t t_6 = v0.f4;
v6 = ((int32_t)((uint32_t)t_6 << (5 & 31)));
S_0globals * t_7 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_8 = t_7->f14;
int32_t t_9 = t_8->len;
int32_t t_10 = t_9;
{
for (v7 = 0; v7 < t_10; v7++) { 
if ((((v5 >> (v7 & 31)) & 1) != 0)) {
S_0globals * t_11 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_12 = t_11->f14;
int64_t t_13 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)t_12->len, 0)) tn_panic(1, 105931341917, t_13, t_12->len);
int32_t t_14 = ((int32_t *)t_12->p)[t_13];
v6 = (v6 | t_14);
}
}

}

int32_t t_15 = v0.f2;
int32_t t_16 = v0.f3;
int32_t t_17 = f__shift_actor_hands(v2);
int32_t t_18 = f__shift_actor_hands(v1);
return ((S_actor_hands_ActorSaid){ .f0 = v6, .f1 = t_15, .f2 = t_16, .f3 = t_17, .f4 = t_18 });
}
static tn_arr * f_texts_actor_screen(void) {
static const struct { int32_t len; char d[38]; } s_1 = { 37, { 97,99,116,111,114,46,115,116,97,116,117,115,32,104,101,97,108,116,104,32,97,109,109,111,32,114,101,115,101,114,118,101,32,116,105,99,107,0 } };
static const struct { int32_t len; char d[8]; } s_2 = { 7, { 32,119,101,97,112,111,110,0 } };
static const struct { int32_t len; char d[16]; } s_3 = { 15, { 97,99,116,111,114,46,114,101,108,111,97,100,105,110,103,0 } };
static const struct { int32_t len; char d[12]; } s_4 = { 11, { 97,99,116,111,114,46,101,109,112,116,121,0 } };
static const struct { int32_t len; char d[29]; } s_5 = { 28, { 97,99,116,111,114,46,119,101,97,112,111,110,83,108,111,116,32,115,108,111,116,32,119,101,97,112,111,110,0 } };
static const struct { int32_t len; char d[17]; } s_6 = { 16, { 97,99,116,111,114,46,99,111,110,110,101,99,116,105,110,103,0 } };
static const struct { int32_t len; char d[14]; } s_7 = { 13, { 114,97,99,101,46,99,111,110,116,114,111,108,115,0 } };
static const struct { int32_t len; char d[15]; } s_8 = { 14, { 97,99,116,111,114,46,99,111,110,116,114,111,108,115,0 } };
static const struct { int32_t len; char d[19]; } s_9 = { 18, { 97,99,116,111,114,46,100,105,115,99,111,110,110,101,99,116,101,100,0 } };
static const struct { int32_t len; char d[15]; } s_10 = { 14, { 97,99,116,111,114,46,102,105,110,105,115,104,101,100,0 } };
static const struct { int32_t len; char d[33]; } s_11 = { 32, { 97,99,116,111,114,46,115,121,115,116,101,109,115,46,115,116,97,116,117,115,32,97,114,109,111,114,32,109,111,110,101,121,0 } };
static const struct { int32_t len; char d[13]; } s_12 = { 12, { 97,99,116,111,114,46,100,111,119,110,101,100,0 } };
static const struct { int32_t len; char d[11]; } s_13 = { 10, { 97,99,116,111,114,46,100,101,97,100,0 } };
static const struct { int32_t len; char d[21]; } s_14 = { 20, { 97,99,116,111,114,46,97,99,116,105,111,110,32,115,101,99,111,110,100,115,0 } };
static const struct { int32_t len; char d[23]; } s_15 = { 22, { 97,99,116,111,114,46,115,121,115,116,101,109,115,46,99,111,110,116,114,111,108,115,0 } };
static const struct { int32_t len; char d[22]; } s_16 = { 21, { 97,99,116,111,114,46,105,116,101,109,32,110,97,109,101,32,99,111,117,110,116,0 } };
static const struct { int32_t len; char d[27]; } s_17 = { 26, { 97,99,116,111,114,46,114,111,117,110,100,32,114,111,117,110,100,32,97,32,98,32,98,111,109,98,0 } };
static const struct { int32_t len; char d[19]; } s_18 = { 18, { 97,99,116,111,114,46,119,111,114,108,100,76,111,97,100,105,110,103,0 } };
static const struct { int32_t len; char d[32]; } s_19 = { 31, { 97,99,116,111,114,46,114,111,121,97,108,101,46,119,97,105,116,105,110,103,32,112,104,97,115,101,32,116,105,109,101,0 } };
static const struct { int32_t len; char d[29]; } s_20 = { 28, { 97,99,116,111,114,46,114,111,121,97,108,101,46,119,97,105,116,32,112,104,97,115,101,32,116,105,109,101,0 } };
static const struct { int32_t len; char d[31]; } s_21 = { 30, { 97,99,116,111,114,46,114,111,121,97,108,101,46,115,104,114,105,110,107,32,112,104,97,115,101,32,116,105,109,101,0 } };
static const struct { int32_t len; char d[31]; } s_22 = { 30, { 97,99,116,111,114,46,114,111,121,97,108,101,46,99,108,111,115,101,100,32,112,104,97,115,101,32,116,105,109,101,0 } };
static const struct { int32_t len; char d[38]; } s_23 = { 37, { 97,99,116,111,114,46,114,111,121,97,108,101,46,99,111,117,110,116,115,32,97,108,105,118,101,32,116,101,97,109,115,32,107,105,108,108,115,0 } };
static const struct { int32_t len; char d[18]; } s_24 = { 17, { 97,99,116,111,114,46,114,111,121,97,108,101,46,106,117,109,112,0 } };
static const struct { int32_t len; char d[24]; } s_25 = { 23, { 97,99,116,111,114,46,114,111,121,97,108,101,46,100,111,111,114,67,108,111,115,101,100,0 } };
static const struct { int32_t len; char d[22]; } s_26 = { 21, { 97,99,116,111,114,46,114,111,121,97,108,101,46,102,114,101,101,102,97,108,108,0 } };
static const struct { int32_t len; char d[21]; } s_27 = { 20, { 97,99,116,111,114,46,114,111,121,97,108,101,46,111,117,116,115,105,100,101,0 } };
static const struct { int32_t len; char d[45]; } s_28 = { 44, { 97,99,116,111,114,46,114,111,121,97,108,101,46,102,101,101,100,46,107,110,111,99,107,101,100,32,118,105,99,116,105,109,32,97,99,116,111,114,32,112,108,97,99,101,0 } };
static const struct { int32_t len; char d[48]; } s_29 = { 47, { 97,99,116,111,114,46,114,111,121,97,108,101,46,102,101,101,100,46,101,108,105,109,105,110,97,116,101,100,32,118,105,99,116,105,109,32,97,99,116,111,114,32,112,108,97,99,101,0 } };
static const struct { int32_t len; char d[45]; } s_30 = { 44, { 97,99,116,111,114,46,114,111,121,97,108,101,46,102,101,101,100,46,114,101,118,105,118,101,100,32,118,105,99,116,105,109,32,97,99,116,111,114,32,112,108,97,99,101,0 } };
static const struct { int32_t len; char d[45]; } s_31 = { 44, { 97,99,116,111,114,46,114,111,121,97,108,101,46,102,101,101,100,46,116,101,97,109,79,117,116,32,118,105,99,116,105,109,32,97,99,116,111,114,32,112,108,97,99,101,0 } };
static const struct { int32_t len; char d[37]; } s_32 = { 36, { 97,99,116,111,114,46,114,111,121,97,108,101,46,102,101,101,100,46,101,110,118,105,114,111,110,109,101,110,116,32,118,105,99,116,105,109,0 } };
static const struct { int32_t len; char d[20]; } s_33 = { 19, { 97,99,116,111,114,46,114,111,121,97,108,101,46,119,105,110,110,101,114,0 } };
static const struct { int32_t len; char d[32]; } s_34 = { 31, { 97,99,116,111,114,46,114,111,121,97,108,101,46,112,108,97,99,101,100,32,112,108,97,99,101,32,116,101,97,109,115,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_35 = tn_arr_new(34, 8, 89288343621);
#else
tn_arr * t_35 = tn_arr_new(34, 4, 89288343621);
#endif
((tn_str * *)t_35->p)[0] = ((tn_str *)&s_1);
((tn_str * *)t_35->p)[1] = ((tn_str *)&s_2);
((tn_str * *)t_35->p)[2] = ((tn_str *)&s_3);
((tn_str * *)t_35->p)[3] = ((tn_str *)&s_4);
((tn_str * *)t_35->p)[4] = ((tn_str *)&s_5);
((tn_str * *)t_35->p)[5] = ((tn_str *)&s_6);
((tn_str * *)t_35->p)[6] = ((tn_str *)&s_7);
((tn_str * *)t_35->p)[7] = ((tn_str *)&s_8);
((tn_str * *)t_35->p)[8] = ((tn_str *)&s_9);
((tn_str * *)t_35->p)[9] = ((tn_str *)&s_10);
((tn_str * *)t_35->p)[10] = ((tn_str *)&s_11);
((tn_str * *)t_35->p)[11] = ((tn_str *)&s_12);
((tn_str * *)t_35->p)[12] = ((tn_str *)&s_13);
((tn_str * *)t_35->p)[13] = ((tn_str *)&s_14);
((tn_str * *)t_35->p)[14] = ((tn_str *)&s_15);
((tn_str * *)t_35->p)[15] = ((tn_str *)&s_16);
((tn_str * *)t_35->p)[16] = ((tn_str *)&s_17);
((tn_str * *)t_35->p)[17] = ((tn_str *)&s_18);
((tn_str * *)t_35->p)[18] = ((tn_str *)&s_19);
((tn_str * *)t_35->p)[19] = ((tn_str *)&s_20);
((tn_str * *)t_35->p)[20] = ((tn_str *)&s_21);
((tn_str * *)t_35->p)[21] = ((tn_str *)&s_22);
((tn_str * *)t_35->p)[22] = ((tn_str *)&s_23);
((tn_str * *)t_35->p)[23] = ((tn_str *)&s_24);
((tn_str * *)t_35->p)[24] = ((tn_str *)&s_25);
((tn_str * *)t_35->p)[25] = ((tn_str *)&s_26);
((tn_str * *)t_35->p)[26] = ((tn_str *)&s_27);
((tn_str * *)t_35->p)[27] = ((tn_str *)&s_28);
((tn_str * *)t_35->p)[28] = ((tn_str *)&s_29);
((tn_str * *)t_35->p)[29] = ((tn_str *)&s_30);
((tn_str * *)t_35->p)[30] = ((tn_str *)&s_31);
((tn_str * *)t_35->p)[31] = ((tn_str *)&s_32);
((tn_str * *)t_35->p)[32] = ((tn_str *)&s_33);
((tn_str * *)t_35->p)[33] = ((tn_str *)&s_34);
return t_35;
}
static inline void f__put_actor_screen(S_actor_screen__Pen * v0, S_actor_screen_ScreenMark v1) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = v0->f1;
tn_arr * t_2 = v0->f0;
int32_t t_3 = t_2->len;
if ((t_1 < t_3)) {
tn_arr * t_4 = v0->f0;
int32_t t_5 = v0->f1;
int64_t t_6 = (int64_t)t_5;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_4->len, 0)) tn_panic(1, 89288343639, t_6, t_4->len);
((S_actor_screen_ScreenMark *)t_4->p)[t_6] = v1;
int32_t t_7 = v0->f1;
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(t_7, 1, &t_8), 0)) tn_panic(217, 89288343640, 0, 0);
v0->f1 = t_8;
}
}
static inline int64_t f__rgba_actor_screen(int32_t v0, int32_t v1, int32_t v2, int32_t v3) {
int64_t t_1 = ((((int64_t)((int64_t)v0)) + (((int64_t)((int64_t)v1)) * INT64_C(256))) + (((int64_t)((int64_t)v2)) * INT64_C(65536))) + (((int64_t)((int64_t)v3)) * INT64_C(16777216));
return t_1;
}
static inline S_actor_screen_ScreenMark f__shape_actor_screen(int32_t v0, int64_t v1, float v2, float v3, float v4, float v5, float v6, float v7, float v8, int32_t v9) {
if (__builtin_expect((uint32_t)v1 != v1, 0)) tn_panic(17, 89288343647, v1, 5);
S_actor_screen_ScreenMark t_1 = (S_actor_screen_ScreenMark){ .f0 = v0, .f1 = 0, .f2 = v1, .f3 = INT64_C(0), .f4 = v9, .f5 = 0, .f6 = 0, .f7 = 0, .f8 = v2, .f9 = v3, .f10 = v4, .f11 = v5, .f12 = v6, .f13 = v7, .f14 = v8, .f15 = (0.0f) };
return t_1;
}
static void f__rect_actor_screen(S_actor_screen__Pen * v0, float v1, float v2, float v3, float v4, int64_t v5, float v6) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_actor_screen_ScreenMark t_1 = f__shape_actor_screen(0, v5, v1, v2, v3, v4, (0.0f), (0.0f), v6, 0);
tn_ks = ks; tn_ksd = 0;
f__put_actor_screen(v0, t_1);
}
static void f__line_actor_screen(S_actor_screen__Pen * v0, float v1, float v2, float v3, float v4, int64_t v5, float v6) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_actor_screen_ScreenMark t_1 = f__shape_actor_screen(6, v5, v1, v2, v3, v4, (0.0f), (0.0f), v6, 0);
tn_ks = ks; tn_ksd = 0;
f__put_actor_screen(v0, t_1);
}
static inline S_actor_screen_ScreenMark f__words_actor_screen(int32_t v0, int32_t v1, int64_t v2, int64_t v3, float v4, float v5, float v6, float v7, float v8, float v9, float v10, int32_t v11, int32_t v12, int32_t v13) {
if (__builtin_expect((uint32_t)v2 != v2, 0)) tn_panic(17, 89288343655, v2, 5);
if (__builtin_expect((uint32_t)v3 != v3, 0)) tn_panic(17, 89288343655, v3, 5);
S_actor_screen_ScreenMark t_1 = (S_actor_screen_ScreenMark){ .f0 = v0, .f1 = v1, .f2 = v2, .f3 = v3, .f4 = v11, .f5 = v12, .f6 = v13, .f7 = 0, .f8 = v4, .f9 = v5, .f10 = v6, .f11 = (0.0f), .f12 = v7, .f13 = v8, .f14 = v9, .f15 = v10 };
return t_1;
}
static void f__hand_actor_screen(S_actor_screen__Pen * v0, S_actor_screen_ScreenHand v1, float v2, float v3) {
float v4;
float v5;
int64_t v6;
float v7;
float v8;
S_actor_screen_ScreenMark v9;
float v10;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
v4 = (v2 / (2.0f));
v5 = (v3 / (2.0f));
tn_ks = ks; tn_ksd = 0;
f__line_actor_screen(v0, (v4 - (5.0f)), v5, (v4 + (5.0f)), v5, INT64_C(4294967295), (1.5f));
tn_ks = ks; tn_ksd = 0;
f__line_actor_screen(v0, v4, (v5 - (5.0f)), v4, (v5 + (5.0f)), INT64_C(4294967295), (1.5f));
uint8_t t_1 = v1.f5;
if (t_1) {
int64_t t_2 = f__rgba_actor_screen(255, 100, 60, 255);
v6 = t_2;
tn_ks = ks; tn_ksd = 0;
f__line_actor_screen(v0, (v4 - (8.0f)), (v5 + (8.0f)), (v4 - (14.0f)), (v5 + (14.0f)), v6, (2.0f));
tn_ks = ks; tn_ksd = 0;
f__line_actor_screen(v0, (v4 - (8.0f)), (v5 - (8.0f)), (v4 - (14.0f)), (v5 - (14.0f)), v6, (2.0f));
tn_ks = ks; tn_ksd = 0;
f__line_actor_screen(v0, (v4 + (8.0f)), (v5 + (8.0f)), (v4 + (14.0f)), (v5 + (14.0f)), v6, (2.0f));
tn_ks = ks; tn_ksd = 0;
f__line_actor_screen(v0, (v4 + (8.0f)), (v5 - (8.0f)), (v4 + (14.0f)), (v5 - (14.0f)), v6, (2.0f));
}
float t_3;
uint8_t t_4 = v1.f6;
uint8_t t_5 = t_4;
switch (t_5) {
case INT64_C(1):
{
t_3 = (0.5f);
break;
}
default: {
t_3 = (0.65f);
break;
}
}
v7 = (v2 * t_3);
float t_6;
uint8_t t_7 = v1.f6;
uint8_t t_8 = t_7;
switch (t_8) {
case INT64_C(1):
{
t_6 = (0.65f);
break;
}
default: {
t_6 = (0.79f);
break;
}
}
float t_9 = v1.f1;
v8 = ((v3 * t_6) + (t_9 * (110.0f)));
uint8_t t_10 = v1.f8;
if (t_10) {
double t_11 = v1.f0;
v8 = (v8 + ((f_sinf((((float)t_11) * (10.0f)))) * (3.0f)));
}
uint8_t t_12 = v1.f9;
if (t_12) {
double t_13 = v1.f0;
v8 = (v8 + ((45.0f) + ((f_sinf((((float)t_13) * (8.0f)))) * (20.0f))));
}
int64_t t_14 = f__rgba_actor_screen(44, 51, 59, 255);
S_actor_screen_ScreenMark t_15 = f__shape_actor_screen(5, t_14, (v7 - (38.0f)), v3, (v7 + (70.0f)), v3, (v7 + (35.0f)), (v8 + (45.0f)), (v7 - (25.0f)), 0);
v9 = t_15;
v9.f15 = (v8 + (45.0f));
tn_ks = ks; tn_ksd = 0;
f__put_actor_screen(v0, v9);
float t_16 = v1.f2;
float t_17 = v1.f2;
int64_t t_18 = f__rgba_actor_screen(80, 91, 103, 255);
tn_ks = ks; tn_ksd = 0;
f__rect_actor_screen(v0, (v7 - t_16), v8, (v7 + t_17), (v8 + (105.0f)), t_18, (4.0f));
int64_t t_19 = f__rgba_actor_screen(160, 175, 185, 255);
tn_ks = ks; tn_ksd = 0;
f__rect_actor_screen(v0, (v7 - (5.0f)), (v8 - (5.0f)), (v7 + (5.0f)), (v8 + (10.0f)), t_19, (2.0f));
float t_20 = v1.f1;
if (((uint8_t)tn_lt_f32((0.0f), t_20))) {
int64_t t_21 = f__rgba_actor_screen(255, 210, 70, 230);
S_actor_screen_ScreenMark t_22 = f__shape_actor_screen(4, t_21, (v7 - (35.0f)), (v8 - (10.0f)), (v7 + (30.0f)), (v8 - (5.0f)), v7, (v8 - (70.0f)), (0.0f), 0);
tn_ks = ks; tn_ksd = 0;
f__put_actor_screen(v0, t_22);
int64_t t_23 = f__rgba_actor_screen(255, 225, 140, 150);
tn_ks = ks; tn_ksd = 0;
f__line_actor_screen(v0, v7, (v8 - (30.0f)), v4, v5, t_23, (1.5f));
}
uint8_t t_24 = v1.f6;
uint8_t t_25 = t_24;
if (t_25) {
uint8_t t_26 = v1.f7;
t_25 = t_26;
}
if (t_25) {
v10 = (v3 * (0.38f));
tn_ks = ks; tn_ksd = 0;
f__rect_actor_screen(v0, (0.0f), (0.0f), (v4 - v10), v3, INT64_C(4278190080), (0.0f));
tn_ks = ks; tn_ksd = 0;
f__rect_actor_screen(v0, (v4 + v10), (0.0f), v2, v3, INT64_C(4278190080), (0.0f));
tn_ks = ks; tn_ksd = 0;
f__rect_actor_screen(v0, (v4 - v10), (0.0f), (v4 + v10), (v5 - v10), INT64_C(4278190080), (0.0f));
tn_ks = ks; tn_ksd = 0;
f__rect_actor_screen(v0, (v4 - v10), (v5 + v10), (v4 + v10), v3, INT64_C(4278190080), (0.0f));
S_actor_screen_ScreenMark t_27 = f__shape_actor_screen(3, INT64_C(4278190080), v4, v5, v10, (0.0f), (0.0f), (0.0f), (12.0f), 64);
tn_ks = ks; tn_ksd = 0;
f__put_actor_screen(v0, t_27);
tn_ks = ks; tn_ksd = 0;
f__line_actor_screen(v0, (v4 - v10), v5, (v4 + v10), v5, INT64_C(4278190080), (1.0f));
tn_ks = ks; tn_ksd = 0;
f__line_actor_screen(v0, v4, (v5 - v10), v4, (v5 + v10), INT64_C(4278190080), (1.0f));
}
uint8_t t_28 = v1.f10;
if (t_28) {
int64_t t_29 = f__rgba_actor_screen(165, 170, 175, 250);
tn_ks = ks; tn_ksd = 0;
f__rect_actor_screen(v0, (0.0f), (0.0f), v2, v3, t_29, (0.0f));
}
float t_30 = v1.f3;
if (((uint8_t)tn_lt_f32((0.0f), t_30))) {
float t_31 = v1.f3;
int32_t t_32 = tn_f2i32((t_31 * (255.0f)));
int64_t t_33 = f__rgba_actor_screen(255, 255, 255, t_32);
tn_ks = ks; tn_ksd = 0;
f__rect_actor_screen(v0, (0.0f), (0.0f), v2, v3, t_33, (0.0f));
}
}
static inline float f__on_actor_screen(double v0, double v1, float v2, float v3) {
return (v2 + (((float)(v0 / v1)) * v3));
}
static void f__zone_actor_screen(S_actor_screen__Pen * v0, S_actor_screen_ScreenZone v1, tn_arr * v2, tn_arr * v3, float v4, float v5, float v6) {
float v7;
float v8;
float v9;
double v10;
double v11;
int32_t v12;
float v13;
float v14;
float v15;
float v16;
float v17;
int32_t v18;
uint8_t v19;
float v20;
int32_t v21;
S_actor_screen_ScreenEvent v22;
int64_t v23;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
float t_1 = tn_min_f32((220.0f), (v5 * (0.3f)));
v7 = t_1;
v8 = ((v4 - v7) - (16.0f));
v9 = (16.0f);
double t_2 = v1.f2;
double t_3 = v1.f0;
v10 = (t_2 - t_3);
double t_4 = v1.f3;
double t_5 = v1.f1;
v11 = (t_4 - t_5);
int64_t t_6 = f__rgba_actor_screen(20, 28, 24, 200);
tn_ks = ks; tn_ksd = 0;
f__rect_actor_screen(v0, v8, v9, (v8 + v7), (v9 + v7), t_6, (4.0f));
S_actor_screen_ScreenMark t_7 = f__shape_actor_screen(7, INT64_C(0), v8, v9, (v8 + v7), (v9 + v7), (0.0f), (0.0f), (0.0f), 0);
tn_ks = ks; tn_ksd = 0;
f__put_actor_screen(v0, t_7);
uint8_t t_8 = v1.f24;
if (t_8) {
int64_t t_9 = f__rgba_actor_screen(220, 40, 30, 110);
double t_10 = v1.f6.f0;
double t_11 = v1.f0;
float t_12 = f__on_actor_screen((t_10 - t_11), v10, v8, v7);
double t_13 = v1.f6.f1;
double t_14 = v1.f1;
float t_15 = f__on_actor_screen((t_13 - t_14), v11, v9, v7);
double t_16 = v1.f6.f2;
float t_17 = f__on_actor_screen(t_16, v10, (0.0f), v7);
S_actor_screen_ScreenMark t_18 = f__shape_actor_screen(2, t_9, t_12, t_15, t_17, (0.0f), (0.0f), (0.0f), (0.0f), 40);
tn_ks = ks; tn_ksd = 0;
f__put_actor_screen(v0, t_18);
}
int64_t t_19 = f__rgba_actor_screen(70, 140, 255, 255);
double t_20 = v1.f4.f0;
double t_21 = v1.f0;
float t_22 = f__on_actor_screen((t_20 - t_21), v10, v8, v7);
double t_23 = v1.f4.f1;
double t_24 = v1.f1;
float t_25 = f__on_actor_screen((t_23 - t_24), v11, v9, v7);
double t_26 = v1.f4.f2;
float t_27 = f__on_actor_screen(t_26, v10, (0.0f), v7);
S_actor_screen_ScreenMark t_28 = f__shape_actor_screen(3, t_19, t_22, t_25, t_27, (0.0f), (0.0f), (0.0f), (2.0f), 96);
tn_ks = ks; tn_ksd = 0;
f__put_actor_screen(v0, t_28);
double t_29 = v1.f5.f0;
double t_30 = v1.f0;
float t_31 = f__on_actor_screen((t_29 - t_30), v10, v8, v7);
double t_32 = v1.f5.f1;
double t_33 = v1.f1;
float t_34 = f__on_actor_screen((t_32 - t_33), v11, v9, v7);
double t_35 = v1.f5.f2;
float t_36 = f__on_actor_screen(t_35, v10, (0.0f), v7);
S_actor_screen_ScreenMark t_37 = f__shape_actor_screen(3, INT64_C(4294967295), t_31, t_34, t_36, (0.0f), (0.0f), (0.0f), (1.5f), 96);
tn_ks = ks; tn_ksd = 0;
f__put_actor_screen(v0, t_37);
int32_t t_38 = v3->len;
int32_t t_39 = (t_38 / 2);
int64_t l_40 = v3->len; void *d_40 = (void *)v3->p;
int64_t t_41 = INT64_C(0) * 2;
int64_t t_42 = INT64_C(0) * 2;
int64_t t_43 = 1;
int64_t t_44 = t_42 + t_43;
if (__builtin_expect_with_probability(tn_fits(t_41, (int64_t)(0) * 2, ((int64_t)(t_39) - 1) * 2 + 1, l_40) && tn_fits(t_44, (int64_t)(0) * 2, ((int64_t)(t_39) - 1) * 2 + 1, l_40), 1, 1.0)) {
for (v12 = 0; v12 < t_39; v12++) { 
double t_45 = ((double *)d_40)[((int64_t)v12 * (int64_t)2)];
double t_46 = v1.f0;
float t_47 = f__on_actor_screen((t_45 - t_46), v10, v8, v7);
v13 = t_47;
double t_48 = ((double *)d_40)[(((int64_t)v12 * (int64_t)2) + (int64_t)1)];
double t_49 = v1.f1;
float t_50 = f__on_actor_screen((t_48 - t_49), v11, v9, v7);
v14 = t_50;
int64_t t_51 = f__rgba_actor_screen(255, 200, 40, 255);
tn_ks = ks; tn_ksd = 0;
f__rect_actor_screen(v0, (v13 - (3.0f)), (v14 - (3.0f)), (v13 + (3.0f)), (v14 + (3.0f)), t_51, (0.0f));
}
} else {
for (v12 = 0; v12 < t_39; v12++) { 
int64_t t_52 = ((int64_t)v12 * (int64_t)2);
if (__builtin_expect((uint64_t)t_52 >= (uint64_t)l_40, 0)) tn_panic(1, 89288343775, t_52, l_40);
double t_53 = ((double *)d_40)[t_52];
double t_54 = v1.f0;
float t_55 = f__on_actor_screen((t_53 - t_54), v10, v8, v7);
v13 = t_55;
int64_t t_56 = (((int64_t)v12 * (int64_t)2) + (int64_t)1);
if (__builtin_expect((uint64_t)t_56 >= (uint64_t)l_40, 0)) tn_panic(1, 89288343776, t_56, l_40);
double t_57 = ((double *)d_40)[t_56];
double t_58 = v1.f1;
float t_59 = f__on_actor_screen((t_57 - t_58), v11, v9, v7);
v14 = t_59;
int64_t t_60 = f__rgba_actor_screen(255, 200, 40, 255);
tn_ks = ks; tn_ksd = 0;
f__rect_actor_screen(v0, (v13 - (3.0f)), (v14 - (3.0f)), (v13 + (3.0f)), (v14 + (3.0f)), t_60, (0.0f));
}

}

int32_t t_61 = v1.f16;
if ((t_61 == 0)) {
int64_t t_62 = f__rgba_actor_screen(230, 230, 230, 255);
double t_63 = v1.f7;
double t_64 = v1.f0;
float t_65 = f__on_actor_screen((t_63 - t_64), v10, v8, v7);
double t_66 = v1.f8;
double t_67 = v1.f1;
float t_68 = f__on_actor_screen((t_66 - t_67), v11, v9, v7);
S_actor_screen_ScreenMark t_69 = f__shape_actor_screen(2, t_62, t_65, t_68, (4.0f), (0.0f), (0.0f), (0.0f), (0.0f), 0);
tn_ks = ks; tn_ksd = 0;
f__put_actor_screen(v0, t_69);
}
double t_70 = v1.f9;
double t_71 = v1.f0;
float t_72 = f__on_actor_screen((t_70 - t_71), v10, v8, v7);
v15 = t_72;
double t_73 = v1.f10;
double t_74 = v1.f1;
float t_75 = f__on_actor_screen((t_73 - t_74), v11, v9, v7);
v16 = t_75;
double t_76 = v1.f11;
v17 = ((float)(t_76 * (6.2831853)));
int64_t t_77 = f__rgba_actor_screen(255, 240, 80, 255);
S_actor_screen_ScreenMark t_78 = f__shape_actor_screen(4, t_77, (v15 + ((f_sin2f(v17)) * (8.0f))), (v16 + ((f_cos2f(v17)) * (8.0f))), (v15 + ((f_sin2f((v17 + (2.5f)))) * (5.0f))), (v16 + ((f_cos2f((v17 + (2.5f)))) * (5.0f))), (v15 + ((f_sin2f((v17 - (2.5f)))) * (5.0f))), (v16 + ((f_cos2f((v17 - (2.5f)))) * (5.0f))), (0.0f), 0);
tn_ks = ks; tn_ksd = 0;
f__put_actor_screen(v0, t_78);
S_actor_screen_ScreenMark t_79 = f__shape_actor_screen(8, INT64_C(0), (0.0f), (0.0f), (0.0f), (0.0f), (0.0f), (0.0f), (0.0f), 0);
tn_ks = ks; tn_ksd = 0;
f__put_actor_screen(v0, t_79);
int32_t t_80 = v1.f14;
int32_t t_81 = f_clamp_int_(t_80, 0, 3);
int32_t t_82; if (__builtin_expect(__builtin_add_overflow(18, t_81, &t_82), 0)) tn_panic(217, 89288343786, 0, 0);
int32_t t_83 = v1.f15;
int32_t t_84; if (__builtin_expect(__builtin_add_overflow(t_83, 1, &t_84), 0)) tn_panic(217, 89288343786, 0, 0);
int32_t t_85 = v1.f17;
S_actor_screen_ScreenMark t_86 = f__words_actor_screen(10, t_82, INT64_C(0), INT64_C(0), (0.0f), (0.0f), (0.0f), (0.0f), (0.0f), (0.0f), (0.0f), t_84, t_85, 0);
tn_ks = ks; tn_ksd = 0;
f__put_actor_screen(v0, t_86);
int64_t t_87 = f__rgba_actor_screen(0, 0, 0, 140);
int32_t t_88 = v1.f18;
int32_t t_89 = v1.f19;
int32_t t_90 = v1.f20;
S_actor_screen_ScreenMark t_91 = f__words_actor_screen(9, 22, INT64_C(4294967295), t_87, (v4 / (2.0f)), (14.0f), (0.5f), (10.0f), (6.0f), (1.0f), (4.0f), t_88, t_89, t_90);
tn_ks = ks; tn_ksd = 0;
f__put_actor_screen(v0, t_91);
int32_t t_92;
int32_t t_93 = v1.f16;
uint8_t t_94 = (t_93 == 0);
switch (t_94) {
case INT64_C(1):
{
int32_t t_95;
uint8_t t_96 = v1.f25;
uint8_t t_97 = t_96;
switch (t_97) {
case INT64_C(1):
{
t_95 = 23;
break;
}
default: {
t_95 = 24;
break;
}
}
t_92 = t_95;
break;
}
default: {
int32_t t_98;
int32_t t_99 = v1.f16;
uint8_t t_100 = (t_99 == 1);
switch (t_100) {
case INT64_C(1):
{
t_98 = 25;
break;
}
default: {
int32_t t_101;
uint8_t t_102 = v1.f26;
uint8_t t_103 = t_102;
if (t_103) {
int32_t t_104 = v1.f12;
t_103 = (t_104 > 0);
}
uint8_t t_105 = t_103;
switch (t_105) {
case INT64_C(1):
{
t_101 = 26;
break;
}
default: {
t_101 = (-1);
break;
}
}
t_98 = t_101;
break;
}
}
t_92 = t_98;
break;
}
}
v18 = t_92;
uint8_t t_106 = v1.f26;
uint8_t t_107 = t_106;
if (t_107) {
int32_t t_108 = v1.f16;
t_107 = (t_108 == 3);
}
v19 = t_107;
if ((v18 >= 0)) {
int64_t t_109;
uint8_t t_110 = v19;
switch (t_110) {
case INT64_C(1):
{
int64_t t_111 = f__rgba_actor_screen(255, 90, 70, 255);
t_109 = t_111;
break;
}
default: {
int64_t t_112 = f__rgba_actor_screen(230, 230, 230, 255);
t_109 = t_112;
break;
}
}
S_actor_screen_ScreenMark t_113 = f__words_actor_screen(9, v18, t_109, INT64_C(0), (v4 / (2.0f)), (v5 * (0.62f)), (0.5f), (0.0f), (0.0f), (1.0f), (0.0f), 0, 0, 0);
tn_ks = ks; tn_ksd = 0;
f__put_actor_screen(v0, t_113);
}
if (v19) {
int64_t t_114 = f__rgba_actor_screen(220, 40, 30, 160);
S_actor_screen_ScreenMark t_115 = f__shape_actor_screen(1, t_114, (2.0f), (2.0f), (v4 - (2.0f)), (v5 - (2.0f)), (0.0f), (0.0f), (6.0f), 0);
tn_ks = ks; tn_ksd = 0;
f__put_actor_screen(v0, t_115);
}
v20 = ((v9 + v7) + (12.0f));
int32_t t_116 = v2->len;
int32_t t_117 = t_116;
int64_t l_118 = v2->len; void *d_118 = (void *)v2->p;
{
for (v21 = 0; v21 < t_117; v21++) { 
int32_t t_119 = v2->len;
int64_t t_120 = (((int64_t)t_119 - (int64_t)1) - (int64_t)v21);
if (__builtin_expect((uint64_t)t_120 >= (uint64_t)l_118, 0)) tn_panic(1, 89288343795, t_120, l_118);
S_actor_screen_ScreenEvent t_121 = ((S_actor_screen_ScreenEvent *)d_118)[t_120];
v22 = t_121;
int32_t t_122 = v22.f0;
if ((t_122 >= 0)) {
int64_t t_123;
int32_t t_124 = v22.f1;
int32_t t_125 = v1.f13;
uint8_t t_126 = (t_124 == t_125);
switch (t_126) {
case INT64_C(1):
{
int64_t t_127 = f__rgba_actor_screen(255, 120, 90, 255);
t_123 = t_127;
break;
}
default: {
int64_t t_128;
int32_t t_129 = v22.f2;
int32_t t_130 = v1.f13;
uint8_t t_131 = (t_129 == t_130);
switch (t_131) {
case INT64_C(1):
{
int64_t t_132 = f__rgba_actor_screen(255, 230, 120, 255);
t_128 = t_132;
break;
}
default: {
int64_t t_133 = f__rgba_actor_screen(220, 220, 220, 255);
t_128 = t_133;
break;
}
}
t_123 = t_128;
break;
}
}
v23 = t_123;
int32_t t_134;
int32_t t_135 = v22.f0;
uint8_t t_136 = (t_135 != 3);
if (t_136) {
int32_t t_137 = v22.f2;
t_136 = (t_137 == 0);
}
uint8_t t_138 = t_136;
switch (t_138) {
case INT64_C(1):
{
t_134 = 31;
break;
}
default: {
int32_t t_139 = v22.f0;
int32_t t_140; if (__builtin_expect(__builtin_add_overflow(27, t_139, &t_140), 0)) tn_panic(217, 89288343798, 0, 0);
t_134 = t_140;
break;
}
}
int32_t t_141 = v22.f1;
int32_t t_142 = v22.f2;
int32_t t_143 = v22.f3;
S_actor_screen_ScreenMark t_144 = f__words_actor_screen(9, t_134, v23, INT64_C(0), (v4 - (16.0f)), v20, (1.0f), (0.0f), (0.0f), (1.0f), (0.0f), t_141, t_142, t_143);
tn_ks = ks; tn_ksd = 0;
f__put_actor_screen(v0, t_144);
v20 = (v20 + (v6 + (3.0f)));
}
}

}

uint8_t t_145 = v1.f27;
uint8_t t_146 = t_145;
if (!t_146) {
int32_t t_147 = v1.f12;
uint8_t t_148 = (t_147 <= 0);
if (t_148) {
int32_t t_149 = v1.f21;
t_148 = (t_149 > 0);
}
t_146 = t_148;
}
if (t_146) {
int32_t t_150;
int32_t t_151 = v1.f21;
uint8_t t_152 = (t_151 == 1);
switch (t_152) {
case INT64_C(1):
{
t_150 = 32;
break;
}
default: {
t_150 = 33;
break;
}
}
int64_t t_153 = f__rgba_actor_screen(255, 215, 90, 255);
int64_t t_154 = f__rgba_actor_screen(0, 0, 0, 170);
int32_t t_155 = v1.f21;
int32_t t_156 = v1.f22;
S_actor_screen_ScreenMark t_157 = f__words_actor_screen(9, t_150, t_153, t_154, (v4 / (2.0f)), (v5 * (0.4f)), (0.5f), (20.0f), (10.0f), (2.0f), (6.0f), t_155, t_156, 0);
tn_ks = ks; tn_ksd = 0;
f__put_actor_screen(v0, t_157);
}
}
static inline int32_t f_over_actor_screen(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, float v5, float v6, float v7) {
S_actor_screen__Pen * v8;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_actor_screen__Pen * t_1 = tn_alloc(sizeof(S_actor_screen__Pen));
t_1->f0 = v0;
t_1->f1 = 0;
v8 = t_1;
int64_t t_2 = (int64_t)0;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v1->len, 0)) tn_panic(1, 89288343810, t_2, v1->len);
uint8_t t_3 = ((S_actor_screen_ScreenHand *)v1->p)[t_2].f4;
if ((!t_3)) {
int64_t t_4 = (int64_t)0;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v1->len, 0)) tn_panic(1, 89288343810, t_4, v1->len);
S_actor_screen_ScreenHand t_5 = ((S_actor_screen_ScreenHand *)v1->p)[t_4];
tn_ks = ks; tn_ksd = 0;
f__hand_actor_screen(v8, t_5, v5, v6);
}
int64_t t_6 = (int64_t)0;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v2->len, 0)) tn_panic(1, 89288343811, t_6, v2->len);
uint8_t t_7 = ((S_actor_screen_ScreenZone *)v2->p)[t_6].f23;
if (t_7) {
int64_t t_8 = (int64_t)0;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v2->len, 0)) tn_panic(1, 89288343811, t_8, v2->len);
S_actor_screen_ScreenZone t_9 = ((S_actor_screen_ScreenZone *)v2->p)[t_8];
tn_ks = ks; tn_ksd = 0;
f__zone_actor_screen(v8, t_9, v3, v4, v5, v6, v7);
}
int32_t t_10 = v8->f1;
return t_10;
}
static void f__row_actor_screen(S_actor_screen__Pen * v0, int32_t v1, int64_t v2, float v3, int32_t v4, int32_t v5, int32_t v6, int32_t v7) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
if (__builtin_expect((uint32_t)v2 != v2, 0)) tn_panic(17, 89288343843, v2, 5);
S_actor_screen_ScreenMark t_1 = (S_actor_screen_ScreenMark){ .f0 = 11, .f1 = v1, .f2 = v2, .f3 = INT64_C(0), .f4 = v4, .f5 = v5, .f6 = v6, .f7 = v7, .f8 = (0.0f), .f9 = (0.0f), .f10 = (0.0f), .f11 = (0.0f), .f12 = (0.0f), .f13 = (0.0f), .f14 = v3, .f15 = (0.0f) };
tn_ks = ks; tn_ksd = 0;
f__put_actor_screen(v0, t_1);
}
static void f__say_actor_screen(S_actor_screen__Pen * v0, int32_t v1) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = 0;
f__row_actor_screen(v0, v1, INT64_C(0), (0.0f), 0, 0, 0, 0);
}
static inline int32_t f_panel(tn_arr * v0, tn_arr * v1, tn_arr * v2) {
S_actor_screen_ScreenPanel v3;
S_actor_screen__Pen * v4;
int32_t v5;
int32_t v6;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int64_t t_1 = (int64_t)0;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v1->len, 0)) tn_panic(1, 89288343850, t_1, v1->len);
S_actor_screen_ScreenPanel t_2 = ((S_actor_screen_ScreenPanel *)v1->p)[t_1];
v3 = t_2;
S_actor_screen__Pen * t_3 = tn_alloc(sizeof(S_actor_screen__Pen));
t_3->f0 = v0;
t_3->f1 = 0;
v4 = t_3;
uint8_t t_4 = v3.f14;
if (t_4) {
int32_t t_5 = v3.f0;
int32_t t_6 = v3.f1;
int32_t t_7 = v3.f2;
int32_t t_8 = v3.f3;
S_actor_screen_ScreenMark t_9 = (S_actor_screen_ScreenMark){ .f0 = 12, .f1 = 0, .f2 = INT64_C(0), .f3 = INT64_C(0), .f4 = t_5, .f5 = t_6, .f6 = t_7, .f7 = t_8, .f8 = (0.0f), .f9 = (0.0f), .f10 = (0.0f), .f11 = (0.0f), .f12 = (0.0f), .f13 = (0.0f), .f14 = (0.0f), .f15 = (0.0f) };
tn_ks = ks; tn_ksd = 0;
f__put_actor_screen(v4, t_9);
}
uint8_t t_10 = v3.f13;
if ((!t_10)) {
int32_t t_11 = v3.f0;
int32_t t_12 = v3.f1;
int32_t t_13 = v3.f2;
int32_t t_14 = v3.f3;
tn_ks = ks; tn_ksd = 0;
f__row_actor_screen(v4, 0, INT64_C(0), (0.0f), t_11, t_12, t_13, t_14);
}
uint8_t t_15 = v3.f18;
if (t_15) {
tn_ks = ks; tn_ksd = 0;
f__say_actor_screen(v4, 17);
}
uint8_t t_16 = v3.f13;
if ((!t_16)) {
int32_t t_17 = v3.f4;
tn_ks = ks; tn_ksd = 0;
f__row_actor_screen(v4, 1, INT64_C(0), (0.0f), t_17, 0, 0, 0);
uint8_t t_18 = v3.f19;
if (t_18) {
tn_ks = ks; tn_ksd = 0;
f__say_actor_screen(v4, 2);
} else {
int32_t t_19 = v3.f1;
if ((t_19 == 0)) {
tn_ks = ks; tn_ksd = 0;
f__say_actor_screen(v4, 3);
}
}
uint8_t t_20 = v3.f14;
if ((!t_20)) {
int32_t t_21 = v3.f5;
int32_t t_22 = t_21;
{
for (v5 = 0; v5 < t_22; v5++) { 
int64_t t_23;
int32_t t_24 = v3.f4;
uint8_t t_25 = (v5 == t_24);
switch (t_25) {
case INT64_C(1):
{
int64_t t_26 = f__rgba_actor_screen(255, 204, 77, 255);
t_23 = t_26;
break;
}
default: {
int64_t t_27 = f__rgba_actor_screen(153, 166, 179, 255);
t_23 = t_27;
break;
}
}
tn_ks = ks; tn_ksd = 0;
f__row_actor_screen(v4, 4, t_23, (0.0f), (v5 + 1), v5, 0, 0);
}

}

}
}
uint8_t t_28 = v3.f15;
if ((!t_28)) {
tn_ks = ks; tn_ksd = 0;
f__row_actor_screen(v4, 5, INT64_C(0), (1.0f), 0, 0, 0, 0);
} else {
uint8_t t_29 = v3.f14;
if ((!t_29)) {
int32_t t_30;
uint8_t t_31 = v3.f13;
uint8_t t_32 = t_31;
switch (t_32) {
case INT64_C(1):
{
t_30 = 6;
break;
}
default: {
t_30 = 7;
break;
}
}
tn_ks = ks; tn_ksd = 0;
f__row_actor_screen(v4, t_30, INT64_C(0), (1.0f), 0, 0, 0, 0);
}
}
uint8_t t_33 = v3.f16;
if ((!t_33)) {
tn_ks = ks; tn_ksd = 0;
f__say_actor_screen(v4, 8);
}
uint8_t t_34 = v3.f17;
if (t_34) {
tn_ks = ks; tn_ksd = 0;
f__say_actor_screen(v4, 9);
}
uint8_t t_35 = v3.f20;
uint8_t t_36 = (!t_35);
if (!t_36) {
uint8_t t_37 = v3.f13;
t_36 = t_37;
}
if (t_36) {
int32_t t_38 = v4->f1;
return t_38;
}
int32_t t_39 = v3.f6;
int32_t t_40 = v3.f7;
tn_ks = ks; tn_ksd = 0;
f__row_actor_screen(v4, 10, INT64_C(0), (0.0f), t_39, t_40, 0, 0);
uint8_t t_41 = v3.f21;
if (t_41) {
tn_ks = ks; tn_ksd = 0;
f__say_actor_screen(v4, 11);
}
int32_t t_42 = v3.f0;
if ((t_42 <= 0)) {
tn_ks = ks; tn_ksd = 0;
f__say_actor_screen(v4, 12);
}
int32_t t_43 = v3.f8;
if ((t_43 >= 0)) {
int32_t t_44 = v3.f8;
tn_ks = ks; tn_ksd = 0;
f__row_actor_screen(v4, 13, INT64_C(0), (0.0f), t_44, 0, 0, 0);
}
uint8_t t_45 = v3.f14;
if ((!t_45)) {
tn_ks = ks; tn_ksd = 0;
f__row_actor_screen(v4, 14, INT64_C(0), (1.0f), 0, 0, 0, 0);
}
uint8_t t_46 = v3.f22;
if (t_46) {
int32_t t_47 = v2->len;
int32_t t_48 = (t_47 / 2);
int64_t l_49 = v2->len; void *d_49 = (void *)v2->p;
int64_t t_50 = INT64_C(0) * 2;
int64_t t_51 = INT64_C(0) * 2;
int64_t t_52 = 1;
int64_t t_53 = t_51 + t_52;
if (__builtin_expect_with_probability(tn_fits(t_50, (int64_t)(0) * 2, ((int64_t)(t_48) - 1) * 2 + 1, l_49) && tn_fits(t_53, (int64_t)(0) * 2, ((int64_t)(t_48) - 1) * 2 + 1, l_49), 1, 1.0)) {
for (v6 = 0; v6 < t_48; v6++) { 
int32_t t_54 = ((int32_t *)d_49)[((int64_t)v6 * (int64_t)2)];
int32_t t_55 = ((int32_t *)d_49)[(((int64_t)v6 * (int64_t)2) + (int64_t)1)];
tn_ks = ks; tn_ksd = 0;
f__row_actor_screen(v4, 15, INT64_C(0), (0.0f), t_54, t_55, 0, 0);
}
} else {
for (v6 = 0; v6 < t_48; v6++) { 
int64_t t_56 = ((int64_t)v6 * (int64_t)2);
if (__builtin_expect((uint64_t)t_56 >= (uint64_t)l_49, 0)) tn_panic(1, 89288343872, t_56, l_49);
int32_t t_57 = ((int32_t *)d_49)[t_56];
int64_t t_58 = (((int64_t)v6 * (int64_t)2) + (int64_t)1);
if (__builtin_expect((uint64_t)t_58 >= (uint64_t)l_49, 0)) tn_panic(1, 89288343872, t_58, l_49);
int32_t t_59 = ((int32_t *)d_49)[t_58];
tn_ks = ks; tn_ksd = 0;
f__row_actor_screen(v4, 15, INT64_C(0), (0.0f), t_57, t_59, 0, 0);
}

}

}
uint8_t t_60 = v3.f23;
if (t_60) {
int32_t t_61 = v3.f9;
int32_t t_62 = v3.f10;
int32_t t_63 = v3.f11;
int32_t t_64 = v3.f12;
tn_ks = ks; tn_ksd = 0;
f__row_actor_screen(v4, 16, INT64_C(0), (0.0f), t_61, t_62, t_63, t_64);
}
int32_t t_65 = v4->f1;
return t_65;
}
static inline int32_t f_wall(tn_arr * v0, S_actor_screen_ScreenCircle v1, double v2, double v3, double v4) {
double v5;
double v6;
int32_t v7;
int32_t v8;
double v9;
double v10;
int32_t v11;
double v12;
double v13;
double v14;
double v15;
double v16;
double v17;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
double t_1 = v1.f2;
if ((t_1 <= (0.0))) {
return 0;
}
double t_2 = v1.f0;
double t_3 = v1.f1;
v5 = (f_atan2((v2 - t_2), (v3 - t_3)));
double t_4 = v1.f2;
double t_5 = tn_max_f64(t_4, (1.0));
double t_6 = tn_min_f64((3.14159265), (v4 / t_5));
v6 = t_6;
double t_7 = v1.f2;
double t_8 = tn_min_f64((400.0), ((v6 * t_7) / (6.0)));
int32_t t_9 = tn_f2i32(t_8);
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(t_9, 1, &t_10), 0)) tn_panic(217, 89288343890, 0, 0);
v7 = t_10;
v8 = 0;
double t_11 = v1.f0;
double t_12 = v1.f2;
v9 = (t_11 + ((f_sin2((v5 - v6))) * t_12));
double t_13 = v1.f1;
double t_14 = v1.f2;
v10 = (t_13 + ((f_cos2((v5 - v6))) * t_14));
int32_t t_15; if (__builtin_expect(__builtin_add_overflow(v7, 1, &t_15), 0)) tn_panic(217, 89288343894, 0, 0);
int32_t t_16 = t_15;
int64_t l_17 = v0->len; void *d_17 = (void *)v0->p;
int32_t t_18 = (- v7);
if (tn_counts_in(v8, INT64_C(1), t_18, t_16)) {
for (v11 = t_18; v11 < t_16; v11++) { 
v12 = (v5 + ((v6 * ((double)(v11 + 1))) / ((double)v7)));
double t_19 = v1.f0;
double t_20 = v1.f2;
v13 = (t_19 + ((f_sin2(v12)) * t_20));
double t_21 = v1.f1;
double t_22 = v1.f2;
v14 = (t_21 + ((f_cos2(v12)) * t_22));
v15 = (v13 - v9);
v16 = (v14 - v10);
double t_23 = sqrt(((v15 * v15) + (v16 * v16)));
v17 = t_23;
uint8_t t_24 = (v17 >= (0.01));
if (t_24) {
int32_t t_25 = v0->len;
t_24 = (v8 < t_25);
}
if (t_24) {
int64_t t_26 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)l_17, 0)) tn_panic(1, 89288343902, t_26, l_17);
((S_actor_screen_ScreenWall *)d_17)[t_26] = ((S_actor_screen_ScreenWall){ .f0 = v9, .f1 = v10, .f2 = ((float)(f_atan2(v15, v16))), .f3 = ((float)v17) });
v8 = (v8 + 1);
}
v9 = v13;
v10 = v14;
}
} else {
for (v11 = t_18; v11 < t_16; v11++) { 
v12 = (v5 + ((v6 * ((double)(v11 + 1))) / ((double)v7)));
double t_27 = v1.f0;
double t_28 = v1.f2;
v13 = (t_27 + ((f_sin2(v12)) * t_28));
double t_29 = v1.f1;
double t_30 = v1.f2;
v14 = (t_29 + ((f_cos2(v12)) * t_30));
v15 = (v13 - v9);
v16 = (v14 - v10);
double t_31 = sqrt(((v15 * v15) + (v16 * v16)));
v17 = t_31;
uint8_t t_32 = (v17 >= (0.01));
if (t_32) {
int32_t t_33 = v0->len;
t_32 = (v8 < t_33);
}
if (t_32) {
int64_t t_34 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)l_17, 0)) tn_panic(1, 89288343902, t_34, l_17);
((S_actor_screen_ScreenWall *)d_17)[t_34] = ((S_actor_screen_ScreenWall){ .f0 = v9, .f1 = v10, .f2 = ((float)(f_atan2(v15, v16))), .f3 = ((float)v17) });
v8 = (v8 + 1);
}
v9 = v13;
v10 = v14;
}

}

return v8;
}
static inline int32_t f_feel_actor_screen(tn_arr * v0, int64_t v1, int64_t v2, int64_t v3, int64_t v4, uint8_t v5, double v6) {
S_actor_screen_ScreenFeel v7;
int32_t v8;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int64_t t_1 = (int64_t)0;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 89288343923, t_1, v0->len);
S_actor_screen_ScreenFeel t_2 = ((S_actor_screen_ScreenFeel *)v0->p)[t_1];
v7 = t_2;
int32_t t_3;
uint8_t t_4 = (v4 > INT64_C(0));
if (t_4) {
int64_t t_5 = v7.f6;
t_4 = (t_5 == INT64_C(0));
}
uint8_t t_6 = t_4;
switch (t_6) {
case INT64_C(1):
{
t_3 = 1;
break;
}
default: {
t_3 = 0;
break;
}
}
v8 = t_3;
if (__builtin_expect((uint32_t)v4 != v4, 0)) tn_panic(17, 89288343925, v4, 5);
v7.f6 = v4;
double t_7 = v7.f2;
v7.f2 = (t_7 + v6);
uint8_t t_8 = v5;
if (t_8) {
double t_9 = v7.f2;
t_8 = (t_9 > (0.38));
}
if (t_8) {
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(v8, 2, &t_10), 0)) tn_panic(217, 89288343928, 0, 0);
v8 = t_10;
v7.f2 = (0.0);
}
double t_11 = v7.f0;
double t_12 = tn_max_f64((0.0), (t_11 - v6));
v7.f0 = t_12;
double t_13 = v7.f1;
double t_14 = tn_max_f64((0.0), (t_13 - v6));
v7.f1 = t_14;
int64_t t_15 = v7.f5;
if ((((int64_t)t_15) == v3)) {
int64_t t_16 = v7.f3;
if ((v1 > ((int64_t)t_16))) {
int64_t t_17 = v7.f3;
int64_t t_18 = (v1 - ((int64_t)t_17));
int64_t t_19 = INT64_C(4);
int64_t t_20 = t_19 < t_18 ? t_19 : t_18;
if (__builtin_expect((int32_t)t_20 != t_20, 0)) tn_panic(17, 89288343935, t_20, 4);
int32_t t_21; if (__builtin_expect(__builtin_mul_overflow(4, ((int32_t)t_20), &t_21), 0)) tn_panic(217, 89288343935, 0, 0);
int32_t t_22; if (__builtin_expect(__builtin_add_overflow(v8, t_21, &t_22), 0)) tn_panic(217, 89288343935, 0, 0);
v8 = t_22;
v7.f0 = (0.09);
}
int64_t t_23 = v7.f4;
if ((v2 > ((int64_t)t_23))) {
v7.f1 = (0.18);
}
}
if (__builtin_expect((uint32_t)v3 != v3, 0)) tn_panic(17, 89288343940, v3, 5);
v7.f5 = v3;
if (__builtin_expect((uint32_t)v1 != v1, 0)) tn_panic(17, 89288343941, v1, 5);
v7.f3 = v1;
if (__builtin_expect((uint32_t)v2 != v2, 0)) tn_panic(17, 89288343942, v2, 5);
v7.f4 = v2;
int64_t t_24 = (int64_t)0;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)v0->len, 0)) tn_panic(1, 89288343943, t_24, v0->len);
((S_actor_screen_ScreenFeel *)v0->p)[t_24] = v7;
return v8;
}
static tn_arr * f_names_actor_touch(void) {
static const struct { int32_t len; char d[10]; } s_1 = { 9, { 32,116,104,114,111,116,116,108,101,0 } };
static const struct { int32_t len; char d[7]; } s_2 = { 6, { 32,98,114,97,107,101,0 } };
static const struct { int32_t len; char d[15]; } s_3 = { 14, { 74,117,109,112,32,104,97,110,100,98,114,97,107,101,0 } };
static const struct { int32_t len; char d[18]; } s_4 = { 17, { 73,110,116,101,114,97,99,116,32,105,110,116,101,114,97,99,116,0 } };
static const struct { int32_t len; char d[10]; } s_5 = { 9, { 70,105,114,101,32,102,105,114,101,0 } };
static const struct { int32_t len; char d[10]; } s_6 = { 9, { 74,117,109,112,32,106,117,109,112,0 } };
static const struct { int32_t len; char d[14]; } s_7 = { 13, { 67,114,111,117,99,104,32,99,114,111,117,99,104,0 } };
static const struct { int32_t len; char d[8]; } s_8 = { 7, { 65,105,109,32,97,105,109,0 } };
static const struct { int32_t len; char d[14]; } s_9 = { 13, { 82,101,108,111,97,100,32,114,101,108,111,97,100,0 } };
static const struct { int32_t len; char d[14]; } s_10 = { 13, { 83,112,114,105,110,116,32,115,112,114,105,110,116,0 } };
static const struct { int32_t len; char d[10]; } s_11 = { 9, { 87,101,97,112,111,110,49,32,49,0 } };
static const struct { int32_t len; char d[10]; } s_12 = { 9, { 87,101,97,112,111,110,50,32,50,0 } };
static const struct { int32_t len; char d[10]; } s_13 = { 9, { 87,101,97,112,111,110,51,32,51,0 } };
static const struct { int32_t len; char d[10]; } s_14 = { 9, { 87,101,97,112,111,110,52,32,52,0 } };
static const struct { int32_t len; char d[18]; } s_15 = { 17, { 73,110,116,101,114,97,99,116,32,105,110,116,101,114,97,99,116,0 } };
static const struct { int32_t len; char d[10]; } s_16 = { 9, { 72,101,97,108,32,104,101,97,108,0 } };
static const struct { int32_t len; char d[10]; } s_17 = { 9, { 70,114,97,103,32,102,114,97,103,0 } };
static const struct { int32_t len; char d[12]; } s_18 = { 11, { 83,109,111,107,101,32,115,109,111,107,101,0 } };
static const struct { int32_t len; char d[12]; } s_19 = { 11, { 70,108,97,115,104,32,102,108,97,115,104,0 } };
static const struct { int32_t len; char d[12]; } s_20 = { 11, { 86,97,117,108,116,32,118,97,117,108,116,0 } };
static const struct { int32_t len; char d[8]; } s_21 = { 7, { 66,117,121,32,98,117,121,0 } };
static const struct { int32_t len; char d[12]; } s_22 = { 11, { 80,108,97,110,116,32,112,108,97,110,116,0 } };
static const struct { int32_t len; char d[12]; } s_23 = { 11, { 77,101,108,101,101,32,109,101,108,101,101,0 } };
static const struct { int32_t len; char d[12]; } s_24 = { 11, { 66,108,111,99,107,32,98,108,111,99,107,0 } };
static const struct { int32_t len; char d[14]; } s_25 = { 13, { 76,111,99,107,79,110,32,108,111,99,107,79,110,0 } };
static const struct { int32_t len; char d[10]; } s_26 = { 9, { 68,97,115,104,32,100,97,115,104,0 } };
static const struct { int32_t len; char d[16]; } s_27 = { 15, { 71,114,97,112,112,108,101,32,103,114,97,112,112,108,101,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_28 = tn_arr_new(27, 8, 118396813344);
#else
tn_arr * t_28 = tn_arr_new(27, 4, 118396813344);
#endif
((tn_str * *)t_28->p)[0] = ((tn_str *)&s_1);
((tn_str * *)t_28->p)[1] = ((tn_str *)&s_2);
((tn_str * *)t_28->p)[2] = ((tn_str *)&s_3);
((tn_str * *)t_28->p)[3] = ((tn_str *)&s_4);
((tn_str * *)t_28->p)[4] = ((tn_str *)&s_5);
((tn_str * *)t_28->p)[5] = ((tn_str *)&s_6);
((tn_str * *)t_28->p)[6] = ((tn_str *)&s_7);
((tn_str * *)t_28->p)[7] = ((tn_str *)&s_8);
((tn_str * *)t_28->p)[8] = ((tn_str *)&s_9);
((tn_str * *)t_28->p)[9] = ((tn_str *)&s_10);
((tn_str * *)t_28->p)[10] = ((tn_str *)&s_11);
((tn_str * *)t_28->p)[11] = ((tn_str *)&s_12);
((tn_str * *)t_28->p)[12] = ((tn_str *)&s_13);
((tn_str * *)t_28->p)[13] = ((tn_str *)&s_14);
((tn_str * *)t_28->p)[14] = ((tn_str *)&s_15);
((tn_str * *)t_28->p)[15] = ((tn_str *)&s_16);
((tn_str * *)t_28->p)[16] = ((tn_str *)&s_17);
((tn_str * *)t_28->p)[17] = ((tn_str *)&s_18);
((tn_str * *)t_28->p)[18] = ((tn_str *)&s_19);
((tn_str * *)t_28->p)[19] = ((tn_str *)&s_20);
((tn_str * *)t_28->p)[20] = ((tn_str *)&s_21);
((tn_str * *)t_28->p)[21] = ((tn_str *)&s_22);
((tn_str * *)t_28->p)[22] = ((tn_str *)&s_23);
((tn_str * *)t_28->p)[23] = ((tn_str *)&s_24);
((tn_str * *)t_28->p)[24] = ((tn_str *)&s_25);
((tn_str * *)t_28->p)[25] = ((tn_str *)&s_26);
((tn_str * *)t_28->p)[26] = ((tn_str *)&s_27);
return t_28;
}
static inline S_actor_touch_TouchSpot f__spot_actor_touch(int32_t v0, float v1, float v2, float v3) {
return ((S_actor_touch_TouchSpot){ .f0 = v0, .f1 = (1.0f), .f2 = (1.0f), .f3 = v1, .f4 = v2, .f5 = v3, .f6 = (0.0f), .f7 = 0, .f8 = 0 });
}
static inline int32_t f_spots(tn_arr * v0, S_actor_touch_TouchPlayer v1) {
int32_t v2;
int32_t v3;
int32_t v4;
int32_t v5;
int32_t v6;
uint8_t v7;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
uint8_t t_1 = v1.f2;
if (t_1) {
int64_t t_2 = (int64_t)0;
S_actor_touch_TouchSpot t_3 = f__spot_actor_touch(0, (-62.0f), (-150.0f), (42.0f));
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v0->len, 0)) tn_panic(1, 118396813355, t_2, v0->len);
((S_actor_touch_TouchSpot *)v0->p)[t_2] = t_3;
int64_t t_4 = (int64_t)0;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 118396813356, t_4, v0->len);
((S_actor_touch_TouchSpot *)v0->p)[t_4].f6 = (1.0f);
int64_t t_5 = (int64_t)1;
S_actor_touch_TouchSpot t_6 = f__spot_actor_touch(1, (-150.0f), (-72.0f), (38.0f));
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v0->len, 0)) tn_panic(1, 118396813357, t_5, v0->len);
((S_actor_touch_TouchSpot *)v0->p)[t_5] = t_6;
int64_t t_7 = (int64_t)1;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v0->len, 0)) tn_panic(1, 118396813358, t_7, v0->len);
((S_actor_touch_TouchSpot *)v0->p)[t_7].f6 = (-1.0f);
int64_t t_8 = (int64_t)2;
S_actor_touch_TouchSpot t_9 = f__spot_actor_touch(2, (-238.0f), (-52.0f), (30.0f));
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v0->len, 0)) tn_panic(1, 118396813359, t_8, v0->len);
((S_actor_touch_TouchSpot *)v0->p)[t_8] = t_9;
uint8_t t_10 = v1.f3;
if (t_10) {
return 3;
}
int64_t t_11 = (int64_t)3;
S_actor_touch_TouchSpot t_12 = f__spot_actor_touch(3, (-160.0f), (-190.0f), (26.0f));
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v0->len, 0)) tn_panic(1, 118396813361, t_11, v0->len);
((S_actor_touch_TouchSpot *)v0->p)[t_11] = t_12;
return 4;
}
uint8_t t_13 = v1.f3;
if (t_13) {
return 0;
}
int64_t t_14 = (int64_t)0;
S_actor_touch_TouchSpot t_15 = f__spot_actor_touch(4, (-150.0f), (-95.0f), (42.0f));
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v0->len, 0)) tn_panic(1, 118396813365, t_14, v0->len);
((S_actor_touch_TouchSpot *)v0->p)[t_14] = t_15;
int64_t t_16 = (int64_t)0;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v0->len, 0)) tn_panic(1, 118396813366, t_16, v0->len);
((S_actor_touch_TouchSpot *)v0->p)[t_16].f8 = 1;
int64_t t_17 = (int64_t)1;
S_actor_touch_TouchSpot t_18 = f__spot_actor_touch(5, (-52.0f), (-58.0f), (30.0f));
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)v0->len, 0)) tn_panic(1, 118396813367, t_17, v0->len);
((S_actor_touch_TouchSpot *)v0->p)[t_17] = t_18;
int64_t t_19 = (int64_t)2;
S_actor_touch_TouchSpot t_20 = f__spot_actor_touch(6, (-50.0f), (-126.0f), (26.0f));
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v0->len, 0)) tn_panic(1, 118396813368, t_19, v0->len);
((S_actor_touch_TouchSpot *)v0->p)[t_19] = t_20;
int64_t t_21 = (int64_t)2;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)v0->len, 0)) tn_panic(1, 118396813369, t_21, v0->len);
((S_actor_touch_TouchSpot *)v0->p)[t_21].f7 = 1;
int64_t t_22 = (int64_t)3;
S_actor_touch_TouchSpot t_23 = f__spot_actor_touch(7, (-112.0f), (-178.0f), (28.0f));
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)v0->len, 0)) tn_panic(1, 118396813370, t_22, v0->len);
((S_actor_touch_TouchSpot *)v0->p)[t_22] = t_23;
int64_t t_24 = (int64_t)3;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)v0->len, 0)) tn_panic(1, 118396813371, t_24, v0->len);
((S_actor_touch_TouchSpot *)v0->p)[t_24].f7 = 1;
int64_t t_25 = (int64_t)4;
S_actor_touch_TouchSpot t_26 = f__spot_actor_touch(8, (-226.0f), (-46.0f), (26.0f));
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)v0->len, 0)) tn_panic(1, 118396813372, t_25, v0->len);
((S_actor_touch_TouchSpot *)v0->p)[t_25] = t_26;
int64_t t_27 = (int64_t)5;
S_actor_touch_TouchSpot t_28 = f__spot_actor_touch(9, (52.0f), (-214.0f), (26.0f));
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)v0->len, 0)) tn_panic(1, 118396813373, t_27, v0->len);
((S_actor_touch_TouchSpot *)v0->p)[t_27] = t_28;
int64_t t_29 = (int64_t)5;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)v0->len, 0)) tn_panic(1, 118396813374, t_29, v0->len);
((S_actor_touch_TouchSpot *)v0->p)[t_29].f1 = (0.0f);
int64_t t_30 = (int64_t)5;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)v0->len, 0)) tn_panic(1, 118396813375, t_30, v0->len);
((S_actor_touch_TouchSpot *)v0->p)[t_30].f7 = 1;
v2 = 6;
int32_t t_31 = v1.f0;
int32_t t_32 = 4 < t_31 ? 4 : t_31;
v3 = t_32;
if ((v3 > 1)) {
int32_t t_33 = v3;
int64_t l_34 = v0->len; void *d_34 = (void *)v0->p;
if (tn_counts_in(v2, INT64_C(1), 0, t_33)) {
for (v4 = 0; v4 < t_33; v4++) { 
int64_t t_35 = (int64_t)v2;
S_actor_touch_TouchSpot t_36 = f__spot_actor_touch((10 + v4), ((((float)v4) - (((float)(v3 - 1)) / (2.0f))) * (52.0f)), (34.0f), (22.0f));
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)l_34, 0)) tn_panic(1, 118396813380, t_35, l_34);
((S_actor_touch_TouchSpot *)d_34)[t_35] = t_36;
int64_t t_37 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)l_34, 0)) tn_panic(1, 118396813381, t_37, l_34);
((S_actor_touch_TouchSpot *)d_34)[t_37].f1 = (0.5f);
int64_t t_38 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)l_34, 0)) tn_panic(1, 118396813382, t_38, l_34);
((S_actor_touch_TouchSpot *)d_34)[t_38].f2 = (0.0f);
v2 = (v2 + 1);
}
} else {
for (v4 = 0; v4 < t_33; v4++) { 
int64_t t_39 = (int64_t)v2;
S_actor_touch_TouchSpot t_40 = f__spot_actor_touch((10 + v4), ((((float)v4) - (((float)(v3 - 1)) / (2.0f))) * (52.0f)), (34.0f), (22.0f));
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)l_34, 0)) tn_panic(1, 118396813380, t_39, l_34);
((S_actor_touch_TouchSpot *)d_34)[t_39] = t_40;
int64_t t_41 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)l_34, 0)) tn_panic(1, 118396813381, t_41, l_34);
((S_actor_touch_TouchSpot *)d_34)[t_41].f1 = (0.5f);
int64_t t_42 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)l_34, 0)) tn_panic(1, 118396813382, t_42, l_34);
((S_actor_touch_TouchSpot *)d_34)[t_42].f2 = (0.0f);
int32_t t_43; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_43), 0)) tn_panic(217, 118396813383, 0, 0);
v2 = t_43;
}

}

}
v5 = 0;
int64_t l_44 = v0->len; void *d_44 = (void *)v0->p;
if (tn_counts_in(v2, INT64_C(1), 0, 13) && tn_counts_in(v5, INT64_C(1), 0, 13)) {
for (v6 = 0; v6 < 13; v6++) { 
uint8_t t_45;
uint8_t t_46 = (v6 < 6);
switch (t_46) {
case INT64_C(1):
{
uint8_t t_47 = v1.f4;
t_45 = t_47;
break;
}
default: {
uint8_t t_48;
uint8_t t_49 = (v6 < 8);
switch (t_49) {
case INT64_C(1):
{
uint8_t t_50 = v1.f4;
uint8_t t_51 = t_50;
if (t_51) {
uint8_t t_52 = v1.f5;
t_51 = t_52;
}
t_48 = t_51;
break;
}
default: {
uint8_t t_53;
uint8_t t_54 = (v6 < 11);
switch (t_54) {
case INT64_C(1):
{
uint8_t t_55 = v1.f6;
t_53 = t_55;
break;
}
default: {
uint8_t t_56 = v1.f7;
t_53 = t_56;
break;
}
}
t_48 = t_53;
break;
}
}
t_45 = t_48;
break;
}
}
v7 = t_45;
if (v7) {
int64_t t_57 = (int64_t)v2;
float t_58 = v1.f1;
float t_59;
uint8_t t_60 = ((v5 % 2) == 0);
switch (t_60) {
case INT64_C(1):
{
t_59 = (34.0f);
break;
}
default: {
t_59 = (86.0f);
break;
}
}
S_actor_touch_TouchSpot t_61 = f__spot_actor_touch((14 + v6), (((- t_58) - (34.0f)) - ((52.0f) * ((float)(v5 / 2)))), t_59, (23.0f));
if (__builtin_expect((uint64_t)t_57 >= (uint64_t)l_44, 0)) tn_panic(1, 118396813391, t_57, l_44);
((S_actor_touch_TouchSpot *)d_44)[t_57] = t_61;
int64_t t_62 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_62 >= (uint64_t)l_44, 0)) tn_panic(1, 118396813392, t_62, l_44);
((S_actor_touch_TouchSpot *)d_44)[t_62].f2 = (0.0f);
v2 = (v2 + 1);
v5 = (v5 + 1);
}
}
} else {
for (v6 = 0; v6 < 13; v6++) { 
uint8_t t_63;
uint8_t t_64 = (v6 < 6);
switch (t_64) {
case INT64_C(1):
{
uint8_t t_65 = v1.f4;
t_63 = t_65;
break;
}
default: {
uint8_t t_66;
uint8_t t_67 = (v6 < 8);
switch (t_67) {
case INT64_C(1):
{
uint8_t t_68 = v1.f4;
uint8_t t_69 = t_68;
if (t_69) {
uint8_t t_70 = v1.f5;
t_69 = t_70;
}
t_66 = t_69;
break;
}
default: {
uint8_t t_71;
uint8_t t_72 = (v6 < 11);
switch (t_72) {
case INT64_C(1):
{
uint8_t t_73 = v1.f6;
t_71 = t_73;
break;
}
default: {
uint8_t t_74 = v1.f7;
t_71 = t_74;
break;
}
}
t_66 = t_71;
break;
}
}
t_63 = t_66;
break;
}
}
v7 = t_63;
if (v7) {
int64_t t_75 = (int64_t)v2;
float t_76 = v1.f1;
float t_77;
uint8_t t_78 = ((v5 % 2) == 0);
switch (t_78) {
case INT64_C(1):
{
t_77 = (34.0f);
break;
}
default: {
t_77 = (86.0f);
break;
}
}
S_actor_touch_TouchSpot t_79 = f__spot_actor_touch((14 + v6), (((- t_76) - (34.0f)) - ((52.0f) * ((float)(v5 / 2)))), t_77, (23.0f));
if (__builtin_expect((uint64_t)t_75 >= (uint64_t)l_44, 0)) tn_panic(1, 118396813391, t_75, l_44);
((S_actor_touch_TouchSpot *)d_44)[t_75] = t_79;
int64_t t_80 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_80 >= (uint64_t)l_44, 0)) tn_panic(1, 118396813392, t_80, l_44);
((S_actor_touch_TouchSpot *)d_44)[t_80].f2 = (0.0f);
int32_t t_81; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_81), 0)) tn_panic(217, 118396813393, 0, 0);
v2 = t_81;
int32_t t_82; if (__builtin_expect(__builtin_add_overflow(v5, 1, &t_82), 0)) tn_panic(217, 118396813394, 0, 0);
v5 = t_82;
}
}

}

return v2;
}
static inline void f_times_battle_report(tn_arr * v0, tn_arr * v1) {
int32_t t_1 = v0->len;
if ((t_1 == 0)) {
return;
}
tn_sort(v0, 9);
int64_t t_2 = (int64_t)0;
int32_t t_3 = v0->len;
int64_t t_4 = (int64_t)(t_3 / 2);
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 116668760072, t_4, v0->len);
double t_5 = ((double *)v0->p)[t_4];
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v1->len, 0)) tn_panic(1, 116668760072, t_2, v1->len);
((double *)v1->p)[t_2] = t_5;
int64_t t_6 = (int64_t)1;
int32_t t_7 = v0->len;
int32_t t_8 = v0->len;
int64_t t_9 = (((int64_t)((int64_t)t_8)) * INT64_C(99));
int64_t t_10 = INT64_C(100);
int64_t t_11 = ((int64_t)(((int64_t)t_7) - INT64_C(1)));
int64_t t_12 = (t_9 / t_10);
int64_t t_13 = t_12 < t_11 ? t_12 : t_11;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v0->len, 0)) tn_panic(1, 116668760073, t_13, v0->len);
double t_14 = ((double *)v0->p)[t_13];
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v1->len, 0)) tn_panic(1, 116668760073, t_6, v1->len);
((double *)v1->p)[t_6] = t_14;
int64_t t_15 = (int64_t)2;
int32_t t_16 = v0->len;
int64_t t_17 = ((int64_t)t_16 - (int64_t)1);
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)v0->len, 0)) tn_panic(1, 116668760074, t_17, v0->len);
double t_18 = ((double *)v0->p)[t_17];
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v1->len, 0)) tn_panic(1, 116668760074, t_15, v1->len);
((double *)v1->p)[t_15] = t_18;
}
static tn_str * f_line_battle_report(tn_arr * v0, tn_arr * v1) {
tn_str * v2;
tn_str * v3;
tn_str * v4;
tn_str * v5;
tn_str * v6;
tn_str * v7;
static const struct { int32_t len; char d[9]; } s_1 = { 8, { 109,97,116,99,104,101,115,32,0 } };
int64_t t_2 = (int64_t)0;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v0->len, 0)) tn_panic(1, 116668760079, t_2, v0->len);
int64_t t_3 = ((int64_t *)v0->p)[t_2];
_Alignas(8) char b_4[72];
tn_str * t_5 = tn_str_int_at(b_4, t_3);
static const struct { int32_t len; char d[12]; } s_6 = { 11, { 44,32,102,105,110,105,115,104,101,100,32,0 } };
int64_t t_7 = (int64_t)1;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v0->len, 0)) tn_panic(1, 116668760079, t_7, v0->len);
int64_t t_8 = ((int64_t *)v0->p)[t_7];
_Alignas(8) char b_9[72];
tn_str * t_10 = tn_str_int_at(b_9, t_8);
static const struct { int32_t len; char d[18]; } s_11 = { 17, { 44,32,114,101,115,117,108,116,115,32,97,103,114,101,101,100,32,0 } };
int64_t t_12 = (int64_t)2;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v0->len, 0)) tn_panic(1, 116668760079, t_12, v0->len);
int64_t t_13 = ((int64_t *)v0->p)[t_12];
_Alignas(8) char b_14[72];
tn_str * t_15 = tn_str_int_at(b_14, t_13);
static const struct { int32_t len; char d[11]; } s_16 = { 10, { 44,32,97,98,111,114,116,101,100,32,0 } };
int64_t t_17 = (int64_t)3;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)v0->len, 0)) tn_panic(1, 116668760079, t_17, v0->len);
int64_t t_18 = ((int64_t *)v0->p)[t_17];
_Alignas(8) char b_19[72];
tn_str * t_20 = tn_str_int_at(b_19, t_18);
static const struct { int32_t len; char d[11]; } s_21 = { 10, { 44,32,100,101,115,121,110,99,115,32,0 } };
int64_t t_22 = (int64_t)4;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)v0->len, 0)) tn_panic(1, 116668760079, t_22, v0->len);
int64_t t_23 = ((int64_t *)v0->p)[t_22];
_Alignas(8) char b_24[72];
tn_str * t_25 = tn_str_int_at(b_24, t_23);
static const struct { int32_t len; char d[10]; } s_26 = { 9, { 44,32,98,114,111,107,101,110,32,0 } };
int64_t t_27 = (int64_t)5;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)v0->len, 0)) tn_panic(1, 116668760079, t_27, v0->len);
int64_t t_28 = ((int64_t *)v0->p)[t_27];
_Alignas(8) char b_29[72];
tn_str * t_30 = tn_str_int_at(b_29, t_28);
tn_str * t_31 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_1), t_5, ((tn_str *)&s_6), t_10, ((tn_str *)&s_11), t_15, ((tn_str *)&s_16), t_20, ((tn_str *)&s_21), t_25, ((tn_str *)&s_26), t_30 }, 12);
v2 = t_31;
static const struct { int32_t len; char d[11]; } s_32 = { 10, { 114,111,108,108,98,97,99,107,115,32,0 } };
int64_t t_33 = (int64_t)6;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)v0->len, 0)) tn_panic(1, 116668760080, t_33, v0->len);
int64_t t_34 = ((int64_t *)v0->p)[t_33];
_Alignas(8) char b_35[72];
tn_str * t_36 = tn_str_int_at(b_35, t_34);
static const struct { int32_t len; char d[7]; } s_37 = { 6, { 32,40,109,97,120,32,0 } };
int64_t t_38 = (int64_t)7;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)v0->len, 0)) tn_panic(1, 116668760080, t_38, v0->len);
int64_t t_39 = ((int64_t *)v0->p)[t_38];
_Alignas(8) char b_40[72];
tn_str * t_41 = tn_str_int_at(b_40, t_39);
static const struct { int32_t len; char d[22]; } s_42 = { 21, { 32,116,105,99,107,115,41,44,32,114,101,115,105,109,117,108,97,116,101,100,32,0 } };
int64_t t_43 = (int64_t)8;
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)v0->len, 0)) tn_panic(1, 116668760080, t_43, v0->len);
int64_t t_44 = ((int64_t *)v0->p)[t_43];
_Alignas(8) char b_45[72];
tn_str * t_46 = tn_str_int_at(b_45, t_44);
static const struct { int32_t len; char d[10]; } s_47 = { 9, { 44,32,115,116,97,108,108,115,32,0 } };
int64_t t_48 = (int64_t)9;
if (__builtin_expect((uint64_t)t_48 >= (uint64_t)v0->len, 0)) tn_panic(1, 116668760080, t_48, v0->len);
int64_t t_49 = ((int64_t *)v0->p)[t_48];
_Alignas(8) char b_50[72];
tn_str * t_51 = tn_str_int_at(b_50, t_49);
static const struct { int32_t len; char d[13]; } s_52 = { 12, { 44,32,97,104,101,97,100,32,97,118,103,32,0 } };
int64_t t_53 = (int64_t)0;
if (__builtin_expect((uint64_t)t_53 >= (uint64_t)v1->len, 0)) tn_panic(1, 116668760080, t_53, v1->len);
double t_54 = ((double *)v1->p)[t_53];
tn_str * t_55 = f_fixed_places(t_54, 1);
static const struct { int32_t len; char d[6]; } s_56 = { 5, { 32,109,97,120,32,0 } };
int64_t t_57 = (int64_t)10;
if (__builtin_expect((uint64_t)t_57 >= (uint64_t)v0->len, 0)) tn_panic(1, 116668760080, t_57, v0->len);
int64_t t_58 = ((int64_t *)v0->p)[t_57];
_Alignas(8) char b_59[72];
tn_str * t_60 = tn_str_int_at(b_59, t_58);
static const struct { int32_t len; char d[7]; } s_61 = { 6, { 32,116,105,99,107,115,0 } };
tn_str * t_62 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_32), t_36, ((tn_str *)&s_37), t_41, ((tn_str *)&s_42), t_46, ((tn_str *)&s_47), t_51, ((tn_str *)&s_52), t_55, ((tn_str *)&s_56), t_60, ((tn_str *)&s_61) }, 13);
v3 = t_62;
static const struct { int32_t len; char d[19]; } s_63 = { 18, { 115,101,114,118,101,114,32,117,112,100,97,116,101,32,112,53,48,32,0 } };
int64_t t_64 = (int64_t)1;
if (__builtin_expect((uint64_t)t_64 >= (uint64_t)v1->len, 0)) tn_panic(1, 116668760081, t_64, v1->len);
double t_65 = ((double *)v1->p)[t_64];
tn_str * t_66 = f_fixed_places(t_65, 3);
static const struct { int32_t len; char d[9]; } s_67 = { 8, { 32,109,115,32,112,57,57,32,0 } };
int64_t t_68 = (int64_t)2;
if (__builtin_expect((uint64_t)t_68 >= (uint64_t)v1->len, 0)) tn_panic(1, 116668760081, t_68, v1->len);
double t_69 = ((double *)v1->p)[t_68];
tn_str * t_70 = f_fixed_places(t_69, 3);
static const struct { int32_t len; char d[9]; } s_71 = { 8, { 32,109,115,32,109,97,120,32,0 } };
int64_t t_72 = (int64_t)3;
if (__builtin_expect((uint64_t)t_72 >= (uint64_t)v1->len, 0)) tn_panic(1, 116668760081, t_72, v1->len);
double t_73 = ((double *)v1->p)[t_72];
tn_str * t_74 = f_fixed_places(t_73, 3);
static const struct { int32_t len; char d[10]; } s_75 = { 9, { 32,109,115,44,32,99,112,117,32,0 } };
int64_t t_76 = (int64_t)4;
if (__builtin_expect((uint64_t)t_76 >= (uint64_t)v1->len, 0)) tn_panic(1, 116668760081, t_76, v1->len);
double t_77 = ((double *)v1->p)[t_76];
tn_str * t_78 = f_fixed_places((t_77 * (100.0)), 2);
static const struct { int32_t len; char d[2]; } s_79 = { 1, { 37,0 } };
tn_str * t_80 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_63), t_66, ((tn_str *)&s_67), t_70, ((tn_str *)&s_71), t_74, ((tn_str *)&s_75), t_78, ((tn_str *)&s_79) }, 9);
v4 = t_80;
static const struct { int32_t len; char d[15]; } s_81 = { 14, { 112,101,114,32,112,108,97,121,101,114,32,117,112,32,0 } };
int64_t t_82 = (int64_t)5;
if (__builtin_expect((uint64_t)t_82 >= (uint64_t)v1->len, 0)) tn_panic(1, 116668760082, t_82, v1->len);
double t_83 = ((double *)v1->p)[t_82];
tn_str * t_84 = f_fixed_places(t_83, 0);
static const struct { int32_t len; char d[11]; } s_85 = { 10, { 32,66,47,115,32,100,111,119,110,32,0 } };
int64_t t_86 = (int64_t)6;
if (__builtin_expect((uint64_t)t_86 >= (uint64_t)v1->len, 0)) tn_panic(1, 116668760082, t_86, v1->len);
double t_87 = ((double *)v1->p)[t_86];
tn_str * t_88 = f_fixed_places(t_87, 0);
static const struct { int32_t len; char d[5]; } s_89 = { 4, { 32,66,47,115,0 } };
tn_str * t_90 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_81), t_84, ((tn_str *)&s_85), t_88, ((tn_str *)&s_89) }, 5);
v5 = t_90;
static const struct { int32_t len; char d[12]; } s_91 = { 11, { 104,97,110,100,115,104,97,107,101,115,32,0 } };
int64_t t_92 = (int64_t)11;
if (__builtin_expect((uint64_t)t_92 >= (uint64_t)v0->len, 0)) tn_panic(1, 116668760083, t_92, v0->len);
int64_t t_93 = ((int64_t *)v0->p)[t_92];
_Alignas(8) char b_94[72];
tn_str * t_95 = tn_str_int_at(b_94, t_93);
static const struct { int32_t len; char d[14]; } s_96 = { 13, { 44,32,109,105,103,114,97,116,105,111,110,115,32,0 } };
int64_t t_97 = (int64_t)12;
if (__builtin_expect((uint64_t)t_97 >= (uint64_t)v0->len, 0)) tn_panic(1, 116668760083, t_97, v0->len);
int64_t t_98 = ((int64_t *)v0->p)[t_97];
_Alignas(8) char b_99[72];
tn_str * t_100 = tn_str_int_at(b_99, t_98);
static const struct { int32_t len; char d[14]; } s_101 = { 13, { 44,32,114,101,99,111,110,110,101,99,116,115,32,0 } };
int64_t t_102 = (int64_t)13;
if (__builtin_expect((uint64_t)t_102 >= (uint64_t)v0->len, 0)) tn_panic(1, 116668760083, t_102, v0->len);
int64_t t_103 = ((int64_t *)v0->p)[t_102];
_Alignas(8) char b_104[72];
tn_str * t_105 = tn_str_int_at(b_104, t_103);
tn_str * t_106 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_91), t_95, ((tn_str *)&s_96), t_100, ((tn_str *)&s_101), t_105 }, 6);
v6 = t_106;
static const struct { int32_t len; char d[18]; } s_107 = { 17, { 104,101,114,111,32,99,111,114,114,101,99,116,105,111,110,115,32,0 } };
int64_t t_108 = (int64_t)14;
if (__builtin_expect((uint64_t)t_108 >= (uint64_t)v0->len, 0)) tn_panic(1, 116668760084, t_108, v0->len);
int64_t t_109 = ((int64_t *)v0->p)[t_108];
_Alignas(8) char b_110[72];
tn_str * t_111 = tn_str_int_at(b_110, t_109);
static const struct { int32_t len; char d[7]; } s_112 = { 6, { 32,40,109,97,120,32,0 } };
int64_t t_113 = (int64_t)7;
if (__builtin_expect((uint64_t)t_113 >= (uint64_t)v1->len, 0)) tn_panic(1, 116668760084, t_113, v1->len);
double t_114 = ((double *)v1->p)[t_113];
tn_str * t_115 = f_fixed_places(t_114, 2);
static const struct { int32_t len; char d[11]; } s_116 = { 10, { 44,32,115,110,97,112,112,101,100,32,0 } };
int64_t t_117 = (int64_t)15;
if (__builtin_expect((uint64_t)t_117 >= (uint64_t)v0->len, 0)) tn_panic(1, 116668760084, t_117, v0->len);
int64_t t_118 = ((int64_t *)v0->p)[t_117];
_Alignas(8) char b_119[72];
tn_str * t_120 = tn_str_int_at(b_119, t_118);
static const struct { int32_t len; char d[19]; } s_121 = { 18, { 41,44,32,102,114,97,109,101,32,106,117,109,112,32,114,97,119,32,0 } };
int64_t t_122 = (int64_t)8;
if (__builtin_expect((uint64_t)t_122 >= (uint64_t)v1->len, 0)) tn_panic(1, 116668760084, t_122, v1->len);
double t_123 = ((double *)v1->p)[t_122];
tn_str * t_124 = f_fixed_places(t_123, 2);
static const struct { int32_t len; char d[8]; } s_125 = { 7, { 32,100,114,97,119,110,32,0 } };
int64_t t_126 = (int64_t)9;
if (__builtin_expect((uint64_t)t_126 >= (uint64_t)v1->len, 0)) tn_panic(1, 116668760084, t_126, v1->len);
double t_127 = ((double *)v1->p)[t_126];
tn_str * t_128 = f_fixed_places(t_127, 2);
tn_str * t_129 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_107), t_111, ((tn_str *)&s_112), t_115, ((tn_str *)&s_116), t_120, ((tn_str *)&s_121), t_124, ((tn_str *)&s_125), t_128 }, 10);
v7 = t_129;
static const struct { int32_t len; char d[4]; } s_130 = { 3, { 32,124,32,0 } };
static const struct { int32_t len; char d[4]; } s_131 = { 3, { 32,124,32,0 } };
static const struct { int32_t len; char d[4]; } s_132 = { 3, { 32,124,32,0 } };
static const struct { int32_t len; char d[4]; } s_133 = { 3, { 32,124,32,0 } };
static const struct { int32_t len; char d[4]; } s_134 = { 3, { 32,124,32,0 } };
static const struct { int32_t len; char d[4]; } s_135 = { 3, { 32,124,32,0 } };
int64_t t_136 = (int64_t)10;
if (__builtin_expect((uint64_t)t_136 >= (uint64_t)v1->len, 0)) tn_panic(1, 116668760085, t_136, v1->len);
double t_137 = ((double *)v1->p)[t_136];
tn_str * t_138 = f_fixed_places(t_137, 0);
static const struct { int32_t len; char d[9]; } s_139 = { 8, { 32,109,115,32,119,97,108,108,0 } };
tn_str * t_140 = tn_concat_n((tn_str *[]){ v2, ((tn_str *)&s_130), v3, ((tn_str *)&s_131), v4, ((tn_str *)&s_132), v5, ((tn_str *)&s_133), v6, ((tn_str *)&s_134), v7, ((tn_str *)&s_135), t_138, ((tn_str *)&s_139) }, 14);
return t_140;
}
static inline void f__add_city_deals(S_city_deals__List * v0, tn_str * v1, int32_t v2, int64_t v3) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v0->f0;
tn_str * t_2 = tn_keep_ks(v1, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_1->len == t_1->cap, 0)) tn_grow_in(t_1, 8, ks);
#else
if (__builtin_expect(t_1->len == t_1->cap, 0)) tn_grow_in(t_1, 4, ks);
#endif
((tn_str * *)t_1->p)[t_1->len++] = t_2;
tn_arr * t_3 = v0->f1;
int32_t t_4 = v0->f2;
int64_t t_5 = (int64_t)t_4;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_3->len, 0)) tn_panic(1, 28353495097, t_5, t_3->len);
((S_city_deals_Deal *)t_3->p)[t_5] = ((S_city_deals_Deal){ .f0 = v3, .f1 = v2, .f2 = (-1) });
int32_t t_6 = v0->f2;
int32_t t_7; if (__builtin_expect(__builtin_add_overflow(t_6, 1, &t_7), 0)) tn_panic(217, 28353495098, 0, 0);
v0->f2 = t_7;
}
static inline tn_str * f__title_city_deals(tn_str * v0) {
static const struct { int32_t len; char d[1]; } s_1 = { 0, { 0 } };
uint8_t t_2 = ((uint8_t)tn_streq(v0, ((tn_str *)&s_1)));
if (!t_2) {
int64_t t_3 = (int64_t)0;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 28353495102, t_3, v0->len);
int32_t t_4 = (uint8_t)v0->d[t_3];
t_2 = (t_4 < 97);
}
uint8_t t_5 = t_2;
if (!t_5) {
int64_t t_6 = (int64_t)0;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v0->len, 0)) tn_panic(1, 28353495102, t_6, v0->len);
int32_t t_7 = (uint8_t)v0->d[t_6];
t_5 = (t_7 > 122);
}
if (t_5) {
return v0;
}
tn_str * t_8 = tn_slice(v0, 0, (int64_t)1, 28353495103);
tn_str * t_9 = tn_case(t_8, 1);
int32_t t_10 = v0->len;
tn_str * t_11 = tn_slice(v0, 1, (int64_t)t_10, 28353495103);
tn_str * t_12 = tn_concat(t_9, t_11);
return t_12;
}
static void f__bank_city_deals(S_city_deals__List * v0, S_city_deals_DealDoor v1) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
static const struct { int32_t len; char d[11]; } s_1 = { 10, { 66,111,114,114,111,119,32,53,48,48,0 } };
tn_ks = ks; tn_ksd = 0;
f__add_city_deals(v0, ((tn_str *)&s_1), 7, INT64_C(500));
static const struct { int32_t len; char d[12]; } s_2 = { 11, { 66,111,114,114,111,119,32,50,48,48,48,0 } };
tn_ks = ks; tn_ksd = 0;
f__add_city_deals(v0, ((tn_str *)&s_2), 7, INT64_C(2000));
uint8_t t_3 = v1.f12;
if ((!t_3)) {
return;
}
static const struct { int32_t len; char d[10]; } s_4 = { 9, { 82,101,112,97,121,32,53,48,48,0 } };
tn_ks = ks; tn_ksd = 0;
f__add_city_deals(v0, ((tn_str *)&s_4), 8, INT64_C(500));
static const struct { int32_t len; char d[12]; } s_5 = { 11, { 82,101,112,97,121,32,97,108,108,32,40,0 } };
int64_t t_6 = v1.f3;
_Alignas(8) char b_7[72];
tn_str * t_8 = tn_str_int_at(b_7, (t_6 + INT64_C(1)));
static const struct { int32_t len; char d[2]; } s_9 = { 1, { 41,0 } };
tn_str * t_10 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_5), t_8, ((tn_str *)&s_9) }, 3);
int64_t t_11 = v1.f3;
tn_ks = ks; tn_ksd = 0;
f__add_city_deals(v0, t_10, 8, (t_11 + INT64_C(1)));
}
static void f__home_city_deals(S_city_deals__List * v0, S_city_deals_DealDoor v1) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
static const struct { int32_t len; char d[21]; } s_1 = { 20, { 80,117,116,32,53,48,48,32,105,110,32,116,104,101,32,115,116,97,115,104,0 } };
tn_ks = ks; tn_ksd = 0;
f__add_city_deals(v0, ((tn_str *)&s_1), 13, INT64_C(500));
uint8_t t_2 = v1.f13;
if (t_2) {
static const struct { int32_t len; char d[24]; } s_3 = { 23, { 84,97,107,101,32,53,48,48,32,102,114,111,109,32,116,104,101,32,115,116,97,115,104,0 } };
tn_ks = ks; tn_ksd = 0;
f__add_city_deals(v0, ((tn_str *)&s_3), 14, INT64_C(500));
}
uint8_t t_4 = v1.f19;
if ((!t_4)) {
return;
}
static const struct { int32_t len; char d[17]; } s_5 = { 16, { 80,117,116,32,119,101,97,112,111,110,115,32,97,119,97,121,0 } };
tn_ks = ks; tn_ksd = 0;
f__add_city_deals(v0, ((tn_str *)&s_5), 15, INT64_C(0));
static const struct { int32_t len; char d[13]; } s_6 = { 12, { 84,97,107,101,32,119,101,97,112,111,110,115,0 } };
tn_ks = ks; tn_ksd = 0;
f__add_city_deals(v0, ((tn_str *)&s_6), 16, INT64_C(0));
}
static void f__business(S_city_deals__List * v0, S_city_deals_DealDoor v1) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = v1.f9;
int32_t t_2 = v1.f10;
if ((t_1 < t_2)) {
static const struct { int32_t len; char d[7]; } s_3 = { 6, { 72,105,114,101,32,40,0 } };
int64_t t_4 = v1.f7;
_Alignas(8) char b_5[72];
tn_str * t_6 = tn_str_int_at(b_5, t_4);
static const struct { int32_t len; char d[9]; } s_7 = { 8, { 32,97,32,119,101,101,107,41,0 } };
tn_str * t_8 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_3), t_6, ((tn_str *)&s_7) }, 3);
tn_ks = ks; tn_ksd = 0;
f__add_city_deals(v0, t_8, 9, INT64_C(0));
}
int32_t t_9 = v1.f9;
if ((t_9 > 0)) {
static const struct { int32_t len; char d[9]; } s_10 = { 8, { 70,105,114,101,32,111,110,101,0 } };
tn_ks = ks; tn_ksd = 0;
f__add_city_deals(v0, ((tn_str *)&s_10), 10, INT64_C(0));
}
tn_str * t_11;
uint8_t t_12 = v1.f21;
uint8_t t_13 = t_12;
switch (t_13) {
case INT64_C(1):
{
static const struct { int32_t len; char d[20]; } s_14 = { 19, { 68,105,115,109,105,115,115,32,116,104,101,32,109,97,110,97,103,101,114,0 } };
t_11 = ((tn_str *)&s_14);
break;
}
default: {
static const struct { int32_t len; char d[17]; } s_15 = { 16, { 72,105,114,101,32,97,32,109,97,110,97,103,101,114,32,40,0 } };
int64_t t_16 = v1.f8;
_Alignas(8) char b_17[72];
tn_str * t_18 = tn_str_int_at(b_17, t_16);
static const struct { int32_t len; char d[9]; } s_19 = { 8, { 32,97,32,119,101,101,107,41,0 } };
tn_str * t_20 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_15), t_18, ((tn_str *)&s_19) }, 3);
t_11 = t_20;
break;
}
}
tn_ks = ks; tn_ksd = 0;
f__add_city_deals(v0, t_11, 11, INT64_C(0));
static const struct { int32_t len; char d[19]; } s_21 = { 18, { 67,108,111,115,101,32,116,104,101,32,98,117,115,105,110,101,115,115,0 } };
tn_ks = ks; tn_ksd = 0;
f__add_city_deals(v0, ((tn_str *)&s_21), 6, INT64_C(0));
}
static void f__wares(S_city_deals__List * v0, tn_arr * v1, tn_arr * v2, int32_t v3) {
int32_t v4;
S_city_deals_DealWare v5;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = v1->len;
int32_t t_2 = t_1;
tn_side sv0; tn_side_enter(&sv0);
char *m_3 = tn_mark();
int64_t dr_4 = tn_del_in();
{
for (v4 = 0; v4 < t_2; v4++) { tn_release(m_3); tn_del_round(dr_4);
int64_t t_5 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v1->len, 0)) tn_panic(1, 28353495131, t_5, v1->len);
S_city_deals_DealWare t_6 = ((S_city_deals_DealWare *)v1->p)[t_5];
v5 = t_6;
int32_t t_7 = v5.f1;
if ((t_7 != v3)) {
continue;
}
if ((v3 == 1)) {
int32_t t_8; if (__builtin_expect(__builtin_mul_overflow(2, v4, &t_8), 0)) tn_panic(217, 28353495133, 0, 0);
int64_t t_9 = (int64_t)t_8;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v2->len, 0)) tn_panic(1, 28353495133, t_9, v2->len);
tn_str * t_10 = ((tn_str * *)v2->p)[t_9];
static const struct { int32_t len; char d[3]; } s_11 = { 2, { 58,32,0 } };
int64_t t_12 = v5.f0;
_Alignas(8) char b_13[72];
tn_str * t_14 = tn_str_int_at(b_13, t_12);
tn_str * t_15 = tn_concat_n((tn_str *[]){ t_10, ((tn_str *)&s_11), t_14 }, 3);
int32_t t_16 = v5.f2;
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__add_city_deals(v0, t_15, 12, ((int64_t)t_16));
} else {
static const struct { int32_t len; char d[6]; } s_17 = { 5, { 79,112,101,110,32,0 } };
int32_t t_18; if (__builtin_expect(__builtin_mul_overflow(2, v4, &t_18), 0)) tn_panic(217, 28353495133, 0, 0);
int64_t t_19 = (int64_t)t_18;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v2->len, 0)) tn_panic(1, 28353495133, t_19, v2->len);
tn_str * t_20 = ((tn_str * *)v2->p)[t_19];
static const struct { int32_t len; char d[3]; } s_21 = { 2, { 32,40,0 } };
int64_t t_22 = v5.f0;
_Alignas(8) char b_23[72];
tn_str * t_24 = tn_str_int_at(b_23, t_22);
static const struct { int32_t len; char d[2]; } s_25 = { 1, { 41,0 } };
tn_str * t_26 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_17), t_20, ((tn_str *)&s_21), t_24, ((tn_str *)&s_25) }, 5);
int32_t t_27 = v5.f2;
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__add_city_deals(v0, t_26, 5, ((int64_t)t_27));
}
}
tn_release(m_3); tn_del_round(dr_4);
}
tn_side_exit(&sv0); tn_del_out(dr_4);
}
static tn_arr * f_choices(tn_str * v0, tn_str * v1, S_city_deals_DealDoor v2, tn_arr * v3, tn_arr * v4, tn_arr * v5) {
S_city_deals__List * v6;
int32_t v7;
S_city_deals_DealWare v8;
tn_str * v9;
uint8_t v10;
tn_str * v11;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_str * t_1 = f__title_city_deals(v0);
#if __SIZEOF_POINTER__ == 8
tn_arr * t_2 = tn_arr_new(1, 8, 28353495140);
#else
tn_arr * t_2 = tn_arr_new(1, 4, 28353495140);
#endif
((tn_str * *)t_2->p)[0] = t_1;
S_city_deals__List * t_3 = tn_alloc(sizeof(S_city_deals__List));
t_3->f0 = t_2;
t_3->f1 = v5;
t_3->f2 = 0;
v6 = t_3;
int32_t t_4 = v3->len;
int32_t t_5 = t_4;
tn_side sv0; tn_side_enter_f(&sv0);
char *m_6 = tn_mark();
int64_t dr_7 = tn_del_in();
{
for (v7 = 0; v7 < t_5; v7++) { tn_release(m_6); tn_del_round(dr_7); tn_side_round(&sv0);
int64_t t_8 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v3->len, 0)) tn_panic(1, 28353495142, t_8, v3->len);
S_city_deals_DealWare t_9 = ((S_city_deals_DealWare *)v3->p)[t_8];
v8 = t_9;
int32_t t_10 = v8.f1;
if ((t_10 != 0)) {
continue;
}
int32_t t_11; if (__builtin_expect(__builtin_mul_overflow(2, v7, &t_11), 0)) tn_panic(217, 28353495144, 0, 0);
int64_t t_12 = (int64_t)t_11;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v4->len, 0)) tn_panic(1, 28353495144, t_12, v4->len);
tn_str * t_13 = ((tn_str * *)v4->p)[t_12];
v9 = t_13;
int64_t t_14 = v8.f0;
v10 = (t_14 >= INT64_C(0));
tn_arr * t_15 = v6->f0;
int64_t t_16 = (int64_t)0;
tn_str * t_17;
uint8_t t_18 = v10;
switch (t_18) {
case INT64_C(1):
{
static const struct { int32_t len; char d[3]; } s_19 = { 2, { 58,32,0 } };
int32_t t_20; if (__builtin_expect(__builtin_mul_overflow(2, v7, &t_20), 0)) tn_panic(217, 28353495146, 0, 0);
int32_t t_21; if (__builtin_expect(__builtin_add_overflow(t_20, 1, &t_21), 0)) tn_panic(217, 28353495146, 0, 0);
int64_t t_22 = (int64_t)t_21;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)v4->len, 0)) tn_panic(1, 28353495146, t_22, v4->len);
tn_str * t_23 = ((tn_str * *)v4->p)[t_22];
tn_str * t_24 = tn_concat_n((tn_str *[]){ v9, ((tn_str *)&s_19), t_23 }, 3);
t_17 = t_24;
break;
}
default: {
t_17 = v9;
break;
}
}
tn_str * t_25 = tn_keep_ks(t_17, (ks ? ks : &sv0));
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)t_15->len, 0)) tn_panic(1, 28353495146, t_16, t_15->len);
{ static const int32_t D[] = { 0, 1 }; tn_drop_ks((ks ? ks : &sv0), ks ? ksd : 1, (void *)(((tn_str * *)t_15->p)[t_16]), D); }
((tn_str * *)t_15->p)[t_16] = t_25;
tn_str * t_26;
uint8_t t_27 = v10;
switch (t_27) {
case INT64_C(1):
{
static const struct { int32_t len; char d[17]; } s_28 = { 16, { 81,117,105,116,32,116,104,101,32,115,101,114,118,105,99,101,0 } };
t_26 = ((tn_str *)&s_28);
break;
}
default: {
static const struct { int32_t len; char d[7]; } s_29 = { 6, { 74,111,105,110,58,32,0 } };
tn_str * t_30 = tn_concat(((tn_str *)&s_29), v9);
t_26 = t_30;
break;
}
}
int64_t t_31;
uint8_t t_32 = v10;
switch (t_32) {
case INT64_C(1):
{
t_31 = INT64_C(2);
break;
}
default: {
t_31 = INT64_C(1);
break;
}
}
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__add_city_deals(v6, t_26, 0, t_31);
int32_t t_33 = v6->f2;
int32_t t_34; if (__builtin_expect(__builtin_sub_overflow(t_33, 1, &t_34), 0)) tn_panic(217, 28353495148, 0, 0);
int64_t t_35 = (int64_t)t_34;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)v5->len, 0)) tn_panic(1, 28353495148, t_35, v5->len);
int32_t t_36 = v8.f2;
((S_city_deals_Deal *)v5->p)[t_35].f2 = t_36;
}
tn_release(m_6); tn_del_round(dr_7); tn_side_round(&sv0);
}
tn_side_exit(&sv0); tn_del_out(dr_7);
uint8_t t_37 = v2.f14;
if (t_37) {
static const struct { int32_t len; char d[5]; } s_38 = { 4, { 98,97,110,107,0 } };
if (((uint8_t)tn_streq(v0, ((tn_str *)&s_38)))) {
tn_arr * t_39 = v6->f0;
int64_t t_40 = (int64_t)0;
static const struct { int32_t len; char d[12]; } s_41 = { 11, { 66,97,110,107,58,32,100,101,98,116,32,0 } };
int64_t t_42 = v2.f3;
_Alignas(8) char b_43[72];
tn_str * t_44 = tn_str_int_at(b_43, t_42);
static const struct { int32_t len; char d[5]; } s_45 = { 4, { 32,111,102,32,0 } };
int64_t t_46 = v2.f4;
_Alignas(8) char b_47[72];
tn_str * t_48 = tn_str_int_at(b_47, t_46);
tn_str * t_49 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_41), t_44, ((tn_str *)&s_45), t_48 }, 4);
tn_str * t_50 = tn_keep_ks(t_49, ks);
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)t_39->len, 0)) tn_panic(1, 28353495152, t_40, t_39->len);
((tn_str * *)t_39->p)[t_40] = t_50;
tn_ks = ks; tn_ksd = 0;
f__bank_city_deals(v6, v2);
}
tn_ks = ks; tn_ksd = 0;
f__wares(v6, v3, v4, 1);
tn_arr * t_51 = v6->f0;
return t_51;
}
uint8_t t_52 = v2.f15;
if ((!t_52)) {
uint8_t t_53 = v2.f16;
if ((!t_53)) {
tn_arr * t_54 = v6->f0;
int64_t t_55 = (int64_t)0;
if (__builtin_expect((uint64_t)t_55 >= (uint64_t)t_54->len, 0)) tn_panic(1, 28353495160, t_55, t_54->len);
tn_str * t_56 = ((tn_str * *)t_54->p)[t_55];
static const struct { int32_t len; char d[8]; } s_57 = { 7, { 58,32,116,97,107,101,110,0 } };
tn_str * t_58 = tn_concat(t_56, ((tn_str *)&s_57));
tn_str * t_59 = tn_keep_ks(t_58, ks);
((tn_str * *)t_54->p)[t_55] = t_59;
tn_arr * t_60 = v6->f0;
return t_60;
}
tn_arr * t_61 = v6->f0;
int64_t t_62 = (int64_t)0;
if (__builtin_expect((uint64_t)t_62 >= (uint64_t)t_61->len, 0)) tn_panic(1, 28353495163, t_62, t_61->len);
tn_str * t_63 = ((tn_str * *)t_61->p)[t_62];
static const struct { int32_t len; char d[8]; } s_64 = { 7, { 58,32,114,101,110,116,32,0 } };
int64_t t_65 = v2.f1;
_Alignas(8) char b_66[72];
tn_str * t_67 = tn_str_int_at(b_66, t_65);
static const struct { int32_t len; char d[16]; } s_68 = { 15, { 32,97,32,119,101,101,107,44,32,112,114,105,99,101,32,0 } };
int64_t t_69 = v2.f0;
_Alignas(8) char b_70[72];
tn_str * t_71 = tn_str_int_at(b_70, t_69);
tn_str * t_72 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_64), t_67, ((tn_str *)&s_68), t_71 }, 4);
tn_str * t_73 = tn_concat(t_63, t_72);
tn_str * t_74 = tn_keep_ks(t_73, ks);
((tn_str * *)t_61->p)[t_62] = t_74;
static const struct { int32_t len; char d[7]; } s_75 = { 6, { 82,101,110,116,32,40,0 } };
int64_t t_76 = v2.f1;
_Alignas(8) char b_77[72];
tn_str * t_78 = tn_str_int_at(b_77, t_76);
static const struct { int32_t len; char d[9]; } s_79 = { 8, { 32,97,32,119,101,101,107,41,0 } };
tn_str * t_80 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_75), t_78, ((tn_str *)&s_79) }, 3);
tn_ks = ks; tn_ksd = 0;
f__add_city_deals(v6, t_80, 1, INT64_C(0));
static const struct { int32_t len; char d[6]; } s_81 = { 5, { 66,117,121,32,40,0 } };
int64_t t_82 = v2.f0;
_Alignas(8) char b_83[72];
tn_str * t_84 = tn_str_int_at(b_83, t_82);
static const struct { int32_t len; char d[2]; } s_85 = { 1, { 41,0 } };
tn_str * t_86 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_81), t_84, ((tn_str *)&s_85) }, 3);
tn_ks = ks; tn_ksd = 0;
f__add_city_deals(v6, t_86, 3, INT64_C(0));
tn_arr * t_87 = v6->f0;
return t_87;
}
uint8_t t_88 = v2.f18;
if (t_88) {
tn_arr * t_89 = v6->f0;
int64_t t_90 = (int64_t)0;
static const struct { int32_t len; char d[7]; } s_91 = { 6, { 72,111,109,101,58,32,0 } };
int64_t t_92 = v2.f5;
_Alignas(8) char b_93[72];
tn_str * t_94 = tn_str_int_at(b_93, t_92);
static const struct { int32_t len; char d[14]; } s_95 = { 13, { 32,105,110,32,116,104,101,32,115,116,97,115,104,0 } };
tn_str * t_96 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_91), t_94, ((tn_str *)&s_95) }, 3);
tn_str * t_97 = tn_keep_ks(t_96, ks);
if (__builtin_expect((uint64_t)t_90 >= (uint64_t)t_89->len, 0)) tn_panic(1, 28353495169, t_90, t_89->len);
((tn_str * *)t_89->p)[t_90] = t_97;
tn_ks = ks; tn_ksd = 0;
f__home_city_deals(v6, v2);
} else {
uint8_t t_98 = v2.f20;
if ((!t_98)) {
tn_arr * t_99 = v6->f0;
int64_t t_100 = (int64_t)0;
if (__builtin_expect((uint64_t)t_100 >= (uint64_t)t_99->len, 0)) tn_panic(1, 28353495172, t_100, t_99->len);
tn_str * t_101 = ((tn_str * *)t_99->p)[t_100];
static const struct { int32_t len; char d[15]; } s_102 = { 14, { 58,32,121,111,117,114,115,44,32,101,109,112,116,121,0 } };
tn_str * t_103 = tn_concat(t_101, ((tn_str *)&s_102));
tn_str * t_104 = tn_keep_ks(t_103, ks);
((tn_str * *)t_99->p)[t_100] = t_104;
tn_ks = ks; tn_ksd = 0;
f__wares(v6, v3, v4, 2);
} else {
tn_str * t_105;
int64_t t_106 = v2.f6;
uint8_t t_107 = (t_106 < INT64_C(0));
switch (t_107) {
case INT64_C(1):
{
static const struct { int32_t len; char d[1]; } s_108 = { 0, { 0 } };
t_105 = ((tn_str *)&s_108);
break;
}
default: {
static const struct { int32_t len; char d[2]; } s_109 = { 1, { 43,0 } };
t_105 = ((tn_str *)&s_109);
break;
}
}
v11 = t_105;
tn_arr * t_110 = v6->f0;
int64_t t_111 = (int64_t)0;
static const struct { int32_t len; char d[3]; } s_112 = { 2, { 58,32,0 } };
int64_t t_113 = v2.f6;
_Alignas(8) char b_114[72];
tn_str * t_115 = tn_str_int_at(b_114, t_113);
static const struct { int32_t len; char d[19]; } s_116 = { 18, { 32,121,101,115,116,101,114,100,97,121,44,32,115,116,97,102,102,32,0 } };
int32_t t_117 = v2.f9;
_Alignas(8) char b_118[72];
tn_str * t_119 = tn_str_int_at(b_118, t_117);
static const struct { int32_t len; char d[5]; } s_120 = { 4, { 32,111,102,32,0 } };
int32_t t_121 = v2.f10;
_Alignas(8) char b_122[72];
tn_str * t_123 = tn_str_int_at(b_122, t_121);
tn_str * t_124 = tn_concat_n((tn_str *[]){ v1, ((tn_str *)&s_112), v11, t_115, ((tn_str *)&s_116), t_119, ((tn_str *)&s_120), t_123 }, 8);
tn_str * t_125 = tn_keep_ks(t_124, ks);
if (__builtin_expect((uint64_t)t_111 >= (uint64_t)t_110->len, 0)) tn_panic(1, 28353495176, t_111, t_110->len);
((tn_str * *)t_110->p)[t_111] = t_125;
uint8_t t_126 = v2.f21;
if (t_126) {
tn_arr * t_127 = v6->f0;
int64_t t_128 = (int64_t)0;
if (__builtin_expect((uint64_t)t_128 >= (uint64_t)t_127->len, 0)) tn_panic(1, 28353495177, t_128, t_127->len);
tn_str * t_129 = ((tn_str * *)t_127->p)[t_128];
static const struct { int32_t len; char d[10]; } s_130 = { 9, { 44,32,109,97,110,97,103,101,114,0 } };
tn_str * t_131 = tn_concat(t_129, ((tn_str *)&s_130));
tn_str * t_132 = tn_keep_ks(t_131, ks);
((tn_str * *)t_127->p)[t_128] = t_132;
}
int32_t t_133 = v2.f11;
if ((t_133 >= 0)) {
tn_arr * t_134 = v6->f0;
int64_t t_135 = (int64_t)0;
if (__builtin_expect((uint64_t)t_135 >= (uint64_t)t_134->len, 0)) tn_panic(1, 28353495178, t_135, t_134->len);
tn_str * t_136 = ((tn_str * *)t_134->p)[t_135];
static const struct { int32_t len; char d[11]; } s_137 = { 10, { 44,32,97,116,32,119,111,114,107,32,0 } };
int32_t t_138 = v2.f11;
_Alignas(8) char b_139[72];
tn_str * t_140 = tn_str_int_at(b_139, t_138);
static const struct { int32_t len; char d[2]; } s_141 = { 1, { 37,0 } };
tn_str * t_142 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_137), t_140, ((tn_str *)&s_141) }, 3);
tn_str * t_143 = tn_concat(t_136, t_142);
tn_str * t_144 = tn_keep_ks(t_143, ks);
((tn_str * *)t_134->p)[t_135] = t_144;
}
tn_ks = ks; tn_ksd = 0;
f__business(v6, v2);
}
}
uint8_t t_145 = v2.f17;
if (t_145) {
static const struct { int32_t len; char d[16]; } s_146 = { 15, { 66,117,121,32,116,104,101,32,112,108,97,99,101,32,40,0 } };
int64_t t_147 = v2.f0;
_Alignas(8) char b_148[72];
tn_str * t_149 = tn_str_int_at(b_148, t_147);
static const struct { int32_t len; char d[2]; } s_150 = { 1, { 41,0 } };
tn_str * t_151 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_146), t_149, ((tn_str *)&s_150) }, 3);
tn_ks = ks; tn_ksd = 0;
f__add_city_deals(v6, t_151, 3, INT64_C(0));
static const struct { int32_t len; char d[14]; } s_152 = { 13, { 69,110,100,32,116,104,101,32,108,101,97,115,101,0 } };
tn_ks = ks; tn_ksd = 0;
f__add_city_deals(v6, ((tn_str *)&s_152), 2, INT64_C(0));
} else {
static const struct { int32_t len; char d[7]; } s_153 = { 6, { 83,101,108,108,32,40,0 } };
int64_t t_154 = v2.f2;
_Alignas(8) char b_155[72];
tn_str * t_156 = tn_str_int_at(b_155, t_154);
static const struct { int32_t len; char d[2]; } s_157 = { 1, { 41,0 } };
tn_str * t_158 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_153), t_156, ((tn_str *)&s_157) }, 3);
tn_ks = ks; tn_ksd = 0;
f__add_city_deals(v6, t_158, 4, INT64_C(0));
}
tn_arr * t_159 = v6->f0;
return t_159;
}
static inline int32_t f_nearest_city_deals(tn_arr * v0, int64_t v1) {
int32_t v2;
int64_t v3;
int32_t v4;
v2 = (-1);
v3 = v1;
int32_t t_1 = v0->len;
int32_t t_2 = t_1;
int64_t l_3 = v0->len; void *d_3 = (void *)v0->p;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t_2, l_3), 1, 1.0)) {
for (v4 = 0; v4 < t_2; v4++) { 
int64_t t_4 = ((int64_t *)d_3)[(int64_t)v4];
if ((t_4 > v3)) {
continue;
}
int64_t t_5 = ((int64_t *)d_3)[(int64_t)v4];
v3 = t_5;
v2 = v4;
}
} else {
for (v4 = 0; v4 < t_2; v4++) { 
int64_t t_6 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)l_3, 0)) tn_panic(1, 28353495195, t_6, l_3);
int64_t t_7 = ((int64_t *)d_3)[t_6];
if ((t_7 > v3)) {
continue;
}
int64_t t_8 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)l_3, 0)) tn_panic(1, 28353495196, t_8, l_3);
int64_t t_9 = ((int64_t *)d_3)[t_8];
v3 = t_9;
v2 = v4;
}

}

return v2;
}
static inline double f__across_ecology_page(int64_t v0) {
return ((480.0) + (((double)v0) * (0.09)));
}
static inline double f__down_ecology_page(int64_t v0) {
return ((230.0) + (((double)v0) * (0.09)));
}
static tn_str * f__n_ecology_page(double v0) {
tn_str * t_1 = f_short_amounts(v0, 2);
return t_1;
}
static tn_str * f_page_ecology_page(tn_arr * v0, tn_arr * v1) {
tn_arr * v2;
S_ecology_page_EcologyGround v3;
double v4;
double v5;
S_ecology_page_EcologyTree v6;
static const struct { int32_t len; char d[110]; } s_1 = { 109, { 60,115,118,103,32,120,109,108,110,115,61,39,104,116,116,112,58,47,47,119,119,119,46,119,51,46,111,114,103,47,50,48,48,48,47,115,118,103,39,32,118,105,101,119,66,111,120,61,39,48,32,48,32,57,54,48,32,53,50,48,39,62,60,114,101,99,116,32,119,105,100,116,104,61,39,57,54,48,39,32,104,101,105,103,104,116,61,39,53,50,48,39,32,102,105,108,108,61,39,35,49,48,49,56,50,48,39,47,62,0 } };
static const struct { int32_t len; char d[77]; } s_2 = { 76, { 60,116,101,120,116,32,120,61,39,51,48,39,32,121,61,39,51,50,39,32,102,105,108,108,61,39,119,104,105,116,101,39,32,102,111,110,116,45,115,105,122,101,61,39,50,48,39,62,69,86,79,76,86,69,32,102,111,114,101,115,116,32,101,99,111,108,111,103,121,60,47,116,101,120,116,62,0 } };
tn_str * t_3 = tn_concat(((tn_str *)&s_1), ((tn_str *)&s_2));
#if __SIZEOF_POINTER__ == 8
tn_arr * t_4 = tn_arr_new(1, 8, 7365197841);
#else
tn_arr * t_4 = tn_arr_new(1, 4, 7365197841);
#endif
((tn_str * *)t_4->p)[0] = t_3;
v2 = t_4;
tn_arr * t_5 = v0;
tn_side sv0; tn_side_enter(&sv0);
char *m_6 = tn_mark();
int64_t dr_7 = tn_del_in();
for (int64_t it_5 = 0; it_5 < t_5->len; it_5++) { tn_release(m_6); tn_del_round(dr_7);
v3 = ((S_ecology_page_EcologyGround *)t_5->p)[it_5];
int64_t t_8 = v3.f0;
double t_9 = f__across_ecology_page(t_8);
v4 = t_9;
int64_t t_10 = v3.f1;
double t_11 = f__down_ecology_page(t_10);
v5 = t_11;
static const struct { int32_t len; char d[10]; } s_12 = { 9, { 60,114,101,99,116,32,120,61,39,0 } };
tn_str * t_13 = f__n_ecology_page(v4);
static const struct { int32_t len; char d[6]; } s_14 = { 5, { 39,32,121,61,39,0 } };
tn_str * t_15 = f__n_ecology_page(v5);
static const struct { int32_t len; char d[10]; } s_16 = { 9, { 39,32,119,105,100,116,104,61,39,0 } };
int64_t t_17 = v3.f2;
double t_18 = f__across_ecology_page(t_17);
tn_str * t_19 = f__n_ecology_page((t_18 - v4));
static const struct { int32_t len; char d[11]; } s_20 = { 10, { 39,32,104,101,105,103,104,116,61,39,0 } };
int64_t t_21 = v3.f3;
double t_22 = f__down_ecology_page(t_21);
tn_str * t_23 = f__n_ecology_page((t_22 - v5));
static const struct { int32_t len; char d[2]; } s_24 = { 1, { 39,0 } };
tn_str * t_25 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_12), t_13, ((tn_str *)&s_14), t_15, ((tn_str *)&s_16), t_19, ((tn_str *)&s_20), t_23, ((tn_str *)&s_24) }, 9);
tn_str * t_26 = tn_keep_str(t_25, &sv0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 8, &sv0);
#else
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 4, &sv0);
#endif
((tn_str * *)v2->p)[v2->len++] = t_26;
static const struct { int32_t len; char d[12]; } s_27 = { 11, { 32,102,105,108,108,61,39,114,103,98,40,0 } };
int64_t t_28 = v3.f5;
int64_t t_29 = (t_28 * INT64_C(220));
int64_t t_30 = INT64_C(1000);
_Alignas(8) char b_31[72];
tn_str * t_32 = tn_str_int_at(b_31, (t_29 / t_30));
static const struct { int32_t len; char d[2]; } s_33 = { 1, { 44,0 } };
int64_t t_34 = v3.f4;
int64_t t_35 = (t_34 * INT64_C(200));
int64_t t_36 = INT64_C(1000);
_Alignas(8) char b_37[72];
tn_str * t_38 = tn_str_int_at(b_37, (t_35 / t_36));
static const struct { int32_t len; char d[25]; } s_39 = { 24, { 44,53,53,41,39,32,115,116,114,111,107,101,61,39,35,98,48,99,48,99,48,39,47,62,0 } };
tn_str * t_40 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_27), t_32, ((tn_str *)&s_33), t_38, ((tn_str *)&s_39) }, 5);
tn_str * t_41 = tn_keep_str(t_40, &sv0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 8, &sv0);
#else
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 4, &sv0);
#endif
((tn_str * *)v2->p)[v2->len++] = t_41;
static const struct { int32_t len; char d[10]; } s_42 = { 9, { 60,116,101,120,116,32,120,61,39,0 } };
tn_str * t_43 = f__n_ecology_page((v4 + (8.0)));
static const struct { int32_t len; char d[6]; } s_44 = { 5, { 39,32,121,61,39,0 } };
tn_str * t_45 = f__n_ecology_page((v5 + (18.0)));
static const struct { int32_t len; char d[33]; } s_46 = { 32, { 39,32,102,105,108,108,61,39,119,104,105,116,101,39,32,102,111,110,116,45,115,105,122,101,61,39,49,50,39,62,70,32,0 } };
int64_t t_47 = v3.f4;
int64_t t_48 = INT64_C(10);
_Alignas(8) char b_49[72];
tn_str * t_50 = tn_str_int_at(b_49, (t_47 / t_48));
static const struct { int32_t len; char d[7]; } s_51 = { 6, { 37,32,47,32,80,32,0 } };
int64_t t_52 = v3.f5;
int64_t t_53 = INT64_C(10);
_Alignas(8) char b_54[72];
tn_str * t_55 = tn_str_int_at(b_54, (t_52 / t_53));
static const struct { int32_t len; char d[9]; } s_56 = { 8, { 37,60,47,116,101,120,116,62,0 } };
tn_str * t_57 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_42), t_43, ((tn_str *)&s_44), t_45, ((tn_str *)&s_46), t_50, ((tn_str *)&s_51), t_55, ((tn_str *)&s_56) }, 9);
tn_str * t_58 = tn_keep_str(t_57, &sv0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 8, &sv0);
#else
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 4, &sv0);
#endif
((tn_str * *)v2->p)[v2->len++] = t_58;
}
tn_release(m_6); tn_del_round(dr_7);
tn_side_exit(&sv0); tn_del_out(dr_7);
tn_arr * t_59 = v1;
tn_side sv1; tn_side_enter(&sv1);
char *m_60 = tn_mark();
int64_t dr_61 = tn_del_in();
for (int64_t it_59 = 0; it_59 < t_59->len; it_59++) { tn_release(m_60); tn_del_round(dr_61);
v6 = ((S_ecology_page_EcologyTree *)t_59->p)[it_59];
static const struct { int32_t len; char d[13]; } s_62 = { 12, { 60,99,105,114,99,108,101,32,99,120,61,39,0 } };
int64_t t_63 = v6.f0;
double t_64 = f__across_ecology_page(t_63);
tn_str * t_65 = f__n_ecology_page(t_64);
static const struct { int32_t len; char d[7]; } s_66 = { 6, { 39,32,99,121,61,39,0 } };
int64_t t_67 = v6.f1;
double t_68 = f__down_ecology_page(t_67);
tn_str * t_69 = f__n_ecology_page(t_68);
static const struct { int32_t len; char d[15]; } s_70 = { 14, { 39,32,114,61,39,53,39,32,102,105,108,108,61,39,0 } };
tn_str * t_71;
uint8_t t_72 = v6.f2;
uint8_t t_73 = t_72;
switch (t_73) {
case INT64_C(1):
{
static const struct { int32_t len; char d[8]; } s_74 = { 7, { 35,101,48,97,48,54,48,0 } };
t_71 = ((tn_str *)&s_74);
break;
}
default: {
static const struct { int32_t len; char d[8]; } s_75 = { 7, { 35,97,52,101,56,97,48,0 } };
t_71 = ((tn_str *)&s_75);
break;
}
}
static const struct { int32_t len; char d[21]; } s_76 = { 20, { 39,32,115,116,114,111,107,101,61,39,35,49,48,49,56,50,48,39,47,62,0 } };
tn_str * t_77 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_62), t_65, ((tn_str *)&s_66), t_69, ((tn_str *)&s_70), t_71, ((tn_str *)&s_76) }, 7);
tn_str * t_78 = tn_keep_str(t_77, &sv1);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 8, &sv1);
#else
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 4, &sv1);
#endif
((tn_str * *)v2->p)[v2->len++] = t_78;
}
tn_release(m_60); tn_del_round(dr_61);
tn_side_exit(&sv1); tn_del_out(dr_61);
static const struct { int32_t len; char d[130]; } s_79 = { 129, { 60,116,101,120,116,32,120,61,39,51,48,39,32,121,61,39,52,56,48,39,32,102,105,108,108,61,39,119,104,105,116,101,39,32,102,111,110,116,45,115,105,122,101,61,39,49,52,39,62,71,114,101,101,110,58,32,102,101,114,116,105,108,105,116,121,32,47,32,108,105,118,101,32,116,114,101,101,59,32,114,101,100,58,32,112,111,108,108,117,116,105,111,110,59,32,97,109,98,101,114,58,32,100,101,97,100,32,111,114,32,102,97,108,108,101,110,60,47,116,101,120,116,62,60,47,115,118,103,62,0 } };
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow(v2, 8);
#else
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow(v2, 4);
#endif
((tn_str * *)v2->p)[v2->len++] = ((tn_str *)&s_79);
static const struct { int32_t len; char d[1]; } s_80 = { 0, { 0 } };
tn_str * t_81 = tn_join(v2, ((tn_str *)&s_80));
return t_81;
}
static inline float f__long_load_plan(float v0, float v1) {
double t_1 = sqrt(((((double)v0) * ((double)v0)) + (((double)v1) * ((double)v1))));
return ((float)t_1);
}
static inline float f_reach_load_plan(float v0, float v1, float v2) {
float t_1 = tn_max_f32((8.0f), v0);
float t_2 = f__long_load_plan(v1, v2);
float t_3 = tn_max_f32(t_1, ((0.5f) * t_2));
return t_3;
}
static inline float f_far_load_plan(float v0, float v1, float v2) {
float t_1 = f__long_load_plan(v0, v1);
float t_2 = tn_max_f32((0.0f), (t_1 - v2));
return t_2;
}
static inline float f_ring_load_plan(float v0, float v1) {
float t_1 = tn_max_f32(v0, (v1 + (12.0f)));
return t_1;
}
static void f_marks_load_plan(tn_arr * v0, tn_arr * v1, S_vec2 v2, float v3, float v4, uint8_t v5, tn_arr * v6) {
float v7;
S_load_plan_LoadThing v8;
int32_t v9;
float v10;
float t_1 = f_ring_load_plan(v3, v4);
v7 = t_1;
tn_arr * t_2 = v0;
int32_t t_3 = t_2->len;
int64_t l_4 = v6->len; void *d_4 = (void *)v6->p;
int64_t l_5 = v1->len; void *d_5 = (void *)v1->p;
for (int64_t it_2 = 0; it_2 < t_3; it_2++) { 
v8 = ((S_load_plan_LoadThing *)t_2->p)[it_2];
int32_t t_6 = v8.f2;
uint8_t t_7 = (t_6 < 0);
if (!t_7) {
int32_t t_8 = v8.f2;
int32_t t_9 = v1->len;
t_7 = (t_8 >= t_9);
}
if (t_7) {
continue;
}
int32_t t_10 = v8.f2;
int64_t t_11 = (int64_t)t_10;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)l_4, 0)) tn_panic(1, 52277805093, t_11, l_4);
int32_t t_12 = ((int32_t *)d_4)[t_11];
v9 = (t_12 | 2);
uint8_t t_13 = v5;
if (!t_13) {
t_13 = (v3 <= (0.0f));
}
if (t_13) {
v9 = (v9 | 1);
}
if (v5) {
v9 = (v9 | 4);
}
if (((v9 & (1 | 4)) != (1 | 4))) {
float t_14 = v8.f0;
float t_15 = v2.f0;
float t_16 = v8.f1;
float t_17 = v2.f1;
int32_t t_18 = v8.f2;
int64_t t_19 = (int64_t)t_18;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)l_5, 0)) tn_panic(1, 52277805097, t_19, l_5);
float t_20 = ((S_load_plan_LoadKind *)d_5)[t_19].f0;
float t_21 = f_far_load_plan((t_14 - t_15), (t_16 - t_17), t_20);
v10 = t_21;
if ((v10 <= v7)) {
v9 = (v9 | 1);
}
if ((v10 <= v4)) {
v9 = (v9 | 4);
}
}
int32_t t_22 = v8.f2;
int64_t t_23 = (int64_t)t_22;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)l_4, 0)) tn_panic(1, 52277805101, t_23, l_4);
((int32_t *)d_4)[t_23] = v9;
}


}
static void f_tasks(tn_arr * v0, tn_arr * v1, float v2, uint8_t v3, uint8_t v4, tn_arr * v5) {
int32_t v6;
uint8_t v7;
int32_t t_1 = v0->len;
int32_t t_2 = t_1;
int64_t l_3 = v5->len; void *d_3 = (void *)v5->p;
int64_t l_4 = v0->len; void *d_4 = (void *)v0->p;
int64_t l_5 = v1->len; void *d_5 = (void *)v1->p;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t_2, l_3) && tn_fits(INT64_C(0), 0, t_2, l_4) && tn_fits(INT64_C(0), 0, t_2, l_5), 1, 1.0)) {
for (v6 = 0; v6 < t_2; v6++) { 
int64_t t_6 = (int64_t)v6;
((int32_t *)d_3)[t_6] = 0;
int32_t t_7 = ((int32_t *)d_4)[(int64_t)v6];
if (((t_7 & 2) == 0)) {
continue;
}
uint8_t t_8 = (v2 <= (0.0f));
if (!t_8) {
t_8 = v3;
}
uint8_t t_9 = t_8;
if (!t_9) {
int32_t t_10 = ((int32_t *)d_4)[(int64_t)v6];
t_9 = ((t_10 & 1) != 0);
}
v7 = t_9;
int64_t t_11 = (int64_t)v6;
uint8_t t_12 = ((S_load_plan_LoadKind *)d_5)[t_11].f1;
if ((!t_12)) {
int64_t t_13 = (int64_t)v6;
int32_t t_14;
uint8_t t_15 = v7;
switch (t_15) {
case INT64_C(1):
{
t_14 = 1;
break;
}
default: {
t_14 = 2;
break;
}
}
((int32_t *)d_3)[t_13] = t_14;
} else {
uint8_t t_16 = v7;
if (t_16) {
t_16 = v4;
}
if (t_16) {
int64_t t_17 = (int64_t)v6;
((int32_t *)d_3)[t_17] = 3;
}
}
}
} else {
for (v6 = 0; v6 < t_2; v6++) { 
int64_t t_18 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)l_3, 0)) tn_panic(1, 52277805113, t_18, l_3);
((int32_t *)d_3)[t_18] = 0;
int64_t t_19 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)l_4, 0)) tn_panic(1, 52277805114, t_19, l_4);
int32_t t_20 = ((int32_t *)d_4)[t_19];
if (((t_20 & 2) == 0)) {
continue;
}
uint8_t t_21 = (v2 <= (0.0f));
if (!t_21) {
t_21 = v3;
}
uint8_t t_22 = t_21;
if (!t_22) {
int64_t t_23 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)l_4, 0)) tn_panic(1, 52277805115, t_23, l_4);
int32_t t_24 = ((int32_t *)d_4)[t_23];
t_22 = ((t_24 & 1) != 0);
}
v7 = t_22;
int64_t t_25 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)l_5, 0)) tn_panic(1, 52277805116, t_25, l_5);
uint8_t t_26 = ((S_load_plan_LoadKind *)d_5)[t_25].f1;
if ((!t_26)) {
int64_t t_27 = (int64_t)v6;
int32_t t_28;
uint8_t t_29 = v7;
switch (t_29) {
case INT64_C(1):
{
t_28 = 1;
break;
}
default: {
t_28 = 2;
break;
}
}
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)l_3, 0)) tn_panic(1, 52277805116, t_27, l_3);
((int32_t *)d_3)[t_27] = t_28;
} else {
uint8_t t_30 = v7;
if (t_30) {
t_30 = v4;
}
if (t_30) {
int64_t t_31 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)l_3, 0)) tn_panic(1, 52277805116, t_31, l_3);
((int32_t *)d_3)[t_31] = 3;
}
}
}

}

}
static inline int32_t f_nearest_load_plan(tn_arr * v0, tn_arr * v1, S_vec2 v2, tn_arr * v3) {
tn_arr * v4;
S_load_plan_LoadThing v5;
int32_t v6;
int32_t v7;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
int32_t t_2 = v1->len;
tn_arr * t_3 = tn_arr_fill(t_2, &(float){ (3.4028235e38f) }, 4, 52277805122);
v4 = t_3;
tn_arr * t_4 = v0;
int32_t t_5 = t_4->len;
int64_t l_6 = v4->len; void *d_6 = (void *)v4->p;
int64_t l_7 = v1->len; void *d_7 = (void *)v1->p;
for (int64_t it_4 = 0; it_4 < t_5; it_4++) { 
v5 = ((S_load_plan_LoadThing *)t_4->p)[it_4];
int32_t t_8 = v5.f2;
uint8_t t_9 = (t_8 < 0);
if (!t_9) {
int32_t t_10 = v5.f2;
int32_t t_11 = v1->len;
t_9 = (t_10 >= t_11);
}
if (t_9) {
continue;
}
int32_t t_12 = v5.f2;
int64_t t_13 = (int64_t)t_12;
int32_t t_14 = v5.f2;
int64_t t_15 = (int64_t)t_14;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)l_6, 0)) tn_panic(1, 52277805125, t_15, l_6);
float t_16 = ((float *)d_6)[t_15];
float t_17 = v5.f0;
float t_18 = v2.f0;
float t_19 = v5.f1;
float t_20 = v2.f1;
int32_t t_21 = v5.f2;
int64_t t_22 = (int64_t)t_21;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)l_7, 0)) tn_panic(1, 52277805125, t_22, l_7);
float t_23 = ((S_load_plan_LoadKind *)d_7)[t_22].f0;
float t_24 = f_far_load_plan((t_17 - t_18), (t_19 - t_20), t_23);
float t_25 = tn_min_f32(t_16, t_24);
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)l_6, 0)) tn_panic(1, 52277805125, t_13, l_6);
((float *)d_6)[t_13] = t_25;
}


v6 = (-1);
int32_t t_26 = v3->len;
int32_t t_27 = t_26;
int64_t l_28 = v3->len; void *d_28 = (void *)v3->p;
int64_t l_29 = v4->len; void *d_29 = (void *)v4->p;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t_27, l_28), 1, 1.0)) {
for (v7 = 0; v7 < t_27; v7++) { 
uint8_t t_30 = (v6 < 0);
if (!t_30) {
int32_t t_31 = ((int32_t *)d_28)[(int64_t)v7];
int64_t t_32 = (int64_t)t_31;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)l_29, 0)) tn_panic(1, 52277805128, t_32, l_29);
float t_33 = ((float *)d_29)[t_32];
int64_t t_34 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)l_28, 0)) tn_panic(1, 52277805128, t_34, l_28);
int32_t t_35 = ((int32_t *)d_28)[t_34];
int64_t t_36 = (int64_t)t_35;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)l_29, 0)) tn_panic(1, 52277805128, t_36, l_29);
float t_37 = ((float *)d_29)[t_36];
t_30 = ((uint8_t)tn_lt_f32(t_33, t_37));
}
if (t_30) {
v6 = v7;
}
}
} else {
for (v7 = 0; v7 < t_27; v7++) { 
uint8_t t_38 = (v6 < 0);
if (!t_38) {
int64_t t_39 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)l_28, 0)) tn_panic(1, 52277805128, t_39, l_28);
int32_t t_40 = ((int32_t *)d_28)[t_39];
int64_t t_41 = (int64_t)t_40;
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)l_29, 0)) tn_panic(1, 52277805128, t_41, l_29);
float t_42 = ((float *)d_29)[t_41];
int64_t t_43 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)l_28, 0)) tn_panic(1, 52277805128, t_43, l_28);
int32_t t_44 = ((int32_t *)d_28)[t_43];
int64_t t_45 = (int64_t)t_44;
if (__builtin_expect((uint64_t)t_45 >= (uint64_t)l_29, 0)) tn_panic(1, 52277805128, t_45, l_29);
float t_46 = ((float *)d_29)[t_45];
t_38 = ((uint8_t)tn_lt_f32(t_42, t_46));
}
if (t_38) {
v6 = v7;
}
}

}

int32_t t_47 = v6;
tn_release(mark); tn_del_out(dr_1); return t_47;
}
static inline int32_t f_warmup(tn_str * v0, int32_t v1) {
int32_t v2;
int32_t t_1;
static const struct { int32_t len; char d[4]; } s_2 = { 3, { 97,108,108,0 } };
uint8_t t_3 = ((uint8_t)tn_streq(v0, ((tn_str *)&s_2)));
switch (t_3) {
case INT64_C(1):
{
t_1 = 0;
break;
}
default: {
int32_t t_4;
static const struct { int32_t len; char d[8]; } s_5 = { 7, { 118,105,115,105,98,108,101,0 } };
uint8_t t_6 = ((uint8_t)tn_streq(v0, ((tn_str *)&s_5)));
switch (t_6) {
case INT64_C(1):
{
t_4 = 1;
break;
}
default: {
int32_t t_7;
static const struct { int32_t len; char d[18]; } s_8 = { 17, { 97,102,116,101,114,45,102,105,114,115,116,45,102,114,97,109,101,0 } };
uint8_t t_9 = ((uint8_t)tn_streq(v0, ((tn_str *)&s_8)));
switch (t_9) {
case INT64_C(1):
{
t_7 = 2;
break;
}
default: {
t_7 = v1;
break;
}
}
t_4 = t_7;
break;
}
}
t_1 = t_4;
break;
}
}
v2 = t_1;
int32_t t_10;
uint8_t t_11 = (v2 == 1);
if (!t_11) {
t_11 = (v2 == 2);
}
uint8_t t_12 = t_11;
switch (t_12) {
case INT64_C(1):
{
t_10 = v2;
break;
}
default: {
t_10 = 0;
break;
}
}
return t_10;
}
static inline float f_progress_load_plan(float v0, float v1, int32_t v2, uint8_t v3) {
float v4;
float t_1;
uint8_t t_2 = (v2 <= 0);
switch (t_2) {
case INT64_C(1):
{
t_1 = (1.0f);
break;
}
default: {
t_1 = ((v0 + v1) / ((float)v2));
break;
}
}
v4 = t_1;
float t_3 = tn_min_f32((1.0f), v4);
float t_4;
uint8_t t_5 = v3;
switch (t_5) {
case INT64_C(1):
{
t_4 = (0.1f);
break;
}
default: {
t_4 = (0.0f);
break;
}
}
return (((0.9f) * t_3) + t_4);
}
static tn_arr * f_install(tn_str * v0, tn_arr * v1) {
tn_arr * v2;
int32_t v3;
int32_t v4;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_1 = tn_arr_new(0, 8, 125376135173);
#else
tn_arr * t_1 = tn_arr_new(0, 4, 125376135173);
#endif
v2 = t_1;
v3 = 0;
int32_t t_2 = v0->len;
int32_t t_3 = t_2;
{
for (v4 = 0; v4 < t_3; v4++) { 
int64_t t_4 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 125376135176, t_4, v0->len);
int32_t t_5 = (uint8_t)v0->d[t_4];
if ((t_5 != 10)) {
continue;
}
tn_str * t_6 = tn_slice(v0, v3, (int64_t)v4, 125376135177);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow(v2, 8);
#else
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow(v2, 4);
#endif
((tn_str * *)v2->p)[v2->len++] = t_6;
v3 = (v4 + 1);
}

}

int32_t t_7 = v0->len;
if ((v3 < t_7)) {
int32_t t_8 = v0->len;
tn_str * t_9 = tn_slice(v0, v3, (int64_t)t_8, 125376135180);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow(v2, 8);
#else
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow(v2, 4);
#endif
((tn_str * *)v2->p)[v2->len++] = t_9;
}
int32_t t_10 = v2->len;
if ((t_10 < 3)) {
static const struct { int32_t len; char d[1]; } s_11 = { 0, { 0 } };
static const struct { int32_t len; char d[1]; } s_12 = { 0, { 0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_13 = tn_arr_new(2, 8, 125376135181);
#else
tn_arr * t_13 = tn_arr_new(2, 4, 125376135181);
#endif
((tn_str * *)t_13->p)[0] = ((tn_str *)&s_11);
((tn_str * *)t_13->p)[1] = ((tn_str *)&s_12);
return t_13;
}
int64_t t_14 = (int64_t)0;
int64_t t_15 = (int64_t)0;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v2->len, 0)) tn_panic(1, 125376135182, t_15, v2->len);
tn_str * t_16 = ((tn_str * *)v2->p)[t_15];
uint64_t t_17 = f__hex_lobby(t_16);
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v1->len, 0)) tn_panic(1, 125376135182, t_14, v1->len);
((uint64_t *)v1->p)[t_14] = t_17;
int64_t t_18 = (int64_t)1;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v2->len, 0)) tn_panic(1, 125376135183, t_18, v2->len);
tn_str * t_19 = ((tn_str * *)v2->p)[t_18];
int64_t t_20 = (int64_t)2;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)v2->len, 0)) tn_panic(1, 125376135183, t_20, v2->len);
tn_str * t_21 = ((tn_str * *)v2->p)[t_20];
#if __SIZEOF_POINTER__ == 8
tn_arr * t_22 = tn_arr_new(2, 8, 125376135183);
#else
tn_arr * t_22 = tn_arr_new(2, 4, 125376135183);
#endif
((tn_str * *)t_22->p)[0] = t_19;
((tn_str * *)t_22->p)[1] = t_21;
return t_22;
}
static inline uint64_t f__hex_lobby(tn_str * v0) {
uint64_t v1;
int32_t v2;
int32_t v3;
int32_t v4;
v1 = UINT64_C(0);
int32_t t_1 = v0->len;
int32_t t_2 = 16 < t_1 ? 16 : t_1;
int32_t t_3 = t_2;
int64_t l_4 = v0->len; void *d_4 = (void *)v0->d;
{
for (v2 = 0; v2 < t_3; v2++) { 
int64_t t_5 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)l_4, 0)) tn_panic(1, 125376135190, t_5, l_4);
int32_t t_6 = (uint8_t)((char *)d_4)[t_5];
v3 = t_6;
int32_t t_7;
uint8_t t_8 = (v3 >= 48);
if (t_8) {
t_8 = (v3 <= 57);
}
uint8_t t_9 = t_8;
switch (t_9) {
case INT64_C(1):
{
t_7 = (v3 - 48);
break;
}
default: {
int32_t t_10;
uint8_t t_11 = (v3 >= 97);
if (t_11) {
t_11 = (v3 <= 102);
}
uint8_t t_12 = t_11;
switch (t_12) {
case INT64_C(1):
{
t_10 = ((v3 - 97) + 10);
break;
}
default: {
int32_t t_13;
uint8_t t_14 = (v3 >= 65);
if (t_14) {
t_14 = (v3 <= 70);
}
uint8_t t_15 = t_14;
switch (t_15) {
case INT64_C(1):
{
t_13 = ((v3 - 65) + 10);
break;
}
default: {
t_13 = (-1);
break;
}
}
t_10 = t_13;
break;
}
}
t_7 = t_10;
break;
}
}
v4 = t_7;
if ((v4 < 0)) {
break;
}
v1 = ((v1 * UINT64_C(16)) + ((uint64_t)((int64_t)v4)));
}

}

return v1;
}
static tn_str * f_installed(uint64_t v0, tn_str * v1, tn_str * v2) {
tn_str * v3;
uint64_t v4;
int32_t v5;
int own3 = 0;
static const struct { int32_t len; char d[1]; } s_1 = { 0, { 0 } };
v3 = ((tn_str *)&s_1);
own3 = 0;
v4 = v0;
tn_side sv0; tn_side_enter(&sv0);
char *m_2 = tn_mark();
int64_t dr_3 = tn_del_in();
for (;;) { tn_release(m_2); tn_del_round(dr_3);
static const struct { int32_t len; char d[1]; } s_4 = { 0, { 0 } };
uint8_t t_5 = ((uint8_t)tn_streq(v3, ((tn_str *)&s_4)));
if (!t_5) {
t_5 = (v4 > UINT64_C(0));
}
if (!t_5) break;
uint64_t t_6 = UINT64_C(16);
if (__builtin_expect(t_6 == 0, 0)) tn_panic(2, 125376135202, 0, 0);
uint64_t t_7 = (v4 % t_6);
if (__builtin_expect(t_7 > INT32_MAX, 0)) tn_panic(117, 125376135202, t_7, 4);
v5 = ((int32_t)t_7);
static const struct { int32_t len; char d[17]; } s_8 = { 16, { 48,49,50,51,52,53,54,55,56,57,97,98,99,100,101,102,0 } };
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(v5, 1, &t_9), 0)) tn_panic(217, 125376135203, 0, 0);
tn_str * t_10 = tn_slice(((tn_str *)&s_8), v5, (int64_t)t_9, 125376135203);
tn_str * t_11 = tn_concat(t_10, v3);
v3 = tn_set_in(v3, own3, t_11, &sv0); own3 = 1;
uint64_t t_12 = UINT64_C(16);
if (__builtin_expect(t_12 == 0, 0)) tn_panic(2, 125376135204, 0, 0);
v4 = (v4 / t_12);
}
tn_release(m_2); tn_del_round(dr_3);
tn_side_exit(&sv0); tn_del_out(dr_3);
static const struct { int32_t len; char d[2]; } s_13 = { 1, { 10,0 } };
static const struct { int32_t len; char d[2]; } s_14 = { 1, { 10,0 } };
static const struct { int32_t len; char d[2]; } s_15 = { 1, { 10,0 } };
tn_str * t_16 = tn_concat_n((tn_str *[]){ v3, ((tn_str *)&s_13), v1, ((tn_str *)&s_14), v2, ((tn_str *)&s_15) }, 6);
return t_16;
}
static inline tn_str * f_clock_lobby(int64_t v0) {
int64_t v1;
int64_t t_1 = INT64_C(60);
v1 = (v0 % t_1);
int64_t t_2 = INT64_C(60);
_Alignas(8) char b_3[72];
tn_str * t_4 = tn_str_int_at(b_3, (v0 / t_2));
static const struct { int32_t len; char d[2]; } s_5 = { 1, { 58,0 } };
tn_str * t_6;
uint8_t t_7 = (v1 >= INT64_C(0));
if (t_7) {
t_7 = (v1 < INT64_C(10));
}
uint8_t t_8 = t_7;
switch (t_8) {
case INT64_C(1):
{
static const struct { int32_t len; char d[2]; } s_9 = { 1, { 48,0 } };
t_6 = ((tn_str *)&s_9);
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_10 = { 0, { 0 } };
t_6 = ((tn_str *)&s_10);
break;
}
}
_Alignas(8) char b_11[72];
tn_str * t_12 = tn_str_int_at(b_11, v1);
tn_str * t_13 = tn_concat_n((tn_str *[]){ t_4, ((tn_str *)&s_5), t_6, t_12 }, 4);
return t_13;
}
static inline int32_t f_queue_state(int32_t v0, uint8_t v1) {
int32_t t_1;
uint8_t t_2 = (v0 == 2);
if (t_2) {
t_2 = (!v1);
}
uint8_t t_3 = t_2;
switch (t_3) {
case INT64_C(1):
{
t_1 = 0;
break;
}
default: {
t_1 = v0;
break;
}
}
return t_1;
}
static inline tn_str * f_queue_note(int32_t v0, uint8_t v1) {
uint8_t t_1 = (!v1);
if (!t_1) {
t_1 = (v0 == 0);
}
if (t_1) {
static const struct { int32_t len; char d[1]; } s_2 = { 0, { 0 } };
return ((tn_str *)&s_2);
}
tn_str * t_3;
uint8_t t_4 = (v0 == 2);
switch (t_4) {
case INT64_C(1):
{
static const struct { int32_t len; char d[12]; } s_5 = { 11, { 108,111,98,98,121,46,102,111,117,110,100,0 } };
t_3 = ((tn_str *)&s_5);
break;
}
default: {
static const struct { int32_t len; char d[16]; } s_6 = { 15, { 108,111,98,98,121,46,115,101,97,114,99,104,105,110,103,0 } };
t_3 = ((tn_str *)&s_6);
break;
}
}
return t_3;
}
static inline int32_t f_room_doors(int32_t v0, int32_t v1, int32_t v2, uint8_t v3) {
if ((!v3)) {
return 0;
}
int32_t t_1;
uint8_t t_2 = (v0 == 0);
if (t_2) {
t_2 = (v1 < v2);
}
uint8_t t_3 = t_2;
switch (t_3) {
case INT64_C(1):
{
t_1 = 3;
break;
}
default: {
t_1 = 2;
break;
}
}
return t_1;
}
static tn_arr * f_seats_lobby(S_lobby_LobbyRoom v0, uint8_t v1, tn_arr * v2, tn_arr * v3) {
tn_arr * v4;
int32_t v5;
uint8_t v6;
uint8_t v7;
int32_t v8;
S_lobby_LobbySeat v9;
uint8_t v10;
uint8_t v11;
uint8_t v12;
int32_t v13;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_1 = tn_arr_new(0, 8, 125376135260);
#else
tn_arr * t_1 = tn_arr_new(0, 4, 125376135260);
#endif
v4 = t_1;
v5 = 0;
v6 = 1;
v7 = 0;
int32_t t_2 = v2->len;
int32_t t_3 = t_2;
{
for (v8 = 0; v8 < t_3; v8++) { 
int64_t t_4 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v2->len, 0)) tn_panic(1, 125376135265, t_4, v2->len);
S_lobby_LobbySeat t_5 = ((S_lobby_LobbySeat *)v2->p)[t_4];
v9 = t_5;
int32_t t_6 = v9.f1;
v10 = (t_6 == 1);
int32_t t_7 = v9.f0;
uint8_t t_8 = (t_7 != 0);
if (t_8) {
int32_t t_9 = v9.f0;
int32_t t_10 = v0.f0;
t_8 = (t_9 == t_10);
}
v11 = t_8;
uint8_t t_11 = v10;
if (t_11) {
int32_t t_12 = v9.f0;
int32_t t_13 = v0.f1;
t_11 = (t_12 == t_13);
}
v12 = t_11;
if (v10) {
v7 = 1;
uint8_t t_14 = v9.f2;
uint8_t t_15 = (!t_14);
if (t_15) {
t_15 = (!v12);
}
if (t_15) {
v6 = 0;
}
}
if (v11) {
int32_t t_16;
uint8_t t_17 = v9.f2;
uint8_t t_18 = t_17;
switch (t_18) {
case INT64_C(1):
{
t_16 = 1;
break;
}
default: {
t_16 = 0;
break;
}
}
v5 = t_16;
}
int32_t t_19;
uint8_t t_20 = (!v1);
if (!t_20) {
t_20 = v10;
}
uint8_t t_21 = t_20;
switch (t_21) {
case INT64_C(1):
{
t_19 = (-1);
break;
}
default: {
int32_t t_22;
int32_t t_23 = v9.f1;
uint8_t t_24 = (t_23 == 0);
switch (t_24) {
case INT64_C(1):
{
t_22 = 2;
break;
}
default: {
int32_t t_25;
int32_t t_26 = v9.f1;
uint8_t t_27 = (t_26 == 2);
switch (t_27) {
case INT64_C(1):
{
t_25 = 3;
break;
}
default: {
t_25 = 0;
break;
}
}
t_22 = t_25;
break;
}
}
t_19 = t_22;
break;
}
}
v13 = t_19;
int32_t t_28; if (__builtin_expect(__builtin_mul_overflow(2, v8, &t_28), 0)) tn_panic(217, 125376135276, 0, 0);
int64_t t_29 = (int64_t)t_28;
int32_t t_30;
uint8_t t_31 = v11;
switch (t_31) {
case INT64_C(1):
{
t_30 = 1;
break;
}
default: {
t_30 = 0;
break;
}
}
int32_t t_32;
uint8_t t_33 = v12;
switch (t_33) {
case INT64_C(1):
{
t_32 = 2;
break;
}
default: {
t_32 = 0;
break;
}
}
int32_t t_34;
uint8_t t_35 = v10;
if (t_35) {
uint8_t t_36 = v9.f2;
t_35 = t_36;
}
uint8_t t_37 = t_35;
switch (t_37) {
case INT64_C(1):
{
t_34 = 4;
break;
}
default: {
t_34 = 0;
break;
}
}
int32_t t_38;
int32_t t_39 = v9.f1;
uint8_t t_40 = (t_39 == 0);
switch (t_40) {
case INT64_C(1):
{
t_38 = 8;
break;
}
default: {
t_38 = 0;
break;
}
}
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)v3->len, 0)) tn_panic(1, 125376135276, t_29, v3->len);
((int32_t *)v3->p)[t_29] = (((t_30 | t_32) | t_34) | t_38);
int32_t t_41; if (__builtin_expect(__builtin_mul_overflow(2, v8, &t_41), 0)) tn_panic(217, 125376135277, 0, 0);
int32_t t_42; if (__builtin_expect(__builtin_add_overflow(t_41, 1, &t_42), 0)) tn_panic(217, 125376135277, 0, 0);
int64_t t_43 = (int64_t)t_42;
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)v3->len, 0)) tn_panic(1, 125376135277, t_43, v3->len);
((int32_t *)v3->p)[t_43] = v13;
tn_str * t_44;
uint8_t t_45 = v10;
if (!t_45) {
int32_t t_46 = v9.f1;
uint8_t t_47 = (t_46 == 2);
if (t_47) {
uint8_t t_48 = v9.f3;
t_47 = t_48;
}
t_45 = t_47;
}
uint8_t t_49 = t_45;
switch (t_49) {
case INT64_C(1):
{
static const struct { int32_t len; char d[1]; } s_50 = { 0, { 0 } };
t_44 = ((tn_str *)&s_50);
break;
}
default: {
tn_str * t_51;
int32_t t_52 = v9.f1;
uint8_t t_53 = (t_52 == 2);
switch (t_53) {
case INT64_C(1):
{
static const struct { int32_t len; char d[15]; } s_54 = { 14, { 108,111,98,98,121,46,115,108,111,116,95,98,111,116,0 } };
t_51 = ((tn_str *)&s_54);
break;
}
default: {
tn_str * t_55;
int32_t t_56 = v9.f1;
uint8_t t_57 = (t_56 == 3);
switch (t_57) {
case INT64_C(1):
{
static const struct { int32_t len; char d[18]; } s_58 = { 17, { 108,111,98,98,121,46,115,108,111,116,95,99,108,111,115,101,100,0 } };
t_55 = ((tn_str *)&s_58);
break;
}
default: {
static const struct { int32_t len; char d[16]; } s_59 = { 15, { 108,111,98,98,121,46,115,108,111,116,95,111,112,101,110,0 } };
t_55 = ((tn_str *)&s_59);
break;
}
}
t_51 = t_55;
break;
}
}
t_44 = t_51;
break;
}
}
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow(v4, 8);
#else
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow(v4, 4);
#endif
((tn_str * *)v4->p)[v4->len++] = t_44;
tn_str * t_60;
uint8_t t_61 = (v13 < 0);
switch (t_61) {
case INT64_C(1):
{
static const struct { int32_t len; char d[1]; } s_62 = { 0, { 0 } };
t_60 = ((tn_str *)&s_62);
break;
}
default: {
tn_str * t_63;
uint8_t t_64 = (v13 == 2);
switch (t_64) {
case INT64_C(1):
{
static const struct { int32_t len; char d[15]; } s_65 = { 14, { 108,111,98,98,121,46,109,97,107,101,95,98,111,116,0 } };
t_63 = ((tn_str *)&s_65);
break;
}
default: {
tn_str * t_66;
uint8_t t_67 = (v13 == 3);
switch (t_67) {
case INT64_C(1):
{
static const struct { int32_t len; char d[18]; } s_68 = { 17, { 108,111,98,98,121,46,109,97,107,101,95,99,108,111,115,101,100,0 } };
t_66 = ((tn_str *)&s_68);
break;
}
default: {
static const struct { int32_t len; char d[16]; } s_69 = { 15, { 108,111,98,98,121,46,109,97,107,101,95,111,112,101,110,0 } };
t_66 = ((tn_str *)&s_69);
break;
}
}
t_63 = t_66;
break;
}
}
t_60 = t_63;
break;
}
}
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow(v4, 8);
#else
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow(v4, 4);
#endif
((tn_str * *)v4->p)[v4->len++] = t_60;
}

}

int32_t t_70 = v2->len;
int32_t t_71; if (__builtin_expect(__builtin_mul_overflow(2, t_70, &t_71), 0)) tn_panic(217, 125376135281, 0, 0);
int64_t t_72 = (int64_t)t_71;
int32_t t_73;
uint8_t t_74 = v1;
if (t_74) {
t_74 = v7;
}
uint8_t t_75 = t_74;
if (t_75) {
t_75 = v6;
}
uint8_t t_76 = t_75;
switch (t_76) {
case INT64_C(1):
{
t_73 = 2;
break;
}
default: {
t_73 = 0;
break;
}
}
if (__builtin_expect((uint64_t)t_72 >= (uint64_t)v3->len, 0)) tn_panic(1, 125376135281, t_72, v3->len);
((int32_t *)v3->p)[t_72] = (v5 | t_73);
return v4;
}
static inline int64_t f__roll_city_load(tn_arr * v0, int64_t v1) {
int64_t v2;
int64_t t_1 = (int64_t)0;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 23639097359, t_1, v0->len);
int64_t t_2 = ((S_city_load_CityThumb *)v0->p)[t_1].f1;
v2 = t_2;
v2 = (v2 ^ (((int64_t)((uint64_t)v2 << (13 & 63))) & INT64_C(4294967295)));
v2 = (v2 ^ (v2 >> (17 & 63)));
v2 = (v2 ^ (((int64_t)((uint64_t)v2 << (5 & 63))) & INT64_C(4294967295)));
int64_t t_3 = (int64_t)0;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 23639097363, t_3, v0->len);
((S_city_load_CityThumb *)v0->p)[t_3].f1 = v2;
if (__builtin_expect(v1 == 0, 0)) tn_panic(2, 23639097364, 0, 0);
if (__builtin_expect(v1 == -1 && v2 == INT64_MIN, 0)) tn_panic(3, 23639097364, 0, 0);
return (v2 % v1);
}
static inline int64_t f_chance_city_load(uint64_t v0, int32_t v1) {
uint64_t t_1 = (((v0 * UINT64_C(2654435761)) + (((uint64_t)((int64_t)v1)) * UINT64_C(40503))) + UINT64_C(1)) & ((uint64_t)INT64_C(4294967295));
return ((int64_t)t_1);
}
static inline uint8_t f_wander(tn_arr * v0, uint64_t v1) {
int32_t v2;
int32_t v3;
uint8_t v4;
int64_t t_1 = (int64_t)0;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 23639097371, t_1, v0->len);
uint64_t t_2 = ((S_city_load_CityThumb *)v0->p)[t_1].f0;
if ((v1 < t_2)) {
return 0;
}
int64_t t_3 = (int64_t)0;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 23639097372, t_3, v0->len);
int64_t t_4 = f__roll_city_load(v0, INT64_C(2000));
((S_city_load_CityThumb *)v0->p)[t_3].f0 = (v1 + ((uint64_t)(INT64_C(500) + t_4)));
int64_t t_5 = f__roll_city_load(v0, INT64_C(65536));
if (__builtin_expect((int32_t)t_5 != t_5, 0)) tn_panic(17, 23639097373, t_5, 4);
v2 = ((int32_t)t_5);
int32_t t_6;
int64_t t_7 = f__roll_city_load(v0, INT64_C(5));
uint8_t t_8 = (t_7 != INT64_C(0));
switch (t_8) {
case INT64_C(1):
{
t_6 = 1000;
break;
}
default: {
t_6 = 0;
break;
}
}
v3 = t_6;
int64_t t_9 = f__roll_city_load(v0, INT64_C(40));
v4 = (t_9 == INT64_C(0));
int64_t t_10 = (int64_t)0;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v0->len, 0)) tn_panic(1, 23639097376, t_10, v0->len);
int32_t t_11 = ((S_city_load_CityThumb *)v0->p)[t_10].f2;
uint8_t t_12 = (v2 == t_11);
if (t_12) {
int64_t t_13 = (int64_t)0;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v0->len, 0)) tn_panic(1, 23639097376, t_13, v0->len);
int32_t t_14 = ((S_city_load_CityThumb *)v0->p)[t_13].f3;
t_12 = (v3 == t_14);
}
uint8_t t_15 = t_12;
if (t_15) {
int64_t t_16 = (int64_t)0;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v0->len, 0)) tn_panic(1, 23639097376, t_16, v0->len);
uint8_t t_17 = ((S_city_load_CityThumb *)v0->p)[t_16].f4;
t_15 = (v4 == t_17);
}
if (t_15) {
return 0;
}
int64_t t_18 = (int64_t)0;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v0->len, 0)) tn_panic(1, 23639097377, t_18, v0->len);
((S_city_load_CityThumb *)v0->p)[t_18].f2 = v2;
int64_t t_19 = (int64_t)0;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v0->len, 0)) tn_panic(1, 23639097378, t_19, v0->len);
((S_city_load_CityThumb *)v0->p)[t_19].f3 = v3;
int64_t t_20 = (int64_t)0;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)v0->len, 0)) tn_panic(1, 23639097379, t_20, v0->len);
((S_city_load_CityThumb *)v0->p)[t_20].f4 = v4;
return 1;
}
static void f_times_city_load(tn_arr * v0, tn_arr * v1) {
double v2;
double v3;
int32_t t_1 = v0->len;
if ((t_1 == 0)) {
return;
}
tn_sort(v0, 9);
v2 = (0.0);
tn_arr * t_2 = v0;
int32_t t_3 = t_2->len;
for (int64_t it_2 = 0; it_2 < t_3; it_2++) { 
v3 = ((double *)t_2->p)[it_2];
v2 = (v2 + v3);
}


int64_t t_4 = (int64_t)0;
int32_t t_5 = v0->len;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v1->len, 0)) tn_panic(1, 23639097389, t_4, v1->len);
((double *)v1->p)[t_4] = (v2 / ((double)t_5));
int64_t t_6 = (int64_t)1;
int32_t t_7 = v0->len;
int64_t t_8 = (((int64_t)((int64_t)t_7)) * INT64_C(99));
int64_t t_9 = INT64_C(100);
int64_t t_10 = (t_8 / t_9);
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v0->len, 0)) tn_panic(1, 23639097390, t_10, v0->len);
double t_11 = ((double *)v0->p)[t_10];
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v1->len, 0)) tn_panic(1, 23639097390, t_6, v1->len);
((double *)v1->p)[t_6] = t_11;
int64_t t_12 = (int64_t)2;
int32_t t_13 = v0->len;
int64_t t_14 = ((int64_t)t_13 - (int64_t)1);
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v0->len, 0)) tn_panic(1, 23639097391, t_14, v0->len);
double t_15 = ((double *)v0->p)[t_14];
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v1->len, 0)) tn_panic(1, 23639097391, t_12, v1->len);
((double *)v1->p)[t_12] = t_15;
}
static inline double f__per(double v0, double v1) {
double t_1;
uint8_t t_2 = ((uint8_t)tn_lt_f64((0.0), v1));
switch (t_2) {
case INT64_C(1):
{
t_1 = (v0 / v1);
break;
}
default: {
t_1 = (0.0);
break;
}
}
return t_1;
}
static tn_str * f_run_city_load(tn_str * v0, tn_arr * v1, tn_arr * v2) {
double v3;
double v4;
int64_t v5;
tn_str * v6;
tn_str * v7;
tn_str * v8;
tn_str * v9;
tn_str * v10;
tn_str * v11;
tn_str * v12;
int64_t t_1 = (int64_t)0;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v1->len, 0)) tn_panic(1, 23639097401, t_1, v1->len);
int64_t t_2 = ((int64_t *)v1->p)[t_1];
v3 = ((double)t_2);
int64_t t_3 = (int64_t)5;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v1->len, 0)) tn_panic(1, 23639097402, t_3, v1->len);
int64_t t_4 = ((int64_t *)v1->p)[t_3];
int64_t t_5 = (int64_t)4;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v1->len, 0)) tn_panic(1, 23639097402, t_5, v1->len);
int64_t t_6 = ((int64_t *)v1->p)[t_5];
v4 = ((((double)t_4) / ((double)t_6)) / v3);
int64_t t_7 = (int64_t)9;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v1->len, 0)) tn_panic(1, 23639097403, t_7, v1->len);
int64_t t_8 = ((int64_t *)v1->p)[t_7];
int64_t t_9 = (int64_t)0;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v1->len, 0)) tn_panic(1, 23639097403, t_9, v1->len);
int64_t t_10 = ((int64_t *)v1->p)[t_9];
if (__builtin_expect(t_10 == 0, 0)) tn_panic(2, 23639097403, 0, 0);
if (__builtin_expect(t_10 == -1 && t_8 == INT64_MIN, 0)) tn_panic(3, 23639097403, 0, 0);
int64_t t_11 = ((int64_t)INT64_C(1));
int64_t t_12 = (t_8 / t_10);
int64_t t_13 = t_12 > t_11 ? t_12 : t_11;
v5 = t_13;
static const struct { int32_t len; char d[12]; } s_14 = { 11, { 34,112,108,97,121,101,114,115,34,58,32,0 } };
int64_t t_15 = (int64_t)0;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v1->len, 0)) tn_panic(1, 23639097404, t_15, v1->len);
int64_t t_16 = ((int64_t *)v1->p)[t_15];
_Alignas(8) char b_17[72];
tn_str * t_18 = tn_str_int_at(b_17, t_16);
static const struct { int32_t len; char d[17]; } s_19 = { 16, { 44,32,34,114,101,112,108,105,99,97,116,101,34,58,32,34,0 } };
static const struct { int32_t len; char d[14]; } s_20 = { 13, { 34,44,32,34,114,97,100,105,117,115,34,58,32,0 } };
int64_t t_21 = (int64_t)1;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)v1->len, 0)) tn_panic(1, 23639097404, t_21, v1->len);
int64_t t_22 = ((int64_t *)v1->p)[t_21];
_Alignas(8) char b_23[72];
tn_str * t_24 = tn_str_int_at(b_23, t_22);
static const struct { int32_t len; char d[11]; } s_25 = { 10, { 44,32,34,114,97,116,101,34,58,32,0 } };
int64_t t_26 = (int64_t)2;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)v1->len, 0)) tn_panic(1, 23639097404, t_26, v1->len);
int64_t t_27 = ((int64_t *)v1->p)[t_26];
_Alignas(8) char b_28[72];
tn_str * t_29 = tn_str_int_at(b_28, t_27);
static const struct { int32_t len; char d[14]; } s_30 = { 13, { 44,32,34,115,101,99,111,110,100,115,34,58,32,0 } };
int64_t t_31 = (int64_t)3;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)v1->len, 0)) tn_panic(1, 23639097404, t_31, v1->len);
int64_t t_32 = ((int64_t *)v1->p)[t_31];
_Alignas(8) char b_33[72];
tn_str * t_34 = tn_str_int_at(b_33, t_32);
static const struct { int32_t len; char d[14]; } s_35 = { 13, { 44,32,34,115,101,116,117,112,77,115,34,58,32,0 } };
int64_t t_36 = (int64_t)0;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)v2->len, 0)) tn_panic(1, 23639097404, t_36, v2->len);
double t_37 = ((double *)v2->p)[t_36];
tn_str * t_38 = f_fixed_places(t_37, 0);
tn_str * t_39 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_14), t_18, ((tn_str *)&s_19), v0, ((tn_str *)&s_20), t_24, ((tn_str *)&s_25), t_29, ((tn_str *)&s_30), t_34, ((tn_str *)&s_35), t_38 }, 12);
v6 = t_39;
static const struct { int32_t len; char d[14]; } s_40 = { 13, { 34,115,116,101,112,65,118,103,77,115,34,58,32,0 } };
int64_t t_41 = (int64_t)1;
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)v2->len, 0)) tn_panic(1, 23639097405, t_41, v2->len);
double t_42 = ((double *)v2->p)[t_41];
tn_str * t_43 = f_fixed_places(t_42, 3);
static const struct { int32_t len; char d[16]; } s_44 = { 15, { 44,32,34,115,116,101,112,80,57,57,77,115,34,58,32,0 } };
int64_t t_45 = (int64_t)2;
if (__builtin_expect((uint64_t)t_45 >= (uint64_t)v2->len, 0)) tn_panic(1, 23639097405, t_45, v2->len);
double t_46 = ((double *)v2->p)[t_45];
tn_str * t_47 = f_fixed_places(t_46, 3);
static const struct { int32_t len; char d[16]; } s_48 = { 15, { 44,32,34,115,116,101,112,77,97,120,77,115,34,58,32,0 } };
int64_t t_49 = (int64_t)3;
if (__builtin_expect((uint64_t)t_49 >= (uint64_t)v2->len, 0)) tn_panic(1, 23639097405, t_49, v2->len);
double t_50 = ((double *)v2->p)[t_49];
tn_str * t_51 = f_fixed_places(t_50, 3);
tn_str * t_52 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_40), t_43, ((tn_str *)&s_44), t_47, ((tn_str *)&s_48), t_51 }, 6);
v7 = t_52;
static const struct { int32_t len; char d[19]; } s_53 = { 18, { 34,98,114,111,97,100,99,97,115,116,65,118,103,77,115,34,58,32,0 } };
int64_t t_54 = (int64_t)11;
if (__builtin_expect((uint64_t)t_54 >= (uint64_t)v1->len, 0)) tn_panic(1, 23639097406, t_54, v1->len);
int64_t t_55 = ((int64_t *)v1->p)[t_54];
tn_str * t_56 = f_fixed_places(((((double)t_55) / (1000000.0)) / ((double)v5)), 3);
static const struct { int32_t len; char d[15]; } s_57 = { 14, { 44,32,34,99,112,117,83,104,97,114,101,34,58,32,0 } };
int64_t t_58 = (int64_t)1;
if (__builtin_expect((uint64_t)t_58 >= (uint64_t)v2->len, 0)) tn_panic(1, 23639097406, t_58, v2->len);
double t_59 = ((double *)v2->p)[t_58];
int64_t t_60 = (int64_t)5;
if (__builtin_expect((uint64_t)t_60 >= (uint64_t)v1->len, 0)) tn_panic(1, 23639097406, t_60, v1->len);
int64_t t_61 = ((int64_t *)v1->p)[t_60];
tn_str * t_62 = f_fixed_places(((t_59 * ((double)t_61)) / (1000.0)), 3);
tn_str * t_63 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_53), t_56, ((tn_str *)&s_57), t_62 }, 4);
v8 = t_63;
static const struct { int32_t len; char d[20]; } s_64 = { 19, { 34,100,111,119,110,66,121,116,101,115,80,101,114,83,101,99,34,58,32,0 } };
int64_t t_65 = (int64_t)6;
if (__builtin_expect((uint64_t)t_65 >= (uint64_t)v1->len, 0)) tn_panic(1, 23639097407, t_65, v1->len);
int64_t t_66 = ((int64_t *)v1->p)[t_65];
tn_str * t_67 = f_fixed_places((((double)t_66) * v4), 0);
static const struct { int32_t len; char d[20]; } s_68 = { 19, { 44,32,34,117,112,66,121,116,101,115,80,101,114,83,101,99,34,58,32,0 } };
int64_t t_69 = (int64_t)7;
if (__builtin_expect((uint64_t)t_69 >= (uint64_t)v1->len, 0)) tn_panic(1, 23639097407, t_69, v1->len);
int64_t t_70 = ((int64_t *)v1->p)[t_69];
tn_str * t_71 = f_fixed_places((((double)t_70) * v4), 0);
tn_str * t_72 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_64), t_67, ((tn_str *)&s_68), t_71 }, 4);
v9 = t_72;
static const struct { int32_t len; char d[20]; } s_73 = { 19, { 34,115,110,97,112,115,104,111,116,115,80,101,114,83,101,99,34,58,32,0 } };
int64_t t_74 = (int64_t)8;
if (__builtin_expect((uint64_t)t_74 >= (uint64_t)v1->len, 0)) tn_panic(1, 23639097408, t_74, v1->len);
int64_t t_75 = ((int64_t *)v1->p)[t_74];
tn_str * t_76 = f_fixed_places((((double)t_75) * v4), 1);
static const struct { int32_t len; char d[26]; } s_77 = { 25, { 44,32,34,101,110,116,105,116,105,101,115,80,101,114,83,110,97,112,115,104,111,116,34,58,32,0 } };
int64_t t_78 = (int64_t)10;
if (__builtin_expect((uint64_t)t_78 >= (uint64_t)v1->len, 0)) tn_panic(1, 23639097408, t_78, v1->len);
int64_t t_79 = ((int64_t *)v1->p)[t_78];
int64_t t_80 = (int64_t)9;
if (__builtin_expect((uint64_t)t_80 >= (uint64_t)v1->len, 0)) tn_panic(1, 23639097408, t_80, v1->len);
int64_t t_81 = ((int64_t *)v1->p)[t_80];
double t_82 = f__per(((double)t_79), ((double)t_81));
tn_str * t_83 = f_fixed_places(t_82, 1);
static const struct { int32_t len; char d[13]; } s_84 = { 12, { 44,32,34,105,110,86,105,101,119,34,58,32,0 } };
int64_t t_85 = (int64_t)12;
if (__builtin_expect((uint64_t)t_85 >= (uint64_t)v1->len, 0)) tn_panic(1, 23639097408, t_85, v1->len);
int64_t t_86 = ((int64_t *)v1->p)[t_85];
int64_t t_87 = (int64_t)13;
if (__builtin_expect((uint64_t)t_87 >= (uint64_t)v1->len, 0)) tn_panic(1, 23639097408, t_87, v1->len);
int64_t t_88 = ((int64_t *)v1->p)[t_87];
double t_89 = f__per(((double)t_86), ((double)t_88));
tn_str * t_90 = f_fixed_places(t_89, 1);
tn_str * t_91 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_73), t_76, ((tn_str *)&s_77), t_83, ((tn_str *)&s_84), t_90 }, 6);
v10 = t_91;
static const struct { int32_t len; char d[14]; } s_92 = { 13, { 34,115,105,109,69,118,101,110,116,115,34,58,32,0 } };
int64_t t_93 = (int64_t)14;
if (__builtin_expect((uint64_t)t_93 >= (uint64_t)v1->len, 0)) tn_panic(1, 23639097409, t_93, v1->len);
int64_t t_94 = ((int64_t *)v1->p)[t_93];
_Alignas(8) char b_95[72];
tn_str * t_96 = tn_str_int_at(b_95, t_94);
static const struct { int32_t len; char d[19]; } s_97 = { 18, { 44,32,34,112,114,101,109,105,115,101,115,84,111,108,100,34,58,32,0 } };
int64_t t_98 = (int64_t)15;
if (__builtin_expect((uint64_t)t_98 >= (uint64_t)v1->len, 0)) tn_panic(1, 23639097409, t_98, v1->len);
int64_t t_99 = ((int64_t *)v1->p)[t_98];
_Alignas(8) char b_100[72];
tn_str * t_101 = tn_str_int_at(b_100, t_99);
static const struct { int32_t len; char d[13]; } s_102 = { 12, { 44,32,34,101,118,101,110,116,115,34,58,32,0 } };
int64_t t_103 = (int64_t)16;
if (__builtin_expect((uint64_t)t_103 >= (uint64_t)v1->len, 0)) tn_panic(1, 23639097409, t_103, v1->len);
int64_t t_104 = ((int64_t *)v1->p)[t_103];
_Alignas(8) char b_105[72];
tn_str * t_106 = tn_str_int_at(b_105, t_104);
static const struct { int32_t len; char d[15]; } s_107 = { 14, { 44,32,34,114,101,106,101,99,116,101,100,34,58,32,0 } };
int64_t t_108 = (int64_t)17;
if (__builtin_expect((uint64_t)t_108 >= (uint64_t)v1->len, 0)) tn_panic(1, 23639097409, t_108, v1->len);
int64_t t_109 = ((int64_t *)v1->p)[t_108];
_Alignas(8) char b_110[72];
tn_str * t_111 = tn_str_int_at(b_110, t_109);
tn_str * t_112 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_92), t_96, ((tn_str *)&s_97), t_101, ((tn_str *)&s_102), t_106, ((tn_str *)&s_107), t_111 }, 8);
v11 = t_112;
static const struct { int32_t len; char d[16]; } s_113 = { 15, { 34,116,114,97,102,102,105,99,67,97,114,115,34,58,32,0 } };
int64_t t_114 = (int64_t)18;
if (__builtin_expect((uint64_t)t_114 >= (uint64_t)v1->len, 0)) tn_panic(1, 23639097410, t_114, v1->len);
int64_t t_115 = ((int64_t *)v1->p)[t_114];
_Alignas(8) char b_116[72];
tn_str * t_117 = tn_str_int_at(b_116, t_115);
static const struct { int32_t len; char d[20]; } s_118 = { 19, { 44,32,34,116,114,97,102,102,105,99,80,101,111,112,108,101,34,58,32,0 } };
int64_t t_119 = (int64_t)19;
if (__builtin_expect((uint64_t)t_119 >= (uint64_t)v1->len, 0)) tn_panic(1, 23639097410, t_119, v1->len);
int64_t t_120 = ((int64_t *)v1->p)[t_119];
_Alignas(8) char b_121[72];
tn_str * t_122 = tn_str_int_at(b_121, t_120);
static const struct { int32_t len; char d[15]; } s_123 = { 14, { 44,32,34,101,110,116,105,116,105,101,115,34,58,32,0 } };
int64_t t_124 = (int64_t)20;
if (__builtin_expect((uint64_t)t_124 >= (uint64_t)v1->len, 0)) tn_panic(1, 23639097410, t_124, v1->len);
int64_t t_125 = ((int64_t *)v1->p)[t_124];
_Alignas(8) char b_126[72];
tn_str * t_127 = tn_str_int_at(b_126, t_125);
static const struct { int32_t len; char d[12]; } s_128 = { 11, { 44,32,34,114,115,115,77,98,34,58,32,0 } };
int64_t t_129 = (int64_t)4;
if (__builtin_expect((uint64_t)t_129 >= (uint64_t)v2->len, 0)) tn_panic(1, 23639097410, t_129, v2->len);
double t_130 = ((double *)v2->p)[t_129];
tn_str * t_131 = f_fixed_places(t_130, 0);
tn_str * t_132 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_113), t_117, ((tn_str *)&s_118), t_122, ((tn_str *)&s_123), t_127, ((tn_str *)&s_128), t_131 }, 8);
v12 = t_132;
static const struct { int32_t len; char d[2]; } s_133 = { 1, { 123,0 } };
static const struct { int32_t len; char d[3]; } s_134 = { 2, { 44,32,0 } };
static const struct { int32_t len; char d[3]; } s_135 = { 2, { 44,32,0 } };
static const struct { int32_t len; char d[3]; } s_136 = { 2, { 44,32,0 } };
static const struct { int32_t len; char d[3]; } s_137 = { 2, { 44,32,0 } };
static const struct { int32_t len; char d[3]; } s_138 = { 2, { 44,32,0 } };
static const struct { int32_t len; char d[3]; } s_139 = { 2, { 44,32,0 } };
static const struct { int32_t len; char d[2]; } s_140 = { 1, { 125,0 } };
tn_str * t_141 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_133), v6, ((tn_str *)&s_134), v7, ((tn_str *)&s_135), v8, ((tn_str *)&s_136), v9, ((tn_str *)&s_137), v10, ((tn_str *)&s_138), v11, ((tn_str *)&s_139), v12, ((tn_str *)&s_140) }, 15);
return t_141;
}
static tn_str * f_top(tn_arr * v0, tn_arr * v1, int64_t v2) {
tn_arr * v3;
tn_str * v4;
int32_t v5;
int32_t v6;
int32_t v7;
int own4 = 0;
int32_t t_1 = v0->len;
tn_arr * t_2 = tn_arr_fill(t_1, &(uint8_t){ 0 }, 1, 23639097416);
v3 = t_2;
static const struct { int32_t len; char d[26]; } s_3 = { 25, { 115,110,97,112,115,104,111,116,32,101,110,116,114,105,101,115,32,98,121,32,116,121,112,101,58,0 } };
v4 = ((tn_str *)&s_3);
own4 = 0;
int32_t t_4 = v0->len;
int32_t t_5 = t_4 < 10 ? t_4 : 10;
int32_t t_6 = t_5;
int64_t l_7 = v3->len; void *d_7 = (void *)v3->p;
int64_t l_8 = v1->len; void *d_8 = (void *)v1->p;
int64_t l_9 = v0->len; void *d_9 = (void *)v0->p;
tn_side sv0; tn_side_enter(&sv0);
char *m_10 = tn_mark();
int64_t dr_11 = tn_del_in();
{
for (v5 = 0; v5 < t_6; v5++) { tn_release(m_10); tn_del_round(dr_11);
v6 = (-1);
int32_t t_12 = v0->len;
int32_t t_13 = t_12;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t_13, l_7) && tn_fits(INT64_C(0), 0, t_13, l_8), 1, 1.0)) {
for (v7 = 0; v7 < t_13; v7++) { 
uint8_t t_14 = ((tn_u8 *)d_7)[(int64_t)v7];
uint8_t t_15 = (!t_14);
if (t_15) {
uint8_t t_16 = (v6 < 0);
if (!t_16) {
int64_t t_17 = ((int64_t *)d_8)[(int64_t)v7];
int64_t t_18 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)l_8, 0)) tn_panic(1, 23639097421, t_18, l_8);
int64_t t_19 = ((int64_t *)d_8)[t_18];
t_16 = (t_17 >= t_19);
}
t_15 = t_16;
}
if (t_15) {
v6 = v7;
}
}
} else {
for (v7 = 0; v7 < t_13; v7++) { 
int64_t t_20 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)l_7, 0)) tn_panic(1, 23639097421, t_20, l_7);
uint8_t t_21 = ((tn_u8 *)d_7)[t_20];
uint8_t t_22 = (!t_21);
if (t_22) {
uint8_t t_23 = (v6 < 0);
if (!t_23) {
int64_t t_24 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)l_8, 0)) tn_panic(1, 23639097421, t_24, l_8);
int64_t t_25 = ((int64_t *)d_8)[t_24];
int64_t t_26 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)l_8, 0)) tn_panic(1, 23639097421, t_26, l_8);
int64_t t_27 = ((int64_t *)d_8)[t_26];
t_23 = (t_25 >= t_27);
}
t_22 = t_23;
}
if (t_22) {
v6 = v7;
}
}

}

int64_t t_28 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)l_7, 0)) tn_panic(1, 23639097423, t_28, l_7);
((tn_u8 *)d_7)[t_28] = 1;
static const struct { int32_t len; char d[2]; } s_29 = { 1, { 32,0 } };
int64_t t_30 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)l_9, 0)) tn_panic(1, 23639097424, t_30, l_9);
tn_str * t_31 = ((tn_str * *)d_9)[t_30];
static const struct { int32_t len; char d[2]; } s_32 = { 1, { 32,0 } };
int64_t t_33 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)l_8, 0)) tn_panic(1, 23639097424, t_33, l_8);
int64_t t_34 = ((int64_t *)d_8)[t_33];
int64_t t_35 = ((int64_t)INT64_C(1));
int64_t t_36 = v2 > t_35 ? v2 : t_35;
tn_str * t_37 = f_fixed_places((((100.0) * ((double)t_34)) / ((double)t_36)), 1);
static const struct { int32_t len; char d[2]; } s_38 = { 1, { 37,0 } };
v4 = tn_append_in(v4, own4, ((tn_str *)&s_29), &sv0); own4 = 1;
v4 = tn_append_in(v4, own4, t_31, &sv0); own4 = 1;
v4 = tn_append_in(v4, own4, ((tn_str *)&s_32), &sv0); own4 = 1;
v4 = tn_append_in(v4, own4, t_37, &sv0); own4 = 1;
v4 = tn_append_in(v4, own4, ((tn_str *)&s_38), &sv0); own4 = 1;
}
tn_release(m_10); tn_del_round(dr_11);
}
tn_side_exit(&sv0); tn_del_out(dr_11);
own4 = 0;
return v4;
}
static tn_str * f_state_city_load(tn_arr * v0, tn_arr * v1) {
tn_str * v2;
tn_str * v3;
static const struct { int32_t len; char d[10]; } s_1 = { 9, { 115,116,101,112,32,97,118,103,32,0 } };
int64_t t_2 = (int64_t)1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v1->len, 0)) tn_panic(1, 23639097432, t_2, v1->len);
double t_3 = ((double *)v1->p)[t_2];
tn_str * t_4 = f_fixed_places(t_3, 2);
static const struct { int32_t len; char d[9]; } s_5 = { 8, { 32,109,115,32,109,97,120,32,0 } };
int64_t t_6 = (int64_t)2;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v1->len, 0)) tn_panic(1, 23639097432, t_6, v1->len);
double t_7 = ((double *)v1->p)[t_6];
tn_str * t_8 = f_fixed_places(t_7, 2);
static const struct { int32_t len; char d[10]; } s_9 = { 9, { 32,109,115,32,108,97,116,101,32,0 } };
int64_t t_10 = (int64_t)2;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v0->len, 0)) tn_panic(1, 23639097432, t_10, v0->len);
int64_t t_11 = ((int64_t *)v0->p)[t_10];
_Alignas(8) char b_12[72];
tn_str * t_13 = tn_str_int_at(b_12, t_11);
tn_str * t_14 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_1), t_4, ((tn_str *)&s_5), t_8, ((tn_str *)&s_9), t_13 }, 6);
v2 = t_14;
static const struct { int32_t len; char d[6]; } s_15 = { 5, { 100,111,119,110,32,0 } };
int64_t t_16 = (int64_t)3;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v0->len, 0)) tn_panic(1, 23639097433, t_16, v0->len);
int64_t t_17 = ((int64_t *)v0->p)[t_16];
int64_t t_18 = (int64_t)0;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v1->len, 0)) tn_panic(1, 23639097433, t_18, v1->len);
double t_19 = ((double *)v1->p)[t_18];
int64_t t_20 = (int64_t)6;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)v0->len, 0)) tn_panic(1, 23639097433, t_20, v0->len);
int64_t t_21 = ((int64_t *)v0->p)[t_20];
int64_t t_22 = ((int64_t)INT64_C(1));
int64_t t_23 = t_21 > t_22 ? t_21 : t_22;
tn_str * t_24 = f_fixed_places(((((double)t_17) / t_19) / ((double)t_23)), 0);
static const struct { int32_t len; char d[18]; } s_25 = { 17, { 32,66,47,115,32,112,101,114,32,99,108,105,101,110,116,44,32,0 } };
int64_t t_26 = (int64_t)4;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)v0->len, 0)) tn_panic(1, 23639097433, t_26, v0->len);
int64_t t_27 = ((int64_t *)v0->p)[t_26];
int64_t t_28 = (int64_t)5;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)v0->len, 0)) tn_panic(1, 23639097433, t_28, v0->len);
int64_t t_29 = ((int64_t *)v0->p)[t_28];
double t_30 = f__per(((double)t_27), ((double)t_29));
tn_str * t_31 = f_fixed_places(t_30, 1);
static const struct { int32_t len; char d[23]; } s_32 = { 22, { 32,101,110,116,105,116,105,101,115,32,112,101,114,32,115,110,97,112,115,104,111,116,0 } };
tn_str * t_33 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_15), t_24, ((tn_str *)&s_25), t_31, ((tn_str *)&s_32) }, 5);
v3 = t_33;
static const struct { int32_t len; char d[3]; } s_34 = { 2, { 116,61,0 } };
int64_t t_35 = (int64_t)0;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)v0->len, 0)) tn_panic(1, 23639097434, t_35, v0->len);
int64_t t_36 = ((int64_t *)v0->p)[t_35];
tn_str * t_37 = tn_str_int(t_36);
tn_str * t_38 = f_right(t_37, 4);
static const struct { int32_t len; char d[11]; } s_39 = { 10, { 115,32,99,108,105,101,110,116,115,32,0 } };
int64_t t_40 = (int64_t)1;
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)v0->len, 0)) tn_panic(1, 23639097434, t_40, v0->len);
int64_t t_41 = ((int64_t *)v0->p)[t_40];
tn_str * t_42 = tn_str_int(t_41);
tn_str * t_43 = f_right(t_42, 3);
static const struct { int32_t len; char d[2]; } s_44 = { 1, { 32,0 } };
static const struct { int32_t len; char d[4]; } s_45 = { 3, { 32,124,32,0 } };
static const struct { int32_t len; char d[8]; } s_46 = { 7, { 32,124,32,114,115,115,32,0 } };
int64_t t_47 = (int64_t)3;
if (__builtin_expect((uint64_t)t_47 >= (uint64_t)v1->len, 0)) tn_panic(1, 23639097434, t_47, v1->len);
double t_48 = ((double *)v1->p)[t_47];
tn_str * t_49 = f_fixed_places(t_48, 0);
static const struct { int32_t len; char d[4]; } s_50 = { 3, { 32,77,66,0 } };
tn_str * t_51 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_34), t_38, ((tn_str *)&s_39), t_43, ((tn_str *)&s_44), v2, ((tn_str *)&s_45), v3, ((tn_str *)&s_46), t_49, ((tn_str *)&s_50) }, 11);
return t_51;
}
static tn_str * f_far_city_load(tn_arr * v0) {
double v1;
tn_str * v2;
int64_t t_1 = (int64_t)2;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 23639097440, t_1, v0->len);
int64_t t_2 = ((int64_t *)v0->p)[t_1];
int64_t t_3 = (int64_t)1;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 23639097440, t_3, v0->len);
int64_t t_4 = ((int64_t *)v0->p)[t_3];
int64_t t_5 = ((int64_t)INT64_C(1));
int64_t t_6 = t_4 > t_5 ? t_4 : t_5;
v1 = (((1.0) / ((double)t_2)) / ((double)t_6));
static const struct { int32_t len; char d[20]; } s_7 = { 19, { 34,100,111,119,110,66,121,116,101,115,80,101,114,83,101,99,34,58,32,0 } };
int64_t t_8 = (int64_t)3;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v0->len, 0)) tn_panic(1, 23639097441, t_8, v0->len);
int64_t t_9 = ((int64_t *)v0->p)[t_8];
tn_str * t_10 = f_fixed_places((((double)t_9) * v1), 0);
static const struct { int32_t len; char d[20]; } s_11 = { 19, { 44,32,34,117,112,66,121,116,101,115,80,101,114,83,101,99,34,58,32,0 } };
int64_t t_12 = (int64_t)4;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v0->len, 0)) tn_panic(1, 23639097441, t_12, v0->len);
int64_t t_13 = ((int64_t *)v0->p)[t_12];
tn_str * t_14 = f_fixed_places((((double)t_13) * v1), 0);
tn_str * t_15 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_7), t_10, ((tn_str *)&s_11), t_14 }, 4);
v2 = t_15;
static const struct { int32_t len; char d[10]; } s_16 = { 9, { 123,34,98,111,116,115,34,58,32,0 } };
int64_t t_17 = (int64_t)0;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)v0->len, 0)) tn_panic(1, 23639097442, t_17, v0->len);
int64_t t_18 = ((int64_t *)v0->p)[t_17];
_Alignas(8) char b_19[72];
tn_str * t_20 = tn_str_int_at(b_19, t_18);
static const struct { int32_t len; char d[12]; } s_21 = { 11, { 44,32,34,114,101,97,100,121,34,58,32,0 } };
int64_t t_22 = (int64_t)1;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)v0->len, 0)) tn_panic(1, 23639097442, t_22, v0->len);
int64_t t_23 = ((int64_t *)v0->p)[t_22];
_Alignas(8) char b_24[72];
tn_str * t_25 = tn_str_int_at(b_24, t_23);
static const struct { int32_t len; char d[3]; } s_26 = { 2, { 44,32,0 } };
static const struct { int32_t len; char d[22]; } s_27 = { 21, { 44,32,34,115,110,97,112,115,104,111,116,115,80,101,114,83,101,99,34,58,32,0 } };
int64_t t_28 = (int64_t)5;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)v0->len, 0)) tn_panic(1, 23639097442, t_28, v0->len);
int64_t t_29 = ((int64_t *)v0->p)[t_28];
tn_str * t_30 = f_fixed_places((((double)t_29) * v1), 1);
static const struct { int32_t len; char d[13]; } s_31 = { 12, { 44,32,34,105,110,86,105,101,119,34,58,32,0 } };
int64_t t_32 = (int64_t)6;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)v0->len, 0)) tn_panic(1, 23639097442, t_32, v0->len);
int64_t t_33 = ((int64_t *)v0->p)[t_32];
int64_t t_34 = (int64_t)7;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)v0->len, 0)) tn_panic(1, 23639097442, t_34, v0->len);
int64_t t_35 = ((int64_t *)v0->p)[t_34];
double t_36 = f__per(((double)t_33), ((double)t_35));
tn_str * t_37 = f_fixed_places(t_36, 1);
static const struct { int32_t len; char d[2]; } s_38 = { 1, { 125,0 } };
tn_str * t_39 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_16), t_20, ((tn_str *)&s_21), t_25, ((tn_str *)&s_26), v2, ((tn_str *)&s_27), t_30, ((tn_str *)&s_31), t_37, ((tn_str *)&s_38) }, 11);
return t_39;
}
static tn_str * f__parent_client_card(tn_str * v0) {
int32_t v1;
int32_t v2;
int32_t t_1 = v0->len;
int32_t t_2 = t_1;
char *m_3 = tn_mark();
int64_t dr_4 = tn_del_in();
{
for (v1 = 0; v1 < t_2; v1++) { tn_release(m_3); tn_del_round(dr_4);
int32_t t_5 = v0->len;
v2 = ((t_5 - 1) - v1);
tn_str * t_6 = tn_slice(v0, v2, (int64_t)(v2 + 1), 42798678023);
static const struct { int32_t len; char d[2]; } s_7 = { 1, { 47,0 } };
if (((uint8_t)tn_streq(t_6, ((tn_str *)&s_7)))) {
tn_str * t_8 = tn_slice(v0, 0, (int64_t)v2, 42798678023);
tn_str * t_9 = t_8;
tn_del_out(dr_4);
return t_9;
}
}
tn_release(m_3); tn_del_round(dr_4);
}
 tn_del_out(dr_4);
static const struct { int32_t len; char d[1]; } s_10 = { 0, { 0 } };
return ((tn_str *)&s_10);
}
static tn_str * f_name_client_card(tn_str * v0) {
tn_str * v1;
tn_str * t_1 = f__parent_client_card(v0);
v1 = t_1;
tn_str * t_2;
int32_t t_3 = v1->len;
uint8_t t_4 = (t_3 > 0);
if (!t_4) {
int32_t t_5 = v0->len;
int32_t t_6 = t_5 < 1 ? t_5 : 1;
tn_str * t_7 = tn_slice(v0, 0, (int64_t)t_6, 42798678031);
static const struct { int32_t len; char d[2]; } s_8 = { 1, { 47,0 } };
t_4 = ((uint8_t)tn_streq(t_7, ((tn_str *)&s_8)));
}
uint8_t t_9 = t_4;
switch (t_9) {
case INT64_C(1):
{
int32_t t_10 = v1->len;
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(t_10, 1, &t_11), 0)) tn_panic(217, 42798678031, 0, 0);
int32_t t_12 = v0->len;
tn_str * t_13 = tn_slice(v0, t_11, (int64_t)t_12, 42798678031);
t_2 = t_13;
break;
}
default: {
t_2 = v0;
break;
}
}
return t_2;
}
static tn_arr * f_pages_client_card(tn_arr * v0, tn_str * v1) {
tn_arr * v2;
tn_str * v3;
tn_str * v4;
tn_str * v5;
tn_arr * v6;
tn_str * v7;
int own4 = 0;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_1 = tn_arr_new(0, 8, 42798678037);
#else
tn_arr * t_1 = tn_arr_new(0, 4, 42798678037);
#endif
v2 = t_1;
tn_arr * t_2 = v0;
tn_side sv0; tn_side_enter(&sv0);
char *m_3 = tn_mark();
int64_t dr_4 = tn_del_in();
for (int64_t it_2 = 0; it_2 < t_2->len; it_2++) { tn_release(m_3); tn_del_round(dr_4);
v3 = ((tn_str * *)t_2->p)[it_2];
v4 = v3;
own4 = 0;
tn_side sv1; tn_side_enter(&sv1);
char *m_5 = tn_mark();
int64_t dr_6 = tn_del_in();
for (;;) { tn_release(m_5); tn_del_round(dr_6);
int32_t t_7 = v4->len;
uint8_t t_8 = (t_7 > 0);
if (t_8) {
own4 = 0;
uint8_t t_9 = f__has_client_card(v2, v4);
t_8 = (!t_9);
}
if (!t_8) break;
own4 = 0;
tn_str * t_10 = tn_keep_str(v4, &sv0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 8, &sv0);
#else
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 4, &sv0);
#endif
((tn_str * *)v2->p)[v2->len++] = t_10;
own4 = 0;
tn_str * t_11 = f__parent_client_card(v4);
v4 = tn_set_in(v4, own4, t_11, &sv1); own4 = 1;
}
tn_release(m_5); tn_del_round(dr_6);
tn_side_exit(&sv1); tn_del_out(dr_6);
}
tn_release(m_3); tn_del_round(dr_4);
tn_side_exit(&sv0); tn_del_out(dr_4);
tn_sort(v2, 10);
tn_str * t_12;
uint8_t t_13 = f__has_client_card(v2, v1);
uint8_t t_14 = t_13;
switch (t_14) {
case INT64_C(1):
{
t_12 = v1;
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_15 = { 0, { 0 } };
t_12 = ((tn_str *)&s_15);
break;
}
}
v5 = t_12;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_16 = tn_arr_new(1, 8, 42798678047);
#else
tn_arr * t_16 = tn_arr_new(1, 4, 42798678047);
#endif
((tn_str * *)t_16->p)[0] = v5;
v6 = t_16;
tn_arr * t_17 = v2;
tn_side sv2; tn_side_enter(&sv2);
char *m_18 = tn_mark();
int64_t dr_19 = tn_del_in();
for (int64_t it_17 = 0; it_17 < t_17->len; it_17++) { tn_release(m_18); tn_del_round(dr_19);
v7 = ((tn_str * *)t_17->p)[it_17];
tn_str * t_20 = f__parent_client_card(v7);
if (((uint8_t)tn_streq(t_20, v5))) {
tn_str * t_21 = tn_keep_str(v7, &sv2);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow_in(v6, 8, &sv2);
#else
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow_in(v6, 4, &sv2);
#endif
((tn_str * *)v6->p)[v6->len++] = t_21;
}
}
tn_release(m_18); tn_del_round(dr_19);
tn_side_exit(&sv2); tn_del_out(dr_19);
return v6;
}
static inline uint8_t f__has_client_card(tn_arr * v0, tn_str * v1) {
tn_str * v2;
tn_arr * t_1 = v0;
int32_t t_2 = t_1->len;
for (int64_t it_1 = 0; it_1 < t_2; it_1++) { 
v2 = ((tn_str * *)t_1->p)[it_1];
if (((uint8_t)tn_streq(v2, v1))) {
return 1;
}
}


return 0;
}
static tn_str * f_back_client_card(tn_str * v0) {
tn_str * t_1 = f__parent_client_card(v0);
return t_1;
}
static tn_arr * f_cells_client_card(int32_t v0, tn_arr * v1) {
int32_t v2;
int32_t v3;
int32_t v4;
tn_arr * v5;
tn_arr * v6;
int32_t v7;
int32_t v8;
int32_t v9;
int32_t v10;
int32_t t_1 = v0 < 16 ? v0 : 16;
int32_t t_2 = t_1 > 1 ? t_1 : 1;
v2 = t_2;
int32_t t_3 = v1->len;
v3 = (t_3 / 2);
int32_t t_4 = v3;
int64_t l_5 = v1->len; void *d_5 = (void *)v1->p;
int64_t t_6 = INT64_C(0) * 2;
if (__builtin_expect_with_probability(tn_fits(t_6, (int64_t)(0) * 2, ((int64_t)(t_4) - 1) * 2 + 1, l_5), 1, 1.0)) {
for (v4 = 0; v4 < t_4; v4++) { 
int32_t t_7 = ((int32_t *)d_5)[((int64_t)v4 * (int64_t)2)];
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(t_7, 1, &t_8), 0)) tn_panic(217, 42798678069, 0, 0);
int32_t t_9 = t_8 > v2 ? t_8 : v2;
v2 = t_9;
}
} else {
for (v4 = 0; v4 < t_4; v4++) { 
int64_t t_10 = ((int64_t)v4 * (int64_t)2);
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)l_5, 0)) tn_panic(1, 42798678069, t_10, l_5);
int32_t t_11 = ((int32_t *)d_5)[t_10];
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(t_11, 1, &t_12), 0)) tn_panic(217, 42798678069, 0, 0);
int32_t t_13 = t_12 > v2 ? t_12 : v2;
v2 = t_13;
}

}

tn_arr * t_14 = tn_del_arr_new(0, 2, 4, 3724, 42798678070);
((int32_t *)t_14->p)[0] = v2;
((int32_t *)t_14->p)[1] = 0;
v5 = t_14;
tn_arr * t_15 = tn_del_arr_new(0, 0, 4, 3724, 42798678071);
v6 = t_15;
int32_t t_16 = v3;
{
for (v7 = 0; v7 < t_16; v7++) { 
int32_t t_17;
int64_t t_18 = ((int64_t)v7 * (int64_t)2);
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v1->len, 0)) tn_panic(1, 42798678073, t_18, v1->len);
int32_t t_19 = ((int32_t *)v1->p)[t_18];
uint8_t t_20 = (t_19 < 0);
if (!t_20) {
int64_t t_21 = (((int64_t)v7 * (int64_t)2) + (int64_t)1);
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)v1->len, 0)) tn_panic(1, 42798678073, t_21, v1->len);
int32_t t_22 = ((int32_t *)v1->p)[t_21];
t_20 = (t_22 < 0);
}
uint8_t t_23 = t_20;
switch (t_23) {
case INT64_C(1):
{
t_17 = (-1);
break;
}
default: {
int64_t t_24 = (((int64_t)v7 * (int64_t)2) + (int64_t)1);
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)v1->len, 0)) tn_panic(1, 42798678073, t_24, v1->len);
int32_t t_25 = ((int32_t *)v1->p)[t_24];
int32_t t_26; if (__builtin_expect(__builtin_mul_overflow(t_25, v2, &t_26), 0)) tn_panic(217, 42798678073, 0, 0);
int64_t t_27 = ((int64_t)v7 * (int64_t)2);
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)v1->len, 0)) tn_panic(1, 42798678073, t_27, v1->len);
int32_t t_28 = ((int32_t *)v1->p)[t_27];
int32_t t_29; if (__builtin_expect(__builtin_add_overflow(t_26, t_28, &t_29), 0)) tn_panic(217, 42798678073, 0, 0);
t_17 = t_29;
break;
}
}
v8 = t_17;
uint8_t t_30 = (v8 < 0);
if (!t_30) {
uint8_t t_31 = f__in_client_card(v6, v8);
t_30 = t_31;
}
if (t_30) {
tn_del_alive(v5, 0, 42798678075);
if (__builtin_expect(v5->len == v5->cap, 0)) tn_grow(v5, 4);
((int32_t *)v5->p)[v5->len++] = (-1);
tn_del_alive(v5, 0, 42798678076);
if (__builtin_expect(v5->len == v5->cap, 0)) tn_grow(v5, 4);
((int32_t *)v5->p)[v5->len++] = (-1);
} else {
tn_del_alive(v6, 0, 42798678078);
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow(v6, 4);
((int32_t *)v6->p)[v6->len++] = v8;
int64_t t_32 = ((int64_t)v7 * (int64_t)2);
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)v1->len, 0)) tn_panic(1, 42798678079, t_32, v1->len);
int32_t t_33 = ((int32_t *)v1->p)[t_32];
tn_del_alive(v5, 0, 42798678079);
if (__builtin_expect(v5->len == v5->cap, 0)) tn_grow(v5, 4);
((int32_t *)v5->p)[v5->len++] = t_33;
int64_t t_34 = (((int64_t)v7 * (int64_t)2) + (int64_t)1);
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)v1->len, 0)) tn_panic(1, 42798678080, t_34, v1->len);
int32_t t_35 = ((int32_t *)v1->p)[t_34];
tn_del_alive(v5, 0, 42798678080);
if (__builtin_expect(v5->len == v5->cap, 0)) tn_grow(v5, 4);
((int32_t *)v5->p)[v5->len++] = t_35;
}
}

}

v9 = 0;
int32_t t_36 = v3;
{
for (v10 = 0; v10 < t_36; v10++) { 
int64_t t_37 = ((int64_t)2 + ((int64_t)v10 * (int64_t)2));
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)v5->len, 0)) tn_panic(1, 42798678085, t_37, v5->len);
int32_t t_38 = ((int32_t *)v5->p)[t_37];
if ((t_38 < 0)) {
for (;;) { 
uint8_t t_39 = f__in_client_card(v6, v9);
if (!t_39) break;
int32_t t_40; if (__builtin_expect(__builtin_add_overflow(v9, 1, &t_40), 0)) tn_panic(217, 42798678086, 0, 0);
v9 = t_40;
}


tn_del_alive(v6, 0, 42798678087);
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow(v6, 4);
((int32_t *)v6->p)[v6->len++] = v9;
int64_t t_41 = ((int64_t)2 + ((int64_t)v10 * (int64_t)2));
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)v5->len, 0)) tn_panic(1, 42798678088, t_41, v5->len);
((int32_t *)v5->p)[t_41] = (v9 % v2);
int64_t t_42 = ((int64_t)3 + ((int64_t)v10 * (int64_t)2));
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)v5->len, 0)) tn_panic(1, 42798678089, t_42, v5->len);
((int32_t *)v5->p)[t_42] = (v9 / v2);
}
int64_t t_43 = (int64_t)1;
int64_t t_44 = (int64_t)1;
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)v5->len, 0)) tn_panic(1, 42798678091, t_44, v5->len);
int32_t t_45 = ((int32_t *)v5->p)[t_44];
int64_t t_46 = ((int64_t)3 + ((int64_t)v10 * (int64_t)2));
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)v5->len, 0)) tn_panic(1, 42798678091, t_46, v5->len);
int32_t t_47 = ((int32_t *)v5->p)[t_46];
int32_t t_48; if (__builtin_expect(__builtin_add_overflow(t_47, 1, &t_48), 0)) tn_panic(217, 42798678091, 0, 0);
int32_t t_49 = t_48 > t_45 ? t_48 : t_45;
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)v5->len, 0)) tn_panic(1, 42798678091, t_43, v5->len);
((int32_t *)v5->p)[t_43] = t_49;
}

}

return v5;
}
static inline uint8_t f__in_client_card(tn_arr * v0, int32_t v1) {
int32_t v2;
tn_arr * t_1 = v0;
int32_t t_2 = t_1->len;
for (int64_t it_1 = 0; it_1 < t_2; it_1++) { 
v2 = ((int32_t *)t_1->p)[it_1];
if ((v2 == v1)) {
return 1;
}
}


return 0;
}
static tn_str * f_cell_style(int32_t v0, int32_t v1, int32_t v2) {
static const struct { int32_t len; char d[7]; } s_1 = { 6, { 108,101,102,116,58,32,0 } };
tn_str * t_2 = f_fixed_places((((100.0) * ((double)v0)) / ((double)v2)), 4);
static const struct { int32_t len; char d[9]; } s_3 = { 8, { 37,59,32,116,111,112,58,32,0 } };
int32_t t_4; if (__builtin_expect(__builtin_mul_overflow(v1, 52, &t_4), 0)) tn_panic(217, 42798678106, 0, 0);
_Alignas(8) char b_5[72];
tn_str * t_6 = tn_str_int_at(b_5, t_4);
static const struct { int32_t len; char d[12]; } s_7 = { 11, { 100,112,59,32,119,105,100,116,104,58,32,0 } };
tn_str * t_8 = f_fixed_places(((100.0) / ((double)v2)), 4);
static const struct { int32_t len; char d[3]; } s_9 = { 2, { 37,59,0 } };
tn_str * t_10 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_1), t_2, ((tn_str *)&s_3), t_6, ((tn_str *)&s_7), t_8, ((tn_str *)&s_9) }, 7);
return t_10;
}
static inline tn_str * f_card_style(int32_t v0) {
static const struct { int32_t len; char d[9]; } s_1 = { 8, { 104,101,105,103,104,116,58,32,0 } };
int32_t t_2; if (__builtin_expect(__builtin_mul_overflow(v0, 52, &t_2), 0)) tn_panic(217, 42798678109, 0, 0);
_Alignas(8) char b_3[72];
tn_str * t_4 = tn_str_int_at(b_3, t_2);
static const struct { int32_t len; char d[4]; } s_5 = { 3, { 100,112,59,0 } };
tn_str * t_6 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_1), t_4, ((tn_str *)&s_5) }, 3);
return t_6;
}
static tn_str * f__p_client_marks(float v0, int32_t v1) {
tn_str * t_1 = f_fixed_places(((double)v0), v1);
static const struct { int32_t len; char d[3]; } s_2 = { 2, { 112,120,0 } };
tn_str * t_3 = tn_concat(t_1, ((tn_str *)&s_2));
return t_3;
}
static tn_str * f__rect_client_marks(float v0, float v1, float v2, float v3, float v4, int32_t v5) {
static const struct { int32_t len; char d[7]; } s_1 = { 6, { 108,101,102,116,58,32,0 } };
tn_str * t_2 = f__p_client_marks((v0 * v4), v5);
static const struct { int32_t len; char d[8]; } s_3 = { 7, { 59,32,116,111,112,58,32,0 } };
tn_str * t_4 = f__p_client_marks((v1 * v4), v5);
static const struct { int32_t len; char d[10]; } s_5 = { 9, { 59,32,119,105,100,116,104,58,32,0 } };
tn_str * t_6 = f__p_client_marks((v2 * v4), v5);
static const struct { int32_t len; char d[11]; } s_7 = { 10, { 59,32,104,101,105,103,104,116,58,32,0 } };
tn_str * t_8 = f__p_client_marks((v3 * v4), v5);
static const struct { int32_t len; char d[2]; } s_9 = { 1, { 59,0 } };
tn_str * t_10 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_1), t_2, ((tn_str *)&s_3), t_4, ((tn_str *)&s_5), t_6, ((tn_str *)&s_7), t_8, ((tn_str *)&s_9) }, 9);
return t_10;
}
static inline float f__far_client_marks(float v0, float v1) {
double t_1 = sqrt(((((double)v0) * ((double)v0)) + (((double)v1) * ((double)v1))));
return ((float)t_1);
}
static inline float f__turn_client_marks(float v0, float v1) {
return (((float)(f_atan2(((double)v1), ((double)v0)))) * (57.29578f));
}
static inline int32_t f__byte_client_marks(float v0) {
int32_t t_1 = tn_f2i32((v0 * (255.0f)));
return t_1;
}
static inline tn_str * f__rgb_client_marks(int32_t v0, int32_t v1, int32_t v2) {
static const struct { int32_t len; char d[5]; } s_1 = { 4, { 114,103,98,40,0 } };
_Alignas(8) char b_2[72];
tn_str * t_3 = tn_str_int_at(b_2, v0);
static const struct { int32_t len; char d[2]; } s_4 = { 1, { 44,0 } };
_Alignas(8) char b_5[72];
tn_str * t_6 = tn_str_int_at(b_5, v1);
static const struct { int32_t len; char d[2]; } s_7 = { 1, { 44,0 } };
_Alignas(8) char b_8[72];
tn_str * t_9 = tn_str_int_at(b_8, v2);
static const struct { int32_t len; char d[2]; } s_10 = { 1, { 41,0 } };
tn_str * t_11 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_1), t_3, ((tn_str *)&s_4), t_6, ((tn_str *)&s_7), t_9, ((tn_str *)&s_10) }, 7);
return t_11;
}
static tn_str * f_frame_client_marks(float v0, float v1, float v2, float v3, float v4) {
float v5;
float v6;
v5 = (v2 - v0);
v6 = (v3 - v1);
float t_1 = f__far_client_marks(v5, v6);
if ((t_1 <= (6.0f))) {
static const struct { int32_t len; char d[1]; } s_2 = { 0, { 0 } };
return ((tn_str *)&s_2);
}
float t_3 = tn_min_f32(v0, v2);
float t_4 = tn_min_f32(v1, v3);
float t_5 = fabsf(v5);
float t_6 = fabsf(v6);
tn_str * t_7 = f__rect_client_marks(t_3, t_4, t_5, t_6, v4, 0);
return t_7;
}
static tn_str * f_counter(float v0, float v1, float v2) {
static const struct { int32_t len; char d[7]; } s_1 = { 6, { 108,101,102,116,58,32,0 } };
tn_str * t_2 = f__p_client_marks(((v0 - (32.0f)) * v2), 1);
static const struct { int32_t len; char d[8]; } s_3 = { 7, { 59,32,116,111,112,58,32,0 } };
tn_str * t_4 = f__p_client_marks(((v1 - (14.0f)) * v2), 1);
static const struct { int32_t len; char d[10]; } s_5 = { 9, { 59,32,119,105,100,116,104,58,32,0 } };
tn_str * t_6 = f__p_client_marks(((64.0f) * v2), 1);
static const struct { int32_t len; char d[2]; } s_7 = { 1, { 59,0 } };
tn_str * t_8 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_1), t_2, ((tn_str *)&s_3), t_4, ((tn_str *)&s_5), t_6, ((tn_str *)&s_7) }, 7);
return t_8;
}
static tn_str * f_button_client_marks(float v0, float v1, float v2, float v3, float v4) {
tn_str * t_1 = f__rect_client_marks(v0, v1, v2, v3, v4, 1);
return t_1;
}
static tn_arr * f_flag_client_marks(float v0, float v1, float v2, S_vec3 v3) {
tn_str * v4;
float t_1 = v3.f0;
int32_t t_2 = f__byte_client_marks(t_1);
float t_3 = v3.f1;
int32_t t_4 = f__byte_client_marks(t_3);
float t_5 = v3.f2;
int32_t t_6 = f__byte_client_marks(t_5);
tn_str * t_7 = f__rgb_client_marks(t_2, t_4, t_6);
v4 = t_7;
tn_str * t_8 = f__rect_client_marks((v0 - (1.0f)), (v1 - (26.0f)), (2.0f), (26.0f), v2, 1);
static const struct { int32_t len; char d[49]; } s_9 = { 48, { 32,98,97,99,107,103,114,111,117,110,100,45,99,111,108,111,114,58,32,35,102,53,102,53,101,98,59,32,98,111,114,100,101,114,58,32,49,112,120,32,35,49,52,50,51,51,50,59,0 } };
tn_str * t_10 = tn_concat(t_8, ((tn_str *)&s_9));
tn_str * t_11 = f__rect_client_marks((v0 + (1.0f)), (v1 - (25.0f)), (19.0f), (13.0f), v2, 1);
static const struct { int32_t len; char d[20]; } s_12 = { 19, { 32,98,97,99,107,103,114,111,117,110,100,45,99,111,108,111,114,58,32,0 } };
static const struct { int32_t len; char d[41]; } s_13 = { 40, { 59,32,98,111,114,100,101,114,58,32,49,112,120,32,119,104,105,116,101,59,32,98,111,114,100,101,114,45,114,97,100,105,117,115,58,32,50,112,120,59,0 } };
tn_str * t_14 = tn_concat_n((tn_str *[]){ t_11, ((tn_str *)&s_12), v4, ((tn_str *)&s_13) }, 4);
#if __SIZEOF_POINTER__ == 8
tn_arr * t_15 = tn_arr_new(2, 8, 41288728611);
#else
tn_arr * t_15 = tn_arr_new(2, 4, 41288728611);
#endif
((tn_str * *)t_15->p)[0] = t_10;
((tn_str * *)t_15->p)[1] = t_14;
return t_15;
}
static tn_arr * f_strokes_client_marks(tn_arr * v0, float v1, S_vec3 v2) {
tn_arr * v3;
int32_t v4;
int32_t v5;
int32_t v6;
uint8_t v7;
float v8;
float v9;
float v10;
float v11;
float v12;
tn_str * v13;
float v14;
tn_str * v15;
tn_str * v16;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_1 = tn_arr_new(0, 8, 41288728617);
#else
tn_arr * t_1 = tn_arr_new(0, 4, 41288728617);
#endif
v3 = t_1;
tn_side sv0; tn_side_enter(&sv0);
char *m_2 = tn_mark();
int64_t dr_3 = tn_del_in();
{
for (v4 = 0; v4 < 2; v4++) { tn_release(m_2); tn_del_round(dr_3);
int32_t t_4 = v0->len;
int32_t t_5 = (t_4 / 8);
tn_side sv1; tn_side_enter(&sv1);
char *m_6 = tn_mark();
int64_t dr_7 = tn_del_in();
{
for (v5 = 0; v5 < t_5; v5++) { tn_release(m_6); tn_del_round(dr_7);
v6 = (v5 * 8);
int64_t t_8 = ((int64_t)v6 + (int64_t)7);
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v0->len, 0)) tn_panic(1, 41288728621, t_8, v0->len);
float t_9 = ((float *)v0->p)[t_8];
v7 = (t_9 != (0.0f));
if ((v7 == (v4 == 0))) {
int64_t t_10 = ((int64_t)v6 + (int64_t)2);
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v0->len, 0)) tn_panic(1, 41288728623, t_10, v0->len);
float t_11 = ((float *)v0->p)[t_10];
int64_t t_12 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v0->len, 0)) tn_panic(1, 41288728623, t_12, v0->len);
float t_13 = ((float *)v0->p)[t_12];
v8 = ((t_11 - t_13) * v1);
int64_t t_14 = ((int64_t)v6 + (int64_t)3);
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v0->len, 0)) tn_panic(1, 41288728624, t_14, v0->len);
float t_15 = ((float *)v0->p)[t_14];
int64_t t_16 = ((int64_t)v6 + (int64_t)1);
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v0->len, 0)) tn_panic(1, 41288728624, t_16, v0->len);
float t_17 = ((float *)v0->p)[t_16];
v9 = ((t_15 - t_17) * v1);
int64_t t_18 = ((int64_t)v6 + (int64_t)4);
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v0->len, 0)) tn_panic(1, 41288728625, t_18, v0->len);
float t_19 = ((float *)v0->p)[t_18];
v10 = (t_19 * v1);
int64_t t_20 = ((int64_t)v6 + (int64_t)5);
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)v0->len, 0)) tn_panic(1, 41288728626, t_20, v0->len);
float t_21 = ((float *)v0->p)[t_20];
v11 = ((0.35f) + ((0.65f) * t_21));
v12 = ((1.0f) - v11);
tn_str * t_22;
uint8_t t_23 = v7;
switch (t_23) {
case INT64_C(1):
{
tn_str * t_24 = f__rgb_client_marks(18, 31, 46);
t_22 = t_24;
break;
}
default: {
float t_25 = v2.f0;
int32_t t_26 = f__byte_client_marks((v11 + (v12 * t_25)));
float t_27 = v2.f1;
int32_t t_28 = f__byte_client_marks((v11 + (v12 * t_27)));
float t_29 = v2.f2;
int32_t t_30 = f__byte_client_marks((v11 + (v12 * t_29)));
tn_str * t_31 = f__rgb_client_marks(t_26, t_28, t_30);
t_22 = t_31;
break;
}
}
v13 = t_22;
float t_32;
uint8_t t_33 = v7;
switch (t_33) {
case INT64_C(1):
{
t_32 = (0.0f);
break;
}
default: {
t_32 = (v10 * (0.5f));
break;
}
}
v14 = t_32;
static const struct { int32_t len; char d[7]; } s_34 = { 6, { 108,101,102,116,58,32,0 } };
int64_t t_35 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)v0->len, 0)) tn_panic(1, 41288728630, t_35, v0->len);
float t_36 = ((float *)v0->p)[t_35];
tn_str * t_37 = f__p_client_marks((t_36 * v1), 1);
static const struct { int32_t len; char d[8]; } s_38 = { 7, { 59,32,116,111,112,58,32,0 } };
int64_t t_39 = ((int64_t)v6 + (int64_t)1);
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)v0->len, 0)) tn_panic(1, 41288728630, t_39, v0->len);
float t_40 = ((float *)v0->p)[t_39];
tn_str * t_41 = f__p_client_marks((t_40 * v1), 1);
static const struct { int32_t len; char d[10]; } s_42 = { 9, { 59,32,119,105,100,116,104,58,32,0 } };
float t_43 = f__far_client_marks(v8, v9);
float t_44 = tn_max_f32((0.5f), t_43);
tn_str * t_45 = f__p_client_marks(t_44, 1);
static const struct { int32_t len; char d[11]; } s_46 = { 10, { 59,32,104,101,105,103,104,116,58,32,0 } };
tn_str * t_47 = f__p_client_marks(v10, 1);
static const struct { int32_t len; char d[2]; } s_48 = { 1, { 59,0 } };
tn_str * t_49 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_34), t_37, ((tn_str *)&s_38), t_41, ((tn_str *)&s_42), t_45, ((tn_str *)&s_46), t_47, ((tn_str *)&s_48) }, 9);
v15 = t_49;
float t_50 = f__turn_client_marks(v8, v9);
tn_str * t_51 = f_fixed_places(((double)t_50), 2);
v16 = t_51;
static const struct { int32_t len; char d[14]; } s_52 = { 13, { 32,109,97,114,103,105,110,45,116,111,112,58,32,0 } };
tn_str * t_53 = f__p_client_marks(((- v10) * (0.5f)), 1);
static const struct { int32_t len; char d[18]; } s_54 = { 17, { 59,32,98,111,114,100,101,114,45,114,97,100,105,117,115,58,32,0 } };
tn_str * t_55 = f__p_client_marks(v14, 1);
static const struct { int32_t len; char d[21]; } s_56 = { 20, { 59,32,98,97,99,107,103,114,111,117,110,100,45,99,111,108,111,114,58,32,0 } };
static const struct { int32_t len; char d[12]; } s_57 = { 11, { 59,32,111,112,97,99,105,116,121,58,32,0 } };
int64_t t_58 = ((int64_t)v6 + (int64_t)6);
if (__builtin_expect((uint64_t)t_58 >= (uint64_t)v0->len, 0)) tn_panic(1, 41288728632, t_58, v0->len);
float t_59 = ((float *)v0->p)[t_58];
tn_str * t_60 = f_fixed_places(((double)t_59), 3);
static const struct { int32_t len; char d[21]; } s_61 = { 20, { 59,32,116,114,97,110,115,102,111,114,109,58,32,114,111,116,97,116,101,40,0 } };
static const struct { int32_t len; char d[6]; } s_62 = { 5, { 100,101,103,41,59,0 } };
tn_str * t_63 = tn_concat_n((tn_str *[]){ v15, ((tn_str *)&s_52), t_53, ((tn_str *)&s_54), t_55, ((tn_str *)&s_56), v13, ((tn_str *)&s_57), t_60, ((tn_str *)&s_61), v16, ((tn_str *)&s_62) }, 12);
tn_str * t_64 = tn_keep_str(t_63, &sv0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 8, &sv0);
#else
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 4, &sv0);
#endif
((tn_str * *)v3->p)[v3->len++] = t_64;
}
}
tn_release(m_6); tn_del_round(dr_7);
}
tn_side_exit(&sv1); tn_del_out(dr_7);
}
tn_release(m_2); tn_del_round(dr_3);
}
tn_side_exit(&sv0); tn_del_out(dr_3);
return v3;
}
static tn_str * f_ring_client_marks(float v0, float v1, float v2, uint8_t v3) {
tn_str * v4;
tn_str * v5;
tn_str * t_1;
uint8_t t_2 = v3;
switch (t_2) {
case INT64_C(1):
{
static const struct { int32_t len; char d[10]; } s_3 = { 9, { 35,54,52,101,98,102,102,102,102,0 } };
t_1 = ((tn_str *)&s_3);
break;
}
default: {
static const struct { int32_t len; char d[10]; } s_4 = { 9, { 35,102,102,102,53,97,97,102,102,0 } };
t_1 = ((tn_str *)&s_4);
break;
}
}
v4 = t_1;
tn_str * t_5;
uint8_t t_6 = v3;
switch (t_6) {
case INT64_C(1):
{
static const struct { int32_t len; char d[10]; } s_7 = { 9, { 35,52,54,100,99,102,102,52,48,0 } };
t_5 = ((tn_str *)&s_7);
break;
}
default: {
static const struct { int32_t len; char d[10]; } s_8 = { 9, { 35,102,102,101,54,55,56,52,48,0 } };
t_5 = ((tn_str *)&s_8);
break;
}
}
v5 = t_5;
tn_str * t_9 = f__rect_client_marks((v0 - (7.0f)), (v1 - (7.0f)), (14.0f), (14.0f), v2, 1);
static const struct { int32_t len; char d[31]; } s_10 = { 30, { 32,109,97,114,103,105,110,45,116,111,112,58,32,48,112,120,59,32,98,111,114,100,101,114,58,32,50,112,120,32,0 } };
static const struct { int32_t len; char d[18]; } s_11 = { 17, { 59,32,98,111,114,100,101,114,45,114,97,100,105,117,115,58,32,0 } };
tn_str * t_12 = f__p_client_marks(((9.0f) * v2), 1);
static const struct { int32_t len; char d[21]; } s_13 = { 20, { 59,32,98,97,99,107,103,114,111,117,110,100,45,99,111,108,111,114,58,32,0 } };
static const struct { int32_t len; char d[2]; } s_14 = { 1, { 59,0 } };
tn_str * t_15 = tn_concat_n((tn_str *[]){ t_9, ((tn_str *)&s_10), v4, ((tn_str *)&s_11), t_12, ((tn_str *)&s_13), v5, ((tn_str *)&s_14) }, 8);
return t_15;
}
static tn_str * f_sent_client_marks(float v0, float v1, float v2, float v3, float v4, uint8_t v5, uint8_t v6) {
float v7;
float v8;
tn_str * v9;
float t_1 = tn_max_f32((8.0f), (v2 - (204.0f)));
float t_2 = tn_min_f32(t_1, (v0 + (22.0f)));
float t_3 = tn_max_f32((8.0f), t_2);
v7 = t_3;
float t_4 = tn_max_f32((8.0f), (v3 - (94.0f)));
float t_5 = tn_min_f32(t_4, (v1 - (102.0f)));
float t_6 = tn_max_f32((8.0f), t_5);
v8 = t_6;
tn_str * t_7;
uint8_t t_8 = (!v5);
switch (t_8) {
case INT64_C(1):
{
static const struct { int32_t len; char d[8]; } s_9 = { 7, { 35,102,102,57,97,57,48,0 } };
t_7 = ((tn_str *)&s_9);
break;
}
default: {
tn_str * t_10;
uint8_t t_11 = v6;
switch (t_11) {
case INT64_C(1):
{
static const struct { int32_t len; char d[8]; } s_12 = { 7, { 35,56,51,101,53,101,101,0 } };
t_10 = ((tn_str *)&s_12);
break;
}
default: {
static const struct { int32_t len; char d[8]; } s_13 = { 7, { 35,102,102,100,53,56,97,0 } };
t_10 = ((tn_str *)&s_13);
break;
}
}
t_7 = t_10;
break;
}
}
v9 = t_7;
static const struct { int32_t len; char d[7]; } s_14 = { 6, { 108,101,102,116,58,32,0 } };
tn_str * t_15 = f__p_client_marks((v7 * v4), 0);
static const struct { int32_t len; char d[8]; } s_16 = { 7, { 59,32,116,111,112,58,32,0 } };
tn_str * t_17 = f__p_client_marks((v8 * v4), 0);
static const struct { int32_t len; char d[10]; } s_18 = { 9, { 59,32,99,111,108,111,114,58,32,0 } };
static const struct { int32_t len; char d[2]; } s_19 = { 1, { 59,0 } };
tn_str * t_20 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_14), t_15, ((tn_str *)&s_16), t_17, ((tn_str *)&s_18), v9, ((tn_str *)&s_19) }, 7);
return t_20;
}
static tn_str * f_line_client_marks(float v0, float v1, float v2, float v3, float v4) {
float v5;
float v6;
v5 = ((v2 - v0) * v4);
v6 = ((v3 - v1) * v4);
static const struct { int32_t len; char d[7]; } s_1 = { 6, { 108,101,102,116,58,32,0 } };
tn_str * t_2 = f__p_client_marks((v0 * v4), 1);
static const struct { int32_t len; char d[8]; } s_3 = { 7, { 59,32,116,111,112,58,32,0 } };
tn_str * t_4 = f__p_client_marks((v1 * v4), 1);
static const struct { int32_t len; char d[10]; } s_5 = { 9, { 59,32,119,105,100,116,104,58,32,0 } };
float t_6 = f__far_client_marks(v5, v6);
tn_str * t_7 = f__p_client_marks(t_6, 1);
static const struct { int32_t len; char d[21]; } s_8 = { 20, { 59,32,116,114,97,110,115,102,111,114,109,58,32,114,111,116,97,116,101,40,0 } };
float t_9 = f__turn_client_marks(v5, v6);
tn_str * t_10 = f_fixed_places(((double)t_9), 2);
static const struct { int32_t len; char d[6]; } s_11 = { 5, { 100,101,103,41,59,0 } };
tn_str * t_12 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_1), t_2, ((tn_str *)&s_3), t_4, ((tn_str *)&s_5), t_7, ((tn_str *)&s_8), t_10, ((tn_str *)&s_11) }, 9);
return t_12;
}
static tn_str * f_hint_client_marks(float v0, float v1, float v2, float v3, float v4, float v5, uint8_t v6) {
float v7;
uint8_t v8;
uint8_t v9;
float v10;
float v11;
tn_str * v12;
tn_str * v13;
float t_1 = tn_min_f32((320.0f), (v2 * (0.4f)));
v7 = (t_1 * v4);
if (v6) {
static const struct { int32_t len; char d[7]; } s_2 = { 6, { 108,101,102,116,58,32,0 } };
tn_str * t_3 = f__p_client_marks((((v2 * v4) - v7) * (0.5f)), 0);
static const struct { int32_t len; char d[24]; } s_4 = { 23, { 59,32,98,111,116,116,111,109,58,32,53,53,100,112,59,32,119,105,100,116,104,58,32,0 } };
tn_str * t_5 = f__p_client_marks(v7, 0);
static const struct { int32_t len; char d[22]; } s_6 = { 21, { 59,32,116,101,120,116,45,97,108,105,103,110,58,32,99,101,110,116,101,114,59,0 } };
tn_str * t_7 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_2), t_3, ((tn_str *)&s_4), t_5, ((tn_str *)&s_6) }, 5);
return t_7;
}
v8 = ((uint8_t)tn_lt_f32((v2 * (0.5f)), v0));
v9 = ((uint8_t)tn_lt_f32((v3 * (0.5f)), v1));
float t_8;
uint8_t t_9 = v8;
switch (t_9) {
case INT64_C(1):
{
t_8 = (v2 - v0);
break;
}
default: {
t_8 = v0;
break;
}
}
v10 = t_8;
float t_10;
uint8_t t_11 = v9;
switch (t_11) {
case INT64_C(1):
{
t_10 = (v3 - v1);
break;
}
default: {
t_10 = v1;
break;
}
}
v11 = ((t_10 + (8.0f)) * v4);
uint8_t t_12 = (!v9);
if (t_12) {
t_12 = ((uint8_t)tn_lt_f32(v5, ((v3 * v4) * (0.5f))));
}
if (t_12) {
float t_13 = tn_max_f32(v11, v5);
v11 = t_13;
}
tn_str * t_14;
uint8_t t_15 = v8;
switch (t_15) {
case INT64_C(1):
{
static const struct { int32_t len; char d[6]; } s_16 = { 5, { 114,105,103,104,116,0 } };
t_14 = ((tn_str *)&s_16);
break;
}
default: {
static const struct { int32_t len; char d[5]; } s_17 = { 4, { 108,101,102,116,0 } };
t_14 = ((tn_str *)&s_17);
break;
}
}
v12 = t_14;
tn_str * t_18;
uint8_t t_19 = v9;
switch (t_19) {
case INT64_C(1):
{
static const struct { int32_t len; char d[7]; } s_20 = { 6, { 98,111,116,116,111,109,0 } };
t_18 = ((tn_str *)&s_20);
break;
}
default: {
static const struct { int32_t len; char d[4]; } s_21 = { 3, { 116,111,112,0 } };
t_18 = ((tn_str *)&s_21);
break;
}
}
v13 = t_18;
static const struct { int32_t len; char d[3]; } s_22 = { 2, { 58,32,0 } };
tn_str * t_23 = f__p_client_marks(((v10 + (12.0f)) * v4), 0);
static const struct { int32_t len; char d[3]; } s_24 = { 2, { 59,32,0 } };
static const struct { int32_t len; char d[3]; } s_25 = { 2, { 58,32,0 } };
tn_str * t_26 = f__p_client_marks(v11, 0);
static const struct { int32_t len; char d[10]; } s_27 = { 9, { 59,32,119,105,100,116,104,58,32,0 } };
tn_str * t_28 = f__p_client_marks(v7, 0);
static const struct { int32_t len; char d[2]; } s_29 = { 1, { 59,0 } };
tn_str * t_30 = tn_concat_n((tn_str *[]){ v12, ((tn_str *)&s_22), t_23, ((tn_str *)&s_24), v13, ((tn_str *)&s_25), t_26, ((tn_str *)&s_27), t_28, ((tn_str *)&s_29) }, 10);
return t_30;
}
static tn_str * f__fix_headless_report(double v0, int32_t v1, int32_t v2) {
tn_str * t_1 = f_fixed_places(v0, v2);
tn_str * t_2 = f_right(t_1, v1);
return t_2;
}
static tn_str * f__num_headless_report(int64_t v0, int32_t v1) {
tn_str * t_1 = tn_str_int(v0);
tn_str * t_2 = f_right(t_1, v1);
return t_2;
}
static tn_str * f_ways_headless_report(tn_str * v0, tn_arr * v1, tn_arr * v2) {
tn_str * v3;
int64_t t_1 = (int64_t)0;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v2->len, 0)) tn_panic(1, 469762059, t_1, v2->len);
double t_2 = ((double *)v2->p)[t_1];
int64_t t_3 = (int64_t)0;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v1->len, 0)) tn_panic(1, 469762059, t_3, v1->len);
int64_t t_4 = ((int64_t *)v1->p)[t_3];
tn_str * t_5 = f_fixed_places((t_2 / ((double)t_4)), 2);
v3 = t_5;
tn_str * t_6 = f_left_places(v0, 6);
static const struct { int32_t len; char d[2]; } s_7 = { 1, { 32,0 } };
int64_t t_8 = (int64_t)0;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v1->len, 0)) tn_panic(1, 469762060, t_8, v1->len);
int64_t t_9 = ((int64_t *)v1->p)[t_8];
_Alignas(8) char b_10[72];
tn_str * t_11 = tn_str_int_at(b_10, t_9);
static const struct { int32_t len; char d[17]; } s_12 = { 16, { 32,113,117,101,114,105,101,115,58,32,102,111,117,110,100,61,0 } };
int64_t t_13 = (int64_t)1;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v1->len, 0)) tn_panic(1, 469762060, t_13, v1->len);
int64_t t_14 = ((int64_t *)v1->p)[t_13];
_Alignas(8) char b_15[72];
tn_str * t_16 = tn_str_int_at(b_15, t_14);
static const struct { int32_t len; char d[6]; } s_17 = { 5, { 32,97,118,103,61,0 } };
static const struct { int32_t len; char d[9]; } s_18 = { 8, { 32,109,115,32,109,97,120,61,0 } };
int64_t t_19 = (int64_t)1;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v2->len, 0)) tn_panic(1, 469762060, t_19, v2->len);
double t_20 = ((double *)v2->p)[t_19];
tn_str * t_21 = f_fixed_places(t_20, 2);
static const struct { int32_t len; char d[15]; } s_22 = { 14, { 32,109,115,32,119,97,121,112,111,105,110,116,115,61,0 } };
int64_t t_23 = (int64_t)2;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)v1->len, 0)) tn_panic(1, 469762060, t_23, v1->len);
int64_t t_24 = ((int64_t *)v1->p)[t_23];
_Alignas(8) char b_25[72];
tn_str * t_26 = tn_str_int_at(b_25, t_24);
static const struct { int32_t len; char d[9]; } s_27 = { 8, { 32,108,101,110,103,116,104,61,0 } };
int64_t t_28 = (int64_t)2;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)v2->len, 0)) tn_panic(1, 469762060, t_28, v2->len);
double t_29 = ((double *)v2->p)[t_28];
tn_str * t_30 = f_fixed_places(t_29, 0);
tn_str * t_31 = tn_concat_n((tn_str *[]){ t_6, ((tn_str *)&s_7), t_11, ((tn_str *)&s_12), t_16, ((tn_str *)&s_17), v3, ((tn_str *)&s_18), t_21, ((tn_str *)&s_22), t_26, ((tn_str *)&s_27), t_30 }, 13);
return t_31;
}
static tn_str * f_solver(tn_str * v0, tn_arr * v1, tn_arr * v2) {
double v3;
double v4;
double v5;
tn_str * v6;
int64_t t_1 = (int64_t)1;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v2->len, 0)) tn_panic(1, 469762065, t_1, v2->len);
double t_2 = ((double *)v2->p)[t_1];
int64_t t_3 = (int64_t)0;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v1->len, 0)) tn_panic(1, 469762065, t_3, v1->len);
int64_t t_4 = ((int64_t *)v1->p)[t_3];
int64_t t_5 = ((int64_t)INT64_C(1));
int64_t t_6 = t_4 > t_5 ? t_4 : t_5;
v3 = (t_2 / ((double)t_6));
int64_t t_7 = (int64_t)2;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v2->len, 0)) tn_panic(1, 469762066, t_7, v2->len);
double t_8 = ((double *)v2->p)[t_7];
int64_t t_9 = (int64_t)1;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v1->len, 0)) tn_panic(1, 469762066, t_9, v1->len);
int64_t t_10 = ((int64_t *)v1->p)[t_9];
int64_t t_11 = ((int64_t)INT64_C(1));
int64_t t_12 = t_10 > t_11 ? t_10 : t_11;
v4 = (t_8 / ((double)t_12));
int64_t t_13 = (int64_t)1;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v2->len, 0)) tn_panic(1, 469762067, t_13, v2->len);
double t_14 = ((double *)v2->p)[t_13];
int64_t t_15 = (int64_t)2;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v2->len, 0)) tn_panic(1, 469762067, t_15, v2->len);
double t_16 = ((double *)v2->p)[t_15];
int64_t t_17 = (int64_t)0;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)v1->len, 0)) tn_panic(1, 469762067, t_17, v1->len);
int64_t t_18 = ((int64_t *)v1->p)[t_17];
int64_t t_19 = (int64_t)1;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v1->len, 0)) tn_panic(1, 469762067, t_19, v1->len);
int64_t t_20 = ((int64_t *)v1->p)[t_19];
double t_21 = tn_max_f64((1.0), ((double)(t_18 - t_20)));
v5 = ((t_14 - t_16) / t_21);
static const struct { int32_t len; char d[5]; } s_22 = { 4, { 97,118,103,61,0 } };
tn_str * t_23 = f_fixed_places(v3, 3);
static const struct { int32_t len; char d[12]; } s_24 = { 11, { 32,109,115,32,40,102,111,117,110,100,32,0 } };
tn_str * t_25 = f_fixed_places(v4, 3);
static const struct { int32_t len; char d[15]; } s_26 = { 14, { 44,32,117,110,114,101,97,99,104,97,98,108,101,32,0 } };
tn_str * t_27 = f_fixed_places(v5, 3);
static const struct { int32_t len; char d[7]; } s_28 = { 6, { 41,32,109,97,120,61,0 } };
int64_t t_29 = (int64_t)3;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)v2->len, 0)) tn_panic(1, 469762068, t_29, v2->len);
double t_30 = ((double *)v2->p)[t_29];
tn_str * t_31 = f_fixed_places(t_30, 2);
static const struct { int32_t len; char d[4]; } s_32 = { 3, { 32,109,115,0 } };
tn_str * t_33 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_22), t_23, ((tn_str *)&s_24), t_25, ((tn_str *)&s_26), t_27, ((tn_str *)&s_28), t_31, ((tn_str *)&s_32) }, 9);
v6 = t_33;
tn_str * t_34 = f_left_places(v0, 8);
static const struct { int32_t len; char d[8]; } s_35 = { 7, { 32,98,117,105,108,100,32,0 } };
int64_t t_36 = (int64_t)0;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)v2->len, 0)) tn_panic(1, 469762069, t_36, v2->len);
double t_37 = ((double *)v2->p)[t_36];
tn_str * t_38 = f__fix_headless_report(t_37, 7, 1);
static const struct { int32_t len; char d[12]; } s_39 = { 11, { 32,109,115,32,32,102,111,117,110,100,61,0 } };
int64_t t_40 = (int64_t)1;
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)v1->len, 0)) tn_panic(1, 469762069, t_40, v1->len);
int64_t t_41 = ((int64_t *)v1->p)[t_40];
_Alignas(8) char b_42[72];
tn_str * t_43 = tn_str_int_at(b_42, t_41);
static const struct { int32_t len; char d[2]; } s_44 = { 1, { 32,0 } };
static const struct { int32_t len; char d[12]; } s_45 = { 11, { 32,119,97,121,112,111,105,110,116,115,61,0 } };
int64_t t_46 = (int64_t)2;
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)v1->len, 0)) tn_panic(1, 469762069, t_46, v1->len);
int64_t t_47 = ((int64_t *)v1->p)[t_46];
_Alignas(8) char b_48[72];
tn_str * t_49 = tn_str_int_at(b_48, t_47);
static const struct { int32_t len; char d[9]; } s_50 = { 8, { 32,108,101,110,103,116,104,61,0 } };
int64_t t_51 = (int64_t)4;
if (__builtin_expect((uint64_t)t_51 >= (uint64_t)v2->len, 0)) tn_panic(1, 469762069, t_51, v2->len);
double t_52 = ((double *)v2->p)[t_51];
tn_str * t_53 = f_fixed_places(t_52, 0);
static const struct { int32_t len; char d[18]; } s_54 = { 17, { 32,32,40,109,101,115,104,32,97,110,115,119,101,114,101,100,32,0 } };
int64_t t_55 = (int64_t)3;
if (__builtin_expect((uint64_t)t_55 >= (uint64_t)v1->len, 0)) tn_panic(1, 469762069, t_55, v1->len);
int64_t t_56 = ((int64_t *)v1->p)[t_55];
_Alignas(8) char b_57[72];
tn_str * t_58 = tn_str_int_at(b_57, t_56);
static const struct { int32_t len; char d[13]; } s_59 = { 12, { 44,32,102,101,108,108,32,98,97,99,107,32,0 } };
int64_t t_60 = (int64_t)4;
if (__builtin_expect((uint64_t)t_60 >= (uint64_t)v1->len, 0)) tn_panic(1, 469762069, t_60, v1->len);
int64_t t_61 = ((int64_t *)v1->p)[t_60];
_Alignas(8) char b_62[72];
tn_str * t_63 = tn_str_int_at(b_62, t_61);
static const struct { int32_t len; char d[2]; } s_64 = { 1, { 41,0 } };
tn_str * t_65 = tn_concat_n((tn_str *[]){ t_34, ((tn_str *)&s_35), t_38, ((tn_str *)&s_39), t_43, ((tn_str *)&s_44), v6, ((tn_str *)&s_45), t_49, ((tn_str *)&s_50), t_53, ((tn_str *)&s_54), t_58, ((tn_str *)&s_59), t_63, ((tn_str *)&s_64) }, 16);
return t_65;
}
static inline int32_t f_row_headless_report(double v0) {
int32_t v1;
{
for (v1 = 0; v1 < 8; v1++) { 
S_0globals * t_1 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_2 = t_1->f15;
int64_t t_3 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_2->len, 0)) tn_panic(1, 469762077, t_3, t_2->len);
double t_4 = ((double *)t_2->p)[t_3];
if (((uint8_t)tn_lt_f64(v0, t_4))) {
return v1;
}
}

}

return 8;
}
static tn_str * f_rows_headless_report(tn_arr * v0, tn_arr * v1) {
tn_str * v2;
double v3;
int32_t v4;
int64_t v5;
double v6;
double v7;
tn_str * v8;
tn_str * v9;
int own2 = 0;
static const struct { int32_t len; char d[106]; } s_1 = { 105, { 80,101,114,32,49,54,120,49,54,32,116,105,108,101,44,32,112,97,116,104,115,32,105,110,115,105,100,101,32,116,104,101,32,116,105,108,101,32,40,98,108,111,99,107,101,100,32,115,116,114,97,105,103,104,116,32,108,105,110,101,41,58,32,114,101,99,116,97,110,103,108,101,115,47,99,101,108,108,32,45,62,32,97,118,103,32,117,115,32,103,114,105,100,32,118,115,32,110,97,118,109,101,115,104,10,0 } };
v2 = ((tn_str *)&s_1);
own2 = 0;
v3 = (0.0);
int64_t l_2 = v0->len; void *d_2 = (void *)v0->p;
int64_t l_3 = v1->len; void *d_3 = (void *)v1->p;
tn_side sv0; tn_side_enter(&sv0);
char *m_4 = tn_mark();
int64_t dr_5 = tn_del_in();
int64_t t_6 = INT64_C(0) * 2;
int64_t t_7 = 1;
int64_t t_8 = t_6 + t_7;
int64_t t_9 = INT64_C(0) * 2;
int64_t t_10 = INT64_C(0) * 2;
int64_t t_11 = INT64_C(0) * 2;
int64_t t_12 = INT64_C(0) * 2;
if (__builtin_expect_with_probability(tn_fits(t_8, (int64_t)(0) * 2, ((int64_t)(9) - 1) * 2 + 1, l_2) && tn_fits(t_9, (int64_t)(0) * 2, ((int64_t)(9) - 1) * 2 + 1, l_3) && tn_fits(t_10, (int64_t)(0) * 2, ((int64_t)(9) - 1) * 2 + 1, l_2) && tn_fits(t_11, (int64_t)(0) * 2, ((int64_t)(9) - 1) * 2 + 1, l_2) && tn_fits(t_12, (int64_t)(0) * 2, ((int64_t)(9) - 1) * 2 + 1, l_3), 1, 1.0)) {
for (v4 = 0; v4 < 9; v4++) { tn_release(m_4); tn_del_round(dr_5);
int64_t t_13 = ((int64_t *)d_2)[(((int64_t)v4 * (int64_t)2) + (int64_t)1)];
v5 = t_13;
double t_14;
uint8_t t_15 = (v5 > INT64_C(0));
switch (t_15) {
case INT64_C(1):
{
double t_16 = ((double *)d_3)[((int64_t)v4 * (int64_t)2)];
t_14 = (((1000.0) * t_16) / ((double)v5));
break;
}
default: {
t_14 = (0.0);
break;
}
}
v6 = t_14;
double t_17;
uint8_t t_18 = (v5 > INT64_C(0));
switch (t_18) {
case INT64_C(1):
{
int64_t t_19 = (((int64_t)v4 * (int64_t)2) + (int64_t)1);
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)l_3, 0)) tn_panic(1, 469762089, t_19, l_3);
double t_20 = ((double *)d_3)[t_19];
t_17 = (((1000.0) * t_20) / ((double)v5));
break;
}
default: {
t_17 = (0.0);
break;
}
}
v7 = t_17;
int64_t t_21 = ((int64_t *)d_2)[((int64_t)v4 * (int64_t)2)];
if ((t_21 > INT64_C(0))) {
static const struct { int32_t len; char d[9]; } s_22 = { 8, { 32,32,114,97,116,105,111,32,0 } };
tn_str * t_23 = f_fixed_places(v3, 2);
static const struct { int32_t len; char d[2]; } s_24 = { 1, { 45,0 } };
S_0globals * t_25 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_26 = t_25->f15;
int64_t t_27 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)t_26->len, 0)) tn_panic(1, 469762091, t_27, t_26->len);
double t_28 = ((double *)t_26->p)[t_27];
double t_29 = tn_min_f64((1.0), t_28);
tn_str * t_30 = f_fixed_places(t_29, 2);
static const struct { int32_t len; char d[3]; } s_31 = { 2, { 58,32,0 } };
int64_t t_32 = ((int64_t *)d_2)[((int64_t)v4 * (int64_t)2)];
tn_str * t_33 = f__num_headless_report(t_32, 4);
static const struct { int32_t len; char d[9]; } s_34 = { 8, { 32,116,105,108,101,115,44,32,0 } };
tn_str * t_35 = f__num_headless_report(v5, 5);
static const struct { int32_t len; char d[9]; } s_36 = { 8, { 32,113,117,101,114,105,101,115,0 } };
tn_str * t_37 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_22), t_23, ((tn_str *)&s_24), t_30, ((tn_str *)&s_31), t_33, ((tn_str *)&s_34), t_35, ((tn_str *)&s_36) }, 9);
v8 = t_37;
tn_str * t_38;
int64_t t_39 = (((int64_t)v4 * (int64_t)2) + (int64_t)1);
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)l_3, 0)) tn_panic(1, 469762092, t_39, l_3);
double t_40 = ((double *)d_3)[t_39];
double t_41 = ((double *)d_3)[((int64_t)v4 * (int64_t)2)];
uint8_t t_42 = ((uint8_t)tn_lt_f64(t_40, t_41));
switch (t_42) {
case INT64_C(1):
{
static const struct { int32_t len; char d[8]; } s_43 = { 7, { 110,97,118,109,101,115,104,0 } };
t_38 = ((tn_str *)&s_43);
break;
}
default: {
static const struct { int32_t len; char d[5]; } s_44 = { 4, { 103,114,105,100,0 } };
t_38 = ((tn_str *)&s_44);
break;
}
}
v9 = t_38;
static const struct { int32_t len; char d[8]; } s_45 = { 7, { 32,32,103,114,105,100,32,0 } };
tn_str * t_46 = f__fix_headless_report(v6, 7, 2);
static const struct { int32_t len; char d[14]; } s_47 = { 13, { 32,117,115,32,32,110,97,118,109,101,115,104,32,0 } };
tn_str * t_48 = f__fix_headless_report(v7, 7, 2);
static const struct { int32_t len; char d[9]; } s_49 = { 8, { 32,117,115,32,32,45,62,32,0 } };
static const struct { int32_t len; char d[2]; } s_50 = { 1, { 10,0 } };
v2 = tn_append_in(v2, own2, v8, &sv0); own2 = 1;
v2 = tn_append_in(v2, own2, ((tn_str *)&s_45), &sv0); own2 = 1;
v2 = tn_append_in(v2, own2, t_46, &sv0); own2 = 1;
v2 = tn_append_in(v2, own2, ((tn_str *)&s_47), &sv0); own2 = 1;
v2 = tn_append_in(v2, own2, t_48, &sv0); own2 = 1;
v2 = tn_append_in(v2, own2, ((tn_str *)&s_49), &sv0); own2 = 1;
v2 = tn_append_in(v2, own2, v9, &sv0); own2 = 1;
v2 = tn_append_in(v2, own2, ((tn_str *)&s_50), &sv0); own2 = 1;
}
S_0globals * t_51 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_52 = t_51->f15;
int64_t t_53 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_53 >= (uint64_t)t_52->len, 0)) tn_panic(1, 469762095, t_53, t_52->len);
double t_54 = ((double *)t_52->p)[t_53];
v3 = t_54;
}
} else {
for (v4 = 0; v4 < 9; v4++) { tn_release(m_4); tn_del_round(dr_5);
int64_t t_55 = (((int64_t)v4 * (int64_t)2) + (int64_t)1);
if (__builtin_expect((uint64_t)t_55 >= (uint64_t)l_2, 0)) tn_panic(1, 469762087, t_55, l_2);
int64_t t_56 = ((int64_t *)d_2)[t_55];
v5 = t_56;
double t_57;
uint8_t t_58 = (v5 > INT64_C(0));
switch (t_58) {
case INT64_C(1):
{
int64_t t_59 = ((int64_t)v4 * (int64_t)2);
if (__builtin_expect((uint64_t)t_59 >= (uint64_t)l_3, 0)) tn_panic(1, 469762088, t_59, l_3);
double t_60 = ((double *)d_3)[t_59];
t_57 = (((1000.0) * t_60) / ((double)v5));
break;
}
default: {
t_57 = (0.0);
break;
}
}
v6 = t_57;
double t_61;
uint8_t t_62 = (v5 > INT64_C(0));
switch (t_62) {
case INT64_C(1):
{
int64_t t_63 = (((int64_t)v4 * (int64_t)2) + (int64_t)1);
if (__builtin_expect((uint64_t)t_63 >= (uint64_t)l_3, 0)) tn_panic(1, 469762089, t_63, l_3);
double t_64 = ((double *)d_3)[t_63];
t_61 = (((1000.0) * t_64) / ((double)v5));
break;
}
default: {
t_61 = (0.0);
break;
}
}
v7 = t_61;
int64_t t_65 = ((int64_t)v4 * (int64_t)2);
if (__builtin_expect((uint64_t)t_65 >= (uint64_t)l_2, 0)) tn_panic(1, 469762090, t_65, l_2);
int64_t t_66 = ((int64_t *)d_2)[t_65];
if ((t_66 > INT64_C(0))) {
static const struct { int32_t len; char d[9]; } s_67 = { 8, { 32,32,114,97,116,105,111,32,0 } };
tn_str * t_68 = f_fixed_places(v3, 2);
static const struct { int32_t len; char d[2]; } s_69 = { 1, { 45,0 } };
S_0globals * t_70 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_71 = t_70->f15;
int64_t t_72 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_72 >= (uint64_t)t_71->len, 0)) tn_panic(1, 469762091, t_72, t_71->len);
double t_73 = ((double *)t_71->p)[t_72];
double t_74 = tn_min_f64((1.0), t_73);
tn_str * t_75 = f_fixed_places(t_74, 2);
static const struct { int32_t len; char d[3]; } s_76 = { 2, { 58,32,0 } };
int64_t t_77 = ((int64_t)v4 * (int64_t)2);
if (__builtin_expect((uint64_t)t_77 >= (uint64_t)l_2, 0)) tn_panic(1, 469762091, t_77, l_2);
int64_t t_78 = ((int64_t *)d_2)[t_77];
tn_str * t_79 = f__num_headless_report(t_78, 4);
static const struct { int32_t len; char d[9]; } s_80 = { 8, { 32,116,105,108,101,115,44,32,0 } };
tn_str * t_81 = f__num_headless_report(v5, 5);
static const struct { int32_t len; char d[9]; } s_82 = { 8, { 32,113,117,101,114,105,101,115,0 } };
tn_str * t_83 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_67), t_68, ((tn_str *)&s_69), t_75, ((tn_str *)&s_76), t_79, ((tn_str *)&s_80), t_81, ((tn_str *)&s_82) }, 9);
v8 = t_83;
tn_str * t_84;
int64_t t_85 = (((int64_t)v4 * (int64_t)2) + (int64_t)1);
if (__builtin_expect((uint64_t)t_85 >= (uint64_t)l_3, 0)) tn_panic(1, 469762092, t_85, l_3);
double t_86 = ((double *)d_3)[t_85];
int64_t t_87 = ((int64_t)v4 * (int64_t)2);
if (__builtin_expect((uint64_t)t_87 >= (uint64_t)l_3, 0)) tn_panic(1, 469762092, t_87, l_3);
double t_88 = ((double *)d_3)[t_87];
uint8_t t_89 = ((uint8_t)tn_lt_f64(t_86, t_88));
switch (t_89) {
case INT64_C(1):
{
static const struct { int32_t len; char d[8]; } s_90 = { 7, { 110,97,118,109,101,115,104,0 } };
t_84 = ((tn_str *)&s_90);
break;
}
default: {
static const struct { int32_t len; char d[5]; } s_91 = { 4, { 103,114,105,100,0 } };
t_84 = ((tn_str *)&s_91);
break;
}
}
v9 = t_84;
static const struct { int32_t len; char d[8]; } s_92 = { 7, { 32,32,103,114,105,100,32,0 } };
tn_str * t_93 = f__fix_headless_report(v6, 7, 2);
static const struct { int32_t len; char d[14]; } s_94 = { 13, { 32,117,115,32,32,110,97,118,109,101,115,104,32,0 } };
tn_str * t_95 = f__fix_headless_report(v7, 7, 2);
static const struct { int32_t len; char d[9]; } s_96 = { 8, { 32,117,115,32,32,45,62,32,0 } };
static const struct { int32_t len; char d[2]; } s_97 = { 1, { 10,0 } };
v2 = tn_append_in(v2, own2, v8, &sv0); own2 = 1;
v2 = tn_append_in(v2, own2, ((tn_str *)&s_92), &sv0); own2 = 1;
v2 = tn_append_in(v2, own2, t_93, &sv0); own2 = 1;
v2 = tn_append_in(v2, own2, ((tn_str *)&s_94), &sv0); own2 = 1;
v2 = tn_append_in(v2, own2, t_95, &sv0); own2 = 1;
v2 = tn_append_in(v2, own2, ((tn_str *)&s_96), &sv0); own2 = 1;
v2 = tn_append_in(v2, own2, v9, &sv0); own2 = 1;
v2 = tn_append_in(v2, own2, ((tn_str *)&s_97), &sv0); own2 = 1;
}
S_0globals * t_98 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_99 = t_98->f15;
int64_t t_100 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_100 >= (uint64_t)t_99->len, 0)) tn_panic(1, 469762095, t_100, t_99->len);
double t_101 = ((double *)t_99->p)[t_100];
v3 = t_101;
}
tn_release(m_4); tn_del_round(dr_5);
}
tn_side_exit(&sv0); tn_del_out(dr_5);
own2 = 0;
return v2;
}
static tn_str * f_profile_headless_report(tn_arr * v0, tn_arr * v1, int64_t v2) {
int64_t v3;
int64_t v4;
tn_arr * v5;
int32_t v6;
int32_t v7;
double v8;
tn_str * v9;
int32_t v10;
double v11;
double v12;
int own9 = 0;
v3 = ((int64_t)INT64_C(0));
tn_arr * t_1 = v1;
int32_t t_2 = t_1->len;
for (int64_t it_1 = 0; it_1 < t_2; it_1++) { 
v4 = ((int64_t *)t_1->p)[it_1];
v3 = (v3 + v4);
}


tn_arr * t_3 = tn_del_arr_new(0, 0, 4, 3724, 469762104);
v5 = t_3;
int32_t t_4 = v1->len;
int32_t t_5 = t_4;
{
for (v6 = 0; v6 < t_5; v6++) { 
tn_del_alive(v5, 0, 469762105);
if (__builtin_expect(v5->len == v5->cap, 0)) tn_grow(v5, 4);
((int32_t *)v5->p)[v5->len++] = v6;
}

}

tn_arr *x_6 = v5;
int64_t n_6 = x_6->len;
int32_t *p_6 = x_6->p;
tn_arr *t_6 = tn_arr_new(n_6, 8, 469762106);
int64_t *o_6 = t_6->p;
struct c_mesh_reduce_164 c_mesh_reduce_164 = { p_6, o_6, v1 };
if (tn_par(w_mesh_reduce_161, &c_mesh_reduce_164, sizeof c_mesh_reduce_164, n_6, 7, 0)) {
} else {
for (int64_t i_6 = 0; i_6 < n_6; i_6++) {
v7 = p_6[i_6];
int64_t t_7 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v1->len, 0)) tn_panic(1, 469762106, t_7, v1->len);
int64_t t_8 = ((int64_t *)v1->p)[t_7];
o_6[i_6] = (- t_8);
}
}
tn_sort_keys(x_6, 4, t_6, 6);
v8 = (((double)v3) / (1000000.0));
static const struct { int32_t len; char d[10]; } s_9 = { 9, { 80,114,111,102,105,108,101,32,40,0 } };
_Alignas(8) char b_10[72];
tn_str * t_11 = tn_str_int_at(b_10, v2);
static const struct { int32_t len; char d[17]; } s_12 = { 16, { 32,116,105,99,107,115,44,32,115,121,115,116,101,109,115,32,0 } };
tn_str * t_13 = f_fixed_places(v8, 0);
static const struct { int32_t len; char d[6]; } s_14 = { 5, { 32,109,115,44,32,0 } };
double t_15;
uint8_t t_16 = (v2 > INT64_C(0));
switch (t_16) {
case INT64_C(1):
{
t_15 = (v8 / ((double)v2));
break;
}
default: {
t_15 = (0.0);
break;
}
}
tn_str * t_17 = f_fixed_places(t_15, 3);
static const struct { int32_t len; char d[12]; } s_18 = { 11, { 32,109,115,47,116,105,99,107,41,58,10,0 } };
tn_str * t_19 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_9), t_11, ((tn_str *)&s_12), t_13, ((tn_str *)&s_14), t_17, ((tn_str *)&s_18) }, 7);
v9 = t_19;
own9 = 0;
tn_arr * t_20 = v5;
int32_t t_21 = t_20->len;
int64_t l_22 = v1->len; void *d_22 = (void *)v1->p;
int64_t l_23 = v0->len; void *d_23 = (void *)v0->p;
tn_side sv0; tn_side_enter(&sv0);
char *m_24 = tn_mark();
int64_t dr_25 = tn_del_in();
for (int64_t it_20 = 0; it_20 < t_21; it_20++) { tn_release(m_24); tn_del_round(dr_25);
v10 = ((int32_t *)t_20->p)[it_20];
int64_t t_26 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)l_22, 0)) tn_panic(1, 469762110, t_26, l_22);
int64_t t_27 = ((int64_t *)d_22)[t_26];
if (((t_27 * INT64_C(200)) >= v3)) {
int64_t t_28 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)l_22, 0)) tn_panic(1, 469762111, t_28, l_22);
int64_t t_29 = ((int64_t *)d_22)[t_28];
v11 = (((double)t_29) / (1000000.0));
double t_30;
uint8_t t_31 = (v3 > INT64_C(0));
switch (t_31) {
case INT64_C(1):
{
int64_t t_32 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)l_22, 0)) tn_panic(1, 469762112, t_32, l_22);
int64_t t_33 = ((int64_t *)d_22)[t_32];
t_30 = (((100.0) * ((double)t_33)) / ((double)v3));
break;
}
default: {
t_30 = (0.0);
break;
}
}
v12 = t_30;
static const struct { int32_t len; char d[3]; } s_34 = { 2, { 32,32,0 } };
int64_t t_35 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)l_23, 0)) tn_panic(1, 469762113, t_35, l_23);
tn_str * t_36 = ((tn_str * *)d_23)[t_35];
tn_str * t_37 = f_left_places(t_36, 16);
static const struct { int32_t len; char d[2]; } s_38 = { 1, { 32,0 } };
tn_str * t_39 = f__fix_headless_report(v11, 8, 0);
static const struct { int32_t len; char d[6]; } s_40 = { 5, { 32,109,115,32,32,0 } };
int64_t t_41 = ((int64_t)INT64_C(1));
int64_t t_42 = v2 > t_41 ? v2 : t_41;
tn_str * t_43 = f__fix_headless_report((v11 / ((double)t_42)), 6, 3);
static const struct { int32_t len; char d[11]; } s_44 = { 10, { 32,109,115,47,116,105,99,107,32,32,0 } };
tn_str * t_45 = f__fix_headless_report(v12, 5, 1);
static const struct { int32_t len; char d[3]; } s_46 = { 2, { 37,10,0 } };
v9 = tn_append_in(v9, own9, ((tn_str *)&s_34), &sv0); own9 = 1;
v9 = tn_append_in(v9, own9, t_37, &sv0); own9 = 1;
v9 = tn_append_in(v9, own9, ((tn_str *)&s_38), &sv0); own9 = 1;
v9 = tn_append_in(v9, own9, t_39, &sv0); own9 = 1;
v9 = tn_append_in(v9, own9, ((tn_str *)&s_40), &sv0); own9 = 1;
v9 = tn_append_in(v9, own9, t_43, &sv0); own9 = 1;
v9 = tn_append_in(v9, own9, ((tn_str *)&s_44), &sv0); own9 = 1;
v9 = tn_append_in(v9, own9, t_45, &sv0); own9 = 1;
v9 = tn_append_in(v9, own9, ((tn_str *)&s_46), &sv0); own9 = 1;
}
}
tn_release(m_24); tn_del_round(dr_25);
tn_side_exit(&sv0); tn_del_out(dr_25);
own9 = 0;
return v9;
}
static tn_str * f_group(tn_str * v0, uint8_t v1, tn_arr * v2, double v3) {
tn_str * v4;
double v5;
tn_str * v6;
tn_str * v7;
tn_str * v8;
tn_str * t_1;
uint8_t t_2 = v1;
switch (t_2) {
case INT64_C(1):
{
static const struct { int32_t len; char d[8]; } s_3 = { 7, { 32,112,108,97,110,101,116,0 } };
t_1 = ((tn_str *)&s_3);
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_4 = { 0, { 0 } };
t_1 = ((tn_str *)&s_4);
break;
}
}
v4 = t_1;
int64_t t_5 = (int64_t)5;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v2->len, 0)) tn_panic(1, 469762123, t_5, v2->len);
int64_t t_6 = ((int64_t *)v2->p)[t_5];
v5 = (((double)t_6) / (1000000.0));
int64_t t_7 = (int64_t)3;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v2->len, 0)) tn_panic(1, 469762124, t_7, v2->len);
int64_t t_8 = ((int64_t *)v2->p)[t_7];
_Alignas(8) char b_9[72];
tn_str * t_10 = tn_str_int_at(b_9, t_8);
static const struct { int32_t len; char d[8]; } s_11 = { 7, { 32,116,105,99,107,115,32,0 } };
tn_str * t_12 = f_fixed_places(v3, 0);
static const struct { int32_t len; char d[7]; } s_13 = { 6, { 32,109,115,32,61,32,0 } };
int64_t t_14 = (int64_t)3;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v2->len, 0)) tn_panic(1, 469762124, t_14, v2->len);
int64_t t_15 = ((int64_t *)v2->p)[t_14];
tn_str * t_16 = f_fixed_places((((double)t_15) / (v3 / (1000.0))), 0);
static const struct { int32_t len; char d[9]; } s_17 = { 8, { 32,116,105,99,107,115,47,115,0 } };
tn_str * t_18 = tn_concat_n((tn_str *[]){ t_10, ((tn_str *)&s_11), t_12, ((tn_str *)&s_13), t_16, ((tn_str *)&s_17) }, 6);
v6 = t_18;
static const struct { int32_t len; char d[12]; } s_19 = { 11, { 112,97,116,104,32,116,111,116,97,108,32,0 } };
tn_str * t_20 = f_fixed_places(v5, 0);
static const struct { int32_t len; char d[6]; } s_21 = { 5, { 32,109,115,44,32,0 } };
int64_t t_22 = (int64_t)3;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)v2->len, 0)) tn_panic(1, 469762125, t_22, v2->len);
int64_t t_23 = ((int64_t *)v2->p)[t_22];
tn_str * t_24 = f_fixed_places((v5 / ((double)t_23)), 3);
static const struct { int32_t len; char d[22]; } s_25 = { 21, { 32,109,115,47,116,105,99,107,44,32,119,111,114,115,116,32,116,105,99,107,32,0 } };
int64_t t_26 = (int64_t)6;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)v2->len, 0)) tn_panic(1, 469762125, t_26, v2->len);
int64_t t_27 = ((int64_t *)v2->p)[t_26];
tn_str * t_28 = f_fixed_places((((double)t_27) / (1000000.0)), 1);
static const struct { int32_t len; char d[4]; } s_29 = { 3, { 32,109,115,0 } };
tn_str * t_30 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_19), t_20, ((tn_str *)&s_21), t_24, ((tn_str *)&s_25), t_28, ((tn_str *)&s_29) }, 7);
v7 = t_30;
static const struct { int32_t len; char d[9]; } s_31 = { 8, { 97,114,114,105,118,101,100,32,0 } };
int64_t t_32 = (int64_t)7;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)v2->len, 0)) tn_panic(1, 469762126, t_32, v2->len);
int64_t t_33 = ((int64_t *)v2->p)[t_32];
_Alignas(8) char b_34[72];
tn_str * t_35 = tn_str_int_at(b_34, t_33);
static const struct { int32_t len; char d[2]; } s_36 = { 1, { 47,0 } };
int64_t t_37 = (int64_t)0;
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)v2->len, 0)) tn_panic(1, 469762126, t_37, v2->len);
int64_t t_38 = ((int64_t *)v2->p)[t_37];
_Alignas(8) char b_39[72];
tn_str * t_40 = tn_str_int_at(b_39, t_38);
static const struct { int32_t len; char d[10]; } s_41 = { 9, { 32,40,57,48,37,32,97,116,32,0 } };
double t_42;
int64_t t_43 = (int64_t)8;
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)v2->len, 0)) tn_panic(1, 469762126, t_43, v2->len);
int64_t t_44 = ((int64_t *)v2->p)[t_43];
uint8_t t_45 = (t_44 > INT64_C(0));
switch (t_45) {
case INT64_C(1):
{
int64_t t_46 = (int64_t)8;
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)v2->len, 0)) tn_panic(1, 469762126, t_46, v2->len);
int64_t t_47 = ((int64_t *)v2->p)[t_46];
int64_t t_48 = (int64_t)4;
if (__builtin_expect((uint64_t)t_48 >= (uint64_t)v2->len, 0)) tn_panic(1, 469762126, t_48, v2->len);
int64_t t_49 = ((int64_t *)v2->p)[t_48];
t_42 = (((double)t_47) / ((double)t_49));
break;
}
default: {
t_42 = (-1.0);
break;
}
}
tn_str * t_50 = f_fixed_places(t_42, 0);
static const struct { int32_t len; char d[4]; } s_51 = { 3, { 32,115,41,0 } };
tn_str * t_52 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_31), t_35, ((tn_str *)&s_36), t_40, ((tn_str *)&s_41), t_50, ((tn_str *)&s_51) }, 7);
v8 = t_52;
static const struct { int32_t len; char d[7]; } s_53 = { 6, { 71,114,111,117,112,32,0 } };
int64_t t_54 = (int64_t)0;
if (__builtin_expect((uint64_t)t_54 >= (uint64_t)v2->len, 0)) tn_panic(1, 469762127, t_54, v2->len);
int64_t t_55 = ((int64_t *)v2->p)[t_54];
_Alignas(8) char b_56[72];
tn_str * t_57 = tn_str_int_at(b_56, t_55);
static const struct { int32_t len; char d[4]; } s_58 = { 3, { 32,120,32,0 } };
static const struct { int32_t len; char d[5]; } s_59 = { 4, { 32,111,110,32,0 } };
int64_t t_60 = (int64_t)1;
if (__builtin_expect((uint64_t)t_60 >= (uint64_t)v2->len, 0)) tn_panic(1, 469762127, t_60, v2->len);
int64_t t_61 = ((int64_t *)v2->p)[t_60];
_Alignas(8) char b_62[72];
tn_str * t_63 = tn_str_int_at(b_62, t_61);
static const struct { int32_t len; char d[2]; } s_64 = { 1, { 120,0 } };
int64_t t_65 = (int64_t)2;
if (__builtin_expect((uint64_t)t_65 >= (uint64_t)v2->len, 0)) tn_panic(1, 469762127, t_65, v2->len);
int64_t t_66 = ((int64_t *)v2->p)[t_65];
_Alignas(8) char b_67[72];
tn_str * t_68 = tn_str_int_at(b_67, t_66);
static const struct { int32_t len; char d[3]; } s_69 = { 2, { 58,32,0 } };
static const struct { int32_t len; char d[4]; } s_70 = { 3, { 32,124,32,0 } };
static const struct { int32_t len; char d[4]; } s_71 = { 3, { 32,124,32,0 } };
static const struct { int32_t len; char d[16]; } s_72 = { 15, { 32,124,32,102,105,101,108,100,115,32,112,101,97,107,32,0 } };
int64_t t_73 = (int64_t)9;
if (__builtin_expect((uint64_t)t_73 >= (uint64_t)v2->len, 0)) tn_panic(1, 469762127, t_73, v2->len);
int64_t t_74 = ((int64_t *)v2->p)[t_73];
_Alignas(8) char b_75[72];
tn_str * t_76 = tn_str_int_at(b_75, t_74);
static const struct { int32_t len; char d[3]; } s_77 = { 2, { 44,32,0 } };
int64_t t_78 = (int64_t)10;
if (__builtin_expect((uint64_t)t_78 >= (uint64_t)v2->len, 0)) tn_panic(1, 469762127, t_78, v2->len);
int64_t t_79 = ((int64_t *)v2->p)[t_78];
tn_str * t_80 = f_fixed_places((((double)t_79) / (1048576.0)), 2);
static const struct { int32_t len; char d[4]; } s_81 = { 3, { 32,77,66,0 } };
tn_str * t_82 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_53), t_57, ((tn_str *)&s_58), v0, ((tn_str *)&s_59), t_63, ((tn_str *)&s_64), t_68, v4, ((tn_str *)&s_69), v6, ((tn_str *)&s_70), v7, ((tn_str *)&s_71), v8, ((tn_str *)&s_72), t_76, ((tn_str *)&s_77), t_80, ((tn_str *)&s_81) }, 20);
return t_82;
}
static tn_str * f_player(tn_str * v0, tn_arr * v1, tn_arr * v2) {
tn_str * v3;
int32_t v4;
int own3 = 0;
static const struct { int32_t len; char d[4]; } s_1 = { 3, { 32,124,32,0 } };
tn_str * t_2 = f_left_places(v0, 5);
static const struct { int32_t len; char d[4]; } s_3 = { 3, { 32,117,61,0 } };
int64_t t_4 = (int64_t)0;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v1->len, 0)) tn_panic(1, 469762132, t_4, v1->len);
int64_t t_5 = ((int64_t *)v1->p)[t_4];
tn_str * t_6 = f__num_headless_report(t_5, 3);
static const struct { int32_t len; char d[4]; } s_7 = { 3, { 32,115,61,0 } };
int64_t t_8 = (int64_t)1;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v1->len, 0)) tn_panic(1, 469762132, t_8, v1->len);
int64_t t_9 = ((int64_t *)v1->p)[t_8];
tn_str * t_10 = f__num_headless_report(t_9, 2);
tn_str * t_11 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_1), t_2, ((tn_str *)&s_3), t_6, ((tn_str *)&s_7), t_10 }, 6);
v3 = t_11;
own3 = 0;
int64_t t_12 = (int64_t)2;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v1->len, 0)) tn_panic(1, 469762133, t_12, v1->len);
int64_t t_13 = ((int64_t *)v1->p)[t_12];
if ((t_13 > INT64_C(0))) {
static const struct { int32_t len; char d[4]; } s_14 = { 3, { 32,103,61,0 } };
int64_t t_15 = (int64_t)2;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v1->len, 0)) tn_panic(1, 469762133, t_15, v1->len);
int64_t t_16 = ((int64_t *)v1->p)[t_15];
tn_str * t_17 = f__num_headless_report(t_16, 3);
v3 = tn_append(v3, own3, ((tn_str *)&s_14)); own3 = 1;
v3 = tn_append(v3, own3, t_17); own3 = 1;
}
int32_t t_18 = v2->len;
int32_t t_19 = t_18;
int64_t l_20 = v2->len; void *d_20 = (void *)v2->p;
int64_t l_21 = v1->len; void *d_21 = (void *)v1->p;
int64_t t_22 = 4;
int64_t t_23 = INT64_C(0) + t_22;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t_19, l_20) && tn_fits_int(t_23, 0, t_19) && tn_fits(t_23, 0, t_19, l_21), 1, 1.0)) {
for (v4 = 0; v4 < t_19; v4++) { 
static const struct { int32_t len; char d[2]; } s_24 = { 1, { 32,0 } };
tn_str * t_25 = ((tn_str * *)d_20)[(int64_t)v4];
static const struct { int32_t len; char d[2]; } s_26 = { 1, { 61,0 } };
int64_t t_27 = ((int64_t *)d_21)[((int64_t)4 + (int64_t)v4)];
_Alignas(8) char b_28[72];
tn_str * t_29 = tn_str_int_at(b_28, t_27);
v3 = tn_append(v3, own3, ((tn_str *)&s_24)); own3 = 1;
v3 = tn_append(v3, own3, t_25); own3 = 1;
v3 = tn_append(v3, own3, ((tn_str *)&s_26)); own3 = 1;
v3 = tn_append(v3, own3, t_29); own3 = 1;
}
} else {
for (v4 = 0; v4 < t_19; v4++) { 
static const struct { int32_t len; char d[2]; } s_30 = { 1, { 32,0 } };
int64_t t_31 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)l_20, 0)) tn_panic(1, 469762134, t_31, l_20);
tn_str * t_32 = ((tn_str * *)d_20)[t_31];
static const struct { int32_t len; char d[2]; } s_33 = { 1, { 61,0 } };
int32_t t_34; if (__builtin_expect(__builtin_add_overflow(4, v4, &t_34), 0)) tn_panic(217, 469762134, 0, 0);
int64_t t_35 = (int64_t)t_34;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)l_21, 0)) tn_panic(1, 469762134, t_35, l_21);
int64_t t_36 = ((int64_t *)d_21)[t_35];
_Alignas(8) char b_37[72];
tn_str * t_38 = tn_str_int_at(b_37, t_36);
v3 = tn_append(v3, own3, ((tn_str *)&s_30)); own3 = 1;
v3 = tn_append(v3, own3, t_32); own3 = 1;
v3 = tn_append(v3, own3, ((tn_str *)&s_33)); own3 = 1;
v3 = tn_append(v3, own3, t_38); own3 = 1;
}

}

tn_str * t_39;
int64_t t_40 = (int64_t)3;
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)v1->len, 0)) tn_panic(1, 469762135, t_40, v1->len);
int64_t t_41 = ((int64_t *)v1->p)[t_40];
uint8_t t_42 = (t_41 != INT64_C(0));
switch (t_42) {
case INT64_C(1):
{
own3 = 0;
t_39 = v3;
break;
}
default: {
static const struct { int32_t len; char d[7]; } s_43 = { 6, { 32,40,111,117,116,41,0 } };
tn_str * t_44 = tn_concat(v3, ((tn_str *)&s_43));
t_39 = t_44;
break;
}
}
return t_39;
}
static inline uint8_t f__known_hero_duel(tn_arr * v0, int32_t v1, int32_t v2) {
int32_t v3;
int32_t t_1 = v1;
int64_t l_2 = v0->len; void *d_2 = (void *)v0->p;
int64_t t_3 = INT64_C(0) * 14;
int64_t t_4 = 1;
int64_t t_5 = t_3 + t_4;
if (__builtin_expect_with_probability(tn_fits_int(t_3, (int64_t)(0) * 14, ((int64_t)(t_1) - 1) * 14 + 1) && tn_fits_int(t_5, (int64_t)(0) * 14, ((int64_t)(t_1) - 1) * 14 + 1) && tn_fits(t_5, (int64_t)(0) * 14, ((int64_t)(t_1) - 1) * 14 + 1, l_2), 1, 1.0)) {
for (v3 = 0; v3 < t_1; v3++) { 
int32_t t_6 = ((int32_t *)d_2)[(((int64_t)v3 * (int64_t)14) + (int64_t)1)];
if ((t_6 == v2)) {
return 1;
}
}
} else {
for (v3 = 0; v3 < t_1; v3++) { 
int32_t t_7; if (__builtin_expect(__builtin_mul_overflow(v3, 14, &t_7), 0)) tn_panic(217, 9797894200, 0, 0);
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(t_7, 1, &t_8), 0)) tn_panic(217, 9797894200, 0, 0);
int64_t t_9 = (int64_t)t_8;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)l_2, 0)) tn_panic(1, 9797894200, t_9, l_2);
int32_t t_10 = ((int32_t *)d_2)[t_9];
if ((t_10 == v2)) {
return 1;
}
}

}

return 0;
}
static inline int32_t f_verdict_hero_duel(tn_arr * v0, S_hero_duel_DuelRules v1, int64_t v2) {
int32_t v3;
int32_t v4;
uint8_t v5;
int32_t v6;
int32_t v7;
int32_t v8;
int32_t v9;
v3 = 0;
v4 = (-1);
v5 = 0;
int32_t t_1 = v0->len;
int32_t t_2 = (t_1 / 14);
int64_t l_3 = v0->len; void *d_3 = (void *)v0->p;
{
for (v6 = 0; v6 < t_2; v6++) { 
int64_t t_4 = (((int64_t)v6 * (int64_t)14) + (int64_t)1);
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)l_3, 0)) tn_panic(1, 9797894210, t_4, l_3);
int32_t t_5 = ((int32_t *)d_3)[t_4];
v7 = t_5;
uint8_t t_6 = f__known_hero_duel(v0, v6, v7);
if (t_6) {
continue;
}
v8 = 0;
int32_t t_7 = v0->len;
int32_t t_8 = (t_7 / 14);
int64_t t_9 = INT64_C(0) * 14;
int64_t t_10 = 1;
int64_t t_11 = t_9 + t_10;
if (__builtin_expect_with_probability(tn_fits(t_11, (int64_t)(v6) * 14, ((int64_t)(t_8) - 1) * 14 + 1, l_3), 1, 1.0)) {
for (v9 = v6; v9 < t_8; v9++) { 
int32_t t_12 = ((int32_t *)d_3)[(((int64_t)v9 * (int64_t)14) + (int64_t)1)];
if ((t_12 == v7)) {
int64_t t_13 = (((int64_t)v9 * (int64_t)14) + (int64_t)8);
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)l_3, 0)) tn_panic(1, 9797894213, t_13, l_3);
int32_t t_14 = ((int32_t *)d_3)[t_13];
int32_t t_15; if (__builtin_expect(__builtin_add_overflow(v8, t_14, &t_15), 0)) tn_panic(217, 9797894213, 0, 0);
v8 = t_15;
}
}
} else {
for (v9 = v6; v9 < t_8; v9++) { 
int64_t t_16 = (((int64_t)v9 * (int64_t)14) + (int64_t)1);
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)l_3, 0)) tn_panic(1, 9797894213, t_16, l_3);
int32_t t_17 = ((int32_t *)d_3)[t_16];
if ((t_17 == v7)) {
int64_t t_18 = (((int64_t)v9 * (int64_t)14) + (int64_t)8);
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)l_3, 0)) tn_panic(1, 9797894213, t_18, l_3);
int32_t t_19 = ((int32_t *)d_3)[t_18];
int32_t t_20; if (__builtin_expect(__builtin_add_overflow(v8, t_19, &t_20), 0)) tn_panic(217, 9797894213, 0, 0);
v8 = t_20;
}
}

}

if ((v8 > v4)) {
v4 = v8;
v3 = v7;
v5 = 0;
} else {
if ((v8 == v4)) {
v5 = 1;
}
}
}

}

int32_t t_21 = v1.f1;
uint8_t t_22 = (v4 >= t_21);
if (t_22) {
t_22 = (!v5);
}
if (t_22) {
return v3;
}
int32_t t_23;
int64_t t_24 = v1.f2;
uint8_t t_25 = (v2 >= t_24);
switch (t_25) {
case INT64_C(1):
{
int32_t t_26;
uint8_t t_27 = v5;
switch (t_27) {
case INT64_C(1):
{
t_26 = (-1);
break;
}
default: {
t_26 = v3;
break;
}
}
t_23 = t_26;
break;
}
default: {
t_23 = 0;
break;
}
}
return t_23;
}
static void f_steer_hero_duel(tn_arr * v0, int64_t v1) {
S_hero_input_HeroStick v2;
int32_t v3;
S_hero_input_HeroStick t_1 = f_unpack_hero_input(v1);
v2 = t_1;
int32_t t_2 = v2.f1;
int32_t t_3 = f_level_hero_input(((int64_t)((int64_t)t_2)), 1, INT64_C(50));
v3 = t_3;
int64_t t_4 = (int64_t)10;
int32_t t_5;
uint8_t t_6 = (v3 > 0);
switch (t_6) {
case INT64_C(1):
{
int32_t t_7 = v2.f0;
int32_t t_8 = f_sector(((int64_t)((int64_t)t_7)), 45);
t_5 = t_8;
break;
}
default: {
t_5 = 0;
break;
}
}
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 9797894233, t_4, v0->len);
((int32_t *)v0->p)[t_4] = t_5;
int64_t t_9 = ((int64_t)10 + (int64_t)1);
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v0->len, 0)) tn_panic(1, 9797894234, t_9, v0->len);
((int32_t *)v0->p)[t_9] = v3;
int64_t t_10 = ((int64_t)10 + (int64_t)2);
int32_t t_11 = v2.f2;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v0->len, 0)) tn_panic(1, 9797894235, t_10, v0->len);
((int32_t *)v0->p)[t_10] = t_11;
int64_t t_12 = ((int64_t)10 + (int64_t)3);
int32_t t_13;
uint8_t t_14 = v2.f3;
uint8_t t_15 = t_14;
switch (t_15) {
case INT64_C(1):
{
t_13 = 1;
break;
}
default: {
t_13 = 0;
break;
}
}
int32_t t_16;
uint8_t t_17 = v2.f4;
uint8_t t_18 = t_17;
switch (t_18) {
case INT64_C(1):
{
t_16 = 2;
break;
}
default: {
t_16 = 0;
break;
}
}
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v0->len, 0)) tn_panic(1, 9797894236, t_12, v0->len);
((int32_t *)v0->p)[t_12] = (t_13 | t_16);
}
static inline int32_t f__of_hero_duel(tn_arr * v0, int32_t v1) {
int32_t v2;
int32_t t_1 = v0->len;
int32_t t_2 = (t_1 / 14);
int64_t l_3 = v0->len; void *d_3 = (void *)v0->p;
int64_t t_4 = INT64_C(0) * 14;
int64_t t_5 = 0;
int64_t t_6 = t_4 + t_5;
if (__builtin_expect_with_probability(tn_fits(t_6, (int64_t)(0) * 14, ((int64_t)(t_2) - 1) * 14 + 1, l_3), 1, 1.0)) {
for (v2 = 0; v2 < t_2; v2++) { 
int32_t t_7 = ((int32_t *)d_3)[(((int64_t)v2 * (int64_t)14) + (int64_t)0)];
if ((t_7 == v1)) {
return v2;
}
}
} else {
for (v2 = 0; v2 < t_2; v2++) { 
int64_t t_8 = (((int64_t)v2 * (int64_t)14) + (int64_t)0);
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)l_3, 0)) tn_panic(1, 9797894269, t_8, l_3);
int32_t t_9 = ((int32_t *)d_3)[t_8];
if ((t_9 == v1)) {
return v2;
}
}

}

return (-1);
}
static tn_str * f_map_hero_duel(int32_t v0, int32_t v1, int32_t v2) {
tn_str * v3;
int32_t v4;
uint8_t v5;
int own3 = 0;
static const struct { int32_t len; char d[1]; } s_1 = { 0, { 0 } };
v3 = ((tn_str *)&s_1);
own3 = 0;
v5 = 0;
int32_t t_2 = v0;
{
for (v4 = 0; v4 < t_2; v4++) { 
if (1) {
if (v5) {
static const struct { int32_t len; char d[2]; } s_3 = { 1, { 44,0 } };
v3 = tn_append(v3, own3, ((tn_str *)&s_3)); own3 = 1;
}
static const struct { int32_t len; char d[9]; } s_4 = { 8, { 123,34,116,101,97,109,34,58,0 } };
_Alignas(8) char b_5[72];
tn_str * t_6 = tn_str_int_at(b_5, ((v4 % 2) + 1));
static const struct { int32_t len; char d[2]; } s_7 = { 1, { 125,0 } };
v3 = tn_append(v3, own3, ((tn_str *)&s_4)); own3 = 1;
v3 = tn_append(v3, own3, t_6); own3 = 1;
v3 = tn_append(v3, own3, ((tn_str *)&s_7)); own3 = 1;
v5 = 1;
}
}

}

static const struct { int32_t len; char d[13]; } s_8 = { 12, { 123,34,112,108,97,121,101,114,115,34,58,91,0 } };
static const struct { int32_t len; char d[47]; } s_9 = { 46, { 93,44,34,104,101,114,111,68,117,101,108,34,58,123,34,115,105,122,101,34,58,51,48,44,34,104,112,34,58,49,48,48,44,34,107,105,108,108,115,84,111,87,105,110,34,58,0 } };
_Alignas(8) char b_10[72];
tn_str * t_11 = tn_str_int_at(b_10, v2);
static const struct { int32_t len; char d[10]; } s_12 = { 9, { 44,34,116,105,99,107,115,34,58,0 } };
_Alignas(8) char b_13[72];
tn_str * t_14 = tn_str_int_at(b_13, v1);
static const struct { int32_t len; char d[3]; } s_15 = { 2, { 125,125,0 } };
tn_str * t_16 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_8), v3, ((tn_str *)&s_9), t_11, ((tn_str *)&s_12), t_14, ((tn_str *)&s_15) }, 7);
return t_16;
}
static inline uint8_t f_is_name_match_file(tn_str * v0) {
int32_t v1;
int32_t v2;
int32_t t_1 = v0->len;
uint8_t t_2 = (t_1 == 0);
if (!t_2) {
int32_t t_3 = v0->len;
t_2 = (t_3 > 64);
}
if (t_2) {
return 0;
}
int32_t t_4 = v0->len;
int32_t t_5 = t_4;
int64_t l_6 = v0->len; void *d_6 = (void *)v0->d;
{
for (v1 = 0; v1 < t_5; v1++) { 
int64_t t_7 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)l_6, 0)) tn_panic(1, 18035507235, t_7, l_6);
int32_t t_8 = (uint8_t)((char *)d_6)[t_7];
v2 = t_8;
uint8_t t_9 = (v2 >= 97);
if (t_9) {
t_9 = (v2 <= 122);
}
uint8_t t_10 = t_9;
if (!t_10) {
uint8_t t_11 = (v2 >= 65);
if (t_11) {
t_11 = (v2 <= 90);
}
t_10 = t_11;
}
uint8_t t_12 = t_10;
if (!t_12) {
uint8_t t_13 = (v2 >= 48);
if (t_13) {
t_13 = (v2 <= 57);
}
t_12 = t_13;
}
uint8_t t_14 = t_12;
if (!t_14) {
t_14 = (v2 == 95);
}
uint8_t t_15 = t_14;
if (!t_15) {
t_15 = (v2 == 45);
}
if ((!t_15)) {
return 0;
}
}

}

return 1;
}
static inline int32_t f_kind_of_match_file(tn_str * v0, tn_str * v1, uint8_t v2) {
uint8_t t_1 = f_is_name_match_file(v0);
if ((!t_1)) {
return 0;
}
int32_t t_2;
tn_str * t_3;
uint8_t t_4 = v2;
switch (t_4) {
case INT64_C(1):
{
static const struct { int32_t len; char d[10]; } s_5 = { 9, { 46,97,118,114,101,112,108,97,121,0 } };
t_3 = ((tn_str *)&s_5);
break;
}
default: {
static const struct { int32_t len; char d[8]; } s_6 = { 7, { 46,97,118,115,97,118,101,0 } };
t_3 = ((tn_str *)&s_6);
break;
}
}
uint8_t t_7 = ((uint8_t)tn_streq(v1, t_3));
switch (t_7) {
case INT64_C(1):
{
t_2 = 1;
break;
}
default: {
int32_t t_8;
uint8_t t_9 = v2;
if (t_9) {
static const struct { int32_t len; char d[5]; } s_10 = { 4, { 46,114,112,108,0 } };
t_9 = ((uint8_t)tn_streq(v1, ((tn_str *)&s_10)));
}
uint8_t t_11 = t_9;
switch (t_11) {
case INT64_C(1):
{
t_8 = 2;
break;
}
default: {
t_8 = 0;
break;
}
}
t_2 = t_8;
break;
}
}
return t_2;
}
static void f__long_match_file(tn_arr * v0, uint64_t v1) {
int32_t v2;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
{
for (v2 = 0; v2 < 8; v2++) { 
uint64_t t_1 = ((v1 >> ((8 * v2) & 63)) & UINT64_C(255));
if (__builtin_expect(t_1 > INT32_MAX, 0)) tn_panic(117, 18035507247, t_1, 4);
int32_t t_2 = ((int32_t)t_1);
if (__builtin_expect((uint8_t)t_2 != t_2, 0)) tn_panic(17, 18035507247, t_2, 1);
tn_del_alive(v0, 0, 18035507247);
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 1, ks);
((tn_u8 *)v0->p)[v0->len++] = t_2;
}

}

}
static void f__size_match_file(tn_arr * v0, int32_t v1) {
int32_t v2;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
{
for (v2 = 0; v2 < 4; v2++) { 
tn_del_alive(v0, 0, 18035507250);
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 1, ks);
((tn_u8 *)v0->p)[v0->len++] = ((v1 >> ((8 * v2) & 31)) & 255);
}

}

}
static void f__text_match_file(tn_arr * v0, tn_str * v1) {
int32_t v2;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = v1->len;
tn_ks = ks; tn_ksd = 0;
f__size_match_file(v0, t_1);
int32_t t_2 = v1->len;
int32_t t_3 = t_2;
{
for (v2 = 0; v2 < t_3; v2++) { 
int64_t t_4 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v1->len, 0)) tn_panic(1, 18035507254, t_4, v1->len);
int32_t t_5 = (uint8_t)v1->d[t_4];
tn_del_alive(v0, 0, 18035507254);
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 1, ks);
((tn_u8 *)v0->p)[v0->len++] = t_5;
}

}

}
static tn_arr * f_head_match_file(tn_str * v0, tn_str * v1, uint64_t v2, uint64_t v3, uint8_t v4, int32_t v5) {
tn_arr * v6;
tn_arr * t_1 = tn_del_arr_new(0, 0, 1, 3719, 18035507259);
v6 = t_1;
f__size_match_file(v6, 1179473473);
tn_del_alive(v6, 0, 18035507261);
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow(v6, 1);
((tn_u8 *)v6->p)[v6->len++] = 1;
tn_del_alive(v6, 0, 18035507262);
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow(v6, 1);
((tn_u8 *)v6->p)[v6->len++] = 0;
int32_t t_2;
uint8_t t_3 = v4;
switch (t_3) {
case INT64_C(1):
{
t_2 = 1;
break;
}
default: {
t_2 = 0;
break;
}
}
if (__builtin_expect((uint8_t)t_2 != t_2, 0)) tn_panic(17, 18035507263, t_2, 1);
tn_del_alive(v6, 0, 18035507263);
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow(v6, 1);
((tn_u8 *)v6->p)[v6->len++] = t_2;
f__text_match_file(v6, v0);
f__text_match_file(v6, v1);
f__long_match_file(v6, v2);
f__long_match_file(v6, v3);
f__size_match_file(v6, v5);
return v6;
}
static inline int32_t f__next_match_file(S_match_file__Reader * v0, int32_t v1) {
uint8_t t_1 = (v1 < 0);
if (!t_1) {
tn_arr * t_2 = v0->f0;
int32_t t_3 = t_2->len;
int32_t t_4 = v0->f1;
int32_t t_5; if (__builtin_expect(__builtin_sub_overflow(t_3, t_4, &t_5), 0)) tn_panic(217, 18035507280, 0, 0);
t_1 = (v1 > t_5);
}
if (t_1) {
v0->f2 = 0;
tn_arr * t_6 = v0->f0;
int32_t t_7 = t_6->len;
v0->f1 = t_7;
return 0;
}
int32_t t_8 = v0->f1;
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(t_8, v1, &t_9), 0)) tn_panic(217, 18035507285, 0, 0);
v0->f1 = t_9;
int32_t t_10 = v0->f1;
int32_t t_11; if (__builtin_expect(__builtin_sub_overflow(t_10, v1, &t_11), 0)) tn_panic(217, 18035507286, 0, 0);
return t_11;
}
static inline int32_t f__byte_match_file(S_match_file__Reader * v0) {
int32_t v1;
int32_t t_1 = f__next_match_file(v0, 1);
v1 = t_1;
int32_t t_2;
uint8_t t_3 = v0->f2;
uint8_t t_4 = t_3;
switch (t_4) {
case INT64_C(1):
{
tn_arr * t_5 = v0->f0;
int64_t t_6 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_5->len, 0)) tn_panic(1, 18035507291, t_6, t_5->len);
int32_t t_7 = ((tn_u8 *)t_5->p)[t_6];
t_2 = t_7;
break;
}
default: {
t_2 = 0;
break;
}
}
return t_2;
}
static inline int32_t f__word_match_file(S_match_file__Reader * v0) {
int32_t v1;
int32_t t_1 = f__next_match_file(v0, 4);
v1 = t_1;
int32_t t_2;
uint8_t t_3 = v0->f2;
uint8_t t_4 = t_3;
switch (t_4) {
case INT64_C(1):
{
tn_arr * t_5 = v0->f0;
int32_t t_6 = f_get_byte_words(t_5, v1);
t_2 = t_6;
break;
}
default: {
t_2 = 0;
break;
}
}
return t_2;
}
static inline uint64_t f__wide_match_file(S_match_file__Reader * v0) {
int32_t v1;
int32_t t_1 = f__next_match_file(v0, 8);
v1 = t_1;
uint8_t t_2 = v0->f2;
if ((!t_2)) {
return UINT64_C(0);
}
tn_arr * t_3 = v0->f0;
int32_t t_4 = f_get_byte_words(t_3, v1);
tn_arr * t_5 = v0->f0;
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(v1, 4, &t_6), 0)) tn_panic(217, 18035507302, 0, 0);
int32_t t_7 = f_get_byte_words(t_5, t_6);
return ((uint64_t)((((int64_t)((int64_t)t_4)) & INT64_C(4294967295)) | ((int64_t)((uint64_t)((int64_t)((int64_t)t_7)) << (32 & 63)))));
}
static inline S_match_file_MatchPlaces f_places_match_file(tn_arr * v0, uint8_t v1, tn_arr * v2) {
S_match_file_MatchPlaces v3;
S_match_file__Reader * v4;
int32_t v5;
int32_t v6;
int32_t v7;
int32_t v8;
int32_t v9;
int32_t v10;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
S_match_file_MatchPlaces t_2 = (S_match_file_MatchPlaces){ .f0 = UINT64_C(0), .f1 = UINT64_C(0), .f2 = 0, .f3 = 0, .f4 = 0, .f5 = 0, .f6 = 0, .f7 = 0, .f8 = 0, .f9 = 1 };
v3 = t_2;
S_match_file__Reader * t_3 = tn_alloc(sizeof(S_match_file__Reader));
t_3->f0 = v0;
t_3->f1 = 0;
t_3->f2 = 1;
v4 = t_3;
int32_t t_4 = f__word_match_file(v4);
uint8_t t_5 = (t_4 != 1179473473);
if (!t_5) {
int32_t t_6 = f__byte_match_file(v4);
t_5 = (t_6 != 1);
}
uint8_t t_7 = t_5;
if (!t_7) {
int32_t t_8 = f__byte_match_file(v4);
t_7 = (t_8 != 0);
}
uint8_t t_9 = t_7;
if (!t_9) {
uint8_t t_10 = v4->f2;
t_9 = (!t_10);
}
uint8_t t_11 = t_9;
if (!t_11) {
int32_t t_12 = f__byte_match_file(v4);
int32_t t_13;
uint8_t t_14 = v1;
switch (t_14) {
case INT64_C(1):
{
t_13 = 1;
break;
}
default: {
t_13 = 0;
break;
}
}
t_11 = (t_12 != t_13);
}
if (t_11) {
S_match_file_MatchPlaces t_15 = v3;
tn_release(mark); tn_del_out(dr_1); return t_15;
}
int32_t t_16 = f__word_match_file(v4);
v5 = t_16;
int32_t t_17 = f__next_match_file(v4, v5);
v3.f2 = t_17;
int32_t t_18 = f__word_match_file(v4);
v6 = t_18;
int32_t t_19 = f__next_match_file(v4, v6);
v3.f4 = t_19;
uint64_t t_20 = f__wide_match_file(v4);
v3.f0 = t_20;
uint64_t t_21 = f__wide_match_file(v4);
v3.f1 = t_21;
int32_t t_22 = f__word_match_file(v4);
v7 = t_22;
int32_t t_23 = f__next_match_file(v4, v7);
v3.f6 = t_23;
uint8_t t_24 = v4->f2;
if (t_24) {
v3.f3 = v5;
v3.f5 = v6;
v3.f7 = v7;
}
if ((!v1)) {
int32_t t_25 = v3.f7;
uint8_t t_26 = (t_25 >= 4);
if (t_26) {
int32_t t_27 = v3.f6;
int32_t t_28 = f_get_byte_words(v0, t_27);
t_26 = (t_28 == 1448301650);
}
if (t_26) {
v3.f9 = 2;
S_match_file_MatchPlaces t_29 = v3;
tn_release(mark); tn_del_out(dr_1); return t_29;
}
int32_t t_30 = f__byte_match_file(v4);
v8 = t_30;
int32_t t_31 = v8;
int64_t l_32 = v2->len; void *d_32 = (void *)v2->p;
int64_t t_33 = INT64_C(0) * 3;
int64_t t_34 = INT64_C(0) * 3;
int64_t t_35 = 1;
int64_t t_36 = t_34 + t_35;
int64_t t_37 = INT64_C(0) * 3;
int64_t t_38 = 2;
int64_t t_39 = t_37 + t_38;
if (__builtin_expect_with_probability(tn_fits_int(t_33, (int64_t)(0) * 3, ((int64_t)(t_31) - 1) * 3 + 1) && tn_fits(t_33, (int64_t)(0) * 3, ((int64_t)(t_31) - 1) * 3 + 1, l_32) && tn_fits_int(t_34, (int64_t)(0) * 3, ((int64_t)(t_31) - 1) * 3 + 1) && tn_fits_int(t_36, (int64_t)(0) * 3, ((int64_t)(t_31) - 1) * 3 + 1) && tn_fits(t_36, (int64_t)(0) * 3, ((int64_t)(t_31) - 1) * 3 + 1, l_32) && tn_fits_int(t_37, (int64_t)(0) * 3, ((int64_t)(t_31) - 1) * 3 + 1) && tn_fits_int(t_39, (int64_t)(0) * 3, ((int64_t)(t_31) - 1) * 3 + 1) && tn_fits(t_39, (int64_t)(0) * 3, ((int64_t)(t_31) - 1) * 3 + 1, l_32), 1, 1.0)) {
for (v9 = 0; v9 < t_31; v9++) { 
uint8_t t_40 = v4->f2;
if ((!t_40)) {
break;
}
int64_t t_41 = ((int64_t)v9 * (int64_t)3);
int32_t t_42 = f__byte_match_file(v4);
((int32_t *)d_32)[t_41] = t_42;
int32_t t_43 = f__word_match_file(v4);
v10 = t_43;
int64_t t_44 = (((int64_t)v9 * (int64_t)3) + (int64_t)1);
int32_t t_45 = f__next_match_file(v4, v10);
((int32_t *)d_32)[t_44] = t_45;
int64_t t_46 = (((int64_t)v9 * (int64_t)3) + (int64_t)2);
((int32_t *)d_32)[t_46] = v10;
}
} else {
for (v9 = 0; v9 < t_31; v9++) { 
uint8_t t_47 = v4->f2;
if ((!t_47)) {
break;
}
int32_t t_48; if (__builtin_expect(__builtin_mul_overflow(v9, 3, &t_48), 0)) tn_panic(217, 18035507331, 0, 0);
int64_t t_49 = (int64_t)t_48;
int32_t t_50 = f__byte_match_file(v4);
if (__builtin_expect((uint64_t)t_49 >= (uint64_t)l_32, 0)) tn_panic(1, 18035507331, t_49, l_32);
((int32_t *)d_32)[t_49] = t_50;
int32_t t_51 = f__word_match_file(v4);
v10 = t_51;
int32_t t_52; if (__builtin_expect(__builtin_mul_overflow(v9, 3, &t_52), 0)) tn_panic(217, 18035507333, 0, 0);
int32_t t_53; if (__builtin_expect(__builtin_add_overflow(t_52, 1, &t_53), 0)) tn_panic(217, 18035507333, 0, 0);
int64_t t_54 = (int64_t)t_53;
int32_t t_55 = f__next_match_file(v4, v10);
if (__builtin_expect((uint64_t)t_54 >= (uint64_t)l_32, 0)) tn_panic(1, 18035507333, t_54, l_32);
((int32_t *)d_32)[t_54] = t_55;
int32_t t_56; if (__builtin_expect(__builtin_mul_overflow(v9, 3, &t_56), 0)) tn_panic(217, 18035507334, 0, 0);
int32_t t_57; if (__builtin_expect(__builtin_add_overflow(t_56, 2, &t_57), 0)) tn_panic(217, 18035507334, 0, 0);
int64_t t_58 = (int64_t)t_57;
if (__builtin_expect((uint64_t)t_58 >= (uint64_t)l_32, 0)) tn_panic(1, 18035507334, t_58, l_32);
((int32_t *)d_32)[t_58] = v10;
}

}

v3.f8 = v8;
}
int32_t t_59;
uint8_t t_60 = v4->f2;
uint8_t t_61 = t_60;
if (t_61) {
int32_t t_62 = v4->f1;
int32_t t_63 = v0->len;
t_61 = (t_62 == t_63);
}
uint8_t t_64 = t_61;
if (t_64) {
t_64 = (v5 > 0);
}
uint8_t t_65 = t_64;
switch (t_65) {
case INT64_C(1):
{
t_59 = 0;
break;
}
default: {
t_59 = 3;
break;
}
}
v3.f9 = t_59;
S_match_file_MatchPlaces t_66 = v3;
tn_release(mark); tn_del_out(dr_1); return t_66;
}
static inline S_pad_cursor_PadWay f_live(float v0, float v1, float v2) {
float v3;
float v4;
float t_1 = sqrtf(((v0 * v0) + (v1 * v1)));
v3 = t_1;
uint8_t t_2 = (v3 <= v2);
if (!t_2) {
t_2 = (v3 <= (0.0f));
}
if (t_2) {
return ((S_pad_cursor_PadWay){ .f0 = (0.0f), .f1 = (0.0f) });
}
float t_3 = tn_min_f32((1.0f), ((v3 - v2) / ((1.0f) - v2)));
v4 = (t_3 / v3);
return ((S_pad_cursor_PadWay){ .f0 = (v0 * v4), .f1 = (v1 * v4) });
}
static inline int32_t f_kind_of_pad_cursor(tn_str * v0) {
tn_str * v1;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
tn_str * t_2 = v0;
static const struct { int32_t len; char d[6]; } s_3 = { 5, { 99,108,105,99,107,0 } };
static const struct { int32_t len; char d[11]; } s_4 = { 10, { 114,105,103,104,116,67,108,105,99,107,0 } };
static const struct { int32_t len; char d[12]; } s_5 = { 11, { 109,105,100,100,108,101,67,108,105,99,107,0 } };
static const struct { int32_t len; char d[4]; } s_6 = { 3, { 112,97,110,0 } };
static const struct { int32_t len; char d[8]; } s_7 = { 7, { 117,112,103,114,97,100,101,0 } };
static const struct { int32_t len; char d[7]; } s_8 = { 6, { 99,97,110,99,101,108,0 } };
if (tn_streq(t_2, ((tn_str *)&s_3))) {
int32_t t_9 = 1;
tn_release(mark); tn_del_out(dr_1); return t_9;
} else
if (tn_streq(t_2, ((tn_str *)&s_4))) {
int32_t t_10 = 2;
tn_release(mark); tn_del_out(dr_1); return t_10;
} else
if (tn_streq(t_2, ((tn_str *)&s_5))) {
int32_t t_11 = 3;
tn_release(mark); tn_del_out(dr_1); return t_11;
} else
if (tn_streq(t_2, ((tn_str *)&s_6))) {
int32_t t_12 = 5;
tn_release(mark); tn_del_out(dr_1); return t_12;
} else
if (tn_streq(t_2, ((tn_str *)&s_7))) {
int32_t t_13 = 6;
tn_release(mark); tn_del_out(dr_1); return t_13;
} else
if (tn_streq(t_2, ((tn_str *)&s_8))) {
int32_t t_14 = 6;
tn_release(mark); tn_del_out(dr_1); return t_14;
} else
if (1) {
} else
__builtin_unreachable();
static const struct { int32_t len; char d[6]; } s_15 = { 5, { 115,101,110,100,58,0 } };
static const struct { int32_t len; char d[9]; } s_16 = { 8, { 97,98,105,108,105,116,121,58,0 } };
static const struct { int32_t len; char d[9]; } s_17 = { 8, { 99,111,110,118,101,114,116,58,0 } };
static const struct { int32_t len; char d[7]; } s_18 = { 6, { 101,118,101,110,116,58,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_19 = tn_arr_new(4, 8, 86419439714);
#else
tn_arr * t_19 = tn_arr_new(4, 4, 86419439714);
#endif
((tn_str * *)t_19->p)[0] = ((tn_str *)&s_15);
((tn_str * *)t_19->p)[1] = ((tn_str *)&s_16);
((tn_str * *)t_19->p)[2] = ((tn_str *)&s_17);
((tn_str * *)t_19->p)[3] = ((tn_str *)&s_18);
tn_arr * t_20 = t_19;
int32_t t_21 = t_20->len;
for (int64_t it_20 = 0; it_20 < t_21; it_20++) { 
v1 = ((tn_str * *)t_20->p)[it_20];
uint8_t t_22 = tn_starts(v0, v1);
if (t_22) {
int32_t t_23 = 6;
tn_release(mark); tn_del_out(dr_1); return t_23;
}
}


int32_t t_24;
static const struct { int32_t len; char d[5]; } s_25 = { 4, { 107,101,121,58,0 } };
uint8_t t_26 = tn_starts(v0, ((tn_str *)&s_25));
uint8_t t_27 = t_26;
switch (t_27) {
case INT64_C(1):
{
t_24 = 4;
break;
}
default: {
t_24 = 0;
break;
}
}
int32_t t_28 = t_24;
tn_release(mark); tn_del_out(dr_1); return t_28;
}
static inline int32_t f__toward_pad_cursor(S_pad_cursor_PadHand v0, tn_arr * v1, float v2, float v3) {
int32_t v4;
float v5;
int32_t v6;
float v7;
float v8;
float v9;
float v10;
float v11;
v4 = (-1);
v5 = (1e30f);
int32_t t_1 = v1->len;
int32_t t_2 = (t_1 / 2);
int64_t l_3 = v1->len; void *d_3 = (void *)v1->p;
int64_t t_4 = INT64_C(0) * 2;
int64_t t_5 = INT64_C(0) * 2;
int64_t t_6 = 1;
int64_t t_7 = t_5 + t_6;
if (__builtin_expect_with_probability(tn_fits(t_4, (int64_t)(0) * 2, ((int64_t)(t_2) - 1) * 2 + 1, l_3) && tn_fits(t_7, (int64_t)(0) * 2, ((int64_t)(t_2) - 1) * 2 + 1, l_3), 1, 1.0)) {
for (v6 = 0; v6 < t_2; v6++) { 
float t_8 = ((float *)d_3)[((int64_t)v6 * (int64_t)2)];
float t_9 = v0.f0;
v7 = (t_8 - t_9);
float t_10 = ((float *)d_3)[(((int64_t)v6 * (int64_t)2) + (int64_t)1)];
float t_11 = v0.f1;
v8 = (t_10 - t_11);
float t_12 = sqrtf(((v7 * v7) + (v8 * v8)));
v9 = t_12;
if ((v9 < (8.0f))) {
continue;
}
v10 = (((v7 * v2) + (v8 * v3)) / v9);
if ((v10 < (0.64f))) {
continue;
}
v11 = (v9 * ((2.0f) - v10));
if (((uint8_t)tn_lt_f32(v11, v5))) {
v5 = v11;
v4 = v6;
}
}
} else {
for (v6 = 0; v6 < t_2; v6++) { 
int64_t t_13 = ((int64_t)v6 * (int64_t)2);
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)l_3, 0)) tn_panic(1, 86419439723, t_13, l_3);
float t_14 = ((float *)d_3)[t_13];
float t_15 = v0.f0;
v7 = (t_14 - t_15);
int64_t t_16 = (((int64_t)v6 * (int64_t)2) + (int64_t)1);
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)l_3, 0)) tn_panic(1, 86419439724, t_16, l_3);
float t_17 = ((float *)d_3)[t_16];
float t_18 = v0.f1;
v8 = (t_17 - t_18);
float t_19 = sqrtf(((v7 * v7) + (v8 * v8)));
v9 = t_19;
if ((v9 < (8.0f))) {
continue;
}
v10 = (((v7 * v2) + (v8 * v3)) / v9);
if ((v10 < (0.64f))) {
continue;
}
v11 = (v9 * ((2.0f) - v10));
if (((uint8_t)tn_lt_f32(v11, v5))) {
v5 = v11;
v4 = v6;
}
}

}

return v4;
}
static inline int32_t f__under_pad_cursor(S_pad_cursor_PadHand v0, tn_arr * v1, float v2) {
int32_t v3;
float v4;
int32_t v5;
float v6;
v3 = (-1);
v4 = (v2 * v2);
int32_t t_1 = v1->len;
int32_t t_2 = (t_1 / 2);
int64_t l_3 = v1->len; void *d_3 = (void *)v1->p;
int64_t t_4 = INT64_C(0) * 2;
int64_t t_5 = INT64_C(0) * 2;
int64_t t_6 = INT64_C(0) * 2;
int64_t t_7 = 1;
int64_t t_8 = t_6 + t_7;
int64_t t_9 = INT64_C(0) * 2;
int64_t t_10 = 1;
int64_t t_11 = t_9 + t_10;
if (__builtin_expect_with_probability(tn_fits(t_4, (int64_t)(0) * 2, ((int64_t)(t_2) - 1) * 2 + 1, l_3) && tn_fits(t_5, (int64_t)(0) * 2, ((int64_t)(t_2) - 1) * 2 + 1, l_3) && tn_fits(t_8, (int64_t)(0) * 2, ((int64_t)(t_2) - 1) * 2 + 1, l_3) && tn_fits(t_11, (int64_t)(0) * 2, ((int64_t)(t_2) - 1) * 2 + 1, l_3), 1, 1.0)) {
for (v5 = 0; v5 < t_2; v5++) { 
float t_12 = ((float *)d_3)[((int64_t)v5 * (int64_t)2)];
float t_13 = v0.f0;
float t_14 = ((float *)d_3)[((int64_t)v5 * (int64_t)2)];
float t_15 = v0.f0;
float t_16 = ((float *)d_3)[(((int64_t)v5 * (int64_t)2) + (int64_t)1)];
float t_17 = v0.f1;
float t_18 = ((float *)d_3)[(((int64_t)v5 * (int64_t)2) + (int64_t)1)];
float t_19 = v0.f1;
v6 = (((t_12 - t_13) * (t_14 - t_15)) + ((t_16 - t_17) * (t_18 - t_19)));
if (((uint8_t)tn_lt_f32(v6, v4))) {
v4 = v6;
v3 = v5;
}
}
} else {
for (v5 = 0; v5 < t_2; v5++) { 
int64_t t_20 = ((int64_t)v5 * (int64_t)2);
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)l_3, 0)) tn_panic(1, 86419439742, t_20, l_3);
float t_21 = ((float *)d_3)[t_20];
float t_22 = v0.f0;
int64_t t_23 = ((int64_t)v5 * (int64_t)2);
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)l_3, 0)) tn_panic(1, 86419439742, t_23, l_3);
float t_24 = ((float *)d_3)[t_23];
float t_25 = v0.f0;
int64_t t_26 = (((int64_t)v5 * (int64_t)2) + (int64_t)1);
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)l_3, 0)) tn_panic(1, 86419439742, t_26, l_3);
float t_27 = ((float *)d_3)[t_26];
float t_28 = v0.f1;
int64_t t_29 = (((int64_t)v5 * (int64_t)2) + (int64_t)1);
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)l_3, 0)) tn_panic(1, 86419439742, t_29, l_3);
float t_30 = ((float *)d_3)[t_29];
float t_31 = v0.f1;
v6 = (((t_21 - t_22) * (t_24 - t_25)) + ((t_27 - t_28) * (t_30 - t_31)));
if (((uint8_t)tn_lt_f32(v6, v4))) {
v4 = v6;
v3 = v5;
}
}

}

return v3;
}
static inline S_pad_cursor_PadHand f__move_pad_cursor(S_pad_cursor_PadHand v0, S_pad_cursor_PadRules v1, float v2, float v3, float v4, tn_arr * v5) {
S_pad_cursor_PadHand v6;
float v7;
uint8_t v8;
int32_t v9;
float v10;
int32_t v11;
float v12;
v6 = v0;
float t_1 = sqrtf(((v2 * v2) + (v3 * v3)));
v7 = t_1;
uint8_t t_2 = v1.f7;
uint8_t t_3 = t_2;
if (t_3) {
int32_t t_4 = v5->len;
t_3 = (t_4 > 0);
}
v8 = t_3;
uint8_t t_5 = v8;
if (t_5) {
uint8_t t_6 = v1.f6;
t_5 = t_6;
}
uint8_t t_7 = t_5;
if (t_7) {
t_7 = (v7 > (0.85f));
}
uint8_t t_8 = t_7;
if (t_8) {
uint8_t t_9 = v6.f7;
t_8 = (!t_9);
}
if (t_8) {
int32_t t_10 = f__toward_pad_cursor(v6, v5, (v2 / v7), (v3 / v7));
v9 = t_10;
v6.f7 = 1;
if ((v9 >= 0)) {
int32_t t_11; if (__builtin_expect(__builtin_mul_overflow(v9, 2, &t_11), 0)) tn_panic(217, 86419439759, 0, 0);
int64_t t_12 = (int64_t)t_11;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v5->len, 0)) tn_panic(1, 86419439759, t_12, v5->len);
float t_13 = ((float *)v5->p)[t_12];
v6.f0 = t_13;
int32_t t_14; if (__builtin_expect(__builtin_mul_overflow(v9, 2, &t_14), 0)) tn_panic(217, 86419439760, 0, 0);
int32_t t_15; if (__builtin_expect(__builtin_add_overflow(t_14, 1, &t_15), 0)) tn_panic(217, 86419439760, 0, 0);
int64_t t_16 = (int64_t)t_15;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v5->len, 0)) tn_panic(1, 86419439760, t_16, v5->len);
float t_17 = ((float *)v5->p)[t_16];
v6.f1 = t_17;
}
} else {
uint8_t t_18 = ((uint8_t)tn_lt_f32((0.0f), v7));
if (t_18) {
uint8_t t_19 = v6.f7;
uint8_t t_20 = t_19;
if (t_20) {
t_20 = (v7 > (0.85f));
}
t_18 = (!t_20);
}
if (t_18) {
float t_21 = v1.f1;
v10 = (((t_21 * v7) * v7) * v4);
float t_22 = v6.f0;
v6.f0 = (t_22 + ((v2 / v7) * v10));
float t_23 = v6.f1;
v6.f1 = (t_23 + ((v3 / v7) * v10));
}
}
if ((v7 < (0.3f))) {
v6.f7 = 0;
}
uint8_t t_24 = v8;
if (t_24) {
t_24 = (v7 == (0.0f));
}
if (t_24) {
float t_25 = v1.f4;
int32_t t_26 = f__under_pad_cursor(v6, v5, t_25);
v11 = t_26;
if ((v11 >= 0)) {
float t_27 = tn_min_f32((1.0f), ((14.0f) * v4));
v12 = t_27;
float t_28 = v6.f0;
int32_t t_29; if (__builtin_expect(__builtin_mul_overflow(v11, 2, &t_29), 0)) tn_panic(217, 86419439772, 0, 0);
int64_t t_30 = (int64_t)t_29;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)v5->len, 0)) tn_panic(1, 86419439772, t_30, v5->len);
float t_31 = ((float *)v5->p)[t_30];
float t_32 = v6.f0;
v6.f0 = (t_28 + ((t_31 - t_32) * v12));
float t_33 = v6.f1;
int32_t t_34; if (__builtin_expect(__builtin_mul_overflow(v11, 2, &t_34), 0)) tn_panic(217, 86419439773, 0, 0);
int32_t t_35; if (__builtin_expect(__builtin_add_overflow(t_34, 1, &t_35), 0)) tn_panic(217, 86419439773, 0, 0);
int64_t t_36 = (int64_t)t_35;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)v5->len, 0)) tn_panic(1, 86419439773, t_36, v5->len);
float t_37 = ((float *)v5->p)[t_36];
float t_38 = v6.f1;
v6.f1 = (t_33 + ((t_37 - t_38) * v12));
}
}
return v6;
}
static inline uint8_t f__bit_pad_cursor(int32_t v0, int32_t v1) {
return (((v0 >> (v1 & 31)) & 1) != 0);
}
static inline int32_t f__pair_pad_cursor(tn_arr * v0, int32_t v1, int32_t v2, float v3) {
int32_t v4;
int32_t v5;
int32_t v6;
v4 = (-1);
int32_t t_1 = v0->len;
int32_t t_2 = (t_1 / 4);
int64_t l_3 = v0->len; void *d_3 = (void *)v0->p;
int64_t t_4 = INT64_C(0) * 4;
int64_t t_5 = 1;
int64_t t_6 = t_4 + t_5;
int64_t t_7 = INT64_C(0) * 4;
if (__builtin_expect_with_probability(tn_fits(t_6, (int64_t)(0) * 4, ((int64_t)(t_2) - 1) * 4 + 1, l_3) && tn_fits(t_7, (int64_t)(0) * 4, ((int64_t)(t_2) - 1) * 4 + 1, l_3), 1, 1.0)) {
for (v5 = 0; v5 < t_2; v5++) { 
int32_t t_8 = ((int32_t *)d_3)[(((int64_t)v5 * (int64_t)4) + (int64_t)1)];
if ((t_8 != v1)) {
continue;
}
int32_t t_9 = ((int32_t *)d_3)[((int64_t)v5 * (int64_t)4)];
v6 = t_9;
uint8_t t_10 = (v6 != v1);
if (t_10) {
uint8_t t_11 = f__bit_pad_cursor(v2, v6);
t_10 = t_11;
}
if (t_10) {
return v5;
}
uint8_t t_12 = (v6 == v1);
if (t_12) {
t_12 = (v3 < (0.3f));
}
uint8_t t_13 = t_12;
if (t_13) {
t_13 = (v4 < 0);
}
if (t_13) {
v4 = v5;
}
}
} else {
for (v5 = 0; v5 < t_2; v5++) { 
int64_t t_14 = (((int64_t)v5 * (int64_t)4) + (int64_t)1);
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)l_3, 0)) tn_panic(1, 86419439785, t_14, l_3);
int32_t t_15 = ((int32_t *)d_3)[t_14];
if ((t_15 != v1)) {
continue;
}
int64_t t_16 = ((int64_t)v5 * (int64_t)4);
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)l_3, 0)) tn_panic(1, 86419439786, t_16, l_3);
int32_t t_17 = ((int32_t *)d_3)[t_16];
v6 = t_17;
uint8_t t_18 = (v6 != v1);
if (t_18) {
uint8_t t_19 = f__bit_pad_cursor(v2, v6);
t_18 = t_19;
}
if (t_18) {
return v5;
}
uint8_t t_20 = (v6 == v1);
if (t_20) {
t_20 = (v3 < (0.3f));
}
uint8_t t_21 = t_20;
if (t_21) {
t_21 = (v4 < 0);
}
if (t_21) {
v4 = v5;
}
}

}

return v4;
}
static inline uint8_t f__sends(tn_arr * v0, int32_t v1) {
int32_t v2;
int32_t t_1 = v0->len;
int32_t t_2 = (t_1 / 4);
int64_t l_3 = v0->len; void *d_3 = (void *)v0->p;
int64_t t_4 = INT64_C(0) * 4;
if (__builtin_expect_with_probability(tn_fits(t_4, (int64_t)(0) * 4, ((int64_t)(t_2) - 1) * 4 + 1, l_3), 1, 1.0)) {
for (v2 = 0; v2 < t_2; v2++) { 
int32_t t_5 = ((int32_t *)d_3)[((int64_t)v2 * (int64_t)4)];
uint8_t t_6 = (t_5 == v1);
if (t_6) {
int64_t t_7 = (((int64_t)v2 * (int64_t)4) + (int64_t)3);
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)l_3, 0)) tn_panic(1, 86419439794, t_7, l_3);
int32_t t_8 = ((int32_t *)d_3)[t_7];
t_6 = (t_8 != 0);
}
if (t_6) {
return 1;
}
}
} else {
for (v2 = 0; v2 < t_2; v2++) { 
int64_t t_9 = ((int64_t)v2 * (int64_t)4);
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)l_3, 0)) tn_panic(1, 86419439794, t_9, l_3);
int32_t t_10 = ((int32_t *)d_3)[t_9];
uint8_t t_11 = (t_10 == v1);
if (t_11) {
int64_t t_12 = (((int64_t)v2 * (int64_t)4) + (int64_t)3);
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)l_3, 0)) tn_panic(1, 86419439794, t_12, l_3);
int32_t t_13 = ((int32_t *)d_3)[t_12];
t_11 = (t_13 != 0);
}
if (t_11) {
return 1;
}
}

}

return 0;
}
static inline S_pad_cursor_PadPan f_frame_pad_cursor(tn_arr * v0, tn_arr * v1, S_pad_cursor_PadRules v2, S_pad_cursor_PadSticks v3, float v4, float v5, float v6, tn_arr * v7, tn_arr * v8, tn_arr * v9, tn_arr * v10) {
S_pad_cursor_PadPan v11;
S_pad_cursor_PadHand v12;
S_pad_cursor_PadWay v13;
S_pad_cursor_PadWay v14;
float v15;
float v16;
S_pad_cursor_PadHand v17;
int32_t v18;
int32_t v19;
int32_t v20;
int32_t v21;
float v22;
float v23;
int32_t v24;
uint8_t v25;
uint8_t v26;
int32_t v27;
uint8_t v28;
float v29;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
v11 = ((S_pad_cursor_PadPan){ .f0 = (0.0f), .f1 = (0.0f), .f2 = 0 });
int64_t t_1 = (int64_t)0;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 86419439801, t_1, v0->len);
S_pad_cursor_PadHand t_2 = ((S_pad_cursor_PadHand *)v0->p)[t_1];
v12 = t_2;
float t_3 = v12.f0;
uint8_t t_4 = ((uint8_t)tn_lt_f32(t_3, (0.0f)));
if (!t_4) {
float t_5 = v12.f1;
t_4 = ((uint8_t)tn_lt_f32(t_5, (0.0f)));
}
if (t_4) {
v12.f0 = (v5 * (0.5f));
v12.f1 = (v6 * (0.5f));
}
float t_6 = v3.f0;
float t_7 = v3.f1;
float t_8 = v2.f0;
S_pad_cursor_PadWay t_9 = f_live(t_6, t_7, t_8);
v13 = t_9;
float t_10 = v3.f2;
float t_11 = v3.f3;
float t_12 = v2.f0;
S_pad_cursor_PadWay t_13 = f_live(t_10, t_11, t_12);
v14 = t_13;
float t_14;
float t_15 = v3.f4;
float t_16 = v2.f0;
uint8_t t_17 = (t_15 >= t_16);
switch (t_17) {
case INT64_C(1):
{
float t_18 = v3.f4;
t_14 = t_18;
break;
}
default: {
t_14 = (0.0f);
break;
}
}
v15 = t_14;
float t_19;
float t_20 = v3.f5;
float t_21 = v2.f0;
uint8_t t_22 = (t_20 >= t_21);
switch (t_22) {
case INT64_C(1):
{
float t_23 = v3.f5;
t_19 = t_23;
break;
}
default: {
t_19 = (0.0f);
break;
}
}
v16 = t_19;
float t_24 = v13.f0;
uint8_t t_25 = (t_24 != (0.0f));
if (!t_25) {
float t_26 = v13.f1;
t_25 = (t_26 != (0.0f));
}
uint8_t t_27 = t_25;
if (!t_27) {
float t_28 = v14.f0;
t_27 = (t_28 != (0.0f));
}
uint8_t t_29 = t_27;
if (!t_29) {
float t_30 = v14.f1;
t_29 = (t_30 != (0.0f));
}
uint8_t t_31 = t_29;
if (!t_31) {
t_31 = (v15 != (0.0f));
}
uint8_t t_32 = t_31;
if (!t_32) {
t_32 = (v16 != (0.0f));
}
uint8_t t_33 = t_32;
if (!t_33) {
int32_t t_34 = v3.f6;
t_33 = (t_34 != 0);
}
if (t_33) {
v12.f6 = 1;
}
uint8_t t_35 = v12.f6;
if ((!t_35)) {
int64_t t_36 = (int64_t)0;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)v0->len, 0)) tn_panic(1, 86419439812, t_36, v0->len);
((S_pad_cursor_PadHand *)v0->p)[t_36] = v12;
return v11;
}
v17 = v12;
float t_37 = v13.f0;
float t_38 = v13.f1;
S_pad_cursor_PadHand t_39 = f__move_pad_cursor(v12, v2, t_37, t_38, v4, v7);
v12 = t_39;
float t_40 = v12.f0;
float t_41 = tn_max_f32(t_40, (0.0f));
float t_42 = tn_min_f32(t_41, v5);
v12.f0 = t_42;
float t_43 = v12.f1;
float t_44 = tn_max_f32(t_43, (0.0f));
float t_45 = tn_min_f32(t_44, v6);
v12.f1 = t_45;
v18 = 0;
float t_46 = v12.f0;
float t_47 = v17.f0;
float t_48 = (t_46 - t_47);
float t_49 = fabsf(t_48);
uint8_t t_50 = (t_49 > (0.01f));
if (!t_50) {
float t_51 = v12.f1;
float t_52 = v17.f1;
float t_53 = (t_51 - t_52);
float t_54 = fabsf(t_53);
t_50 = (t_54 > (0.01f));
}
if (t_50) {
int64_t t_55 = (int64_t)v18;
if (__builtin_expect((uint64_t)t_55 >= (uint64_t)v10->len, 0)) tn_panic(1, 86419439821, t_55, v10->len);
((S_pad_cursor_PadSaid *)v10->p)[t_55] = ((S_pad_cursor_PadSaid){ .f0 = 0, .f1 = 0, .f2 = (0.0f), .f3 = (0.0f) });
v18 = (v18 + 1);
}
int32_t t_56;
uint8_t t_57 = (v15 > (0.5f));
switch (t_57) {
case INT64_C(1):
{
t_56 = 1;
break;
}
default: {
t_56 = 0;
break;
}
}
int32_t t_58;
uint8_t t_59 = (v16 > (0.5f));
switch (t_59) {
case INT64_C(1):
{
t_58 = 2;
break;
}
default: {
t_58 = 0;
break;
}
}
v19 = (t_56 | t_58);
int32_t t_60 = v3.f6;
v20 = (t_60 | ((int32_t)((uint32_t)v19 << (15 & 31))));
int32_t t_61 = v3.f7;
int32_t t_62 = v12.f5;
v21 = (t_61 | ((int32_t)((uint32_t)t_62 << (15 & 31))));
v22 = (0.0f);
v23 = (0.0f);
int64_t l_63 = v1->len; void *d_63 = (void *)v1->p;
int64_t l_64 = v9->len; void *d_64 = (void *)v9->p;
int64_t l_65 = v10->len; void *d_65 = (void *)v10->p;
int64_t l_66 = v8->len; void *d_66 = (void *)v8->p;
{
for (v24 = 0; v24 < 17; v24++) { 
int64_t t_67 = (int64_t)v24;
int64_t t_68 = (int64_t)v24;
if (__builtin_expect((uint64_t)t_68 >= (uint64_t)l_63, 0)) tn_panic(1, 86419439830, t_68, l_63);
float t_69 = ((float *)d_63)[t_68];
if (__builtin_expect((uint64_t)t_67 >= (uint64_t)l_63, 0)) tn_panic(1, 86419439830, t_67, l_63);
((float *)d_63)[t_67] = (t_69 + v4);
uint8_t t_70 = f__bit_pad_cursor(v20, v24);
v25 = t_70;
uint8_t t_71 = f__bit_pad_cursor(v21, v24);
v26 = t_71;
uint8_t t_72 = v25;
if (t_72) {
t_72 = (!v26);
}
if (t_72) {
int32_t t_73 = v2.f5;
uint8_t t_74 = f__bit_pad_cursor(t_73, v24);
if (t_74) {
int32_t t_75 = v12.f4;
v12.f4 = (t_75 | ((int32_t)((uint32_t)1 << (v24 & 31))));
uint8_t t_76 = f__sends(v9, v24);
if (t_76) {
v12.f8 = 1;
float t_77 = v12.f0;
v12.f2 = t_77;
float t_78 = v12.f1;
v12.f3 = t_78;
}
continue;
}
int64_t t_79 = (int64_t)v24;
if (__builtin_expect((uint64_t)t_79 >= (uint64_t)l_63, 0)) tn_panic(1, 86419439843, t_79, l_63);
float t_80 = ((float *)d_63)[t_79];
int32_t t_81 = f__pair_pad_cursor(v9, v24, v20, t_80);
v27 = t_81;
uint8_t t_82 = (v27 >= 0);
if (t_82) {
int32_t t_83; if (__builtin_expect(__builtin_mul_overflow(v27, 4, &t_83), 0)) tn_panic(217, 86419439844, 0, 0);
int64_t t_84 = (int64_t)t_83;
if (__builtin_expect((uint64_t)t_84 >= (uint64_t)l_64, 0)) tn_panic(1, 86419439844, t_84, l_64);
int32_t t_85 = ((int32_t *)d_64)[t_84];
t_82 = (t_85 == v24);
}
v28 = t_82;
int64_t t_86 = (int64_t)v24;
float t_87;
uint8_t t_88 = v28;
switch (t_88) {
case INT64_C(1):
{
t_87 = (1.0f);
break;
}
default: {
t_87 = (0.0f);
break;
}
}
if (__builtin_expect((uint64_t)t_86 >= (uint64_t)l_63, 0)) tn_panic(1, 86419439845, t_86, l_63);
((float *)d_63)[t_86] = t_87;
if ((v27 >= 0)) {
int32_t t_89; if (__builtin_expect(__builtin_mul_overflow(v27, 4, &t_89), 0)) tn_panic(217, 86419439847, 0, 0);
int32_t t_90; if (__builtin_expect(__builtin_add_overflow(t_89, 2, &t_90), 0)) tn_panic(217, 86419439847, 0, 0);
int64_t t_91 = (int64_t)t_90;
if (__builtin_expect((uint64_t)t_91 >= (uint64_t)l_64, 0)) tn_panic(1, 86419439847, t_91, l_64);
int32_t t_92 = ((int32_t *)d_64)[t_91];
if ((t_92 != 0)) {
int64_t t_93 = (int64_t)v18;
float t_94 = v12.f2;
float t_95 = v12.f3;
if (__builtin_expect((uint64_t)t_93 >= (uint64_t)l_65, 0)) tn_panic(1, 86419439848, t_93, l_65);
((S_pad_cursor_PadSaid *)d_65)[t_93] = ((S_pad_cursor_PadSaid){ .f0 = 2, .f1 = v27, .f2 = t_94, .f3 = t_95 });
int32_t t_96; if (__builtin_expect(__builtin_add_overflow(v18, 1, &t_96), 0)) tn_panic(217, 86419439849, 0, 0);
v18 = t_96;
}
if ((!v28)) {
int32_t t_97 = v12.f4;
v12.f4 = (t_97 | ((int32_t)((uint32_t)1 << (v24 & 31))));
continue;
}
}
} else {
uint8_t t_98 = (!v25);
if (t_98) {
t_98 = v26;
}
uint8_t t_99 = t_98;
if (t_99) {
int32_t t_100 = v12.f4;
uint8_t t_101 = f__bit_pad_cursor(t_100, v24);
t_99 = t_101;
}
if (t_99) {
int32_t t_102 = v12.f4;
v12.f4 = (t_102 & (~((int32_t)((uint32_t)1 << (v24 & 31)))));
int32_t t_103 = v2.f5;
uint8_t t_104 = f__bit_pad_cursor(t_103, v24);
if (t_104) {
v12.f8 = 0;
}
continue;
}
}
int32_t t_105 = v12.f4;
uint8_t t_106 = f__bit_pad_cursor(t_105, v24);
uint8_t t_107 = t_106;
if (!t_107) {
t_107 = (v24 >= 15);
}
if (t_107) {
continue;
}
int64_t t_108 = (int64_t)v24;
if (__builtin_expect((uint64_t)t_108 >= (uint64_t)l_66, 0)) tn_panic(1, 86419439862, t_108, l_66);
int32_t t_109 = ((int32_t *)d_66)[t_108];
if ((t_109 == 5)) {
if (v25) {
if ((v24 == 10)) {
v23 = (v23 - (1.0f));
}
if ((v24 == (10 + 1))) {
v23 = (v23 + (1.0f));
}
if ((v24 == (10 + 2))) {
v22 = (v22 - (1.0f));
}
if ((v24 == (10 + 3))) {
v22 = (v22 + (1.0f));
}
}
continue;
}
uint8_t t_110 = (v25 == v26);
if (!t_110) {
int64_t t_111 = (int64_t)v24;
if (__builtin_expect((uint64_t)t_111 >= (uint64_t)l_66, 0)) tn_panic(1, 86419439871, t_111, l_66);
int32_t t_112 = ((int32_t *)d_66)[t_111];
t_110 = (t_112 == 0);
}
uint8_t t_113 = t_110;
if (!t_113) {
int64_t t_114 = (int64_t)v24;
if (__builtin_expect((uint64_t)t_114 >= (uint64_t)l_66, 0)) tn_panic(1, 86419439871, t_114, l_66);
int32_t t_115 = ((int32_t *)d_66)[t_114];
uint8_t t_116 = (t_115 == 6);
if (t_116) {
t_116 = (!v25);
}
t_113 = t_116;
}
if (t_113) {
continue;
}
int64_t t_117 = (int64_t)v18;
int32_t t_118;
int64_t t_119 = (int64_t)v24;
if (__builtin_expect((uint64_t)t_119 >= (uint64_t)l_66, 0)) tn_panic(1, 86419439872, t_119, l_66);
int32_t t_120 = ((int32_t *)d_66)[t_119];
uint8_t t_121 = (t_120 == 6);
switch (t_121) {
case INT64_C(1):
{
t_118 = 1;
break;
}
default: {
int32_t t_122;
uint8_t t_123 = v25;
switch (t_123) {
case INT64_C(1):
{
t_122 = 3;
break;
}
default: {
t_122 = 4;
break;
}
}
t_118 = t_122;
break;
}
}
float t_124 = v12.f2;
float t_125 = v12.f3;
if (__builtin_expect((uint64_t)t_117 >= (uint64_t)l_65, 0)) tn_panic(1, 86419439872, t_117, l_65);
((S_pad_cursor_PadSaid *)d_65)[t_117] = ((S_pad_cursor_PadSaid){ .f0 = t_118, .f1 = v24, .f2 = t_124, .f3 = t_125 });
int32_t t_126; if (__builtin_expect(__builtin_add_overflow(v18, 1, &t_126), 0)) tn_panic(217, 86419439873, 0, 0);
v18 = t_126;
}

}

v12.f5 = v19;
int32_t t_127 = v2.f5;
uint8_t t_128 = f__bit_pad_cursor(t_127, 15);
if (t_128) {
v15 = (0.0f);
}
int32_t t_129 = v2.f5;
uint8_t t_130 = f__bit_pad_cursor(t_129, (15 + 1));
if (t_130) {
v16 = (0.0f);
}
float t_131 = v2.f3;
v29 = ((((v16 - v15) * t_131) * v4) * (6.0f));
if ((v29 != (0.0f))) {
int64_t t_132 = (int64_t)v18;
if (__builtin_expect((uint64_t)t_132 >= (uint64_t)v10->len, 0)) tn_panic(1, 86419439880, t_132, v10->len);
((S_pad_cursor_PadSaid *)v10->p)[t_132] = ((S_pad_cursor_PadSaid){ .f0 = 5, .f1 = 0, .f2 = v29, .f3 = (0.0f) });
int32_t t_133; if (__builtin_expect(__builtin_add_overflow(v18, 1, &t_133), 0)) tn_panic(217, 86419439881, 0, 0);
v18 = t_133;
}
int64_t t_134 = (int64_t)0;
if (__builtin_expect((uint64_t)t_134 >= (uint64_t)v0->len, 0)) tn_panic(1, 86419439883, t_134, v0->len);
((S_pad_cursor_PadHand *)v0->p)[t_134] = v12;
float t_135 = v14.f0;
float t_136 = tn_max_f32((v22 + t_135), (-1.0f));
float t_137 = tn_min_f32(t_136, (1.0f));
float t_138 = v2.f2;
float t_139 = v14.f1;
float t_140 = tn_max_f32((v23 + t_139), (-1.0f));
float t_141 = tn_min_f32(t_140, (1.0f));
float t_142 = v2.f2;
return ((S_pad_cursor_PadPan){ .f0 = (t_137 * t_138), .f1 = (t_141 * t_142), .f2 = v18 });
}
static inline S_random_Pcg * f__chance_place_bot(S_place_bot_PlaceBot v0) {
uint64_t t_1 = v0.f0;
uint64_t t_2 = v0.f1;
S_random_Pcg * t_3 = tn_alloc(sizeof(S_random_Pcg));
t_3->f0 = t_1;
t_3->f1 = t_2;
return t_3;
}
static inline void f__keep_place_bot(tn_arr * v0, S_random_Pcg * v1) {
int64_t t_1 = (int64_t)0;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 130275082279, t_1, v0->len);
uint64_t t_2 = v1->f0;
((S_place_bot_PlaceBot *)v0->p)[t_1].f0 = t_2;
int64_t t_3 = (int64_t)0;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 130275082280, t_3, v0->len);
uint64_t t_4 = v1->f1;
((S_place_bot_PlaceBot *)v0->p)[t_3].f1 = t_4;
}
static inline float f__between_place_bot(S_random_Pcg * v0, float v1, float v2) {
int64_t t_1 = f_draw_random(v0);
return (v1 + ((v2 - v1) * (((float)(t_1 >> (8 & 63))) / (16777216.0f))));
}
static void f_start_place_bot(tn_arr * v0) {
S_random_Pcg * v1;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
int64_t t_2 = (int64_t)0;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v0->len, 0)) tn_panic(1, 130275082286, t_2, v0->len);
S_place_bot_PlaceBot t_3 = ((S_place_bot_PlaceBot *)v0->p)[t_2];
S_random_Pcg * t_4 = f__chance_place_bot(t_3);
v1 = t_4;
int64_t t_5 = (int64_t)0;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v0->len, 0)) tn_panic(1, 130275082287, t_5, v0->len);
float t_6 = f__between_place_bot(v1, (-3.14f), (3.14f));
((S_place_bot_PlaceBot *)v0->p)[t_5].f5 = t_6;
int64_t t_7 = (int64_t)0;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v0->len, 0)) tn_panic(1, 130275082288, t_7, v0->len);
int64_t t_8 = f_draw_random(v1);
int64_t t_9 = INT64_C(600);
((S_place_bot_PlaceBot *)v0->p)[t_7].f4 = ((uint64_t)(INT64_C(300) + (t_8 % t_9)));
f__keep_place_bot(v0, v1);
tn_release(mark); tn_del_out(dr_1);
}
static inline uint8_t f_tick_place_bot(tn_arr * v0, float v1, uint8_t v2) {
uint64_t v3;
int64_t t_1 = (int64_t)0;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 130275082294, t_1, v0->len);
uint64_t t_2 = ((S_place_bot_PlaceBot *)v0->p)[t_1].f2;
v3 = (t_2 + UINT64_C(1));
int64_t t_3 = (int64_t)0;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 130275082295, t_3, v0->len);
((S_place_bot_PlaceBot *)v0->p)[t_3].f2 = v3;
int64_t t_4 = (int64_t)0;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 130275082296, t_4, v0->len);
int64_t t_5 = (int64_t)0;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v0->len, 0)) tn_panic(1, 130275082296, t_5, v0->len);
float t_6 = ((S_place_bot_PlaceBot *)v0->p)[t_5].f5;
((S_place_bot_PlaceBot *)v0->p)[t_4].f5 = (t_6 + v1);
int64_t t_7 = (int64_t)0;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v0->len, 0)) tn_panic(1, 130275082297, t_7, v0->len);
uint64_t t_8 = ((S_place_bot_PlaceBot *)v0->p)[t_7].f3;
uint8_t t_9 = (v3 >= t_8);
if (!t_9) {
t_9 = (!v2);
}
return t_9;
}
static inline int32_t f_choose_place_bot(tn_arr * v0, int32_t v1) {
S_random_Pcg * v2;
int32_t v3;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
int64_t t_2 = (int64_t)0;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v0->len, 0)) tn_panic(1, 130275082302, t_2, v0->len);
S_place_bot_PlaceBot t_3 = ((S_place_bot_PlaceBot *)v0->p)[t_2];
S_random_Pcg * t_4 = f__chance_place_bot(t_3);
v2 = t_4;
int32_t t_5;
uint8_t t_6 = (v1 > 0);
switch (t_6) {
case INT64_C(1):
{
int64_t t_7 = f_draw_random(v2);
int64_t t_8 = ((int64_t)((int64_t)v1));
if (__builtin_expect(t_8 == 0, 0)) tn_panic(2, 130275082303, 0, 0);
if (__builtin_expect(t_8 == -1 && t_7 == INT64_MIN, 0)) tn_panic(3, 130275082303, 0, 0);
t_5 = ((int32_t)(t_7 % t_8));
break;
}
default: {
t_5 = (-1);
break;
}
}
v3 = t_5;
int64_t t_9 = (int64_t)0;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v0->len, 0)) tn_panic(1, 130275082304, t_9, v0->len);
int64_t t_10 = (int64_t)0;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v0->len, 0)) tn_panic(1, 130275082304, t_10, v0->len);
uint64_t t_11 = ((S_place_bot_PlaceBot *)v0->p)[t_10].f2;
int64_t t_12 = f_draw_random(v2);
int64_t t_13 = INT64_C(360);
((S_place_bot_PlaceBot *)v0->p)[t_9].f3 = (t_11 + ((uint64_t)(INT64_C(240) + (t_12 % t_13))));
int64_t t_14 = (int64_t)0;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v0->len, 0)) tn_panic(1, 130275082305, t_14, v0->len);
int64_t t_15 = f_draw_random(v2);
int64_t t_16 = INT64_C(3);
((S_place_bot_PlaceBot *)v0->p)[t_14].f7 = ((t_15 % t_16) == INT64_C(0));
f__keep_place_bot(v0, v2);
int32_t t_17 = v3;
tn_release(mark); tn_del_out(dr_1); return t_17;
}
static inline float f__wrap_place_bot(float v0) {
float v1;
v1 = v0;
for (;;) { 
if (!(v1 > (3.1415927f))) break;
v1 = (v1 - (6.2831855f));
}


for (;;) { 
if (!(v1 < (-3.1415927f))) break;
v1 = (v1 + (6.2831855f));
}


return v1;
}
static inline S_place_bot_PlaceBotMove f_think(tn_arr * v0, S_place_bot_PlaceBotView v1) {
S_place_bot_PlaceBot v2;
S_random_Pcg * v3;
S_place_bot_PlaceBotMove v4;
float v5;
float v6;
float v7;
float v8;
uint8_t v9;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int64_t t_1 = (int64_t)0;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 130275082318, t_1, v0->len);
S_place_bot_PlaceBot t_2 = ((S_place_bot_PlaceBot *)v0->p)[t_1];
v2 = t_2;
S_random_Pcg * t_3 = f__chance_place_bot(v2);
v3 = t_3;
float t_4 = v2.f5;
v4 = ((S_place_bot_PlaceBotMove){ .f0 = t_4, .f1 = 0, .f2 = 0, .f3 = 0, .f4 = 0, .f5 = 0 });
float t_5 = v1.f1.f0;
float t_6 = v1.f0.f0;
v5 = (t_5 - t_6);
float t_7 = v1.f1.f2;
float t_8 = v1.f0.f2;
v6 = (t_7 - t_8);
v7 = ((v5 * v5) + (v6 * v6));
float t_9;
uint8_t t_10 = v1.f2;
uint8_t t_11 = t_10;
switch (t_11) {
case INT64_C(1):
{
t_9 = (f_atan2f_math((- v5), (- v6)));
break;
}
default: {
float t_12 = v2.f5;
t_9 = t_12;
break;
}
}
v8 = t_9;
uint8_t t_13 = v1.f3;
if (t_13) {
v4.f5 = (v7 < (0.25f));
} else {
uint8_t t_14 = v1.f2;
if ((!t_14)) {
float t_15 = v2.f6;
float t_16 = f__between_place_bot(v3, (-0.05f), (0.05f));
v2.f6 = (t_15 + t_16);
float t_17 = v2.f5;
float t_18 = v2.f6;
v8 = (t_17 + (t_18 * (0.1f)));
}
uint8_t t_19 = v1.f2;
uint8_t t_20 = t_19;
if (t_20) {
t_20 = (v7 < (6.25f));
}
v9 = t_20;
uint8_t t_21 = v2.f7;
v4.f1 = t_21;
uint8_t t_22 = v1.f4;
uint8_t t_23 = t_22;
if (t_23) {
t_23 = v9;
}
uint8_t t_24 = t_23;
if (t_24) {
uint64_t t_25 = v2.f2;
uint64_t t_26 = UINT64_C(20);
if (__builtin_expect(t_26 == 0, 0)) tn_panic(2, 130275082334, 0, 0);
t_24 = ((t_25 % t_26) == UINT64_C(0));
}
v4.f3 = t_24;
uint8_t t_27 = v1.f5;
uint8_t t_28 = t_27;
if (t_28) {
uint64_t t_29 = v2.f2;
uint64_t t_30 = UINT64_C(150);
if (__builtin_expect(t_30 == 0, 0)) tn_panic(2, 130275082335, 0, 0);
uint8_t t_31 = ((t_29 % t_30) == UINT64_C(0));
if (!t_31) {
uint8_t t_32 = v9;
if (t_32) {
uint64_t t_33 = v2.f2;
uint64_t t_34 = UINT64_C(90);
if (__builtin_expect(t_34 == 0, 0)) tn_panic(2, 130275082335, 0, 0);
t_32 = ((t_33 % t_34) == UINT64_C(45));
}
t_31 = t_32;
}
t_28 = t_31;
}
v4.f2 = t_28;
uint8_t t_35 = v1.f6;
uint8_t t_36 = t_35;
if (t_36) {
uint64_t t_37 = v2.f2;
uint64_t t_38 = v2.f4;
t_36 = (t_37 >= t_38);
}
if (t_36) {
v4.f4 = 1;
uint64_t t_39 = v2.f2;
int64_t t_40 = f_draw_random(v3);
int64_t t_41 = INT64_C(600);
v2.f4 = (t_39 + ((uint64_t)(INT64_C(600) + (t_40 % t_41))));
}
}
float t_42 = v2.f5;
float t_43 = v2.f5;
float t_44 = f__wrap_place_bot((v8 - t_43));
float t_45 = f_clamp_f32_(t_44, (-0.08f), (0.08f));
float t_46 = f__wrap_place_bot((t_42 + t_45));
v2.f5 = t_46;
float t_47 = v2.f5;
v4.f0 = t_47;
int64_t t_48 = (int64_t)0;
if (__builtin_expect((uint64_t)t_48 >= (uint64_t)v0->len, 0)) tn_panic(1, 130275082344, t_48, v0->len);
((S_place_bot_PlaceBot *)v0->p)[t_48] = v2;
f__keep_place_bot(v0, v3);
return v4;
}
static tn_enum * f__number_place_config(S_game_rows_Doc * v0, S_game_rows_At v1, tn_str * v2, float v3, float v4, float v5) {
S_game_rows_At v6;
double v7;
S_game_rows_At t_1 = f_value_of_game_rows(v0, v1, v2);
v6 = t_1;
int32_t t_2 = v6.f0;
if ((t_2 < 0)) {
tn_enum * t_3 = tn_alloc(sizeof(V_78cd1142));
t_3->tag = 0;
((V_78cd1142 *)t_3)->f0 = v3;
return t_3;
}
double t_4 = f_number_game_rows(v0, v6);
v7 = t_4;
int32_t t_5 = f_kind_of_game_rows(v0, v6);
uint8_t t_6 = (t_5 != 2);
if (!t_6) {
uint8_t t_7 = (v7 >= ((double)v4));
if (t_7) {
t_7 = (v7 <= ((double)v5));
}
t_6 = (!t_7);
}
if (t_6) {
static const struct { int32_t len; char d[23]; } s_8 = { 22, { 32,109,117,115,116,32,98,101,32,97,32,110,117,109,98,101,114,32,105,110,32,91,0 } };
tn_str * t_9 = f_fixed_places(((double)v4), 6);
static const struct { int32_t len; char d[3]; } s_10 = { 2, { 44,32,0 } };
tn_str * t_11 = f_fixed_places(((double)v5), 6);
static const struct { int32_t len; char d[2]; } s_12 = { 1, { 93,0 } };
tn_str * t_13 = tn_concat_n((tn_str *[]){ v2, ((tn_str *)&s_8), t_9, ((tn_str *)&s_10), t_11, ((tn_str *)&s_12) }, 6);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_14 = tn_alloc(sizeof(V_93a359bc_33));
#else
tn_enum * t_14 = tn_alloc(sizeof(V_ea9277c9_33));
#endif
t_14->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_33 *)t_14)->f0 = t_13;
#else
((V_ea9277c9_33 *)t_14)->f0 = t_13;
#endif
return t_14;
}
tn_enum * t_15 = tn_alloc(sizeof(V_78cd1142));
t_15->tag = 0;
((V_78cd1142 *)t_15)->f0 = ((float)v7);
return t_15;
}
static tn_enum * f__whole_place_config(S_game_rows_Doc * v0, S_game_rows_At v1, tn_str * v2, int32_t v3, int32_t v4) {
double v5;
double t_1 = f_number_game_rows(v0, v1);
v5 = t_1;
int32_t t_2 = f_kind_of_game_rows(v0, v1);
uint8_t t_3 = (t_2 != 2);
if (!t_3) {
uint8_t t_4 = (v5 >= ((double)v3));
if (t_4) {
t_4 = (v5 <= ((double)v4));
}
uint8_t t_5 = t_4;
if (t_5) {
double t_6 = floor(v5);
t_5 = (v5 == t_6);
}
t_3 = (!t_5);
}
if (t_3) {
static const struct { int32_t len; char d[25]; } s_7 = { 24, { 32,109,117,115,116,32,98,101,32,97,110,32,105,110,116,101,103,101,114,32,105,110,32,91,0 } };
_Alignas(8) char b_8[72];
tn_str * t_9 = tn_str_int_at(b_8, v3);
static const struct { int32_t len; char d[3]; } s_10 = { 2, { 44,32,0 } };
_Alignas(8) char b_11[72];
tn_str * t_12 = tn_str_int_at(b_11, v4);
static const struct { int32_t len; char d[2]; } s_13 = { 1, { 93,0 } };
tn_str * t_14 = tn_concat_n((tn_str *[]){ v2, ((tn_str *)&s_7), t_9, ((tn_str *)&s_10), t_12, ((tn_str *)&s_13) }, 6);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_15 = tn_alloc(sizeof(V_93a359bc_11));
#else
tn_enum * t_15 = tn_alloc(sizeof(V_ea9277c9_11));
#endif
t_15->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_11 *)t_15)->f0 = t_14;
#else
((V_ea9277c9_11 *)t_15)->f0 = t_14;
#endif
return t_15;
}
int32_t t_16 = tn_f2i32(v5);
tn_enum * t_17 = tn_alloc(sizeof(V_c7488975));
t_17->tag = 0;
((V_c7488975 *)t_17)->f0 = t_16;
return t_17;
}
static tn_enum * f__count_place_config(S_game_rows_Doc * v0, S_game_rows_At v1, tn_str * v2, int32_t v3) {
S_game_rows_At v4;
tn_str * v5;
int32_t v6;
S_game_rows_At t_1 = f_value_of_game_rows(v0, v1, v2);
v4 = t_1;
tn_enum * t_2;
int32_t t_3 = v4.f0;
uint8_t t_4 = (t_3 < 0);
switch (t_4) {
case INT64_C(1):
{
tn_enum * t_5 = tn_alloc(sizeof(V_78cd1142));
t_5->tag = 0;
((V_78cd1142 *)t_5)->f0 = (0.0f);
t_2 = t_5;
break;
}
default: {
int32_t t_6;
tn_enum * t_7 = f__whole_place_config(v0, v4, v2, 0, v3);
tn_enum * t_8 = t_7;
switch (t_8->tag) {
case INT64_C(0):
{
v6 = ((V_c7488975 *)t_8)->f0;
t_6 = v6;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v5 = ((V_93a359bc_11 *)t_8)->f0;
tn_enum * t_9 = tn_alloc(sizeof(V_93a359bc_33));
#else
v5 = ((V_ea9277c9_11 *)t_8)->f0;
tn_enum * t_9 = tn_alloc(sizeof(V_ea9277c9_33));
#endif
t_9->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_33 *)t_9)->f0 = v5;
#else
((V_ea9277c9_33 *)t_9)->f0 = v5;
#endif
return t_9;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
tn_enum * t_10 = tn_alloc(sizeof(V_78cd1142));
t_10->tag = 0;
((V_78cd1142 *)t_10)->f0 = ((float)t_6);
t_2 = t_10;
break;
}
}
return t_2;
}
static tn_enum * f__vector_place_config(S_game_rows_Doc * v0, S_game_rows_At v1, tn_str * v2) {
tn_arr * v3;
tn_arr * v4;
int32_t v5;
double v6;
int32_t t_1 = f_kind_of_game_rows(v0, v1);
uint8_t t_2 = (t_1 != 4);
if (!t_2) {
int32_t t_3 = f_size_of_game_rows(v0, v1);
t_2 = (t_3 != 3);
}
if (t_2) {
static const struct { int32_t len; char d[35]; } s_4 = { 34, { 32,109,117,115,116,32,98,101,32,97,110,32,97,114,114,97,121,32,111,102,32,116,104,114,101,101,32,110,117,109,98,101,114,115,0 } };
tn_str * t_5 = tn_concat(v2, ((tn_str *)&s_4));
#if __SIZEOF_POINTER__ == 8
tn_enum * t_6 = tn_alloc(sizeof(V_93a359bc_89));
#else
tn_enum * t_6 = tn_alloc(sizeof(V_ea9277c9_89));
#endif
t_6->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_89 *)t_6)->f0 = t_5;
#else
((V_ea9277c9_89 *)t_6)->f0 = t_5;
#endif
return t_6;
}
tn_arr * t_7 = tn_del_arr_new(0, 3, 4, 3727, 42513465388);
((float *)t_7->p)[0] = (0.0f);
((float *)t_7->p)[1] = (0.0f);
((float *)t_7->p)[2] = (0.0f);
v3 = t_7;
tn_arr * t_8 = f_list_of_game_rows(v0, v1);
v4 = t_8;
int64_t l_9 = v4->len; void *d_9 = (void *)v4->p;
int64_t l_10 = v3->len; void *d_10 = (void *)v3->p;
char *m_11 = tn_mark();
int64_t dr_12 = tn_del_in();
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, 3, l_9) && tn_fits(INT64_C(0), 0, 3, l_10), 1, 1.0)) {
for (v5 = 0; v5 < 3; v5++) { tn_release(m_11); tn_del_round(dr_12);
S_game_rows_At t_13 = ((S_game_rows_At *)d_9)[(int64_t)v5];
double t_14 = f_number_game_rows(v0, t_13);
v6 = t_14;
S_game_rows_At t_15 = ((S_game_rows_At *)d_9)[(int64_t)v5];
int32_t t_16 = f_kind_of_game_rows(v0, t_15);
uint8_t t_17 = (t_16 != 2);
if (!t_17) {
double t_18 = fabs(v6);
t_17 = (!(t_18 <= (1000.0)));
}
if (t_17) {
static const struct { int32_t len; char d[14]; } s_19 = { 13, { 32,111,117,116,32,111,102,32,114,97,110,103,101,0 } };
tn_str * t_20 = tn_concat(v2, ((tn_str *)&s_19));
#if __SIZEOF_POINTER__ == 8
tn_enum * t_21 = tn_alloc(sizeof(V_93a359bc_89));
#else
tn_enum * t_21 = tn_alloc(sizeof(V_ea9277c9_89));
#endif
t_21->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_89 *)t_21)->f0 = t_20;
#else
((V_ea9277c9_89 *)t_21)->f0 = t_20;
#endif
tn_enum * t_22 = t_21;
tn_del_out(dr_12);
return t_22;
}
int64_t t_23 = (int64_t)v5;
((float *)d_10)[t_23] = ((float)v6);
}
} else {
for (v5 = 0; v5 < 3; v5++) { tn_release(m_11); tn_del_round(dr_12);
int64_t t_24 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)l_9, 0)) tn_panic(1, 42513465391, t_24, l_9);
S_game_rows_At t_25 = ((S_game_rows_At *)d_9)[t_24];
double t_26 = f_number_game_rows(v0, t_25);
v6 = t_26;
int64_t t_27 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)l_9, 0)) tn_panic(1, 42513465392, t_27, l_9);
S_game_rows_At t_28 = ((S_game_rows_At *)d_9)[t_27];
int32_t t_29 = f_kind_of_game_rows(v0, t_28);
uint8_t t_30 = (t_29 != 2);
if (!t_30) {
double t_31 = fabs(v6);
t_30 = (!(t_31 <= (1000.0)));
}
if (t_30) {
static const struct { int32_t len; char d[14]; } s_32 = { 13, { 32,111,117,116,32,111,102,32,114,97,110,103,101,0 } };
tn_str * t_33 = tn_concat(v2, ((tn_str *)&s_32));
#if __SIZEOF_POINTER__ == 8
tn_enum * t_34 = tn_alloc(sizeof(V_93a359bc_89));
#else
tn_enum * t_34 = tn_alloc(sizeof(V_ea9277c9_89));
#endif
t_34->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_89 *)t_34)->f0 = t_33;
#else
((V_ea9277c9_89 *)t_34)->f0 = t_33;
#endif
tn_enum * t_35 = t_34;
tn_del_out(dr_12);
return t_35;
}
int64_t t_36 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)l_10, 0)) tn_panic(1, 42513465393, t_36, l_10);
((float *)d_10)[t_36] = ((float)v6);
}
tn_release(m_11); tn_del_round(dr_12);
}
 tn_del_out(dr_12);
int64_t t_37 = (int64_t)0;
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)v3->len, 0)) tn_panic(1, 42513465395, t_37, v3->len);
float t_38 = ((float *)v3->p)[t_37];
int64_t t_39 = (int64_t)1;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)v3->len, 0)) tn_panic(1, 42513465395, t_39, v3->len);
float t_40 = ((float *)v3->p)[t_39];
int64_t t_41 = (int64_t)2;
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)v3->len, 0)) tn_panic(1, 42513465395, t_41, v3->len);
float t_42 = ((float *)v3->p)[t_41];
S_vec3 t_43 = f_shader_new_vec3_float_float_float(t_38, t_40, t_42);
tn_enum * t_44 = tn_alloc(sizeof(V_81f28ee5));
t_44->tag = 0;
((V_81f28ee5 *)t_44)->f0 = t_43;
return t_44;
}
static inline void f__put_place_config(tn_arr * v0, S_vec3 v1) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
float t_1 = v1.f0;
tn_del_alive(v0, 0, 42513465399);
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, ks);
((float *)v0->p)[v0->len++] = t_1;
float t_2 = v1.f1;
tn_del_alive(v0, 0, 42513465400);
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, ks);
((float *)v0->p)[v0->len++] = t_2;
float t_3 = v1.f2;
tn_del_alive(v0, 0, 42513465401);
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, ks);
((float *)v0->p)[v0->len++] = t_3;
}
static tn_enum * f_read_place_config(S_game_rows_Doc * v0) {
tn_arr * v1;
S_game_rows_At v2;
tn_str * v3;
float v4;
S_game_rows_At v5;
int32_t v6;
tn_arr * v7;
int32_t v8;
tn_str * v9;
S_vec3 v10;
tn_str * v11;
float v12;
tn_str * v13;
float v14;
S_game_rows_At v15;
S_game_rows_At v16;
tn_str * v17;
S_vec3 v18;
S_vec3 v19;
tn_str * v20;
float v21;
tn_str * v22;
float v23;
tn_str * v24;
float v25;
tn_str * v26;
float v27;
S_game_rows_At v28;
tn_str * v29;
float v30;
tn_str * v31;
float v32;
tn_str * v33;
float v34;
tn_str * v35;
float v36;
tn_str * v37;
float v38;
tn_str * v39;
float v40;
S_game_rows_At v41;
int32_t v42;
tn_arr * v43;
int32_t v44;
tn_str * v45;
S_vec3 v46;
tn_str * v47;
float v48;
tn_arr * t_1 = tn_del_arr_new(0, 18, 4, 3727, 42513465405);
((float *)t_1->p)[0] = (200.0f);
((float *)t_1->p)[1] = (-40.0f);
((float *)t_1->p)[2] = (0.8f);
((float *)t_1->p)[3] = (0.8f);
((float *)t_1->p)[4] = (0.8f);
((float *)t_1->p)[5] = (2.0f);
((float *)t_1->p)[6] = (3.0f);
((float *)t_1->p)[7] = (20.0f);
((float *)t_1->p)[8] = (4000.0f);
((float *)t_1->p)[9] = (6.0f);
((float *)t_1->p)[10] = (1.2f);
((float *)t_1->p)[11] = (1.1f);
((float *)t_1->p)[12] = (400.0f);
((float *)t_1->p)[13] = (18.0f);
((float *)t_1->p)[14] = (0.0f);
((float *)t_1->p)[15] = (0.0f);
((float *)t_1->p)[16] = (1.0f);
((float *)t_1->p)[17] = (0.0f);
v1 = t_1;
static const struct { int32_t len; char d[6]; } s_2 = { 5, { 112,108,97,99,101,0 } };
S_game_rows_At t_3 = f_value_of_game_rows(v0, ((S_game_rows_At){ .f0 = 0 }), ((tn_str *)&s_2));
v2 = t_3;
int32_t t_4 = f_kind_of_game_rows(v0, v2);
if ((t_4 == 0)) {
S_vec3 t_5 = f_shader_new_vec3_float_float_float((0.0f), (1.0f), (0.0f));
f__put_place_config(v1, t_5);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_6 = tn_alloc(sizeof(V_caa9cd69_9));
#else
tn_enum * t_6 = tn_alloc(sizeof(V_9cbc26ad_9));
#endif
t_6->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_caa9cd69_9 *)t_6)->f0 = v1;
#else
((V_9cbc26ad_9 *)t_6)->f0 = v1;
#endif
return t_6;
}
int32_t t_7 = f_kind_of_game_rows(v0, v2);
if ((t_7 != 5)) {
static const struct { int32_t len; char d[26]; } s_8 = { 25, { 34,112,108,97,99,101,34,32,109,117,115,116,32,98,101,32,97,110,32,111,98,106,101,99,116,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_9 = tn_alloc(sizeof(V_93a359bc_10));
#else
tn_enum * t_9 = tn_alloc(sizeof(V_ea9277c9_10));
#endif
t_9->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_10 *)t_9)->f0 = ((tn_str *)&s_8);
#else
((V_ea9277c9_10 *)t_9)->f0 = ((tn_str *)&s_8);
#endif
return t_9;
}
int64_t t_10 = (int64_t)15;
float t_11;
static const struct { int32_t len; char d[21]; } s_12 = { 20, { 98,111,100,121,80,114,101,100,105,99,116,105,111,110,82,97,100,105,117,115,0 } };
tn_enum * t_13 = f__count_place_config(v0, v2, ((tn_str *)&s_12), 25);
tn_enum * t_14 = t_13;
switch (t_14->tag) {
case INT64_C(0):
{
v4 = ((V_78cd1142 *)t_14)->f0;
t_11 = v4;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v3 = ((V_93a359bc_33 *)t_14)->f0;
tn_enum * t_15 = tn_alloc(sizeof(V_93a359bc_10));
#else
v3 = ((V_ea9277c9_33 *)t_14)->f0;
tn_enum * t_15 = tn_alloc(sizeof(V_ea9277c9_10));
#endif
t_15->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_10 *)t_15)->f0 = v3;
#else
((V_ea9277c9_10 *)t_15)->f0 = v3;
#endif
return t_15;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v1->len, 0)) tn_panic(1, 42513465412, t_10, v1->len);
((float *)v1->p)[t_10] = t_11;
static const struct { int32_t len; char d[7]; } s_16 = { 6, { 115,112,97,119,110,115,0 } };
S_game_rows_At t_17 = f_value_of_game_rows(v0, v2, ((tn_str *)&s_16));
v5 = t_17;
int32_t t_18 = v5.f0;
if ((t_18 >= 0)) {
int32_t t_19 = f_size_of_game_rows(v0, v5);
v6 = t_19;
int32_t t_20 = f_kind_of_game_rows(v0, v5);
uint8_t t_21 = (t_20 != 4);
if (!t_21) {
t_21 = (v6 == 0);
}
uint8_t t_22 = t_21;
if (!t_22) {
t_22 = (v6 > 256);
}
if (t_22) {
static const struct { int32_t len; char d[41]; } s_23 = { 40, { 115,112,97,119,110,115,32,109,117,115,116,32,98,101,32,97,110,32,97,114,114,97,121,32,111,102,32,49,46,46,50,53,54,32,112,111,105,110,116,115,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_24 = tn_alloc(sizeof(V_93a359bc_10));
#else
tn_enum * t_24 = tn_alloc(sizeof(V_ea9277c9_10));
#endif
t_24->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_10 *)t_24)->f0 = ((tn_str *)&s_23);
#else
((V_ea9277c9_10 *)t_24)->f0 = ((tn_str *)&s_23);
#endif
return t_24;
}
int64_t t_25 = (int64_t)16;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)v1->len, 0)) tn_panic(1, 42513465417, t_25, v1->len);
((float *)v1->p)[t_25] = ((float)v6);
tn_arr * t_26 = f_list_of_game_rows(v0, v5);
v7 = t_26;
int32_t t_27 = v6;
tn_side sv0; tn_side_enter(&sv0);
char *m_28 = tn_mark();
int64_t dr_29 = tn_del_in();
{
for (v8 = 0; v8 < t_27; v8++) { tn_release(m_28); tn_del_round(dr_29);
S_vec3 t_30;
int64_t t_31 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)v7->len, 0)) tn_panic(1, 42513465419, t_31, v7->len);
S_game_rows_At t_32 = ((S_game_rows_At *)v7->p)[t_31];
static const struct { int32_t len; char d[8]; } s_33 = { 7, { 115,112,97,119,110,115,91,0 } };
_Alignas(8) char b_34[72];
tn_str * t_35 = tn_str_int_at(b_34, v8);
static const struct { int32_t len; char d[2]; } s_36 = { 1, { 93,0 } };
tn_str * t_37 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_33), t_35, ((tn_str *)&s_36) }, 3);
tn_enum * t_38 = f__vector_place_config(v0, t_32, t_37);
tn_enum * t_39 = t_38;
switch (t_39->tag) {
case INT64_C(0):
{
v10 = ((V_81f28ee5 *)t_39)->f0;
t_30 = v10;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v9 = ((V_93a359bc_89 *)t_39)->f0;
tn_enum * t_40 = tn_alloc(sizeof(V_93a359bc_10));
#else
v9 = ((V_ea9277c9_89 *)t_39)->f0;
tn_enum * t_40 = tn_alloc(sizeof(V_ea9277c9_10));
#endif
t_40->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_10 *)t_40)->f0 = v9;
#else
((V_ea9277c9_10 *)t_40)->f0 = v9;
#endif
tn_enum * t_41 = t_40;
tn_side_drop(&sv0);
tn_enum * t_42 = t_41;
tn_del_out(dr_29);
return t_42;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
tn_ks = &sv0; tn_ksd = 0;
f__put_place_config(v1, t_30);
}
tn_release(m_28); tn_del_round(dr_29);
}
tn_side_exit(&sv0); tn_del_out(dr_29);
} else {
S_vec3 t_43 = f_shader_new_vec3_float_float_float((0.0f), (1.0f), (0.0f));
f__put_place_config(v1, t_43);
}
int64_t t_44 = (int64_t)0;
float t_45;
static const struct { int32_t len; char d[10]; } s_46 = { 9, { 114,101,108,101,118,97,110,99,101,0 } };
int64_t t_47 = (int64_t)0;
if (__builtin_expect((uint64_t)t_47 >= (uint64_t)v1->len, 0)) tn_panic(1, 42513465423, t_47, v1->len);
float t_48 = ((float *)v1->p)[t_47];
tn_enum * t_49 = f__number_place_config(v0, v2, ((tn_str *)&s_46), t_48, (1.0f), (10000.0f));
tn_enum * t_50 = t_49;
switch (t_50->tag) {
case INT64_C(0):
{
v12 = ((V_78cd1142 *)t_50)->f0;
t_45 = v12;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v11 = ((V_93a359bc_33 *)t_50)->f0;
tn_enum * t_51 = tn_alloc(sizeof(V_93a359bc_10));
#else
v11 = ((V_ea9277c9_33 *)t_50)->f0;
tn_enum * t_51 = tn_alloc(sizeof(V_ea9277c9_10));
#endif
t_51->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_10 *)t_51)->f0 = v11;
#else
((V_ea9277c9_10 *)t_51)->f0 = v11;
#endif
return t_51;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)v1->len, 0)) tn_panic(1, 42513465423, t_44, v1->len);
((float *)v1->p)[t_44] = t_45;
int64_t t_52 = (int64_t)1;
float t_53;
static const struct { int32_t len; char d[6]; } s_54 = { 5, { 107,105,108,108,89,0 } };
int64_t t_55 = (int64_t)1;
if (__builtin_expect((uint64_t)t_55 >= (uint64_t)v1->len, 0)) tn_panic(1, 42513465424, t_55, v1->len);
float t_56 = ((float *)v1->p)[t_55];
tn_enum * t_57 = f__number_place_config(v0, v2, ((tn_str *)&s_54), t_56, (-10000.0f), (0.0f));
tn_enum * t_58 = t_57;
switch (t_58->tag) {
case INT64_C(0):
{
v14 = ((V_78cd1142 *)t_58)->f0;
t_53 = v14;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v13 = ((V_93a359bc_33 *)t_58)->f0;
tn_enum * t_59 = tn_alloc(sizeof(V_93a359bc_10));
#else
v13 = ((V_ea9277c9_33 *)t_58)->f0;
tn_enum * t_59 = tn_alloc(sizeof(V_ea9277c9_10));
#endif
t_59->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_10 *)t_59)->f0 = v13;
#else
((V_ea9277c9_10 *)t_59)->f0 = v13;
#endif
return t_59;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
if (__builtin_expect((uint64_t)t_52 >= (uint64_t)v1->len, 0)) tn_panic(1, 42513465424, t_52, v1->len);
((float *)v1->p)[t_52] = t_53;
static const struct { int32_t len; char d[9]; } s_60 = { 8, { 115,112,97,119,110,66,111,120,0 } };
S_game_rows_At t_61 = f_value_of_game_rows(v0, v2, ((tn_str *)&s_60));
v15 = t_61;
int32_t t_62 = f_kind_of_game_rows(v0, v15);
if ((t_62 == 5)) {
static const struct { int32_t len; char d[5]; } s_63 = { 4, { 115,105,122,101,0 } };
S_game_rows_At t_64 = f_value_of_game_rows(v0, v15, ((tn_str *)&s_63));
v16 = t_64;
int32_t t_65 = v16.f0;
if ((t_65 >= 0)) {
S_vec3 t_66;
static const struct { int32_t len; char d[14]; } s_67 = { 13, { 115,112,97,119,110,66,111,120,46,115,105,122,101,0 } };
tn_enum * t_68 = f__vector_place_config(v0, v16, ((tn_str *)&s_67));
tn_enum * t_69 = t_68;
switch (t_69->tag) {
case INT64_C(0):
{
v18 = ((V_81f28ee5 *)t_69)->f0;
t_66 = v18;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v17 = ((V_93a359bc_89 *)t_69)->f0;
tn_enum * t_70 = tn_alloc(sizeof(V_93a359bc_10));
#else
v17 = ((V_ea9277c9_89 *)t_69)->f0;
tn_enum * t_70 = tn_alloc(sizeof(V_ea9277c9_10));
#endif
t_70->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_10 *)t_70)->f0 = v17;
#else
((V_ea9277c9_10 *)t_70)->f0 = v17;
#endif
return t_70;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v19 = t_66;
float t_71 = v19.f0;
float t_72 = v19.f1;
float t_73 = v19.f2;
float t_74 = tn_min_f32(t_72, t_73);
float t_75 = tn_min_f32(t_71, t_74);
uint8_t t_76 = (t_75 < (0.05f));
if (!t_76) {
float t_77 = v19.f0;
float t_78 = v19.f1;
float t_79 = v19.f2;
float t_80 = tn_max_f32(t_78, t_79);
float t_81 = tn_max_f32(t_77, t_80);
t_76 = (t_81 > (10.0f));
}
if (t_76) {
static const struct { int32_t len; char d[31]; } s_82 = { 30, { 115,112,97,119,110,66,111,120,46,115,105,122,101,32,109,117,115,116,32,98,101,32,48,46,48,53,46,46,49,48,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_83 = tn_alloc(sizeof(V_93a359bc_10));
#else
tn_enum * t_83 = tn_alloc(sizeof(V_ea9277c9_10));
#endif
t_83->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_10 *)t_83)->f0 = ((tn_str *)&s_82);
#else
((V_ea9277c9_10 *)t_83)->f0 = ((tn_str *)&s_82);
#endif
return t_83;
}
int64_t t_84 = (int64_t)2;
float t_85 = v19.f0;
if (__builtin_expect((uint64_t)t_84 >= (uint64_t)v1->len, 0)) tn_panic(1, 42513465431, t_84, v1->len);
((float *)v1->p)[t_84] = t_85;
int64_t t_86 = ((int64_t)2 + (int64_t)1);
float t_87 = v19.f1;
if (__builtin_expect((uint64_t)t_86 >= (uint64_t)v1->len, 0)) tn_panic(1, 42513465432, t_86, v1->len);
((float *)v1->p)[t_86] = t_87;
int64_t t_88 = ((int64_t)2 + (int64_t)2);
float t_89 = v19.f2;
if (__builtin_expect((uint64_t)t_88 >= (uint64_t)v1->len, 0)) tn_panic(1, 42513465433, t_88, v1->len);
((float *)v1->p)[t_88] = t_89;
}
int64_t t_90 = (int64_t)5;
float t_91;
static const struct { int32_t len; char d[10]; } s_92 = { 9, { 112,101,114,83,101,99,111,110,100,0 } };
int64_t t_93 = (int64_t)5;
if (__builtin_expect((uint64_t)t_93 >= (uint64_t)v1->len, 0)) tn_panic(1, 42513465435, t_93, v1->len);
float t_94 = ((float *)v1->p)[t_93];
tn_enum * t_95 = f__number_place_config(v0, v15, ((tn_str *)&s_92), t_94, (0.0f), (60.0f));
tn_enum * t_96 = t_95;
switch (t_96->tag) {
case INT64_C(0):
{
v21 = ((V_78cd1142 *)t_96)->f0;
t_91 = v21;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v20 = ((V_93a359bc_33 *)t_96)->f0;
tn_enum * t_97 = tn_alloc(sizeof(V_93a359bc_10));
#else
v20 = ((V_ea9277c9_33 *)t_96)->f0;
tn_enum * t_97 = tn_alloc(sizeof(V_ea9277c9_10));
#endif
t_97->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_10 *)t_97)->f0 = v20;
#else
((V_ea9277c9_10 *)t_97)->f0 = v20;
#endif
return t_97;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
if (__builtin_expect((uint64_t)t_90 >= (uint64_t)v1->len, 0)) tn_panic(1, 42513465435, t_90, v1->len);
((float *)v1->p)[t_90] = t_91;
int64_t t_98 = (int64_t)6;
float t_99;
static const struct { int32_t len; char d[6]; } s_100 = { 5, { 98,117,114,115,116,0 } };
int64_t t_101 = (int64_t)6;
if (__builtin_expect((uint64_t)t_101 >= (uint64_t)v1->len, 0)) tn_panic(1, 42513465436, t_101, v1->len);
float t_102 = ((float *)v1->p)[t_101];
tn_enum * t_103 = f__number_place_config(v0, v15, ((tn_str *)&s_100), t_102, (1.0f), (100.0f));
tn_enum * t_104 = t_103;
switch (t_104->tag) {
case INT64_C(0):
{
v23 = ((V_78cd1142 *)t_104)->f0;
t_99 = v23;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v22 = ((V_93a359bc_33 *)t_104)->f0;
tn_enum * t_105 = tn_alloc(sizeof(V_93a359bc_10));
#else
v22 = ((V_ea9277c9_33 *)t_104)->f0;
tn_enum * t_105 = tn_alloc(sizeof(V_ea9277c9_10));
#endif
t_105->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_10 *)t_105)->f0 = v22;
#else
((V_ea9277c9_10 *)t_105)->f0 = v22;
#endif
return t_105;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
if (__builtin_expect((uint64_t)t_98 >= (uint64_t)v1->len, 0)) tn_panic(1, 42513465436, t_98, v1->len);
((float *)v1->p)[t_98] = t_99;
int64_t t_106 = (int64_t)7;
float t_107;
static const struct { int32_t len; char d[13]; } s_108 = { 12, { 109,97,120,80,101,114,80,108,97,121,101,114,0 } };
int64_t t_109 = (int64_t)7;
if (__builtin_expect((uint64_t)t_109 >= (uint64_t)v1->len, 0)) tn_panic(1, 42513465437, t_109, v1->len);
float t_110 = ((float *)v1->p)[t_109];
tn_enum * t_111 = f__number_place_config(v0, v15, ((tn_str *)&s_108), t_110, (0.0f), (1000.0f));
tn_enum * t_112 = t_111;
switch (t_112->tag) {
case INT64_C(0):
{
v25 = ((V_78cd1142 *)t_112)->f0;
t_107 = v25;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v24 = ((V_93a359bc_33 *)t_112)->f0;
tn_enum * t_113 = tn_alloc(sizeof(V_93a359bc_10));
#else
v24 = ((V_ea9277c9_33 *)t_112)->f0;
tn_enum * t_113 = tn_alloc(sizeof(V_ea9277c9_10));
#endif
t_113->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_10 *)t_113)->f0 = v24;
#else
((V_ea9277c9_10 *)t_113)->f0 = v24;
#endif
return t_113;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
float t_114 = floorf(t_107);
if (__builtin_expect((uint64_t)t_106 >= (uint64_t)v1->len, 0)) tn_panic(1, 42513465437, t_106, v1->len);
((float *)v1->p)[t_106] = t_114;
int64_t t_115 = (int64_t)8;
float t_116;
static const struct { int32_t len; char d[10]; } s_117 = { 9, { 109,97,120,66,111,100,105,101,115,0 } };
int64_t t_118 = (int64_t)8;
if (__builtin_expect((uint64_t)t_118 >= (uint64_t)v1->len, 0)) tn_panic(1, 42513465438, t_118, v1->len);
float t_119 = ((float *)v1->p)[t_118];
tn_enum * t_120 = f__number_place_config(v0, v15, ((tn_str *)&s_117), t_119, (1.0f), (65000.0f));
tn_enum * t_121 = t_120;
switch (t_121->tag) {
case INT64_C(0):
{
v27 = ((V_78cd1142 *)t_121)->f0;
t_116 = v27;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v26 = ((V_93a359bc_33 *)t_121)->f0;
tn_enum * t_122 = tn_alloc(sizeof(V_93a359bc_10));
#else
v26 = ((V_ea9277c9_33 *)t_121)->f0;
tn_enum * t_122 = tn_alloc(sizeof(V_ea9277c9_10));
#endif
t_122->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_10 *)t_122)->f0 = v26;
#else
((V_ea9277c9_10 *)t_122)->f0 = v26;
#endif
return t_122;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
float t_123 = floorf(t_116);
if (__builtin_expect((uint64_t)t_115 >= (uint64_t)v1->len, 0)) tn_panic(1, 42513465438, t_115, v1->len);
((float *)v1->p)[t_115] = t_123;
}
static const struct { int32_t len; char d[5]; } s_124 = { 4, { 112,117,115,104,0 } };
S_game_rows_At t_125 = f_value_of_game_rows(v0, v2, ((tn_str *)&s_124));
v28 = t_125;
int32_t t_126 = v28.f0;
if ((t_126 >= 0)) {
int32_t t_127 = f_kind_of_game_rows(v0, v28);
if ((t_127 != 5)) {
static const struct { int32_t len; char d[29]; } s_128 = { 28, { 112,108,97,99,101,46,112,117,115,104,32,109,117,115,116,32,98,101,32,97,110,32,111,98,106,101,99,116,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_129 = tn_alloc(sizeof(V_93a359bc_10));
#else
tn_enum * t_129 = tn_alloc(sizeof(V_ea9277c9_10));
#endif
t_129->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_10 *)t_129)->f0 = ((tn_str *)&s_128);
#else
((V_ea9277c9_10 *)t_129)->f0 = ((tn_str *)&s_128);
#endif
return t_129;
}
int64_t t_130 = (int64_t)14;
float t_131;
static const struct { int32_t len; char d[18]; } s_132 = { 17, { 108,97,103,67,111,109,112,101,110,115,97,116,105,111,110,77,115,0 } };
tn_enum * t_133 = f__count_place_config(v0, v28, ((tn_str *)&s_132), 250);
tn_enum * t_134 = t_133;
switch (t_134->tag) {
case INT64_C(0):
{
v30 = ((V_78cd1142 *)t_134)->f0;
t_131 = v30;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v29 = ((V_93a359bc_33 *)t_134)->f0;
tn_enum * t_135 = tn_alloc(sizeof(V_93a359bc_10));
#else
v29 = ((V_ea9277c9_33 *)t_134)->f0;
tn_enum * t_135 = tn_alloc(sizeof(V_ea9277c9_10));
#endif
t_135->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_10 *)t_135)->f0 = v29;
#else
((V_ea9277c9_10 *)t_135)->f0 = v29;
#endif
return t_135;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
if (__builtin_expect((uint64_t)t_130 >= (uint64_t)v1->len, 0)) tn_panic(1, 42513465443, t_130, v1->len);
((float *)v1->p)[t_130] = t_131;
int64_t t_136 = (int64_t)9;
float t_137;
static const struct { int32_t len; char d[6]; } s_138 = { 5, { 115,112,101,101,100,0 } };
int64_t t_139 = (int64_t)9;
if (__builtin_expect((uint64_t)t_139 >= (uint64_t)v1->len, 0)) tn_panic(1, 42513465444, t_139, v1->len);
float t_140 = ((float *)v1->p)[t_139];
tn_enum * t_141 = f__number_place_config(v0, v28, ((tn_str *)&s_138), t_140, (0.0f), (50.0f));
tn_enum * t_142 = t_141;
switch (t_142->tag) {
case INT64_C(0):
{
v32 = ((V_78cd1142 *)t_142)->f0;
t_137 = v32;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v31 = ((V_93a359bc_33 *)t_142)->f0;
tn_enum * t_143 = tn_alloc(sizeof(V_93a359bc_10));
#else
v31 = ((V_ea9277c9_33 *)t_142)->f0;
tn_enum * t_143 = tn_alloc(sizeof(V_ea9277c9_10));
#endif
t_143->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_10 *)t_143)->f0 = v31;
#else
((V_ea9277c9_10 *)t_143)->f0 = v31;
#endif
return t_143;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
if (__builtin_expect((uint64_t)t_136 >= (uint64_t)v1->len, 0)) tn_panic(1, 42513465444, t_136, v1->len);
((float *)v1->p)[t_136] = t_137;
int64_t t_144 = ((int64_t)9 + (int64_t)1);
float t_145;
static const struct { int32_t len; char d[7]; } s_146 = { 6, { 114,97,100,105,117,115,0 } };
int64_t t_147 = ((int64_t)9 + (int64_t)1);
if (__builtin_expect((uint64_t)t_147 >= (uint64_t)v1->len, 0)) tn_panic(1, 42513465445, t_147, v1->len);
float t_148 = ((float *)v1->p)[t_147];
tn_enum * t_149 = f__number_place_config(v0, v28, ((tn_str *)&s_146), t_148, (0.1f), (10.0f));
tn_enum * t_150 = t_149;
switch (t_150->tag) {
case INT64_C(0):
{
v34 = ((V_78cd1142 *)t_150)->f0;
t_145 = v34;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v33 = ((V_93a359bc_33 *)t_150)->f0;
tn_enum * t_151 = tn_alloc(sizeof(V_93a359bc_10));
#else
v33 = ((V_ea9277c9_33 *)t_150)->f0;
tn_enum * t_151 = tn_alloc(sizeof(V_ea9277c9_10));
#endif
t_151->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_10 *)t_151)->f0 = v33;
#else
((V_ea9277c9_10 *)t_151)->f0 = v33;
#endif
return t_151;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
if (__builtin_expect((uint64_t)t_144 >= (uint64_t)v1->len, 0)) tn_panic(1, 42513465445, t_144, v1->len);
((float *)v1->p)[t_144] = t_145;
int64_t t_152 = ((int64_t)9 + (int64_t)2);
float t_153;
static const struct { int32_t len; char d[6]; } s_154 = { 5, { 114,101,97,99,104,0 } };
int64_t t_155 = ((int64_t)9 + (int64_t)2);
if (__builtin_expect((uint64_t)t_155 >= (uint64_t)v1->len, 0)) tn_panic(1, 42513465446, t_155, v1->len);
float t_156 = ((float *)v1->p)[t_155];
tn_enum * t_157 = f__number_place_config(v0, v28, ((tn_str *)&s_154), t_156, (0.0f), (10.0f));
tn_enum * t_158 = t_157;
switch (t_158->tag) {
case INT64_C(0):
{
v36 = ((V_78cd1142 *)t_158)->f0;
t_153 = v36;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v35 = ((V_93a359bc_33 *)t_158)->f0;
tn_enum * t_159 = tn_alloc(sizeof(V_93a359bc_10));
#else
v35 = ((V_ea9277c9_33 *)t_158)->f0;
tn_enum * t_159 = tn_alloc(sizeof(V_ea9277c9_10));
#endif
t_159->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_10 *)t_159)->f0 = v35;
#else
((V_ea9277c9_10 *)t_159)->f0 = v35;
#endif
return t_159;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
if (__builtin_expect((uint64_t)t_152 >= (uint64_t)v1->len, 0)) tn_panic(1, 42513465446, t_152, v1->len);
((float *)v1->p)[t_152] = t_153;
int64_t t_160 = ((int64_t)9 + (int64_t)3);
float t_161;
static const struct { int32_t len; char d[8]; } s_162 = { 7, { 109,97,120,77,97,115,115,0 } };
int64_t t_163 = ((int64_t)9 + (int64_t)3);
if (__builtin_expect((uint64_t)t_163 >= (uint64_t)v1->len, 0)) tn_panic(1, 42513465447, t_163, v1->len);
float t_164 = ((float *)v1->p)[t_163];
tn_enum * t_165 = f__number_place_config(v0, v28, ((tn_str *)&s_162), t_164, (1.0f), (100000.0f));
tn_enum * t_166 = t_165;
switch (t_166->tag) {
case INT64_C(0):
{
v38 = ((V_78cd1142 *)t_166)->f0;
t_161 = v38;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v37 = ((V_93a359bc_33 *)t_166)->f0;
tn_enum * t_167 = tn_alloc(sizeof(V_93a359bc_10));
#else
v37 = ((V_ea9277c9_33 *)t_166)->f0;
tn_enum * t_167 = tn_alloc(sizeof(V_ea9277c9_10));
#endif
t_167->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_10 *)t_167)->f0 = v37;
#else
((V_ea9277c9_10 *)t_167)->f0 = v37;
#endif
return t_167;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
if (__builtin_expect((uint64_t)t_160 >= (uint64_t)v1->len, 0)) tn_panic(1, 42513465447, t_160, v1->len);
((float *)v1->p)[t_160] = t_161;
int64_t t_168 = (int64_t)13;
float t_169;
static const struct { int32_t len; char d[14]; } s_170 = { 13, { 99,111,111,108,100,111,119,110,84,105,99,107,115,0 } };
int64_t t_171 = (int64_t)13;
if (__builtin_expect((uint64_t)t_171 >= (uint64_t)v1->len, 0)) tn_panic(1, 42513465448, t_171, v1->len);
float t_172 = ((float *)v1->p)[t_171];
tn_enum * t_173 = f__number_place_config(v0, v28, ((tn_str *)&s_170), t_172, (1.0f), (600.0f));
tn_enum * t_174 = t_173;
switch (t_174->tag) {
case INT64_C(0):
{
v40 = ((V_78cd1142 *)t_174)->f0;
t_169 = v40;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v39 = ((V_93a359bc_33 *)t_174)->f0;
tn_enum * t_175 = tn_alloc(sizeof(V_93a359bc_10));
#else
v39 = ((V_ea9277c9_33 *)t_174)->f0;
tn_enum * t_175 = tn_alloc(sizeof(V_ea9277c9_10));
#endif
t_175->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_10 *)t_175)->f0 = v39;
#else
((V_ea9277c9_10 *)t_175)->f0 = v39;
#endif
return t_175;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
float t_176 = floorf(t_169);
if (__builtin_expect((uint64_t)t_168 >= (uint64_t)v1->len, 0)) tn_panic(1, 42513465448, t_168, v1->len);
((float *)v1->p)[t_168] = t_176;
}
static const struct { int32_t len; char d[7]; } s_177 = { 6, { 109,111,118,101,114,115,0 } };
S_game_rows_At t_178 = f_value_of_game_rows(v0, v2, ((tn_str *)&s_177));
v41 = t_178;
int32_t t_179 = f_size_of_game_rows(v0, v41);
v42 = t_179;
int32_t t_180 = f_kind_of_game_rows(v0, v41);
uint8_t t_181 = (t_180 != 0);
if (t_181) {
int32_t t_182 = f_kind_of_game_rows(v0, v41);
uint8_t t_183 = (t_182 != 4);
if (!t_183) {
t_183 = (v42 > 256);
}
t_181 = t_183;
}
if (t_181) {
static const struct { int32_t len; char d[47]; } s_184 = { 46, { 109,111,118,101,114,115,32,109,117,115,116,32,98,101,32,97,110,32,97,114,114,97,121,32,111,102,32,97,116,32,109,111,115,116,32,50,53,54,32,111,98,106,101,99,116,115,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_185 = tn_alloc(sizeof(V_93a359bc_10));
#else
tn_enum * t_185 = tn_alloc(sizeof(V_ea9277c9_10));
#endif
t_185->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_10 *)t_185)->f0 = ((tn_str *)&s_184);
#else
((V_ea9277c9_10 *)t_185)->f0 = ((tn_str *)&s_184);
#endif
return t_185;
}
int64_t t_186 = (int64_t)17;
if (__builtin_expect((uint64_t)t_186 >= (uint64_t)v1->len, 0)) tn_panic(1, 42513465453, t_186, v1->len);
((float *)v1->p)[t_186] = ((float)v42);
tn_arr * t_187 = f_list_of_game_rows(v0, v41);
v43 = t_187;
int32_t t_188 = v42;
tn_side sv1; tn_side_enter(&sv1);
char *m_189 = tn_mark();
int64_t dr_190 = tn_del_in();
{
for (v44 = 0; v44 < t_188; v44++) { tn_release(m_189); tn_del_round(dr_190);
int64_t t_191 = (int64_t)v44;
if (__builtin_expect((uint64_t)t_191 >= (uint64_t)v43->len, 0)) tn_panic(1, 42513465456, t_191, v43->len);
S_game_rows_At t_192 = ((S_game_rows_At *)v43->p)[t_191];
static const struct { int32_t len; char d[5]; } s_193 = { 4, { 98,111,100,121,0 } };
S_game_rows_At t_194 = f_value_of_game_rows(v0, t_192, ((tn_str *)&s_193));
static const struct { int32_t len; char d[1]; } s_195 = { 0, { 0 } };
tn_str * t_196 = f_word_game_rows(v0, t_194, ((tn_str *)&s_195));
static const struct { int32_t len; char d[1]; } s_197 = { 0, { 0 } };
if (((uint8_t)tn_streq(t_196, ((tn_str *)&s_197)))) {
static const struct { int32_t len; char d[8]; } s_198 = { 7, { 109,111,118,101,114,115,91,0 } };
_Alignas(8) char b_199[72];
tn_str * t_200 = tn_str_int_at(b_199, v44);
static const struct { int32_t len; char d[34]; } s_201 = { 33, { 93,46,98,111,100,121,32,109,117,115,116,32,110,97,109,101,32,97,32,107,105,110,101,109,97,116,105,99,32,98,111,100,121,0 } };
tn_str * t_202 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_198), t_200, ((tn_str *)&s_201) }, 3);
tn_str * t_203 = tn_keep_str(t_202, &sv1);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_204 = tn_alloc_in(&sv1, sizeof(V_93a359bc_10));
#else
tn_enum * t_204 = tn_alloc_in(&sv1, sizeof(V_ea9277c9_10));
#endif
t_204->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_10 *)t_204)->f0 = t_203;
#else
((V_ea9277c9_10 *)t_204)->f0 = t_203;
#endif
tn_enum * t_205 = t_204;
tn_side_exit(&sv1);
tn_enum * t_206 = t_205;
tn_del_out(dr_190);
return t_206;
}
S_vec3 t_207;
int64_t t_208 = (int64_t)v44;
if (__builtin_expect((uint64_t)t_208 >= (uint64_t)v43->len, 0)) tn_panic(1, 42513465457, t_208, v43->len);
S_game_rows_At t_209 = ((S_game_rows_At *)v43->p)[t_208];
static const struct { int32_t len; char d[7]; } s_210 = { 6, { 111,102,102,115,101,116,0 } };
S_game_rows_At t_211 = f_value_of_game_rows(v0, t_209, ((tn_str *)&s_210));
static const struct { int32_t len; char d[8]; } s_212 = { 7, { 109,111,118,101,114,115,91,0 } };
_Alignas(8) char b_213[72];
tn_str * t_214 = tn_str_int_at(b_213, v44);
static const struct { int32_t len; char d[9]; } s_215 = { 8, { 93,46,111,102,102,115,101,116,0 } };
tn_str * t_216 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_212), t_214, ((tn_str *)&s_215) }, 3);
tn_enum * t_217 = f__vector_place_config(v0, t_211, t_216);
tn_enum * t_218 = t_217;
switch (t_218->tag) {
case INT64_C(0):
{
v46 = ((V_81f28ee5 *)t_218)->f0;
t_207 = v46;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v45 = ((V_93a359bc_89 *)t_218)->f0;
tn_enum * t_219 = tn_alloc(sizeof(V_93a359bc_10));
#else
v45 = ((V_ea9277c9_89 *)t_218)->f0;
tn_enum * t_219 = tn_alloc(sizeof(V_ea9277c9_10));
#endif
t_219->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_10 *)t_219)->f0 = v45;
#else
((V_ea9277c9_10 *)t_219)->f0 = v45;
#endif
tn_enum * t_220 = t_219;
tn_side_drop(&sv1);
tn_enum * t_221 = t_220;
tn_del_out(dr_190);
return t_221;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
tn_ks = &sv1; tn_ksd = 0;
f__put_place_config(v1, t_207);
float t_222;
int64_t t_223 = (int64_t)v44;
if (__builtin_expect((uint64_t)t_223 >= (uint64_t)v43->len, 0)) tn_panic(1, 42513465458, t_223, v43->len);
S_game_rows_At t_224 = ((S_game_rows_At *)v43->p)[t_223];
static const struct { int32_t len; char d[7]; } s_225 = { 6, { 112,101,114,105,111,100,0 } };
tn_enum * t_226 = f__number_place_config(v0, t_224, ((tn_str *)&s_225), (8.0f), (0.5f), (600.0f));
tn_enum * t_227 = t_226;
switch (t_227->tag) {
case INT64_C(0):
{
v48 = ((V_78cd1142 *)t_227)->f0;
t_222 = v48;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v47 = ((V_93a359bc_33 *)t_227)->f0;
tn_enum * t_228 = tn_alloc(sizeof(V_93a359bc_10));
#else
v47 = ((V_ea9277c9_33 *)t_227)->f0;
tn_enum * t_228 = tn_alloc(sizeof(V_ea9277c9_10));
#endif
t_228->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_10 *)t_228)->f0 = v47;
#else
((V_ea9277c9_10 *)t_228)->f0 = v47;
#endif
tn_enum * t_229 = t_228;
tn_side_drop(&sv1);
tn_enum * t_230 = t_229;
tn_del_out(dr_190);
return t_230;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
tn_del_alive(v1, 0, 42513465458);
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 4, &sv1);
((float *)v1->p)[v1->len++] = t_222;
}
tn_release(m_189); tn_del_round(dr_190);
}
tn_side_exit(&sv1); tn_del_out(dr_190);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_231 = tn_alloc(sizeof(V_caa9cd69_9));
#else
tn_enum * t_231 = tn_alloc(sizeof(V_9cbc26ad_9));
#endif
t_231->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_caa9cd69_9 *)t_231)->f0 = v1;
#else
((V_9cbc26ad_9 *)t_231)->f0 = v1;
#endif
return t_231;
}
static tn_enum * f_delivery(S_game_rows_Doc * v0, int32_t v1) {
tn_arr * v2;
S_game_rows_At v3;
S_game_rows_Object * v4;
int32_t v5;
tn_str * v6;
tn_str * v7;
int32_t v8;
tn_str * v9;
int32_t v10;
tn_str * v11;
int32_t v12;
tn_arr * t_1 = tn_del_arr_new(0, 3, 4, 3724, 42513465465);
((int32_t *)t_1->p)[0] = (-1);
((int32_t *)t_1->p)[1] = (-1);
((int32_t *)t_1->p)[2] = (-1);
v2 = t_1;
static const struct { int32_t len; char d[8]; } s_2 = { 7, { 110,101,116,119,111,114,107,0 } };
S_game_rows_At t_3 = f_value_of_game_rows(v0, ((S_game_rows_At){ .f0 = 0 }), ((tn_str *)&s_2));
v3 = t_3;
int32_t t_4 = v3.f0;
if ((t_4 < 0)) {
#if __SIZEOF_POINTER__ == 8
tn_enum * t_5 = tn_alloc(sizeof(V_caa9cd69_11));
#else
tn_enum * t_5 = tn_alloc(sizeof(V_9cbc26ad_11));
#endif
t_5->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_caa9cd69_11 *)t_5)->f0 = v2;
#else
((V_9cbc26ad_11 *)t_5)->f0 = v2;
#endif
return t_5;
}
int32_t t_6 = f_kind_of_game_rows(v0, v3);
if ((t_6 != 5)) {
static const struct { int32_t len; char d[26]; } s_7 = { 25, { 110,101,116,119,111,114,107,32,109,117,115,116,32,98,101,32,97,110,32,111,98,106,101,99,116,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_8 = tn_alloc(sizeof(V_93a359bc_12));
#else
tn_enum * t_8 = tn_alloc(sizeof(V_ea9277c9_12));
#endif
t_8->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_12 *)t_8)->f0 = ((tn_str *)&s_7);
#else
((V_ea9277c9_12 *)t_8)->f0 = ((tn_str *)&s_7);
#endif
return t_8;
}
S_game_rows_Object * t_9 = f_object_of(v0, v3);
v4 = t_9;
tn_arr * t_10 = v4->f1;
int32_t t_11 = t_10->len;
int32_t t_12 = t_11;
int64_t l_13 = v2->len; void *d_13 = (void *)v2->p;
char *m_14 = tn_mark();
int64_t dr_15 = tn_del_in();
tn_arr *r_16 = v4->f1; int64_t l_16 = r_16 ? r_16->len : 0; void *d_16 = r_16 ? r_16->p : 0;
tn_arr *r_17 = v4->f2; int64_t l_17 = r_17 ? r_17->len : 0; void *d_17 = r_17 ? r_17->p : 0;
tn_arr *r_18 = v4->f2; int64_t l_18 = r_18 ? r_18->len : 0; void *d_18 = r_18 ? r_18->p : 0;
tn_arr *r_19 = v4->f2; int64_t l_19 = r_19 ? r_19->len : 0; void *d_19 = r_19 ? r_19->p : 0;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t_12, l_16) && tn_fits(INT64_C(0), 0, t_12, l_17) && tn_fits(INT64_C(0), 0, t_12, l_18) && tn_fits(INT64_C(0), 0, t_12, l_19), 1, 1.0)) {
for (v5 = 0; v5 < t_12; v5++) { tn_release(m_14); tn_del_round(dr_15);
int32_t t_20 = ((int32_t *)d_16)[(int64_t)v5];
tn_str * t_21 = f_text_of_game_rows(v0, t_20);
v6 = t_21;
static const struct { int32_t len; char d[13]; } s_22 = { 12, { 115,110,97,112,115,104,111,116,82,97,116,101,0 } };
if (((uint8_t)tn_streq(v6, ((tn_str *)&s_22)))) {
int64_t t_23 = (int64_t)0;
int32_t t_24;
S_game_rows_At t_25 = ((S_game_rows_At *)d_17)[(int64_t)v5];
static const struct { int32_t len; char d[9]; } s_26 = { 8, { 110,101,116,119,111,114,107,46,0 } };
tn_str * t_27 = tn_concat(((tn_str *)&s_26), v6);
tn_enum * t_28 = f__whole_place_config(v0, t_25, t_27, 1, 120);
tn_enum * t_29 = t_28;
switch (t_29->tag) {
case INT64_C(0):
{
v8 = ((V_c7488975 *)t_29)->f0;
t_24 = v8;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v7 = ((V_93a359bc_11 *)t_29)->f0;
tn_enum * t_30 = tn_alloc(sizeof(V_93a359bc_12));
#else
v7 = ((V_ea9277c9_11 *)t_29)->f0;
tn_enum * t_30 = tn_alloc(sizeof(V_ea9277c9_12));
#endif
t_30->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_12 *)t_30)->f0 = v7;
#else
((V_ea9277c9_12 *)t_30)->f0 = v7;
#endif
tn_enum * t_31 = t_30;
tn_del_out(dr_15);
return t_31;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
int32_t t_32 = t_24 < v1 ? t_24 : v1;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)l_13, 0)) tn_panic(1, 42513465473, t_23, l_13);
((int32_t *)d_13)[t_23] = t_32;
} else {
static const struct { int32_t len; char d[15]; } s_33 = { 14, { 98,121,116,101,115,80,101,114,83,101,99,111,110,100,0 } };
if (((uint8_t)tn_streq(v6, ((tn_str *)&s_33)))) {
int64_t t_34 = (int64_t)1;
int32_t t_35;
S_game_rows_At t_36 = ((S_game_rows_At *)d_18)[(int64_t)v5];
static const struct { int32_t len; char d[9]; } s_37 = { 8, { 110,101,116,119,111,114,107,46,0 } };
tn_str * t_38 = tn_concat(((tn_str *)&s_37), v6);
tn_enum * t_39 = f__whole_place_config(v0, t_36, t_38, 4096, 10000000);
tn_enum * t_40 = t_39;
switch (t_40->tag) {
case INT64_C(0):
{
v10 = ((V_c7488975 *)t_40)->f0;
t_35 = v10;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v9 = ((V_93a359bc_11 *)t_40)->f0;
tn_enum * t_41 = tn_alloc(sizeof(V_93a359bc_12));
#else
v9 = ((V_ea9277c9_11 *)t_40)->f0;
tn_enum * t_41 = tn_alloc(sizeof(V_ea9277c9_12));
#endif
t_41->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_12 *)t_41)->f0 = v9;
#else
((V_ea9277c9_12 *)t_41)->f0 = v9;
#endif
tn_enum * t_42 = t_41;
tn_del_out(dr_15);
return t_42;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)l_13, 0)) tn_panic(1, 42513465475, t_34, l_13);
((int32_t *)d_13)[t_34] = t_35;
} else {
static const struct { int32_t len; char d[17]; } s_43 = { 16, { 109,97,120,83,110,97,112,115,104,111,116,66,121,116,101,115,0 } };
if (((uint8_t)tn_streq(v6, ((tn_str *)&s_43)))) {
int64_t t_44 = (int64_t)2;
int32_t t_45;
S_game_rows_At t_46 = ((S_game_rows_At *)d_19)[(int64_t)v5];
static const struct { int32_t len; char d[9]; } s_47 = { 8, { 110,101,116,119,111,114,107,46,0 } };
tn_str * t_48 = tn_concat(((tn_str *)&s_47), v6);
tn_enum * t_49 = f__whole_place_config(v0, t_46, t_48, 512, 120000);
tn_enum * t_50 = t_49;
switch (t_50->tag) {
case INT64_C(0):
{
v12 = ((V_c7488975 *)t_50)->f0;
t_45 = v12;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v11 = ((V_93a359bc_11 *)t_50)->f0;
tn_enum * t_51 = tn_alloc(sizeof(V_93a359bc_12));
#else
v11 = ((V_ea9277c9_11 *)t_50)->f0;
tn_enum * t_51 = tn_alloc(sizeof(V_ea9277c9_12));
#endif
t_51->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_12 *)t_51)->f0 = v11;
#else
((V_ea9277c9_12 *)t_51)->f0 = v11;
#endif
tn_enum * t_52 = t_51;
tn_del_out(dr_15);
return t_52;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)l_13, 0)) tn_panic(1, 42513465477, t_44, l_13);
((int32_t *)d_13)[t_44] = t_45;
} else {
static const struct { int32_t len; char d[25]; } s_53 = { 24, { 117,110,107,110,111,119,110,32,110,101,116,119,111,114,107,32,112,114,111,112,101,114,116,121,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_54 = tn_alloc(sizeof(V_93a359bc_12));
#else
tn_enum * t_54 = tn_alloc(sizeof(V_ea9277c9_12));
#endif
t_54->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_12 *)t_54)->f0 = ((tn_str *)&s_53);
#else
((V_ea9277c9_12 *)t_54)->f0 = ((tn_str *)&s_53);
#endif
tn_enum * t_55 = t_54;
tn_del_out(dr_15);
return t_55;
}
}
}
}
} else {
for (v5 = 0; v5 < t_12; v5++) { tn_release(m_14); tn_del_round(dr_15);
tn_arr * t_56 = v4->f1;
int64_t t_57 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_57 >= (uint64_t)t_56->len, 0)) tn_panic(1, 42513465471, t_57, t_56->len);
int32_t t_58 = ((int32_t *)t_56->p)[t_57];
tn_str * t_59 = f_text_of_game_rows(v0, t_58);
v6 = t_59;
static const struct { int32_t len; char d[13]; } s_60 = { 12, { 115,110,97,112,115,104,111,116,82,97,116,101,0 } };
if (((uint8_t)tn_streq(v6, ((tn_str *)&s_60)))) {
int64_t t_61 = (int64_t)0;
int32_t t_62;
tn_arr * t_63 = v4->f2;
int64_t t_64 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_64 >= (uint64_t)t_63->len, 0)) tn_panic(1, 42513465473, t_64, t_63->len);
S_game_rows_At t_65 = ((S_game_rows_At *)t_63->p)[t_64];
static const struct { int32_t len; char d[9]; } s_66 = { 8, { 110,101,116,119,111,114,107,46,0 } };
tn_str * t_67 = tn_concat(((tn_str *)&s_66), v6);
tn_enum * t_68 = f__whole_place_config(v0, t_65, t_67, 1, 120);
tn_enum * t_69 = t_68;
switch (t_69->tag) {
case INT64_C(0):
{
v8 = ((V_c7488975 *)t_69)->f0;
t_62 = v8;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v7 = ((V_93a359bc_11 *)t_69)->f0;
tn_enum * t_70 = tn_alloc(sizeof(V_93a359bc_12));
#else
v7 = ((V_ea9277c9_11 *)t_69)->f0;
tn_enum * t_70 = tn_alloc(sizeof(V_ea9277c9_12));
#endif
t_70->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_12 *)t_70)->f0 = v7;
#else
((V_ea9277c9_12 *)t_70)->f0 = v7;
#endif
tn_enum * t_71 = t_70;
tn_del_out(dr_15);
return t_71;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
int32_t t_72 = t_62 < v1 ? t_62 : v1;
if (__builtin_expect((uint64_t)t_61 >= (uint64_t)l_13, 0)) tn_panic(1, 42513465473, t_61, l_13);
((int32_t *)d_13)[t_61] = t_72;
} else {
static const struct { int32_t len; char d[15]; } s_73 = { 14, { 98,121,116,101,115,80,101,114,83,101,99,111,110,100,0 } };
if (((uint8_t)tn_streq(v6, ((tn_str *)&s_73)))) {
int64_t t_74 = (int64_t)1;
int32_t t_75;
tn_arr * t_76 = v4->f2;
int64_t t_77 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_77 >= (uint64_t)t_76->len, 0)) tn_panic(1, 42513465475, t_77, t_76->len);
S_game_rows_At t_78 = ((S_game_rows_At *)t_76->p)[t_77];
static const struct { int32_t len; char d[9]; } s_79 = { 8, { 110,101,116,119,111,114,107,46,0 } };
tn_str * t_80 = tn_concat(((tn_str *)&s_79), v6);
tn_enum * t_81 = f__whole_place_config(v0, t_78, t_80, 4096, 10000000);
tn_enum * t_82 = t_81;
switch (t_82->tag) {
case INT64_C(0):
{
v10 = ((V_c7488975 *)t_82)->f0;
t_75 = v10;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v9 = ((V_93a359bc_11 *)t_82)->f0;
tn_enum * t_83 = tn_alloc(sizeof(V_93a359bc_12));
#else
v9 = ((V_ea9277c9_11 *)t_82)->f0;
tn_enum * t_83 = tn_alloc(sizeof(V_ea9277c9_12));
#endif
t_83->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_12 *)t_83)->f0 = v9;
#else
((V_ea9277c9_12 *)t_83)->f0 = v9;
#endif
tn_enum * t_84 = t_83;
tn_del_out(dr_15);
return t_84;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
if (__builtin_expect((uint64_t)t_74 >= (uint64_t)l_13, 0)) tn_panic(1, 42513465475, t_74, l_13);
((int32_t *)d_13)[t_74] = t_75;
} else {
static const struct { int32_t len; char d[17]; } s_85 = { 16, { 109,97,120,83,110,97,112,115,104,111,116,66,121,116,101,115,0 } };
if (((uint8_t)tn_streq(v6, ((tn_str *)&s_85)))) {
int64_t t_86 = (int64_t)2;
int32_t t_87;
tn_arr * t_88 = v4->f2;
int64_t t_89 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_89 >= (uint64_t)t_88->len, 0)) tn_panic(1, 42513465477, t_89, t_88->len);
S_game_rows_At t_90 = ((S_game_rows_At *)t_88->p)[t_89];
static const struct { int32_t len; char d[9]; } s_91 = { 8, { 110,101,116,119,111,114,107,46,0 } };
tn_str * t_92 = tn_concat(((tn_str *)&s_91), v6);
tn_enum * t_93 = f__whole_place_config(v0, t_90, t_92, 512, 120000);
tn_enum * t_94 = t_93;
switch (t_94->tag) {
case INT64_C(0):
{
v12 = ((V_c7488975 *)t_94)->f0;
t_87 = v12;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v11 = ((V_93a359bc_11 *)t_94)->f0;
tn_enum * t_95 = tn_alloc(sizeof(V_93a359bc_12));
#else
v11 = ((V_ea9277c9_11 *)t_94)->f0;
tn_enum * t_95 = tn_alloc(sizeof(V_ea9277c9_12));
#endif
t_95->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_12 *)t_95)->f0 = v11;
#else
((V_ea9277c9_12 *)t_95)->f0 = v11;
#endif
tn_enum * t_96 = t_95;
tn_del_out(dr_15);
return t_96;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
if (__builtin_expect((uint64_t)t_86 >= (uint64_t)l_13, 0)) tn_panic(1, 42513465477, t_86, l_13);
((int32_t *)d_13)[t_86] = t_87;
} else {
static const struct { int32_t len; char d[25]; } s_97 = { 24, { 117,110,107,110,111,119,110,32,110,101,116,119,111,114,107,32,112,114,111,112,101,114,116,121,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_98 = tn_alloc(sizeof(V_93a359bc_12));
#else
tn_enum * t_98 = tn_alloc(sizeof(V_ea9277c9_12));
#endif
t_98->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_12 *)t_98)->f0 = ((tn_str *)&s_97);
#else
((V_ea9277c9_12 *)t_98)->f0 = ((tn_str *)&s_97);
#endif
tn_enum * t_99 = t_98;
tn_del_out(dr_15);
return t_99;
}
}
}
}
tn_release(m_14); tn_del_round(dr_15);
}
 tn_del_out(dr_15);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_100 = tn_alloc(sizeof(V_caa9cd69_11));
#else
tn_enum * t_100 = tn_alloc(sizeof(V_9cbc26ad_11));
#endif
t_100->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_caa9cd69_11 *)t_100)->f0 = v2;
#else
((V_9cbc26ad_11 *)t_100)->f0 = v2;
#endif
return t_100;
}
static inline void f_head_place_door(int32_t v0, tn_arr * v1) {
int64_t t_1 = (int64_t)0;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v1->len, 0)) tn_panic(1, 108364038162, t_1, v1->len);
((tn_u8 *)v1->p)[t_1] = 80;
int64_t t_2 = (int64_t)1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v1->len, 0)) tn_panic(1, 108364038163, t_2, v1->len);
((tn_u8 *)v1->p)[t_2] = 76;
int64_t t_3 = (int64_t)2;
if (__builtin_expect((uint8_t)v0 != v0, 0)) tn_panic(17, 108364038164, v0, 1);
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v1->len, 0)) tn_panic(1, 108364038164, t_3, v1->len);
((tn_u8 *)v1->p)[t_3] = v0;
}
static inline uint8_t f__is_place_door(tn_arr * v0, int32_t v1) {
int32_t t_1 = v0->len;
uint8_t t_2 = (t_1 >= 3);
if (t_2) {
int64_t t_3 = (int64_t)0;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 108364038167, t_3, v0->len);
int32_t t_4 = ((tn_u8 *)v0->p)[t_3];
t_2 = (t_4 == 80);
}
uint8_t t_5 = t_2;
if (t_5) {
int64_t t_6 = (int64_t)1;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v0->len, 0)) tn_panic(1, 108364038167, t_6, v0->len);
int32_t t_7 = ((tn_u8 *)v0->p)[t_6];
t_5 = (t_7 == 76);
}
uint8_t t_8 = t_5;
if (t_8) {
int64_t t_9 = (int64_t)2;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v0->len, 0)) tn_panic(1, 108364038167, t_9, v0->len);
int32_t t_10 = ((tn_u8 *)v0->p)[t_9];
t_8 = (t_10 == v1);
}
return t_8;
}
static inline int32_t f_guest(tn_arr * v0, tn_arr * v1) {
int32_t v2;
int32_t v3;
v2 = 0;
tn_arr * t_1 = v0;
int32_t t_2 = t_1->len;
int64_t l_3 = v1->len; void *d_3 = (void *)v1->p;
if (tn_counts(v2, INT64_C(1), t_2)) {
for (int64_t it_1 = 0; it_1 < t_2; it_1++) { 
v3 = ((tn_u8 *)t_1->p)[it_1];
if ((v2 == 24)) {
break;
}
uint8_t t_4 = (v3 >= 97);
if (t_4) {
t_4 = (v3 <= 122);
}
uint8_t t_5 = t_4;
if (!t_5) {
uint8_t t_6 = (v3 >= 65);
if (t_6) {
t_6 = (v3 <= 90);
}
t_5 = t_6;
}
uint8_t t_7 = t_5;
if (!t_7) {
uint8_t t_8 = (v3 >= 48);
if (t_8) {
t_8 = (v3 <= 57);
}
t_7 = t_8;
}
uint8_t t_9 = t_7;
if (!t_9) {
t_9 = (v3 == 45);
}
uint8_t t_10 = t_9;
if (!t_10) {
t_10 = (v3 == 95);
}
if (t_10) {
int64_t t_11 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)l_3, 0)) tn_panic(1, 108364038175, t_11, l_3);
((tn_u8 *)d_3)[t_11] = v3;
v2 = (v2 + 1);
}
}

} else
for (int64_t it_1 = 0; it_1 < t_2; it_1++) { 
v3 = ((tn_u8 *)t_1->p)[it_1];
if ((v2 == 24)) {
break;
}
uint8_t t_12 = (v3 >= 97);
if (t_12) {
t_12 = (v3 <= 122);
}
uint8_t t_13 = t_12;
if (!t_13) {
uint8_t t_14 = (v3 >= 65);
if (t_14) {
t_14 = (v3 <= 90);
}
t_13 = t_14;
}
uint8_t t_15 = t_13;
if (!t_15) {
uint8_t t_16 = (v3 >= 48);
if (t_16) {
t_16 = (v3 <= 57);
}
t_15 = t_16;
}
uint8_t t_17 = t_15;
if (!t_17) {
t_17 = (v3 == 45);
}
uint8_t t_18 = t_17;
if (!t_18) {
t_18 = (v3 == 95);
}
if (t_18) {
int64_t t_19 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)l_3, 0)) tn_panic(1, 108364038175, t_19, l_3);
((tn_u8 *)d_3)[t_19] = v3;
int32_t t_20; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_20), 0)) tn_panic(217, 108364038176, 0, 0);
v2 = t_20;
}
}


return v2;
}
static inline int32_t f_hello_place_door(tn_arr * v0, tn_arr * v1, tn_arr * v2) {
tn_arr * v3;
int32_t v4;
int32_t v5;
int32_t v6;
int32_t v7;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
f_head_place_door(72, v2);
int64_t t_2 = (int64_t)3;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v2->len, 0)) tn_panic(1, 108364038185, t_2, v2->len);
((tn_u8 *)v2->p)[t_2] = 1;
tn_arr * t_3 = tn_arr_fill(24, &(uint8_t){ 0 }, 1, 108364038186);
v3 = t_3;
int32_t t_4 = f_guest(v0, v3);
v4 = t_4;
int64_t t_5 = (int64_t)4;
if (__builtin_expect((uint8_t)v4 != v4, 0)) tn_panic(17, 108364038188, v4, 1);
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v2->len, 0)) tn_panic(1, 108364038188, t_5, v2->len);
((tn_u8 *)v2->p)[t_5] = v4;
int32_t t_6 = v4;
int64_t l_7 = v2->len; void *d_7 = (void *)v2->p;
int64_t l_8 = v3->len; void *d_8 = (void *)v3->p;
int64_t t_9 = 5;
int64_t t_10 = INT64_C(0) + t_9;
if (__builtin_expect_with_probability(tn_fits_int(t_10, 0, t_6) && tn_fits(t_10, 0, t_6, l_7) && tn_fits(INT64_C(0), 0, t_6, l_8), 1, 1.0)) {
for (v5 = 0; v5 < t_6; v5++) { 
int64_t t_11 = ((int64_t)5 + (int64_t)v5);
int32_t t_12 = ((tn_u8 *)d_8)[(int64_t)v5];
((tn_u8 *)d_7)[t_11] = t_12;
}
} else {
for (v5 = 0; v5 < t_6; v5++) { 
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(5, v5, &t_13), 0)) tn_panic(217, 108364038189, 0, 0);
int64_t t_14 = (int64_t)t_13;
int64_t t_15 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)l_8, 0)) tn_panic(1, 108364038189, t_15, l_8);
int32_t t_16 = ((tn_u8 *)d_8)[t_15];
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)l_7, 0)) tn_panic(1, 108364038189, t_14, l_7);
((tn_u8 *)d_7)[t_14] = t_16;
}

}

int32_t t_17 = v1->len;
int32_t t_18 = 512 < t_17 ? 512 : t_17;
v6 = t_18;
int32_t t_19; if (__builtin_expect(__builtin_add_overflow(5, v4, &t_19), 0)) tn_panic(217, 108364038191, 0, 0);
f_put_le(v2, t_19, ((uint64_t)((int64_t)v6)), 2);
int32_t t_20 = v6;
int64_t l_21 = v2->len; void *d_21 = (void *)v2->p;
int64_t l_22 = v1->len; void *d_22 = (void *)v1->p;
int64_t t_23 = 7;
int64_t t_24 = v4;
int64_t t_25 = t_23 + t_24;
int64_t t_26 = INT64_C(0) + t_25;
if (__builtin_expect_with_probability(t_25 == (int32_t)t_25 && tn_fits_int(t_26, 0, t_20) && tn_fits(t_26, 0, t_20, l_21) && tn_fits(INT64_C(0), 0, t_20, l_22), 1, 1.0)) {
for (v7 = 0; v7 < t_20; v7++) { 
int64_t t_27 = (((int64_t)7 + (int64_t)v4) + (int64_t)v7);
int32_t t_28 = ((tn_u8 *)d_22)[(int64_t)v7];
((tn_u8 *)d_21)[t_27] = t_28;
}
} else {
for (v7 = 0; v7 < t_20; v7++) { 
int32_t t_29; if (__builtin_expect(__builtin_add_overflow(7, v4, &t_29), 0)) tn_panic(217, 108364038192, 0, 0);
int32_t t_30; if (__builtin_expect(__builtin_add_overflow(t_29, v7, &t_30), 0)) tn_panic(217, 108364038192, 0, 0);
int64_t t_31 = (int64_t)t_30;
int64_t t_32 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)l_22, 0)) tn_panic(1, 108364038192, t_32, l_22);
int32_t t_33 = ((tn_u8 *)d_22)[t_32];
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)l_21, 0)) tn_panic(1, 108364038192, t_31, l_21);
((tn_u8 *)d_21)[t_31] = t_33;
}

}

int32_t t_34; if (__builtin_expect(__builtin_add_overflow(7, v4, &t_34), 0)) tn_panic(217, 108364038193, 0, 0);
int32_t t_35; if (__builtin_expect(__builtin_add_overflow(t_34, v6, &t_35), 0)) tn_panic(217, 108364038193, 0, 0);
int32_t t_36 = t_35;
tn_release(mark); tn_del_out(dr_1); return t_36;
}
static inline S_place_door_PlaceHello f_read_hello_place_door(tn_arr * v0) {
S_place_door_PlaceHello v1;
v1 = ((S_place_door_PlaceHello){ .f0 = 0, .f1 = 0, .f2 = 0, .f3 = 0 });
uint8_t t_1 = f__is_place_door(v0, 72);
uint8_t t_2 = (!t_1);
if (!t_2) {
int32_t t_3 = v0->len;
t_2 = (t_3 < 7);
}
uint8_t t_4 = t_2;
if (!t_4) {
int64_t t_5 = (int64_t)3;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v0->len, 0)) tn_panic(1, 108364038205, t_5, v0->len);
int32_t t_6 = ((tn_u8 *)v0->p)[t_5];
t_4 = (t_6 != 1);
}
if (t_4) {
return v1;
}
int64_t t_7 = (int64_t)4;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v0->len, 0)) tn_panic(1, 108364038206, t_7, v0->len);
int32_t t_8 = ((tn_u8 *)v0->p)[t_7];
v1.f0 = t_8;
int32_t t_9 = v1.f0;
uint8_t t_10 = (t_9 > 24);
if (!t_10) {
int32_t t_11 = v1.f0;
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(7, t_11, &t_12), 0)) tn_panic(217, 108364038207, 0, 0);
int32_t t_13 = v0->len;
t_10 = (t_12 > t_13);
}
if (t_10) {
return v1;
}
int32_t t_14 = v1.f0;
int32_t t_15; if (__builtin_expect(__builtin_add_overflow(7, t_14, &t_15), 0)) tn_panic(217, 108364038208, 0, 0);
v1.f1 = t_15;
int32_t t_16 = v1.f0;
int32_t t_17; if (__builtin_expect(__builtin_add_overflow(5, t_16, &t_17), 0)) tn_panic(217, 108364038209, 0, 0);
uint64_t t_18 = f_get_le(v0, t_17, 2);
if (__builtin_expect(t_18 > INT32_MAX, 0)) tn_panic(117, 108364038209, t_18, 4);
v1.f2 = ((int32_t)t_18);
int32_t t_19 = v1.f2;
uint8_t t_20 = (t_19 <= 512);
if (t_20) {
int32_t t_21 = v1.f1;
int32_t t_22 = v1.f2;
int32_t t_23; if (__builtin_expect(__builtin_add_overflow(t_21, t_22, &t_23), 0)) tn_panic(217, 108364038210, 0, 0);
int32_t t_24 = v0->len;
t_20 = (t_23 == t_24);
}
v1.f3 = t_20;
return v1;
}
static inline uint8_t f_is_proof(tn_arr * v0, int32_t v1) {
uint8_t t_1 = f__is_place_door(v0, 80);
uint8_t t_2 = t_1;
if (t_2) {
int32_t t_3 = v0->len;
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(3, v1, &t_4), 0)) tn_panic(217, 108364038215, 0, 0);
t_2 = (t_3 == t_4);
}
return t_2;
}
static inline S_place_door_PlaceReply f_reply_place_door(tn_arr * v0, uint8_t v1) {
uint8_t t_1 = v1;
if (t_1) {
uint8_t t_2 = f__is_place_door(v0, 67);
t_1 = t_2;
}
uint8_t t_3 = t_1;
if (t_3) {
int32_t t_4 = v0->len;
t_3 = (t_4 == (3 + 32));
}
if (t_3) {
return ((S_place_door_PlaceReply){ .f0 = 67, .f1 = 0 });
}
uint8_t t_5 = f__is_place_door(v0, 65);
uint8_t t_6 = t_5;
if (t_6) {
int32_t t_7 = v0->len;
t_6 = (t_7 >= 4);
}
uint8_t t_8 = t_6;
if (t_8) {
int32_t t_9 = v0->len;
int64_t t_10 = (int64_t)3;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v0->len, 0)) tn_panic(1, 108364038225, t_10, v0->len);
int32_t t_11 = ((tn_u8 *)v0->p)[t_10];
t_8 = (t_9 == (4 + t_11));
}
if (t_8) {
return ((S_place_door_PlaceReply){ .f0 = 65, .f1 = 0 });
}
int32_t t_12;
uint8_t t_13 = f__is_place_door(v0, 82);
uint8_t t_14 = t_13;
if (t_14) {
int32_t t_15 = v0->len;
t_14 = (t_15 == 4);
}
uint8_t t_16 = t_14;
switch (t_16) {
case INT64_C(1):
{
int64_t t_17 = (int64_t)3;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)v0->len, 0)) tn_panic(1, 108364038226, t_17, v0->len);
int32_t t_18 = ((tn_u8 *)v0->p)[t_17];
t_12 = t_18;
break;
}
default: {
t_12 = 5;
break;
}
}
return ((S_place_door_PlaceReply){ .f0 = 82, .f1 = t_12 });
}
static inline int32_t f__next_place_door(tn_arr * v0, int32_t v1, int32_t v2, int32_t v3) {
int32_t v4;
int32_t t_1 = v3;
int64_t l_2 = v0->len; void *d_2 = (void *)v0->p;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), v2, t_1, l_2), 1, 1.0)) {
for (v4 = v2; v4 < t_1; v4++) { 
int32_t t_3 = ((tn_u8 *)d_2)[(int64_t)v4];
if ((t_3 == v1)) {
return v4;
}
}
} else {
for (v4 = v2; v4 < t_1; v4++) { 
int64_t t_4 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)l_2, 0)) tn_panic(1, 108364038232, t_4, l_2);
int32_t t_5 = ((tn_u8 *)d_2)[t_4];
if ((t_5 == v1)) {
return v4;
}
}

}

return (-1);
}
static inline S_place_door_PlaceSource f_source_place_door(tn_arr * v0) {
int32_t v1;
int32_t v2;
int32_t v3;
int32_t v4;
int32_t v5;
int32_t v6;
int32_t t_1 = v0->len;
int32_t t_2 = f__next_place_door(v0, 32, 0, t_1);
v1 = t_2;
int32_t t_3; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_3), 0)) tn_panic(217, 108364038239, 0, 0);
v2 = t_3;
int32_t t_4;
uint8_t t_5 = (v1 < 0);
switch (t_5) {
case INT64_C(1):
{
t_4 = (-1);
break;
}
default: {
int32_t t_6 = v0->len;
int32_t t_7 = f__next_place_door(v0, 32, v2, t_6);
t_4 = t_7;
break;
}
}
v3 = t_4;
int32_t t_8;
uint8_t t_9 = (v3 < 0);
switch (t_9) {
case INT64_C(1):
{
int32_t t_10 = v0->len;
t_8 = t_10;
break;
}
default: {
t_8 = v3;
break;
}
}
v4 = t_8;
uint8_t t_11 = (v2 < v4);
if (t_11) {
int64_t t_12 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v0->len, 0)) tn_panic(1, 108364038242, t_12, v0->len);
int32_t t_13 = ((tn_u8 *)v0->p)[t_12];
t_11 = (t_13 == 91);
}
if (t_11) {
int32_t t_14 = f__next_place_door(v0, 93, v2, v4);
v5 = t_14;
int32_t t_15;
uint8_t t_16 = (v5 < 0);
switch (t_16) {
case INT64_C(1):
{
t_15 = 0;
break;
}
default: {
int32_t t_17; if (__builtin_expect(__builtin_add_overflow(v5, 1, &t_17), 0)) tn_panic(217, 108364038244, 0, 0);
int32_t t_18; if (__builtin_expect(__builtin_sub_overflow(t_17, v2, &t_18), 0)) tn_panic(217, 108364038244, 0, 0);
t_15 = t_18;
break;
}
}
return ((S_place_door_PlaceSource){ .f0 = v2, .f1 = t_15 });
}
int32_t t_19 = f__next_place_door(v0, 58, v2, v4);
v6 = t_19;
int32_t t_20;
uint8_t t_21 = (v6 >= 0);
if (t_21) {
int32_t t_22; if (__builtin_expect(__builtin_add_overflow(v6, 1, &t_22), 0)) tn_panic(217, 108364038247, 0, 0);
int32_t t_23 = f__next_place_door(v0, 58, t_22, v4);
t_21 = (t_23 < 0);
}
uint8_t t_24 = t_21;
switch (t_24) {
case INT64_C(1):
{
t_20 = v6;
break;
}
default: {
t_20 = v4;
break;
}
}
int32_t t_25; if (__builtin_expect(__builtin_sub_overflow(t_20, v2, &t_25), 0)) tn_panic(217, 108364038247, 0, 0);
return ((S_place_door_PlaceSource){ .f0 = v2, .f1 = t_25 });
}
static inline double f__filled_place_door(S_place_door_PlaceBucket v0, double v1, uint64_t v2) {
double t_1 = v0.f0;
uint64_t t_2 = v0.f1;
uint64_t t_3 = t_2 < v2 ? t_2 : v2;
return (t_1 + ((((double)(v2 - t_3)) / (1000.0)) * v1));
}
static inline uint8_t f_may_place_door(tn_arr * v0, double v1, double v2, uint64_t v3) {
double v4;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int64_t t_1 = (int64_t)0;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 108364038259, t_1, v0->len);
S_place_door_PlaceBucket t_2 = ((S_place_door_PlaceBucket *)v0->p)[t_1];
double t_3 = f__filled_place_door(t_2, v1, v3);
double t_4 = tn_min_f64(v2, t_3);
v4 = t_4;
int64_t t_5 = (int64_t)0;
double t_6;
uint8_t t_7 = (v4 < (1.0));
switch (t_7) {
case INT64_C(1):
{
t_6 = v4;
break;
}
default: {
t_6 = (v4 - (1.0));
break;
}
}
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v0->len, 0)) tn_panic(1, 108364038260, t_5, v0->len);
((S_place_door_PlaceBucket *)v0->p)[t_5] = ((S_place_door_PlaceBucket){ .f0 = t_6, .f1 = v3 });
return (v4 >= (1.0));
}
static inline uint8_t f_full_place_door(S_place_door_PlaceBucket v0, double v1, double v2, uint64_t v3) {
double t_1 = f__filled_place_door(v0, v1, v3);
return (t_1 >= v2);
}
static inline uint64_t f__roll_place_link(uint64_t v0) {
return ((v0 * UINT64_C(6364136223846793005)) + UINT64_C(1442695040888963407));
}
static inline S_place_link_PlaceTrip f_start_place_link(uint64_t v0) {
uint64_t t_1 = f__roll_place_link(v0);
S_place_link_PlaceTrip t_2 = (S_place_link_PlaceTrip){ .f0 = UINT64_C(0), .f1 = UINT64_C(0), .f2 = UINT64_C(0), .f3 = UINT64_C(0), .f4 = UINT64_C(0), .f5 = UINT64_C(0), .f6 = t_1, .f7 = INT64_C(0), .f8 = INT64_C(0), .f9 = INT64_C(0), .f10 = INT64_C(0), .f11 = INT64_C(0), .f12 = INT64_C(0), .f13 = INT64_C(0), .f14 = INT64_C(0), .f15 = INT64_C(0), .f16 = 0, .f17 = 0, .f18 = 0 };
return t_2;
}
static inline uint8_t f_over_place_link(S_place_link_PlaceTrip v0) {
int32_t t_1 = v0.f16;
uint8_t t_2 = (t_1 == 5);
if (!t_2) {
int32_t t_3 = v0.f16;
t_2 = (t_3 == 6);
}
return t_2;
}
static inline int32_t f_waiting_place_link(S_place_link_PlaceTrip v0) {
int32_t t_1;
uint8_t t_2 = v0.f17;
uint8_t t_3 = t_2;
switch (t_3) {
case INT64_C(1):
{
t_1 = 3;
break;
}
default: {
t_1 = 0;
break;
}
}
return t_1;
}
static inline void f_dial(tn_arr * v0, uint64_t v1) {
S_place_link_PlaceTrip v2;
int64_t t_1 = (int64_t)0;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 76806094911, t_1, v0->len);
S_place_link_PlaceTrip t_2 = ((S_place_link_PlaceTrip *)v0->p)[t_1];
v2 = t_2;
int64_t t_3 = (int64_t)0;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 76806094912, t_3, v0->len);
int64_t t_4 = v2.f8;
int64_t t_5 = (t_4 + INT64_C(1));
if (__builtin_expect((uint32_t)t_5 != t_5, 0)) tn_panic(17, 76806094912, t_5, 5);
((S_place_link_PlaceTrip *)v0->p)[t_3].f8 = t_5;
int64_t t_6 = (int64_t)0;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v0->len, 0)) tn_panic(1, 76806094913, t_6, v0->len);
((S_place_link_PlaceTrip *)v0->p)[t_6].f0 = v1;
int64_t t_7 = (int64_t)0;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v0->len, 0)) tn_panic(1, 76806094914, t_7, v0->len);
((S_place_link_PlaceTrip *)v0->p)[t_7].f2 = UINT64_C(0);
int64_t t_8 = (int64_t)0;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v0->len, 0)) tn_panic(1, 76806094915, t_8, v0->len);
((S_place_link_PlaceTrip *)v0->p)[t_8].f1 = v1;
}
static void f_lost_place_link(tn_arr * v0, S_place_link_PlacePatience v1, uint64_t v2, int32_t v3) {
S_place_link_PlaceTrip v4;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int64_t t_1 = (int64_t)0;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 76806094920, t_1, v0->len);
S_place_link_PlaceTrip t_2 = ((S_place_link_PlaceTrip *)v0->p)[t_1];
v4 = t_2;
v4.f18 = 0;
v4.f16 = v3;
uint8_t t_3 = f_over_place_link(v4);
if ((!t_3)) {
int64_t t_4;
int64_t t_5 = v4.f7;
uint8_t t_6 = (t_5 > INT64_C(0));
switch (t_6) {
case INT64_C(1):
{
int64_t t_7 = v4.f7;
int64_t t_8 = v1.f4;
int64_t t_9 = (t_7 * INT64_C(2));
int64_t t_10 = t_8 < t_9 ? t_8 : t_9;
t_4 = t_10;
break;
}
default: {
int64_t t_11 = v1.f3;
t_4 = t_11;
break;
}
}
if (__builtin_expect((uint32_t)t_4 != t_4, 0)) tn_panic(17, 76806094924, t_4, 5);
v4.f7 = t_4;
uint64_t t_12 = v4.f6;
uint64_t t_13 = f__roll_place_link(t_12);
v4.f6 = t_13;
int64_t t_14 = v4.f7;
uint64_t t_15 = v4.f6;
uint64_t t_16 = tn_f2u((((double)t_14) * ((0.75) + (((0.5) * ((double)(t_15 >> (40 & 63)))) / (16777216.0)))));
v4.f3 = (v2 + t_16);
}
int64_t t_17 = (int64_t)0;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)v0->len, 0)) tn_panic(1, 76806094928, t_17, v0->len);
((S_place_link_PlaceTrip *)v0->p)[t_17] = v4;
}
static inline int32_t f_look_place_link(tn_arr * v0, S_place_link_PlacePatience v1, S_place_link_PlaceSight v2, uint64_t v3) {
S_place_link_PlaceTrip v4;
int32_t v5;
uint64_t v6;
uint8_t v7;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int64_t t_1 = (int64_t)0;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 76806094933, t_1, v0->len);
S_place_link_PlaceTrip t_2 = ((S_place_link_PlaceTrip *)v0->p)[t_1];
v4 = t_2;
v5 = 0;
uint64_t t_3 = v2.f0;
uint64_t t_4 = v4.f2;
if ((t_3 != t_4)) {
uint64_t t_5 = v2.f0;
v4.f2 = t_5;
v4.f1 = v3;
}
uint8_t t_6 = v2.f2;
uint8_t t_7 = t_6;
if (t_7) {
uint8_t t_8 = v4.f18;
t_7 = (!t_8);
}
if (t_7) {
v4.f18 = 1;
uint8_t t_9 = v4.f17;
if (t_9) {
int64_t t_10 = v4.f9;
int64_t t_11 = (t_10 + INT64_C(1));
if (__builtin_expect((uint32_t)t_11 != t_11, 0)) tn_panic(17, 76806094941, t_11, 5);
v4.f9 = t_11;
}
v4.f17 = 1;
v4.f7 = INT64_C(0);
v4.f1 = v3;
v5 = 1;
}
uint64_t t_12 = v4.f1;
v6 = (v3 - t_12);
uint8_t t_13 = v2.f3;
uint8_t t_14 = (!t_13);
if (t_14) {
uint8_t t_15 = v4.f18;
uint8_t t_16 = t_15;
if (!t_16) {
uint8_t t_17 = v2.f4;
t_16 = t_17;
}
t_14 = t_16;
}
v7 = t_14;
uint8_t t_18 = v7;
if (!t_18) {
uint8_t t_19 = v4.f18;
uint8_t t_20 = t_19;
if (t_20) {
int64_t t_21 = v1.f1;
t_20 = (v6 > ((uint64_t)t_21));
}
t_18 = t_20;
}
uint8_t t_22 = t_18;
if (!t_22) {
uint8_t t_23 = v4.f18;
uint8_t t_24 = (!t_23);
if (t_24) {
uint64_t t_25 = v4.f0;
int64_t t_26 = v1.f2;
t_24 = ((v3 - t_25) > ((uint64_t)t_26));
}
t_22 = t_24;
}
if (t_22) {
int64_t t_27 = (int64_t)0;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)v0->len, 0)) tn_panic(1, 76806094950, t_27, v0->len);
((S_place_link_PlaceTrip *)v0->p)[t_27] = v4;
return 2;
}
int32_t t_28;
uint8_t t_29 = v4.f18;
uint8_t t_30 = (!t_29);
switch (t_30) {
case INT64_C(1):
{
int32_t t_31 = f_waiting_place_link(v4);
t_28 = t_31;
break;
}
default: {
int32_t t_32;
int64_t t_33 = v1.f0;
uint8_t t_34 = (v6 > ((uint64_t)t_33));
switch (t_34) {
case INT64_C(1):
{
t_32 = 2;
break;
}
default: {
t_32 = 1;
break;
}
}
t_28 = t_32;
break;
}
}
v4.f16 = t_28;
uint8_t t_35 = v4.f18;
uint8_t t_36 = t_35;
if (t_36) {
uint64_t t_37 = v4.f5;
t_36 = ((v3 - t_37) >= UINT64_C(1000));
}
if (t_36) {
v4.f5 = v3;
int64_t t_38 = v4.f10;
int64_t t_39 = INT64_C(5);
int32_t t_40 = ((int32_t)(t_38 % t_39));
switch (t_40) {
case INT64_C(0):
{
int64_t t_41 = v2.f1;
v4.f11 = t_41;
break;
}
case INT64_C(1):
{
int64_t t_42 = v2.f1;
v4.f12 = t_42;
break;
}
case INT64_C(2):
{
int64_t t_43 = v2.f1;
v4.f13 = t_43;
break;
}
case INT64_C(3):
{
int64_t t_44 = v2.f1;
v4.f14 = t_44;
break;
}
default: {
int64_t t_45 = v2.f1;
v4.f15 = t_45;
break;
}
}
int64_t t_46 = v4.f10;
int64_t t_47 = (t_46 + INT64_C(1));
if (__builtin_expect((uint32_t)t_47 != t_47, 0)) tn_panic(17, 76806094963, t_47, 5);
v4.f10 = t_47;
}
int64_t t_48 = (int64_t)0;
if (__builtin_expect((uint64_t)t_48 >= (uint64_t)v0->len, 0)) tn_panic(1, 76806094965, t_48, v0->len);
((S_place_link_PlaceTrip *)v0->p)[t_48] = v4;
return v5;
}
static void f_suspend(tn_arr * v0, uint64_t v1) {
int64_t t_1 = (int64_t)0;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 76806094970, t_1, v0->len);
uint64_t t_2 = ((S_place_link_PlaceTrip *)v0->p)[t_1].f4;
uint8_t t_3 = (t_2 > UINT64_C(0));
if (!t_3) {
int64_t t_4 = (int64_t)0;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 76806094970, t_4, v0->len);
S_place_link_PlaceTrip t_5 = ((S_place_link_PlaceTrip *)v0->p)[t_4];
uint8_t t_6 = f_over_place_link(t_5);
t_3 = t_6;
}
if (t_3) {
return;
}
int64_t t_7 = (int64_t)0;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v0->len, 0)) tn_panic(1, 76806094971, t_7, v0->len);
uint64_t t_8 = UINT64_C(1);
uint64_t t_9 = t_8 > v1 ? t_8 : v1;
((S_place_link_PlaceTrip *)v0->p)[t_7].f4 = t_9;
int64_t t_10 = (int64_t)0;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v0->len, 0)) tn_panic(1, 76806094972, t_10, v0->len);
((S_place_link_PlaceTrip *)v0->p)[t_10].f16 = 4;
}
static inline uint8_t f_resume_place_link(tn_arr * v0, S_place_link_PlacePatience v1, uint64_t v2) {
uint64_t v3;
int64_t t_1 = (int64_t)0;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 76806094977, t_1, v0->len);
uint64_t t_2 = ((S_place_link_PlaceTrip *)v0->p)[t_1].f4;
v3 = t_2;
if ((v3 == UINT64_C(0))) {
return 0;
}
int64_t t_3 = (int64_t)0;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 76806094979, t_3, v0->len);
((S_place_link_PlaceTrip *)v0->p)[t_3].f4 = UINT64_C(0);
int64_t t_4 = (int64_t)0;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 76806094980, t_4, v0->len);
int64_t t_5 = (int64_t)0;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v0->len, 0)) tn_panic(1, 76806094980, t_5, v0->len);
S_place_link_PlaceTrip t_6 = ((S_place_link_PlaceTrip *)v0->p)[t_5];
int32_t t_7 = f_waiting_place_link(t_6);
((S_place_link_PlaceTrip *)v0->p)[t_4].f16 = t_7;
uint64_t t_8 = v3 < v2 ? v3 : v2;
int64_t t_9 = v1.f5;
if (((v2 - t_8) > ((uint64_t)t_9))) {
int64_t t_10 = (int64_t)0;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v0->len, 0)) tn_panic(1, 76806094982, t_10, v0->len);
((S_place_link_PlaceTrip *)v0->p)[t_10].f7 = INT64_C(0);
return 1;
}
int64_t t_11 = (int64_t)0;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v0->len, 0)) tn_panic(1, 76806094985, t_11, v0->len);
((S_place_link_PlaceTrip *)v0->p)[t_11].f1 = v2;
return 0;
}
static inline int64_t f_best_ping(S_place_link_PlaceTrip v0) {
int64_t v1;
int64_t v2;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
v1 = INT64_C(0);
int64_t t_2 = v0.f11;
int64_t t_3 = v0.f12;
int64_t t_4 = v0.f13;
int64_t t_5 = v0.f14;
int64_t t_6 = v0.f15;
tn_arr * t_7 = tn_del_arr_new(0, 5, 8, 3728, 76806094991);
((int64_t *)t_7->p)[0] = t_2;
((int64_t *)t_7->p)[1] = t_3;
((int64_t *)t_7->p)[2] = t_4;
((int64_t *)t_7->p)[3] = t_5;
((int64_t *)t_7->p)[4] = t_6;
tn_arr * t_8 = t_7;
int32_t t_9 = t_8->len;
for (int64_t it_8 = 0; it_8 < t_9; it_8++) { 
v2 = ((int64_t *)t_8->p)[it_8];
uint8_t t_10 = (v2 > INT64_C(0));
if (t_10) {
uint8_t t_11 = (v1 == INT64_C(0));
if (!t_11) {
t_11 = (v2 < v1);
}
t_10 = t_11;
}
if (t_10) {
v1 = ((int64_t)v2);
}
}


int64_t t_12 = v1;
tn_release(mark); tn_del_out(dr_1); return t_12;
}
static inline double f__share_place_report(double v0, double v1) {
double t_1;
uint8_t t_2 = ((uint8_t)tn_lt_f64((0.0), v1));
switch (t_2) {
case INT64_C(1):
{
t_1 = (v0 / v1);
break;
}
default: {
t_1 = (0.0);
break;
}
}
return t_1;
}
static tn_str * f_opening_place_report(tn_arr * v0, uint8_t v1, uint8_t v2) {
tn_str * v3;
tn_str * v4;
tn_str * v5;
tn_str * t_1;
int64_t t_2 = (int64_t)1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v0->len, 0)) tn_panic(1, 33403437064, t_2, v0->len);
int32_t t_3 = ((int32_t *)v0->p)[t_2];
uint8_t t_4 = (t_3 != 0);
switch (t_4) {
case INT64_C(1):
{
static const struct { int32_t len; char d[13]; } s_5 = { 12, { 44,32,87,101,98,83,111,99,107,101,116,32,0 } };
int64_t t_6 = (int64_t)1;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v0->len, 0)) tn_panic(1, 33403437064, t_6, v0->len);
int32_t t_7 = ((int32_t *)v0->p)[t_6];
_Alignas(8) char b_8[72];
tn_str * t_9 = tn_str_int_at(b_8, t_7);
tn_str * t_10 = tn_concat(((tn_str *)&s_5), t_9);
t_1 = t_10;
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_11 = { 0, { 0 } };
t_1 = ((tn_str *)&s_11);
break;
}
}
v3 = t_1;
tn_str * t_12;
uint8_t t_13 = v2;
switch (t_13) {
case INT64_C(1):
{
static const struct { int32_t len; char d[6]; } s_14 = { 5, { 112,108,97,105,110,0 } };
t_12 = ((tn_str *)&s_14);
break;
}
default: {
static const struct { int32_t len; char d[10]; } s_15 = { 9, { 101,110,99,114,121,112,116,101,100,0 } };
t_12 = ((tn_str *)&s_15);
break;
}
}
v4 = t_12;
static const struct { int32_t len; char d[15]; } s_16 = { 14, { 112,108,97,99,101,32,115,101,114,118,101,114,58,32,0 } };
static const struct { int32_t len; char d[6]; } s_17 = { 5, { 32,85,68,80,32,0 } };
int64_t t_18 = (int64_t)0;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v0->len, 0)) tn_panic(1, 33403437066, t_18, v0->len);
int32_t t_19 = ((int32_t *)v0->p)[t_18];
_Alignas(8) char b_20[72];
tn_str * t_21 = tn_str_int_at(b_20, t_19);
static const struct { int32_t len; char d[3]; } s_22 = { 2, { 44,32,0 } };
int64_t t_23 = (int64_t)2;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)v0->len, 0)) tn_panic(1, 33403437066, t_23, v0->len);
int32_t t_24 = ((int32_t *)v0->p)[t_23];
_Alignas(8) char b_25[72];
tn_str * t_26 = tn_str_int_at(b_25, t_24);
static const struct { int32_t len; char d[6]; } s_27 = { 5, { 32,72,122,44,32,0 } };
int64_t t_28 = (int64_t)3;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)v0->len, 0)) tn_panic(1, 33403437066, t_28, v0->len);
int32_t t_29 = ((int32_t *)v0->p)[t_28];
_Alignas(8) char b_30[72];
tn_str * t_31 = tn_str_int_at(b_30, t_29);
static const struct { int32_t len; char d[27]; } s_32 = { 26, { 32,98,111,100,105,101,115,44,32,114,101,99,111,110,110,101,99,116,32,119,105,110,100,111,119,32,0 } };
int64_t t_33 = (int64_t)4;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)v0->len, 0)) tn_panic(1, 33403437066, t_33, v0->len);
int32_t t_34 = ((int32_t *)v0->p)[t_33];
_Alignas(8) char b_35[72];
tn_str * t_36 = tn_str_int_at(b_35, t_34);
static const struct { int32_t len; char d[4]; } s_37 = { 3, { 32,115,10,0 } };
tn_str * t_38 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_16), v4, ((tn_str *)&s_17), t_21, v3, ((tn_str *)&s_22), t_26, ((tn_str *)&s_27), t_31, ((tn_str *)&s_32), t_36, ((tn_str *)&s_37) }, 12);
v5 = t_38;
tn_str * t_39;
uint8_t t_40 = v1;
switch (t_40) {
case INT64_C(1):
{
static const struct { int32_t len; char d[76]; } s_41 = { 75, { 97,100,109,105,115,115,105,111,110,58,32,116,105,99,107,101,116,115,32,114,101,113,117,105,114,101,100,32,40,110,101,109,105,95,112,108,97,99,101,32,116,105,99,107,101,116,32,45,45,107,101,121,45,102,105,108,101,32,46,46,46,32,45,45,112,108,97,121,101,114,32,73,68,41,10,0 } };
t_39 = ((tn_str *)&s_41);
break;
}
default: {
static const struct { int32_t len; char d[64]; } s_42 = { 63, { 87,65,82,78,73,78,71,58,32,110,111,32,45,45,107,101,121,58,32,97,110,121,98,111,100,121,32,99,97,110,32,106,111,105,110,32,97,115,32,97,32,103,117,101,115,116,32,40,100,101,118,32,109,111,100,101,32,111,110,108,121,41,10,0 } };
t_39 = ((tn_str *)&s_42);
break;
}
}
tn_str * t_43 = tn_concat(v5, t_39);
v5 = t_43;
if (v2) {
static const struct { int32_t len; char d[88]; } s_44 = { 87, { 87,65,82,78,73,78,71,58,32,45,45,105,110,115,101,99,117,114,101,58,32,112,108,97,105,110,32,85,68,80,44,32,110,111,116,104,105,110,103,32,105,115,32,101,110,99,114,121,112,116,101,100,32,111,114,32,97,117,116,104,101,110,116,105,99,97,116,101,100,32,98,121,32,116,104,101,32,116,114,97,110,115,112,111,114,116,10,0 } };
tn_str * t_45 = tn_concat(v5, ((tn_str *)&s_44));
v5 = t_45;
}
int64_t t_46 = (int64_t)1;
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)v0->len, 0)) tn_panic(1, 33403437070, t_46, v0->len);
int32_t t_47 = ((int32_t *)v0->p)[t_46];
if ((t_47 != 0)) {
static const struct { int32_t len; char d[117]; } s_48 = { 116, { 110,111,116,101,58,32,87,101,98,83,111,99,107,101,116,32,105,115,32,112,108,97,105,110,32,119,115,58,47,47,59,32,111,110,32,116,104,101,32,73,110,116,101,114,110,101,116,32,112,117,116,32,97,32,84,76,83,32,112,114,111,120,121,32,105,110,32,102,114,111,110,116,32,40,119,115,115,58,47,47,44,32,100,111,99,115,47,114,101,112,108,105,99,97,46,109,100,32,-62,-89,32,80,108,97,99,101,32,104,111,115,116,105,110,103,41,10,0 } };
tn_str * t_49 = tn_concat(v5, ((tn_str *)&s_48));
v5 = t_49;
}
return v5;
}
static tn_str * f_state_place_report(tn_arr * v0, tn_arr * v1) {
tn_str * v2;
tn_str * v3;
tn_str * v4;
tn_str * v5;
tn_str * v6;
static const struct { int32_t len; char d[10]; } s_1 = { 9, { 116,105,99,107,32,97,118,103,32,0 } };
int64_t t_2 = (int64_t)0;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v1->len, 0)) tn_panic(1, 33403437078, t_2, v1->len);
double t_3 = ((double *)v1->p)[t_2];
tn_str * t_4 = f_fixed_places(t_3, 3);
static const struct { int32_t len; char d[11]; } s_5 = { 10, { 32,109,115,32,119,111,114,115,116,32,0 } };
int64_t t_6 = (int64_t)1;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v1->len, 0)) tn_panic(1, 33403437078, t_6, v1->len);
double t_7 = ((double *)v1->p)[t_6];
tn_str * t_8 = f_fixed_places(t_7, 3);
static const struct { int32_t len; char d[4]; } s_9 = { 3, { 32,109,115,0 } };
tn_str * t_10 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_1), t_4, ((tn_str *)&s_5), t_8, ((tn_str *)&s_9) }, 5);
v2 = t_10;
int64_t t_11 = (int64_t)3;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v0->len, 0)) tn_panic(1, 33403437079, t_11, v0->len);
int64_t t_12 = ((int64_t *)v0->p)[t_11];
int64_t t_13 = (int64_t)2;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v1->len, 0)) tn_panic(1, 33403437079, t_13, v1->len);
double t_14 = ((double *)v1->p)[t_13];
int64_t t_15 = (int64_t)0;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v0->len, 0)) tn_panic(1, 33403437079, t_15, v0->len);
int64_t t_16 = ((int64_t *)v0->p)[t_15];
double t_17 = f__share_place_report((((double)t_12) / t_14), ((double)t_16));
tn_str * t_18 = f_fixed_places(t_17, 0);
v3 = t_18;
static const struct { int32_t len; char d[8]; } s_19 = { 7, { 106,111,105,110,101,100,32,0 } };
int64_t t_20 = (int64_t)6;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)v0->len, 0)) tn_panic(1, 33403437080, t_20, v0->len);
int64_t t_21 = ((int64_t *)v0->p)[t_20];
_Alignas(8) char b_22[72];
tn_str * t_23 = tn_str_int_at(b_22, t_21);
static const struct { int32_t len; char d[10]; } s_24 = { 9, { 32,114,101,115,117,109,101,100,32,0 } };
int64_t t_25 = (int64_t)7;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)v0->len, 0)) tn_panic(1, 33403437080, t_25, v0->len);
int64_t t_26 = ((int64_t *)v0->p)[t_25];
_Alignas(8) char b_27[72];
tn_str * t_28 = tn_str_int_at(b_27, t_26);
static const struct { int32_t len; char d[11]; } s_29 = { 10, { 32,114,101,112,108,97,99,101,100,32,0 } };
int64_t t_30 = (int64_t)8;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)v0->len, 0)) tn_panic(1, 33403437080, t_30, v0->len);
int64_t t_31 = ((int64_t *)v0->p)[t_30];
_Alignas(8) char b_32[72];
tn_str * t_33 = tn_str_int_at(b_32, t_31);
static const struct { int32_t len; char d[10]; } s_34 = { 9, { 32,101,120,112,105,114,101,100,32,0 } };
int64_t t_35 = (int64_t)9;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)v0->len, 0)) tn_panic(1, 33403437080, t_35, v0->len);
int64_t t_36 = ((int64_t *)v0->p)[t_35];
_Alignas(8) char b_37[72];
tn_str * t_38 = tn_str_int_at(b_37, t_36);
tn_str * t_39 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_19), t_23, ((tn_str *)&s_24), t_28, ((tn_str *)&s_29), t_33, ((tn_str *)&s_34), t_38 }, 8);
v4 = t_39;
static const struct { int32_t len; char d[15]; } s_40 = { 14, { 103,97,116,101,32,97,100,109,105,116,116,101,100,32,0 } };
int64_t t_41 = (int64_t)10;
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)v0->len, 0)) tn_panic(1, 33403437081, t_41, v0->len);
int64_t t_42 = ((int64_t *)v0->p)[t_41];
_Alignas(8) char b_43[72];
tn_str * t_44 = tn_str_int_at(b_43, t_42);
static const struct { int32_t len; char d[13]; } s_45 = { 12, { 32,98,97,100,32,116,105,99,107,101,116,32,0 } };
int64_t t_46 = (int64_t)11;
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)v0->len, 0)) tn_panic(1, 33403437081, t_46, v0->len);
int64_t t_47 = ((int64_t *)v0->p)[t_46];
_Alignas(8) char b_48[72];
tn_str * t_49 = tn_str_int_at(b_48, t_47);
static const struct { int32_t len; char d[15]; } s_50 = { 14, { 32,114,97,116,101,45,108,105,109,105,116,101,100,32,0 } };
int64_t t_51 = (int64_t)12;
if (__builtin_expect((uint64_t)t_51 >= (uint64_t)v0->len, 0)) tn_panic(1, 33403437081, t_51, v0->len);
int64_t t_52 = ((int64_t *)v0->p)[t_51];
_Alignas(8) char b_53[72];
tn_str * t_54 = tn_str_int_at(b_53, t_52);
tn_str * t_55 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_40), t_44, ((tn_str *)&s_45), t_49, ((tn_str *)&s_50), t_54 }, 6);
v5 = t_55;
static const struct { int32_t len; char d[1]; } s_56 = { 0, { 0 } };
v6 = ((tn_str *)&s_56);
int64_t t_57 = (int64_t)13;
if (__builtin_expect((uint64_t)t_57 >= (uint64_t)v0->len, 0)) tn_panic(1, 33403437083, t_57, v0->len);
int64_t t_58 = ((int64_t *)v0->p)[t_57];
if ((t_58 >= INT64_C(0))) {
static const struct { int32_t len; char d[22]; } s_59 = { 21, { 32,124,32,115,101,99,117,114,101,32,104,97,110,100,115,104,97,107,101,115,32,0 } };
int64_t t_60 = (int64_t)13;
if (__builtin_expect((uint64_t)t_60 >= (uint64_t)v0->len, 0)) tn_panic(1, 33403437083, t_60, v0->len);
int64_t t_61 = ((int64_t *)v0->p)[t_60];
_Alignas(8) char b_62[72];
tn_str * t_63 = tn_str_int_at(b_62, t_61);
static const struct { int32_t len; char d[19]; } s_64 = { 18, { 32,114,101,106,101,99,116,101,100,32,116,105,99,107,101,116,115,32,0 } };
int64_t t_65 = (int64_t)14;
if (__builtin_expect((uint64_t)t_65 >= (uint64_t)v0->len, 0)) tn_panic(1, 33403437083, t_65, v0->len);
int64_t t_66 = ((int64_t *)v0->p)[t_65];
_Alignas(8) char b_67[72];
tn_str * t_68 = tn_str_int_at(b_67, t_66);
tn_str * t_69 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_59), t_63, ((tn_str *)&s_64), t_68 }, 4);
v6 = t_69;
}
static const struct { int32_t len; char d[9]; } s_70 = { 8, { 112,108,97,121,101,114,115,32,0 } };
int64_t t_71 = (int64_t)0;
if (__builtin_expect((uint64_t)t_71 >= (uint64_t)v0->len, 0)) tn_panic(1, 33403437084, t_71, v0->len);
int64_t t_72 = ((int64_t *)v0->p)[t_71];
_Alignas(8) char b_73[72];
tn_str * t_74 = tn_str_int_at(b_73, t_72);
static const struct { int32_t len; char d[8]; } s_75 = { 7, { 32,40,97,119,97,121,32,0 } };
int64_t t_76 = (int64_t)1;
if (__builtin_expect((uint64_t)t_76 >= (uint64_t)v0->len, 0)) tn_panic(1, 33403437084, t_76, v0->len);
int64_t t_77 = ((int64_t *)v0->p)[t_76];
_Alignas(8) char b_78[72];
tn_str * t_79 = tn_str_int_at(b_78, t_77);
static const struct { int32_t len; char d[11]; } s_80 = { 10, { 41,44,32,98,111,100,105,101,115,32,0 } };
int64_t t_81 = (int64_t)2;
if (__builtin_expect((uint64_t)t_81 >= (uint64_t)v0->len, 0)) tn_panic(1, 33403437084, t_81, v0->len);
int64_t t_82 = ((int64_t *)v0->p)[t_81];
_Alignas(8) char b_83[72];
tn_str * t_84 = tn_str_int_at(b_83, t_82);
static const struct { int32_t len; char d[3]; } s_85 = { 2, { 44,32,0 } };
static const struct { int32_t len; char d[3]; } s_86 = { 2, { 44,32,0 } };
static const struct { int32_t len; char d[26]; } s_87 = { 25, { 32,66,47,115,32,112,101,114,32,99,108,105,101,110,116,44,32,115,112,97,119,110,101,100,32,0 } };
int64_t t_88 = (int64_t)4;
if (__builtin_expect((uint64_t)t_88 >= (uint64_t)v0->len, 0)) tn_panic(1, 33403437084, t_88, v0->len);
int64_t t_89 = ((int64_t *)v0->p)[t_88];
_Alignas(8) char b_90[72];
tn_str * t_91 = tn_str_int_at(b_90, t_89);
static const struct { int32_t len; char d[10]; } s_92 = { 9, { 32,114,101,102,117,115,101,100,32,0 } };
int64_t t_93 = (int64_t)5;
if (__builtin_expect((uint64_t)t_93 >= (uint64_t)v0->len, 0)) tn_panic(1, 33403437084, t_93, v0->len);
int64_t t_94 = ((int64_t *)v0->p)[t_93];
_Alignas(8) char b_95[72];
tn_str * t_96 = tn_str_int_at(b_95, t_94);
static const struct { int32_t len; char d[4]; } s_97 = { 3, { 32,124,32,0 } };
static const struct { int32_t len; char d[4]; } s_98 = { 3, { 32,124,32,0 } };
tn_str * t_99 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_70), t_74, ((tn_str *)&s_75), t_79, ((tn_str *)&s_80), t_84, ((tn_str *)&s_85), v2, ((tn_str *)&s_86), v3, ((tn_str *)&s_87), t_91, ((tn_str *)&s_92), t_96, ((tn_str *)&s_97), v4, ((tn_str *)&s_98), v5, v6 }, 19);
return t_99;
}
static tn_str * f_bots(tn_str * v0, tn_arr * v1, tn_arr * v2) {
double v3;
tn_str * v4;
tn_str * v5;
tn_str * v6;
int64_t t_1 = (int64_t)0;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v1->len, 0)) tn_panic(1, 33403437090, t_1, v1->len);
int64_t t_2 = ((int64_t *)v1->p)[t_1];
int64_t t_3 = ((int64_t)INT64_C(1));
int64_t t_4 = t_2 > t_3 ? t_2 : t_3;
v3 = ((double)t_4);
static const struct { int32_t len; char d[6]; } s_5 = { 5, { 112,105,110,103,32,0 } };
int64_t t_6 = (int64_t)0;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v2->len, 0)) tn_panic(1, 33403437091, t_6, v2->len);
double t_7 = ((double *)v2->p)[t_6];
tn_str * t_8 = f_fixed_places((t_7 / v3), 0);
static const struct { int32_t len; char d[11]; } s_9 = { 10, { 32,109,115,32,40,98,101,115,116,32,0 } };
int64_t t_10 = (int64_t)1;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v2->len, 0)) tn_panic(1, 33403437091, t_10, v2->len);
double t_11 = ((double *)v2->p)[t_10];
tn_str * t_12 = f_fixed_places((t_11 / v3), 0);
static const struct { int32_t len; char d[2]; } s_13 = { 1, { 41,0 } };
tn_str * t_14 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_5), t_8, ((tn_str *)&s_9), t_12, ((tn_str *)&s_13) }, 5);
v4 = t_14;
int64_t t_15 = (int64_t)2;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v2->len, 0)) tn_panic(1, 33403437092, t_15, v2->len);
double t_16 = ((double *)v2->p)[t_15];
tn_str * t_17 = f_fixed_places((t_16 / v3), 1);
static const struct { int32_t len; char d[15]; } s_18 = { 14, { 32,115,110,97,112,115,104,111,116,115,47,115,44,32,0 } };
int64_t t_19 = (int64_t)3;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v2->len, 0)) tn_panic(1, 33403437092, t_19, v2->len);
double t_20 = ((double *)v2->p)[t_19];
tn_str * t_21 = f_fixed_places((t_20 / v3), 0);
static const struct { int32_t len; char d[19]; } s_22 = { 18, { 32,66,47,115,32,105,110,32,112,101,114,32,99,108,105,101,110,116,0 } };
tn_str * t_23 = tn_concat_n((tn_str *[]){ t_17, ((tn_str *)&s_18), t_21, ((tn_str *)&s_22) }, 4);
v5 = t_23;
int64_t t_24 = (int64_t)2;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)v1->len, 0)) tn_panic(1, 33403437093, t_24, v1->len);
int64_t t_25 = ((int64_t *)v1->p)[t_24];
_Alignas(8) char b_26[72];
tn_str * t_27 = tn_str_int_at(b_26, t_25);
static const struct { int32_t len; char d[24]; } s_28 = { 23, { 32,99,111,114,114,101,99,116,105,111,110,115,32,62,32,49,32,99,109,32,111,102,32,0 } };
int64_t t_29 = (int64_t)3;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)v1->len, 0)) tn_panic(1, 33403437093, t_29, v1->len);
int64_t t_30 = ((int64_t *)v1->p)[t_29];
_Alignas(8) char b_31[72];
tn_str * t_32 = tn_str_int_at(b_31, t_30);
static const struct { int32_t len; char d[8]; } s_33 = { 7, { 44,32,109,101,97,110,32,0 } };
int64_t t_34 = (int64_t)4;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)v2->len, 0)) tn_panic(1, 33403437093, t_34, v2->len);
double t_35 = ((double *)v2->p)[t_34];
int64_t t_36 = (int64_t)3;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)v1->len, 0)) tn_panic(1, 33403437093, t_36, v1->len);
int64_t t_37 = ((int64_t *)v1->p)[t_36];
double t_38 = f__share_place_report(t_35, ((double)t_37));
tn_str * t_39 = f_fixed_places(t_38, 4);
static const struct { int32_t len; char d[9]; } s_40 = { 8, { 32,109,44,32,109,97,120,32,0 } };
int64_t t_41 = (int64_t)5;
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)v2->len, 0)) tn_panic(1, 33403437093, t_41, v2->len);
double t_42 = ((double *)v2->p)[t_41];
tn_str * t_43 = f_fixed_places(t_42, 3);
static const struct { int32_t len; char d[3]; } s_44 = { 2, { 32,109,0 } };
tn_str * t_45 = tn_concat_n((tn_str *[]){ t_27, ((tn_str *)&s_28), t_32, ((tn_str *)&s_33), t_39, ((tn_str *)&s_40), t_43, ((tn_str *)&s_44) }, 8);
v6 = t_45;
static const struct { int32_t len; char d[3]; } s_46 = { 2, { 58,32,0 } };
int64_t t_47 = (int64_t)0;
if (__builtin_expect((uint64_t)t_47 >= (uint64_t)v1->len, 0)) tn_panic(1, 33403437094, t_47, v1->len);
int64_t t_48 = ((int64_t *)v1->p)[t_47];
_Alignas(8) char b_49[72];
tn_str * t_50 = tn_str_int_at(b_49, t_48);
static const struct { int32_t len; char d[2]; } s_51 = { 1, { 47,0 } };
int64_t t_52 = (int64_t)1;
if (__builtin_expect((uint64_t)t_52 >= (uint64_t)v1->len, 0)) tn_panic(1, 33403437094, t_52, v1->len);
int64_t t_53 = ((int64_t *)v1->p)[t_52];
_Alignas(8) char b_54[72];
tn_str * t_55 = tn_str_int_at(b_54, t_53);
static const struct { int32_t len; char d[11]; } s_56 = { 10, { 32,112,108,97,121,105,110,103,44,32,0 } };
static const struct { int32_t len; char d[3]; } s_57 = { 2, { 44,32,0 } };
static const struct { int32_t len; char d[3]; } s_58 = { 2, { 44,32,0 } };
static const struct { int32_t len; char d[10]; } s_59 = { 9, { 32,124,32,100,105,97,108,115,32,0 } };
int64_t t_60 = (int64_t)4;
if (__builtin_expect((uint64_t)t_60 >= (uint64_t)v1->len, 0)) tn_panic(1, 33403437094, t_60, v1->len);
int64_t t_61 = ((int64_t *)v1->p)[t_60];
_Alignas(8) char b_62[72];
tn_str * t_63 = tn_str_int_at(b_62, t_61);
static const struct { int32_t len; char d[14]; } s_64 = { 13, { 44,32,114,101,99,111,110,110,101,99,116,115,32,0 } };
int64_t t_65 = (int64_t)5;
if (__builtin_expect((uint64_t)t_65 >= (uint64_t)v1->len, 0)) tn_panic(1, 33403437094, t_65, v1->len);
int64_t t_66 = ((int64_t *)v1->p)[t_65];
_Alignas(8) char b_67[72];
tn_str * t_68 = tn_str_int_at(b_67, t_66);
static const struct { int32_t len; char d[22]; } s_69 = { 21, { 44,32,114,101,115,117,109,101,100,32,99,104,97,114,97,99,116,101,114,115,32,0 } };
int64_t t_70 = (int64_t)6;
if (__builtin_expect((uint64_t)t_70 >= (uint64_t)v1->len, 0)) tn_panic(1, 33403437094, t_70, v1->len);
int64_t t_71 = ((int64_t *)v1->p)[t_70];
_Alignas(8) char b_72[72];
tn_str * t_73 = tn_str_int_at(b_72, t_71);
tn_str * t_74 = tn_concat_n((tn_str *[]){ v0, ((tn_str *)&s_46), t_50, ((tn_str *)&s_51), t_55, ((tn_str *)&s_56), v4, ((tn_str *)&s_57), v5, ((tn_str *)&s_58), v6, ((tn_str *)&s_59), t_63, ((tn_str *)&s_64), t_68, ((tn_str *)&s_69), t_73 }, 17);
return t_74;
}
static tn_str * f_load_place_report(tn_arr * v0, tn_arr * v1, uint8_t v2) {
double v3;
tn_str * v4;
tn_str * v5;
int64_t t_1 = (int64_t)2;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 33403437101, t_1, v0->len);
int64_t t_2 = ((int64_t *)v0->p)[t_1];
int64_t t_3 = (int64_t)1;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 33403437101, t_3, v0->len);
int64_t t_4 = ((int64_t *)v0->p)[t_3];
double t_5 = f__share_place_report(((double)t_2), ((double)t_4));
v3 = ((100.0) * t_5);
static const struct { int32_t len; char d[18]; } s_6 = { 17, { 115,101,114,118,101,114,32,116,105,99,107,58,32,97,118,103,32,0 } };
int64_t t_7 = (int64_t)0;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v1->len, 0)) tn_panic(1, 33403437102, t_7, v1->len);
double t_8 = ((double *)v1->p)[t_7];
tn_str * t_9 = f_fixed_places(t_8, 3);
static const struct { int32_t len; char d[12]; } s_10 = { 11, { 32,109,115,44,32,119,111,114,115,116,32,0 } };
int64_t t_11 = (int64_t)1;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v1->len, 0)) tn_panic(1, 33403437102, t_11, v1->len);
double t_12 = ((double *)v1->p)[t_11];
tn_str * t_13 = f_fixed_places(t_12, 3);
static const struct { int32_t len; char d[6]; } s_14 = { 5, { 32,109,115,32,40,0 } };
int64_t t_15 = (int64_t)0;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v0->len, 0)) tn_panic(1, 33403437102, t_15, v0->len);
int64_t t_16 = ((int64_t *)v0->p)[t_15];
_Alignas(8) char b_17[72];
tn_str * t_18 = tn_str_int_at(b_17, t_16);
static const struct { int32_t len; char d[10]; } s_19 = { 9, { 32,98,111,100,105,101,115,41,10,0 } };
tn_str * t_20 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_6), t_9, ((tn_str *)&s_10), t_13, ((tn_str *)&s_14), t_18, ((tn_str *)&s_19) }, 7);
v4 = t_20;
static const struct { int32_t len; char d[30]; } s_21 = { 29, { 98,121,116,101,115,32,112,101,114,32,99,108,105,101,110,116,32,112,101,114,32,115,101,99,111,110,100,58,32,0 } };
int64_t t_22 = (int64_t)2;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)v1->len, 0)) tn_panic(1, 33403437103, t_22, v1->len);
double t_23 = ((double *)v1->p)[t_22];
tn_str * t_24 = f_fixed_places(t_23, 0);
static const struct { int32_t len; char d[24]; } s_25 = { 23, { 32,114,101,99,101,105,118,101,100,32,40,115,101,114,118,101,114,32,115,101,110,116,32,0 } };
int64_t t_26 = (int64_t)3;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)v1->len, 0)) tn_panic(1, 33403437103, t_26, v1->len);
double t_27 = ((double *)v1->p)[t_26];
tn_str * t_28 = f_fixed_places(t_27, 0);
static const struct { int32_t len; char d[3]; } s_29 = { 2, { 41,10,0 } };
tn_str * t_30 = tn_concat_n((tn_str *[]){ v4, ((tn_str *)&s_21), t_24, ((tn_str *)&s_25), t_28, ((tn_str *)&s_29) }, 6);
v4 = t_30;
static const struct { int32_t len; char d[13]; } s_31 = { 12, { 112,114,101,100,105,99,116,105,111,110,58,32,0 } };
int64_t t_32 = (int64_t)1;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)v0->len, 0)) tn_panic(1, 33403437104, t_32, v0->len);
int64_t t_33 = ((int64_t *)v0->p)[t_32];
_Alignas(8) char b_34[72];
tn_str * t_35 = tn_str_int_at(b_34, t_33);
static const struct { int32_t len; char d[14]; } s_36 = { 13, { 32,114,101,99,111,110,99,105,108,101,115,44,32,0 } };
int64_t t_37 = (int64_t)2;
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)v0->len, 0)) tn_panic(1, 33403437104, t_37, v0->len);
int64_t t_38 = ((int64_t *)v0->p)[t_37];
_Alignas(8) char b_39[72];
tn_str * t_40 = tn_str_int_at(b_39, t_38);
static const struct { int32_t len; char d[22]; } s_41 = { 21, { 32,99,111,114,114,101,99,116,105,111,110,115,32,62,32,49,32,99,109,32,40,0 } };
tn_str * t_42 = f_fixed_places(v3, 1);
static const struct { int32_t len; char d[11]; } s_43 = { 10, { 32,37,41,44,32,109,101,97,110,32,0 } };
int64_t t_44 = (int64_t)4;
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)v1->len, 0)) tn_panic(1, 33403437104, t_44, v1->len);
double t_45 = ((double *)v1->p)[t_44];
tn_str * t_46 = f_fixed_places(t_45, 4);
static const struct { int32_t len; char d[9]; } s_47 = { 8, { 32,109,44,32,109,97,120,32,0 } };
int64_t t_48 = (int64_t)5;
if (__builtin_expect((uint64_t)t_48 >= (uint64_t)v1->len, 0)) tn_panic(1, 33403437104, t_48, v1->len);
double t_49 = ((double *)v1->p)[t_48];
tn_str * t_50 = f_fixed_places(t_49, 3);
static const struct { int32_t len; char d[4]; } s_51 = { 3, { 32,109,10,0 } };
tn_str * t_52 = tn_concat_n((tn_str *[]){ v4, ((tn_str *)&s_31), t_35, ((tn_str *)&s_36), t_40, ((tn_str *)&s_41), t_42, ((tn_str *)&s_43), t_46, ((tn_str *)&s_47), t_50, ((tn_str *)&s_51) }, 12);
v4 = t_52;
static const struct { int32_t len; char d[31]; } s_53 = { 30, { 99,111,110,118,101,114,103,101,110,99,101,58,32,119,111,114,115,116,32,98,111,100,121,32,101,114,114,111,114,32,0 } };
int64_t t_54 = (int64_t)6;
if (__builtin_expect((uint64_t)t_54 >= (uint64_t)v1->len, 0)) tn_panic(1, 33403437105, t_54, v1->len);
double t_55 = ((double *)v1->p)[t_54];
tn_str * t_56 = f_fixed_places(t_55, 4);
static const struct { int32_t len; char d[13]; } s_57 = { 12, { 32,109,44,32,109,105,115,115,105,110,103,32,0 } };
int64_t t_58 = (int64_t)3;
if (__builtin_expect((uint64_t)t_58 >= (uint64_t)v0->len, 0)) tn_panic(1, 33403437105, t_58, v0->len);
int64_t t_59 = ((int64_t *)v0->p)[t_58];
_Alignas(8) char b_60[72];
tn_str * t_61 = tn_str_int_at(b_60, t_59);
static const struct { int32_t len; char d[2]; } s_62 = { 1, { 10,0 } };
tn_str * t_63 = tn_concat_n((tn_str *[]){ v4, ((tn_str *)&s_53), t_56, ((tn_str *)&s_57), t_61, ((tn_str *)&s_62) }, 6);
v4 = t_63;
tn_str * t_64;
uint8_t t_65 = v2;
switch (t_65) {
case INT64_C(1):
{
static const struct { int32_t len; char d[13]; } s_66 = { 12, { 115,97,109,101,32,111,98,106,101,99,116,115,0 } };
t_64 = ((tn_str *)&s_66);
break;
}
default: {
static const struct { int32_t len; char d[10]; } s_67 = { 9, { 68,73,70,70,69,82,69,78,84,0 } };
t_64 = ((tn_str *)&s_67);
break;
}
}
v5 = t_64;
static const struct { int32_t len; char d[12]; } s_68 = { 11, { 108,97,116,101,32,106,111,105,110,58,32,0 } };
static const struct { int32_t len; char d[9]; } s_69 = { 8, { 32,40,119,111,114,115,116,32,0 } };
int64_t t_70 = (int64_t)7;
if (__builtin_expect((uint64_t)t_70 >= (uint64_t)v1->len, 0)) tn_panic(1, 33403437107, t_70, v1->len);
double t_71 = ((double *)v1->p)[t_70];
tn_str * t_72 = f_fixed_places(t_71, 4);
static const struct { int32_t len; char d[13]; } s_73 = { 12, { 32,109,44,32,109,105,115,115,105,110,103,32,0 } };
int64_t t_74 = (int64_t)4;
if (__builtin_expect((uint64_t)t_74 >= (uint64_t)v0->len, 0)) tn_panic(1, 33403437107, t_74, v0->len);
int64_t t_75 = ((int64_t *)v0->p)[t_74];
_Alignas(8) char b_76[72];
tn_str * t_77 = tn_str_int_at(b_76, t_75);
static const struct { int32_t len; char d[3]; } s_78 = { 2, { 41,10,0 } };
tn_str * t_79 = tn_concat_n((tn_str *[]){ v4, ((tn_str *)&s_68), v5, ((tn_str *)&s_69), t_72, ((tn_str *)&s_73), t_77, ((tn_str *)&s_78) }, 8);
v4 = t_79;
static const struct { int32_t len; char d[9]; } s_80 = { 8, { 115,101,114,118,101,114,58,32,0 } };
int64_t t_81 = (int64_t)5;
if (__builtin_expect((uint64_t)t_81 >= (uint64_t)v0->len, 0)) tn_panic(1, 33403437108, t_81, v0->len);
int64_t t_82 = ((int64_t *)v0->p)[t_81];
_Alignas(8) char b_83[72];
tn_str * t_84 = tn_str_int_at(b_83, t_82);
static const struct { int32_t len; char d[10]; } s_85 = { 9, { 32,105,110,112,117,116,115,44,32,0 } };
int64_t t_86 = (int64_t)6;
if (__builtin_expect((uint64_t)t_86 >= (uint64_t)v0->len, 0)) tn_panic(1, 33403437108, t_86, v0->len);
int64_t t_87 = ((int64_t *)v0->p)[t_86];
_Alignas(8) char b_88[72];
tn_str * t_89 = tn_str_int_at(b_88, t_87);
static const struct { int32_t len; char d[14]; } s_90 = { 13, { 32,105,100,108,101,32,115,116,101,112,115,44,32,0 } };
int64_t t_91 = (int64_t)7;
if (__builtin_expect((uint64_t)t_91 >= (uint64_t)v0->len, 0)) tn_panic(1, 33403437108, t_91, v0->len);
int64_t t_92 = ((int64_t *)v0->p)[t_91];
_Alignas(8) char b_93[72];
tn_str * t_94 = tn_str_int_at(b_93, t_92);
static const struct { int32_t len; char d[15]; } s_95 = { 14, { 32,112,117,115,104,101,115,32,109,111,118,101,100,32,0 } };
int64_t t_96 = (int64_t)8;
if (__builtin_expect((uint64_t)t_96 >= (uint64_t)v0->len, 0)) tn_panic(1, 33403437108, t_96, v0->len);
int64_t t_97 = ((int64_t *)v0->p)[t_96];
_Alignas(8) char b_98[72];
tn_str * t_99 = tn_str_int_at(b_98, t_97);
static const struct { int32_t len; char d[10]; } s_100 = { 9, { 32,98,111,100,105,101,115,44,32,0 } };
int64_t t_101 = (int64_t)9;
if (__builtin_expect((uint64_t)t_101 >= (uint64_t)v0->len, 0)) tn_panic(1, 33403437108, t_101, v0->len);
int64_t t_102 = ((int64_t *)v0->p)[t_101];
_Alignas(8) char b_103[72];
tn_str * t_104 = tn_str_int_at(b_103, t_102);
static const struct { int32_t len; char d[17]; } s_105 = { 16, { 32,98,111,120,101,115,32,115,112,97,119,110,101,100,44,32,0 } };
int64_t t_106 = (int64_t)10;
if (__builtin_expect((uint64_t)t_106 >= (uint64_t)v0->len, 0)) tn_panic(1, 33403437108, t_106, v0->len);
int64_t t_107 = ((int64_t *)v0->p)[t_106];
_Alignas(8) char b_108[72];
tn_str * t_109 = tn_str_int_at(b_108, t_107);
static const struct { int32_t len; char d[11]; } s_110 = { 10, { 32,114,101,102,117,115,101,100,44,32,0 } };
int64_t t_111 = (int64_t)11;
if (__builtin_expect((uint64_t)t_111 >= (uint64_t)v0->len, 0)) tn_panic(1, 33403437108, t_111, v0->len);
int64_t t_112 = ((int64_t *)v0->p)[t_111];
_Alignas(8) char b_113[72];
tn_str * t_114 = tn_str_int_at(b_113, t_112);
static const struct { int32_t len; char d[15]; } s_115 = { 14, { 32,98,97,100,32,109,101,115,115,97,103,101,115,10,0 } };
tn_str * t_116 = tn_concat_n((tn_str *[]){ v4, ((tn_str *)&s_80), t_84, ((tn_str *)&s_85), t_89, ((tn_str *)&s_90), t_94, ((tn_str *)&s_95), t_99, ((tn_str *)&s_100), t_104, ((tn_str *)&s_105), t_109, ((tn_str *)&s_110), t_114, ((tn_str *)&s_115) }, 16);
v4 = t_116;
return v4;
}
static inline uint8_t f_is_number_pulse_route(tn_str * v0, int32_t v1, int32_t v2) {
int32_t v3;
int32_t v4;
int32_t v5;
int32_t v6;
int32_t v7;
uint8_t t_1 = (v2 < 1);
if (!t_1) {
t_1 = (v2 > 64);
}
if (t_1) {
return 0;
}
int32_t t_2; if (__builtin_expect(__builtin_add_overflow(v1, v2, &t_2), 0)) tn_panic(217, 1493172248, 0, 0);
v3 = t_2;
int32_t t_3;
int64_t t_4 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 1493172249, t_4, v0->len);
int32_t t_5 = (uint8_t)v0->d[t_4];
uint8_t t_6 = (t_5 == 45);
switch (t_6) {
case INT64_C(1):
{
int32_t t_7; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_7), 0)) tn_panic(217, 1493172249, 0, 0);
t_3 = t_7;
break;
}
default: {
t_3 = v1;
break;
}
}
v4 = t_3;
int32_t t_8 = f__digits_pulse_route(v0, v4, v3);
v5 = t_8;
if ((v5 == v4)) {
return 0;
}
int32_t t_9;
int64_t t_10 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v0->len, 0)) tn_panic(1, 1493172252, t_10, v0->len);
int32_t t_11 = (uint8_t)v0->d[t_10];
uint8_t t_12 = (t_11 == 48);
switch (t_12) {
case INT64_C(1):
{
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_13), 0)) tn_panic(217, 1493172252, 0, 0);
t_9 = t_13;
break;
}
default: {
t_9 = v5;
break;
}
}
v4 = t_9;
uint8_t t_14 = (v4 < v3);
if (t_14) {
int64_t t_15 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v0->len, 0)) tn_panic(1, 1493172253, t_15, v0->len);
int32_t t_16 = (uint8_t)v0->d[t_15];
t_14 = (t_16 == 46);
}
if (t_14) {
int32_t t_17; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_17), 0)) tn_panic(217, 1493172254, 0, 0);
int32_t t_18 = f__digits_pulse_route(v0, t_17, v3);
v6 = t_18;
int32_t t_19; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_19), 0)) tn_panic(217, 1493172255, 0, 0);
if ((v6 == t_19)) {
return 0;
}
v4 = v6;
}
uint8_t t_20 = (v4 < v3);
if (t_20) {
int64_t t_21 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)v0->len, 0)) tn_panic(1, 1493172258, t_21, v0->len);
int32_t t_22 = (uint8_t)v0->d[t_21];
uint8_t t_23 = (t_22 == 101);
if (!t_23) {
int64_t t_24 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)v0->len, 0)) tn_panic(1, 1493172258, t_24, v0->len);
int32_t t_25 = (uint8_t)v0->d[t_24];
t_23 = (t_25 == 69);
}
t_20 = t_23;
}
if (t_20) {
int32_t t_26; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_26), 0)) tn_panic(217, 1493172259, 0, 0);
v4 = t_26;
uint8_t t_27 = (v4 < v3);
if (t_27) {
int64_t t_28 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)v0->len, 0)) tn_panic(1, 1493172260, t_28, v0->len);
int32_t t_29 = (uint8_t)v0->d[t_28];
uint8_t t_30 = (t_29 == 43);
if (!t_30) {
int64_t t_31 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)v0->len, 0)) tn_panic(1, 1493172260, t_31, v0->len);
int32_t t_32 = (uint8_t)v0->d[t_31];
t_30 = (t_32 == 45);
}
t_27 = t_30;
}
if (t_27) {
int32_t t_33; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_33), 0)) tn_panic(217, 1493172260, 0, 0);
v4 = t_33;
}
int32_t t_34 = f__digits_pulse_route(v0, v4, v3);
v7 = t_34;
if ((v7 == v4)) {
return 0;
}
v4 = v7;
}
return (v4 == v3);
}
static inline int32_t f__digits_pulse_route(tn_str * v0, int32_t v1, int32_t v2) {
int32_t v3;
v3 = v1;
for (;;) { 
uint8_t t_1 = (v3 < v2);
if (t_1) {
int64_t t_2 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v0->len, 0)) tn_panic(1, 1493172270, t_2, v0->len);
int32_t t_3 = (uint8_t)v0->d[t_2];
t_1 = (t_3 >= 48);
}
uint8_t t_4 = t_1;
if (t_4) {
int64_t t_5 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v0->len, 0)) tn_panic(1, 1493172270, t_5, v0->len);
int32_t t_6 = (uint8_t)v0->d[t_5];
t_4 = (t_6 <= 57);
}
if (!t_4) break;
v3 = (v3 + 1);
}


return v3;
}
static inline int32_t f__behind_pulse_route(S_pulse_route__Row * v0, int32_t v1) {
S_plugin_text_PlugPart v2;
tn_arr * t_1 = v0->f1;
int64_t t_2 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 1493172275, t_2, t_1->len);
S_plugin_text_PlugPart t_3 = ((S_plugin_text_PlugPart *)t_1->p)[t_2];
v2 = t_3;
int32_t t_4;
int32_t t_5 = v2.f0;
uint8_t t_6 = (t_5 == 4);
if (!t_6) {
int32_t t_7 = v2.f0;
t_6 = (t_7 == 5);
}
uint8_t t_8 = t_6;
switch (t_8) {
case INT64_C(1):
{
int32_t t_9 = v2.f1;
t_4 = t_9;
break;
}
default: {
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_10), 0)) tn_panic(217, 1493172276, 0, 0);
t_4 = t_10;
break;
}
}
return t_4;
}
static tn_str * f__said_pulse_route(S_pulse_route__Row * v0, int32_t v1) {
S_plugin_text_PlugPart v2;
tn_str * v3;
tn_arr * t_1 = v0->f1;
int64_t t_2 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 1493172280, t_2, t_1->len);
S_plugin_text_PlugPart t_3 = ((S_plugin_text_PlugPart *)t_1->p)[t_2];
v2 = t_3;
tn_str * t_4 = v0->f0;
int32_t t_5 = v2.f1;
int32_t t_6 = v2.f1;
int32_t t_7 = v2.f2;
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(t_6, t_7, &t_8), 0)) tn_panic(217, 1493172281, 0, 0);
tn_str * t_9 = tn_slice(t_4, t_5, (int64_t)t_8, 1493172281);
v3 = t_9;
tn_str * t_10;
int32_t t_11 = v2.f3;
uint8_t t_12 = (t_11 > 0);
switch (t_12) {
case INT64_C(1):
{
tn_str * t_13 = f_plain_plugin_text(v3);
t_10 = t_13;
break;
}
default: {
t_10 = v3;
break;
}
}
return t_10;
}
static inline uint8_t f__is_pulse_route(S_pulse_route__Row * v0, int32_t v1, tn_str * v2) {
S_plugin_text_PlugPart v3;
int32_t v4;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
tn_arr * t_2 = v0->f1;
int64_t t_3 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_2->len, 0)) tn_panic(1, 1493172286, t_3, t_2->len);
S_plugin_text_PlugPart t_4 = ((S_plugin_text_PlugPart *)t_2->p)[t_3];
v3 = t_4;
int32_t t_5 = v3.f3;
if ((t_5 > 0)) {
tn_str * t_6 = f__said_pulse_route(v0, v1);
uint8_t t_7 = ((uint8_t)tn_streq(t_6, v2));
tn_release(mark); tn_del_out(dr_1); return t_7;
}
int32_t t_8 = v3.f2;
int32_t t_9 = v2->len;
if ((t_8 != t_9)) {
uint8_t t_10 = 0;
tn_release(mark); tn_del_out(dr_1); return t_10;
}
int32_t t_11 = v3.f2;
int32_t t_12 = t_11;
int64_t l_13 = v2->len; void *d_13 = (void *)v2->d;
{
for (v4 = 0; v4 < t_12; v4++) { 
tn_str * t_14 = v0->f0;
int32_t t_15 = v3.f1;
int32_t t_16; if (__builtin_expect(__builtin_add_overflow(t_15, v4, &t_16), 0)) tn_panic(217, 1493172289, 0, 0);
int64_t t_17 = (int64_t)t_16;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)t_14->len, 0)) tn_panic(1, 1493172289, t_17, t_14->len);
int32_t t_18 = (uint8_t)t_14->d[t_17];
int64_t t_19 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)l_13, 0)) tn_panic(1, 1493172289, t_19, l_13);
int32_t t_20 = (uint8_t)((char *)d_13)[t_19];
if ((t_18 != t_20)) {
uint8_t t_21 = 0;
tn_release(mark); tn_del_out(dr_1); return t_21;
}
}

}

uint8_t t_22 = 1;
tn_release(mark); tn_del_out(dr_1); return t_22;
}
static inline int32_t f__field_pulse_route(S_pulse_route__Row * v0, int32_t v1, tn_str * v2) {
int32_t v3;
int32_t v4;
uint8_t t_1 = (v1 < 0);
if (!t_1) {
tn_arr * t_2 = v0->f1;
int64_t t_3 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_2->len, 0)) tn_panic(1, 1493172295, t_3, t_2->len);
int32_t t_4 = ((S_plugin_text_PlugPart *)t_2->p)[t_3].f0;
t_1 = (t_4 != 5);
}
if (t_1) {
return (-1);
}
int32_t t_5; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_5), 0)) tn_panic(217, 1493172296, 0, 0);
v3 = t_5;
tn_arr * t_6 = v0->f1;
int64_t t_7 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_6->len, 0)) tn_panic(1, 1493172297, t_7, t_6->len);
int32_t t_8 = ((S_plugin_text_PlugPart *)t_6->p)[t_7].f3;
int32_t t_9 = t_8;
{
for (v4 = 0; v4 < t_9; v4++) { 
uint8_t t_10 = f__is_pulse_route(v0, v3, v2);
if (t_10) {
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_11), 0)) tn_panic(217, 1493172298, 0, 0);
return t_11;
}
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_12), 0)) tn_panic(217, 1493172299, 0, 0);
int32_t t_13 = f__behind_pulse_route(v0, t_12);
v3 = t_13;
}

}

return (-1);
}
static inline uint8_t f__twice_pulse_route(S_pulse_route__Row * v0, int32_t v1) {
int32_t v2;
int32_t v3;
S_plugin_text_PlugPart v4;
int32_t v5;
int32_t v6;
S_plugin_text_PlugPart v7;
int32_t v8;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
int32_t t_2; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_2), 0)) tn_panic(217, 1493172305, 0, 0);
v2 = t_2;
tn_arr * t_3 = v0->f1;
int64_t t_4 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)t_3->len, 0)) tn_panic(1, 1493172306, t_4, t_3->len);
int32_t t_5 = ((S_plugin_text_PlugPart *)t_3->p)[t_4].f3;
int32_t t_6 = t_5;
char *m_7 = tn_mark();
int64_t dr_8 = tn_del_in();
{
for (v3 = 0; v3 < t_6; v3++) { tn_release(m_7); tn_del_round(dr_8);
tn_arr * t_9 = v0->f1;
int64_t t_10 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_9->len, 0)) tn_panic(1, 1493172307, t_10, t_9->len);
S_plugin_text_PlugPart t_11 = ((S_plugin_text_PlugPart *)t_9->p)[t_10];
v4 = t_11;
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_12), 0)) tn_panic(217, 1493172308, 0, 0);
v5 = t_12;
int32_t t_13 = v3;
char *m_14 = tn_mark();
int64_t dr_15 = tn_del_in();
{
for (v6 = 0; v6 < t_13; v6++) { tn_release(m_14); tn_del_round(dr_15);
tn_arr * t_16 = v0->f1;
int64_t t_17 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)t_16->len, 0)) tn_panic(1, 1493172310, t_17, t_16->len);
S_plugin_text_PlugPart t_18 = ((S_plugin_text_PlugPart *)t_16->p)[t_17];
v7 = t_18;
int32_t t_19 = v4.f3;
uint8_t t_20 = (t_19 == 0);
if (t_20) {
int32_t t_21 = v7.f3;
t_20 = (t_21 == 0);
}
if (t_20) {
int32_t t_22 = v4.f2;
int32_t t_23 = v7.f2;
if ((t_22 == t_23)) {
v8 = 0;
for (;;) { 
int32_t t_24 = v4.f2;
uint8_t t_25 = (v8 < t_24);
if (t_25) {
tn_str * t_26 = v0->f0;
int32_t t_27 = v4.f1;
int32_t t_28; if (__builtin_expect(__builtin_add_overflow(t_27, v8, &t_28), 0)) tn_panic(217, 1493172314, 0, 0);
int64_t t_29 = (int64_t)t_28;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)t_26->len, 0)) tn_panic(1, 1493172314, t_29, t_26->len);
int32_t t_30 = (uint8_t)t_26->d[t_29];
tn_str * t_31 = v0->f0;
int32_t t_32 = v7.f1;
int32_t t_33; if (__builtin_expect(__builtin_add_overflow(t_32, v8, &t_33), 0)) tn_panic(217, 1493172314, 0, 0);
int64_t t_34 = (int64_t)t_33;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)t_31->len, 0)) tn_panic(1, 1493172314, t_34, t_31->len);
int32_t t_35 = (uint8_t)t_31->d[t_34];
t_25 = (t_30 == t_35);
}
if (!t_25) break;
v8 = (v8 + 1);
}


int32_t t_36 = v4.f2;
if ((v8 == t_36)) {
uint8_t t_37 = 1;
tn_release(mark); tn_del_out(dr_1); return t_37;
}
}
} else {
tn_str * t_38 = f__said_pulse_route(v0, v2);
tn_str * t_39 = f__said_pulse_route(v0, v5);
if (((uint8_t)tn_streq(t_38, t_39))) {
uint8_t t_40 = 1;
tn_release(mark); tn_del_out(dr_1); return t_40;
}
}
int32_t t_41; if (__builtin_expect(__builtin_add_overflow(v5, 1, &t_41), 0)) tn_panic(217, 1493172318, 0, 0);
int32_t t_42 = f__behind_pulse_route(v0, t_41);
v5 = t_42;
}
tn_release(m_14); tn_del_round(dr_15);
}
 tn_del_out(dr_15);
int32_t t_43; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_43), 0)) tn_panic(217, 1493172320, 0, 0);
int32_t t_44 = f__behind_pulse_route(v0, t_43);
v2 = t_44;
}
tn_release(m_7); tn_del_round(dr_8);
}
 tn_del_out(dr_8);
uint8_t t_45 = 0;
tn_release(mark); tn_del_out(dr_1); return t_45;
}
static inline uint8_t f__is_sound_pulse_route(S_pulse_route__Row * v0) {
int32_t v1;
S_plugin_text_PlugPart v2;
tn_arr * t_1 = v0->f1;
int32_t t_2 = t_1->len;
int32_t t_3 = t_2;
{
for (v1 = 0; v1 < t_3; v1++) { 
tn_arr * t_4 = v0->f1;
int64_t t_5 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 1493172327, t_5, t_4->len);
S_plugin_text_PlugPart t_6 = ((S_plugin_text_PlugPart *)t_4->p)[t_5];
v2 = t_6;
int32_t t_7 = v2.f0;
uint8_t t_8 = (t_7 == 2);
if (t_8) {
tn_str * t_9 = v0->f0;
int32_t t_10 = v2.f1;
int32_t t_11 = v2.f2;
uint8_t t_12 = f_is_number_pulse_route(t_9, t_10, t_11);
t_8 = (!t_12);
}
if (t_8) {
return 0;
}
int32_t t_13 = v2.f0;
uint8_t t_14 = (t_13 == 4);
if (t_14) {
int32_t t_15 = v2.f3;
t_14 = (t_15 > 16);
}
if (t_14) {
return 0;
}
int32_t t_16 = v2.f0;
uint8_t t_17 = (t_16 == 5);
if (t_17) {
int32_t t_18 = v2.f3;
uint8_t t_19 = (t_18 > 32);
if (!t_19) {
uint8_t t_20 = f__twice_pulse_route(v0, v1);
t_19 = t_20;
}
t_17 = t_19;
}
if (t_17) {
return 0;
}
}

}

return 1;
}
static inline int32_t f__kind_pulse_route(S_pulse_route__Row * v0, int32_t v1) {
int32_t t_1;
uint8_t t_2 = (v1 < 0);
switch (t_2) {
case INT64_C(1):
{
t_1 = 0;
break;
}
default: {
tn_arr * t_3 = v0->f1;
int64_t t_4 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)t_3->len, 0)) tn_panic(1, 1493172335, t_4, t_3->len);
int32_t t_5 = ((S_plugin_text_PlugPart *)t_3->p)[t_4].f0;
t_1 = t_5;
break;
}
}
return t_1;
}
static inline uint8_t f__natural(S_pulse_route__Row * v0, int32_t v1, tn_arr * v2, int32_t v3) {
S_plugin_text_PlugPart v4;
uint64_t v5;
int32_t v6;
int32_t v7;
uint64_t v8;
int32_t t_1 = f__kind_pulse_route(v0, v1);
if ((t_1 != 2)) {
return 0;
}
tn_arr * t_2 = v0->f1;
int64_t t_3 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_2->len, 0)) tn_panic(1, 1493172340, t_3, t_2->len);
S_plugin_text_PlugPart t_4 = ((S_plugin_text_PlugPart *)t_2->p)[t_3];
v4 = t_4;
int32_t t_5 = v4.f2;
if ((t_5 > 20)) {
return 0;
}
v5 = UINT64_C(0);
int32_t t_6 = v4.f2;
int32_t t_7 = t_6;
{
for (v6 = 0; v6 < t_7; v6++) { 
tn_str * t_8 = v0->f0;
int32_t t_9 = v4.f1;
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(t_9, v6, &t_10), 0)) tn_panic(217, 1493172344, 0, 0);
int64_t t_11 = (int64_t)t_10;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)t_8->len, 0)) tn_panic(1, 1493172344, t_11, t_8->len);
int32_t t_12 = (uint8_t)t_8->d[t_11];
v7 = t_12;
uint8_t t_13 = (v7 < 48);
if (!t_13) {
t_13 = (v7 > 57);
}
if (t_13) {
return 0;
}
v8 = ((v5 * UINT64_C(10)) + ((uint64_t)(((int64_t)v7) - INT64_C(48))));
uint8_t t_14 = (v6 == 19);
if (t_14) {
tn_str * t_15 = v0->f0;
int32_t t_16 = v4.f1;
int64_t t_17 = (int64_t)t_16;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)t_15->len, 0)) tn_panic(1, 1493172347, t_17, t_15->len);
int32_t t_18 = (uint8_t)t_15->d[t_17];
uint8_t t_19 = (t_18 != 49);
if (!t_19) {
t_19 = (v8 < v5);
}
t_14 = t_19;
}
if (t_14) {
return 0;
}
v5 = v8;
}

}

int64_t t_20 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)v2->len, 0)) tn_panic(1, 1493172350, t_20, v2->len);
((uint64_t *)v2->p)[t_20] = v5;
return 1;
}
static inline uint8_t f__scalar_pulse_route(S_pulse_route__Row * v0, int32_t v1, tn_arr * v2, int32_t v3) {
S_plugin_text_PlugPart v4;
tn_str * v5;
float v6;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
int32_t t_2 = f__kind_pulse_route(v0, v1);
if ((t_2 != 2)) {
uint8_t t_3 = 0;
tn_release(mark); tn_del_out(dr_1); return t_3;
}
tn_arr * t_4 = v0->f1;
int64_t t_5 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 1493172356, t_5, t_4->len);
S_plugin_text_PlugPart t_6 = ((S_plugin_text_PlugPart *)t_4->p)[t_5];
v4 = t_6;
tn_str * t_7 = v0->f0;
int32_t t_8 = v4.f1;
int32_t t_9 = v4.f1;
int32_t t_10 = v4.f2;
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(t_9, t_10, &t_11), 0)) tn_panic(217, 1493172357, 0, 0);
tn_str * t_12 = tn_slice(t_7, t_8, (int64_t)t_11, 1493172357);
v5 = t_12;
uint8_t t_13 = tn_is_float(v5, 1493172358);
if ((!t_13)) {
uint8_t t_14 = 0;
tn_release(mark); tn_del_out(dr_1); return t_14;
}
double t_15 = tn_parse_float(v5, 1493172359);
v6 = ((float)t_15);
float t_16 = fabsf(v6);
if ((!(t_16 <= (3.4028235e38f)))) {
uint8_t t_17 = 0;
tn_release(mark); tn_del_out(dr_1); return t_17;
}
int64_t t_18 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v2->len, 0)) tn_panic(1, 1493172361, t_18, v2->len);
((float *)v2->p)[t_18] = v6;
uint8_t t_19 = 1;
tn_release(mark); tn_del_out(dr_1); return t_19;
}
static inline uint8_t f__several_pulse_route(S_pulse_route__Row * v0, int32_t v1, int32_t v2, tn_arr * v3, int32_t v4) {
int32_t v5;
int32_t v6;
int32_t t_1 = f__kind_pulse_route(v0, v1);
uint8_t t_2 = (t_1 != 4);
if (!t_2) {
tn_arr * t_3 = v0->f1;
int64_t t_4 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)t_3->len, 0)) tn_panic(1, 1493172366, t_4, t_3->len);
int32_t t_5 = ((S_plugin_text_PlugPart *)t_3->p)[t_4].f3;
t_2 = (t_5 != v2);
}
if (t_2) {
return 0;
}
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_6), 0)) tn_panic(217, 1493172367, 0, 0);
v5 = t_6;
int32_t t_7 = v2;
{
for (v6 = 0; v6 < t_7; v6++) { 
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(v4, v6, &t_8), 0)) tn_panic(217, 1493172369, 0, 0);
uint8_t t_9 = f__scalar_pulse_route(v0, v5, v3, t_8);
if ((!t_9)) {
return 0;
}
int32_t t_10 = f__behind_pulse_route(v0, v5);
v5 = t_10;
}

}

return 1;
}
static inline uint8_t f__in_pulse_route(float v0, float v1, float v2) {
uint8_t t_1 = (v0 >= v1);
if (t_1) {
t_1 = (v0 <= v2);
}
return t_1;
}
static inline uint8_t f__is_view(tn_arr * v0, int32_t v1) {
int32_t v2;
int64_t l_1 = v0->len; void *d_1 = (void *)v0->p;
int64_t t_2 = v1;
int64_t t_3 = INT64_C(0) + t_2;
if (__builtin_expect_with_probability(tn_fits_int(t_3, 0, 3) && tn_fits(t_3, 0, 3, l_1), 1, 1.0)) {
for (v2 = 0; v2 < 3; v2++) { 
float t_4 = ((float *)d_1)[((int64_t)v1 + (int64_t)v2)];
float t_5 = fabsf(t_4);
if ((!(t_5 <= (100000000.0f)))) {
return 0;
}
}
} else {
for (v2 = 0; v2 < 3; v2++) { 
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(v1, v2, &t_6), 0)) tn_panic(217, 1493172378, 0, 0);
int64_t t_7 = (int64_t)t_6;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)l_1, 0)) tn_panic(1, 1493172378, t_7, l_1);
float t_8 = ((float *)d_1)[t_7];
float t_9 = fabsf(t_8);
if ((!(t_9 <= (100000000.0f)))) {
return 0;
}
}

}

int32_t t_10; if (__builtin_expect(__builtin_add_overflow(v1, 3, &t_10), 0)) tn_panic(217, 1493172379, 0, 0);
int64_t t_11 = (int64_t)t_10;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v0->len, 0)) tn_panic(1, 1493172379, t_11, v0->len);
float t_12 = ((float *)v0->p)[t_11];
uint8_t t_13 = ((uint8_t)tn_lt_f32((0.0f), t_12));
if (t_13) {
int32_t t_14; if (__builtin_expect(__builtin_add_overflow(v1, 3, &t_14), 0)) tn_panic(217, 1493172379, 0, 0);
int64_t t_15 = (int64_t)t_14;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v0->len, 0)) tn_panic(1, 1493172379, t_15, v0->len);
float t_16 = ((float *)v0->p)[t_15];
t_13 = (t_16 <= (100000000.0f));
}
uint8_t t_17 = t_13;
if (t_17) {
int32_t t_18; if (__builtin_expect(__builtin_add_overflow(v1, 4, &t_18), 0)) tn_panic(217, 1493172379, 0, 0);
int64_t t_19 = (int64_t)t_18;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v0->len, 0)) tn_panic(1, 1493172379, t_19, v0->len);
float t_20 = ((float *)v0->p)[t_19];
float t_21 = fabsf(t_20);
t_17 = (t_21 <= (1.571f));
}
uint8_t t_22 = t_17;
if (t_22) {
int32_t t_23; if (__builtin_expect(__builtin_add_overflow(v1, 5, &t_23), 0)) tn_panic(217, 1493172379, 0, 0);
int64_t t_24 = (int64_t)t_23;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)v0->len, 0)) tn_panic(1, 1493172379, t_24, v0->len);
float t_25 = ((float *)v0->p)[t_24];
float t_26 = fabsf(t_25);
t_22 = (t_26 <= (1000000.0f));
}
uint8_t t_27 = t_22;
if (t_27) {
int32_t t_28; if (__builtin_expect(__builtin_add_overflow(v1, 6, &t_28), 0)) tn_panic(217, 1493172379, 0, 0);
int64_t t_29 = (int64_t)t_28;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)v0->len, 0)) tn_panic(1, 1493172379, t_29, v0->len);
float t_30 = ((float *)v0->p)[t_29];
uint8_t t_31 = f__in_pulse_route(t_30, (0.001f), (3.141f));
t_27 = t_31;
}
uint8_t t_32 = t_27;
if (t_32) {
int32_t t_33; if (__builtin_expect(__builtin_add_overflow(v1, 7, &t_33), 0)) tn_panic(217, 1493172380, 0, 0);
int64_t t_34 = (int64_t)t_33;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)v0->len, 0)) tn_panic(1, 1493172380, t_34, v0->len);
float t_35 = ((float *)v0->p)[t_34];
t_32 = (t_35 >= (1e-6f));
}
uint8_t t_36 = t_32;
if (t_36) {
int32_t t_37; if (__builtin_expect(__builtin_add_overflow(v1, 7, &t_37), 0)) tn_panic(217, 1493172380, 0, 0);
int64_t t_38 = (int64_t)t_37;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)v0->len, 0)) tn_panic(1, 1493172380, t_38, v0->len);
float t_39 = ((float *)v0->p)[t_38];
int32_t t_40; if (__builtin_expect(__builtin_add_overflow(v1, 8, &t_40), 0)) tn_panic(217, 1493172380, 0, 0);
int64_t t_41 = (int64_t)t_40;
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)v0->len, 0)) tn_panic(1, 1493172380, t_41, v0->len);
float t_42 = ((float *)v0->p)[t_41];
t_36 = ((uint8_t)tn_lt_f32(t_39, t_42));
}
uint8_t t_43 = t_36;
if (t_43) {
int32_t t_44; if (__builtin_expect(__builtin_add_overflow(v1, 8, &t_44), 0)) tn_panic(217, 1493172380, 0, 0);
int64_t t_45 = (int64_t)t_44;
if (__builtin_expect((uint64_t)t_45 >= (uint64_t)v0->len, 0)) tn_panic(1, 1493172380, t_45, v0->len);
float t_46 = ((float *)v0->p)[t_45];
t_43 = (t_46 <= (10000000000.0f));
}
uint8_t t_47 = t_43;
if (t_47) {
int32_t t_48; if (__builtin_expect(__builtin_add_overflow(v1, 9, &t_48), 0)) tn_panic(217, 1493172380, 0, 0);
int64_t t_49 = (int64_t)t_48;
if (__builtin_expect((uint64_t)t_49 >= (uint64_t)v0->len, 0)) tn_panic(1, 1493172380, t_49, v0->len);
float t_50 = ((float *)v0->p)[t_49];
uint8_t t_51 = f__in_pulse_route(t_50, (0.0f), (100000000.0f));
t_47 = t_51;
}
uint8_t t_52 = t_47;
if (t_52) {
int32_t t_53; if (__builtin_expect(__builtin_add_overflow(v1, 10, &t_53), 0)) tn_panic(217, 1493172380, 0, 0);
int64_t t_54 = (int64_t)t_53;
if (__builtin_expect((uint64_t)t_54 >= (uint64_t)v0->len, 0)) tn_panic(1, 1493172380, t_54, v0->len);
float t_55 = ((float *)v0->p)[t_54];
uint8_t t_56 = f__in_pulse_route(t_55, (0.0f), (128.0f));
t_52 = t_56;
}
uint8_t t_57 = t_52;
if (t_57) {
int32_t t_58; if (__builtin_expect(__builtin_add_overflow(v1, 11, &t_58), 0)) tn_panic(217, 1493172380, 0, 0);
int64_t t_59 = (int64_t)t_58;
if (__builtin_expect((uint64_t)t_59 >= (uint64_t)v0->len, 0)) tn_panic(1, 1493172380, t_59, v0->len);
float t_60 = ((float *)v0->p)[t_59];
float t_61 = fabsf(t_60);
t_57 = (t_61 <= (16.0f));
}
uint8_t t_62 = t_57;
if (t_62) {
int32_t t_63; if (__builtin_expect(__builtin_add_overflow(v1, 12, &t_63), 0)) tn_panic(217, 1493172380, 0, 0);
int64_t t_64 = (int64_t)t_63;
if (__builtin_expect((uint64_t)t_64 >= (uint64_t)v0->len, 0)) tn_panic(1, 1493172380, t_64, v0->len);
float t_65 = ((float *)v0->p)[t_64];
float t_66 = fabsf(t_65);
t_62 = (t_66 <= (16.0f));
}
return t_62;
}
static inline uint8_t f__pose_pulse_route(S_pulse_route__Row * v0, int32_t v1, tn_arr * v2, tn_arr * v3, int32_t v4) {
int32_t v5;
int32_t v6;
int32_t v7;
int32_t v8;
tn_arr * v9;
int32_t v10;
int32_t v11;
int32_t v12;
tn_arr * v13;
float v14;
float v15;
float v16;
float v17;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
static const struct { int32_t len; char d[5]; } s_2 = { 4, { 112,111,115,101,0 } };
int32_t t_3 = f__field_pulse_route(v0, v1, ((tn_str *)&s_2));
v5 = t_3;
int32_t t_4 = f__kind_pulse_route(v0, v5);
uint8_t t_5 = (t_4 != 5);
if (!t_5) {
tn_arr * t_6 = v0->f1;
int64_t t_7 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_6->len, 0)) tn_panic(1, 1493172387, t_7, t_6->len);
int32_t t_8 = ((S_plugin_text_PlugPart *)t_6->p)[t_7].f3;
t_5 = (t_8 != 13);
}
if (t_5) {
uint8_t t_9 = 0;
tn_release(mark); tn_del_out(dr_1); return t_9;
}
static const struct { int32_t len; char d[2]; } s_10 = { 1, { 118,0 } };
int32_t t_11 = f__field_pulse_route(v0, v5, ((tn_str *)&s_10));
v6 = t_11;
static const struct { int32_t len; char d[6]; } s_12 = { 5, { 111,114,116,104,111,0 } };
int32_t t_13 = f__field_pulse_route(v0, v5, ((tn_str *)&s_12));
v7 = t_13;
static const struct { int32_t len; char d[5]; } s_14 = { 4, { 115,105,122,101,0 } };
int32_t t_15 = f__field_pulse_route(v0, v5, ((tn_str *)&s_14));
v8 = t_15;
int32_t t_16 = f__kind_pulse_route(v0, v6);
uint8_t t_17 = (t_16 != 2);
if (!t_17) {
static const struct { int32_t len; char d[2]; } s_18 = { 1, { 49,0 } };
uint8_t t_19 = f__is_pulse_route(v0, v6, ((tn_str *)&s_18));
t_17 = (!t_19);
}
uint8_t t_20 = t_17;
if (!t_20) {
int32_t t_21 = f__kind_pulse_route(v0, v7);
t_20 = (t_21 != 1);
}
if (t_20) {
uint8_t t_22 = 0;
tn_release(mark); tn_del_out(dr_1); return t_22;
}
int32_t t_23 = f__kind_pulse_route(v0, v8);
uint8_t t_24 = (t_23 != 4);
if (!t_24) {
tn_arr * t_25 = v0->f1;
int64_t t_26 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)t_25->len, 0)) tn_panic(1, 1493172392, t_26, t_25->len);
int32_t t_27 = ((S_plugin_text_PlugPart *)t_25->p)[t_26].f3;
t_24 = (t_27 != 2);
}
if (t_24) {
uint8_t t_28 = 0;
tn_release(mark); tn_del_out(dr_1); return t_28;
}
tn_arr * t_29 = tn_del_arr_new(0, 2, 8, 3725, 1493172393);
((uint64_t *)t_29->p)[0] = UINT64_C(0);
((uint64_t *)t_29->p)[1] = UINT64_C(0);
v9 = t_29;
int32_t t_30; if (__builtin_expect(__builtin_add_overflow(v8, 1, &t_30), 0)) tn_panic(217, 1493172394, 0, 0);
uint8_t t_31 = f__natural(v0, t_30, v9, 0);
uint8_t t_32 = (!t_31);
if (!t_32) {
int32_t t_33; if (__builtin_expect(__builtin_add_overflow(v8, 2, &t_33), 0)) tn_panic(217, 1493172394, 0, 0);
uint8_t t_34 = f__natural(v0, t_33, v9, 1);
t_32 = (!t_34);
}
if (t_32) {
uint8_t t_35 = 0;
tn_release(mark); tn_del_out(dr_1); return t_35;
}
int64_t l_36 = v9->len; void *d_36 = (void *)v9->p;
int64_t l_37 = v3->len; void *d_37 = (void *)v3->p;
int64_t t_38 = v4;
int64_t t_39 = 3;
int64_t t_40 = t_38 * t_39;
int64_t t_41 = INT64_C(0) + t_40;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, 2, l_36) && t_40 == (int32_t)t_40 && tn_fits_int(t_41, 0, 2) && tn_fits(t_41, 0, 2, l_37), 1, 1.0)) {
for (v10 = 0; v10 < 2; v10++) { 
uint64_t t_42 = ((uint64_t *)d_36)[(int64_t)v10];
uint8_t t_43 = (t_42 < UINT64_C(1));
if (!t_43) {
uint64_t t_44 = ((uint64_t *)d_36)[(int64_t)v10];
t_43 = (t_44 > UINT64_C(65536));
}
if (t_43) {
uint8_t t_45 = 0;
tn_release(mark); tn_del_out(dr_1); return t_45;
}
int64_t t_46 = (((int64_t)v4 * (int64_t)3) + (int64_t)v10);
uint64_t t_47 = ((uint64_t *)d_36)[(int64_t)v10];
if (__builtin_expect(t_47 > INT32_MAX, 0)) tn_panic(117, 1493172397, t_47, 4);
((int32_t *)d_37)[t_46] = ((int32_t)t_47);
}
} else {
for (v10 = 0; v10 < 2; v10++) { 
int64_t t_48 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_48 >= (uint64_t)l_36, 0)) tn_panic(1, 1493172396, t_48, l_36);
uint64_t t_49 = ((uint64_t *)d_36)[t_48];
uint8_t t_50 = (t_49 < UINT64_C(1));
if (!t_50) {
int64_t t_51 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_51 >= (uint64_t)l_36, 0)) tn_panic(1, 1493172396, t_51, l_36);
uint64_t t_52 = ((uint64_t *)d_36)[t_51];
t_50 = (t_52 > UINT64_C(65536));
}
if (t_50) {
uint8_t t_53 = 0;
tn_release(mark); tn_del_out(dr_1); return t_53;
}
int32_t t_54; if (__builtin_expect(__builtin_mul_overflow(v4, 3, &t_54), 0)) tn_panic(217, 1493172397, 0, 0);
int32_t t_55; if (__builtin_expect(__builtin_add_overflow(t_54, v10, &t_55), 0)) tn_panic(217, 1493172397, 0, 0);
int64_t t_56 = (int64_t)t_55;
int64_t t_57 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_57 >= (uint64_t)l_36, 0)) tn_panic(1, 1493172397, t_57, l_36);
uint64_t t_58 = ((uint64_t *)d_36)[t_57];
if (__builtin_expect(t_58 > INT32_MAX, 0)) tn_panic(117, 1493172397, t_58, 4);
if (__builtin_expect((uint64_t)t_56 >= (uint64_t)l_37, 0)) tn_panic(1, 1493172397, t_56, l_37);
((int32_t *)d_37)[t_56] = ((int32_t)t_58);
}

}

int32_t t_59; if (__builtin_expect(__builtin_mul_overflow(v4, 3, &t_59), 0)) tn_panic(217, 1493172399, 0, 0);
int32_t t_60; if (__builtin_expect(__builtin_add_overflow(t_59, 2, &t_60), 0)) tn_panic(217, 1493172399, 0, 0);
int64_t t_61 = (int64_t)t_60;
int32_t t_62;
tn_arr * t_63 = v0->f1;
int64_t t_64 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_64 >= (uint64_t)t_63->len, 0)) tn_panic(1, 1493172399, t_64, t_63->len);
int32_t t_65 = ((S_plugin_text_PlugPart *)t_63->p)[t_64].f2;
uint8_t t_66 = (t_65 > 0);
switch (t_66) {
case INT64_C(1):
{
t_62 = 1;
break;
}
default: {
t_62 = 0;
break;
}
}
if (__builtin_expect((uint64_t)t_61 >= (uint64_t)v3->len, 0)) tn_panic(1, 1493172399, t_61, v3->len);
((int32_t *)v3->p)[t_61] = t_62;
int32_t t_67; if (__builtin_expect(__builtin_mul_overflow(v4, 13, &t_67), 0)) tn_panic(217, 1493172400, 0, 0);
v11 = t_67;
static const struct { int32_t len; char d[7]; } s_68 = { 6, { 116,97,114,103,101,116,0 } };
int32_t t_69 = f__field_pulse_route(v0, v5, ((tn_str *)&s_68));
uint8_t t_70 = f__several_pulse_route(v0, t_69, 3, v2, v11);
if ((!t_70)) {
uint8_t t_71 = 0;
tn_release(mark); tn_del_out(dr_1); return t_71;
}
{
for (v12 = 0; v12 < 8; v12++) { 
S_0globals * t_72 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_73 = t_72->f16;
int64_t t_74 = (int64_t)v12;
if (__builtin_expect((uint64_t)t_74 >= (uint64_t)t_73->len, 0)) tn_panic(1, 1493172402, t_74, t_73->len);
tn_str * t_75 = ((tn_str * *)t_73->p)[t_74];
int32_t t_76 = f__field_pulse_route(v0, v5, t_75);
int32_t t_77; if (__builtin_expect(__builtin_add_overflow(v11, 3, &t_77), 0)) tn_panic(217, 1493172402, 0, 0);
int32_t t_78; if (__builtin_expect(__builtin_add_overflow(t_77, v12, &t_78), 0)) tn_panic(217, 1493172402, 0, 0);
uint8_t t_79 = f__scalar_pulse_route(v0, t_76, v2, t_78);
if ((!t_79)) {
uint8_t t_80 = 0;
tn_release(mark); tn_del_out(dr_1); return t_80;
}
}

}

static const struct { int32_t len; char d[6]; } s_81 = { 5, { 115,104,105,102,116,0 } };
int32_t t_82 = f__field_pulse_route(v0, v5, ((tn_str *)&s_81));
int32_t t_83; if (__builtin_expect(__builtin_add_overflow(v11, 11, &t_83), 0)) tn_panic(217, 1493172403, 0, 0);
uint8_t t_84 = f__several_pulse_route(v0, t_82, 2, v2, t_83);
uint8_t t_85 = (!t_84);
if (!t_85) {
uint8_t t_86 = f__is_view(v2, v11);
t_85 = (!t_86);
}
if (t_85) {
uint8_t t_87 = 0;
tn_release(mark); tn_del_out(dr_1); return t_87;
}
tn_arr * t_88 = tn_del_arr_new(0, 4, 4, 3727, 1493172405);
((float *)t_88->p)[0] = (0.0f);
((float *)t_88->p)[1] = (0.0f);
((float *)t_88->p)[2] = (0.0f);
((float *)t_88->p)[3] = (0.0f);
v13 = t_88;
static const struct { int32_t len; char d[4]; } s_89 = { 3, { 121,97,119,0 } };
int32_t t_90 = f__field_pulse_route(v0, v1, ((tn_str *)&s_89));
uint8_t t_91 = f__scalar_pulse_route(v0, t_90, v13, 3);
uint8_t t_92 = (!t_91);
if (!t_92) {
int64_t t_93 = (int64_t)3;
if (__builtin_expect((uint64_t)t_93 >= (uint64_t)v13->len, 0)) tn_panic(1, 1493172406, t_93, v13->len);
float t_94 = ((float *)v13->p)[t_93];
int32_t t_95; if (__builtin_expect(__builtin_add_overflow(v11, 5, &t_95), 0)) tn_panic(217, 1493172406, 0, 0);
int64_t t_96 = (int64_t)t_95;
if (__builtin_expect((uint64_t)t_96 >= (uint64_t)v2->len, 0)) tn_panic(1, 1493172406, t_96, v2->len);
float t_97 = ((float *)v2->p)[t_96];
t_92 = (t_94 != t_97);
}
uint8_t t_98 = t_92;
if (!t_98) {
static const struct { int32_t len; char d[4]; } s_99 = { 3, { 101,121,101,0 } };
int32_t t_100 = f__field_pulse_route(v0, v1, ((tn_str *)&s_99));
uint8_t t_101 = f__several_pulse_route(v0, t_100, 3, v13, 0);
t_98 = (!t_101);
}
if (t_98) {
uint8_t t_102 = 0;
tn_release(mark); tn_del_out(dr_1); return t_102;
}
int32_t t_103; if (__builtin_expect(__builtin_add_overflow(v11, 3, &t_103), 0)) tn_panic(217, 1493172407, 0, 0);
int64_t t_104 = (int64_t)t_103;
if (__builtin_expect((uint64_t)t_104 >= (uint64_t)v2->len, 0)) tn_panic(1, 1493172407, t_104, v2->len);
float t_105 = ((float *)v2->p)[t_104];
v14 = t_105;
int32_t t_106; if (__builtin_expect(__builtin_add_overflow(v11, 4, &t_106), 0)) tn_panic(217, 1493172408, 0, 0);
int64_t t_107 = (int64_t)t_106;
if (__builtin_expect((uint64_t)t_107 >= (uint64_t)v2->len, 0)) tn_panic(1, 1493172408, t_107, v2->len);
float t_108 = ((float *)v2->p)[t_107];
v15 = t_108;
int32_t t_109; if (__builtin_expect(__builtin_add_overflow(v11, 5, &t_109), 0)) tn_panic(217, 1493172409, 0, 0);
int64_t t_110 = (int64_t)t_109;
if (__builtin_expect((uint64_t)t_110 >= (uint64_t)v2->len, 0)) tn_panic(1, 1493172409, t_110, v2->len);
float t_111 = ((float *)v2->p)[t_110];
v16 = t_111;
float t_112 = tn_max_f32((1.0f), v14);
v17 = ((2e-6f) * t_112);
int64_t t_113 = (int64_t)0;
if (__builtin_expect((uint64_t)t_113 >= (uint64_t)v13->len, 0)) tn_panic(1, 1493172411, t_113, v13->len);
float t_114 = ((float *)v13->p)[t_113];
int64_t t_115 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_115 >= (uint64_t)v2->len, 0)) tn_panic(1, 1493172411, t_115, v2->len);
float t_116 = ((float *)v2->p)[t_115];
float t_117 = (t_114 - (t_116 + (((f_sin2f(v16)) * (f_cos2f(v15))) * v14)));
float t_118 = fabsf(t_117);
uint8_t t_119 = (t_118 <= v17);
if (t_119) {
int64_t t_120 = (int64_t)1;
if (__builtin_expect((uint64_t)t_120 >= (uint64_t)v13->len, 0)) tn_panic(1, 1493172411, t_120, v13->len);
float t_121 = ((float *)v13->p)[t_120];
int32_t t_122; if (__builtin_expect(__builtin_add_overflow(v11, 1, &t_122), 0)) tn_panic(217, 1493172411, 0, 0);
int64_t t_123 = (int64_t)t_122;
if (__builtin_expect((uint64_t)t_123 >= (uint64_t)v2->len, 0)) tn_panic(1, 1493172411, t_123, v2->len);
float t_124 = ((float *)v2->p)[t_123];
float t_125 = (t_121 - (t_124 + ((f_sin2f(v15)) * v14)));
float t_126 = fabsf(t_125);
t_119 = (t_126 <= v17);
}
uint8_t t_127 = t_119;
if (t_127) {
int64_t t_128 = (int64_t)2;
if (__builtin_expect((uint64_t)t_128 >= (uint64_t)v13->len, 0)) tn_panic(1, 1493172412, t_128, v13->len);
float t_129 = ((float *)v13->p)[t_128];
int32_t t_130; if (__builtin_expect(__builtin_add_overflow(v11, 2, &t_130), 0)) tn_panic(217, 1493172412, 0, 0);
int64_t t_131 = (int64_t)t_130;
if (__builtin_expect((uint64_t)t_131 >= (uint64_t)v2->len, 0)) tn_panic(1, 1493172412, t_131, v2->len);
float t_132 = ((float *)v2->p)[t_131];
float t_133 = (t_129 - (t_132 + (((f_cos2f(v16)) * (f_cos2f(v15))) * v14)));
float t_134 = fabsf(t_133);
t_127 = (t_134 <= v17);
}
uint8_t t_135 = t_127;
tn_release(mark); tn_del_out(dr_1); return t_135;
}
static inline uint8_t f__is_region(tn_str * v0) {
int32_t t_1 = v0->len;
uint8_t t_2 = (t_1 >= 5);
if (t_2) {
int32_t t_3 = v0->len;
t_2 = (t_3 <= 24);
}
uint8_t t_4 = t_2;
if (t_4) {
static const struct { int32_t len; char d[5]; } s_5 = { 4, { 109,97,112,46,0 } };
uint8_t t_6 = tn_starts(v0, ((tn_str *)&s_5));
t_4 = t_6;
}
uint8_t t_7 = t_4;
if (t_7) {
int32_t t_8 = v0->len;
int32_t t_9 = f__digits_pulse_route(v0, 4, t_8);
int32_t t_10 = v0->len;
t_7 = (t_9 == t_10);
}
return t_7;
}
static inline int32_t f__line_pulse_route(S_pulse_route__Way * v0, tn_str * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4) {
S_pulse_route__Row * v5;
tn_arr * v6;
int32_t v7;
int32_t v8;
int32_t v9;
int32_t v10;
int32_t v11;
int32_t v12;
tn_str * v13;
uint8_t v14;
int32_t v15;
int32_t v16;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = f_read_plugin_text(v1);
S_pulse_route__Row * t_2 = tn_alloc(sizeof(S_pulse_route__Row));
t_2->f0 = v1;
t_2->f1 = t_1;
v5 = t_2;
tn_arr * t_3 = v5->f1;
tn_arr * t_4 = v5->f1;
int32_t t_5 = t_4->len;
int64_t t_6 = ((int64_t)t_5 - (int64_t)1);
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_3->len, 0)) tn_panic(1, 1493172430, t_6, t_3->len);
int32_t t_7 = ((S_plugin_text_PlugPart *)t_3->p)[t_6].f0;
uint8_t t_8 = (t_7 < 0);
if (!t_8) {
tn_arr * t_9 = v5->f1;
int64_t t_10 = (int64_t)0;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_9->len, 0)) tn_panic(1, 1493172430, t_10, t_9->len);
int32_t t_11 = ((S_plugin_text_PlugPart *)t_9->p)[t_10].f0;
t_8 = (t_11 != 5);
}
uint8_t t_12 = t_8;
if (!t_12) {
uint8_t t_13 = f__is_sound_pulse_route(v5);
t_12 = (!t_13);
}
if (t_12) {
return 0;
}
static const struct { int32_t len; char d[3]; } s_14 = { 2, { 109,115,0 } };
int32_t t_15 = f__field_pulse_route(v5, 0, ((tn_str *)&s_14));
int32_t t_16 = f__kind_pulse_route(v5, t_15);
if ((t_16 != 2)) {
return 0;
}
tn_arr * t_17 = tn_del_arr_new(0, 1, 8, 3725, 1493172432);
((uint64_t *)t_17->p)[0] = UINT64_C(0);
v6 = t_17;
static const struct { int32_t len; char d[2]; } s_18 = { 1, { 102,0 } };
int32_t t_19 = f__field_pulse_route(v5, 0, ((tn_str *)&s_18));
v7 = t_19;
static const struct { int32_t len; char d[4]; } s_20 = { 3, { 103,112,117,0 } };
int32_t t_21 = f__field_pulse_route(v5, 0, ((tn_str *)&s_20));
v8 = t_21;
if ((v8 >= 0)) {
int32_t t_22;
uint8_t t_23 = (v7 < 0);
if (t_23) {
uint8_t t_24 = f__natural(v5, v8, v6, 0);
t_23 = t_24;
}
uint8_t t_25 = t_23;
switch (t_25) {
case INT64_C(1):
{
t_22 = 1;
break;
}
default: {
t_22 = 0;
break;
}
}
return t_22;
}
static const struct { int32_t len; char d[8]; } s_26 = { 7, { 115,116,97,114,116,117,112,0 } };
int32_t t_27 = f__field_pulse_route(v5, 0, ((tn_str *)&s_26));
v9 = t_27;
uint8_t t_28 = f__natural(v5, v7, v6, 0);
uint8_t t_29 = (!t_28);
if (!t_29) {
int64_t t_30 = (int64_t)0;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)v6->len, 0)) tn_panic(1, 1493172437, t_30, v6->len);
uint64_t t_31 = ((uint64_t *)v6->p)[t_30];
uint64_t t_32 = v0->f0;
t_29 = (t_31 <= t_32);
}
uint8_t t_33 = t_29;
if (!t_33) {
int32_t t_34 = f__kind_pulse_route(v5, v9);
t_33 = (t_34 != 1);
}
if (t_33) {
return 0;
}
int64_t t_35 = (int64_t)0;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)v6->len, 0)) tn_panic(1, 1493172438, t_35, v6->len);
uint64_t t_36 = ((uint64_t *)v6->p)[t_35];
v0->f0 = t_36;
tn_arr * t_37 = v5->f1;
int64_t t_38 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)t_37->len, 0)) tn_panic(1, 1493172439, t_38, t_37->len);
int32_t t_39 = ((S_plugin_text_PlugPart *)t_37->p)[t_38].f2;
if ((t_39 > 0)) {
int32_t t_40;
int32_t t_41 = v0->f2;
uint8_t t_42 = (t_41 == 0);
switch (t_42) {
case INT64_C(1):
{
t_40 = 1;
break;
}
default: {
t_40 = 0;
break;
}
}
return t_40;
}
static const struct { int32_t len; char d[4]; } s_43 = { 3, { 99,116,120,0 } };
int32_t t_44 = f__field_pulse_route(v5, 0, ((tn_str *)&s_43));
v10 = t_44;
static const struct { int32_t len; char d[7]; } s_45 = { 6, { 114,101,103,105,111,110,0 } };
int32_t t_46 = f__field_pulse_route(v5, v10, ((tn_str *)&s_45));
v11 = t_46;
static const struct { int32_t len; char d[7]; } s_47 = { 6, { 101,118,101,110,116,115,0 } };
int32_t t_48 = f__field_pulse_route(v5, v10, ((tn_str *)&s_47));
v12 = t_48;
int32_t t_49 = f__kind_pulse_route(v5, v11);
uint8_t t_50 = (t_49 != 3);
if (!t_50) {
int32_t t_51 = f__kind_pulse_route(v5, v12);
t_50 = (t_51 != 4);
}
if (t_50) {
return 0;
}
tn_str * t_52 = f__said_pulse_route(v5, v11);
v13 = t_52;
uint8_t t_53 = f__is_region(v13);
uint8_t t_54 = (!t_53);
if (!t_54) {
int32_t t_55 = v0->f2;
uint8_t t_56 = (t_55 > 0);
if (t_56) {
tn_str * t_57 = v0->f1;
t_56 = ((uint8_t)!tn_streq(v13, t_57));
}
t_54 = t_56;
}
if (t_54) {
return 0;
}
v14 = 0;
int32_t t_58; if (__builtin_expect(__builtin_add_overflow(v12, 1, &t_58), 0)) tn_panic(217, 1493172447, 0, 0);
v15 = t_58;
tn_arr * t_59 = v5->f1;
int64_t t_60 = (int64_t)v12;
if (__builtin_expect((uint64_t)t_60 >= (uint64_t)t_59->len, 0)) tn_panic(1, 1493172448, t_60, t_59->len);
int32_t t_61 = ((S_plugin_text_PlugPart *)t_59->p)[t_60].f3;
int32_t t_62 = t_61;
{
for (v16 = 0; v16 < t_62; v16++) { 
tn_arr * t_63 = v5->f1;
int64_t t_64 = (int64_t)v15;
if (__builtin_expect((uint64_t)t_64 >= (uint64_t)t_63->len, 0)) tn_panic(1, 1493172449, t_64, t_63->len);
int32_t t_65 = ((S_plugin_text_PlugPart *)t_63->p)[t_64].f0;
if ((t_65 != 3)) {
return 0;
}
static const struct { int32_t len; char d[11]; } s_66 = { 10, { 102,105,114,115,116,95,118,105,101,119,0 } };
uint8_t t_67 = f__is_pulse_route(v5, v15, ((tn_str *)&s_66));
if (t_67) {
v14 = 1;
}
int32_t t_68; if (__builtin_expect(__builtin_add_overflow(v15, 1, &t_68), 0)) tn_panic(217, 1493172451, 0, 0);
v15 = t_68;
}

}

int32_t t_69 = v0->f2;
uint8_t t_70 = (v14 != (t_69 == 0));
if (!t_70) {
int32_t t_71 = v0->f2;
t_70 = (t_71 >= 1801);
}
uint8_t t_72 = t_70;
if (!t_72) {
int32_t t_73 = v0->f2;
uint8_t t_74 = f__pose_pulse_route(v5, v10, v3, v4, t_73);
t_72 = (!t_74);
}
if (t_72) {
return 0;
}
int32_t t_75 = v0->f2;
int64_t t_76 = (int64_t)t_75;
uint64_t t_77 = v0->f0;
if (__builtin_expect((uint64_t)t_76 >= (uint64_t)v2->len, 0)) tn_panic(1, 1493172454, t_76, v2->len);
((uint64_t *)v2->p)[t_76] = t_77;
tn_str * t_78 = tn_keep_ks(v13, ks);
{ static const int32_t D[] = { 0, 1 }; tn_drop_ks(ks, ksd, (void *)(v0->f1), D); }
v0->f1 = t_78;
return 2;
}
static tn_str * f_read_pulse_route(tn_str * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3) {
S_pulse_route__Way * v4;
int32_t v5;
int32_t v6;
int32_t v7;
int32_t v8;
static const struct { int32_t len; char d[1]; } s_1 = { 0, { 0 } };
S_pulse_route__Way * t_2 = tn_alloc(sizeof(S_pulse_route__Way));
t_2->f0 = UINT64_C(0);
t_2->f1 = ((tn_str *)&s_1);
t_2->f2 = 0;
v4 = t_2;
v5 = 0;
v6 = 0;
tn_side sv0; tn_side_enter_f(&sv0);
char *m_3 = tn_mark();
int64_t dr_4 = tn_del_in();
for (;;) { tn_release(m_3); tn_del_round(dr_4); tn_side_round(&sv0);
int32_t t_5 = v0->len;
if (!(v5 < t_5)) break;
v7 = v5;
for (;;) { 
int32_t t_6 = v0->len;
uint8_t t_7 = (v7 < t_6);
if (t_7) {
int64_t t_8 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v0->len, 0)) tn_panic(1, 1493172466, t_8, v0->len);
int32_t t_9 = (uint8_t)v0->d[t_8];
t_7 = (t_9 != 10);
}
if (!t_7) break;
v7 = (v7 + 1);
}


int32_t t_10; if (__builtin_expect(__builtin_add_overflow(v6, 1, &t_10), 0)) tn_panic(217, 1493172467, 0, 0);
v6 = t_10;
uint8_t t_11 = (v6 > 32768);
if (!t_11) {
t_11 = (v7 == v5);
}
uint8_t t_12 = t_11;
if (!t_12) {
int32_t t_13; if (__builtin_expect(__builtin_sub_overflow(v7, v5, &t_13), 0)) tn_panic(217, 1493172468, 0, 0);
t_12 = (t_13 > 16384);
}
if (t_12) {
static const struct { int32_t len; char d[1]; } s_14 = { 0, { 0 } };
tn_str * t_15 = tn_keep_str(((tn_str *)&s_14), &sv0);
tn_side_exit(&sv0);
tn_str * t_16 = t_15;
tn_del_out(dr_4);
return t_16;
}
tn_str * t_17 = tn_slice(v0, v5, (int64_t)v7, 1493172469);
tn_ks = &sv0; tn_ksd = 1;
int32_t t_18 = f__line_pulse_route(v4, t_17, v1, v2, v3);
v8 = t_18;
if ((v8 == 0)) {
static const struct { int32_t len; char d[1]; } s_19 = { 0, { 0 } };
tn_str * t_20 = tn_keep_str(((tn_str *)&s_19), &sv0);
tn_side_exit(&sv0);
tn_str * t_21 = t_20;
tn_del_out(dr_4);
return t_21;
}
if ((v8 == 2)) {
int32_t t_22 = v4->f2;
int32_t t_23; if (__builtin_expect(__builtin_add_overflow(t_22, 1, &t_23), 0)) tn_panic(217, 1493172471, 0, 0);
v4->f2 = t_23;
}
int32_t t_24; if (__builtin_expect(__builtin_add_overflow(v7, 1, &t_24), 0)) tn_panic(217, 1493172472, 0, 0);
v5 = t_24;
}
tn_release(m_3); tn_del_round(dr_4); tn_side_round(&sv0);
tn_side_exit(&sv0); tn_del_out(dr_4);
int32_t t_25 = v4->f2;
if ((t_25 < 1801)) {
int32_t t_26 = v4->f2;
int64_t t_27 = (int64_t)t_26;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)v1->len, 0)) tn_panic(1, 1493172474, t_27, v1->len);
((uint64_t *)v1->p)[t_27] = UINT64_C(0);
}
tn_str * t_28 = v4->f1;
return t_28;
}
static void f__put_zip_store(S_zip_store__Out * v0, int64_t v1, int32_t v2) {
int32_t v3;
int32_t t_1 = v2;
{
for (v3 = 0; v3 < t_1; v3++) { 
tn_arr * t_2 = v0->f0;
int32_t t_3 = v0->f1;
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(t_3, v3, &t_4), 0)) tn_panic(217, 91972698124, 0, 0);
int64_t t_5 = (int64_t)t_4;
int32_t t_6; if (__builtin_expect(__builtin_mul_overflow(8, v3, &t_6), 0)) tn_panic(217, 91972698124, 0, 0);
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_2->len, 0)) tn_panic(1, 91972698124, t_5, t_2->len);
((tn_u8 *)t_2->p)[t_5] = ((int32_t)((v1 >> (t_6 & 63)) & INT64_C(255)));
}

}

int32_t t_7 = v0->f1;
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(t_7, v2, &t_8), 0)) tn_panic(217, 91972698125, 0, 0);
v0->f1 = t_8;
}
static void f__copy_zip_store(S_zip_store__Out * v0, tn_arr * v1, int32_t v2, int32_t v3) {
tn_arr * v4;
int32_t v5;
int32_t v6;
tn_arr * t_1 = v0->f0;
v4 = t_1;
int32_t t_2 = v0->f1;
v5 = t_2;
int32_t t_3 = v3;
int64_t l_4 = v4->len; void *d_4 = (void *)v4->p;
int64_t l_5 = v1->len; void *d_5 = (void *)v1->p;
int64_t t_6 = v5;
int64_t t_7 = INT64_C(0) + t_6;
int64_t t_8 = v2;
int64_t t_9 = INT64_C(0) + t_8;
if (__builtin_expect_with_probability(tn_fits_int(t_7, 0, t_3) && tn_fits(t_7, 0, t_3, l_4) && tn_fits_int(t_9, 0, t_3) && tn_fits(t_9, 0, t_3, l_5), 1, 1.0)) {
for (v6 = 0; v6 < t_3; v6++) { 
int64_t t_10 = ((int64_t)v5 + (int64_t)v6);
int32_t t_11 = ((tn_u8 *)d_5)[((int64_t)v2 + (int64_t)v6)];
((tn_u8 *)d_4)[t_10] = t_11;
}
} else {
for (v6 = 0; v6 < t_3; v6++) { 
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(v5, v6, &t_12), 0)) tn_panic(217, 91972698131, 0, 0);
int64_t t_13 = (int64_t)t_12;
int32_t t_14; if (__builtin_expect(__builtin_add_overflow(v2, v6, &t_14), 0)) tn_panic(217, 91972698131, 0, 0);
int64_t t_15 = (int64_t)t_14;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)l_5, 0)) tn_panic(1, 91972698131, t_15, l_5);
int32_t t_16 = ((tn_u8 *)d_5)[t_15];
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)l_4, 0)) tn_panic(1, 91972698131, t_13, l_4);
((tn_u8 *)d_4)[t_13] = t_16;
}

}

int32_t t_17 = v0->f1;
int32_t t_18; if (__builtin_expect(__builtin_add_overflow(t_17, v3, &t_18), 0)) tn_panic(217, 91972698132, 0, 0);
v0->f1 = t_18;
}
static void f__record_zip_store(S_zip_store__Out * v0, int64_t v1, int64_t v2, int64_t v3) {
f__put_zip_store(v0, INT64_C(20), 2);
f__put_zip_store(v0, INT64_C(0), 6);
f__put_zip_store(v0, INT64_C(33), 2);
f__put_zip_store(v0, v1, 4);
f__put_zip_store(v0, v2, 4);
f__put_zip_store(v0, v2, 4);
f__put_zip_store(v0, v3, 2);
f__put_zip_store(v0, INT64_C(0), 2);
}
static tn_arr * f_pack_zip_store(tn_arr * v0, tn_arr * v1, tn_arr * v2) {
int32_t v3;
int64_t v4;
int32_t v5;
S_zip_store__Out * v6;
tn_arr * v7;
tn_arr * v8;
int32_t v9;
int32_t v10;
int32_t v11;
int32_t v12;
int32_t v13;
int32_t v14;
int32_t v15;
int32_t t_1 = v0->len;
v3 = t_1;
v4 = INT64_C(22);
int32_t t_2 = v3;
int64_t l_3 = v0->len; void *d_3 = (void *)v0->p;
int64_t l_4 = v2->len; void *d_4 = (void *)v2->p;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t_2, l_3) && tn_fits(INT64_C(0), 0, t_2, l_4), 1, 1.0)) {
for (v5 = 0; v5 < t_2; v5++) { 
tn_str * t_5 = ((tn_str * *)d_3)[(int64_t)v5];
int32_t t_6 = t_5->len;
int32_t t_7 = ((int32_t *)d_4)[(int64_t)v5];
v4 = (v4 + ((INT64_C(76) + (INT64_C(2) * ((int64_t)t_6))) + ((int64_t)t_7)));
}
} else {
for (v5 = 0; v5 < t_2; v5++) { 
int64_t t_8 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)l_3, 0)) tn_panic(1, 91972698151, t_8, l_3);
tn_str * t_9 = ((tn_str * *)d_3)[t_8];
int32_t t_10 = t_9->len;
int64_t t_11 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)l_4, 0)) tn_panic(1, 91972698151, t_11, l_4);
int32_t t_12 = ((int32_t *)d_4)[t_11];
v4 = (v4 + ((INT64_C(76) + (INT64_C(2) * ((int64_t)t_10))) + ((int64_t)t_12)));
}

}

uint8_t t_13 = (v3 >= 65535);
if (!t_13) {
t_13 = (v4 > INT64_C(2147483647));
}
if (t_13) {
tn_arr * t_14 = tn_del_arr_new(0, 0, 1, 3719, 91972698152);
return t_14;
}
if (__builtin_expect((int32_t)v4 != v4, 0)) tn_panic(17, 91972698153, v4, 4);
tn_arr * t_15 = tn_arr_fill(((int32_t)v4), &(uint8_t){ 0 }, 1, 91972698153);
S_zip_store__Out * t_16 = tn_alloc(sizeof(S_zip_store__Out));
t_16->f0 = t_15;
t_16->f1 = 0;
v6 = t_16;
tn_arr * t_17 = tn_arr_fill(v3, &(int32_t){ 0 }, 4, 91972698154);
v7 = t_17;
tn_arr * t_18 = tn_arr_fill(v3, &(int64_t){ ((int64_t)INT64_C(0)) }, 8, 91972698155);
v8 = t_18;
v9 = 0;
int32_t t_19 = v3;
int64_t l_20 = v7->len; void *d_20 = (void *)v7->p;
int64_t l_21 = v8->len; void *d_21 = (void *)v8->p;
int64_t l_22 = v2->len; void *d_22 = (void *)v2->p;
int64_t l_23 = v0->len; void *d_23 = (void *)v0->p;
char *m_24 = tn_mark();
int64_t dr_25 = tn_del_in();
{
for (v10 = 0; v10 < t_19; v10++) { tn_release(m_24); tn_del_round(dr_25);
int64_t t_26 = (int64_t)v10;
int32_t t_27 = v6->f1;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)l_20, 0)) tn_panic(1, 91972698158, t_26, l_20);
((int32_t *)d_20)[t_26] = t_27;
int64_t t_28 = (int64_t)v10;
int64_t t_29 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)l_22, 0)) tn_panic(1, 91972698159, t_29, l_22);
int32_t t_30 = ((int32_t *)d_22)[t_29];
int32_t t_31; if (__builtin_expect(__builtin_add_overflow(v9, t_30, &t_31), 0)) tn_panic(217, 91972698159, 0, 0);
tn_arr * t_32 = tn_arr_slice(v1, v9, (int64_t)t_31, 1, 91972698159);
int32_t t_33 = f_crc32_digests(t_32);
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)l_21, 0)) tn_panic(1, 91972698159, t_28, l_21);
((int64_t *)d_21)[t_28] = (((int64_t)((int64_t)t_33)) & INT64_C(4294967295));
f__put_zip_store(v6, INT64_C(67324752), 4);
int64_t t_34 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)l_21, 0)) tn_panic(1, 91972698161, t_34, l_21);
int64_t t_35 = ((int64_t *)d_21)[t_34];
int64_t t_36 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)l_22, 0)) tn_panic(1, 91972698161, t_36, l_22);
int32_t t_37 = ((int32_t *)d_22)[t_36];
int64_t t_38 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)l_23, 0)) tn_panic(1, 91972698161, t_38, l_23);
tn_str * t_39 = ((tn_str * *)d_23)[t_38];
int32_t t_40 = t_39->len;
f__record_zip_store(v6, t_35, ((int64_t)t_37), ((int64_t)t_40));
int64_t t_41 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)l_23, 0)) tn_panic(1, 91972698162, t_41, l_23);
tn_str * t_42 = ((tn_str * *)d_23)[t_41];
int32_t t_43 = t_42->len;
int32_t t_44 = t_43;
{
for (v11 = 0; v11 < t_44; v11++) { 
int64_t t_45 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_45 >= (uint64_t)l_23, 0)) tn_panic(1, 91972698162, t_45, l_23);
tn_str * t_46 = ((tn_str * *)d_23)[t_45];
int64_t t_47 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_47 >= (uint64_t)t_46->len, 0)) tn_panic(1, 91972698162, t_47, t_46->len);
int32_t t_48 = (uint8_t)t_46->d[t_47];
f__put_zip_store(v6, ((int64_t)((int64_t)t_48)), 1);
}

}

int64_t t_49 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_49 >= (uint64_t)l_22, 0)) tn_panic(1, 91972698163, t_49, l_22);
int32_t t_50 = ((int32_t *)d_22)[t_49];
f__copy_zip_store(v6, v1, v9, t_50);
int64_t t_51 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_51 >= (uint64_t)l_22, 0)) tn_panic(1, 91972698164, t_51, l_22);
int32_t t_52 = ((int32_t *)d_22)[t_51];
int32_t t_53; if (__builtin_expect(__builtin_add_overflow(v9, t_52, &t_53), 0)) tn_panic(217, 91972698164, 0, 0);
v9 = t_53;
}
tn_release(m_24); tn_del_round(dr_25);
}
 tn_del_out(dr_25);
int32_t t_54 = v6->f1;
v12 = t_54;
int32_t t_55 = v3;
int64_t l_56 = v8->len; void *d_56 = (void *)v8->p;
int64_t l_57 = v2->len; void *d_57 = (void *)v2->p;
int64_t l_58 = v0->len; void *d_58 = (void *)v0->p;
int64_t l_59 = v7->len; void *d_59 = (void *)v7->p;
{
for (v13 = 0; v13 < t_55; v13++) { 
f__put_zip_store(v6, INT64_C(33639248), 4);
f__put_zip_store(v6, INT64_C(20), 2);
int64_t t_60 = (int64_t)v13;
if (__builtin_expect((uint64_t)t_60 >= (uint64_t)l_56, 0)) tn_panic(1, 91972698170, t_60, l_56);
int64_t t_61 = ((int64_t *)d_56)[t_60];
int64_t t_62 = (int64_t)v13;
if (__builtin_expect((uint64_t)t_62 >= (uint64_t)l_57, 0)) tn_panic(1, 91972698170, t_62, l_57);
int32_t t_63 = ((int32_t *)d_57)[t_62];
int64_t t_64 = (int64_t)v13;
if (__builtin_expect((uint64_t)t_64 >= (uint64_t)l_58, 0)) tn_panic(1, 91972698170, t_64, l_58);
tn_str * t_65 = ((tn_str * *)d_58)[t_64];
int32_t t_66 = t_65->len;
f__record_zip_store(v6, t_61, ((int64_t)t_63), ((int64_t)t_66));
f__put_zip_store(v6, INT64_C(0), 10);
int64_t t_67 = (int64_t)v13;
if (__builtin_expect((uint64_t)t_67 >= (uint64_t)l_59, 0)) tn_panic(1, 91972698172, t_67, l_59);
int32_t t_68 = ((int32_t *)d_59)[t_67];
f__put_zip_store(v6, ((int64_t)t_68), 4);
int64_t t_69 = (int64_t)v13;
if (__builtin_expect((uint64_t)t_69 >= (uint64_t)l_58, 0)) tn_panic(1, 91972698173, t_69, l_58);
tn_str * t_70 = ((tn_str * *)d_58)[t_69];
int32_t t_71 = t_70->len;
int32_t t_72 = t_71;
{
for (v14 = 0; v14 < t_72; v14++) { 
int64_t t_73 = (int64_t)v13;
if (__builtin_expect((uint64_t)t_73 >= (uint64_t)l_58, 0)) tn_panic(1, 91972698173, t_73, l_58);
tn_str * t_74 = ((tn_str * *)d_58)[t_73];
int64_t t_75 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_75 >= (uint64_t)t_74->len, 0)) tn_panic(1, 91972698173, t_75, t_74->len);
int32_t t_76 = (uint8_t)t_74->d[t_75];
f__put_zip_store(v6, ((int64_t)((int64_t)t_76)), 1);
}

}

}

}

int32_t t_77 = v6->f1;
int32_t t_78; if (__builtin_expect(__builtin_sub_overflow(t_77, v12, &t_78), 0)) tn_panic(217, 91972698175, 0, 0);
v15 = t_78;
f__put_zip_store(v6, INT64_C(101010256), 4);
f__put_zip_store(v6, INT64_C(0), 4);
f__put_zip_store(v6, ((int64_t)v3), 2);
f__put_zip_store(v6, ((int64_t)v3), 2);
f__put_zip_store(v6, ((int64_t)v15), 4);
f__put_zip_store(v6, ((int64_t)v12), 4);
f__put_zip_store(v6, INT64_C(0), 2);
tn_arr * t_79 = v6->f0;
return t_79;
}
static inline uint8_t f__wrong_plugin_text(S_plugin_text__Text * v0, int32_t v1) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
uint8_t t_1 = v0->f3;
if ((!t_1)) {
tn_arr * t_2 = v0->f2;
int32_t t_3 = v0->f1;
if (__builtin_expect(t_2->len == t_2->cap, 0)) tn_grow_in(t_2, sizeof(S_plugin_text_PlugPart), ks);
((S_plugin_text_PlugPart *)t_2->p)[t_2->len++] = ((S_plugin_text_PlugPart){ .f0 = (-1), .f1 = t_3, .f2 = 0, .f3 = v1 });
}
v0->f3 = 1;
return 0;
}
static void f__blank_plugin_text(S_plugin_text__Text * v0) {
tn_str * v1;
int32_t v2;
tn_str * t_1 = v0->f0;
v1 = t_1;
int32_t t_2 = v0->f1;
v2 = t_2;
for (;;) { 
int32_t t_3 = v1->len;
uint8_t t_4 = (v2 < t_3);
if (t_4) {
int64_t t_5 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v1->len, 0)) tn_panic(1, 44778389554, t_5, v1->len);
int32_t t_6 = (uint8_t)v1->d[t_5];
uint8_t t_7 = (t_6 == 32);
if (!t_7) {
int64_t t_8 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v1->len, 0)) tn_panic(1, 44778389554, t_8, v1->len);
int32_t t_9 = (uint8_t)v1->d[t_8];
t_7 = (t_9 == 9);
}
uint8_t t_10 = t_7;
if (!t_10) {
int64_t t_11 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v1->len, 0)) tn_panic(1, 44778389554, t_11, v1->len);
int32_t t_12 = (uint8_t)v1->d[t_11];
t_10 = (t_12 == 10);
}
uint8_t t_13 = t_10;
if (!t_13) {
int64_t t_14 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v1->len, 0)) tn_panic(1, 44778389554, t_14, v1->len);
int32_t t_15 = (uint8_t)v1->d[t_14];
t_13 = (t_15 == 13);
}
t_4 = t_13;
}
if (!t_4) break;
v2 = (v2 + 1);
}


v0->f1 = v2;
}
static inline int32_t f__digit_plugin_text(int32_t v0) {
int32_t t_1;
uint8_t t_2 = (v0 >= 48);
if (t_2) {
t_2 = (v0 <= 57);
}
uint8_t t_3 = t_2;
switch (t_3) {
case INT64_C(1):
{
int32_t t_4; if (__builtin_expect(__builtin_sub_overflow(v0, 48, &t_4), 0)) tn_panic(217, 44778389559, 0, 0);
t_1 = t_4;
break;
}
default: {
int32_t t_5;
uint8_t t_6 = (v0 >= 97);
if (t_6) {
t_6 = (v0 <= 102);
}
uint8_t t_7 = t_6;
switch (t_7) {
case INT64_C(1):
{
int32_t t_8; if (__builtin_expect(__builtin_sub_overflow(v0, 97, &t_8), 0)) tn_panic(217, 44778389559, 0, 0);
t_5 = (t_8 + 10);
break;
}
default: {
int32_t t_9;
uint8_t t_10 = (v0 >= 65);
if (t_10) {
t_10 = (v0 <= 70);
}
uint8_t t_11 = t_10;
switch (t_11) {
case INT64_C(1):
{
int32_t t_12; if (__builtin_expect(__builtin_sub_overflow(v0, 65, &t_12), 0)) tn_panic(217, 44778389559, 0, 0);
t_9 = (t_12 + 10);
break;
}
default: {
t_9 = (-1);
break;
}
}
t_5 = t_9;
break;
}
}
t_1 = t_5;
break;
}
}
return t_1;
}
static inline int32_t f__four_plugin_text(tn_str * v0, int32_t v1) {
int32_t v2;
int32_t v3;
int32_t v4;
int32_t t_1; if (__builtin_expect(__builtin_add_overflow(v1, 4, &t_1), 0)) tn_panic(217, 44778389564, 0, 0);
int32_t t_2 = v0->len;
if ((t_1 > t_2)) {
return (-1);
}
v2 = 0;
int32_t t_3; if (__builtin_expect(__builtin_add_overflow(v1, 4, &t_3), 0)) tn_panic(217, 44778389566, 0, 0);
int32_t t_4 = t_3;
int64_t l_5 = v0->len; void *d_5 = (void *)v0->d;
{
for (v3 = v1; v3 < t_4; v3++) { 
int64_t t_6 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)l_5, 0)) tn_panic(1, 44778389567, t_6, l_5);
int32_t t_7 = (uint8_t)((char *)d_5)[t_6];
int32_t t_8 = f__digit_plugin_text(t_7);
v4 = t_8;
if ((v4 < 0)) {
return (-1);
}
int32_t t_9; if (__builtin_expect(__builtin_mul_overflow(v2, 16, &t_9), 0)) tn_panic(217, 44778389569, 0, 0);
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(t_9, v4, &t_10), 0)) tn_panic(217, 44778389569, 0, 0);
v2 = t_10;
}

}

return v2;
}
static inline uint8_t f__four_fault(S_plugin_text__Text * v0, int32_t v1) {
int32_t v2;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1; if (__builtin_expect(__builtin_add_overflow(v1, 4, &t_1), 0)) tn_panic(217, 44778389575, 0, 0);
tn_str * t_2 = v0->f0;
int32_t t_3 = t_2->len;
if ((t_1 > t_3)) {
v0->f1 = v1;
tn_ks = ks; tn_ksd = 0;
uint8_t t_4 = f__wrong_plugin_text(v0, 8);
return t_4;
}
v2 = v1;
for (;;) { 
tn_str * t_5 = v0->f0;
int64_t t_6 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_5->len, 0)) tn_panic(1, 44778389580, t_6, t_5->len);
int32_t t_7 = (uint8_t)t_5->d[t_6];
int32_t t_8 = f__digit_plugin_text(t_7);
if (!(t_8 >= 0)) break;
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_9), 0)) tn_panic(217, 44778389580, 0, 0);
v2 = t_9;
}


int32_t t_10; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_10), 0)) tn_panic(217, 44778389581, 0, 0);
v0->f1 = t_10;
tn_ks = ks; tn_ksd = 0;
uint8_t t_11 = f__wrong_plugin_text(v0, 9);
return t_11;
}
static inline uint8_t f__words_plugin_text(S_plugin_text__Text * v0, int32_t v1) {
tn_str * v2;
int32_t v3;
int32_t v4;
int32_t v5;
int32_t v6;
int32_t v7;
int32_t v8;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_str * t_1 = v0->f0;
v2 = t_1;
int32_t t_2 = v0->f1;
int32_t t_3; if (__builtin_expect(__builtin_add_overflow(t_2, 1, &t_3), 0)) tn_panic(217, 44778389588, 0, 0);
v3 = t_3;
v4 = v3;
v5 = 0;
tn_side sv0; tn_side_enter(&sv0);
char *m_4 = tn_mark();
int64_t dr_5 = tn_del_in();
for (;;) { tn_release(m_4); tn_del_round(dr_5);
int32_t t_6 = v2->len;
if (!(v4 < t_6)) break;
int64_t t_7 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v2->len, 0)) tn_panic(1, 44778389592, t_7, v2->len);
int32_t t_8 = (uint8_t)v2->d[t_7];
v6 = t_8;
v4 = (v4 + 1);
if ((v6 == 34)) {
tn_arr * t_9 = v0->f2;
int32_t t_10; if (__builtin_expect(__builtin_sub_overflow((v4 - 1), v3, &t_10), 0)) tn_panic(217, 44778389595, 0, 0);
if (__builtin_expect(t_9->len == t_9->cap, 0)) tn_grow_in(t_9, sizeof(S_plugin_text_PlugPart), (ks ? ks : &sv0));
((S_plugin_text_PlugPart *)t_9->p)[t_9->len++] = ((S_plugin_text_PlugPart){ .f0 = v1, .f1 = v3, .f2 = t_10, .f3 = v5 });
v0->f1 = v4;
uint8_t t_11 = 1;
tn_side_exit(&sv0);
uint8_t t_12 = t_11;
tn_del_out(dr_5);
return t_12;
}
if ((v6 != 92)) {
continue;
}
v5 = 1;
int32_t t_13 = v2->len;
if ((v4 >= t_13)) {
break;
}
int64_t t_14 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v2->len, 0)) tn_panic(1, 44778389602, t_14, v2->len);
int32_t t_15 = (uint8_t)v2->d[t_14];
v7 = t_15;
v4 = (v4 + 1);
if ((v7 == 117)) {
int32_t t_16 = f__four_plugin_text(v2, v4);
v8 = t_16;
if ((v8 < 0)) {
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
uint8_t t_17 = f__four_fault(v0, v4);
uint8_t t_18 = t_17;
tn_side_exit(&sv0);
uint8_t t_19 = t_18;
tn_del_out(dr_5);
return t_19;
}
int32_t t_20; if (__builtin_expect(__builtin_add_overflow(v4, 4, &t_20), 0)) tn_panic(217, 44778389607, 0, 0);
v4 = t_20;
uint8_t t_21 = (v8 >= 55296);
if (t_21) {
t_21 = (v8 < 56320);
}
uint8_t t_22 = t_21;
if (t_22) {
int32_t t_23; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_23), 0)) tn_panic(217, 44778389608, 0, 0);
int32_t t_24 = v2->len;
t_22 = (t_23 < t_24);
}
uint8_t t_25 = t_22;
if (t_25) {
int64_t t_26 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)v2->len, 0)) tn_panic(1, 44778389608, t_26, v2->len);
int32_t t_27 = (uint8_t)v2->d[t_26];
t_25 = (t_27 == 92);
}
uint8_t t_28 = t_25;
if (t_28) {
int32_t t_29; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_29), 0)) tn_panic(217, 44778389608, 0, 0);
int64_t t_30 = (int64_t)t_29;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)v2->len, 0)) tn_panic(1, 44778389608, t_30, v2->len);
int32_t t_31 = (uint8_t)v2->d[t_30];
t_28 = (t_31 == 117);
}
if (t_28) {
int32_t t_32; if (__builtin_expect(__builtin_add_overflow(v4, 2, &t_32), 0)) tn_panic(217, 44778389609, 0, 0);
int32_t t_33 = f__four_plugin_text(v2, t_32);
if ((t_33 < 0)) {
int32_t t_34; if (__builtin_expect(__builtin_add_overflow(v4, 2, &t_34), 0)) tn_panic(217, 44778389609, 0, 0);
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
uint8_t t_35 = f__four_fault(v0, t_34);
uint8_t t_36 = t_35;
tn_side_exit(&sv0);
uint8_t t_37 = t_36;
tn_del_out(dr_5);
return t_37;
}
int32_t t_38; if (__builtin_expect(__builtin_add_overflow(v4, 6, &t_38), 0)) tn_panic(217, 44778389610, 0, 0);
v4 = t_38;
}
} else {
uint8_t t_39 = (v7 == 34);
if (!t_39) {
t_39 = (v7 == 92);
}
uint8_t t_40 = t_39;
if (!t_40) {
t_40 = (v7 == 47);
}
uint8_t t_41 = t_40;
if (!t_41) {
t_41 = (v7 == 98);
}
uint8_t t_42 = t_41;
if (!t_42) {
t_42 = (v7 == 102);
}
uint8_t t_43 = t_42;
if (!t_43) {
t_43 = (v7 == 110);
}
uint8_t t_44 = t_43;
if (!t_44) {
t_44 = (v7 == 114);
}
uint8_t t_45 = t_44;
if (!t_45) {
t_45 = (v7 == 116);
}
if ((!t_45)) {
v0->f1 = v4;
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
uint8_t t_46 = f__wrong_plugin_text(v0, 7);
uint8_t t_47 = t_46;
tn_side_exit(&sv0);
uint8_t t_48 = t_47;
tn_del_out(dr_5);
return t_48;
}
}
}
tn_release(m_4); tn_del_round(dr_5);
tn_side_exit(&sv0); tn_del_out(dr_5);
v0->f1 = v4;
tn_ks = ks; tn_ksd = 0;
uint8_t t_49 = f__wrong_plugin_text(v0, 6);
return t_49;
}
static inline uint8_t f__is_plugin_text(S_plugin_text__Text * v0, tn_str * v1) {
int32_t v2;
tn_str * t_1 = v0->f0;
int32_t t_2 = t_1->len;
int32_t t_3 = v0->f1;
int32_t t_4; if (__builtin_expect(__builtin_sub_overflow(t_2, t_3, &t_4), 0)) tn_panic(217, 44778389622, 0, 0);
int32_t t_5 = v1->len;
if ((t_4 < t_5)) {
return 0;
}
int32_t t_6 = v1->len;
int32_t t_7 = t_6;
int64_t l_8 = v1->len; void *d_8 = (void *)v1->d;
{
for (v2 = 0; v2 < t_7; v2++) { 
tn_str * t_9 = v0->f0;
int32_t t_10 = v0->f1;
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(t_10, v2, &t_11), 0)) tn_panic(217, 44778389623, 0, 0);
int64_t t_12 = (int64_t)t_11;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)t_9->len, 0)) tn_panic(1, 44778389623, t_12, t_9->len);
int32_t t_13 = (uint8_t)t_9->d[t_12];
int64_t t_14 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)l_8, 0)) tn_panic(1, 44778389623, t_14, l_8);
int32_t t_15 = (uint8_t)((char *)d_8)[t_14];
if ((t_13 != t_15)) {
return 0;
}
}

}

return 1;
}
static inline uint8_t f__several_plugin_text(S_plugin_text__Text * v0, int32_t v1, int32_t v2) {
tn_str * v3;
int32_t v4;
int32_t v5;
int32_t v6;
int32_t v7;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_str * t_1 = v0->f0;
v3 = t_1;
tn_arr * t_2 = v0->f2;
int32_t t_3 = t_2->len;
v4 = t_3;
tn_arr * t_4 = v0->f2;
int32_t t_5 = v0->f1;
if (__builtin_expect(t_4->len == t_4->cap, 0)) tn_grow_in(t_4, sizeof(S_plugin_text_PlugPart), ks);
((S_plugin_text_PlugPart *)t_4->p)[t_4->len++] = ((S_plugin_text_PlugPart){ .f0 = v1, .f1 = t_5, .f2 = 0, .f3 = 0 });
int32_t t_6;
uint8_t t_7 = (v1 == 5);
switch (t_7) {
case INT64_C(1):
{
t_6 = 125;
break;
}
default: {
t_6 = 93;
break;
}
}
v5 = t_6;
int32_t t_8 = v0->f1;
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(t_8, 1, &t_9), 0)) tn_panic(217, 44778389632, 0, 0);
v0->f1 = t_9;
f__blank_plugin_text(v0);
int32_t t_10 = v0->f1;
int32_t t_11 = v3->len;
uint8_t t_12 = (t_10 < t_11);
if (t_12) {
int32_t t_13 = v0->f1;
int64_t t_14 = (int64_t)t_13;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v3->len, 0)) tn_panic(1, 44778389634, t_14, v3->len);
int32_t t_15 = (uint8_t)v3->d[t_14];
t_12 = (t_15 == v5);
}
if (t_12) {
int32_t t_16 = v0->f1;
int32_t t_17; if (__builtin_expect(__builtin_add_overflow(t_16, 1, &t_17), 0)) tn_panic(217, 44778389635, 0, 0);
v0->f1 = t_17;
tn_arr * t_18 = v0->f2;
int64_t t_19 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)t_18->len, 0)) tn_panic(1, 44778389636, t_19, t_18->len);
int32_t t_20; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_20), 0)) tn_panic(217, 44778389636, 0, 0);
((S_plugin_text_PlugPart *)t_18->p)[t_19].f1 = t_20;
return 1;
}
v6 = 0;
tn_side sv0; tn_side_enter(&sv0);
char *m_21 = tn_mark();
int64_t dr_22 = tn_del_in();
for (;;) { tn_release(m_21); tn_del_round(dr_22);
if (!1) break;
if ((v1 == 5)) {
f__blank_plugin_text(v0);
int32_t t_23 = v0->f1;
int32_t t_24 = v3->len;
uint8_t t_25 = (t_23 >= t_24);
if (!t_25) {
int32_t t_26 = v0->f1;
int64_t t_27 = (int64_t)t_26;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)v3->len, 0)) tn_panic(1, 44778389643, t_27, v3->len);
int32_t t_28 = (uint8_t)v3->d[t_27];
t_25 = (t_28 != 34);
}
if (t_25) {
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
uint8_t t_29 = f__wrong_plugin_text(v0, 2);
uint8_t t_30 = t_29;
tn_side_exit(&sv0);
uint8_t t_31 = t_30;
tn_del_out(dr_22);
return t_31;
}
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
uint8_t t_32 = f__words_plugin_text(v0, 6);
if ((!t_32)) {
uint8_t t_33 = 0;
tn_side_exit(&sv0);
uint8_t t_34 = t_33;
tn_del_out(dr_22);
return t_34;
}
f__blank_plugin_text(v0);
int32_t t_35 = v0->f1;
int32_t t_36 = v3->len;
uint8_t t_37 = (t_35 >= t_36);
if (!t_37) {
int32_t t_38 = v0->f1;
int64_t t_39 = (int64_t)t_38;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)v3->len, 0)) tn_panic(1, 44778389646, t_39, v3->len);
int32_t t_40 = (uint8_t)v3->d[t_39];
t_37 = (t_40 != 58);
}
if (t_37) {
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
uint8_t t_41 = f__wrong_plugin_text(v0, 3);
uint8_t t_42 = t_41;
tn_side_exit(&sv0);
uint8_t t_43 = t_42;
tn_del_out(dr_22);
return t_43;
}
int32_t t_44 = v0->f1;
int32_t t_45; if (__builtin_expect(__builtin_add_overflow(t_44, 1, &t_45), 0)) tn_panic(217, 44778389647, 0, 0);
v0->f1 = t_45;
}
int32_t t_46; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_46), 0)) tn_panic(217, 44778389649, 0, 0);
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
uint8_t t_47 = f__value_plugin_text(v0, t_46);
if ((!t_47)) {
uint8_t t_48 = 0;
tn_side_exit(&sv0);
uint8_t t_49 = t_48;
tn_del_out(dr_22);
return t_49;
}
int32_t t_50; if (__builtin_expect(__builtin_add_overflow(v6, 1, &t_50), 0)) tn_panic(217, 44778389650, 0, 0);
v6 = t_50;
f__blank_plugin_text(v0);
int32_t t_51;
int32_t t_52 = v0->f1;
int32_t t_53 = v3->len;
uint8_t t_54 = (t_52 < t_53);
switch (t_54) {
case INT64_C(1):
{
int32_t t_55 = v0->f1;
int64_t t_56 = (int64_t)t_55;
if (__builtin_expect((uint64_t)t_56 >= (uint64_t)v3->len, 0)) tn_panic(1, 44778389652, t_56, v3->len);
int32_t t_57 = (uint8_t)v3->d[t_56];
t_51 = t_57;
break;
}
default: {
t_51 = 0;
break;
}
}
v7 = t_51;
if ((v7 == 44)) {
int32_t t_58 = v0->f1;
int32_t t_59; if (__builtin_expect(__builtin_add_overflow(t_58, 1, &t_59), 0)) tn_panic(217, 44778389654, 0, 0);
v0->f1 = t_59;
continue;
}
if ((v7 != v5)) {
int32_t t_60;
uint8_t t_61 = (v1 == 5);
switch (t_61) {
case INT64_C(1):
{
t_60 = 4;
break;
}
default: {
t_60 = 5;
break;
}
}
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
uint8_t t_62 = f__wrong_plugin_text(v0, t_60);
uint8_t t_63 = t_62;
tn_side_exit(&sv0);
uint8_t t_64 = t_63;
tn_del_out(dr_22);
return t_64;
}
int32_t t_65 = v0->f1;
int32_t t_66; if (__builtin_expect(__builtin_add_overflow(t_65, 1, &t_66), 0)) tn_panic(217, 44778389658, 0, 0);
v0->f1 = t_66;
tn_arr * t_67 = v0->f2;
int64_t t_68 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_68 >= (uint64_t)t_67->len, 0)) tn_panic(1, 44778389659, t_68, t_67->len);
((S_plugin_text_PlugPart *)t_67->p)[t_68].f3 = v6;
tn_arr * t_69 = v0->f2;
int64_t t_70 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_70 >= (uint64_t)t_69->len, 0)) tn_panic(1, 44778389660, t_70, t_69->len);
tn_arr * t_71 = v0->f2;
int32_t t_72 = t_71->len;
((S_plugin_text_PlugPart *)t_69->p)[t_70].f1 = t_72;
uint8_t t_73 = 1;
tn_side_exit(&sv0);
uint8_t t_74 = t_73;
tn_del_out(dr_22);
return t_74;
}
tn_release(m_21); tn_del_round(dr_22);
tn_side_exit(&sv0); tn_del_out(dr_22);
return 0;
}
static inline uint8_t f__value_plugin_text(S_plugin_text__Text * v0, int32_t v1) {
tn_str * v2;
int32_t v3;
int32_t v4;
int32_t v5;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
if ((v1 > 64)) {
tn_ks = ks; tn_ksd = 0;
uint8_t t_1 = f__wrong_plugin_text(v0, 1);
return t_1;
}
f__blank_plugin_text(v0);
tn_str * t_2 = v0->f0;
v2 = t_2;
int32_t t_3 = v0->f1;
v3 = t_3;
int32_t t_4 = v2->len;
if ((v3 >= t_4)) {
tn_ks = ks; tn_ksd = 0;
uint8_t t_5 = f__wrong_plugin_text(v0, 0);
return t_5;
}
int64_t t_6 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v2->len, 0)) tn_panic(1, 44778389672, t_6, v2->len);
int32_t t_7 = (uint8_t)v2->d[t_6];
v4 = t_7;
if ((v4 == 123)) {
tn_ks = ks; tn_ksd = 0;
uint8_t t_8 = f__several_plugin_text(v0, 5, v1);
return t_8;
}
if ((v4 == 91)) {
tn_ks = ks; tn_ksd = 0;
uint8_t t_9 = f__several_plugin_text(v0, 4, v1);
return t_9;
}
if ((v4 == 34)) {
tn_ks = ks; tn_ksd = 0;
uint8_t t_10 = f__words_plugin_text(v0, 3);
return t_10;
}
uint8_t t_11 = (v4 == 45);
if (!t_11) {
uint8_t t_12 = (v4 >= 48);
if (t_12) {
t_12 = (v4 <= 57);
}
t_11 = t_12;
}
if (t_11) {
v5 = (v3 + 1);
for (;;) { 
int32_t t_13 = v2->len;
uint8_t t_14 = (v5 < t_13);
if (t_14) {
int64_t t_15 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v2->len, 0)) tn_panic(1, 44778389678, t_15, v2->len);
int32_t t_16 = (uint8_t)v2->d[t_15];
uint8_t t_17 = (t_16 >= 48);
if (t_17) {
int64_t t_18 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v2->len, 0)) tn_panic(1, 44778389678, t_18, v2->len);
int32_t t_19 = (uint8_t)v2->d[t_18];
t_17 = (t_19 <= 57);
}
uint8_t t_20 = t_17;
if (!t_20) {
int64_t t_21 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)v2->len, 0)) tn_panic(1, 44778389678, t_21, v2->len);
int32_t t_22 = (uint8_t)v2->d[t_21];
t_20 = (t_22 == 46);
}
uint8_t t_23 = t_20;
if (!t_23) {
int64_t t_24 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)v2->len, 0)) tn_panic(1, 44778389678, t_24, v2->len);
int32_t t_25 = (uint8_t)v2->d[t_24];
t_23 = (t_25 == 101);
}
uint8_t t_26 = t_23;
if (!t_26) {
int64_t t_27 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)v2->len, 0)) tn_panic(1, 44778389678, t_27, v2->len);
int32_t t_28 = (uint8_t)v2->d[t_27];
t_26 = (t_28 == 69);
}
uint8_t t_29 = t_26;
if (!t_29) {
int64_t t_30 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)v2->len, 0)) tn_panic(1, 44778389678, t_30, v2->len);
int32_t t_31 = (uint8_t)v2->d[t_30];
t_29 = (t_31 == 43);
}
uint8_t t_32 = t_29;
if (!t_32) {
int64_t t_33 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)v2->len, 0)) tn_panic(1, 44778389678, t_33, v2->len);
int32_t t_34 = (uint8_t)v2->d[t_33];
t_32 = (t_34 == 45);
}
t_14 = t_32;
}
if (!t_14) break;
v5 = (v5 + 1);
}


tn_arr * t_35 = v0->f2;
int32_t t_36; if (__builtin_expect(__builtin_sub_overflow(v5, v3, &t_36), 0)) tn_panic(217, 44778389679, 0, 0);
if (__builtin_expect(t_35->len == t_35->cap, 0)) tn_grow_in(t_35, sizeof(S_plugin_text_PlugPart), ks);
((S_plugin_text_PlugPart *)t_35->p)[t_35->len++] = ((S_plugin_text_PlugPart){ .f0 = 2, .f1 = v3, .f2 = t_36, .f3 = 0 });
v0->f1 = v5;
return 1;
}
static const struct { int32_t len; char d[5]; } s_37 = { 4, { 116,114,117,101,0 } };
uint8_t t_38 = f__is_plugin_text(v0, ((tn_str *)&s_37));
if (t_38) {
tn_arr * t_39 = v0->f2;
if (__builtin_expect(t_39->len == t_39->cap, 0)) tn_grow_in(t_39, sizeof(S_plugin_text_PlugPart), ks);
((S_plugin_text_PlugPart *)t_39->p)[t_39->len++] = ((S_plugin_text_PlugPart){ .f0 = 1, .f1 = v3, .f2 = 1, .f3 = 0 });
int32_t t_40 = v0->f1;
int32_t t_41; if (__builtin_expect(__builtin_add_overflow(t_40, 4, &t_41), 0)) tn_panic(217, 44778389685, 0, 0);
v0->f1 = t_41;
return 1;
}
static const struct { int32_t len; char d[6]; } s_42 = { 5, { 102,97,108,115,101,0 } };
uint8_t t_43 = f__is_plugin_text(v0, ((tn_str *)&s_42));
if (t_43) {
tn_arr * t_44 = v0->f2;
if (__builtin_expect(t_44->len == t_44->cap, 0)) tn_grow_in(t_44, sizeof(S_plugin_text_PlugPart), ks);
((S_plugin_text_PlugPart *)t_44->p)[t_44->len++] = ((S_plugin_text_PlugPart){ .f0 = 1, .f1 = v3, .f2 = 0, .f3 = 0 });
int32_t t_45 = v0->f1;
int32_t t_46; if (__builtin_expect(__builtin_add_overflow(t_45, 5, &t_46), 0)) tn_panic(217, 44778389690, 0, 0);
v0->f1 = t_46;
return 1;
}
static const struct { int32_t len; char d[5]; } s_47 = { 4, { 110,117,108,108,0 } };
uint8_t t_48 = f__is_plugin_text(v0, ((tn_str *)&s_47));
if (t_48) {
tn_arr * t_49 = v0->f2;
if (__builtin_expect(t_49->len == t_49->cap, 0)) tn_grow_in(t_49, sizeof(S_plugin_text_PlugPart), ks);
((S_plugin_text_PlugPart *)t_49->p)[t_49->len++] = ((S_plugin_text_PlugPart){ .f0 = 0, .f1 = v3, .f2 = 0, .f3 = 0 });
int32_t t_50 = v0->f1;
int32_t t_51; if (__builtin_expect(__builtin_add_overflow(t_50, 4, &t_51), 0)) tn_panic(217, 44778389695, 0, 0);
v0->f1 = t_51;
return 1;
}
tn_ks = ks; tn_ksd = 0;
uint8_t t_52 = f__wrong_plugin_text(v0, 10);
return t_52;
}
static tn_arr * f_read_plugin_text(tn_str * v0) {
S_plugin_text__Text * v1;
tn_arr * t_1 = tn_arr_new(0, sizeof(S_plugin_text_PlugPart), 44778389703);
S_plugin_text__Text * t_2 = tn_alloc(sizeof(S_plugin_text__Text));
t_2->f0 = v0;
t_2->f1 = 0;
t_2->f2 = t_1;
t_2->f3 = 0;
v1 = t_2;
uint8_t t_3 = f__value_plugin_text(v1, 0);
if (t_3) {
f__blank_plugin_text(v1);
int32_t t_4 = v1->f1;
int32_t t_5 = v0->len;
if ((t_4 != t_5)) {
uint8_t t_6 = f__wrong_plugin_text(v1, 11);
}
}
tn_arr * t_7 = v1->f2;
return t_7;
}
static inline void f__sign_plugin_text(tn_arr * v0, int32_t v1) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
if ((v1 < 128)) {
if (__builtin_expect((uint8_t)v1 != v1, 0)) tn_panic(17, 44778389715, v1, 1);
tn_del_alive(v0, 0, 44778389715);
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 1, ks);
((tn_u8 *)v0->p)[v0->len++] = v1;
} else {
if ((v1 < 2048)) {
tn_del_alive(v0, 0, 44778389717);
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 1, ks);
((tn_u8 *)v0->p)[v0->len++] = (192 | (v1 >> (6 & 31)));
tn_del_alive(v0, 0, 44778389718);
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 1, ks);
((tn_u8 *)v0->p)[v0->len++] = (128 | (v1 & 63));
} else {
if ((v1 < 65536)) {
tn_del_alive(v0, 0, 44778389720);
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 1, ks);
((tn_u8 *)v0->p)[v0->len++] = (224 | (v1 >> (12 & 31)));
tn_del_alive(v0, 0, 44778389721);
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 1, ks);
((tn_u8 *)v0->p)[v0->len++] = (128 | ((v1 >> (6 & 31)) & 63));
tn_del_alive(v0, 0, 44778389722);
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 1, ks);
((tn_u8 *)v0->p)[v0->len++] = (128 | (v1 & 63));
} else {
tn_del_alive(v0, 0, 44778389724);
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 1, ks);
((tn_u8 *)v0->p)[v0->len++] = (240 | ((v1 >> (18 & 31)) & 15));
tn_del_alive(v0, 0, 44778389725);
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 1, ks);
((tn_u8 *)v0->p)[v0->len++] = (128 | ((v1 >> (12 & 31)) & 63));
tn_del_alive(v0, 0, 44778389726);
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 1, ks);
((tn_u8 *)v0->p)[v0->len++] = (128 | ((v1 >> (6 & 31)) & 63));
tn_del_alive(v0, 0, 44778389727);
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 1, ks);
((tn_u8 *)v0->p)[v0->len++] = (128 | (v1 & 63));
}
}
}
}
static tn_str * f_plain_plugin_text(tn_str * v0) {
tn_arr * v1;
int32_t v2;
int32_t v3;
int32_t v4;
int32_t v5;
tn_arr * t_1 = tn_del_arr_new(0, 0, 1, 3719, 44778389733);
v1 = t_1;
v2 = 0;
tn_side sv0; tn_side_enter(&sv0);
char *m_2 = tn_mark();
int64_t dr_3 = tn_del_in();
for (;;) { tn_release(m_2); tn_del_round(dr_3);
int32_t t_4 = v0->len;
if (!(v2 < t_4)) break;
int64_t t_5 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v0->len, 0)) tn_panic(1, 44778389736, t_5, v0->len);
int32_t t_6 = (uint8_t)v0->d[t_5];
v3 = t_6;
v2 = (v2 + 1);
if ((v3 != 92)) {
tn_del_alive(v1, 0, 44778389739);
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 1, &sv0);
((tn_u8 *)v1->p)[v1->len++] = v3;
continue;
}
int64_t t_7 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v0->len, 0)) tn_panic(1, 44778389742, t_7, v0->len);
int32_t t_8 = (uint8_t)v0->d[t_7];
v4 = t_8;
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_9), 0)) tn_panic(217, 44778389743, 0, 0);
v2 = t_9;
if ((v4 == 117)) {
int32_t t_10 = f__four_plugin_text(v0, v2);
v5 = t_10;
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(v2, 4, &t_11), 0)) tn_panic(217, 44778389746, 0, 0);
v2 = t_11;
uint8_t t_12 = (v5 >= 55296);
if (t_12) {
t_12 = (v5 < 56320);
}
uint8_t t_13 = t_12;
if (t_13) {
int32_t t_14; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_14), 0)) tn_panic(217, 44778389747, 0, 0);
int32_t t_15 = v0->len;
t_13 = (t_14 < t_15);
}
uint8_t t_16 = t_13;
if (t_16) {
int64_t t_17 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)v0->len, 0)) tn_panic(1, 44778389747, t_17, v0->len);
int32_t t_18 = (uint8_t)v0->d[t_17];
t_16 = (t_18 == 92);
}
uint8_t t_19 = t_16;
if (t_19) {
int32_t t_20; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_20), 0)) tn_panic(217, 44778389747, 0, 0);
int64_t t_21 = (int64_t)t_20;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)v0->len, 0)) tn_panic(1, 44778389747, t_21, v0->len);
int32_t t_22 = (uint8_t)v0->d[t_21];
t_19 = (t_22 == 117);
}
if (t_19) {
int32_t t_23; if (__builtin_expect(__builtin_add_overflow(v2, 2, &t_23), 0)) tn_panic(217, 44778389748, 0, 0);
int32_t t_24 = f__four_plugin_text(v0, t_23);
int32_t t_25; if (__builtin_expect(__builtin_sub_overflow(t_24, 56320, &t_25), 0)) tn_panic(217, 44778389748, 0, 0);
int32_t t_26; if (__builtin_expect(__builtin_add_overflow((65536 + ((int32_t)((uint32_t)(v5 - 55296) << (10 & 31)))), t_25, &t_26), 0)) tn_panic(217, 44778389748, 0, 0);
v5 = t_26;
int32_t t_27; if (__builtin_expect(__builtin_add_overflow(v2, 6, &t_27), 0)) tn_panic(217, 44778389749, 0, 0);
v2 = t_27;
}
tn_ks = &sv0; tn_ksd = 0;
f__sign_plugin_text(v1, v5);
} else {
int32_t t_28;
uint8_t t_29 = (v4 == 98);
switch (t_29) {
case INT64_C(1):
{
t_28 = 8;
break;
}
default: {
int32_t t_30;
uint8_t t_31 = (v4 == 102);
switch (t_31) {
case INT64_C(1):
{
t_30 = 12;
break;
}
default: {
int32_t t_32;
uint8_t t_33 = (v4 == 110);
switch (t_33) {
case INT64_C(1):
{
t_32 = 10;
break;
}
default: {
int32_t t_34;
uint8_t t_35 = (v4 == 114);
switch (t_35) {
case INT64_C(1):
{
t_34 = 13;
break;
}
default: {
int32_t t_36;
uint8_t t_37 = (v4 == 116);
switch (t_37) {
case INT64_C(1):
{
t_36 = 9;
break;
}
default: {
t_36 = v4;
break;
}
}
t_34 = t_36;
break;
}
}
t_32 = t_34;
break;
}
}
t_30 = t_32;
break;
}
}
t_28 = t_30;
break;
}
}
if (__builtin_expect((uint8_t)t_28 != t_28, 0)) tn_panic(17, 44778389753, t_28, 1);
tn_del_alive(v1, 0, 44778389753);
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 1, &sv0);
((tn_u8 *)v1->p)[v1->len++] = t_28;
}
}
tn_release(m_2); tn_del_round(dr_3);
tn_side_exit(&sv0); tn_del_out(dr_3);
tn_str * t_38 = tn_str_bytes(v1);
return t_38;
}
static inline int64_t f_draw_random(S_random_Pcg * v0) {
uint64_t v1;
uint64_t v2;
uint64_t v3;
uint64_t t_1 = v0->f0;
v1 = t_1;
uint64_t t_2 = v0->f1;
v0->f0 = ((v1 * UINT64_C(6364136223846793005)) + t_2);
v2 = ((((v1 >> (18 & 63)) ^ v1) >> (27 & 63)) & UINT64_C(4294967295));
v3 = (v1 >> (59 & 63));
return ((int64_t)(((v2 >> (v3 & 63)) | ((uint64_t)((uint64_t)v2 << ((UINT64_C(32) - v3) & 63)))) & UINT64_C(4294967295)));
}
static inline double f_sin2(double v0) { return x_fdg_math_sin2(v0); }
static inline double f_cos2(double v0) { return x_fdg_math_cos2(v0); }
static inline float f_sin2f(float v0) { return x_fdg_math_sin2f(v0); }
static inline float f_cos2f(float v0) { return x_fdg_math_cos2f(v0); }
static inline void f_put_core(tn_arr * v0, int64_t v1, uint64_t v2, int32_t v3, int32_t v4) { x_fdg_encoding_put(v0->p, v1, v2, v3, v4); }
static inline uint64_t f_bget(tn_arr * v0, int64_t v1, int32_t v2, int32_t v3) { return x_fdg_encoding_bget(v0->p, v1, v2, v3); }
static inline S_places__Split f__split_places(double v0, int32_t v1) {
double v2;
uint64_t v3;
double v4;
int32_t v5;
double v6;
int32_t v7;
double v8;
double v9;
double v10;
tn_u128 v11;
tn_u128 v12;
tn_u128 v13;
if ((v0 != v0)) {
return ((S_places__Split){ .f0 = ((uint64_t)UINT64_C(0)), .f1 = 0, .f2 = 0 });
}
double t_1 = fabs(v0);
double t_2 = tn_min_f64(t_1, (1.8e19));
v2 = t_2;
double t_3 = floor(v2);
uint64_t t_4 = tn_f2u(t_3);
v3 = t_4;
double t_5 = floor(v2);
v4 = (v2 - t_5);
S_0globals * t_6 = ((S_0globals *) tn_globals(sizeof(S_0globals)));
tn_arr * t_7 = t_6->f210;
int64_t t_8 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_7->len, 0)) tn_panic(1, 12700352528, t_8, t_7->len);
int32_t t_9 = ((int32_t *)t_7->p)[t_8];
v5 = t_9;
v6 = (v4 * ((double)v5));
double t_10 = floor(v6);
int32_t t_11 = tn_f2i32(t_10);
v7 = t_11;
v8 = (v6 - ((double)v7));
double t_12 = (v8 - (0.5));
double t_13 = fabs(t_12);
if ((t_13 < (1e-6))) {
double t_14 = floor((v4 * (1125899906842624.0)));
v9 = t_14;
v10 = (((v4 * (1125899906842624.0)) - v9) * (1125899906842624.0));
uint64_t t_15 = tn_f2u(v9);
uint64_t t_16 = tn_f2u(v10);
tn_u128 t_17 = (((tn_u128)((tn_u128)((tn_u128)((tn_u128)t_15)) << (50 & 127))) + ((tn_u128)((tn_u128)t_16))) * ((tn_u128)((tn_i128)v5));
v11 = t_17;
uint64_t t_18 = ((uint64_t)(v11 >> (100 & 127)));
if (__builtin_expect(t_18 > INT32_MAX, 0)) tn_panic(117, 12700352537, t_18, 4);
v7 = ((int32_t)t_18);
v12 = (v11 - ((tn_u128)((tn_u128)((tn_u128)((tn_i128)v7)) << (100 & 127))));
v13 = ((tn_u128)((tn_u128)((tn_u128)((tn_u128)((tn_u128)UINT64_C(0) << 64 | UINT64_C(1)))) << (99 & 127)));
uint8_t t_19 = (v12 > v13);
if (!t_19) {
uint8_t t_20 = (v12 == v13);
if (t_20) {
int32_t t_21;
uint8_t t_22 = (v1 > 0);
switch (t_22) {
case INT64_C(1):
{
t_21 = (v7 % 2);
break;
}
default: {
uint64_t t_23 = UINT64_C(2);
if (__builtin_expect(t_23 == 0, 0)) tn_panic(2, 12700352540, 0, 0);
uint64_t t_24 = (v3 % t_23);
if (__builtin_expect(t_24 > INT32_MAX, 0)) tn_panic(117, 12700352540, t_24, 4);
t_21 = ((int32_t)t_24);
break;
}
}
t_20 = (t_21 == 1);
}
t_19 = t_20;
}
if (t_19) {
int32_t t_25; if (__builtin_expect(__builtin_add_overflow(v7, 1, &t_25), 0)) tn_panic(217, 12700352540, 0, 0);
v7 = t_25;
}
} else {
if ((v8 > (0.5))) {
int32_t t_26; if (__builtin_expect(__builtin_add_overflow(v7, 1, &t_26), 0)) tn_panic(217, 12700352541, 0, 0);
v7 = t_26;
}
}
if ((v7 == v5)) {
v7 = 0;
v3 = (v3 + ((uint64_t)UINT64_C(1)));
}
return ((S_places__Split){ .f0 = v3, .f1 = v7, .f2 = ((uint8_t)tn_lt_f64(v0, (0.0))) });
}
static inline tn_str * f__tail_places(int32_t v0, int32_t v1) {
tn_str * v2;
tn_str * t_1 = tn_str_int(v0);
v2 = t_1;
static const struct { int32_t len; char d[2]; } s_2 = { 1, { 46,0 } };
static const struct { int32_t len; char d[7]; } s_3 = { 6, { 48,48,48,48,48,48,0 } };
int32_t t_4 = v2->len;
int32_t t_5; if (__builtin_expect(__builtin_sub_overflow(v1, t_4, &t_5), 0)) tn_panic(217, 12700352551, 0, 0);
tn_str * t_6 = tn_slice(((tn_str *)&s_3), 0, (int64_t)t_5, 12700352551);
tn_str * t_7 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_2), t_6, v2 }, 3);
return t_7;
}
static tn_str * f_fixed_places(double v0, int32_t v1) {
S_places__Split v2;
S_places__Split t_1 = f__split_places(v0, v1);
v2 = t_1;
tn_str * t_2;
uint8_t t_3 = v2.f2;
uint8_t t_4 = t_3;
switch (t_4) {
case INT64_C(1):
{
static const struct { int32_t len; char d[2]; } s_5 = { 1, { 45,0 } };
t_2 = ((tn_str *)&s_5);
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_6 = { 0, { 0 } };
t_2 = ((tn_str *)&s_6);
break;
}
}
uint64_t t_7 = v2.f0;
tn_str * t_8 = tn_str_u64(t_7);
tn_str * t_9;
uint8_t t_10 = (v1 > 0);
switch (t_10) {
case INT64_C(1):
{
int32_t t_11 = v2.f1;
tn_str * t_12 = f__tail_places(t_11, v1);
t_9 = t_12;
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_13 = { 0, { 0 } };
t_9 = ((tn_str *)&s_13);
break;
}
}
tn_str * t_14 = tn_concat_n((tn_str *[]){ t_2, t_8, t_9 }, 3);
return t_14;
}
static tn_str * f_right(tn_str * v0, int32_t v1) {
int32_t t_1 = v0->len;
int32_t t_2; if (__builtin_expect(__builtin_sub_overflow(v1, t_1, &t_2), 0)) tn_panic(217, 12700352575, 0, 0);
tn_str * t_3 = f__gap_places(t_2);
tn_str * t_4 = tn_concat(t_3, v0);
return t_4;
}
static tn_str * f_left_places(tn_str * v0, int32_t v1) {
int32_t t_1 = v0->len;
int32_t t_2; if (__builtin_expect(__builtin_sub_overflow(v1, t_1, &t_2), 0)) tn_panic(217, 12700352576, 0, 0);
tn_str * t_3 = f__gap_places(t_2);
tn_str * t_4 = tn_concat(v0, t_3);
return t_4;
}
static tn_str * f__gap_places(int32_t v0) {
tn_str * v1;
int32_t v2;
int own1 = 0;
static const struct { int32_t len; char d[1]; } s_1 = { 0, { 0 } };
v1 = ((tn_str *)&s_1);
own1 = 0;
int32_t t_2 = v0;
{
for (v2 = 0; v2 < t_2; v2++) { 
static const struct { int32_t len; char d[2]; } s_3 = { 1, { 32,0 } };
v1 = tn_append(v1, own1, ((tn_str *)&s_3)); own1 = 1;
}

}

own1 = 0;
return v1;
}
static inline S_random_Pcg * f_stream_chances(tn_arr * v0) {
int64_t t_1 = (int64_t)0;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 12717129733, t_1, v0->len);
int64_t t_2 = ((int64_t *)v0->p)[t_1];
int64_t t_3 = (int64_t)1;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 12717129733, t_3, v0->len);
int64_t t_4 = ((int64_t *)v0->p)[t_3];
S_random_Pcg * t_5 = tn_alloc(sizeof(S_random_Pcg));
t_5->f0 = ((uint64_t)t_2);
t_5->f1 = ((uint64_t)t_4);
return t_5;
}
static inline int64_t f_below_chances(tn_arr * v0, int64_t v1) {
S_random_Pcg * v2;
int64_t v3;
int64_t v4;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
if ((v1 == INT64_C(0))) {
int64_t t_2 = INT64_C(0);
tn_release(mark); tn_del_out(dr_1); return t_2;
}
S_random_Pcg * t_3 = f_stream_chances(v0);
v2 = t_3;
int64_t t_4 = (INT64_C(4294967296) - v1);
if (__builtin_expect(v1 == 0, 0)) tn_panic(2, 12717129739, 0, 0);
if (__builtin_expect(v1 == -1 && t_4 == INT64_MIN, 0)) tn_panic(3, 12717129739, 0, 0);
v3 = (t_4 % v1);
int64_t t_5 = f_draw_random(v2);
v4 = t_5;
for (;;) { 
if (!(v4 < v3)) break;
int64_t t_6 = f_draw_random(v2);
v4 = t_6;
}


int64_t t_7 = (int64_t)0;
uint64_t t_8 = v2->f0;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v0->len, 0)) tn_panic(1, 12717129742, t_7, v0->len);
((int64_t *)v0->p)[t_7] = ((int64_t)t_8);
if (__builtin_expect(v1 == 0, 0)) tn_panic(2, 12717129743, 0, 0);
int64_t t_9 = (v4 % v1);
tn_release(mark); tn_del_out(dr_1); return t_9;
}
static inline int64_t f_pack_hero_input(S_hero_input_HeroStick v0) {
int32_t t_1 = v0.f0;
int32_t t_2 = v0.f1;
int64_t t_3 = ((int64_t)((int64_t)t_2));
int64_t t_4 = INT64_C(0);
int64_t t_5 = t_4 > t_3 ? t_4 : t_3;
int64_t t_6 = INT64_C(1000);
int64_t t_7 = t_6 < t_5 ? t_6 : t_5;
int32_t t_8 = v0.f2;
int64_t t_9 = (((int64_t)(((int64_t)t_1) & INT64_C(65535))) | ((int64_t)((uint64_t)t_7 << (16 & 63)))) | ((int64_t)((uint64_t)((int64_t)(((int64_t)t_8) & INT64_C(65535))) << (26 & 63)));
int64_t t_10;
uint8_t t_11 = v0.f3;
uint8_t t_12 = t_11;
switch (t_12) {
case INT64_C(1):
{
t_10 = INT64_C(4398046511104);
break;
}
default: {
t_10 = INT64_C(0);
break;
}
}
int64_t t_13;
uint8_t t_14 = v0.f4;
uint8_t t_15 = t_14;
switch (t_15) {
case INT64_C(1):
{
t_13 = INT64_C(8796093022208);
break;
}
default: {
t_13 = INT64_C(0);
break;
}
}
return ((t_9 | t_10) | t_13);
}
static inline S_hero_input_HeroStick f_unpack_hero_input(int64_t v0) {
int64_t t_1 = ((v0 >> (16 & 63)) & INT64_C(1023));
int64_t t_2 = INT64_C(1000);
int64_t t_3 = t_2 < t_1 ? t_2 : t_1;
S_hero_input_HeroStick t_4 = (S_hero_input_HeroStick){ .f0 = ((int32_t)(v0 & INT64_C(65535))), .f1 = ((int32_t)t_3), .f2 = ((int32_t)((v0 >> (26 & 63)) & INT64_C(65535))), .f3 = ((v0 & INT64_C(4398046511104)) != INT64_C(0)), .f4 = ((v0 & INT64_C(8796093022208)) != INT64_C(0)) };
return t_4;
}
static inline int32_t f_sector(int64_t v0, int32_t v1) {
int64_t v2;
int64_t v3;
int64_t t_1 = INT64_C(65536);
int64_t t_2 = ((v0 % t_1) + INT64_C(65536));
int64_t t_3 = INT64_C(65536);
v2 = (t_2 % t_3);
uint8_t t_4 = (v1 <= 0);
if (!t_4) {
t_4 = (((int64_t)((int64_t)v1)) >= INT64_C(65536));
}
if (t_4) {
return ((int32_t)v2);
}
v3 = ((int64_t)((int64_t)v1));
int64_t t_5 = (((v2 * v3) * INT64_C(2)) + INT64_C(65536));
int64_t t_6 = (INT64_C(65536) * INT64_C(2));
int64_t t_7 = (t_5 / t_6);
int64_t t_8 = ((t_7 % v3) * INT64_C(65536));
int64_t t_9 = (t_8 / v3);
if (__builtin_expect((int32_t)t_9 != t_9, 0)) tn_panic(17, 12733906973, t_9, 4);
return ((int32_t)t_9);
}
static inline int32_t f_level_hero_input(int64_t v0, int32_t v1, int64_t v2) {
int64_t v3;
int64_t v4;
uint8_t t_1 = (v0 <= v2);
if (!t_1) {
t_1 = (v0 <= INT64_C(0));
}
if (t_1) {
return 0;
}
int64_t t_2 = INT64_C(1000);
int64_t t_3 = t_2 < v0 ? t_2 : v0;
v3 = t_3;
if ((v1 <= 0)) {
return ((int32_t)v3);
}
v4 = ((int64_t)((int64_t)v1));
int64_t t_4 = (((v3 * v4) + INT64_C(1000)) - INT64_C(1));
int64_t t_5 = INT64_C(1000);
int64_t t_6 = ((t_4 / t_5) * INT64_C(1000));
int64_t t_7 = (t_6 / v4);
if (__builtin_expect((int32_t)t_7 != t_7, 0)) tn_panic(17, 12733906982, t_7, 4);
return ((int32_t)t_7);
}
static inline S_hero_input_HeroButton f_button_hero_input(int64_t v0) {
int32_t t_1;
uint8_t t_2 = (v0 < INT64_C(0));
if (!t_2) {
t_2 = ((v0 >> (42 & 63)) != INT64_C(0));
}
uint8_t t_3 = t_2;
switch (t_3) {
case INT64_C(1):
{
t_1 = (-1);
break;
}
default: {
t_1 = ((int32_t)(v0 & INT64_C(255)));
break;
}
}
int32_t t_4;
uint8_t t_5 = ((v0 & INT64_C(1024)) != INT64_C(0));
switch (t_5) {
case INT64_C(1):
{
t_4 = ((int32_t)((v0 >> (16 & 63)) & INT64_C(65535)));
break;
}
default: {
t_4 = (-1);
break;
}
}
return ((S_hero_input_HeroButton){ .f0 = t_1, .f1 = ((int32_t)((v0 >> (8 & 63)) & INT64_C(3))), .f2 = t_4 });
}
static inline int32_t f_way_of(float v0, float v1) {
double v2;
v2 = ((f_atan2(((double)v0), ((double)v1))) / (6.283185307179586));
double t_1;
uint8_t t_2 = ((uint8_t)tn_lt_f64(v2, (0.0)));
switch (t_2) {
case INT64_C(1):
{
t_1 = (v2 + (1.0));
break;
}
default: {
t_1 = v2;
break;
}
}
int64_t t_3 = tn_f2i((f_round((t_1 * (65536.0)))));
return ((int32_t)(t_3 & INT64_C(65535)));
}
static inline S_hero_input_HeroStick f_stick(float v0, float v1, float v2, float v3, uint8_t v4, int32_t v5, int32_t v6, float v7) {
int32_t v8;
uint8_t v9;
float t_1 = sqrtf(((v0 * v0) + (v1 * v1)));
float t_2 = tn_min_f32((1.0f), t_1);
int64_t t_3 = tn_f2i((f_roundf_math((t_2 * (1000.0f)))));
int64_t t_4 = tn_f2i((v7 * (1000.0f)));
int32_t t_5 = f_level_hero_input(t_3, v6, t_4);
v8 = t_5;
float t_6 = sqrtf(((v2 * v2) + (v3 * v3)));
v9 = ((uint8_t)tn_lt_f32(v7, t_6));
int32_t t_7;
uint8_t t_8 = (v8 > 0);
switch (t_8) {
case INT64_C(1):
{
int32_t t_9 = f_way_of(v0, v1);
int32_t t_10 = f_sector(((int64_t)((int64_t)t_9)), v5);
t_7 = t_10;
break;
}
default: {
t_7 = 0;
break;
}
}
int32_t t_11;
uint8_t t_12 = v9;
switch (t_12) {
case INT64_C(1):
{
int32_t t_13 = f_way_of(v2, v3);
t_11 = t_13;
break;
}
default: {
t_11 = 0;
break;
}
}
return ((S_hero_input_HeroStick){ .f0 = t_7, .f1 = v8, .f2 = t_11, .f3 = v9, .f4 = v4 });
}
static inline int32_t f_get_byte_words(tn_arr * v0, int32_t v1) {
int64_t t_1 = (int64_t)v1;
int64_t i_2 = t_1;
if (__builtin_expect((uint64_t)i_2 >= (uint64_t)(v0->len > 3 ? v0->len - 3 : 0), 0)) { static const int64_t L[] = { 12750684168, 12750684168, 12750684168, 12750684168 }; int64_t k = i_2 < 0 || i_2 >= v0->len ? 0 : v0->len - i_2; tn_panic(1, L[k], i_2 + k, v0->len); }
const uint8_t *p_2 = (const uint8_t *)v0->p + i_2;
int32_t t_3 = (int32_t)((uint64_t)p_2[0] << 0 | (uint64_t)p_2[1] << 8 | (uint64_t)p_2[2] << 16 | (uint64_t)p_2[3] << 24);
return t_3;
}
static inline S_vec3 f_shader_new_vec3_float_float_float(float v0, float v1, float v2) {
return ((S_vec3){ .f0 = v0, .f1 = v1, .f2 = v2 });
}
static inline S_real_Fix f_times_real(S_real_Fix v0, int64_t v1) {
int64_t t_1 = v0.f0;
return ((S_real_Fix){ .f0 = (t_1 * v1) });
}
static inline S_real_Fix f_part_real(S_real_Fix v0, int64_t v1) {
int64_t t_1 = v0.f0;
if (__builtin_expect(v1 == 0, 0)) tn_panic(2, 124000403529, 0, 0);
if (__builtin_expect(v1 == -1 && t_1 == INT64_MIN, 0)) tn_panic(3, 124000403529, 0, 0);
return ((S_real_Fix){ .f0 = (t_1 / v1) });
}
static inline S_real_Fix f_whole_real(S_real_Fix v0, int64_t v1) {
return ((S_real_Fix){ .f0 = (v1 * INT64_C(65536)) });
}
static inline S_real_Fix f_from_steps_real(S_real_Fix v0, int64_t v1) {
return ((S_real_Fix){ .f0 = v1 });
}
static inline S_real_Fix f_ratio_real(S_real_Fix v0, int64_t v1, int64_t v2) {
int64_t v3;
int64_t v4;
int64_t t_1;
uint8_t t_2 = (v2 < INT64_C(0));
switch (t_2) {
case INT64_C(1):
{
t_1 = (- v1);
break;
}
default: {
t_1 = v1;
break;
}
}
v3 = (t_1 * INT64_C(65536));
int64_t t_3 = v2 < 0 ? -v2 : v2;
v4 = t_3;
int64_t t_4;
uint8_t t_5 = (v3 >= INT64_C(0));
switch (t_5) {
case INT64_C(1):
{
int64_t t_6 = INT64_C(2);
int64_t t_7 = (v3 + (v4 / t_6));
if (__builtin_expect(v4 == 0, 0)) tn_panic(2, 124000403542, 0, 0);
if (__builtin_expect(v4 == -1 && t_7 == INT64_MIN, 0)) tn_panic(3, 124000403542, 0, 0);
t_4 = (t_7 / v4);
break;
}
default: {
int64_t t_8 = INT64_C(2);
int64_t t_9 = ((- v3) + (v4 / t_8));
if (__builtin_expect(v4 == 0, 0)) tn_panic(2, 124000403542, 0, 0);
if (__builtin_expect(v4 == -1 && t_9 == INT64_MIN, 0)) tn_panic(3, 124000403542, 0, 0);
t_4 = (- (t_9 / v4));
break;
}
}
return ((S_real_Fix){ .f0 = t_4 });
}
static inline double f_float_real(S_real_Fix v0) {
int64_t t_1 = v0.f0;
return (((double)t_1) / (65536.0));
}
static inline S_real_Fix f_sine_real(S_real_Fix v0) {
int64_t t_1 = v0.f0;
int64_t t_2 = f__wave_real(t_1);
return ((S_real_Fix){ .f0 = t_2 });
}
static inline S_real_Fix f_cosine_real(S_real_Fix v0) {
int64_t t_1 = v0.f0;
int64_t t_2 = f__wave_real(((t_1 & INT64_C(65535)) + INT64_C(16384)));
return ((S_real_Fix){ .f0 = t_2 });
}
static inline S_real_Float f_times_real_n(S_real_Float v0, int64_t v1) {
double t_1 = v0.f0;
return ((S_real_Float){ .f0 = (t_1 * ((double)v1)) });
}
static inline S_real_Float f_part_real_n(S_real_Float v0, int64_t v1) {
S_real_Float t_1 = f___real_n_8(v0, ((S_real_Float){ .f0 = ((double)v1) }));
return t_1;
}
static inline S_real_Float f_whole_real_n(S_real_Float v0, int64_t v1) {
return ((S_real_Float){ .f0 = ((double)v1) });
}
static inline S_real_Float f_from_steps_real_n(S_real_Float v0, int64_t v1) {
return ((S_real_Float){ .f0 = (((double)v1) / (65536.0)) });
}
static inline S_real_Float f_ratio_real_n(S_real_Float v0, int64_t v1, int64_t v2) {
return ((S_real_Float){ .f0 = (((double)v1) / ((double)v2)) });
}
static inline double f_float_real_n(S_real_Float v0) {
double t_1 = v0.f0;
return t_1;
}
static inline S_real_Float f_sine_real_n(S_real_Float v0) {
double t_1 = v0.f0;
return ((S_real_Float){ .f0 = (f_sin((t_1 * (6.283185307179586)))) });
}
static inline S_real_Float f_cosine_real_n(S_real_Float v0) {
double t_1 = v0.f0;
return ((S_real_Float){ .f0 = (f_cos((t_1 * (6.283185307179586)))) });
}
static void f_home_real_Fix_(tn_arr * v0, int32_t v1, int32_t v2, int64_t v3) {
S_real_Fix v4;
S_real_Fix v5;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int64_t t_1 = (int64_t)0;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 9797894192, t_1, v0->len);
S_real_Fix t_2 = ((S_real_Fix *)v0->p)[t_1];
S_real_Fix t_3 = f_whole_real(t_2, v3);
v4 = t_3;
S_real_Fix t_4 = f_ratio_real(v4, ((int64_t)((int64_t)v1)), ((int64_t)((int64_t)v2)));
v5 = t_4;
int64_t t_5 = (int64_t)0;
S_real_Fix t_6 = f_part_real(v4, INT64_C(2));
S_real_Fix t_7 = f_cosine_real(v5);
S_real_Fix t_8 = f_part_real(v4, INT64_C(3));
S_real_Fix t_9 = f___real_n_2(t_7, t_8);
S_real_Fix t_10 = f___real(t_6, t_9);
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v0->len, 0)) tn_panic(1, 9797894194, t_5, v0->len);
((S_real_Fix *)v0->p)[t_5] = t_10;
int64_t t_11 = (int64_t)1;
S_real_Fix t_12 = f_part_real(v4, INT64_C(2));
S_real_Fix t_13 = f_sine_real(v5);
S_real_Fix t_14 = f_part_real(v4, INT64_C(3));
S_real_Fix t_15 = f___real_n_2(t_13, t_14);
S_real_Fix t_16 = f___real(t_12, t_15);
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v0->len, 0)) tn_panic(1, 9797894195, t_11, v0->len);
((S_real_Fix *)v0->p)[t_11] = t_16;
}
static void f_press_real_Fix_(tn_arr * v0, tn_arr * v1, int64_t v2, S_hero_duel_DuelRules v3) {
S_hero_input_HeroButton v4;
S_real_Fix v5;
S_real_Fix v6;
S_real_Fix v7;
S_real_Fix v8;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_hero_input_HeroButton t_1 = f_button_hero_input(v2);
v4 = t_1;
int32_t t_2 = v4.f0;
uint8_t t_3 = (t_2 != 0);
if (!t_3) {
int32_t t_4 = v4.f1;
uint8_t t_5 = (t_4 != 0);
if (t_5) {
int32_t t_6 = v4.f1;
t_5 = (t_6 != 2);
}
t_3 = t_5;
}
uint8_t t_7 = t_3;
if (!t_7) {
int64_t t_8 = (int64_t)6;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v1->len, 0)) tn_panic(1, 9797894242, t_8, v1->len);
int32_t t_9 = ((int32_t *)v1->p)[t_8];
t_7 = (t_9 != 0);
}
uint8_t t_10 = t_7;
if (!t_10) {
int64_t t_11 = (int64_t)7;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v1->len, 0)) tn_panic(1, 9797894242, t_11, v1->len);
int32_t t_12 = ((int32_t *)v1->p)[t_11];
t_10 = (t_12 != 0);
}
if (t_10) {
return;
}
int64_t t_13 = (int64_t)0;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v0->len, 0)) tn_panic(1, 9797894243, t_13, v0->len);
S_real_Fix t_14 = ((S_real_Fix *)v0->p)[t_13];
S_real_Fix t_15 = f_whole_real(t_14, INT64_C(0));
v5 = t_15;
v6 = v5;
v7 = v5;
int32_t t_16 = v4.f2;
if ((t_16 >= 0)) {
int32_t t_17 = v4.f2;
S_real_Fix t_18 = f_way_x_real_Fix_(t_17, v5);
v6 = t_18;
int32_t t_19 = v4.f2;
S_real_Fix t_20 = f_way_z_real_Fix_(t_19, v5);
v7 = t_20;
} else {
int64_t t_21 = ((int64_t)10 + (int64_t)1);
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)v1->len, 0)) tn_panic(1, 9797894249, t_21, v1->len);
int32_t t_22 = ((int32_t *)v1->p)[t_21];
if ((t_22 > 0)) {
int64_t t_23 = ((int64_t)10 + (int64_t)1);
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)v1->len, 0)) tn_panic(1, 9797894250, t_23, v1->len);
int32_t t_24 = ((int32_t *)v1->p)[t_23];
S_real_Fix t_25 = f_ratio_real(v5, ((int64_t)((int64_t)t_24)), INT64_C(1000));
v8 = t_25;
int64_t t_26 = (int64_t)10;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)v1->len, 0)) tn_panic(1, 9797894251, t_26, v1->len);
int32_t t_27 = ((int32_t *)v1->p)[t_26];
S_real_Fix t_28 = f_way_x_real_Fix_(t_27, v5);
S_real_Fix t_29 = f___real_n_2(t_28, v8);
v6 = t_29;
int64_t t_30 = (int64_t)10;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)v1->len, 0)) tn_panic(1, 9797894252, t_30, v1->len);
int32_t t_31 = ((int32_t *)v1->p)[t_30];
S_real_Fix t_32 = f_way_z_real_Fix_(t_31, v5);
S_real_Fix t_33 = f___real_n_2(t_32, v8);
v7 = t_33;
}
}
S_real_Fix t_34 = f_times_real(v6, INT64_C(3));
S_real_Fix t_35 = f_times_real(v7, INT64_C(3));
int32_t t_36 = v3.f0;
S_real_Fix t_37 = f_whole_real(v5, ((int64_t)((int64_t)t_36)));
tn_ks = ks; tn_ksd = 0;
f__go_real_Fix__hero_duel(v0, 0, t_34, t_35, t_37);
int64_t t_38 = (int64_t)7;
int64_t t_39 = v3.f3;
if (__builtin_expect((int32_t)t_39 != t_39, 0)) tn_panic(17, 9797894255, t_39, 4);
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)v1->len, 0)) tn_panic(1, 9797894255, t_38, v1->len);
((int32_t *)v1->p)[t_38] = ((int32_t)t_39);
}
static inline int32_t f_step_real_Fix__hero_duel(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, int32_t v4, S_hero_duel_DuelRules v5, int64_t v6) {
int32_t v7;
S_real_Fix v8;
S_real_Fix v9;
S_real_Fix v10;
int32_t v11;
int32_t v12;
int32_t v13;
S_real_Fix v14;
int32_t v15;
S_real_Fix v16;
int32_t v17;
int32_t v18;
int32_t v19;
int32_t v20;
int32_t v21;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = f_verdict_hero_duel(v1, v5, v6);
if ((t_1 != 0)) {
return (-1);
}
int64_t t_2 = v5.f3;
if (__builtin_expect((int32_t)t_2 != t_2, 0)) tn_panic(17, 9797894277, t_2, 4);
v7 = ((int32_t)t_2);
int64_t t_3 = (int64_t)0;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 9797894278, t_3, v0->len);
S_real_Fix t_4 = ((S_real_Fix *)v0->p)[t_3];
int32_t t_5 = v5.f0;
S_real_Fix t_6 = f_whole_real(t_4, ((int64_t)((int64_t)t_5)));
v8 = t_6;
S_real_Fix t_7 = f_ratio_real(v8, INT64_C(6), ((int64_t)((int64_t)v7)));
v9 = t_7;
S_real_Fix t_8 = f_ratio_real(v8, INT64_C(18), ((int64_t)((int64_t)v7)));
v10 = t_8;
v11 = 0;
int32_t t_9 = v1->len;
int32_t t_10 = (t_9 / 14);
int64_t l_11 = v1->len; void *d_11 = (void *)v1->p;
int64_t l_12 = v0->len; void *d_12 = (void *)v0->p;
int64_t l_13 = v2->len; void *d_13 = (void *)v2->p;
int64_t l_14 = v3->len; void *d_14 = (void *)v3->p;
{
for (v12 = 0; v12 < t_10; v12++) { 
v13 = (v12 * 14);
int64_t t_15 = ((int64_t)v13 + (int64_t)7);
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)l_11, 0)) tn_panic(1, 9797894284, t_15, l_11);
int32_t t_16 = ((int32_t *)d_11)[t_15];
if ((t_16 != 0)) {
int64_t t_17 = ((int64_t)v13 + (int64_t)7);
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)l_11, 0)) tn_panic(1, 9797894284, t_17, l_11);
int32_t t_18 = ((int32_t *)d_11)[t_17];
int32_t t_19; if (__builtin_expect(__builtin_sub_overflow(t_18, 1, &t_19), 0)) tn_panic(217, 9797894284, 0, 0);
((int32_t *)d_11)[t_17] = t_19;
}
int64_t t_20 = ((int64_t)v13 + (int64_t)5);
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)l_11, 0)) tn_panic(1, 9797894285, t_20, l_11);
int32_t t_21 = ((int32_t *)d_11)[t_20];
if ((t_21 != 0)) {
int64_t t_22 = ((int64_t)v13 + (int64_t)5);
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)l_11, 0)) tn_panic(1, 9797894285, t_22, l_11);
int32_t t_23 = ((int32_t *)d_11)[t_22];
int32_t t_24; if (__builtin_expect(__builtin_sub_overflow(t_23, 1, &t_24), 0)) tn_panic(217, 9797894285, 0, 0);
((int32_t *)d_11)[t_22] = t_24;
}
int64_t t_25 = ((int64_t)v13 + (int64_t)6);
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)l_11, 0)) tn_panic(1, 9797894286, t_25, l_11);
int32_t t_26 = ((int32_t *)d_11)[t_25];
if ((t_26 != 0)) {
int64_t t_27 = ((int64_t)v13 + (int64_t)6);
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)l_11, 0)) tn_panic(1, 9797894287, t_27, l_11);
int32_t t_28 = ((int32_t *)d_11)[t_27];
int32_t t_29; if (__builtin_expect(__builtin_sub_overflow(t_28, 1, &t_29), 0)) tn_panic(217, 9797894287, 0, 0);
((int32_t *)d_11)[t_27] = t_29;
int64_t t_30 = ((int64_t)v13 + (int64_t)6);
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)l_11, 0)) tn_panic(1, 9797894288, t_30, l_11);
int32_t t_31 = ((int32_t *)d_11)[t_30];
if ((t_31 == 0)) {
int64_t t_32 = (((int64_t)v12 * (int64_t)4) + (int64_t)0);
int64_t t_33 = (((int64_t)v12 * (int64_t)4) + (int64_t)2);
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)l_12, 0)) tn_panic(1, 9797894289, t_33, l_12);
S_real_Fix t_34 = ((S_real_Fix *)d_12)[t_33];
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)l_12, 0)) tn_panic(1, 9797894289, t_32, l_12);
((S_real_Fix *)d_12)[t_32] = t_34;
int64_t t_35 = (((int64_t)v12 * (int64_t)4) + (int64_t)1);
int64_t t_36 = (((int64_t)v12 * (int64_t)4) + (int64_t)3);
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)l_12, 0)) tn_panic(1, 9797894290, t_36, l_12);
S_real_Fix t_37 = ((S_real_Fix *)d_12)[t_36];
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)l_12, 0)) tn_panic(1, 9797894290, t_35, l_12);
((S_real_Fix *)d_12)[t_35] = t_37;
int64_t t_38 = ((int64_t)v13 + (int64_t)2);
int64_t t_39 = ((int64_t)v13 + (int64_t)3);
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)l_11, 0)) tn_panic(1, 9797894291, t_39, l_11);
int32_t t_40 = ((int32_t *)d_11)[t_39];
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)l_11, 0)) tn_panic(1, 9797894291, t_38, l_11);
((int32_t *)d_11)[t_38] = t_40;
}
continue;
}
int64_t t_41 = (((int64_t)v13 + (int64_t)10) + (int64_t)1);
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)l_11, 0)) tn_panic(1, 9797894295, t_41, l_11);
int32_t t_42 = ((int32_t *)d_11)[t_41];
if ((t_42 > 0)) {
int64_t t_43 = (((int64_t)v13 + (int64_t)10) + (int64_t)1);
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)l_11, 0)) tn_panic(1, 9797894296, t_43, l_11);
int32_t t_44 = ((int32_t *)d_11)[t_43];
S_real_Fix t_45 = f_ratio_real(v8, ((int64_t)((int64_t)t_44)), INT64_C(1000));
v14 = t_45;
int64_t t_46 = ((int64_t)v13 + (int64_t)10);
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)l_11, 0)) tn_panic(1, 9797894297, t_46, l_11);
int32_t t_47 = ((int32_t *)d_11)[t_46];
S_real_Fix t_48 = f_way_x_real_Fix_(t_47, v8);
S_real_Fix t_49 = f___real_n_2(t_48, v14);
S_real_Fix t_50 = f___real_n_2(t_49, v9);
int64_t t_51 = ((int64_t)v13 + (int64_t)10);
if (__builtin_expect((uint64_t)t_51 >= (uint64_t)l_11, 0)) tn_panic(1, 9797894297, t_51, l_11);
int32_t t_52 = ((int32_t *)d_11)[t_51];
S_real_Fix t_53 = f_way_z_real_Fix_(t_52, v8);
S_real_Fix t_54 = f___real_n_2(t_53, v14);
S_real_Fix t_55 = f___real_n_2(t_54, v9);
tn_ks = ks; tn_ksd = 0;
f__go_real_Fix__hero_duel(v0, v12, t_50, t_55, v8);
}
int64_t t_56 = (((int64_t)v13 + (int64_t)10) + (int64_t)3);
if (__builtin_expect((uint64_t)t_56 >= (uint64_t)l_11, 0)) tn_panic(1, 9797894299, t_56, l_11);
int32_t t_57 = ((int32_t *)d_11)[t_56];
uint8_t t_58 = (t_57 != 3);
if (!t_58) {
int64_t t_59 = ((int64_t)v13 + (int64_t)5);
if (__builtin_expect((uint64_t)t_59 >= (uint64_t)l_11, 0)) tn_panic(1, 9797894299, t_59, l_11);
int32_t t_60 = ((int32_t *)d_11)[t_59];
t_58 = (t_60 != 0);
}
if (t_58) {
continue;
}
int32_t t_61; if (__builtin_expect(__builtin_add_overflow(v4, v11, &t_61), 0)) tn_panic(217, 9797894300, 0, 0);
int32_t t_62; if (__builtin_expect(__builtin_mul_overflow(t_61, 4, &t_62), 0)) tn_panic(217, 9797894300, 0, 0);
v15 = t_62;
int64_t t_63 = (int64_t)v15;
int64_t t_64 = (((int64_t)v12 * (int64_t)4) + (int64_t)0);
if (__builtin_expect((uint64_t)t_64 >= (uint64_t)l_12, 0)) tn_panic(1, 9797894301, t_64, l_12);
S_real_Fix t_65 = ((S_real_Fix *)d_12)[t_64];
if (__builtin_expect((uint64_t)t_63 >= (uint64_t)l_13, 0)) tn_panic(1, 9797894301, t_63, l_13);
((S_real_Fix *)d_13)[t_63] = t_65;
int32_t t_66; if (__builtin_expect(__builtin_add_overflow(v15, 1, &t_66), 0)) tn_panic(217, 9797894302, 0, 0);
int64_t t_67 = (int64_t)t_66;
int64_t t_68 = (((int64_t)v12 * (int64_t)4) + (int64_t)1);
if (__builtin_expect((uint64_t)t_68 >= (uint64_t)l_12, 0)) tn_panic(1, 9797894302, t_68, l_12);
S_real_Fix t_69 = ((S_real_Fix *)d_12)[t_68];
if (__builtin_expect((uint64_t)t_67 >= (uint64_t)l_13, 0)) tn_panic(1, 9797894302, t_67, l_13);
((S_real_Fix *)d_13)[t_67] = t_69;
int32_t t_70; if (__builtin_expect(__builtin_add_overflow(v15, 2, &t_70), 0)) tn_panic(217, 9797894303, 0, 0);
int64_t t_71 = (int64_t)t_70;
int64_t t_72 = (((int64_t)v13 + (int64_t)10) + (int64_t)2);
if (__builtin_expect((uint64_t)t_72 >= (uint64_t)l_11, 0)) tn_panic(1, 9797894303, t_72, l_11);
int32_t t_73 = ((int32_t *)d_11)[t_72];
S_real_Fix t_74 = f_way_x_real_Fix_(t_73, v8);
S_real_Fix t_75 = f___real_n_2(t_74, v10);
if (__builtin_expect((uint64_t)t_71 >= (uint64_t)l_13, 0)) tn_panic(1, 9797894303, t_71, l_13);
((S_real_Fix *)d_13)[t_71] = t_75;
int32_t t_76; if (__builtin_expect(__builtin_add_overflow(v15, 3, &t_76), 0)) tn_panic(217, 9797894304, 0, 0);
int64_t t_77 = (int64_t)t_76;
int64_t t_78 = (((int64_t)v13 + (int64_t)10) + (int64_t)2);
if (__builtin_expect((uint64_t)t_78 >= (uint64_t)l_11, 0)) tn_panic(1, 9797894304, t_78, l_11);
int32_t t_79 = ((int32_t *)d_11)[t_78];
S_real_Fix t_80 = f_way_z_real_Fix_(t_79, v8);
S_real_Fix t_81 = f___real_n_2(t_80, v10);
if (__builtin_expect((uint64_t)t_77 >= (uint64_t)l_13, 0)) tn_panic(1, 9797894304, t_77, l_13);
((S_real_Fix *)d_13)[t_77] = t_81;
int64_t t_82 = ((int64_t)v15 + (int64_t)0);
int64_t t_83 = ((int64_t)v13 + (int64_t)0);
if (__builtin_expect((uint64_t)t_83 >= (uint64_t)l_11, 0)) tn_panic(1, 9797894305, t_83, l_11);
int32_t t_84 = ((int32_t *)d_11)[t_83];
if (__builtin_expect((uint64_t)t_82 >= (uint64_t)l_14, 0)) tn_panic(1, 9797894305, t_82, l_14);
((int32_t *)d_14)[t_82] = t_84;
int32_t t_85; if (__builtin_expect(__builtin_add_overflow(v15, 1, &t_85), 0)) tn_panic(217, 9797894306, 0, 0);
int64_t t_86 = (int64_t)t_85;
int64_t t_87 = ((int64_t)v13 + (int64_t)1);
if (__builtin_expect((uint64_t)t_87 >= (uint64_t)l_11, 0)) tn_panic(1, 9797894306, t_87, l_11);
int32_t t_88 = ((int32_t *)d_11)[t_87];
if (__builtin_expect((uint64_t)t_86 >= (uint64_t)l_14, 0)) tn_panic(1, 9797894306, t_86, l_14);
((int32_t *)d_14)[t_86] = t_88;
int32_t t_89; if (__builtin_expect(__builtin_add_overflow(v15, 2, &t_89), 0)) tn_panic(217, 9797894307, 0, 0);
int64_t t_90 = (int64_t)t_89;
if (__builtin_expect((uint64_t)t_90 >= (uint64_t)l_14, 0)) tn_panic(1, 9797894307, t_90, l_14);
((int32_t *)d_14)[t_90] = v7;
int32_t t_91; if (__builtin_expect(__builtin_add_overflow(v15, 3, &t_91), 0)) tn_panic(217, 9797894308, 0, 0);
int64_t t_92 = (int64_t)t_91;
if (__builtin_expect((uint64_t)t_92 >= (uint64_t)l_14, 0)) tn_panic(1, 9797894308, t_92, l_14);
((int32_t *)d_14)[t_92] = (-1);
int64_t t_93 = ((int64_t)v13 + (int64_t)5);
if (__builtin_expect((uint64_t)t_93 >= (uint64_t)l_11, 0)) tn_panic(1, 9797894309, t_93, l_11);
((int32_t *)d_11)[t_93] = (v7 / 5);
int32_t t_94; if (__builtin_expect(__builtin_add_overflow(v11, 1, &t_94), 0)) tn_panic(217, 9797894310, 0, 0);
v11 = t_94;
}

}

S_real_Fix t_95 = f_whole_real(v8, INT64_C(1));
v16 = t_95;
int32_t t_96 = v4;
int64_t l_97 = v2->len; void *d_97 = (void *)v2->p;
int64_t l_98 = v3->len; void *d_98 = (void *)v3->p;
int64_t l_99 = v1->len; void *d_99 = (void *)v1->p;
{
for (v17 = 0; v17 < t_96; v17++) { 
int32_t t_100; if (__builtin_expect(__builtin_mul_overflow(v17, 4, &t_100), 0)) tn_panic(217, 9797894314, 0, 0);
v18 = t_100;
int64_t t_101 = (int64_t)v18;
int64_t t_102 = (int64_t)v18;
if (__builtin_expect((uint64_t)t_102 >= (uint64_t)l_97, 0)) tn_panic(1, 9797894315, t_102, l_97);
S_real_Fix t_103 = ((S_real_Fix *)d_97)[t_102];
int32_t t_104; if (__builtin_expect(__builtin_add_overflow(v18, 2, &t_104), 0)) tn_panic(217, 9797894315, 0, 0);
int64_t t_105 = (int64_t)t_104;
if (__builtin_expect((uint64_t)t_105 >= (uint64_t)l_97, 0)) tn_panic(1, 9797894315, t_105, l_97);
S_real_Fix t_106 = ((S_real_Fix *)d_97)[t_105];
S_real_Fix t_107 = f___real(t_103, t_106);
if (__builtin_expect((uint64_t)t_101 >= (uint64_t)l_97, 0)) tn_panic(1, 9797894315, t_101, l_97);
((S_real_Fix *)d_97)[t_101] = t_107;
int32_t t_108; if (__builtin_expect(__builtin_add_overflow(v18, 1, &t_108), 0)) tn_panic(217, 9797894316, 0, 0);
int64_t t_109 = (int64_t)t_108;
int32_t t_110; if (__builtin_expect(__builtin_add_overflow(v18, 1, &t_110), 0)) tn_panic(217, 9797894316, 0, 0);
int64_t t_111 = (int64_t)t_110;
if (__builtin_expect((uint64_t)t_111 >= (uint64_t)l_97, 0)) tn_panic(1, 9797894316, t_111, l_97);
S_real_Fix t_112 = ((S_real_Fix *)d_97)[t_111];
int32_t t_113; if (__builtin_expect(__builtin_add_overflow(v18, 3, &t_113), 0)) tn_panic(217, 9797894316, 0, 0);
int64_t t_114 = (int64_t)t_113;
if (__builtin_expect((uint64_t)t_114 >= (uint64_t)l_97, 0)) tn_panic(1, 9797894316, t_114, l_97);
S_real_Fix t_115 = ((S_real_Fix *)d_97)[t_114];
S_real_Fix t_116 = f___real(t_112, t_115);
if (__builtin_expect((uint64_t)t_109 >= (uint64_t)l_97, 0)) tn_panic(1, 9797894316, t_109, l_97);
((S_real_Fix *)d_97)[t_109] = t_116;
int32_t t_117; if (__builtin_expect(__builtin_add_overflow(v18, 2, &t_117), 0)) tn_panic(217, 9797894317, 0, 0);
int64_t t_118 = (int64_t)t_117;
if (__builtin_expect((uint64_t)t_118 >= (uint64_t)l_98, 0)) tn_panic(1, 9797894317, t_118, l_98);
int32_t t_119 = ((int32_t *)d_98)[t_118];
int32_t t_120; if (__builtin_expect(__builtin_sub_overflow(t_119, 1, &t_120), 0)) tn_panic(217, 9797894317, 0, 0);
((int32_t *)d_98)[t_118] = t_120;
int32_t t_121; if (__builtin_expect(__builtin_add_overflow(v18, 3, &t_121), 0)) tn_panic(217, 9797894318, 0, 0);
int64_t t_122 = (int64_t)t_121;
if (__builtin_expect((uint64_t)t_122 >= (uint64_t)l_98, 0)) tn_panic(1, 9797894318, t_122, l_98);
((int32_t *)d_98)[t_122] = (-1);
int32_t t_123; if (__builtin_expect(__builtin_add_overflow(v18, 2, &t_123), 0)) tn_panic(217, 9797894319, 0, 0);
int64_t t_124 = (int64_t)t_123;
if (__builtin_expect((uint64_t)t_124 >= (uint64_t)l_98, 0)) tn_panic(1, 9797894319, t_124, l_98);
int32_t t_125 = ((int32_t *)d_98)[t_124];
if ((t_125 <= 0)) {
continue;
}
int64_t t_126 = (int64_t)v18;
if (__builtin_expect((uint64_t)t_126 >= (uint64_t)l_97, 0)) tn_panic(1, 9797894320, t_126, l_97);
S_real_Fix t_127 = ((S_real_Fix *)d_97)[t_126];
int32_t t_128; if (__builtin_expect(__builtin_add_overflow(v18, 1, &t_128), 0)) tn_panic(217, 9797894320, 0, 0);
int64_t t_129 = (int64_t)t_128;
if (__builtin_expect((uint64_t)t_129 >= (uint64_t)l_97, 0)) tn_panic(1, 9797894320, t_129, l_97);
S_real_Fix t_130 = ((S_real_Fix *)d_97)[t_129];
int32_t t_131; if (__builtin_expect(__builtin_add_overflow(v18, 1, &t_131), 0)) tn_panic(217, 9797894320, 0, 0);
int64_t t_132 = (int64_t)t_131;
if (__builtin_expect((uint64_t)t_132 >= (uint64_t)l_98, 0)) tn_panic(1, 9797894320, t_132, l_98);
int32_t t_133 = ((int32_t *)d_98)[t_132];
int32_t t_134 = f__hit_real_Fix_(v0, v1, t_127, t_130, v16, t_133);
v19 = t_134;
if ((v19 < 0)) {
continue;
}
int32_t t_135; if (__builtin_expect(__builtin_add_overflow(v18, 2, &t_135), 0)) tn_panic(217, 9797894322, 0, 0);
int64_t t_136 = (int64_t)t_135;
if (__builtin_expect((uint64_t)t_136 >= (uint64_t)l_98, 0)) tn_panic(1, 9797894322, t_136, l_98);
((int32_t *)d_98)[t_136] = 0;
int32_t t_137; if (__builtin_expect(__builtin_mul_overflow(v19, 14, &t_137), 0)) tn_panic(217, 9797894323, 0, 0);
v20 = t_137;
int64_t t_138 = ((int64_t)v18 + (int64_t)0);
if (__builtin_expect((uint64_t)t_138 >= (uint64_t)l_98, 0)) tn_panic(1, 9797894324, t_138, l_98);
int32_t t_139 = ((int32_t *)d_98)[t_138];
int32_t t_140 = f__of_hero_duel(v1, t_139);
v21 = t_140;
int32_t t_141; if (__builtin_expect(__builtin_add_overflow(v20, 2, &t_141), 0)) tn_panic(217, 9797894325, 0, 0);
int64_t t_142 = (int64_t)t_141;
if (__builtin_expect((uint64_t)t_142 >= (uint64_t)l_99, 0)) tn_panic(1, 9797894325, t_142, l_99);
int32_t t_143 = ((int32_t *)d_99)[t_142];
int32_t t_144;
uint8_t t_145 = (v21 >= 0);
switch (t_145) {
case INT64_C(1):
{
int32_t t_146; if (__builtin_expect(__builtin_mul_overflow(v21, 14, &t_146), 0)) tn_panic(217, 9797894325, 0, 0);
int32_t t_147; if (__builtin_expect(__builtin_add_overflow(t_146, 4, &t_147), 0)) tn_panic(217, 9797894325, 0, 0);
int64_t t_148 = (int64_t)t_147;
if (__builtin_expect((uint64_t)t_148 >= (uint64_t)l_99, 0)) tn_panic(1, 9797894325, t_148, l_99);
int32_t t_149 = ((int32_t *)d_99)[t_148];
t_144 = t_149;
break;
}
default: {
t_144 = 10;
break;
}
}
int32_t t_150; if (__builtin_expect(__builtin_sub_overflow(t_143, t_144, &t_150), 0)) tn_panic(217, 9797894325, 0, 0);
if (__builtin_expect((uint64_t)t_142 >= (uint64_t)l_99, 0)) tn_panic(1, 9797894325, t_142, l_99);
((int32_t *)d_99)[t_142] = t_150;
int32_t t_151; if (__builtin_expect(__builtin_add_overflow(v20, 2, &t_151), 0)) tn_panic(217, 9797894326, 0, 0);
int64_t t_152 = (int64_t)t_151;
if (__builtin_expect((uint64_t)t_152 >= (uint64_t)l_99, 0)) tn_panic(1, 9797894326, t_152, l_99);
int32_t t_153 = ((int32_t *)d_99)[t_152];
if ((t_153 > 0)) {
continue;
}
int32_t t_154; if (__builtin_expect(__builtin_add_overflow(v20, 2, &t_154), 0)) tn_panic(217, 9797894327, 0, 0);
int64_t t_155 = (int64_t)t_154;
if (__builtin_expect((uint64_t)t_155 >= (uint64_t)l_99, 0)) tn_panic(1, 9797894327, t_155, l_99);
((int32_t *)d_99)[t_155] = 0;
int32_t t_156; if (__builtin_expect(__builtin_add_overflow(v20, 9, &t_156), 0)) tn_panic(217, 9797894328, 0, 0);
int64_t t_157 = (int64_t)t_156;
if (__builtin_expect((uint64_t)t_157 >= (uint64_t)l_99, 0)) tn_panic(1, 9797894328, t_157, l_99);
int32_t t_158 = ((int32_t *)d_99)[t_157];
int32_t t_159; if (__builtin_expect(__builtin_add_overflow(t_158, 1, &t_159), 0)) tn_panic(217, 9797894328, 0, 0);
((int32_t *)d_99)[t_157] = t_159;
int32_t t_160; if (__builtin_expect(__builtin_add_overflow(v20, 6, &t_160), 0)) tn_panic(217, 9797894329, 0, 0);
int64_t t_161 = (int64_t)t_160;
int32_t t_162; if (__builtin_expect(__builtin_mul_overflow(v7, 2, &t_162), 0)) tn_panic(217, 9797894329, 0, 0);
if (__builtin_expect((uint64_t)t_161 >= (uint64_t)l_99, 0)) tn_panic(1, 9797894329, t_161, l_99);
((int32_t *)d_99)[t_161] = t_162;
if ((v21 >= 0)) {
int32_t t_163; if (__builtin_expect(__builtin_mul_overflow(v21, 14, &t_163), 0)) tn_panic(217, 9797894330, 0, 0);
int32_t t_164; if (__builtin_expect(__builtin_add_overflow(t_163, 8, &t_164), 0)) tn_panic(217, 9797894330, 0, 0);
int64_t t_165 = (int64_t)t_164;
if (__builtin_expect((uint64_t)t_165 >= (uint64_t)l_99, 0)) tn_panic(1, 9797894330, t_165, l_99);
int32_t t_166 = ((int32_t *)d_99)[t_165];
int32_t t_167; if (__builtin_expect(__builtin_add_overflow(t_166, 1, &t_167), 0)) tn_panic(217, 9797894330, 0, 0);
((int32_t *)d_99)[t_165] = t_167;
}
int32_t t_168; if (__builtin_expect(__builtin_add_overflow(v18, 3, &t_168), 0)) tn_panic(217, 9797894331, 0, 0);
int64_t t_169 = (int64_t)t_168;
int64_t t_170 = ((int64_t)v20 + (int64_t)0);
if (__builtin_expect((uint64_t)t_170 >= (uint64_t)l_99, 0)) tn_panic(1, 9797894331, t_170, l_99);
int32_t t_171 = ((int32_t *)d_99)[t_170];
if (__builtin_expect((uint64_t)t_169 >= (uint64_t)l_98, 0)) tn_panic(1, 9797894331, t_169, l_98);
((int32_t *)d_98)[t_169] = t_171;
}

}

return v11;
}
static inline int32_t f_think_real_Fix__hero_duel(tn_arr * v0, tn_arr * v1, int32_t v2, uint64_t v3, tn_arr * v4, tn_arr * v5) {
int32_t v6;
float v7;
uint8_t v8;
float v9;
float v10;
float v11;
int32_t v12;
int32_t v13;
float v14;
float v15;
float v16;
int64_t v17;
v6 = 0;
int64_t t_1 = (int64_t)0;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 9797894357, t_1, v0->len);
uint64_t t_2 = ((S_hero_duel_DuelThumbs *)v0->p)[t_1].f0;
if ((v3 >= t_2)) {
int64_t t_3 = f_below_chances(v1, INT64_C(3600));
v7 = ((((float)t_3) / (3600.0f)) * (6.2831855f));
int64_t t_4 = f_below_chances(v1, INT64_C(5));
v8 = (t_4 == INT64_C(0));
int64_t t_5 = (int64_t)0;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v0->len, 0)) tn_panic(1, 9797894360, t_5, v0->len);
float t_6;
uint8_t t_7 = v8;
switch (t_7) {
case INT64_C(1):
{
t_6 = (0.0f);
break;
}
default: {
t_6 = (f_cos2f(v7));
break;
}
}
((S_hero_duel_DuelThumbs *)v0->p)[t_5].f3 = t_6;
int64_t t_8 = (int64_t)0;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v0->len, 0)) tn_panic(1, 9797894361, t_8, v0->len);
float t_9;
uint8_t t_10 = v8;
switch (t_10) {
case INT64_C(1):
{
t_9 = (0.0f);
break;
}
default: {
t_9 = (f_sin2f(v7));
break;
}
}
((S_hero_duel_DuelThumbs *)v0->p)[t_8].f4 = t_9;
int64_t t_11 = (int64_t)0;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v0->len, 0)) tn_panic(1, 9797894362, t_11, v0->len);
int64_t t_12 = f_below_chances(v1, INT64_C(1200));
((S_hero_duel_DuelThumbs *)v0->p)[t_11].f0 = ((v3 + UINT64_C(300)) + ((uint64_t)t_12));
int64_t t_13 = f_below_chances(v1, INT64_C(6));
if ((t_13 == INT64_C(0))) {
v6 = 1;
}
}
int64_t t_14 = (int64_t)0;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v0->len, 0)) tn_panic(1, 9797894365, t_14, v0->len);
uint64_t t_15 = ((S_hero_duel_DuelThumbs *)v0->p)[t_14].f1;
if ((v3 < t_15)) {
return v6;
}
int64_t t_16 = (int64_t)0;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v0->len, 0)) tn_panic(1, 9797894366, t_16, v0->len);
((S_hero_duel_DuelThumbs *)v0->p)[t_16].f1 = (v3 + UINT64_C(50));
v9 = (0.0f);
v10 = (0.0f);
v11 = (1000000000.0f);
int32_t t_17 = f__of_hero_duel(v5, v2);
v12 = t_17;
if ((v12 >= 0)) {
int32_t t_18 = v5->len;
int32_t t_19 = (t_18 / 14);
int64_t l_20 = v5->len; void *d_20 = (void *)v5->p;
int64_t l_21 = v4->len; void *d_21 = (void *)v4->p;
int64_t t_22 = INT64_C(0) * 14;
int64_t t_23 = 1;
int64_t t_24 = t_22 + t_23;
int64_t t_25 = INT64_C(0) * 4;
int64_t t_26 = 0;
int64_t t_27 = t_25 + t_26;
int64_t t_28 = INT64_C(0) * 4;
int64_t t_29 = 1;
int64_t t_30 = t_28 + t_29;
if (__builtin_expect_with_probability(tn_fits(t_24, (int64_t)(0) * 14, ((int64_t)(t_19) - 1) * 14 + 1, l_20) && tn_fits(t_27, (int64_t)(0) * 4, ((int64_t)(t_19) - 1) * 4 + 1, l_21) && tn_fits(t_30, (int64_t)(0) * 4, ((int64_t)(t_19) - 1) * 4 + 1, l_21), 1, 1.0)) {
for (v13 = 0; v13 < t_19; v13++) { 
int32_t t_31 = ((int32_t *)d_20)[(((int64_t)v13 * (int64_t)14) + (int64_t)1)];
int32_t t_32; if (__builtin_expect(__builtin_mul_overflow(v12, 14, &t_32), 0)) tn_panic(217, 9797894373, 0, 0);
int32_t t_33; if (__builtin_expect(__builtin_add_overflow(t_32, 1, &t_33), 0)) tn_panic(217, 9797894373, 0, 0);
int64_t t_34 = (int64_t)t_33;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)l_20, 0)) tn_panic(1, 9797894373, t_34, l_20);
int32_t t_35 = ((int32_t *)d_20)[t_34];
uint8_t t_36 = (t_31 == t_35);
if (!t_36) {
int64_t t_37 = (((int64_t)v13 * (int64_t)14) + (int64_t)6);
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)l_20, 0)) tn_panic(1, 9797894373, t_37, l_20);
int32_t t_38 = ((int32_t *)d_20)[t_37];
t_36 = (t_38 != 0);
}
if (t_36) {
continue;
}
S_real_Fix t_39 = ((S_real_Fix *)d_21)[(((int64_t)v13 * (int64_t)4) + (int64_t)0)];
int32_t t_40; if (__builtin_expect(__builtin_mul_overflow(v12, 4, &t_40), 0)) tn_panic(217, 9797894374, 0, 0);
int64_t t_41 = ((int64_t)t_40 + (int64_t)0);
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)l_21, 0)) tn_panic(1, 9797894374, t_41, l_21);
S_real_Fix t_42 = ((S_real_Fix *)d_21)[t_41];
S_real_Fix t_43 = f___real_n(t_39, t_42);
double t_44 = f_float_real(t_43);
v14 = ((float)t_44);
S_real_Fix t_45 = ((S_real_Fix *)d_21)[(((int64_t)v13 * (int64_t)4) + (int64_t)1)];
int32_t t_46; if (__builtin_expect(__builtin_mul_overflow(v12, 4, &t_46), 0)) tn_panic(217, 9797894375, 0, 0);
int32_t t_47; if (__builtin_expect(__builtin_add_overflow(t_46, 1, &t_47), 0)) tn_panic(217, 9797894375, 0, 0);
int64_t t_48 = (int64_t)t_47;
if (__builtin_expect((uint64_t)t_48 >= (uint64_t)l_21, 0)) tn_panic(1, 9797894375, t_48, l_21);
S_real_Fix t_49 = ((S_real_Fix *)d_21)[t_48];
S_real_Fix t_50 = f___real_n(t_45, t_49);
double t_51 = f_float_real(t_50);
v15 = ((float)t_51);
v16 = ((v14 * v14) + (v15 * v15));
if (((uint8_t)tn_lt_f32(v16, v11))) {
v11 = v16;
v9 = v14;
v10 = v15;
}
}
} else {
for (v13 = 0; v13 < t_19; v13++) { 
int64_t t_52 = (((int64_t)v13 * (int64_t)14) + (int64_t)1);
if (__builtin_expect((uint64_t)t_52 >= (uint64_t)l_20, 0)) tn_panic(1, 9797894373, t_52, l_20);
int32_t t_53 = ((int32_t *)d_20)[t_52];
int32_t t_54; if (__builtin_expect(__builtin_mul_overflow(v12, 14, &t_54), 0)) tn_panic(217, 9797894373, 0, 0);
int32_t t_55; if (__builtin_expect(__builtin_add_overflow(t_54, 1, &t_55), 0)) tn_panic(217, 9797894373, 0, 0);
int64_t t_56 = (int64_t)t_55;
if (__builtin_expect((uint64_t)t_56 >= (uint64_t)l_20, 0)) tn_panic(1, 9797894373, t_56, l_20);
int32_t t_57 = ((int32_t *)d_20)[t_56];
uint8_t t_58 = (t_53 == t_57);
if (!t_58) {
int64_t t_59 = (((int64_t)v13 * (int64_t)14) + (int64_t)6);
if (__builtin_expect((uint64_t)t_59 >= (uint64_t)l_20, 0)) tn_panic(1, 9797894373, t_59, l_20);
int32_t t_60 = ((int32_t *)d_20)[t_59];
t_58 = (t_60 != 0);
}
if (t_58) {
continue;
}
int64_t t_61 = (((int64_t)v13 * (int64_t)4) + (int64_t)0);
if (__builtin_expect((uint64_t)t_61 >= (uint64_t)l_21, 0)) tn_panic(1, 9797894374, t_61, l_21);
S_real_Fix t_62 = ((S_real_Fix *)d_21)[t_61];
int32_t t_63; if (__builtin_expect(__builtin_mul_overflow(v12, 4, &t_63), 0)) tn_panic(217, 9797894374, 0, 0);
int64_t t_64 = ((int64_t)t_63 + (int64_t)0);
if (__builtin_expect((uint64_t)t_64 >= (uint64_t)l_21, 0)) tn_panic(1, 9797894374, t_64, l_21);
S_real_Fix t_65 = ((S_real_Fix *)d_21)[t_64];
S_real_Fix t_66 = f___real_n(t_62, t_65);
double t_67 = f_float_real(t_66);
v14 = ((float)t_67);
int64_t t_68 = (((int64_t)v13 * (int64_t)4) + (int64_t)1);
if (__builtin_expect((uint64_t)t_68 >= (uint64_t)l_21, 0)) tn_panic(1, 9797894375, t_68, l_21);
S_real_Fix t_69 = ((S_real_Fix *)d_21)[t_68];
int32_t t_70; if (__builtin_expect(__builtin_mul_overflow(v12, 4, &t_70), 0)) tn_panic(217, 9797894375, 0, 0);
int32_t t_71; if (__builtin_expect(__builtin_add_overflow(t_70, 1, &t_71), 0)) tn_panic(217, 9797894375, 0, 0);
int64_t t_72 = (int64_t)t_71;
if (__builtin_expect((uint64_t)t_72 >= (uint64_t)l_21, 0)) tn_panic(1, 9797894375, t_72, l_21);
S_real_Fix t_73 = ((S_real_Fix *)d_21)[t_72];
S_real_Fix t_74 = f___real_n(t_69, t_73);
double t_75 = f_float_real(t_74);
v15 = ((float)t_75);
v16 = ((v14 * v14) + (v15 * v15));
if (((uint8_t)tn_lt_f32(v16, v11))) {
v11 = v16;
v9 = v14;
v10 = v15;
}
}

}

}
int64_t t_76 = (int64_t)0;
if (__builtin_expect((uint64_t)t_76 >= (uint64_t)v0->len, 0)) tn_panic(1, 9797894384, t_76, v0->len);
float t_77 = ((S_hero_duel_DuelThumbs *)v0->p)[t_76].f3;
int64_t t_78 = (int64_t)0;
if (__builtin_expect((uint64_t)t_78 >= (uint64_t)v0->len, 0)) tn_panic(1, 9797894384, t_78, v0->len);
float t_79 = ((S_hero_duel_DuelThumbs *)v0->p)[t_78].f4;
S_hero_input_HeroStick t_80 = f_stick(t_77, t_79, v9, v10, (v11 < (144.0f)), 45, 1, (0.05f));
int64_t t_81 = f_pack_hero_input(t_80);
v17 = t_81;
int64_t t_82 = (int64_t)0;
if (__builtin_expect((uint64_t)t_82 >= (uint64_t)v0->len, 0)) tn_panic(1, 9797894385, t_82, v0->len);
int64_t t_83 = ((S_hero_duel_DuelThumbs *)v0->p)[t_82].f2;
if ((v17 == t_83)) {
return v6;
}
int64_t t_84 = (int64_t)0;
if (__builtin_expect((uint64_t)t_84 >= (uint64_t)v0->len, 0)) tn_panic(1, 9797894386, t_84, v0->len);
((S_hero_duel_DuelThumbs *)v0->p)[t_84].f2 = v17;
return (v6 | 2);
}
static void f_home_real_Float_(tn_arr * v0, int32_t v1, int32_t v2, int64_t v3) {
S_real_Float v4;
S_real_Float v5;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int64_t t_1 = (int64_t)0;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 9797894192, t_1, v0->len);
S_real_Float t_2 = ((S_real_Float *)v0->p)[t_1];
S_real_Float t_3 = f_whole_real_n(t_2, v3);
v4 = t_3;
S_real_Float t_4 = f_ratio_real_n(v4, ((int64_t)((int64_t)v1)), ((int64_t)((int64_t)v2)));
v5 = t_4;
int64_t t_5 = (int64_t)0;
S_real_Float t_6 = f_part_real_n(v4, INT64_C(2));
S_real_Float t_7 = f_cosine_real_n(v5);
S_real_Float t_8 = f_part_real_n(v4, INT64_C(3));
S_real_Float t_9 = f___real_n_7(t_7, t_8);
S_real_Float t_10 = f___real_n_5(t_6, t_9);
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v0->len, 0)) tn_panic(1, 9797894194, t_5, v0->len);
((S_real_Float *)v0->p)[t_5] = t_10;
int64_t t_11 = (int64_t)1;
S_real_Float t_12 = f_part_real_n(v4, INT64_C(2));
S_real_Float t_13 = f_sine_real_n(v5);
S_real_Float t_14 = f_part_real_n(v4, INT64_C(3));
S_real_Float t_15 = f___real_n_7(t_13, t_14);
S_real_Float t_16 = f___real_n_5(t_12, t_15);
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v0->len, 0)) tn_panic(1, 9797894195, t_11, v0->len);
((S_real_Float *)v0->p)[t_11] = t_16;
}
static void f_press_real_Float_(tn_arr * v0, tn_arr * v1, int64_t v2, S_hero_duel_DuelRules v3) {
S_hero_input_HeroButton v4;
S_real_Float v5;
S_real_Float v6;
S_real_Float v7;
S_real_Float v8;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_hero_input_HeroButton t_1 = f_button_hero_input(v2);
v4 = t_1;
int32_t t_2 = v4.f0;
uint8_t t_3 = (t_2 != 0);
if (!t_3) {
int32_t t_4 = v4.f1;
uint8_t t_5 = (t_4 != 0);
if (t_5) {
int32_t t_6 = v4.f1;
t_5 = (t_6 != 2);
}
t_3 = t_5;
}
uint8_t t_7 = t_3;
if (!t_7) {
int64_t t_8 = (int64_t)6;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v1->len, 0)) tn_panic(1, 9797894242, t_8, v1->len);
int32_t t_9 = ((int32_t *)v1->p)[t_8];
t_7 = (t_9 != 0);
}
uint8_t t_10 = t_7;
if (!t_10) {
int64_t t_11 = (int64_t)7;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v1->len, 0)) tn_panic(1, 9797894242, t_11, v1->len);
int32_t t_12 = ((int32_t *)v1->p)[t_11];
t_10 = (t_12 != 0);
}
if (t_10) {
return;
}
int64_t t_13 = (int64_t)0;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v0->len, 0)) tn_panic(1, 9797894243, t_13, v0->len);
S_real_Float t_14 = ((S_real_Float *)v0->p)[t_13];
S_real_Float t_15 = f_whole_real_n(t_14, INT64_C(0));
v5 = t_15;
v6 = v5;
v7 = v5;
int32_t t_16 = v4.f2;
if ((t_16 >= 0)) {
int32_t t_17 = v4.f2;
S_real_Float t_18 = f_way_x_real_Float_(t_17, v5);
v6 = t_18;
int32_t t_19 = v4.f2;
S_real_Float t_20 = f_way_z_real_Float_(t_19, v5);
v7 = t_20;
} else {
int64_t t_21 = ((int64_t)10 + (int64_t)1);
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)v1->len, 0)) tn_panic(1, 9797894249, t_21, v1->len);
int32_t t_22 = ((int32_t *)v1->p)[t_21];
if ((t_22 > 0)) {
int64_t t_23 = ((int64_t)10 + (int64_t)1);
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)v1->len, 0)) tn_panic(1, 9797894250, t_23, v1->len);
int32_t t_24 = ((int32_t *)v1->p)[t_23];
S_real_Float t_25 = f_ratio_real_n(v5, ((int64_t)((int64_t)t_24)), INT64_C(1000));
v8 = t_25;
int64_t t_26 = (int64_t)10;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)v1->len, 0)) tn_panic(1, 9797894251, t_26, v1->len);
int32_t t_27 = ((int32_t *)v1->p)[t_26];
S_real_Float t_28 = f_way_x_real_Float_(t_27, v5);
S_real_Float t_29 = f___real_n_7(t_28, v8);
v6 = t_29;
int64_t t_30 = (int64_t)10;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)v1->len, 0)) tn_panic(1, 9797894252, t_30, v1->len);
int32_t t_31 = ((int32_t *)v1->p)[t_30];
S_real_Float t_32 = f_way_z_real_Float_(t_31, v5);
S_real_Float t_33 = f___real_n_7(t_32, v8);
v7 = t_33;
}
}
S_real_Float t_34 = f_times_real_n(v6, INT64_C(3));
S_real_Float t_35 = f_times_real_n(v7, INT64_C(3));
int32_t t_36 = v3.f0;
S_real_Float t_37 = f_whole_real_n(v5, ((int64_t)((int64_t)t_36)));
tn_ks = ks; tn_ksd = 0;
f__go_real_Float__hero_duel(v0, 0, t_34, t_35, t_37);
int64_t t_38 = (int64_t)7;
int64_t t_39 = v3.f3;
if (__builtin_expect((int32_t)t_39 != t_39, 0)) tn_panic(17, 9797894255, t_39, 4);
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)v1->len, 0)) tn_panic(1, 9797894255, t_38, v1->len);
((int32_t *)v1->p)[t_38] = ((int32_t)t_39);
}
static inline int32_t f_step_real_Float__hero_duel(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, int32_t v4, S_hero_duel_DuelRules v5, int64_t v6) {
int32_t v7;
S_real_Float v8;
S_real_Float v9;
S_real_Float v10;
int32_t v11;
int32_t v12;
int32_t v13;
S_real_Float v14;
int32_t v15;
S_real_Float v16;
int32_t v17;
int32_t v18;
int32_t v19;
int32_t v20;
int32_t v21;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = f_verdict_hero_duel(v1, v5, v6);
if ((t_1 != 0)) {
return (-1);
}
int64_t t_2 = v5.f3;
if (__builtin_expect((int32_t)t_2 != t_2, 0)) tn_panic(17, 9797894277, t_2, 4);
v7 = ((int32_t)t_2);
int64_t t_3 = (int64_t)0;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 9797894278, t_3, v0->len);
S_real_Float t_4 = ((S_real_Float *)v0->p)[t_3];
int32_t t_5 = v5.f0;
S_real_Float t_6 = f_whole_real_n(t_4, ((int64_t)((int64_t)t_5)));
v8 = t_6;
S_real_Float t_7 = f_ratio_real_n(v8, INT64_C(6), ((int64_t)((int64_t)v7)));
v9 = t_7;
S_real_Float t_8 = f_ratio_real_n(v8, INT64_C(18), ((int64_t)((int64_t)v7)));
v10 = t_8;
v11 = 0;
int32_t t_9 = v1->len;
int32_t t_10 = (t_9 / 14);
int64_t l_11 = v1->len; void *d_11 = (void *)v1->p;
int64_t l_12 = v0->len; void *d_12 = (void *)v0->p;
int64_t l_13 = v2->len; void *d_13 = (void *)v2->p;
int64_t l_14 = v3->len; void *d_14 = (void *)v3->p;
{
for (v12 = 0; v12 < t_10; v12++) { 
v13 = (v12 * 14);
int64_t t_15 = ((int64_t)v13 + (int64_t)7);
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)l_11, 0)) tn_panic(1, 9797894284, t_15, l_11);
int32_t t_16 = ((int32_t *)d_11)[t_15];
if ((t_16 != 0)) {
int64_t t_17 = ((int64_t)v13 + (int64_t)7);
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)l_11, 0)) tn_panic(1, 9797894284, t_17, l_11);
int32_t t_18 = ((int32_t *)d_11)[t_17];
int32_t t_19; if (__builtin_expect(__builtin_sub_overflow(t_18, 1, &t_19), 0)) tn_panic(217, 9797894284, 0, 0);
((int32_t *)d_11)[t_17] = t_19;
}
int64_t t_20 = ((int64_t)v13 + (int64_t)5);
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)l_11, 0)) tn_panic(1, 9797894285, t_20, l_11);
int32_t t_21 = ((int32_t *)d_11)[t_20];
if ((t_21 != 0)) {
int64_t t_22 = ((int64_t)v13 + (int64_t)5);
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)l_11, 0)) tn_panic(1, 9797894285, t_22, l_11);
int32_t t_23 = ((int32_t *)d_11)[t_22];
int32_t t_24; if (__builtin_expect(__builtin_sub_overflow(t_23, 1, &t_24), 0)) tn_panic(217, 9797894285, 0, 0);
((int32_t *)d_11)[t_22] = t_24;
}
int64_t t_25 = ((int64_t)v13 + (int64_t)6);
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)l_11, 0)) tn_panic(1, 9797894286, t_25, l_11);
int32_t t_26 = ((int32_t *)d_11)[t_25];
if ((t_26 != 0)) {
int64_t t_27 = ((int64_t)v13 + (int64_t)6);
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)l_11, 0)) tn_panic(1, 9797894287, t_27, l_11);
int32_t t_28 = ((int32_t *)d_11)[t_27];
int32_t t_29; if (__builtin_expect(__builtin_sub_overflow(t_28, 1, &t_29), 0)) tn_panic(217, 9797894287, 0, 0);
((int32_t *)d_11)[t_27] = t_29;
int64_t t_30 = ((int64_t)v13 + (int64_t)6);
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)l_11, 0)) tn_panic(1, 9797894288, t_30, l_11);
int32_t t_31 = ((int32_t *)d_11)[t_30];
if ((t_31 == 0)) {
int64_t t_32 = (((int64_t)v12 * (int64_t)4) + (int64_t)0);
int64_t t_33 = (((int64_t)v12 * (int64_t)4) + (int64_t)2);
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)l_12, 0)) tn_panic(1, 9797894289, t_33, l_12);
S_real_Float t_34 = ((S_real_Float *)d_12)[t_33];
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)l_12, 0)) tn_panic(1, 9797894289, t_32, l_12);
((S_real_Float *)d_12)[t_32] = t_34;
int64_t t_35 = (((int64_t)v12 * (int64_t)4) + (int64_t)1);
int64_t t_36 = (((int64_t)v12 * (int64_t)4) + (int64_t)3);
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)l_12, 0)) tn_panic(1, 9797894290, t_36, l_12);
S_real_Float t_37 = ((S_real_Float *)d_12)[t_36];
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)l_12, 0)) tn_panic(1, 9797894290, t_35, l_12);
((S_real_Float *)d_12)[t_35] = t_37;
int64_t t_38 = ((int64_t)v13 + (int64_t)2);
int64_t t_39 = ((int64_t)v13 + (int64_t)3);
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)l_11, 0)) tn_panic(1, 9797894291, t_39, l_11);
int32_t t_40 = ((int32_t *)d_11)[t_39];
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)l_11, 0)) tn_panic(1, 9797894291, t_38, l_11);
((int32_t *)d_11)[t_38] = t_40;
}
continue;
}
int64_t t_41 = (((int64_t)v13 + (int64_t)10) + (int64_t)1);
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)l_11, 0)) tn_panic(1, 9797894295, t_41, l_11);
int32_t t_42 = ((int32_t *)d_11)[t_41];
if ((t_42 > 0)) {
int64_t t_43 = (((int64_t)v13 + (int64_t)10) + (int64_t)1);
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)l_11, 0)) tn_panic(1, 9797894296, t_43, l_11);
int32_t t_44 = ((int32_t *)d_11)[t_43];
S_real_Float t_45 = f_ratio_real_n(v8, ((int64_t)((int64_t)t_44)), INT64_C(1000));
v14 = t_45;
int64_t t_46 = ((int64_t)v13 + (int64_t)10);
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)l_11, 0)) tn_panic(1, 9797894297, t_46, l_11);
int32_t t_47 = ((int32_t *)d_11)[t_46];
S_real_Float t_48 = f_way_x_real_Float_(t_47, v8);
S_real_Float t_49 = f___real_n_7(t_48, v14);
S_real_Float t_50 = f___real_n_7(t_49, v9);
int64_t t_51 = ((int64_t)v13 + (int64_t)10);
if (__builtin_expect((uint64_t)t_51 >= (uint64_t)l_11, 0)) tn_panic(1, 9797894297, t_51, l_11);
int32_t t_52 = ((int32_t *)d_11)[t_51];
S_real_Float t_53 = f_way_z_real_Float_(t_52, v8);
S_real_Float t_54 = f___real_n_7(t_53, v14);
S_real_Float t_55 = f___real_n_7(t_54, v9);
tn_ks = ks; tn_ksd = 0;
f__go_real_Float__hero_duel(v0, v12, t_50, t_55, v8);
}
int64_t t_56 = (((int64_t)v13 + (int64_t)10) + (int64_t)3);
if (__builtin_expect((uint64_t)t_56 >= (uint64_t)l_11, 0)) tn_panic(1, 9797894299, t_56, l_11);
int32_t t_57 = ((int32_t *)d_11)[t_56];
uint8_t t_58 = (t_57 != 3);
if (!t_58) {
int64_t t_59 = ((int64_t)v13 + (int64_t)5);
if (__builtin_expect((uint64_t)t_59 >= (uint64_t)l_11, 0)) tn_panic(1, 9797894299, t_59, l_11);
int32_t t_60 = ((int32_t *)d_11)[t_59];
t_58 = (t_60 != 0);
}
if (t_58) {
continue;
}
int32_t t_61; if (__builtin_expect(__builtin_add_overflow(v4, v11, &t_61), 0)) tn_panic(217, 9797894300, 0, 0);
int32_t t_62; if (__builtin_expect(__builtin_mul_overflow(t_61, 4, &t_62), 0)) tn_panic(217, 9797894300, 0, 0);
v15 = t_62;
int64_t t_63 = (int64_t)v15;
int64_t t_64 = (((int64_t)v12 * (int64_t)4) + (int64_t)0);
if (__builtin_expect((uint64_t)t_64 >= (uint64_t)l_12, 0)) tn_panic(1, 9797894301, t_64, l_12);
S_real_Float t_65 = ((S_real_Float *)d_12)[t_64];
if (__builtin_expect((uint64_t)t_63 >= (uint64_t)l_13, 0)) tn_panic(1, 9797894301, t_63, l_13);
((S_real_Float *)d_13)[t_63] = t_65;
int32_t t_66; if (__builtin_expect(__builtin_add_overflow(v15, 1, &t_66), 0)) tn_panic(217, 9797894302, 0, 0);
int64_t t_67 = (int64_t)t_66;
int64_t t_68 = (((int64_t)v12 * (int64_t)4) + (int64_t)1);
if (__builtin_expect((uint64_t)t_68 >= (uint64_t)l_12, 0)) tn_panic(1, 9797894302, t_68, l_12);
S_real_Float t_69 = ((S_real_Float *)d_12)[t_68];
if (__builtin_expect((uint64_t)t_67 >= (uint64_t)l_13, 0)) tn_panic(1, 9797894302, t_67, l_13);
((S_real_Float *)d_13)[t_67] = t_69;
int32_t t_70; if (__builtin_expect(__builtin_add_overflow(v15, 2, &t_70), 0)) tn_panic(217, 9797894303, 0, 0);
int64_t t_71 = (int64_t)t_70;
int64_t t_72 = (((int64_t)v13 + (int64_t)10) + (int64_t)2);
if (__builtin_expect((uint64_t)t_72 >= (uint64_t)l_11, 0)) tn_panic(1, 9797894303, t_72, l_11);
int32_t t_73 = ((int32_t *)d_11)[t_72];
S_real_Float t_74 = f_way_x_real_Float_(t_73, v8);
S_real_Float t_75 = f___real_n_7(t_74, v10);
if (__builtin_expect((uint64_t)t_71 >= (uint64_t)l_13, 0)) tn_panic(1, 9797894303, t_71, l_13);
((S_real_Float *)d_13)[t_71] = t_75;
int32_t t_76; if (__builtin_expect(__builtin_add_overflow(v15, 3, &t_76), 0)) tn_panic(217, 9797894304, 0, 0);
int64_t t_77 = (int64_t)t_76;
int64_t t_78 = (((int64_t)v13 + (int64_t)10) + (int64_t)2);
if (__builtin_expect((uint64_t)t_78 >= (uint64_t)l_11, 0)) tn_panic(1, 9797894304, t_78, l_11);
int32_t t_79 = ((int32_t *)d_11)[t_78];
S_real_Float t_80 = f_way_z_real_Float_(t_79, v8);
S_real_Float t_81 = f___real_n_7(t_80, v10);
if (__builtin_expect((uint64_t)t_77 >= (uint64_t)l_13, 0)) tn_panic(1, 9797894304, t_77, l_13);
((S_real_Float *)d_13)[t_77] = t_81;
int64_t t_82 = ((int64_t)v15 + (int64_t)0);
int64_t t_83 = ((int64_t)v13 + (int64_t)0);
if (__builtin_expect((uint64_t)t_83 >= (uint64_t)l_11, 0)) tn_panic(1, 9797894305, t_83, l_11);
int32_t t_84 = ((int32_t *)d_11)[t_83];
if (__builtin_expect((uint64_t)t_82 >= (uint64_t)l_14, 0)) tn_panic(1, 9797894305, t_82, l_14);
((int32_t *)d_14)[t_82] = t_84;
int32_t t_85; if (__builtin_expect(__builtin_add_overflow(v15, 1, &t_85), 0)) tn_panic(217, 9797894306, 0, 0);
int64_t t_86 = (int64_t)t_85;
int64_t t_87 = ((int64_t)v13 + (int64_t)1);
if (__builtin_expect((uint64_t)t_87 >= (uint64_t)l_11, 0)) tn_panic(1, 9797894306, t_87, l_11);
int32_t t_88 = ((int32_t *)d_11)[t_87];
if (__builtin_expect((uint64_t)t_86 >= (uint64_t)l_14, 0)) tn_panic(1, 9797894306, t_86, l_14);
((int32_t *)d_14)[t_86] = t_88;
int32_t t_89; if (__builtin_expect(__builtin_add_overflow(v15, 2, &t_89), 0)) tn_panic(217, 9797894307, 0, 0);
int64_t t_90 = (int64_t)t_89;
if (__builtin_expect((uint64_t)t_90 >= (uint64_t)l_14, 0)) tn_panic(1, 9797894307, t_90, l_14);
((int32_t *)d_14)[t_90] = v7;
int32_t t_91; if (__builtin_expect(__builtin_add_overflow(v15, 3, &t_91), 0)) tn_panic(217, 9797894308, 0, 0);
int64_t t_92 = (int64_t)t_91;
if (__builtin_expect((uint64_t)t_92 >= (uint64_t)l_14, 0)) tn_panic(1, 9797894308, t_92, l_14);
((int32_t *)d_14)[t_92] = (-1);
int64_t t_93 = ((int64_t)v13 + (int64_t)5);
if (__builtin_expect((uint64_t)t_93 >= (uint64_t)l_11, 0)) tn_panic(1, 9797894309, t_93, l_11);
((int32_t *)d_11)[t_93] = (v7 / 5);
int32_t t_94; if (__builtin_expect(__builtin_add_overflow(v11, 1, &t_94), 0)) tn_panic(217, 9797894310, 0, 0);
v11 = t_94;
}

}

S_real_Float t_95 = f_whole_real_n(v8, INT64_C(1));
v16 = t_95;
int32_t t_96 = v4;
int64_t l_97 = v2->len; void *d_97 = (void *)v2->p;
int64_t l_98 = v3->len; void *d_98 = (void *)v3->p;
int64_t l_99 = v1->len; void *d_99 = (void *)v1->p;
{
for (v17 = 0; v17 < t_96; v17++) { 
int32_t t_100; if (__builtin_expect(__builtin_mul_overflow(v17, 4, &t_100), 0)) tn_panic(217, 9797894314, 0, 0);
v18 = t_100;
int64_t t_101 = (int64_t)v18;
int64_t t_102 = (int64_t)v18;
if (__builtin_expect((uint64_t)t_102 >= (uint64_t)l_97, 0)) tn_panic(1, 9797894315, t_102, l_97);
S_real_Float t_103 = ((S_real_Float *)d_97)[t_102];
int32_t t_104; if (__builtin_expect(__builtin_add_overflow(v18, 2, &t_104), 0)) tn_panic(217, 9797894315, 0, 0);
int64_t t_105 = (int64_t)t_104;
if (__builtin_expect((uint64_t)t_105 >= (uint64_t)l_97, 0)) tn_panic(1, 9797894315, t_105, l_97);
S_real_Float t_106 = ((S_real_Float *)d_97)[t_105];
S_real_Float t_107 = f___real_n_5(t_103, t_106);
if (__builtin_expect((uint64_t)t_101 >= (uint64_t)l_97, 0)) tn_panic(1, 9797894315, t_101, l_97);
((S_real_Float *)d_97)[t_101] = t_107;
int32_t t_108; if (__builtin_expect(__builtin_add_overflow(v18, 1, &t_108), 0)) tn_panic(217, 9797894316, 0, 0);
int64_t t_109 = (int64_t)t_108;
int32_t t_110; if (__builtin_expect(__builtin_add_overflow(v18, 1, &t_110), 0)) tn_panic(217, 9797894316, 0, 0);
int64_t t_111 = (int64_t)t_110;
if (__builtin_expect((uint64_t)t_111 >= (uint64_t)l_97, 0)) tn_panic(1, 9797894316, t_111, l_97);
S_real_Float t_112 = ((S_real_Float *)d_97)[t_111];
int32_t t_113; if (__builtin_expect(__builtin_add_overflow(v18, 3, &t_113), 0)) tn_panic(217, 9797894316, 0, 0);
int64_t t_114 = (int64_t)t_113;
if (__builtin_expect((uint64_t)t_114 >= (uint64_t)l_97, 0)) tn_panic(1, 9797894316, t_114, l_97);
S_real_Float t_115 = ((S_real_Float *)d_97)[t_114];
S_real_Float t_116 = f___real_n_5(t_112, t_115);
if (__builtin_expect((uint64_t)t_109 >= (uint64_t)l_97, 0)) tn_panic(1, 9797894316, t_109, l_97);
((S_real_Float *)d_97)[t_109] = t_116;
int32_t t_117; if (__builtin_expect(__builtin_add_overflow(v18, 2, &t_117), 0)) tn_panic(217, 9797894317, 0, 0);
int64_t t_118 = (int64_t)t_117;
if (__builtin_expect((uint64_t)t_118 >= (uint64_t)l_98, 0)) tn_panic(1, 9797894317, t_118, l_98);
int32_t t_119 = ((int32_t *)d_98)[t_118];
int32_t t_120; if (__builtin_expect(__builtin_sub_overflow(t_119, 1, &t_120), 0)) tn_panic(217, 9797894317, 0, 0);
((int32_t *)d_98)[t_118] = t_120;
int32_t t_121; if (__builtin_expect(__builtin_add_overflow(v18, 3, &t_121), 0)) tn_panic(217, 9797894318, 0, 0);
int64_t t_122 = (int64_t)t_121;
if (__builtin_expect((uint64_t)t_122 >= (uint64_t)l_98, 0)) tn_panic(1, 9797894318, t_122, l_98);
((int32_t *)d_98)[t_122] = (-1);
int32_t t_123; if (__builtin_expect(__builtin_add_overflow(v18, 2, &t_123), 0)) tn_panic(217, 9797894319, 0, 0);
int64_t t_124 = (int64_t)t_123;
if (__builtin_expect((uint64_t)t_124 >= (uint64_t)l_98, 0)) tn_panic(1, 9797894319, t_124, l_98);
int32_t t_125 = ((int32_t *)d_98)[t_124];
if ((t_125 <= 0)) {
continue;
}
int64_t t_126 = (int64_t)v18;
if (__builtin_expect((uint64_t)t_126 >= (uint64_t)l_97, 0)) tn_panic(1, 9797894320, t_126, l_97);
S_real_Float t_127 = ((S_real_Float *)d_97)[t_126];
int32_t t_128; if (__builtin_expect(__builtin_add_overflow(v18, 1, &t_128), 0)) tn_panic(217, 9797894320, 0, 0);
int64_t t_129 = (int64_t)t_128;
if (__builtin_expect((uint64_t)t_129 >= (uint64_t)l_97, 0)) tn_panic(1, 9797894320, t_129, l_97);
S_real_Float t_130 = ((S_real_Float *)d_97)[t_129];
int32_t t_131; if (__builtin_expect(__builtin_add_overflow(v18, 1, &t_131), 0)) tn_panic(217, 9797894320, 0, 0);
int64_t t_132 = (int64_t)t_131;
if (__builtin_expect((uint64_t)t_132 >= (uint64_t)l_98, 0)) tn_panic(1, 9797894320, t_132, l_98);
int32_t t_133 = ((int32_t *)d_98)[t_132];
int32_t t_134 = f__hit_real_Float_(v0, v1, t_127, t_130, v16, t_133);
v19 = t_134;
if ((v19 < 0)) {
continue;
}
int32_t t_135; if (__builtin_expect(__builtin_add_overflow(v18, 2, &t_135), 0)) tn_panic(217, 9797894322, 0, 0);
int64_t t_136 = (int64_t)t_135;
if (__builtin_expect((uint64_t)t_136 >= (uint64_t)l_98, 0)) tn_panic(1, 9797894322, t_136, l_98);
((int32_t *)d_98)[t_136] = 0;
int32_t t_137; if (__builtin_expect(__builtin_mul_overflow(v19, 14, &t_137), 0)) tn_panic(217, 9797894323, 0, 0);
v20 = t_137;
int64_t t_138 = ((int64_t)v18 + (int64_t)0);
if (__builtin_expect((uint64_t)t_138 >= (uint64_t)l_98, 0)) tn_panic(1, 9797894324, t_138, l_98);
int32_t t_139 = ((int32_t *)d_98)[t_138];
int32_t t_140 = f__of_hero_duel(v1, t_139);
v21 = t_140;
int32_t t_141; if (__builtin_expect(__builtin_add_overflow(v20, 2, &t_141), 0)) tn_panic(217, 9797894325, 0, 0);
int64_t t_142 = (int64_t)t_141;
if (__builtin_expect((uint64_t)t_142 >= (uint64_t)l_99, 0)) tn_panic(1, 9797894325, t_142, l_99);
int32_t t_143 = ((int32_t *)d_99)[t_142];
int32_t t_144;
uint8_t t_145 = (v21 >= 0);
switch (t_145) {
case INT64_C(1):
{
int32_t t_146; if (__builtin_expect(__builtin_mul_overflow(v21, 14, &t_146), 0)) tn_panic(217, 9797894325, 0, 0);
int32_t t_147; if (__builtin_expect(__builtin_add_overflow(t_146, 4, &t_147), 0)) tn_panic(217, 9797894325, 0, 0);
int64_t t_148 = (int64_t)t_147;
if (__builtin_expect((uint64_t)t_148 >= (uint64_t)l_99, 0)) tn_panic(1, 9797894325, t_148, l_99);
int32_t t_149 = ((int32_t *)d_99)[t_148];
t_144 = t_149;
break;
}
default: {
t_144 = 10;
break;
}
}
int32_t t_150; if (__builtin_expect(__builtin_sub_overflow(t_143, t_144, &t_150), 0)) tn_panic(217, 9797894325, 0, 0);
if (__builtin_expect((uint64_t)t_142 >= (uint64_t)l_99, 0)) tn_panic(1, 9797894325, t_142, l_99);
((int32_t *)d_99)[t_142] = t_150;
int32_t t_151; if (__builtin_expect(__builtin_add_overflow(v20, 2, &t_151), 0)) tn_panic(217, 9797894326, 0, 0);
int64_t t_152 = (int64_t)t_151;
if (__builtin_expect((uint64_t)t_152 >= (uint64_t)l_99, 0)) tn_panic(1, 9797894326, t_152, l_99);
int32_t t_153 = ((int32_t *)d_99)[t_152];
if ((t_153 > 0)) {
continue;
}
int32_t t_154; if (__builtin_expect(__builtin_add_overflow(v20, 2, &t_154), 0)) tn_panic(217, 9797894327, 0, 0);
int64_t t_155 = (int64_t)t_154;
if (__builtin_expect((uint64_t)t_155 >= (uint64_t)l_99, 0)) tn_panic(1, 9797894327, t_155, l_99);
((int32_t *)d_99)[t_155] = 0;
int32_t t_156; if (__builtin_expect(__builtin_add_overflow(v20, 9, &t_156), 0)) tn_panic(217, 9797894328, 0, 0);
int64_t t_157 = (int64_t)t_156;
if (__builtin_expect((uint64_t)t_157 >= (uint64_t)l_99, 0)) tn_panic(1, 9797894328, t_157, l_99);
int32_t t_158 = ((int32_t *)d_99)[t_157];
int32_t t_159; if (__builtin_expect(__builtin_add_overflow(t_158, 1, &t_159), 0)) tn_panic(217, 9797894328, 0, 0);
((int32_t *)d_99)[t_157] = t_159;
int32_t t_160; if (__builtin_expect(__builtin_add_overflow(v20, 6, &t_160), 0)) tn_panic(217, 9797894329, 0, 0);
int64_t t_161 = (int64_t)t_160;
int32_t t_162; if (__builtin_expect(__builtin_mul_overflow(v7, 2, &t_162), 0)) tn_panic(217, 9797894329, 0, 0);
if (__builtin_expect((uint64_t)t_161 >= (uint64_t)l_99, 0)) tn_panic(1, 9797894329, t_161, l_99);
((int32_t *)d_99)[t_161] = t_162;
if ((v21 >= 0)) {
int32_t t_163; if (__builtin_expect(__builtin_mul_overflow(v21, 14, &t_163), 0)) tn_panic(217, 9797894330, 0, 0);
int32_t t_164; if (__builtin_expect(__builtin_add_overflow(t_163, 8, &t_164), 0)) tn_panic(217, 9797894330, 0, 0);
int64_t t_165 = (int64_t)t_164;
if (__builtin_expect((uint64_t)t_165 >= (uint64_t)l_99, 0)) tn_panic(1, 9797894330, t_165, l_99);
int32_t t_166 = ((int32_t *)d_99)[t_165];
int32_t t_167; if (__builtin_expect(__builtin_add_overflow(t_166, 1, &t_167), 0)) tn_panic(217, 9797894330, 0, 0);
((int32_t *)d_99)[t_165] = t_167;
}
int32_t t_168; if (__builtin_expect(__builtin_add_overflow(v18, 3, &t_168), 0)) tn_panic(217, 9797894331, 0, 0);
int64_t t_169 = (int64_t)t_168;
int64_t t_170 = ((int64_t)v20 + (int64_t)0);
if (__builtin_expect((uint64_t)t_170 >= (uint64_t)l_99, 0)) tn_panic(1, 9797894331, t_170, l_99);
int32_t t_171 = ((int32_t *)d_99)[t_170];
if (__builtin_expect((uint64_t)t_169 >= (uint64_t)l_98, 0)) tn_panic(1, 9797894331, t_169, l_98);
((int32_t *)d_98)[t_169] = t_171;
}

}

return v11;
}
static inline int32_t f_think_real_Float__hero_duel(tn_arr * v0, tn_arr * v1, int32_t v2, uint64_t v3, tn_arr * v4, tn_arr * v5) {
int32_t v6;
float v7;
uint8_t v8;
float v9;
float v10;
float v11;
int32_t v12;
int32_t v13;
float v14;
float v15;
float v16;
int64_t v17;
v6 = 0;
int64_t t_1 = (int64_t)0;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 9797894357, t_1, v0->len);
uint64_t t_2 = ((S_hero_duel_DuelThumbs *)v0->p)[t_1].f0;
if ((v3 >= t_2)) {
int64_t t_3 = f_below_chances(v1, INT64_C(3600));
v7 = ((((float)t_3) / (3600.0f)) * (6.2831855f));
int64_t t_4 = f_below_chances(v1, INT64_C(5));
v8 = (t_4 == INT64_C(0));
int64_t t_5 = (int64_t)0;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v0->len, 0)) tn_panic(1, 9797894360, t_5, v0->len);
float t_6;
uint8_t t_7 = v8;
switch (t_7) {
case INT64_C(1):
{
t_6 = (0.0f);
break;
}
default: {
t_6 = (f_cos2f(v7));
break;
}
}
((S_hero_duel_DuelThumbs *)v0->p)[t_5].f3 = t_6;
int64_t t_8 = (int64_t)0;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v0->len, 0)) tn_panic(1, 9797894361, t_8, v0->len);
float t_9;
uint8_t t_10 = v8;
switch (t_10) {
case INT64_C(1):
{
t_9 = (0.0f);
break;
}
default: {
t_9 = (f_sin2f(v7));
break;
}
}
((S_hero_duel_DuelThumbs *)v0->p)[t_8].f4 = t_9;
int64_t t_11 = (int64_t)0;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v0->len, 0)) tn_panic(1, 9797894362, t_11, v0->len);
int64_t t_12 = f_below_chances(v1, INT64_C(1200));
((S_hero_duel_DuelThumbs *)v0->p)[t_11].f0 = ((v3 + UINT64_C(300)) + ((uint64_t)t_12));
int64_t t_13 = f_below_chances(v1, INT64_C(6));
if ((t_13 == INT64_C(0))) {
v6 = 1;
}
}
int64_t t_14 = (int64_t)0;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v0->len, 0)) tn_panic(1, 9797894365, t_14, v0->len);
uint64_t t_15 = ((S_hero_duel_DuelThumbs *)v0->p)[t_14].f1;
if ((v3 < t_15)) {
return v6;
}
int64_t t_16 = (int64_t)0;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v0->len, 0)) tn_panic(1, 9797894366, t_16, v0->len);
((S_hero_duel_DuelThumbs *)v0->p)[t_16].f1 = (v3 + UINT64_C(50));
v9 = (0.0f);
v10 = (0.0f);
v11 = (1000000000.0f);
int32_t t_17 = f__of_hero_duel(v5, v2);
v12 = t_17;
if ((v12 >= 0)) {
int32_t t_18 = v5->len;
int32_t t_19 = (t_18 / 14);
int64_t l_20 = v5->len; void *d_20 = (void *)v5->p;
int64_t l_21 = v4->len; void *d_21 = (void *)v4->p;
int64_t t_22 = INT64_C(0) * 14;
int64_t t_23 = 1;
int64_t t_24 = t_22 + t_23;
int64_t t_25 = INT64_C(0) * 4;
int64_t t_26 = 0;
int64_t t_27 = t_25 + t_26;
int64_t t_28 = INT64_C(0) * 4;
int64_t t_29 = 1;
int64_t t_30 = t_28 + t_29;
if (__builtin_expect_with_probability(tn_fits(t_24, (int64_t)(0) * 14, ((int64_t)(t_19) - 1) * 14 + 1, l_20) && tn_fits(t_27, (int64_t)(0) * 4, ((int64_t)(t_19) - 1) * 4 + 1, l_21) && tn_fits(t_30, (int64_t)(0) * 4, ((int64_t)(t_19) - 1) * 4 + 1, l_21), 1, 1.0)) {
for (v13 = 0; v13 < t_19; v13++) { 
int32_t t_31 = ((int32_t *)d_20)[(((int64_t)v13 * (int64_t)14) + (int64_t)1)];
int32_t t_32; if (__builtin_expect(__builtin_mul_overflow(v12, 14, &t_32), 0)) tn_panic(217, 9797894373, 0, 0);
int32_t t_33; if (__builtin_expect(__builtin_add_overflow(t_32, 1, &t_33), 0)) tn_panic(217, 9797894373, 0, 0);
int64_t t_34 = (int64_t)t_33;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)l_20, 0)) tn_panic(1, 9797894373, t_34, l_20);
int32_t t_35 = ((int32_t *)d_20)[t_34];
uint8_t t_36 = (t_31 == t_35);
if (!t_36) {
int64_t t_37 = (((int64_t)v13 * (int64_t)14) + (int64_t)6);
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)l_20, 0)) tn_panic(1, 9797894373, t_37, l_20);
int32_t t_38 = ((int32_t *)d_20)[t_37];
t_36 = (t_38 != 0);
}
if (t_36) {
continue;
}
S_real_Float t_39 = ((S_real_Float *)d_21)[(((int64_t)v13 * (int64_t)4) + (int64_t)0)];
int32_t t_40; if (__builtin_expect(__builtin_mul_overflow(v12, 4, &t_40), 0)) tn_panic(217, 9797894374, 0, 0);
int64_t t_41 = ((int64_t)t_40 + (int64_t)0);
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)l_21, 0)) tn_panic(1, 9797894374, t_41, l_21);
S_real_Float t_42 = ((S_real_Float *)d_21)[t_41];
S_real_Float t_43 = f___real_n_6(t_39, t_42);
double t_44 = f_float_real_n(t_43);
v14 = ((float)t_44);
S_real_Float t_45 = ((S_real_Float *)d_21)[(((int64_t)v13 * (int64_t)4) + (int64_t)1)];
int32_t t_46; if (__builtin_expect(__builtin_mul_overflow(v12, 4, &t_46), 0)) tn_panic(217, 9797894375, 0, 0);
int32_t t_47; if (__builtin_expect(__builtin_add_overflow(t_46, 1, &t_47), 0)) tn_panic(217, 9797894375, 0, 0);
int64_t t_48 = (int64_t)t_47;
if (__builtin_expect((uint64_t)t_48 >= (uint64_t)l_21, 0)) tn_panic(1, 9797894375, t_48, l_21);
S_real_Float t_49 = ((S_real_Float *)d_21)[t_48];
S_real_Float t_50 = f___real_n_6(t_45, t_49);
double t_51 = f_float_real_n(t_50);
v15 = ((float)t_51);
v16 = ((v14 * v14) + (v15 * v15));
if (((uint8_t)tn_lt_f32(v16, v11))) {
v11 = v16;
v9 = v14;
v10 = v15;
}
}
} else {
for (v13 = 0; v13 < t_19; v13++) { 
int64_t t_52 = (((int64_t)v13 * (int64_t)14) + (int64_t)1);
if (__builtin_expect((uint64_t)t_52 >= (uint64_t)l_20, 0)) tn_panic(1, 9797894373, t_52, l_20);
int32_t t_53 = ((int32_t *)d_20)[t_52];
int32_t t_54; if (__builtin_expect(__builtin_mul_overflow(v12, 14, &t_54), 0)) tn_panic(217, 9797894373, 0, 0);
int32_t t_55; if (__builtin_expect(__builtin_add_overflow(t_54, 1, &t_55), 0)) tn_panic(217, 9797894373, 0, 0);
int64_t t_56 = (int64_t)t_55;
if (__builtin_expect((uint64_t)t_56 >= (uint64_t)l_20, 0)) tn_panic(1, 9797894373, t_56, l_20);
int32_t t_57 = ((int32_t *)d_20)[t_56];
uint8_t t_58 = (t_53 == t_57);
if (!t_58) {
int64_t t_59 = (((int64_t)v13 * (int64_t)14) + (int64_t)6);
if (__builtin_expect((uint64_t)t_59 >= (uint64_t)l_20, 0)) tn_panic(1, 9797894373, t_59, l_20);
int32_t t_60 = ((int32_t *)d_20)[t_59];
t_58 = (t_60 != 0);
}
if (t_58) {
continue;
}
int64_t t_61 = (((int64_t)v13 * (int64_t)4) + (int64_t)0);
if (__builtin_expect((uint64_t)t_61 >= (uint64_t)l_21, 0)) tn_panic(1, 9797894374, t_61, l_21);
S_real_Float t_62 = ((S_real_Float *)d_21)[t_61];
int32_t t_63; if (__builtin_expect(__builtin_mul_overflow(v12, 4, &t_63), 0)) tn_panic(217, 9797894374, 0, 0);
int64_t t_64 = ((int64_t)t_63 + (int64_t)0);
if (__builtin_expect((uint64_t)t_64 >= (uint64_t)l_21, 0)) tn_panic(1, 9797894374, t_64, l_21);
S_real_Float t_65 = ((S_real_Float *)d_21)[t_64];
S_real_Float t_66 = f___real_n_6(t_62, t_65);
double t_67 = f_float_real_n(t_66);
v14 = ((float)t_67);
int64_t t_68 = (((int64_t)v13 * (int64_t)4) + (int64_t)1);
if (__builtin_expect((uint64_t)t_68 >= (uint64_t)l_21, 0)) tn_panic(1, 9797894375, t_68, l_21);
S_real_Float t_69 = ((S_real_Float *)d_21)[t_68];
int32_t t_70; if (__builtin_expect(__builtin_mul_overflow(v12, 4, &t_70), 0)) tn_panic(217, 9797894375, 0, 0);
int32_t t_71; if (__builtin_expect(__builtin_add_overflow(t_70, 1, &t_71), 0)) tn_panic(217, 9797894375, 0, 0);
int64_t t_72 = (int64_t)t_71;
if (__builtin_expect((uint64_t)t_72 >= (uint64_t)l_21, 0)) tn_panic(1, 9797894375, t_72, l_21);
S_real_Float t_73 = ((S_real_Float *)d_21)[t_72];
S_real_Float t_74 = f___real_n_6(t_69, t_73);
double t_75 = f_float_real_n(t_74);
v15 = ((float)t_75);
v16 = ((v14 * v14) + (v15 * v15));
if (((uint8_t)tn_lt_f32(v16, v11))) {
v11 = v16;
v9 = v14;
v10 = v15;
}
}

}

}
int64_t t_76 = (int64_t)0;
if (__builtin_expect((uint64_t)t_76 >= (uint64_t)v0->len, 0)) tn_panic(1, 9797894384, t_76, v0->len);
float t_77 = ((S_hero_duel_DuelThumbs *)v0->p)[t_76].f3;
int64_t t_78 = (int64_t)0;
if (__builtin_expect((uint64_t)t_78 >= (uint64_t)v0->len, 0)) tn_panic(1, 9797894384, t_78, v0->len);
float t_79 = ((S_hero_duel_DuelThumbs *)v0->p)[t_78].f4;
S_hero_input_HeroStick t_80 = f_stick(t_77, t_79, v9, v10, (v11 < (144.0f)), 45, 1, (0.05f));
int64_t t_81 = f_pack_hero_input(t_80);
v17 = t_81;
int64_t t_82 = (int64_t)0;
if (__builtin_expect((uint64_t)t_82 >= (uint64_t)v0->len, 0)) tn_panic(1, 9797894385, t_82, v0->len);
int64_t t_83 = ((S_hero_duel_DuelThumbs *)v0->p)[t_82].f2;
if ((v17 == t_83)) {
return v6;
}
int64_t t_84 = (int64_t)0;
if (__builtin_expect((uint64_t)t_84 >= (uint64_t)v0->len, 0)) tn_panic(1, 9797894386, t_84, v0->len);
((S_hero_duel_DuelThumbs *)v0->p)[t_84].f2 = v17;
return (v6 | 2);
}
static inline float f_clamp_f32_(float v0, float v1, float v2) {
if (((uint8_t)tn_lt_f32(v0, v1))) {
return v1;
}
if (((uint8_t)tn_lt_f32(v2, v0))) {
return v2;
}
return v0;
}
static inline int32_t f_clamp_int_(int32_t v0, int32_t v1, int32_t v2) {
if ((v0 < v1)) {
return v1;
}
if ((v0 > v2)) {
return v2;
}
return v0;
}
static inline S_real_Fix f_way_x_real_Fix_(int32_t v0, S_real_Fix v1) {
S_real_Fix t_1 = f_from_steps_real(v1, ((int64_t)(((int64_t)v0) & INT64_C(65535))));
S_real_Fix t_2 = f_sine_real(t_1);
return t_2;
}
static inline S_real_Fix f_way_z_real_Fix_(int32_t v0, S_real_Fix v1) {
S_real_Fix t_1 = f_from_steps_real(v1, ((int64_t)(((int64_t)v0) & INT64_C(65535))));
S_real_Fix t_2 = f_cosine_real(t_1);
return t_2;
}
static void f__go_real_Fix__hero_duel(tn_arr * v0, int32_t v1, S_real_Fix v2, S_real_Fix v3, S_real_Fix v4) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1; if (__builtin_expect(__builtin_mul_overflow(v1, 4, &t_1), 0)) tn_panic(217, 9797894225, 0, 0);
int64_t t_2 = ((int64_t)t_1 + (int64_t)0);
int32_t t_3; if (__builtin_expect(__builtin_mul_overflow(v1, 4, &t_3), 0)) tn_panic(217, 9797894225, 0, 0);
int64_t t_4 = ((int64_t)t_3 + (int64_t)0);
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 9797894225, t_4, v0->len);
S_real_Fix t_5 = ((S_real_Fix *)v0->p)[t_4];
S_real_Fix t_6 = f___real(t_5, v2);
S_real_Fix t_7 = f__inside_real_Fix__hero_duel(t_6, v4);
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v0->len, 0)) tn_panic(1, 9797894225, t_2, v0->len);
((S_real_Fix *)v0->p)[t_2] = t_7;
int32_t t_8; if (__builtin_expect(__builtin_mul_overflow(v1, 4, &t_8), 0)) tn_panic(217, 9797894226, 0, 0);
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(t_8, 1, &t_9), 0)) tn_panic(217, 9797894226, 0, 0);
int64_t t_10 = (int64_t)t_9;
int32_t t_11; if (__builtin_expect(__builtin_mul_overflow(v1, 4, &t_11), 0)) tn_panic(217, 9797894226, 0, 0);
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(t_11, 1, &t_12), 0)) tn_panic(217, 9797894226, 0, 0);
int64_t t_13 = (int64_t)t_12;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v0->len, 0)) tn_panic(1, 9797894226, t_13, v0->len);
S_real_Fix t_14 = ((S_real_Fix *)v0->p)[t_13];
S_real_Fix t_15 = f___real(t_14, v3);
S_real_Fix t_16 = f__inside_real_Fix__hero_duel(t_15, v4);
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v0->len, 0)) tn_panic(1, 9797894226, t_10, v0->len);
((S_real_Fix *)v0->p)[t_10] = t_16;
}
static inline int32_t f__hit_real_Fix_(tn_arr * v0, tn_arr * v1, S_real_Fix v2, S_real_Fix v3, S_real_Fix v4, int32_t v5) {
int32_t v6;
S_real_Fix v7;
S_real_Fix v8;
int32_t t_1 = v1->len;
int32_t t_2 = (t_1 / 14);
int64_t l_3 = v1->len; void *d_3 = (void *)v1->p;
int64_t l_4 = v0->len; void *d_4 = (void *)v0->p;
int64_t t_5 = INT64_C(0) * 14;
int64_t t_6 = 1;
int64_t t_7 = t_5 + t_6;
int64_t t_8 = INT64_C(0) * 4;
int64_t t_9 = 0;
int64_t t_10 = t_8 + t_9;
int64_t t_11 = INT64_C(0) * 4;
int64_t t_12 = 1;
int64_t t_13 = t_11 + t_12;
if (__builtin_expect_with_probability(tn_fits(t_7, (int64_t)(0) * 14, ((int64_t)(t_2) - 1) * 14 + 1, l_3) && tn_fits(t_10, (int64_t)(0) * 4, ((int64_t)(t_2) - 1) * 4 + 1, l_4) && tn_fits(t_13, (int64_t)(0) * 4, ((int64_t)(t_2) - 1) * 4 + 1, l_4), 1, 1.0)) {
for (v6 = 0; v6 < t_2; v6++) { 
int32_t t_14 = ((int32_t *)d_3)[(((int64_t)v6 * (int64_t)14) + (int64_t)1)];
uint8_t t_15 = (t_14 == v5);
if (!t_15) {
int64_t t_16 = (((int64_t)v6 * (int64_t)14) + (int64_t)6);
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)l_3, 0)) tn_panic(1, 9797894260, t_16, l_3);
int32_t t_17 = ((int32_t *)d_3)[t_16];
t_15 = (t_17 != 0);
}
if (t_15) {
continue;
}
S_real_Fix t_18 = ((S_real_Fix *)d_4)[(((int64_t)v6 * (int64_t)4) + (int64_t)0)];
S_real_Fix t_19 = f___real_n(t_18, v2);
v7 = t_19;
S_real_Fix t_20 = ((S_real_Fix *)d_4)[(((int64_t)v6 * (int64_t)4) + (int64_t)1)];
S_real_Fix t_21 = f___real_n(t_20, v3);
v8 = t_21;
S_real_Fix t_22 = f___real_n_2(v7, v7);
S_real_Fix t_23 = f___real_n_2(v8, v8);
S_real_Fix t_24 = f___real(t_22, t_23);
uint8_t t_25 = f___real_n_4(v4, t_24);
if ((!t_25)) {
return v6;
}
}
} else {
for (v6 = 0; v6 < t_2; v6++) { 
int64_t t_26 = (((int64_t)v6 * (int64_t)14) + (int64_t)1);
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)l_3, 0)) tn_panic(1, 9797894260, t_26, l_3);
int32_t t_27 = ((int32_t *)d_3)[t_26];
uint8_t t_28 = (t_27 == v5);
if (!t_28) {
int64_t t_29 = (((int64_t)v6 * (int64_t)14) + (int64_t)6);
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)l_3, 0)) tn_panic(1, 9797894260, t_29, l_3);
int32_t t_30 = ((int32_t *)d_3)[t_29];
t_28 = (t_30 != 0);
}
if (t_28) {
continue;
}
int64_t t_31 = (((int64_t)v6 * (int64_t)4) + (int64_t)0);
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)l_4, 0)) tn_panic(1, 9797894261, t_31, l_4);
S_real_Fix t_32 = ((S_real_Fix *)d_4)[t_31];
S_real_Fix t_33 = f___real_n(t_32, v2);
v7 = t_33;
int64_t t_34 = (((int64_t)v6 * (int64_t)4) + (int64_t)1);
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)l_4, 0)) tn_panic(1, 9797894262, t_34, l_4);
S_real_Fix t_35 = ((S_real_Fix *)d_4)[t_34];
S_real_Fix t_36 = f___real_n(t_35, v3);
v8 = t_36;
S_real_Fix t_37 = f___real_n_2(v7, v7);
S_real_Fix t_38 = f___real_n_2(v8, v8);
S_real_Fix t_39 = f___real(t_37, t_38);
uint8_t t_40 = f___real_n_4(v4, t_39);
if ((!t_40)) {
return v6;
}
}

}

return (-1);
}
static inline S_real_Float f_way_x_real_Float_(int32_t v0, S_real_Float v1) {
S_real_Float t_1 = f_from_steps_real_n(v1, ((int64_t)(((int64_t)v0) & INT64_C(65535))));
S_real_Float t_2 = f_sine_real_n(t_1);
return t_2;
}
static inline S_real_Float f_way_z_real_Float_(int32_t v0, S_real_Float v1) {
S_real_Float t_1 = f_from_steps_real_n(v1, ((int64_t)(((int64_t)v0) & INT64_C(65535))));
S_real_Float t_2 = f_cosine_real_n(t_1);
return t_2;
}
static void f__go_real_Float__hero_duel(tn_arr * v0, int32_t v1, S_real_Float v2, S_real_Float v3, S_real_Float v4) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1; if (__builtin_expect(__builtin_mul_overflow(v1, 4, &t_1), 0)) tn_panic(217, 9797894225, 0, 0);
int64_t t_2 = ((int64_t)t_1 + (int64_t)0);
int32_t t_3; if (__builtin_expect(__builtin_mul_overflow(v1, 4, &t_3), 0)) tn_panic(217, 9797894225, 0, 0);
int64_t t_4 = ((int64_t)t_3 + (int64_t)0);
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 9797894225, t_4, v0->len);
S_real_Float t_5 = ((S_real_Float *)v0->p)[t_4];
S_real_Float t_6 = f___real_n_5(t_5, v2);
S_real_Float t_7 = f__inside_real_Float__hero_duel(t_6, v4);
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v0->len, 0)) tn_panic(1, 9797894225, t_2, v0->len);
((S_real_Float *)v0->p)[t_2] = t_7;
int32_t t_8; if (__builtin_expect(__builtin_mul_overflow(v1, 4, &t_8), 0)) tn_panic(217, 9797894226, 0, 0);
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(t_8, 1, &t_9), 0)) tn_panic(217, 9797894226, 0, 0);
int64_t t_10 = (int64_t)t_9;
int32_t t_11; if (__builtin_expect(__builtin_mul_overflow(v1, 4, &t_11), 0)) tn_panic(217, 9797894226, 0, 0);
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(t_11, 1, &t_12), 0)) tn_panic(217, 9797894226, 0, 0);
int64_t t_13 = (int64_t)t_12;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v0->len, 0)) tn_panic(1, 9797894226, t_13, v0->len);
S_real_Float t_14 = ((S_real_Float *)v0->p)[t_13];
S_real_Float t_15 = f___real_n_5(t_14, v3);
S_real_Float t_16 = f__inside_real_Float__hero_duel(t_15, v4);
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v0->len, 0)) tn_panic(1, 9797894226, t_10, v0->len);
((S_real_Float *)v0->p)[t_10] = t_16;
}
static inline int32_t f__hit_real_Float_(tn_arr * v0, tn_arr * v1, S_real_Float v2, S_real_Float v3, S_real_Float v4, int32_t v5) {
int32_t v6;
S_real_Float v7;
S_real_Float v8;
int32_t t_1 = v1->len;
int32_t t_2 = (t_1 / 14);
int64_t l_3 = v1->len; void *d_3 = (void *)v1->p;
int64_t l_4 = v0->len; void *d_4 = (void *)v0->p;
int64_t t_5 = INT64_C(0) * 14;
int64_t t_6 = 1;
int64_t t_7 = t_5 + t_6;
int64_t t_8 = INT64_C(0) * 4;
int64_t t_9 = 0;
int64_t t_10 = t_8 + t_9;
int64_t t_11 = INT64_C(0) * 4;
int64_t t_12 = 1;
int64_t t_13 = t_11 + t_12;
if (__builtin_expect_with_probability(tn_fits(t_7, (int64_t)(0) * 14, ((int64_t)(t_2) - 1) * 14 + 1, l_3) && tn_fits(t_10, (int64_t)(0) * 4, ((int64_t)(t_2) - 1) * 4 + 1, l_4) && tn_fits(t_13, (int64_t)(0) * 4, ((int64_t)(t_2) - 1) * 4 + 1, l_4), 1, 1.0)) {
for (v6 = 0; v6 < t_2; v6++) { 
int32_t t_14 = ((int32_t *)d_3)[(((int64_t)v6 * (int64_t)14) + (int64_t)1)];
uint8_t t_15 = (t_14 == v5);
if (!t_15) {
int64_t t_16 = (((int64_t)v6 * (int64_t)14) + (int64_t)6);
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)l_3, 0)) tn_panic(1, 9797894260, t_16, l_3);
int32_t t_17 = ((int32_t *)d_3)[t_16];
t_15 = (t_17 != 0);
}
if (t_15) {
continue;
}
S_real_Float t_18 = ((S_real_Float *)d_4)[(((int64_t)v6 * (int64_t)4) + (int64_t)0)];
S_real_Float t_19 = f___real_n_6(t_18, v2);
v7 = t_19;
S_real_Float t_20 = ((S_real_Float *)d_4)[(((int64_t)v6 * (int64_t)4) + (int64_t)1)];
S_real_Float t_21 = f___real_n_6(t_20, v3);
v8 = t_21;
S_real_Float t_22 = f___real_n_7(v7, v7);
S_real_Float t_23 = f___real_n_7(v8, v8);
S_real_Float t_24 = f___real_n_5(t_22, t_23);
uint8_t t_25 = f___real_n_9(v4, t_24);
if ((!t_25)) {
return v6;
}
}
} else {
for (v6 = 0; v6 < t_2; v6++) { 
int64_t t_26 = (((int64_t)v6 * (int64_t)14) + (int64_t)1);
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)l_3, 0)) tn_panic(1, 9797894260, t_26, l_3);
int32_t t_27 = ((int32_t *)d_3)[t_26];
uint8_t t_28 = (t_27 == v5);
if (!t_28) {
int64_t t_29 = (((int64_t)v6 * (int64_t)14) + (int64_t)6);
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)l_3, 0)) tn_panic(1, 9797894260, t_29, l_3);
int32_t t_30 = ((int32_t *)d_3)[t_29];
t_28 = (t_30 != 0);
}
if (t_28) {
continue;
}
int64_t t_31 = (((int64_t)v6 * (int64_t)4) + (int64_t)0);
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)l_4, 0)) tn_panic(1, 9797894261, t_31, l_4);
S_real_Float t_32 = ((S_real_Float *)d_4)[t_31];
S_real_Float t_33 = f___real_n_6(t_32, v2);
v7 = t_33;
int64_t t_34 = (((int64_t)v6 * (int64_t)4) + (int64_t)1);
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)l_4, 0)) tn_panic(1, 9797894262, t_34, l_4);
S_real_Float t_35 = ((S_real_Float *)d_4)[t_34];
S_real_Float t_36 = f___real_n_6(t_35, v3);
v8 = t_36;
S_real_Float t_37 = f___real_n_7(v7, v7);
S_real_Float t_38 = f___real_n_7(v8, v8);
S_real_Float t_39 = f___real_n_5(t_37, t_38);
uint8_t t_40 = f___real_n_9(v4, t_39);
if ((!t_40)) {
return v6;
}
}

}

return (-1);
}
static inline S_real_Fix f__inside_real_Fix__hero_duel(S_real_Fix v0, S_real_Fix v1) {
S_real_Fix v2;
S_real_Fix t_1 = f_whole_real(v0, INT64_C(0));
v2 = t_1;
S_real_Fix t_2;
uint8_t t_3 = f___real_n_4(v0, v2);
uint8_t t_4 = t_3;
switch (t_4) {
case INT64_C(1):
{
t_2 = v2;
break;
}
default: {
S_real_Fix t_5;
uint8_t t_6 = f___real_n_4(v1, v0);
uint8_t t_7 = t_6;
switch (t_7) {
case INT64_C(1):
{
t_5 = v1;
break;
}
default: {
t_5 = v0;
break;
}
}
t_2 = t_5;
break;
}
}
return t_2;
}
static inline S_real_Float f__inside_real_Float__hero_duel(S_real_Float v0, S_real_Float v1) {
S_real_Float v2;
S_real_Float t_1 = f_whole_real_n(v0, INT64_C(0));
v2 = t_1;
S_real_Float t_2;
uint8_t t_3 = f___real_n_9(v0, v2);
uint8_t t_4 = t_3;
switch (t_4) {
case INT64_C(1):
{
t_2 = v2;
break;
}
default: {
S_real_Float t_5;
uint8_t t_6 = f___real_n_9(v1, v0);
uint8_t t_7 = t_6;
switch (t_7) {
case INT64_C(1):
{
t_5 = v1;
break;
}
default: {
t_5 = v0;
break;
}
}
t_2 = t_5;
break;
}
}
return t_2;
}
typedef struct Fix { int64_t raw; } Fix; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Fix) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(Fix) == 8);
FL_STATIC_ASSERT(offsetof(Fix, raw) == 0);
typedef struct Float { double v; } Float; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Float) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(Float) == 8);
FL_STATIC_ASSERT(offsetof(Float, v) == 0);
typedef struct TextSpot { int32_t kind; int32_t from; int32_t to; int32_t count; } TextSpot; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(TextSpot) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(TextSpot) == 4);
FL_STATIC_ASSERT(offsetof(TextSpot, kind) == 0);
FL_STATIC_ASSERT(offsetof(TextSpot, from) == 4);
FL_STATIC_ASSERT(offsetof(TextSpot, to) == 8);
FL_STATIC_ASSERT(offsetof(TextSpot, count) == 12);
typedef struct vec3 { float x; float y; float z; } vec3; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(vec3) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(vec3) == 4);
FL_STATIC_ASSERT(offsetof(vec3, x) == 0);
FL_STATIC_ASSERT(offsetof(vec3, y) == 4);
FL_STATIC_ASSERT(offsetof(vec3, z) == 8);
typedef struct PlaceHello { int32_t name; int32_t ticket; int32_t ticket_size; bool good; } PlaceHello; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PlaceHello) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(PlaceHello) == 4);
FL_STATIC_ASSERT(offsetof(PlaceHello, name) == 0);
FL_STATIC_ASSERT(offsetof(PlaceHello, ticket) == 4);
FL_STATIC_ASSERT(offsetof(PlaceHello, ticket_size) == 8);
FL_STATIC_ASSERT(offsetof(PlaceHello, good) == 12);
typedef struct PlaceReply { int32_t kind; int32_t reason; } PlaceReply; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PlaceReply) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(PlaceReply) == 4);
FL_STATIC_ASSERT(offsetof(PlaceReply, kind) == 0);
FL_STATIC_ASSERT(offsetof(PlaceReply, reason) == 4);
typedef struct PlaceSource { int32_t at; int32_t size; } PlaceSource; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PlaceSource) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(PlaceSource) == 4);
FL_STATIC_ASSERT(offsetof(PlaceSource, at) == 0);
FL_STATIC_ASSERT(offsetof(PlaceSource, size) == 4);
typedef struct PlaceBucket { double left; uint64_t at; } PlaceBucket; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PlaceBucket) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(PlaceBucket) == 8);
FL_STATIC_ASSERT(offsetof(PlaceBucket, left) == 0);
FL_STATIC_ASSERT(offsetof(PlaceBucket, at) == 8);
typedef struct PlaceTrip { uint64_t attempt_at; uint64_t snapshot_at; uint64_t snapshots; uint64_t retry_at; uint64_t suspended_at; uint64_t ping_at; uint64_t chance; uint32_t backoff; uint32_t attempts; uint32_t reconnects; uint32_t pings; uint32_t ping0; uint32_t ping1; uint32_t ping2; uint32_t ping3; uint32_t ping4; int32_t status; bool ever; bool was; } PlaceTrip; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PlaceTrip) == 104);
FL_STATIC_ASSERT(FL_ALIGNOF(PlaceTrip) == 8);
FL_STATIC_ASSERT(offsetof(PlaceTrip, attempt_at) == 0);
FL_STATIC_ASSERT(offsetof(PlaceTrip, snapshot_at) == 8);
FL_STATIC_ASSERT(offsetof(PlaceTrip, snapshots) == 16);
FL_STATIC_ASSERT(offsetof(PlaceTrip, retry_at) == 24);
FL_STATIC_ASSERT(offsetof(PlaceTrip, suspended_at) == 32);
FL_STATIC_ASSERT(offsetof(PlaceTrip, ping_at) == 40);
FL_STATIC_ASSERT(offsetof(PlaceTrip, chance) == 48);
FL_STATIC_ASSERT(offsetof(PlaceTrip, backoff) == 56);
FL_STATIC_ASSERT(offsetof(PlaceTrip, attempts) == 60);
FL_STATIC_ASSERT(offsetof(PlaceTrip, reconnects) == 64);
FL_STATIC_ASSERT(offsetof(PlaceTrip, pings) == 68);
FL_STATIC_ASSERT(offsetof(PlaceTrip, ping0) == 72);
FL_STATIC_ASSERT(offsetof(PlaceTrip, ping1) == 76);
FL_STATIC_ASSERT(offsetof(PlaceTrip, ping2) == 80);
FL_STATIC_ASSERT(offsetof(PlaceTrip, ping3) == 84);
FL_STATIC_ASSERT(offsetof(PlaceTrip, ping4) == 88);
FL_STATIC_ASSERT(offsetof(PlaceTrip, status) == 92);
FL_STATIC_ASSERT(offsetof(PlaceTrip, ever) == 96);
FL_STATIC_ASSERT(offsetof(PlaceTrip, was) == 97);
typedef struct PlacePatience { uint32_t unstable; uint32_t stale; uint32_t attempt; uint32_t backoff; uint32_t backoff_most; uint32_t resume; } PlacePatience; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PlacePatience) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(PlacePatience) == 4);
FL_STATIC_ASSERT(offsetof(PlacePatience, unstable) == 0);
FL_STATIC_ASSERT(offsetof(PlacePatience, stale) == 4);
FL_STATIC_ASSERT(offsetof(PlacePatience, attempt) == 8);
FL_STATIC_ASSERT(offsetof(PlacePatience, backoff) == 12);
FL_STATIC_ASSERT(offsetof(PlacePatience, backoff_most) == 16);
FL_STATIC_ASSERT(offsetof(PlacePatience, resume) == 20);
typedef struct PlaceSight { uint64_t snapshots; uint32_t ping; bool ready; bool connected; bool seated; } PlaceSight; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PlaceSight) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(PlaceSight) == 8);
FL_STATIC_ASSERT(offsetof(PlaceSight, snapshots) == 0);
FL_STATIC_ASSERT(offsetof(PlaceSight, ping) == 8);
FL_STATIC_ASSERT(offsetof(PlaceSight, ready) == 12);
FL_STATIC_ASSERT(offsetof(PlaceSight, connected) == 13);
FL_STATIC_ASSERT(offsetof(PlaceSight, seated) == 14);
typedef struct PlaceBot { uint64_t state; uint64_t step; uint64_t ticks; uint64_t aim_at; uint64_t spawn_at; float yaw; float wander; bool run; } PlaceBot; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PlaceBot) == 56);
FL_STATIC_ASSERT(FL_ALIGNOF(PlaceBot) == 8);
FL_STATIC_ASSERT(offsetof(PlaceBot, state) == 0);
FL_STATIC_ASSERT(offsetof(PlaceBot, step) == 8);
FL_STATIC_ASSERT(offsetof(PlaceBot, ticks) == 16);
FL_STATIC_ASSERT(offsetof(PlaceBot, aim_at) == 24);
FL_STATIC_ASSERT(offsetof(PlaceBot, spawn_at) == 32);
FL_STATIC_ASSERT(offsetof(PlaceBot, yaw) == 40);
FL_STATIC_ASSERT(offsetof(PlaceBot, wander) == 44);
FL_STATIC_ASSERT(offsetof(PlaceBot, run) == 48);
typedef struct PlaceBotMove { float yaw; bool run; bool jump; bool push; bool spawn; bool reached; } PlaceBotMove; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PlaceBotMove) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(PlaceBotMove) == 4);
FL_STATIC_ASSERT(offsetof(PlaceBotMove, yaw) == 0);
FL_STATIC_ASSERT(offsetof(PlaceBotMove, run) == 4);
FL_STATIC_ASSERT(offsetof(PlaceBotMove, jump) == 5);
FL_STATIC_ASSERT(offsetof(PlaceBotMove, push) == 6);
FL_STATIC_ASSERT(offsetof(PlaceBotMove, spawn) == 7);
FL_STATIC_ASSERT(offsetof(PlaceBotMove, reached) == 8);
typedef struct PlaceBotView { vec3 at; vec3 goal; bool has_goal; bool walks; bool push; bool jump; bool spawn; } PlaceBotView; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PlaceBotView) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(PlaceBotView) == 4);
FL_STATIC_ASSERT(offsetof(PlaceBotView, at) == 0);
FL_STATIC_ASSERT(offsetof(PlaceBotView, goal) == 12);
FL_STATIC_ASSERT(offsetof(PlaceBotView, has_goal) == 24);
FL_STATIC_ASSERT(offsetof(PlaceBotView, walks) == 25);
FL_STATIC_ASSERT(offsetof(PlaceBotView, push) == 26);
FL_STATIC_ASSERT(offsetof(PlaceBotView, jump) == 27);
FL_STATIC_ASSERT(offsetof(PlaceBotView, spawn) == 28);
typedef struct ScreenMark { int32_t kind; int32_t text; uint32_t color; uint32_t back; int32_t a; int32_t b; int32_t c; int32_t d; float x0; float y0; float x1; float y1; float x2; float y2; float w; float z; } ScreenMark; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ScreenMark) == 64);
FL_STATIC_ASSERT(FL_ALIGNOF(ScreenMark) == 4);
FL_STATIC_ASSERT(offsetof(ScreenMark, kind) == 0);
FL_STATIC_ASSERT(offsetof(ScreenMark, text) == 4);
FL_STATIC_ASSERT(offsetof(ScreenMark, color) == 8);
FL_STATIC_ASSERT(offsetof(ScreenMark, back) == 12);
FL_STATIC_ASSERT(offsetof(ScreenMark, a) == 16);
FL_STATIC_ASSERT(offsetof(ScreenMark, b) == 20);
FL_STATIC_ASSERT(offsetof(ScreenMark, c) == 24);
FL_STATIC_ASSERT(offsetof(ScreenMark, d) == 28);
FL_STATIC_ASSERT(offsetof(ScreenMark, x0) == 32);
FL_STATIC_ASSERT(offsetof(ScreenMark, y0) == 36);
FL_STATIC_ASSERT(offsetof(ScreenMark, x1) == 40);
FL_STATIC_ASSERT(offsetof(ScreenMark, y1) == 44);
FL_STATIC_ASSERT(offsetof(ScreenMark, x2) == 48);
FL_STATIC_ASSERT(offsetof(ScreenMark, y2) == 52);
FL_STATIC_ASSERT(offsetof(ScreenMark, w) == 56);
FL_STATIC_ASSERT(offsetof(ScreenMark, z) == 60);
typedef struct ScreenHand { double time; float flash; float barrel; float blind; bool riding; bool hit; bool aim; bool scope; bool moving; bool reloading; bool smoke; } ScreenHand; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ScreenHand) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(ScreenHand) == 8);
FL_STATIC_ASSERT(offsetof(ScreenHand, time) == 0);
FL_STATIC_ASSERT(offsetof(ScreenHand, flash) == 8);
FL_STATIC_ASSERT(offsetof(ScreenHand, barrel) == 12);
FL_STATIC_ASSERT(offsetof(ScreenHand, blind) == 16);
FL_STATIC_ASSERT(offsetof(ScreenHand, riding) == 20);
FL_STATIC_ASSERT(offsetof(ScreenHand, hit) == 21);
FL_STATIC_ASSERT(offsetof(ScreenHand, aim) == 22);
FL_STATIC_ASSERT(offsetof(ScreenHand, scope) == 23);
FL_STATIC_ASSERT(offsetof(ScreenHand, moving) == 24);
FL_STATIC_ASSERT(offsetof(ScreenHand, reloading) == 25);
FL_STATIC_ASSERT(offsetof(ScreenHand, smoke) == 26);
typedef struct ScreenCircle { double x; double z; double r; } ScreenCircle; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ScreenCircle) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(ScreenCircle) == 8);
FL_STATIC_ASSERT(offsetof(ScreenCircle, x) == 0);
FL_STATIC_ASSERT(offsetof(ScreenCircle, z) == 8);
FL_STATIC_ASSERT(offsetof(ScreenCircle, r) == 16);
typedef struct ScreenZone { double min_x; double min_z; double max_x; double max_z; ScreenCircle circle; ScreenCircle target; ScreenCircle bombs; double carrier_x; double carrier_z; double x; double z; double yaw; int32_t health; int32_t slot; int32_t stage; int32_t phase; int32_t dive; int32_t seconds; int32_t alive; int32_t teams_in; int32_t kills; int32_t place; int32_t teams; bool enabled; bool bombing; bool door; bool outside; bool finished; } ScreenZone; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ScreenZone) == 200);
FL_STATIC_ASSERT(FL_ALIGNOF(ScreenZone) == 8);
FL_STATIC_ASSERT(offsetof(ScreenZone, min_x) == 0);
FL_STATIC_ASSERT(offsetof(ScreenZone, min_z) == 8);
FL_STATIC_ASSERT(offsetof(ScreenZone, max_x) == 16);
FL_STATIC_ASSERT(offsetof(ScreenZone, max_z) == 24);
FL_STATIC_ASSERT(offsetof(ScreenZone, circle) == 32);
FL_STATIC_ASSERT(offsetof(ScreenZone, target) == 56);
FL_STATIC_ASSERT(offsetof(ScreenZone, bombs) == 80);
FL_STATIC_ASSERT(offsetof(ScreenZone, carrier_x) == 104);
FL_STATIC_ASSERT(offsetof(ScreenZone, carrier_z) == 112);
FL_STATIC_ASSERT(offsetof(ScreenZone, x) == 120);
FL_STATIC_ASSERT(offsetof(ScreenZone, z) == 128);
FL_STATIC_ASSERT(offsetof(ScreenZone, yaw) == 136);
FL_STATIC_ASSERT(offsetof(ScreenZone, health) == 144);
FL_STATIC_ASSERT(offsetof(ScreenZone, slot) == 148);
FL_STATIC_ASSERT(offsetof(ScreenZone, stage) == 152);
FL_STATIC_ASSERT(offsetof(ScreenZone, phase) == 156);
FL_STATIC_ASSERT(offsetof(ScreenZone, dive) == 160);
FL_STATIC_ASSERT(offsetof(ScreenZone, seconds) == 164);
FL_STATIC_ASSERT(offsetof(ScreenZone, alive) == 168);
FL_STATIC_ASSERT(offsetof(ScreenZone, teams_in) == 172);
FL_STATIC_ASSERT(offsetof(ScreenZone, kills) == 176);
FL_STATIC_ASSERT(offsetof(ScreenZone, place) == 180);
FL_STATIC_ASSERT(offsetof(ScreenZone, teams) == 184);
FL_STATIC_ASSERT(offsetof(ScreenZone, enabled) == 188);
FL_STATIC_ASSERT(offsetof(ScreenZone, bombing) == 189);
FL_STATIC_ASSERT(offsetof(ScreenZone, door) == 190);
FL_STATIC_ASSERT(offsetof(ScreenZone, outside) == 191);
FL_STATIC_ASSERT(offsetof(ScreenZone, finished) == 192);
typedef struct ScreenEvent { int32_t kind; int32_t subject; int32_t actor; int32_t value; } ScreenEvent; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ScreenEvent) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(ScreenEvent) == 4);
FL_STATIC_ASSERT(offsetof(ScreenEvent, kind) == 0);
FL_STATIC_ASSERT(offsetof(ScreenEvent, subject) == 4);
FL_STATIC_ASSERT(offsetof(ScreenEvent, actor) == 8);
FL_STATIC_ASSERT(offsetof(ScreenEvent, value) == 12);
typedef struct ScreenPanel { int32_t health; int32_t ammo; int32_t reserve; int32_t tick; int32_t weapon; int32_t weapons; int32_t armor; int32_t money; int32_t action; int32_t round; int32_t score_a; int32_t score_b; int32_t bomb; bool race; bool touch; bool ready; bool connected; bool won; bool loading; bool reloading; bool systems; bool downed; bool bag; bool bombs; } ScreenPanel; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ScreenPanel) == 64);
FL_STATIC_ASSERT(FL_ALIGNOF(ScreenPanel) == 4);
FL_STATIC_ASSERT(offsetof(ScreenPanel, health) == 0);
FL_STATIC_ASSERT(offsetof(ScreenPanel, ammo) == 4);
FL_STATIC_ASSERT(offsetof(ScreenPanel, reserve) == 8);
FL_STATIC_ASSERT(offsetof(ScreenPanel, tick) == 12);
FL_STATIC_ASSERT(offsetof(ScreenPanel, weapon) == 16);
FL_STATIC_ASSERT(offsetof(ScreenPanel, weapons) == 20);
FL_STATIC_ASSERT(offsetof(ScreenPanel, armor) == 24);
FL_STATIC_ASSERT(offsetof(ScreenPanel, money) == 28);
FL_STATIC_ASSERT(offsetof(ScreenPanel, action) == 32);
FL_STATIC_ASSERT(offsetof(ScreenPanel, round) == 36);
FL_STATIC_ASSERT(offsetof(ScreenPanel, score_a) == 40);
FL_STATIC_ASSERT(offsetof(ScreenPanel, score_b) == 44);
FL_STATIC_ASSERT(offsetof(ScreenPanel, bomb) == 48);
FL_STATIC_ASSERT(offsetof(ScreenPanel, race) == 52);
FL_STATIC_ASSERT(offsetof(ScreenPanel, touch) == 53);
FL_STATIC_ASSERT(offsetof(ScreenPanel, ready) == 54);
FL_STATIC_ASSERT(offsetof(ScreenPanel, connected) == 55);
FL_STATIC_ASSERT(offsetof(ScreenPanel, won) == 56);
FL_STATIC_ASSERT(offsetof(ScreenPanel, loading) == 57);
FL_STATIC_ASSERT(offsetof(ScreenPanel, reloading) == 58);
FL_STATIC_ASSERT(offsetof(ScreenPanel, systems) == 59);
FL_STATIC_ASSERT(offsetof(ScreenPanel, downed) == 60);
FL_STATIC_ASSERT(offsetof(ScreenPanel, bag) == 61);
FL_STATIC_ASSERT(offsetof(ScreenPanel, bombs) == 62);
typedef struct ScreenWall { double x; double z; float turn; float length; } ScreenWall; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ScreenWall) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(ScreenWall) == 8);
FL_STATIC_ASSERT(offsetof(ScreenWall, x) == 0);
FL_STATIC_ASSERT(offsetof(ScreenWall, z) == 8);
FL_STATIC_ASSERT(offsetof(ScreenWall, turn) == 16);
FL_STATIC_ASSERT(offsetof(ScreenWall, length) == 20);
typedef struct ScreenFeel { double flash; double hit; double step; uint32_t shots; uint32_t hits; uint32_t life; uint32_t reload; } ScreenFeel; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ScreenFeel) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(ScreenFeel) == 8);
FL_STATIC_ASSERT(offsetof(ScreenFeel, flash) == 0);
FL_STATIC_ASSERT(offsetof(ScreenFeel, hit) == 8);
FL_STATIC_ASSERT(offsetof(ScreenFeel, step) == 16);
FL_STATIC_ASSERT(offsetof(ScreenFeel, shots) == 24);
FL_STATIC_ASSERT(offsetof(ScreenFeel, hits) == 28);
FL_STATIC_ASSERT(offsetof(ScreenFeel, life) == 32);
FL_STATIC_ASSERT(offsetof(ScreenFeel, reload) == 36);
typedef struct TouchSpot { int32_t name; float anchor_x; float anchor_y; float x; float y; float radius; float throttle; bool toggle; bool look; } TouchSpot; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(TouchSpot) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(TouchSpot) == 4);
FL_STATIC_ASSERT(offsetof(TouchSpot, name) == 0);
FL_STATIC_ASSERT(offsetof(TouchSpot, anchor_x) == 4);
FL_STATIC_ASSERT(offsetof(TouchSpot, anchor_y) == 8);
FL_STATIC_ASSERT(offsetof(TouchSpot, x) == 12);
FL_STATIC_ASSERT(offsetof(TouchSpot, y) == 16);
FL_STATIC_ASSERT(offsetof(TouchSpot, radius) == 20);
FL_STATIC_ASSERT(offsetof(TouchSpot, throttle) == 24);
FL_STATIC_ASSERT(offsetof(TouchSpot, toggle) == 28);
FL_STATIC_ASSERT(offsetof(TouchSpot, look) == 29);
typedef struct TouchPlayer { int32_t weapons; float minimap; bool drives; bool race; bool systems; bool bombs; bool melee; bool moves; } TouchPlayer; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(TouchPlayer) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(TouchPlayer) == 4);
FL_STATIC_ASSERT(offsetof(TouchPlayer, weapons) == 0);
FL_STATIC_ASSERT(offsetof(TouchPlayer, minimap) == 4);
FL_STATIC_ASSERT(offsetof(TouchPlayer, drives) == 8);
FL_STATIC_ASSERT(offsetof(TouchPlayer, race) == 9);
FL_STATIC_ASSERT(offsetof(TouchPlayer, systems) == 10);
FL_STATIC_ASSERT(offsetof(TouchPlayer, bombs) == 11);
FL_STATIC_ASSERT(offsetof(TouchPlayer, melee) == 12);
FL_STATIC_ASSERT(offsetof(TouchPlayer, moves) == 13);
typedef struct DuelRules { int32_t size; int32_t kills; uint32_t ticks; uint32_t rate; } DuelRules; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(DuelRules) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(DuelRules) == 4);
FL_STATIC_ASSERT(offsetof(DuelRules, size) == 0);
FL_STATIC_ASSERT(offsetof(DuelRules, kills) == 4);
FL_STATIC_ASSERT(offsetof(DuelRules, ticks) == 8);
FL_STATIC_ASSERT(offsetof(DuelRules, rate) == 12);
typedef struct DuelThumbs { uint64_t next_turn; uint64_t next_input; int64_t last; float x; float z; } DuelThumbs; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(DuelThumbs) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(DuelThumbs) == 8);
FL_STATIC_ASSERT(offsetof(DuelThumbs, next_turn) == 0);
FL_STATIC_ASSERT(offsetof(DuelThumbs, next_input) == 8);
FL_STATIC_ASSERT(offsetof(DuelThumbs, last) == 16);
FL_STATIC_ASSERT(offsetof(DuelThumbs, x) == 24);
FL_STATIC_ASSERT(offsetof(DuelThumbs, z) == 28);
typedef struct ActorHands { int32_t held; int32_t waits; int32_t action; int32_t argument; int32_t weapon; int32_t choice; bool prone; } ActorHands; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ActorHands) == 28);
FL_STATIC_ASSERT(FL_ALIGNOF(ActorHands) == 4);
FL_STATIC_ASSERT(offsetof(ActorHands, held) == 0);
FL_STATIC_ASSERT(offsetof(ActorHands, waits) == 4);
FL_STATIC_ASSERT(offsetof(ActorHands, action) == 8);
FL_STATIC_ASSERT(offsetof(ActorHands, argument) == 12);
FL_STATIC_ASSERT(offsetof(ActorHands, weapon) == 16);
FL_STATIC_ASSERT(offsetof(ActorHands, choice) == 20);
FL_STATIC_ASSERT(offsetof(ActorHands, prone) == 24);
typedef struct ActorSaid { int32_t buttons; int32_t action; int32_t argument; int32_t ahead; int32_t right; } ActorSaid; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ActorSaid) == 20);
FL_STATIC_ASSERT(FL_ALIGNOF(ActorSaid) == 4);
FL_STATIC_ASSERT(offsetof(ActorSaid, buttons) == 0);
FL_STATIC_ASSERT(offsetof(ActorSaid, action) == 4);
FL_STATIC_ASSERT(offsetof(ActorSaid, argument) == 8);
FL_STATIC_ASSERT(offsetof(ActorSaid, ahead) == 12);
FL_STATIC_ASSERT(offsetof(ActorSaid, right) == 16);
typedef struct PadPan { float x; float y; int32_t count; } PadPan; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PadPan) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(PadPan) == 4);
FL_STATIC_ASSERT(offsetof(PadPan, x) == 0);
FL_STATIC_ASSERT(offsetof(PadPan, y) == 4);
FL_STATIC_ASSERT(offsetof(PadPan, count) == 8);
typedef struct PadHand { float x; float y; float from_x; float from_y; int32_t quiet; int32_t triggers; bool active; bool flicked; bool aiming; } PadHand; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PadHand) == 28);
FL_STATIC_ASSERT(FL_ALIGNOF(PadHand) == 4);
FL_STATIC_ASSERT(offsetof(PadHand, x) == 0);
FL_STATIC_ASSERT(offsetof(PadHand, y) == 4);
FL_STATIC_ASSERT(offsetof(PadHand, from_x) == 8);
FL_STATIC_ASSERT(offsetof(PadHand, from_y) == 12);
FL_STATIC_ASSERT(offsetof(PadHand, quiet) == 16);
FL_STATIC_ASSERT(offsetof(PadHand, triggers) == 20);
FL_STATIC_ASSERT(offsetof(PadHand, active) == 24);
FL_STATIC_ASSERT(offsetof(PadHand, flicked) == 25);
FL_STATIC_ASSERT(offsetof(PadHand, aiming) == 26);
typedef struct PadRules { float dead; float speed; float pan; float zoom; float radius; int32_t helds; bool flick; bool snaps; } PadRules; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PadRules) == 28);
FL_STATIC_ASSERT(FL_ALIGNOF(PadRules) == 4);
FL_STATIC_ASSERT(offsetof(PadRules, dead) == 0);
FL_STATIC_ASSERT(offsetof(PadRules, speed) == 4);
FL_STATIC_ASSERT(offsetof(PadRules, pan) == 8);
FL_STATIC_ASSERT(offsetof(PadRules, zoom) == 12);
FL_STATIC_ASSERT(offsetof(PadRules, radius) == 16);
FL_STATIC_ASSERT(offsetof(PadRules, helds) == 20);
FL_STATIC_ASSERT(offsetof(PadRules, flick) == 24);
FL_STATIC_ASSERT(offsetof(PadRules, snaps) == 25);
typedef struct PadSticks { float lx; float ly; float rx; float ry; float lt; float rt; int32_t down; int32_t was; } PadSticks; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PadSticks) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(PadSticks) == 4);
FL_STATIC_ASSERT(offsetof(PadSticks, lx) == 0);
FL_STATIC_ASSERT(offsetof(PadSticks, ly) == 4);
FL_STATIC_ASSERT(offsetof(PadSticks, rx) == 8);
FL_STATIC_ASSERT(offsetof(PadSticks, ry) == 12);
FL_STATIC_ASSERT(offsetof(PadSticks, lt) == 16);
FL_STATIC_ASSERT(offsetof(PadSticks, rt) == 20);
FL_STATIC_ASSERT(offsetof(PadSticks, down) == 24);
FL_STATIC_ASSERT(offsetof(PadSticks, was) == 28);
typedef struct PadSaid { int32_t what; int32_t which; float x; float y; } PadSaid; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PadSaid) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(PadSaid) == 4);
FL_STATIC_ASSERT(offsetof(PadSaid, what) == 0);
FL_STATIC_ASSERT(offsetof(PadSaid, which) == 4);
FL_STATIC_ASSERT(offsetof(PadSaid, x) == 8);
FL_STATIC_ASSERT(offsetof(PadSaid, y) == 12);
typedef struct MatchPlaces { uint64_t seed; uint64_t content; int32_t map; int32_t map_size; int32_t setup; int32_t setup_size; int32_t body; int32_t body_size; int32_t players; int32_t fault; } MatchPlaces; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(MatchPlaces) == 48);
FL_STATIC_ASSERT(FL_ALIGNOF(MatchPlaces) == 8);
FL_STATIC_ASSERT(offsetof(MatchPlaces, seed) == 0);
FL_STATIC_ASSERT(offsetof(MatchPlaces, content) == 8);
FL_STATIC_ASSERT(offsetof(MatchPlaces, map) == 16);
FL_STATIC_ASSERT(offsetof(MatchPlaces, map_size) == 20);
FL_STATIC_ASSERT(offsetof(MatchPlaces, setup) == 24);
FL_STATIC_ASSERT(offsetof(MatchPlaces, setup_size) == 28);
FL_STATIC_ASSERT(offsetof(MatchPlaces, body) == 32);
FL_STATIC_ASSERT(offsetof(MatchPlaces, body_size) == 36);
FL_STATIC_ASSERT(offsetof(MatchPlaces, players) == 40);
FL_STATIC_ASSERT(offsetof(MatchPlaces, fault) == 44);
typedef struct CityThumb { uint64_t next; int64_t chance; int32_t angle; int32_t mag; bool fire; } CityThumb; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(CityThumb) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(CityThumb) == 8);
FL_STATIC_ASSERT(offsetof(CityThumb, next) == 0);
FL_STATIC_ASSERT(offsetof(CityThumb, chance) == 8);
FL_STATIC_ASSERT(offsetof(CityThumb, angle) == 16);
FL_STATIC_ASSERT(offsetof(CityThumb, mag) == 20);
FL_STATIC_ASSERT(offsetof(CityThumb, fire) == 24);
typedef struct DealDoor { int64_t price; int64_t rent; int64_t sells; int64_t debt; int64_t credit; int64_t stash; int64_t net; int64_t wage; int64_t manager_wage; int32_t staff; int32_t needed; int32_t at_work; bool owes; bool saved; bool city; bool mine; bool free; bool rented; bool home; bool armed; bool works; bool managed; } DealDoor; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(DealDoor) == 96);
FL_STATIC_ASSERT(FL_ALIGNOF(DealDoor) == 8);
FL_STATIC_ASSERT(offsetof(DealDoor, price) == 0);
FL_STATIC_ASSERT(offsetof(DealDoor, rent) == 8);
FL_STATIC_ASSERT(offsetof(DealDoor, sells) == 16);
FL_STATIC_ASSERT(offsetof(DealDoor, debt) == 24);
FL_STATIC_ASSERT(offsetof(DealDoor, credit) == 32);
FL_STATIC_ASSERT(offsetof(DealDoor, stash) == 40);
FL_STATIC_ASSERT(offsetof(DealDoor, net) == 48);
FL_STATIC_ASSERT(offsetof(DealDoor, wage) == 56);
FL_STATIC_ASSERT(offsetof(DealDoor, manager_wage) == 64);
FL_STATIC_ASSERT(offsetof(DealDoor, staff) == 72);
FL_STATIC_ASSERT(offsetof(DealDoor, needed) == 76);
FL_STATIC_ASSERT(offsetof(DealDoor, at_work) == 80);
FL_STATIC_ASSERT(offsetof(DealDoor, owes) == 84);
FL_STATIC_ASSERT(offsetof(DealDoor, saved) == 85);
FL_STATIC_ASSERT(offsetof(DealDoor, city) == 86);
FL_STATIC_ASSERT(offsetof(DealDoor, mine) == 87);
FL_STATIC_ASSERT(offsetof(DealDoor, free) == 88);
FL_STATIC_ASSERT(offsetof(DealDoor, rented) == 89);
FL_STATIC_ASSERT(offsetof(DealDoor, home) == 90);
FL_STATIC_ASSERT(offsetof(DealDoor, armed) == 91);
FL_STATIC_ASSERT(offsetof(DealDoor, works) == 92);
FL_STATIC_ASSERT(offsetof(DealDoor, managed) == 93);
typedef struct DealWare { int64_t number; int32_t what; int32_t index; } DealWare; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(DealWare) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(DealWare) == 8);
FL_STATIC_ASSERT(offsetof(DealWare, number) == 0);
FL_STATIC_ASSERT(offsetof(DealWare, what) == 8);
FL_STATIC_ASSERT(offsetof(DealWare, index) == 12);
typedef struct Deal { int64_t worth; int32_t what; int32_t career; } Deal; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Deal) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(Deal) == 8);
FL_STATIC_ASSERT(offsetof(Deal, worth) == 0);
FL_STATIC_ASSERT(offsetof(Deal, what) == 8);
FL_STATIC_ASSERT(offsetof(Deal, career) == 12);
typedef struct LobbyRoom { int32_t me; int32_t host; } LobbyRoom; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(LobbyRoom) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(LobbyRoom) == 4);
FL_STATIC_ASSERT(offsetof(LobbyRoom, me) == 0);
FL_STATIC_ASSERT(offsetof(LobbyRoom, host) == 4);
typedef struct LobbySeat { int32_t client; int32_t kind; bool ready; bool named; } LobbySeat; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(LobbySeat) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(LobbySeat) == 4);
FL_STATIC_ASSERT(offsetof(LobbySeat, client) == 0);
FL_STATIC_ASSERT(offsetof(LobbySeat, kind) == 4);
FL_STATIC_ASSERT(offsetof(LobbySeat, ready) == 8);
FL_STATIC_ASSERT(offsetof(LobbySeat, named) == 9);
typedef struct LoadThing { float x; float z; int32_t kind; } LoadThing; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(LoadThing) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(LoadThing) == 4);
FL_STATIC_ASSERT(offsetof(LoadThing, x) == 0);
FL_STATIC_ASSERT(offsetof(LoadThing, z) == 4);
FL_STATIC_ASSERT(offsetof(LoadThing, kind) == 8);
typedef struct LoadKind { float reach; bool loaded; } LoadKind; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(LoadKind) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(LoadKind) == 4);
FL_STATIC_ASSERT(offsetof(LoadKind, reach) == 0);
FL_STATIC_ASSERT(offsetof(LoadKind, loaded) == 4);
typedef struct vec2 { float x; float y; } vec2; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(vec2) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(vec2) == 4);
FL_STATIC_ASSERT(offsetof(vec2, x) == 0);
FL_STATIC_ASSERT(offsetof(vec2, y) == 4);
typedef struct EcologyGround { int64_t left; int64_t top; int64_t right; int64_t bottom; int64_t fertile; int64_t dirty; } EcologyGround; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(EcologyGround) == 48);
FL_STATIC_ASSERT(FL_ALIGNOF(EcologyGround) == 8);
FL_STATIC_ASSERT(offsetof(EcologyGround, left) == 0);
FL_STATIC_ASSERT(offsetof(EcologyGround, top) == 8);
FL_STATIC_ASSERT(offsetof(EcologyGround, right) == 16);
FL_STATIC_ASSERT(offsetof(EcologyGround, bottom) == 24);
FL_STATIC_ASSERT(offsetof(EcologyGround, fertile) == 32);
FL_STATIC_ASSERT(offsetof(EcologyGround, dirty) == 40);
typedef struct EcologyTree { int64_t x; int64_t z; bool dead; } EcologyTree; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(EcologyTree) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(EcologyTree) == 8);
FL_STATIC_ASSERT(offsetof(EcologyTree, x) == 0);
FL_STATIC_ASSERT(offsetof(EcologyTree, z) == 8);
FL_STATIC_ASSERT(offsetof(EcologyTree, dead) == 16);
#ifndef FL_TYPE_fl_arr_int
#define FL_TYPE_fl_arr_int
typedef struct { int32_t *ptr; int64_t len; } fl_arr_int;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_int) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_f32
#define FL_TYPE_fl_arr_f32
typedef struct { float *ptr; int64_t len; } fl_arr_f32;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_f32) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_long
#define FL_TYPE_fl_arr_long
typedef struct { int64_t *ptr; int64_t len; } fl_arr_long;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_long) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Fix
#define FL_TYPE_fl_arr_Fix
typedef struct { Fix *ptr; int64_t len; } fl_arr_Fix;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Fix) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Float
#define FL_TYPE_fl_arr_Float
typedef struct { Float *ptr; int64_t len; } fl_arr_Float;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Float) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_u8
#define FL_TYPE_fl_arr_u8
typedef struct { uint8_t *ptr; int64_t len; } fl_arr_u8;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_u8) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_str
#define FL_TYPE_fl_arr_str
typedef struct { fl_str *ptr; int64_t len; } fl_arr_str;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_str) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_f64
#define FL_TYPE_fl_arr_f64
typedef struct { double *ptr; int64_t len; } fl_arr_f64;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_f64) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_TextSpot
#define FL_TYPE_fl_arr_TextSpot
typedef struct { TextSpot *ptr; int64_t len; } fl_arr_TextSpot;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_TextSpot) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_u64
#define FL_TYPE_fl_arr_u64
typedef struct { uint64_t *ptr; int64_t len; } fl_arr_u64;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_u64) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_PlaceBucket
#define FL_TYPE_fl_arr_PlaceBucket
typedef struct { PlaceBucket *ptr; int64_t len; } fl_arr_PlaceBucket;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_PlaceBucket) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_PlaceTrip
#define FL_TYPE_fl_arr_PlaceTrip
typedef struct { PlaceTrip *ptr; int64_t len; } fl_arr_PlaceTrip;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_PlaceTrip) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_PlaceBot
#define FL_TYPE_fl_arr_PlaceBot
typedef struct { PlaceBot *ptr; int64_t len; } fl_arr_PlaceBot;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_PlaceBot) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_ScreenMark
#define FL_TYPE_fl_arr_ScreenMark
typedef struct { ScreenMark *ptr; int64_t len; } fl_arr_ScreenMark;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_ScreenMark) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_ScreenHand
#define FL_TYPE_fl_arr_ScreenHand
typedef struct { ScreenHand *ptr; int64_t len; } fl_arr_ScreenHand;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_ScreenHand) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_ScreenZone
#define FL_TYPE_fl_arr_ScreenZone
typedef struct { ScreenZone *ptr; int64_t len; } fl_arr_ScreenZone;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_ScreenZone) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_ScreenEvent
#define FL_TYPE_fl_arr_ScreenEvent
typedef struct { ScreenEvent *ptr; int64_t len; } fl_arr_ScreenEvent;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_ScreenEvent) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_ScreenPanel
#define FL_TYPE_fl_arr_ScreenPanel
typedef struct { ScreenPanel *ptr; int64_t len; } fl_arr_ScreenPanel;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_ScreenPanel) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_ScreenWall
#define FL_TYPE_fl_arr_ScreenWall
typedef struct { ScreenWall *ptr; int64_t len; } fl_arr_ScreenWall;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_ScreenWall) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_ScreenFeel
#define FL_TYPE_fl_arr_ScreenFeel
typedef struct { ScreenFeel *ptr; int64_t len; } fl_arr_ScreenFeel;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_ScreenFeel) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_TouchSpot
#define FL_TYPE_fl_arr_TouchSpot
typedef struct { TouchSpot *ptr; int64_t len; } fl_arr_TouchSpot;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_TouchSpot) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_DuelThumbs
#define FL_TYPE_fl_arr_DuelThumbs
typedef struct { DuelThumbs *ptr; int64_t len; } fl_arr_DuelThumbs;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_DuelThumbs) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_ActorHands
#define FL_TYPE_fl_arr_ActorHands
typedef struct { ActorHands *ptr; int64_t len; } fl_arr_ActorHands;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_ActorHands) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_PadHand
#define FL_TYPE_fl_arr_PadHand
typedef struct { PadHand *ptr; int64_t len; } fl_arr_PadHand;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_PadHand) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_PadSaid
#define FL_TYPE_fl_arr_PadSaid
typedef struct { PadSaid *ptr; int64_t len; } fl_arr_PadSaid;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_PadSaid) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_CityThumb
#define FL_TYPE_fl_arr_CityThumb
typedef struct { CityThumb *ptr; int64_t len; } fl_arr_CityThumb;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_CityThumb) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_DealWare
#define FL_TYPE_fl_arr_DealWare
typedef struct { DealWare *ptr; int64_t len; } fl_arr_DealWare;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_DealWare) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Deal
#define FL_TYPE_fl_arr_Deal
typedef struct { Deal *ptr; int64_t len; } fl_arr_Deal;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Deal) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_LobbySeat
#define FL_TYPE_fl_arr_LobbySeat
typedef struct { LobbySeat *ptr; int64_t len; } fl_arr_LobbySeat;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_LobbySeat) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_LoadThing
#define FL_TYPE_fl_arr_LoadThing
typedef struct { LoadThing *ptr; int64_t len; } fl_arr_LoadThing;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_LoadThing) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_LoadKind
#define FL_TYPE_fl_arr_LoadKind
typedef struct { LoadKind *ptr; int64_t len; } fl_arr_LoadKind;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_LoadKind) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_EcologyGround
#define FL_TYPE_fl_arr_EcologyGround
typedef struct { EcologyGround *ptr; int64_t len; } fl_arr_EcologyGround;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_EcologyGround) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_EcologyTree
#define FL_TYPE_fl_arr_EcologyTree
typedef struct { EcologyTree *ptr; int64_t len; } fl_arr_EcologyTree;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_EcologyTree) == FL_ALIGNOF(int64_t));
#endif
int32_t nemi_fdg_door_guest(fl_arr_u8 name, fl_arr_u8 a1);
void nemi_fdg_door_head(int32_t kind, fl_arr_u8 a1);
int32_t nemi_fdg_door_hello(fl_arr_u8 name, fl_arr_u8 ticket, fl_arr_u8 a2);
PlaceHello nemi_fdg_door_read_hello(fl_arr_u8 d);
bool nemi_fdg_door_is_proof(fl_arr_u8 d, int32_t size);
PlaceReply nemi_fdg_door_reply(fl_arr_u8 d, bool has_ticket);
PlaceSource nemi_fdg_door_source(fl_arr_u8 d);
bool nemi_fdg_door_may(fl_arr_PlaceBucket bucket, double rate, double most, uint64_t now);
bool nemi_fdg_door_full(PlaceBucket bucket, double rate, double most, uint64_t now);
PlaceTrip nemi_fdg_trip_start(uint64_t seed);
void nemi_fdg_trip_dial(fl_arr_PlaceTrip trip, uint64_t now);
void nemi_fdg_trip_lost(fl_arr_PlaceTrip trip, PlacePatience patience, uint64_t now, int32_t status);
int32_t nemi_fdg_trip_look(fl_arr_PlaceTrip trip, PlacePatience patience, PlaceSight sight, uint64_t now);
void nemi_fdg_trip_suspend(fl_arr_PlaceTrip trip, uint64_t now);
bool nemi_fdg_trip_resume(fl_arr_PlaceTrip trip, PlacePatience patience, uint64_t now);
int64_t nemi_fdg_trip_ping(PlaceTrip trip);
void nemi_fdg_bot_start(fl_arr_PlaceBot bot);
bool nemi_fdg_bot_tick(fl_arr_PlaceBot bot, float turn, bool there);
int32_t nemi_fdg_bot_choose(fl_arr_PlaceBot bot, int32_t bodies);
PlaceBotMove nemi_fdg_bot_think(fl_arr_PlaceBot bot, PlaceBotView view);
fl_arr_str nemi_fdg_screen_texts(void);
int32_t nemi_fdg_screen_over(fl_arr_ScreenMark marks, fl_arr_ScreenHand hand, fl_arr_ScreenZone zone, fl_arr_ScreenEvent feed, fl_arr_f64 crates, float w, float h, float letters);
int32_t nemi_fdg_screen_panel(fl_arr_ScreenMark marks, fl_arr_ScreenPanel from, fl_arr_int bag);
int32_t nemi_fdg_screen_wall(fl_arr_ScreenWall a0, ScreenCircle c, double x, double z, double reach);
int32_t nemi_fdg_screen_feel(fl_arr_ScreenFeel state, int64_t shots, int64_t hits, int64_t life, int64_t reload, bool walks, double dt);
fl_arr_str nemi_fdg_touch_names(void);
int32_t nemi_fdg_touch_spots(fl_arr_TouchSpot a0, TouchPlayer p);
fl_str nemi_fdg_duel_map(int32_t players, int32_t ticks, int32_t kills);
int32_t nemi_fdg_duel_verdict(fl_arr_int f, DuelRules r, int64_t tick);
void nemi_fdg_duel_steer(fl_arr_int f, int64_t said);
void nemi_fdg_duel_home(fl_arr_Fix a0, int32_t i, int32_t n, int64_t size);
void nemi_fdg_duel_press(fl_arr_Fix at, fl_arr_int f, int64_t said, DuelRules r);
int32_t nemi_fdg_duel_step(fl_arr_Fix at, fl_arr_int f, fl_arr_Fix shots, fl_arr_int g, int32_t flying, DuelRules r, int64_t tick);
int32_t nemi_fdg_duel_think(fl_arr_DuelThumbs t, fl_arr_long chance, int32_t slot, uint64_t now, fl_arr_Fix at, fl_arr_int f);
void nemi_fdg_duel_home_float(fl_arr_Float a0, int32_t i, int32_t n, int64_t size);
void nemi_fdg_duel_press_float(fl_arr_Float at, fl_arr_int f, int64_t said, DuelRules r);
int32_t nemi_fdg_duel_step_float(fl_arr_Float at, fl_arr_int f, fl_arr_Float shots, fl_arr_int g, int32_t flying, DuelRules r, int64_t tick);
int32_t nemi_fdg_duel_think_float(fl_arr_DuelThumbs t, fl_arr_long chance, int32_t slot, uint64_t now, fl_arr_Float at, fl_arr_int f);
void nemi_fdg_battle_times(fl_arr_f64 ms, fl_arr_f64 a1);
fl_str nemi_fdg_battle_line(fl_arr_long n, fl_arr_f64 v);
fl_arr_str nemi_fdg_hands_names(void);
void nemi_fdg_hands_press(fl_arr_ActorHands hands, int32_t which);
void nemi_fdg_hands_let_go(fl_arr_ActorHands hands);
void nemi_fdg_hands_forget(fl_arr_ActorHands hands);
ActorSaid nemi_fdg_hands_say(ActorHands hands, float right, float ahead, bool melee, bool moves);
int32_t nemi_fdg_pad_kind(fl_str what);
PadPan nemi_fdg_pad_frame(fl_arr_PadHand hand, fl_arr_f32 since, PadRules r, PadSticks s, float dt, float w, float h, fl_arr_f32 things, fl_arr_int kinds, fl_arr_int pairs, fl_arr_PadSaid a10);
bool nemi_fdg_match_file_name(fl_str s);
int32_t nemi_fdg_match_file_kind(fl_str stem, fl_str ending, bool record);
fl_arr_u8 nemi_fdg_match_file_head(fl_str map, fl_str setup, uint64_t seed, uint64_t content, bool record, int32_t body);
MatchPlaces nemi_fdg_match_file_places(fl_arr_u8 from, bool record, fl_arr_int players);
fl_str nemi_fdg_pulse_route(fl_str s, fl_arr_u64 frames, fl_arr_f32 views, fl_arr_int sizes);
int64_t nemi_fdg_city_chance(uint64_t seed, int32_t who);
bool nemi_fdg_city_wander(fl_arr_CityThumb thumb, uint64_t now);
void nemi_fdg_city_times(fl_arr_f64 ms, fl_arr_f64 a1);
fl_str nemi_fdg_city_run(fl_str replicate, fl_arr_long n, fl_arr_f64 v);
fl_str nemi_fdg_city_top(fl_arr_str names, fl_arr_long counts, int64_t sent);
fl_str nemi_fdg_city_state(fl_arr_long n, fl_arr_f64 v);
fl_str nemi_fdg_city_far(fl_arr_long n);
fl_str nemi_fdg_place_opening(fl_arr_int n, bool tickets, bool plain);
fl_str nemi_fdg_place_state(fl_arr_long n, fl_arr_f64 v);
fl_str nemi_fdg_place_bots(fl_str what, fl_arr_long n, fl_arr_f64 v);
fl_str nemi_fdg_place_load(fl_arr_long n, fl_arr_f64 v, bool same);
fl_str nemi_fdg_match_ways(fl_str name, fl_arr_long n, fl_arr_f64 v);
fl_str nemi_fdg_match_solver(fl_str name, fl_arr_long n, fl_arr_f64 v);
int32_t nemi_fdg_match_row(double ratio);
fl_str nemi_fdg_match_rows(fl_arr_long n, fl_arr_f64 v);
fl_str nemi_fdg_match_profile(fl_arr_str names, fl_arr_long ns, int64_t ticks);
fl_str nemi_fdg_match_group(fl_str kind, bool planet, fl_arr_long n, double ms);
fl_str nemi_fdg_match_player(fl_str name, fl_arr_long n, fl_arr_str resources);
fl_arr_str nemi_fdg_card_pages(fl_arr_str used, fl_str wanted);
fl_str nemi_fdg_card_name(fl_str page);
fl_str nemi_fdg_card_back(fl_str page);
fl_arr_int nemi_fdg_card_cells(int32_t columns, fl_arr_int at);
fl_str nemi_fdg_card_cell(int32_t column, int32_t row, int32_t columns);
fl_str nemi_fdg_card_size(int32_t rows);
fl_str nemi_fdg_mark_frame(float x0, float y0, float x1, float y1, float k);
fl_str nemi_fdg_mark_counter(float x, float y, float k);
fl_str nemi_fdg_mark_button(float x, float y, float wide, float high, float k);
fl_arr_str nemi_fdg_mark_flag(float x, float y, float k, vec3 colour);
fl_arr_str nemi_fdg_mark_strokes(fl_arr_f32 rows, float k, vec3 colour);
fl_str nemi_fdg_mark_ring(float x, float y, float k, bool goes);
fl_str nemi_fdg_mark_sent(float x, float y, float wide, float high, float k, bool valid, bool good);
fl_str nemi_fdg_mark_line(float x0, float y0, float x1, float y1, float k);
fl_str nemi_fdg_mark_hint(float x, float y, float wide, float high, float k, float below, bool still);
fl_arr_str nemi_fdg_city_deals(fl_str kind, fl_str business, DealDoor door, fl_arr_DealWare wares, fl_arr_str names, fl_arr_Deal deals);
int32_t nemi_fdg_city_door(fl_arr_long far, int64_t reach);
fl_arr_u8 nemi_fdg_zip_pack(fl_arr_str names, fl_arr_u8 files, fl_arr_int sizes);
fl_arr_str nemi_fdg_lobby_install(fl_str file, fl_arr_u64 key);
fl_str nemi_fdg_lobby_installed(uint64_t key, fl_str name, fl_str address);
fl_str nemi_fdg_lobby_clock(int64_t seconds);
int32_t nemi_fdg_lobby_queue(int32_t told, bool in_match);
fl_str nemi_fdg_lobby_note(int32_t state, bool own);
int32_t nemi_fdg_lobby_doors(int32_t phase, int32_t taken, int32_t seats, bool same);
fl_arr_str nemi_fdg_lobby_seats(LobbyRoom r, bool i_host, fl_arr_LobbySeat all, fl_arr_int a3);
float nemi_fdg_load_reach(float streaming, float wide, float high);
float nemi_fdg_load_far(float x, float z, float reach);
void nemi_fdg_load_marks(fl_arr_LoadThing things, fl_arr_LoadKind kinds, vec2 at, float first, float seen, bool planet, fl_arr_int a6);
void nemi_fdg_load_tasks(fl_arr_int marks, fl_arr_LoadKind kinds, float first, bool planet, bool warm, fl_arr_int a5);
int32_t nemi_fdg_load_nearest(fl_arr_LoadThing things, fl_arr_LoadKind kinds, vec2 at, fl_arr_int waiting);
int32_t nemi_fdg_load_warmup(fl_str word, int32_t other);
float nemi_fdg_load_progress(float done, float part, int32_t all, bool ready);
fl_str nemi_fdg_ecology_page(fl_arr_EcologyGround grounds, fl_arr_EcologyTree trees);
static inline S_vec3 fl_in_vec3(vec3 v) { S_vec3 r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(vec3) == sizeof(S_vec3));
static inline PlaceHello fl_out_PlaceHello(S_place_door_PlaceHello v) { PlaceHello r; memcpy(&r, &v, sizeof r); return r; }
static inline PlaceReply fl_out_PlaceReply(S_place_door_PlaceReply v) { PlaceReply r; memcpy(&r, &v, sizeof r); return r; }
static inline PlaceSource fl_out_PlaceSource(S_place_door_PlaceSource v) { PlaceSource r; memcpy(&r, &v, sizeof r); return r; }
static inline S_place_door_PlaceBucket fl_in_PlaceBucket(PlaceBucket v) { S_place_door_PlaceBucket r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(PlaceBucket) == sizeof(S_place_door_PlaceBucket));
static inline PlaceTrip fl_out_PlaceTrip(S_place_link_PlaceTrip v) { PlaceTrip r; memcpy(&r, &v, sizeof r); return r; }
static inline S_place_link_PlaceTrip fl_in_PlaceTrip(PlaceTrip v) { S_place_link_PlaceTrip r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(PlaceTrip) == sizeof(S_place_link_PlaceTrip));
static inline S_place_link_PlacePatience fl_in_PlacePatience(PlacePatience v) { S_place_link_PlacePatience r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(PlacePatience) == sizeof(S_place_link_PlacePatience));
static inline S_place_link_PlaceSight fl_in_PlaceSight(PlaceSight v) { S_place_link_PlaceSight r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(PlaceSight) == sizeof(S_place_link_PlaceSight));
static inline PlaceBotMove fl_out_PlaceBotMove(S_place_bot_PlaceBotMove v) { PlaceBotMove r; memcpy(&r, &v, sizeof r); return r; }
static inline S_place_bot_PlaceBotView fl_in_PlaceBotView(PlaceBotView v) { S_place_bot_PlaceBotView r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(PlaceBotView) == sizeof(S_place_bot_PlaceBotView));
static inline S_actor_screen_ScreenCircle fl_in_ScreenCircle(ScreenCircle v) { S_actor_screen_ScreenCircle r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(ScreenCircle) == sizeof(S_actor_screen_ScreenCircle));
static inline S_actor_touch_TouchPlayer fl_in_TouchPlayer(TouchPlayer v) { S_actor_touch_TouchPlayer r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(TouchPlayer) == sizeof(S_actor_touch_TouchPlayer));
static inline S_hero_duel_DuelRules fl_in_DuelRules(DuelRules v) { S_hero_duel_DuelRules r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(DuelRules) == sizeof(S_hero_duel_DuelRules));
static inline S_actor_hands_ActorHands fl_in_ActorHands(ActorHands v) { S_actor_hands_ActorHands r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(ActorHands) == sizeof(S_actor_hands_ActorHands));
static inline ActorSaid fl_out_ActorSaid(S_actor_hands_ActorSaid v) { ActorSaid r; memcpy(&r, &v, sizeof r); return r; }
static inline PadPan fl_out_PadPan(S_pad_cursor_PadPan v) { PadPan r; memcpy(&r, &v, sizeof r); return r; }
static inline S_pad_cursor_PadRules fl_in_PadRules(PadRules v) { S_pad_cursor_PadRules r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(PadRules) == sizeof(S_pad_cursor_PadRules));
static inline S_pad_cursor_PadSticks fl_in_PadSticks(PadSticks v) { S_pad_cursor_PadSticks r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(PadSticks) == sizeof(S_pad_cursor_PadSticks));
static inline MatchPlaces fl_out_MatchPlaces(S_match_file_MatchPlaces v) { MatchPlaces r; memcpy(&r, &v, sizeof r); return r; }
static inline S_city_deals_DealDoor fl_in_DealDoor(DealDoor v) { S_city_deals_DealDoor r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(DealDoor) == sizeof(S_city_deals_DealDoor));
static inline S_lobby_LobbyRoom fl_in_LobbyRoom(LobbyRoom v) { S_lobby_LobbyRoom r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(LobbyRoom) == sizeof(S_lobby_LobbyRoom));
static inline S_vec2 fl_in_vec2(vec2 v) { S_vec2 r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(vec2) == sizeof(S_vec2));
__attribute__((visibility("default"))) int32_t nemi_fdg_door_guest(fl_arr_u8 fl_a0, fl_arr_u8 fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(uint8_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(uint8_t));
		int32_t x = f_door_guest(q0, q1);
		tn_lib_ok();
		int32_t r = (int32_t)(x);
		tn_lib_leave_num(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	int32_t r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) void nemi_fdg_door_head(int32_t fl_a0, fl_arr_u8 fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q0 = (int32_t)(fl_a0);
		tn_arr * q1 = tn_lib_view((fl_a1).ptr, (fl_a1).len, sizeof(uint8_t));
		f_door_head(q0, q1);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) int32_t nemi_fdg_door_hello(fl_arr_u8 fl_a0, fl_arr_u8 fl_a1, fl_arr_u8 fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int room = tn_lib_room(3);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(uint8_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(uint8_t));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(uint8_t));
		int32_t x = f_door_hello(q0, q1, q2);
		tn_lib_ok();
		int32_t r = (int32_t)(x);
		tn_lib_leave_num(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	int32_t r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) PlaceHello nemi_fdg_door_read_hello(fl_arr_u8 fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(uint8_t));
		S_place_door_PlaceHello x = f_door_read_hello(q0);
		tn_lib_ok();
		PlaceHello r = fl_out_PlaceHello(x);
		tn_lib_leave_num(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	PlaceHello r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) bool nemi_fdg_door_is_proof(fl_arr_u8 fl_a0, int32_t fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q1 = (int32_t)(fl_a1);
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(uint8_t));
		uint8_t x = f_door_is_proof(q0, q1);
		tn_lib_ok();
		bool r = ((x) != 0);
		tn_lib_leave_num(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	bool r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) PlaceReply nemi_fdg_door_reply(fl_arr_u8 fl_a0, bool fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		uint8_t q1 = (uint8_t)((fl_a1) != 0);
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(uint8_t));
		S_place_door_PlaceReply x = f_door_reply(q0, q1);
		tn_lib_ok();
		PlaceReply r = fl_out_PlaceReply(x);
		tn_lib_leave_num(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	PlaceReply r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) PlaceSource nemi_fdg_door_source(fl_arr_u8 fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(uint8_t));
		S_place_door_PlaceSource x = f_door_source(q0);
		tn_lib_ok();
		PlaceSource r = fl_out_PlaceSource(x);
		tn_lib_leave_num(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	PlaceSource r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) bool nemi_fdg_door_may(fl_arr_PlaceBucket fl_a0, double fl_a1, double fl_a2, uint64_t fl_a3) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		double q1 = (double)(fl_a1);
		double q2 = (double)(fl_a2);
		uint64_t q3 = (uint64_t)(fl_a3);
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(S_place_door_PlaceBucket));
		uint8_t x = f_door_may(q0, q1, q2, q3);
		tn_lib_ok();
		bool r = ((x) != 0);
		tn_lib_leave_num(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	bool r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) bool nemi_fdg_door_full(PlaceBucket fl_a0, double fl_a1, double fl_a2, uint64_t fl_a3) {
	tn_lib_ok();
	uint8_t x = f_door_full(fl_in_PlaceBucket(fl_a0), (double)(fl_a1), (double)(fl_a2), (uint64_t)(fl_a3));
	return ((x) != 0);
}
__attribute__((visibility("default"))) PlaceTrip nemi_fdg_trip_start(uint64_t fl_a0) {
	tn_lib_ok();
	S_place_link_PlaceTrip x = f_trip_start((uint64_t)(fl_a0));
	return fl_out_PlaceTrip(x);
}
__attribute__((visibility("default"))) void nemi_fdg_trip_dial(fl_arr_PlaceTrip fl_a0, uint64_t fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		uint64_t q1 = (uint64_t)(fl_a1);
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(S_place_link_PlaceTrip));
		f_trip_dial(q0, q1);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) void nemi_fdg_trip_lost(fl_arr_PlaceTrip fl_a0, PlacePatience fl_a1, uint64_t fl_a2, int32_t fl_a3) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_place_link_PlacePatience q1 = fl_in_PlacePatience(fl_a1);
		uint64_t q2 = (uint64_t)(fl_a2);
		int32_t q3 = (int32_t)(fl_a3);
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(S_place_link_PlaceTrip));
		f_trip_lost(q0, q1, q2, q3);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) int32_t nemi_fdg_trip_look(fl_arr_PlaceTrip fl_a0, PlacePatience fl_a1, PlaceSight fl_a2, uint64_t fl_a3) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_place_link_PlacePatience q1 = fl_in_PlacePatience(fl_a1);
		S_place_link_PlaceSight q2 = fl_in_PlaceSight(fl_a2);
		uint64_t q3 = (uint64_t)(fl_a3);
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(S_place_link_PlaceTrip));
		int32_t x = f_trip_look(q0, q1, q2, q3);
		tn_lib_ok();
		int32_t r = (int32_t)(x);
		tn_lib_leave_num(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	int32_t r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) void nemi_fdg_trip_suspend(fl_arr_PlaceTrip fl_a0, uint64_t fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		uint64_t q1 = (uint64_t)(fl_a1);
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(S_place_link_PlaceTrip));
		f_trip_suspend(q0, q1);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) bool nemi_fdg_trip_resume(fl_arr_PlaceTrip fl_a0, PlacePatience fl_a1, uint64_t fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_place_link_PlacePatience q1 = fl_in_PlacePatience(fl_a1);
		uint64_t q2 = (uint64_t)(fl_a2);
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(S_place_link_PlaceTrip));
		uint8_t x = f_trip_resume(q0, q1, q2);
		tn_lib_ok();
		bool r = ((x) != 0);
		tn_lib_leave_num(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	bool r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) int64_t nemi_fdg_trip_ping(PlaceTrip fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_place_link_PlaceTrip q0 = fl_in_PlaceTrip(fl_a0);
		int64_t x = f_trip_ping(q0);
		tn_lib_ok();
		int64_t r = (int64_t)(x);
		tn_lib_leave_num(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	int64_t r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) void nemi_fdg_bot_start(fl_arr_PlaceBot fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(S_place_bot_PlaceBot));
		f_bot_start(q0);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) bool nemi_fdg_bot_tick(fl_arr_PlaceBot fl_a0, float fl_a1, bool fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		float q1 = (float)(fl_a1);
		uint8_t q2 = (uint8_t)((fl_a2) != 0);
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(S_place_bot_PlaceBot));
		uint8_t x = f_bot_tick(q0, q1, q2);
		tn_lib_ok();
		bool r = ((x) != 0);
		tn_lib_leave_num(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	bool r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) int32_t nemi_fdg_bot_choose(fl_arr_PlaceBot fl_a0, int32_t fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q1 = (int32_t)(fl_a1);
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(S_place_bot_PlaceBot));
		int32_t x = f_bot_choose(q0, q1);
		tn_lib_ok();
		int32_t r = (int32_t)(x);
		tn_lib_leave_num(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	int32_t r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) PlaceBotMove nemi_fdg_bot_think(fl_arr_PlaceBot fl_a0, PlaceBotView fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_place_bot_PlaceBotView q1 = fl_in_PlaceBotView(fl_a1);
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(S_place_bot_PlaceBot));
		S_place_bot_PlaceBotMove x = f_bot_think(q0, q1);
		tn_lib_ok();
		PlaceBotMove r = fl_out_PlaceBotMove(x);
		tn_lib_leave_num(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	PlaceBotMove r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_arr_str nemi_fdg_screen_texts(void) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * x = f_screen_texts();
		tn_lib_ok();
		fl_arr_str r = (fl_arr_str){ (fl_str *)tn_lib_out_strs(x), (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_arr_str r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) int32_t nemi_fdg_screen_over(fl_arr_ScreenMark fl_a0, fl_arr_ScreenHand fl_a1, fl_arr_ScreenZone fl_a2, fl_arr_ScreenEvent fl_a3, fl_arr_f64 fl_a4, float fl_a5, float fl_a6, float fl_a7) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		float q5 = (float)(fl_a5);
		float q6 = (float)(fl_a6);
		float q7 = (float)(fl_a7);
		int room = tn_lib_room(5);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(S_actor_screen_ScreenMark));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_actor_screen_ScreenHand));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(S_actor_screen_ScreenZone));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(S_actor_screen_ScreenEvent));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(double));
		int32_t x = f_screen_over(q0, q1, q2, q3, q4, q5, q6, q7);
		tn_lib_ok();
		int32_t r = (int32_t)(x);
		tn_lib_leave_num(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	int32_t r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) int32_t nemi_fdg_screen_panel(fl_arr_ScreenMark fl_a0, fl_arr_ScreenPanel fl_a1, fl_arr_int fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int room = tn_lib_room(3);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(S_actor_screen_ScreenMark));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_actor_screen_ScreenPanel));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(int32_t));
		int32_t x = f_screen_panel(q0, q1, q2);
		tn_lib_ok();
		int32_t r = (int32_t)(x);
		tn_lib_leave_num(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	int32_t r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) int32_t nemi_fdg_screen_wall(fl_arr_ScreenWall fl_a0, ScreenCircle fl_a1, double fl_a2, double fl_a3, double fl_a4) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_actor_screen_ScreenCircle q1 = fl_in_ScreenCircle(fl_a1);
		double q2 = (double)(fl_a2);
		double q3 = (double)(fl_a3);
		double q4 = (double)(fl_a4);
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(S_actor_screen_ScreenWall));
		int32_t x = f_screen_wall(q0, q1, q2, q3, q4);
		tn_lib_ok();
		int32_t r = (int32_t)(x);
		tn_lib_leave_num(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	int32_t r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) int32_t nemi_fdg_screen_feel(fl_arr_ScreenFeel fl_a0, int64_t fl_a1, int64_t fl_a2, int64_t fl_a3, int64_t fl_a4, bool fl_a5, double fl_a6) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int64_t q1 = (int64_t)(fl_a1);
		int64_t q2 = (int64_t)(fl_a2);
		int64_t q3 = (int64_t)(fl_a3);
		int64_t q4 = (int64_t)(fl_a4);
		uint8_t q5 = (uint8_t)((fl_a5) != 0);
		double q6 = (double)(fl_a6);
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(S_actor_screen_ScreenFeel));
		int32_t x = f_screen_feel(q0, q1, q2, q3, q4, q5, q6);
		tn_lib_ok();
		int32_t r = (int32_t)(x);
		tn_lib_leave_num(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	int32_t r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_arr_str nemi_fdg_touch_names(void) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * x = f_touch_names();
		tn_lib_ok();
		fl_arr_str r = (fl_arr_str){ (fl_str *)tn_lib_out_strs(x), (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_arr_str r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) int32_t nemi_fdg_touch_spots(fl_arr_TouchSpot fl_a0, TouchPlayer fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_actor_touch_TouchPlayer q1 = fl_in_TouchPlayer(fl_a1);
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(S_actor_touch_TouchSpot));
		int32_t x = f_touch_spots(q0, q1);
		tn_lib_ok();
		int32_t r = (int32_t)(x);
		tn_lib_leave_num(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	int32_t r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_str nemi_fdg_duel_map(int32_t fl_a0, int32_t fl_a1, int32_t fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q0 = (int32_t)(fl_a0);
		int32_t q1 = (int32_t)(fl_a1);
		int32_t q2 = (int32_t)(fl_a2);
		tn_str * x = f_duel_map(q0, q1, q2);
		tn_lib_ok();
		fl_str r = (fl_str){ tn_lib_cstr(x), (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_str r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) int32_t nemi_fdg_duel_verdict(fl_arr_int fl_a0, DuelRules fl_a1, int64_t fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_hero_duel_DuelRules q1 = fl_in_DuelRules(fl_a1);
		int64_t q2 = (int64_t)(fl_a2);
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(int32_t));
		int32_t x = f_duel_verdict(q0, q1, q2);
		tn_lib_ok();
		int32_t r = (int32_t)(x);
		tn_lib_leave_num(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	int32_t r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) void nemi_fdg_duel_steer(fl_arr_int fl_a0, int64_t fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int64_t q1 = (int64_t)(fl_a1);
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(int32_t));
		f_duel_steer(q0, q1);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) void nemi_fdg_duel_home(fl_arr_Fix fl_a0, int32_t fl_a1, int32_t fl_a2, int64_t fl_a3) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q1 = (int32_t)(fl_a1);
		int32_t q2 = (int32_t)(fl_a2);
		int64_t q3 = (int64_t)(fl_a3);
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(S_real_Fix));
		f_duel_home(q0, q1, q2, q3);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) void nemi_fdg_duel_press(fl_arr_Fix fl_a0, fl_arr_int fl_a1, int64_t fl_a2, DuelRules fl_a3) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int64_t q2 = (int64_t)(fl_a2);
		S_hero_duel_DuelRules q3 = fl_in_DuelRules(fl_a3);
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(S_real_Fix));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(int32_t));
		f_duel_press(q0, q1, q2, q3);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) int32_t nemi_fdg_duel_step(fl_arr_Fix fl_a0, fl_arr_int fl_a1, fl_arr_Fix fl_a2, fl_arr_int fl_a3, int32_t fl_a4, DuelRules fl_a5, int64_t fl_a6) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q4 = (int32_t)(fl_a4);
		S_hero_duel_DuelRules q5 = fl_in_DuelRules(fl_a5);
		int64_t q6 = (int64_t)(fl_a6);
		int room = tn_lib_room(4);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(S_real_Fix));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(int32_t));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(S_real_Fix));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(int32_t));
		int32_t x = f_duel_step(q0, q1, q2, q3, q4, q5, q6);
		tn_lib_ok();
		int32_t r = (int32_t)(x);
		tn_lib_leave_num(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	int32_t r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) int32_t nemi_fdg_duel_think(fl_arr_DuelThumbs fl_a0, fl_arr_long fl_a1, int32_t fl_a2, uint64_t fl_a3, fl_arr_Fix fl_a4, fl_arr_int fl_a5) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q2 = (int32_t)(fl_a2);
		uint64_t q3 = (uint64_t)(fl_a3);
		int room = tn_lib_room(4);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(S_hero_duel_DuelThumbs));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(int64_t));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(S_real_Fix));
		tn_arr * q5 = tn_lib_view_in(&room, (fl_a5).ptr, (fl_a5).len, sizeof(int32_t));
		int32_t x = f_duel_think(q0, q1, q2, q3, q4, q5);
		tn_lib_ok();
		int32_t r = (int32_t)(x);
		tn_lib_leave_num(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	int32_t r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) void nemi_fdg_duel_home_float(fl_arr_Float fl_a0, int32_t fl_a1, int32_t fl_a2, int64_t fl_a3) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q1 = (int32_t)(fl_a1);
		int32_t q2 = (int32_t)(fl_a2);
		int64_t q3 = (int64_t)(fl_a3);
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(S_real_Float));
		f_duel_home_float(q0, q1, q2, q3);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) void nemi_fdg_duel_press_float(fl_arr_Float fl_a0, fl_arr_int fl_a1, int64_t fl_a2, DuelRules fl_a3) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int64_t q2 = (int64_t)(fl_a2);
		S_hero_duel_DuelRules q3 = fl_in_DuelRules(fl_a3);
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(S_real_Float));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(int32_t));
		f_duel_press_float(q0, q1, q2, q3);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) int32_t nemi_fdg_duel_step_float(fl_arr_Float fl_a0, fl_arr_int fl_a1, fl_arr_Float fl_a2, fl_arr_int fl_a3, int32_t fl_a4, DuelRules fl_a5, int64_t fl_a6) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q4 = (int32_t)(fl_a4);
		S_hero_duel_DuelRules q5 = fl_in_DuelRules(fl_a5);
		int64_t q6 = (int64_t)(fl_a6);
		int room = tn_lib_room(4);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(S_real_Float));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(int32_t));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(S_real_Float));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(int32_t));
		int32_t x = f_duel_step_float(q0, q1, q2, q3, q4, q5, q6);
		tn_lib_ok();
		int32_t r = (int32_t)(x);
		tn_lib_leave_num(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	int32_t r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) int32_t nemi_fdg_duel_think_float(fl_arr_DuelThumbs fl_a0, fl_arr_long fl_a1, int32_t fl_a2, uint64_t fl_a3, fl_arr_Float fl_a4, fl_arr_int fl_a5) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q2 = (int32_t)(fl_a2);
		uint64_t q3 = (uint64_t)(fl_a3);
		int room = tn_lib_room(4);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(S_hero_duel_DuelThumbs));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(int64_t));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(S_real_Float));
		tn_arr * q5 = tn_lib_view_in(&room, (fl_a5).ptr, (fl_a5).len, sizeof(int32_t));
		int32_t x = f_duel_think_float(q0, q1, q2, q3, q4, q5);
		tn_lib_ok();
		int32_t r = (int32_t)(x);
		tn_lib_leave_num(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	int32_t r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) void nemi_fdg_battle_times(fl_arr_f64 fl_a0, fl_arr_f64 fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(double));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(double));
		f_battle_times(q0, q1);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) fl_str nemi_fdg_battle_line(fl_arr_long fl_a0, fl_arr_f64 fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(double));
		tn_str * x = f_battle_line(q0, q1);
		tn_lib_ok();
		fl_str r = (fl_str){ tn_lib_cstr(x), (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_str r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_arr_str nemi_fdg_hands_names(void) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * x = f_hands_names();
		tn_lib_ok();
		fl_arr_str r = (fl_arr_str){ (fl_str *)tn_lib_out_strs(x), (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_arr_str r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) void nemi_fdg_hands_press(fl_arr_ActorHands fl_a0, int32_t fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q1 = (int32_t)(fl_a1);
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(S_actor_hands_ActorHands));
		f_hands_press(q0, q1);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) void nemi_fdg_hands_let_go(fl_arr_ActorHands fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(S_actor_hands_ActorHands));
		f_hands_let_go(q0);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) void nemi_fdg_hands_forget(fl_arr_ActorHands fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(S_actor_hands_ActorHands));
		f_hands_forget(q0);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) ActorSaid nemi_fdg_hands_say(ActorHands fl_a0, float fl_a1, float fl_a2, bool fl_a3, bool fl_a4) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_actor_hands_ActorHands q0 = fl_in_ActorHands(fl_a0);
		float q1 = (float)(fl_a1);
		float q2 = (float)(fl_a2);
		uint8_t q3 = (uint8_t)((fl_a3) != 0);
		uint8_t q4 = (uint8_t)((fl_a4) != 0);
		S_actor_hands_ActorSaid x = f_hands_say(q0, q1, q2, q3, q4);
		tn_lib_ok();
		ActorSaid r = fl_out_ActorSaid(x);
		tn_lib_leave_num(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	ActorSaid r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) int32_t nemi_fdg_pad_kind(fl_str fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_str * q0 = tn_lib_str((fl_a0).ptr, (fl_a0).len);
		int32_t x = f_pad_kind(q0);
		tn_lib_ok();
		int32_t r = (int32_t)(x);
		tn_lib_leave_num(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	int32_t r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) PadPan nemi_fdg_pad_frame(fl_arr_PadHand fl_a0, fl_arr_f32 fl_a1, PadRules fl_a2, PadSticks fl_a3, float fl_a4, float fl_a5, float fl_a6, fl_arr_f32 fl_a7, fl_arr_int fl_a8, fl_arr_int fl_a9, fl_arr_PadSaid fl_a10) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_pad_cursor_PadRules q2 = fl_in_PadRules(fl_a2);
		S_pad_cursor_PadSticks q3 = fl_in_PadSticks(fl_a3);
		float q4 = (float)(fl_a4);
		float q5 = (float)(fl_a5);
		float q6 = (float)(fl_a6);
		int room = tn_lib_room(6);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(S_pad_cursor_PadHand));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(float));
		tn_arr * q7 = tn_lib_view_in(&room, (fl_a7).ptr, (fl_a7).len, sizeof(float));
		tn_arr * q8 = tn_lib_view_in(&room, (fl_a8).ptr, (fl_a8).len, sizeof(int32_t));
		tn_arr * q9 = tn_lib_view_in(&room, (fl_a9).ptr, (fl_a9).len, sizeof(int32_t));
		tn_arr * q10 = tn_lib_view_in(&room, (fl_a10).ptr, (fl_a10).len, sizeof(S_pad_cursor_PadSaid));
		S_pad_cursor_PadPan x = f_pad_frame(q0, q1, q2, q3, q4, q5, q6, q7, q8, q9, q10);
		tn_lib_ok();
		PadPan r = fl_out_PadPan(x);
		tn_lib_leave_num(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	PadPan r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) bool nemi_fdg_match_file_name(fl_str fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_str * q0 = tn_lib_str((fl_a0).ptr, (fl_a0).len);
		uint8_t x = f_match_file_name(q0);
		tn_lib_ok();
		bool r = ((x) != 0);
		tn_lib_leave_num(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	bool r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) int32_t nemi_fdg_match_file_kind(fl_str fl_a0, fl_str fl_a1, bool fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_str * q0 = tn_lib_str((fl_a0).ptr, (fl_a0).len);
		tn_str * q1 = tn_lib_str((fl_a1).ptr, (fl_a1).len);
		uint8_t q2 = (uint8_t)((fl_a2) != 0);
		int32_t x = f_match_file_kind(q0, q1, q2);
		tn_lib_ok();
		int32_t r = (int32_t)(x);
		tn_lib_leave_num(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	int32_t r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_arr_u8 nemi_fdg_match_file_head(fl_str fl_a0, fl_str fl_a1, uint64_t fl_a2, uint64_t fl_a3, bool fl_a4, int32_t fl_a5) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_str * q0 = tn_lib_str((fl_a0).ptr, (fl_a0).len);
		tn_str * q1 = tn_lib_str((fl_a1).ptr, (fl_a1).len);
		uint64_t q2 = (uint64_t)(fl_a2);
		uint64_t q3 = (uint64_t)(fl_a3);
		uint8_t q4 = (uint8_t)((fl_a4) != 0);
		int32_t q5 = (int32_t)(fl_a5);
		tn_arr * x = f_match_file_head(q0, q1, q2, q3, q4, q5);
		tn_lib_ok();
		fl_arr_u8 r = (fl_arr_u8){ (uint8_t *)(x)->p, (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_arr_u8 r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) MatchPlaces nemi_fdg_match_file_places(fl_arr_u8 fl_a0, bool fl_a1, fl_arr_int fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		uint8_t q1 = (uint8_t)((fl_a1) != 0);
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(uint8_t));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(int32_t));
		S_match_file_MatchPlaces x = f_match_file_places(q0, q1, q2);
		tn_lib_ok();
		MatchPlaces r = fl_out_MatchPlaces(x);
		tn_lib_leave_num(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	MatchPlaces r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_str nemi_fdg_pulse_route(fl_str fl_a0, fl_arr_u64 fl_a1, fl_arr_f32 fl_a2, fl_arr_int fl_a3) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_str * q0 = tn_lib_str((fl_a0).ptr, (fl_a0).len);
		int room = tn_lib_room(3);
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(uint64_t));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(float));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(int32_t));
		tn_str * x = f_pulse_route_read(q0, q1, q2, q3);
		tn_lib_ok();
		fl_str r = (fl_str){ tn_lib_cstr(x), (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_str r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) int64_t nemi_fdg_city_chance(uint64_t fl_a0, int32_t fl_a1) {
	tn_lib_ok();
	int64_t x = f_city_chance((uint64_t)(fl_a0), (int32_t)(fl_a1));
	return (int64_t)(x);
}
__attribute__((visibility("default"))) bool nemi_fdg_city_wander(fl_arr_CityThumb fl_a0, uint64_t fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		uint64_t q1 = (uint64_t)(fl_a1);
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(S_city_load_CityThumb));
		uint8_t x = f_city_wander(q0, q1);
		tn_lib_ok();
		bool r = ((x) != 0);
		tn_lib_leave_num(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	bool r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) void nemi_fdg_city_times(fl_arr_f64 fl_a0, fl_arr_f64 fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(double));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(double));
		f_city_times(q0, q1);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) fl_str nemi_fdg_city_run(fl_str fl_a0, fl_arr_long fl_a1, fl_arr_f64 fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_str * q0 = tn_lib_str((fl_a0).ptr, (fl_a0).len);
		int room = tn_lib_room(2);
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(int64_t));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(double));
		tn_str * x = f_city_run(q0, q1, q2);
		tn_lib_ok();
		fl_str r = (fl_str){ tn_lib_cstr(x), (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_str r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_str nemi_fdg_city_top(fl_arr_str fl_a0, fl_arr_long fl_a1, int64_t fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_strs((fl_a0).ptr, (fl_a0).len);
		int64_t q2 = (int64_t)(fl_a2);
		tn_arr * q1 = tn_lib_view((fl_a1).ptr, (fl_a1).len, sizeof(int64_t));
		tn_str * x = f_city_top(q0, q1, q2);
		tn_lib_ok();
		fl_str r = (fl_str){ tn_lib_cstr(x), (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_str r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_str nemi_fdg_city_state(fl_arr_long fl_a0, fl_arr_f64 fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(double));
		tn_str * x = f_city_state(q0, q1);
		tn_lib_ok();
		fl_str r = (fl_str){ tn_lib_cstr(x), (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_str r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_str nemi_fdg_city_far(fl_arr_long fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		tn_str * x = f_city_far(q0);
		tn_lib_ok();
		fl_str r = (fl_str){ tn_lib_cstr(x), (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_str r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_str nemi_fdg_place_opening(fl_arr_int fl_a0, bool fl_a1, bool fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		uint8_t q1 = (uint8_t)((fl_a1) != 0);
		uint8_t q2 = (uint8_t)((fl_a2) != 0);
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(int32_t));
		tn_str * x = f_place_opening(q0, q1, q2);
		tn_lib_ok();
		fl_str r = (fl_str){ tn_lib_cstr(x), (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_str r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_str nemi_fdg_place_state(fl_arr_long fl_a0, fl_arr_f64 fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(double));
		tn_str * x = f_place_state(q0, q1);
		tn_lib_ok();
		fl_str r = (fl_str){ tn_lib_cstr(x), (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_str r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_str nemi_fdg_place_bots(fl_str fl_a0, fl_arr_long fl_a1, fl_arr_f64 fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_str * q0 = tn_lib_str((fl_a0).ptr, (fl_a0).len);
		int room = tn_lib_room(2);
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(int64_t));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(double));
		tn_str * x = f_place_bots(q0, q1, q2);
		tn_lib_ok();
		fl_str r = (fl_str){ tn_lib_cstr(x), (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_str r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_str nemi_fdg_place_load(fl_arr_long fl_a0, fl_arr_f64 fl_a1, bool fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		uint8_t q2 = (uint8_t)((fl_a2) != 0);
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(double));
		tn_str * x = f_place_load(q0, q1, q2);
		tn_lib_ok();
		fl_str r = (fl_str){ tn_lib_cstr(x), (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_str r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_str nemi_fdg_match_ways(fl_str fl_a0, fl_arr_long fl_a1, fl_arr_f64 fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_str * q0 = tn_lib_str((fl_a0).ptr, (fl_a0).len);
		int room = tn_lib_room(2);
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(int64_t));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(double));
		tn_str * x = f_match_ways(q0, q1, q2);
		tn_lib_ok();
		fl_str r = (fl_str){ tn_lib_cstr(x), (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_str r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_str nemi_fdg_match_solver(fl_str fl_a0, fl_arr_long fl_a1, fl_arr_f64 fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_str * q0 = tn_lib_str((fl_a0).ptr, (fl_a0).len);
		int room = tn_lib_room(2);
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(int64_t));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(double));
		tn_str * x = f_match_solver(q0, q1, q2);
		tn_lib_ok();
		fl_str r = (fl_str){ tn_lib_cstr(x), (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_str r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) int32_t nemi_fdg_match_row(double fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		double q0 = (double)(fl_a0);
		int32_t x = f_match_row(q0);
		tn_lib_ok();
		int32_t r = (int32_t)(x);
		tn_lib_leave_num(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	int32_t r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_str nemi_fdg_match_rows(fl_arr_long fl_a0, fl_arr_f64 fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(double));
		tn_str * x = f_match_rows(q0, q1);
		tn_lib_ok();
		fl_str r = (fl_str){ tn_lib_cstr(x), (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_str r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_str nemi_fdg_match_profile(fl_arr_str fl_a0, fl_arr_long fl_a1, int64_t fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_strs((fl_a0).ptr, (fl_a0).len);
		int64_t q2 = (int64_t)(fl_a2);
		tn_arr * q1 = tn_lib_view((fl_a1).ptr, (fl_a1).len, sizeof(int64_t));
		tn_str * x = f_match_profile(q0, q1, q2);
		tn_lib_ok();
		fl_str r = (fl_str){ tn_lib_cstr(x), (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_str r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_str nemi_fdg_match_group(fl_str fl_a0, bool fl_a1, fl_arr_long fl_a2, double fl_a3) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_str * q0 = tn_lib_str((fl_a0).ptr, (fl_a0).len);
		uint8_t q1 = (uint8_t)((fl_a1) != 0);
		double q3 = (double)(fl_a3);
		tn_arr * q2 = tn_lib_view((fl_a2).ptr, (fl_a2).len, sizeof(int64_t));
		tn_str * x = f_match_group(q0, q1, q2, q3);
		tn_lib_ok();
		fl_str r = (fl_str){ tn_lib_cstr(x), (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_str r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_str nemi_fdg_match_player(fl_str fl_a0, fl_arr_long fl_a1, fl_arr_str fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_str * q0 = tn_lib_str((fl_a0).ptr, (fl_a0).len);
		tn_arr * q2 = tn_lib_strs((fl_a2).ptr, (fl_a2).len);
		tn_arr * q1 = tn_lib_view((fl_a1).ptr, (fl_a1).len, sizeof(int64_t));
		tn_str * x = f_match_player(q0, q1, q2);
		tn_lib_ok();
		fl_str r = (fl_str){ tn_lib_cstr(x), (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_str r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_arr_str nemi_fdg_card_pages(fl_arr_str fl_a0, fl_str fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_strs((fl_a0).ptr, (fl_a0).len);
		tn_str * q1 = tn_lib_str((fl_a1).ptr, (fl_a1).len);
		tn_arr * x = f_card_pages(q0, q1);
		tn_lib_ok();
		fl_arr_str r = (fl_arr_str){ (fl_str *)tn_lib_out_strs(x), (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_arr_str r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_str nemi_fdg_card_name(fl_str fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_str * q0 = tn_lib_str((fl_a0).ptr, (fl_a0).len);
		tn_str * x = f_card_name(q0);
		tn_lib_ok();
		fl_str r = (fl_str){ tn_lib_cstr(x), (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_str r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_str nemi_fdg_card_back(fl_str fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_str * q0 = tn_lib_str((fl_a0).ptr, (fl_a0).len);
		tn_str * x = f_card_back(q0);
		tn_lib_ok();
		fl_str r = (fl_str){ tn_lib_cstr(x), (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_str r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_arr_int nemi_fdg_card_cells(int32_t fl_a0, fl_arr_int fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q0 = (int32_t)(fl_a0);
		tn_arr * q1 = tn_lib_view((fl_a1).ptr, (fl_a1).len, sizeof(int32_t));
		tn_arr * x = f_card_cells(q0, q1);
		tn_lib_ok();
		fl_arr_int r = (fl_arr_int){ (int32_t *)(x)->p, (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_arr_int r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_str nemi_fdg_card_cell(int32_t fl_a0, int32_t fl_a1, int32_t fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q0 = (int32_t)(fl_a0);
		int32_t q1 = (int32_t)(fl_a1);
		int32_t q2 = (int32_t)(fl_a2);
		tn_str * x = f_card_cell(q0, q1, q2);
		tn_lib_ok();
		fl_str r = (fl_str){ tn_lib_cstr(x), (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_str r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_str nemi_fdg_card_size(int32_t fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q0 = (int32_t)(fl_a0);
		tn_str * x = f_card_size(q0);
		tn_lib_ok();
		fl_str r = (fl_str){ tn_lib_cstr(x), (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_str r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_str nemi_fdg_mark_frame(float fl_a0, float fl_a1, float fl_a2, float fl_a3, float fl_a4) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		float q0 = (float)(fl_a0);
		float q1 = (float)(fl_a1);
		float q2 = (float)(fl_a2);
		float q3 = (float)(fl_a3);
		float q4 = (float)(fl_a4);
		tn_str * x = f_mark_frame(q0, q1, q2, q3, q4);
		tn_lib_ok();
		fl_str r = (fl_str){ tn_lib_cstr(x), (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_str r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_str nemi_fdg_mark_counter(float fl_a0, float fl_a1, float fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		float q0 = (float)(fl_a0);
		float q1 = (float)(fl_a1);
		float q2 = (float)(fl_a2);
		tn_str * x = f_mark_counter(q0, q1, q2);
		tn_lib_ok();
		fl_str r = (fl_str){ tn_lib_cstr(x), (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_str r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_str nemi_fdg_mark_button(float fl_a0, float fl_a1, float fl_a2, float fl_a3, float fl_a4) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		float q0 = (float)(fl_a0);
		float q1 = (float)(fl_a1);
		float q2 = (float)(fl_a2);
		float q3 = (float)(fl_a3);
		float q4 = (float)(fl_a4);
		tn_str * x = f_mark_button(q0, q1, q2, q3, q4);
		tn_lib_ok();
		fl_str r = (fl_str){ tn_lib_cstr(x), (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_str r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_arr_str nemi_fdg_mark_flag(float fl_a0, float fl_a1, float fl_a2, vec3 fl_a3) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		float q0 = (float)(fl_a0);
		float q1 = (float)(fl_a1);
		float q2 = (float)(fl_a2);
		S_vec3 q3 = fl_in_vec3(fl_a3);
		tn_arr * x = f_mark_flag(q0, q1, q2, q3);
		tn_lib_ok();
		fl_arr_str r = (fl_arr_str){ (fl_str *)tn_lib_out_strs(x), (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_arr_str r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_arr_str nemi_fdg_mark_strokes(fl_arr_f32 fl_a0, float fl_a1, vec3 fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		float q1 = (float)(fl_a1);
		S_vec3 q2 = fl_in_vec3(fl_a2);
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(float));
		tn_arr * x = f_mark_strokes(q0, q1, q2);
		tn_lib_ok();
		fl_arr_str r = (fl_arr_str){ (fl_str *)tn_lib_out_strs(x), (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_arr_str r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_str nemi_fdg_mark_ring(float fl_a0, float fl_a1, float fl_a2, bool fl_a3) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		float q0 = (float)(fl_a0);
		float q1 = (float)(fl_a1);
		float q2 = (float)(fl_a2);
		uint8_t q3 = (uint8_t)((fl_a3) != 0);
		tn_str * x = f_mark_ring(q0, q1, q2, q3);
		tn_lib_ok();
		fl_str r = (fl_str){ tn_lib_cstr(x), (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_str r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_str nemi_fdg_mark_sent(float fl_a0, float fl_a1, float fl_a2, float fl_a3, float fl_a4, bool fl_a5, bool fl_a6) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		float q0 = (float)(fl_a0);
		float q1 = (float)(fl_a1);
		float q2 = (float)(fl_a2);
		float q3 = (float)(fl_a3);
		float q4 = (float)(fl_a4);
		uint8_t q5 = (uint8_t)((fl_a5) != 0);
		uint8_t q6 = (uint8_t)((fl_a6) != 0);
		tn_str * x = f_mark_sent(q0, q1, q2, q3, q4, q5, q6);
		tn_lib_ok();
		fl_str r = (fl_str){ tn_lib_cstr(x), (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_str r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_str nemi_fdg_mark_line(float fl_a0, float fl_a1, float fl_a2, float fl_a3, float fl_a4) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		float q0 = (float)(fl_a0);
		float q1 = (float)(fl_a1);
		float q2 = (float)(fl_a2);
		float q3 = (float)(fl_a3);
		float q4 = (float)(fl_a4);
		tn_str * x = f_mark_line(q0, q1, q2, q3, q4);
		tn_lib_ok();
		fl_str r = (fl_str){ tn_lib_cstr(x), (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_str r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_str nemi_fdg_mark_hint(float fl_a0, float fl_a1, float fl_a2, float fl_a3, float fl_a4, float fl_a5, bool fl_a6) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		float q0 = (float)(fl_a0);
		float q1 = (float)(fl_a1);
		float q2 = (float)(fl_a2);
		float q3 = (float)(fl_a3);
		float q4 = (float)(fl_a4);
		float q5 = (float)(fl_a5);
		uint8_t q6 = (uint8_t)((fl_a6) != 0);
		tn_str * x = f_mark_hint(q0, q1, q2, q3, q4, q5, q6);
		tn_lib_ok();
		fl_str r = (fl_str){ tn_lib_cstr(x), (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_str r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) int32_t nemi_fdg_place_settings(fl_arr_u8 fl_a0, fl_arr_TextSpot fl_a1, fl_arr_f32 *fl_out) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(uint8_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_game_data_TextSpot));
		int32_t r;
		tn_enum * x = f_place_settings(q0, q1);
		tn_lib_ok();
#if __SIZEOF_POINTER__ == 8
		if (((tn_enum *)x)->tag == 0) { if (fl_out) *fl_out = (fl_arr_f32){ (float *)(((V_caa9cd69_9 *)x)->f0)->p, (((V_caa9cd69_9 *)x)->f0)->len }; r = 0; }
		else { tn_lib_fail((((V_93a359bc_10 *)x)->f0)->d, (((V_93a359bc_10 *)x)->f0)->len, -1); r = 1; }
#else
		if (((tn_enum *)x)->tag == 0) { if (fl_out) *fl_out = (fl_arr_f32){ (float *)(((V_9cbc26ad_9 *)x)->f0)->p, (((V_9cbc26ad_9 *)x)->f0)->len }; r = 0; }
		else { tn_lib_fail((((V_ea9277c9_10 *)x)->f0)->d, (((V_ea9277c9_10 *)x)->f0)->len, -1); r = 1; }
#endif
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	int32_t r;
	r = 101;
	return r;
}
__attribute__((visibility("default"))) int32_t nemi_fdg_place_delivery(fl_arr_u8 fl_a0, fl_arr_TextSpot fl_a1, int32_t fl_a2, fl_arr_int *fl_out) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q2 = (int32_t)(fl_a2);
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(uint8_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_game_data_TextSpot));
		int32_t r;
		tn_enum * x = f_place_delivery(q0, q1, q2);
		tn_lib_ok();
#if __SIZEOF_POINTER__ == 8
		if (((tn_enum *)x)->tag == 0) { if (fl_out) *fl_out = (fl_arr_int){ (int32_t *)(((V_caa9cd69_11 *)x)->f0)->p, (((V_caa9cd69_11 *)x)->f0)->len }; r = 0; }
		else { tn_lib_fail((((V_93a359bc_12 *)x)->f0)->d, (((V_93a359bc_12 *)x)->f0)->len, -1); r = 1; }
#else
		if (((tn_enum *)x)->tag == 0) { if (fl_out) *fl_out = (fl_arr_int){ (int32_t *)(((V_9cbc26ad_11 *)x)->f0)->p, (((V_9cbc26ad_11 *)x)->f0)->len }; r = 0; }
		else { tn_lib_fail((((V_ea9277c9_12 *)x)->f0)->d, (((V_ea9277c9_12 *)x)->f0)->len, -1); r = 1; }
#endif
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	int32_t r;
	r = 101;
	return r;
}
__attribute__((visibility("default"))) fl_arr_str nemi_fdg_city_deals(fl_str fl_a0, fl_str fl_a1, DealDoor fl_a2, fl_arr_DealWare fl_a3, fl_arr_str fl_a4, fl_arr_Deal fl_a5) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_str * q0 = tn_lib_str((fl_a0).ptr, (fl_a0).len);
		tn_str * q1 = tn_lib_str((fl_a1).ptr, (fl_a1).len);
		S_city_deals_DealDoor q2 = fl_in_DealDoor(fl_a2);
		tn_arr * q4 = tn_lib_strs((fl_a4).ptr, (fl_a4).len);
		int room = tn_lib_room(2);
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(S_city_deals_DealWare));
		tn_arr * q5 = tn_lib_view_in(&room, (fl_a5).ptr, (fl_a5).len, sizeof(S_city_deals_Deal));
		tn_arr * x = f_city_deals_at(q0, q1, q2, q3, q4, q5);
		tn_lib_ok();
		fl_arr_str r = (fl_arr_str){ (fl_str *)tn_lib_out_strs(x), (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_arr_str r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) int32_t nemi_fdg_city_door(fl_arr_long fl_a0, int64_t fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int64_t q1 = (int64_t)(fl_a1);
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		int32_t x = f_city_door(q0, q1);
		tn_lib_ok();
		int32_t r = (int32_t)(x);
		tn_lib_leave_num(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	int32_t r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_arr_u8 nemi_fdg_zip_pack(fl_arr_str fl_a0, fl_arr_u8 fl_a1, fl_arr_int fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_strs((fl_a0).ptr, (fl_a0).len);
		int room = tn_lib_room(2);
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(uint8_t));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(int32_t));
		tn_arr * x = f_zip_pack(q0, q1, q2);
		tn_lib_ok();
		fl_arr_u8 r = (fl_arr_u8){ (uint8_t *)(x)->p, (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_arr_u8 r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_arr_str nemi_fdg_lobby_install(fl_str fl_a0, fl_arr_u64 fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_str * q0 = tn_lib_str((fl_a0).ptr, (fl_a0).len);
		tn_arr * q1 = tn_lib_view((fl_a1).ptr, (fl_a1).len, sizeof(uint64_t));
		tn_arr * x = f_lobby_install(q0, q1);
		tn_lib_ok();
		fl_arr_str r = (fl_arr_str){ (fl_str *)tn_lib_out_strs(x), (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_arr_str r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_str nemi_fdg_lobby_installed(uint64_t fl_a0, fl_str fl_a1, fl_str fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		uint64_t q0 = (uint64_t)(fl_a0);
		tn_str * q1 = tn_lib_str((fl_a1).ptr, (fl_a1).len);
		tn_str * q2 = tn_lib_str((fl_a2).ptr, (fl_a2).len);
		tn_str * x = f_lobby_installed(q0, q1, q2);
		tn_lib_ok();
		fl_str r = (fl_str){ tn_lib_cstr(x), (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_str r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_str nemi_fdg_lobby_clock(int64_t fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int64_t q0 = (int64_t)(fl_a0);
		tn_str * x = f_lobby_clock(q0);
		tn_lib_ok();
		fl_str r = (fl_str){ tn_lib_cstr(x), (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_str r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) int32_t nemi_fdg_lobby_queue(int32_t fl_a0, bool fl_a1) {
	tn_lib_ok();
	int32_t x = f_lobby_queue((int32_t)(fl_a0), (uint8_t)((fl_a1) != 0));
	return (int32_t)(x);
}
__attribute__((visibility("default"))) fl_str nemi_fdg_lobby_note(int32_t fl_a0, bool fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q0 = (int32_t)(fl_a0);
		uint8_t q1 = (uint8_t)((fl_a1) != 0);
		tn_str * x = f_lobby_note(q0, q1);
		tn_lib_ok();
		fl_str r = (fl_str){ tn_lib_cstr(x), (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_str r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) int32_t nemi_fdg_lobby_doors(int32_t fl_a0, int32_t fl_a1, int32_t fl_a2, bool fl_a3) {
	tn_lib_ok();
	int32_t x = f_lobby_doors((int32_t)(fl_a0), (int32_t)(fl_a1), (int32_t)(fl_a2), (uint8_t)((fl_a3) != 0));
	return (int32_t)(x);
}
__attribute__((visibility("default"))) fl_arr_str nemi_fdg_lobby_seats(LobbyRoom fl_a0, bool fl_a1, fl_arr_LobbySeat fl_a2, fl_arr_int fl_a3) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_lobby_LobbyRoom q0 = fl_in_LobbyRoom(fl_a0);
		uint8_t q1 = (uint8_t)((fl_a1) != 0);
		int room = tn_lib_room(2);
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(S_lobby_LobbySeat));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(int32_t));
		tn_arr * x = f_lobby_seats(q0, q1, q2, q3);
		tn_lib_ok();
		fl_arr_str r = (fl_arr_str){ (fl_str *)tn_lib_out_strs(x), (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_arr_str r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) float nemi_fdg_load_reach(float fl_a0, float fl_a1, float fl_a2) {
	tn_lib_ok();
	float x = f_load_reach((float)(fl_a0), (float)(fl_a1), (float)(fl_a2));
	return (float)(x);
}
__attribute__((visibility("default"))) float nemi_fdg_load_far(float fl_a0, float fl_a1, float fl_a2) {
	tn_lib_ok();
	float x = f_load_far((float)(fl_a0), (float)(fl_a1), (float)(fl_a2));
	return (float)(x);
}
__attribute__((visibility("default"))) void nemi_fdg_load_marks(fl_arr_LoadThing fl_a0, fl_arr_LoadKind fl_a1, vec2 fl_a2, float fl_a3, float fl_a4, bool fl_a5, fl_arr_int fl_a6) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_vec2 q2 = fl_in_vec2(fl_a2);
		float q3 = (float)(fl_a3);
		float q4 = (float)(fl_a4);
		uint8_t q5 = (uint8_t)((fl_a5) != 0);
		int room = tn_lib_room(3);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(S_load_plan_LoadThing));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_load_plan_LoadKind));
		tn_arr * q6 = tn_lib_view_in(&room, (fl_a6).ptr, (fl_a6).len, sizeof(int32_t));
		f_load_marks(q0, q1, q2, q3, q4, q5, q6);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) void nemi_fdg_load_tasks(fl_arr_int fl_a0, fl_arr_LoadKind fl_a1, float fl_a2, bool fl_a3, bool fl_a4, fl_arr_int fl_a5) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		float q2 = (float)(fl_a2);
		uint8_t q3 = (uint8_t)((fl_a3) != 0);
		uint8_t q4 = (uint8_t)((fl_a4) != 0);
		int room = tn_lib_room(3);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(int32_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_load_plan_LoadKind));
		tn_arr * q5 = tn_lib_view_in(&room, (fl_a5).ptr, (fl_a5).len, sizeof(int32_t));
		f_load_tasks(q0, q1, q2, q3, q4, q5);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) int32_t nemi_fdg_load_nearest(fl_arr_LoadThing fl_a0, fl_arr_LoadKind fl_a1, vec2 fl_a2, fl_arr_int fl_a3) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_vec2 q2 = fl_in_vec2(fl_a2);
		int room = tn_lib_room(3);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(S_load_plan_LoadThing));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_load_plan_LoadKind));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(int32_t));
		int32_t x = f_load_nearest(q0, q1, q2, q3);
		tn_lib_ok();
		int32_t r = (int32_t)(x);
		tn_lib_leave_num(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	int32_t r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) int32_t nemi_fdg_load_warmup(fl_str fl_a0, int32_t fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_str * q0 = tn_lib_str((fl_a0).ptr, (fl_a0).len);
		int32_t q1 = (int32_t)(fl_a1);
		int32_t x = f_load_warmup(q0, q1);
		tn_lib_ok();
		int32_t r = (int32_t)(x);
		tn_lib_leave_num(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	int32_t r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) float nemi_fdg_load_progress(float fl_a0, float fl_a1, int32_t fl_a2, bool fl_a3) {
	tn_lib_ok();
	float x = f_load_progress((float)(fl_a0), (float)(fl_a1), (int32_t)(fl_a2), (uint8_t)((fl_a3) != 0));
	return (float)(x);
}
__attribute__((visibility("default"))) fl_str nemi_fdg_ecology_page(fl_arr_EcologyGround fl_a0, fl_arr_EcologyTree fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(S_ecology_page_EcologyGround));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_ecology_page_EcologyTree));
		tn_str * x = f_ecology_page_of(q0, q1);
		tn_lib_ok();
		fl_str r = (fl_str){ tn_lib_cstr(x), (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_str r;
	memset(&r, 0, sizeof r);
	return r;
}

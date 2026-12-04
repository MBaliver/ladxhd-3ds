// Generated. Do not edit.
#include "types_impl.h"
void ::ProjectZ::Base::Box::__cinit() {
        ::ProjectZ::Base::Box::Empty = ::ProjectZ::Base::Box{};
}
void ::ProjectZ::Base::InputHandler::__cinit() {
        ::ProjectZ::Base::InputHandler::MergeControllerInput = true;
        ::ProjectZ::Base::InputHandler::_gamePadStates = ::System::Array<::Microsoft::Xna::Framework::Input::GamePadState>::New(4);
        ::ProjectZ::Base::InputHandler::_lastGamePadStates = ::System::Array<::Microsoft::Xna::Framework::Input::GamePadState>::New(4);
        ::ProjectZ::Base::InputHandler::_gamePadAccuracy = 0.2f;
        ::ProjectZ::Base::InputHandler::_textInputBuffer = __S(0);
        ::ProjectZ::Base::InputHandler::_gamePadIndex = 0;
        ::ProjectZ::Base::InputHandler::_digitalButtons = ::System::Array<::Microsoft::Xna::Framework::Input::Buttons>::Of({static_cast<::Microsoft::Xna::Framework::Input::Buttons>(4096), static_cast<::Microsoft::Xna::Framework::Input::Buttons>(8192), static_cast<::Microsoft::Xna::Framework::Input::Buttons>(16384), static_cast<::Microsoft::Xna::Framework::Input::Buttons>(32768), static_cast<::Microsoft::Xna::Framework::Input::Buttons>(32), static_cast<::Microsoft::Xna::Framework::Input::Buttons>(16), static_cast<::Microsoft::Xna::Framework::Input::Buttons>(2048), static_cast<::Microsoft::Xna::Framework::Input::Buttons>(256), static_cast<::Microsoft::Xna::Framework::Input::Buttons>(512), static_cast<::Microsoft::Xna::Framework::Input::Buttons>(64), static_cast<::Microsoft::Xna::Framework::Input::Buttons>(128), static_cast<::Microsoft::Xna::Framework::Input::Buttons>(1), static_cast<::Microsoft::Xna::Framework::Input::Buttons>(2), static_cast<::Microsoft::Xna::Framework::Input::Buttons>(4), static_cast<::Microsoft::Xna::Framework::Input::Buttons>(8)});
        ::ProjectZ::Base::InputHandler::_useAnalogTriggerFallback = true;
}
void ::ProjectZ::Base::RectangleF::__cinit() {
        ::ProjectZ::Base::RectangleF::Empty = ::ProjectZ::Base::RectangleF{};
}
void ::ProjectZ::Base::UI::UiManager::__cinit() {
        ::ProjectZ::Base::UI::UiManager::HideOverlay = false;
}
void ::ProjectZ::Base::UI::UiRectangle::__cinit() {
        ::ProjectZ::Base::UI::UiRectangle::OpaqueHudColor = ::Microsoft::Xna::Framework::Color(238, 222, 188); // 3DS port (hand edit): warm parchment HUD boxes
}
void ::ProjectZ::InGame::Overlay::AchievementOverlay::__cinit() {
        ::ProjectZ::InGame::Overlay::AchievementOverlay::_pending = ::System::gc_new<::System::Collections::Generic::Queue<int32_t>>();
}
void ::ProjectZ::InGame::Overlay::DungeonOverlay::__cinit() {
        ::ProjectZ::InGame::Overlay::DungeonOverlay::DungeonPoint = ::Microsoft::Xna::Framework::Point(6, 0);
}
void ::ProjectZ::InGame::Overlay::InventoryOverlay::__cinit() {
        ::ProjectZ::InGame::Overlay::InventoryOverlay::RecItemselection = ::Microsoft::Xna::Framework::Rectangle(0, 0, 30, 20);
}
void ::ProjectZ::InGame::Overlay::ItemSlotOverlay::__cinit() {
        ::ProjectZ::InGame::Overlay::ItemSlotOverlay::RecItemselection = ::Microsoft::Xna::Framework::Rectangle(6, 29, 30, 20);
        ::ProjectZ::InGame::Overlay::ItemSlotOverlay::DistX = 2;
        ::ProjectZ::InGame::Overlay::ItemSlotOverlay::DistY = 2;
}
void ::ProjectZ::InGame::Things::Values::__cinit() {
        ::ProjectZ::InGame::Things::Values::VersionString = __S(366);
        ::ProjectZ::InGame::Things::Values::ColorBackgroundLight = (::Microsoft::Xna::Framework::Color::get_Black() * 0.8f);
        ::ProjectZ::InGame::Things::Values::ColorBackgroundDark = (::Microsoft::Xna::Framework::Color::get_Black() * 0.85f);
        ::ProjectZ::InGame::Things::Values::ColorUiEditor = (::Microsoft::Xna::Framework::Color(41, 57, 85) * 0.85f);
        ::ProjectZ::InGame::Things::Values::TextboxBackgroundColor = (::Microsoft::Xna::Framework::Color(0, 0, 0) * 0.85f);
        ::ProjectZ::InGame::Things::Values::TextboxBlurColor = ::Microsoft::Xna::Framework::Color(255, 255, 255, 255);
        ::ProjectZ::InGame::Things::Values::MapTransitionColor = ::Microsoft::Xna::Framework::Color(0, 0, 0, 255);
        ::ProjectZ::InGame::Things::Values::MapFirstTransitionColor = ::Microsoft::Xna::Framework::Color(0, 0, 0, 255);
        ::ProjectZ::InGame::Things::Values::OverlayBackgroundColor = (::Microsoft::Xna::Framework::Color(255, 255, 190) * 0.55f);
        ::ProjectZ::InGame::Things::Values::OverlayBackgroundBlurColor = ::Microsoft::Xna::Framework::Color(255, 255, 255, 255);
        ::ProjectZ::InGame::Things::Values::PathDataFolder = __S(367);
        ::ProjectZ::InGame::Things::Values::TileSize = 16;
        ::ProjectZ::InGame::Things::Values::FieldWidth = 160;
        ::ProjectZ::InGame::Things::Values::FieldHeight = 128;
        ::ProjectZ::InGame::Things::Values::ToolBarHeight = 40;
        ::ProjectZ::InGame::Things::Values::LayerBackground = 0;
        ::ProjectZ::InGame::Things::Values::LayerBottom = 1;
        ::ProjectZ::InGame::Things::Values::LayerPlayer = 2;
        ::ProjectZ::InGame::Things::Values::LayerTop = 3;
        ::ProjectZ::InGame::Things::Values::LightLayer0 = 0;
        ::ProjectZ::InGame::Things::Values::LightLayer1 = 1;
        ::ProjectZ::InGame::Things::Values::LightLayer2 = 2;
        ::ProjectZ::InGame::Things::Values::LightLayer3 = 3;
        ::ProjectZ::InGame::Things::Values::HandItemSlots = 6;
        ::ProjectZ::InGame::Things::Values::MinWidth = 380;
        ::ProjectZ::InGame::Things::Values::MenuHeaderSize = 0.2;
        ::ProjectZ::InGame::Things::Values::MenuContentSize = 0.7;
        ::ProjectZ::InGame::Things::Values::MenuFooterSize = 0.2;
        ::ProjectZ::InGame::Things::Values::LetterWidth = 8;
        ::ProjectZ::InGame::Things::Values::LetterHeight = 8;
        ::ProjectZ::InGame::Things::Values::GameSaveBlackScreen = 250;
        ::ProjectZ::InGame::Things::Values::GameRespawnBlackScreen = 250;
        ::ProjectZ::InGame::Things::Values::ShadowHeightDefault = 0.75f;
        ::ProjectZ::InGame::Things::Values::ShadowRotationDefault = 0.0f;
        ::ProjectZ::InGame::Things::Values::SaveRetries = 10;
        ::ProjectZ::InGame::Things::Values::LoadRetries = 10;
}
void ::ProjectZ::InGame::Things::GameManager::__cinit() {
        ::ProjectZ::InGame::Things::GameManager::CloakGreen = 0;
        ::ProjectZ::InGame::Things::GameManager::CloakBlue = 1;
        ::ProjectZ::InGame::Things::GameManager::CloakRed = 2;
        ::ProjectZ::InGame::Things::GameManager::_dungeonItemTypes = ::System::Array<::System::String*>::Of({__S(98), __S(99), __S(100)});
        ::ProjectZ::InGame::Things::GameManager::_dungeonItemLocations = ::System::Array<::System::String*>::Of({__S(397), __S(398), __S(399), __S(400), __S(401), __S(402), __S(403), __S(404), __S(405)});
        ::ProjectZ::InGame::Things::GameManager::_equipmentTypes = ::System::Array<::System::String*>::Of({__S(406), __S(407), __S(80), __S(81), __S(408), __S(409), __S(410), __S(411), __S(412), __S(413), __S(414), __S(415), __S(111), __S(79), __S(85), __S(83), __S(114)});
}
void ::ProjectZ::InGame::Things::GameSettings::__cinit() {
        ::ProjectZ::InGame::Things::GameSettings::MenuBorder = 0;
        ::ProjectZ::InGame::Things::GameSettings::ClassicSword = false;
        ::ProjectZ::InGame::Things::GameSettings::StoreSavePos = false;
        ::ProjectZ::InGame::Things::GameSettings::Autosave = true;
        ::ProjectZ::InGame::Things::GameSettings::SharedStorage = false;
        ::ProjectZ::InGame::Things::GameSettings::LastSavePos = 0;
        ::ProjectZ::InGame::Things::GameSettings::ItemsOnRight = false;
        ::ProjectZ::InGame::Things::GameSettings::HideAchievement = false;
        ::ProjectZ::InGame::Things::GameSettings::StreamAssets = false;
        ::ProjectZ::InGame::Things::GameSettings::ThreadMapLoad = false;
        ::ProjectZ::InGame::Things::GameSettings::MapTeleport = 0;
        ::ProjectZ::InGame::Things::GameSettings::VarWidthFont = false;
        ::ProjectZ::InGame::Things::GameSettings::NoHelperText = false;
        ::ProjectZ::InGame::Things::GameSettings::DialogSkip = false;
        ::ProjectZ::InGame::Things::GameSettings::Uncensored = false;
        ::ProjectZ::InGame::Things::GameSettings::Unmissables = false;
        ::ProjectZ::InGame::Things::GameSettings::PhotosColor = false;
        ::ProjectZ::InGame::Things::GameSettings::NoAnimalDamage = false;
        ::ProjectZ::InGame::Things::GameSettings::CameraMode = 0;
        ::ProjectZ::InGame::Things::GameSettings::ModernFogEnabled = true;
        ::ProjectZ::InGame::Things::GameSettings::ModernFogDungeon = true;
        ::ProjectZ::InGame::Things::GameSettings::ModernFogSharp = 0.25f;
        ::ProjectZ::InGame::Things::GameSettings::ModernFogOpacity = 0.95f;
        ::ProjectZ::InGame::Things::GameSettings::ModernFogFade = 250;
        ::ProjectZ::InGame::Things::GameSettings::ClassicBorder = 1;
        ::ProjectZ::InGame::Things::GameSettings::ClassicAlpha = 1.0f;
        ::ProjectZ::InGame::Things::GameSettings::ClassicBias = 0;
        ::ProjectZ::InGame::Things::GameSettings::ClassicScrolling = true;
        ::ProjectZ::InGame::Things::GameSettings::ClassicScaling = true;
        ::ProjectZ::InGame::Things::GameSettings::ClassicItemDrop = false;
        ::ProjectZ::InGame::Things::GameSettings::CameraLock = true;
        ::ProjectZ::InGame::Things::GameSettings::SmoothCamera = true;
        ::ProjectZ::InGame::Things::GameSettings::ClassicOverworld = false;
        ::ProjectZ::InGame::Things::GameSettings::ClassicHouses = false;
        ::ProjectZ::InGame::Things::GameSettings::ClassicCaves = false;
        ::ProjectZ::InGame::Things::GameSettings::ClassicDungeons = false;
        ::ProjectZ::InGame::Things::GameSettings::ClassicCastle = false;
        ::ProjectZ::InGame::Things::GameSettings::ClassicEgg = false;
        ::ProjectZ::InGame::Things::GameSettings::Classic2DMaps = false;
        ::ProjectZ::InGame::Things::GameSettings::ClassicBosses = false;
        ::ProjectZ::InGame::Things::GameSettings::WindowWidth = 0;
        ::ProjectZ::InGame::Things::GameSettings::WindowHeight = 0;
        ::ProjectZ::InGame::Things::GameSettings::WindowPosX = (-2147483647-1);
        ::ProjectZ::InGame::Things::GameSettings::WindowPosY = (-2147483647-1);
        ::ProjectZ::InGame::Things::GameSettings::GameScale = (::ProjectZ::Game1::MaxGameScale + 1);
        ::ProjectZ::InGame::Things::GameSettings::UiScale = 11;
        ::ProjectZ::InGame::Things::GameSettings::ScreenMode = 0;
        ::ProjectZ::InGame::Things::GameSettings::VerticalSync = true;
        ::ProjectZ::InGame::Things::GameSettings::DisableUiBlur = true; // 3DS port (hand edit): no UI blur
        ::ProjectZ::InGame::Things::GameSettings::PixelSnapping = false;
        ::ProjectZ::InGame::Things::GameSettings::PixelGrid = false;
        ::ProjectZ::InGame::Things::GameSettings::EpilepsySafe = false;
        ::ProjectZ::InGame::Things::GameSettings::SeqScaleAmplify = 0;
        ::ProjectZ::InGame::Things::GameSettings::ColorCorrection = false;
        ::ProjectZ::InGame::Things::GameSettings::EnableShadows = true;
        ::ProjectZ::InGame::Things::GameSettings::FogEffects = true;
        ::ProjectZ::InGame::Things::GameSettings::GlobalLights = true;
        ::ProjectZ::InGame::Things::GameSettings::ObjectLights = true;
        ::ProjectZ::InGame::Things::GameSettings::ScreenShake = true;
        ::ProjectZ::InGame::Things::GameSettings::ExScreenShake = false;
        ::ProjectZ::InGame::Things::GameSettings::ClassicSprites = false;
        ::ProjectZ::InGame::Things::GameSettings::_musicVolume = 100;
        ::ProjectZ::InGame::Things::GameSettings::_effectVolume = 100;
        ::ProjectZ::InGame::Things::GameSettings::ClassicMusic = false;
        ::ProjectZ::InGame::Things::GameSettings::MuteInactive = true;
        ::ProjectZ::InGame::Things::GameSettings::HeartBeep = true;
        ::ProjectZ::InGame::Things::GameSettings::MutePowerups = false;
        ::ProjectZ::InGame::Things::GameSettings::MuteAchievement = false;
        ::ProjectZ::InGame::Things::GameSettings::DeadZone = 0.1f;
        ::ProjectZ::InGame::Things::GameSettings::Controller = __S(48);
        ::ProjectZ::InGame::Things::GameSettings::TriggersScale = false;
        ::ProjectZ::InGame::Things::GameSettings::SixButtons = false;
        ::ProjectZ::InGame::Things::GameSettings::SwapButtons = false;
        ::ProjectZ::InGame::Things::GameSettings::OldMovement = false;
        ::ProjectZ::InGame::Things::GameSettings::DigitalAnalog = false;
        ::ProjectZ::InGame::Things::GameSettings::TouchGridSize = 20;
        ::ProjectZ::InGame::Things::GameSettings::TouchControls = 1;
        ::ProjectZ::InGame::Things::GameSettings::TouchMovement = 0;
        ::ProjectZ::InGame::Things::GameSettings::TouchOpacity = 60;
        ::ProjectZ::InGame::Things::GameSettings::ShadowOpacity = 15;
        ::ProjectZ::InGame::Things::GameSettings::TouchScaling = 7;
        ::ProjectZ::InGame::Things::GameSettings::TouchSticks = false;
        ::ProjectZ::InGame::Things::GameSettings::TouchLayout = ::System::gc_new<::System::Collections::Generic::Dictionary<::System::String*, ::Microsoft::Xna::Framework::Vector2>>();
        ::ProjectZ::InGame::Things::GameSettings::EnemyBonusHP = 0;
        ::ProjectZ::InGame::Things::GameSettings::DamageFactor = 4;
        ::ProjectZ::InGame::Things::GameSettings::DmgCooldown = 16;
        ::ProjectZ::InGame::Things::GameSettings::MoveSpeedAdded = 0.0f;
        ::ProjectZ::InGame::Things::GameSettings::NoHeartDrops = false;
        ::ProjectZ::InGame::Things::GameSettings::NoDamageLaunch = false;
        ::ProjectZ::InGame::Things::GameSettings::MirrorReflects = false;
        ::ProjectZ::InGame::Things::GameSettings::SwGrabNormal = true;
        ::ProjectZ::InGame::Things::GameSettings::SwGrabWorldItem = false;
        ::ProjectZ::InGame::Things::GameSettings::SwGrabFairy = false;
        ::ProjectZ::InGame::Things::GameSettings::SwGrabSmallKey = false;
        ::ProjectZ::InGame::Things::GameSettings::SwBoomerang = false;
        ::ProjectZ::InGame::Things::GameSettings::SwSmackBombs = false;
        ::ProjectZ::InGame::Things::GameSettings::SwMissileBlock = false;
        ::ProjectZ::InGame::Things::GameSettings::SwBreakPots = false;
        ::ProjectZ::InGame::Things::GameSettings::SwBeamShrubs = false;
        ::ProjectZ::InGame::Things::GameSettings::ChInvincibility = false;
        ::ProjectZ::InGame::Things::GameSettings::ChInfinRupees = false;
        ::ProjectZ::InGame::Things::GameSettings::ChInfinPowder = false;
        ::ProjectZ::InGame::Things::GameSettings::ChInfinBombs = false;
        ::ProjectZ::InGame::Things::GameSettings::ChInfinArrows = false;
        ::ProjectZ::InGame::Things::GameSettings::ChNoClipping = false;
        ::ProjectZ::InGame::Things::GameSettings::ChOneHitKills = false;
        ::ProjectZ::InGame::Things::GameSettings::ChGiveAllItems = false;
}
void ::ProjectZ::InGame::Things::ItemDropTable::__cinit() {
        ::ProjectZ::InGame::Things::ItemDropTable::ItemDrops = ::System::Array<::ProjectZ::InGame::Things::ItemDropTable_LootTable>::Of({::ProjectZ::InGame::Things::ItemDropTable_LootTable(__S(459), 0, 0), ::ProjectZ::InGame::Things::ItemDropTable_LootTable(__S(77), 25, 50), ::ProjectZ::InGame::Things::ItemDropTable_LootTable(__S(77), 50, 50), ::ProjectZ::InGame::Things::ItemDropTable_LootTable(__S(77), 100, 100), ::ProjectZ::InGame::Things::ItemDropTable_LootTable(__S(82), 25, 50), ::ProjectZ::InGame::Things::ItemDropTable_LootTable(__S(82), 50, 50), ::ProjectZ::InGame::Things::ItemDropTable_LootTable(__S(82), 100, 100), ::ProjectZ::InGame::Things::ItemDropTable_LootTable(__S(473), 25, 50), ::ProjectZ::InGame::Things::ItemDropTable_LootTable(__S(473), 50, 50), ::ProjectZ::InGame::Things::ItemDropTable_LootTable(__S(473), 100, 100), ::ProjectZ::InGame::Things::ItemDropTable_LootTable(__S(474), 100, 100), ::ProjectZ::InGame::Things::ItemDropTable_LootTable(__S(475), 100, 100), ::ProjectZ::InGame::Things::ItemDropTable_LootTable(__S(476), 100, 100), ::ProjectZ::InGame::Things::ItemDropTable_LootTable(__S(477), 100, 100)});
        ::ProjectZ::InGame::Things::ItemDropTable::RandomDrops = ::System::Array<::ProjectZ::InGame::Things::ItemDropTable_RandomTable>::Of({::ProjectZ::InGame::Things::ItemDropTable_RandomTable(__S(77)), ::ProjectZ::InGame::Things::ItemDropTable_RandomTable(__S(82)), ::ProjectZ::InGame::Things::ItemDropTable_RandomTable(__S(474)), ::ProjectZ::InGame::Things::ItemDropTable_RandomTable(__S(77)), ::ProjectZ::InGame::Things::ItemDropTable_RandomTable(__S(82)), ::ProjectZ::InGame::Things::ItemDropTable_RandomTable(__S(474)), ::ProjectZ::InGame::Things::ItemDropTable_RandomTable(__S(475)), ::ProjectZ::InGame::Things::ItemDropTable_RandomTable(__S(473))});
}
void ::ProjectZ::InGame::Things::GameMath::__cinit() {
        ::ProjectZ::InGame::Things::GameMath::_rand = ::System::gc_new<::System::Random>();
}
void ::ProjectZ::InGame::Controls::ControlHandler::__cinit() {
        ::ProjectZ::InGame::Controls::ControlHandler::ButtonDictionary = ::System::gc_new<::System::Collections::Generic::Dictionary<::ProjectZ::InGame::Controls::CButtons, ::ProjectZ::InGame::Controls::ButtonMapper*>>();
        ::ProjectZ::InGame::Controls::ControlHandler::ConfirmButton = ::ProjectZ::InGame::Controls::CButtons::A;
        ::ProjectZ::InGame::Controls::ControlHandler::CancelButton = ::ProjectZ::InGame::Controls::CButtons::B;
        ::ProjectZ::InGame::Controls::ControlHandler::ControllerIndex = 0;
        ::ProjectZ::InGame::Controls::ControlHandler::reverse_trendy_labels = false;
        ::ProjectZ::InGame::Controls::ControlHandler::reverse_teleport_labels = false;
        ::ProjectZ::InGame::Controls::ControlHandler::reverse_settings_labels = false;
        ::ProjectZ::InGame::Controls::ControlHandler::ButtonIndexMap = ([&]() -> ::System::Collections::Generic::Dictionary<::System::String*, int32_t>* { auto __t1 = ::System::gc_new<::System::Collections::Generic::Dictionary<::System::String*, int32_t>>(); __t1->set_Item(__S(17), 0); __t1->set_Item(__S(622), 1); __t1->set_Item(__S(623), 2); __t1->set_Item(__S(624), 3); __t1->set_Item(__S(625), 4); __t1->set_Item(__S(626), 5); __t1->set_Item(__S(627), 6); __t1->set_Item(__S(628), 7); __t1->set_Item(__S(629), 8); __t1->set_Item(__S(630), 9); return __t1; }());
}
void ::ProjectZ::InGame::Controls::VirtualController::__cinit() {
        ::ProjectZ::InGame::Controls::VirtualController::_buttons = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::Controls::VirtualButton*>>();
        ::ProjectZ::InGame::Controls::VirtualController::DPadButtonAlpha = (static_cast<float>(::ProjectZ::InGame::Things::GameSettings::TouchOpacity) * 0.01f);
        ::ProjectZ::InGame::Controls::VirtualController::DPadShadowAlpha = (static_cast<float>(::ProjectZ::InGame::Things::GameSettings::ShadowOpacity) * 0.01f);
        ::ProjectZ::InGame::Controls::VirtualController::menu = true;
        ::ProjectZ::InGame::Controls::VirtualController::LayoutKeys = ::System::Array<::System::String*>::Of({__S(654), __S(17), __S(622), __S(623), __S(624), __S(632), __S(633), __S(634), __S(635), __S(655), __S(656), __S(640), __S(630), __S(657), __S(658), __S(659)});
        ::ProjectZ::InGame::Controls::VirtualController::EditGridColor = (::Microsoft::Xna::Framework::Color::get_DodgerBlue() * 0.35f);
}
void ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::__cinit() {
        ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::DirectionOffset = ::System::Array<::Microsoft::Xna::Framework::Vector2>::Of({::Microsoft::Xna::Framework::Vector2(-1.0f, 0.0f), ::Microsoft::Xna::Framework::Vector2(0.0f, -1.0f), ::Microsoft::Xna::Framework::Vector2(1.0f, 0.0f), ::Microsoft::Xna::Framework::Vector2(0.0f, 1.0f)});
}
void ::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::__cinit() {
        ::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index = 0;
        ::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Mask = (1 << ::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index);
}
void ::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::__cinit() {
        ::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index = 1;
        ::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Mask = (1 << ::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index);
}
void ::ProjectZ::InGame::GameObjects::Base::Components::BlurDrawComponent::__cinit() {
        ::ProjectZ::InGame::GameObjects::Base::Components::BlurDrawComponent::Index = 16;
        ::ProjectZ::InGame::GameObjects::Base::Components::BlurDrawComponent::Mask = (1 << ::ProjectZ::InGame::GameObjects::Base::Components::BlurDrawComponent::Index);
}
void ::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::__cinit() {
        ::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index = 4;
        ::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Mask = (1 << ::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index);
}
void ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::__cinit() {
        ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index = 2;
        ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Mask = (1 << ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index);
}
void ::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::__cinit() {
        ::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index = 5;
        ::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Mask = (1 << ::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index);
}
void ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::__cinit() {
        ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index = 6;
        ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Mask = (1 << ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index);
}
void ::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent::__cinit() {
        ::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent::Index = 3;
        ::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent::Mask = (1 << ::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent::Index);
}
void ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::__cinit() {
        ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index = 10;
        ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Mask = (1 << ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index);
}
void ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::__cinit() {
        ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index = 7;
        ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Mask = (1 << ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index);
}
void ::ProjectZ::InGame::GameObjects::Base::Components::InteractComponent::__cinit() {
        ::ProjectZ::InGame::GameObjects::Base::Components::InteractComponent::Index = 8;
        ::ProjectZ::InGame::GameObjects::Base::Components::InteractComponent::Mask = (1 << ::ProjectZ::InGame::GameObjects::Base::Components::InteractComponent::Index);
}
void ::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent::__cinit() {
        ::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent::Index = 14;
        ::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent::Mask = (1 << ::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent::Index);
}
void ::ProjectZ::InGame::GameObjects::Base::Components::LightDrawComponent::__cinit() {
        ::ProjectZ::InGame::GameObjects::Base::Components::LightDrawComponent::Index = 9;
        ::ProjectZ::InGame::GameObjects::Base::Components::LightDrawComponent::Mask = (1 << ::ProjectZ::InGame::GameObjects::Base::Components::LightDrawComponent::Index);
}
void ::ProjectZ::InGame::GameObjects::Base::Components::MovingSolidComponent::__cinit() {
        ::ProjectZ::InGame::GameObjects::Base::Components::MovingSolidComponent::Index = 17;
        ::ProjectZ::InGame::GameObjects::Base::Components::MovingSolidComponent::Mask = (1 << ::ProjectZ::InGame::GameObjects::Base::Components::MovingSolidComponent::Index);
}
void ::ProjectZ::InGame::GameObjects::Base::Components::ObjectCollisionComponent::__cinit() {
        ::ProjectZ::InGame::GameObjects::Base::Components::ObjectCollisionComponent::Index = 11;
        ::ProjectZ::InGame::GameObjects::Base::Components::ObjectCollisionComponent::Mask = (1 << ::ProjectZ::InGame::GameObjects::Base::Components::ObjectCollisionComponent::Index);
}
void ::ProjectZ::InGame::GameObjects::Base::Components::OcarinaListenerComponent::__cinit() {
        ::ProjectZ::InGame::GameObjects::Base::Components::OcarinaListenerComponent::Index = 15;
        ::ProjectZ::InGame::GameObjects::Base::Components::OcarinaListenerComponent::Mask = (1 << ::ProjectZ::InGame::GameObjects::Base::Components::OcarinaListenerComponent::Index);
}
void ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::__cinit() {
        ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index = 13;
        ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Mask = (1 << ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index);
}
void ::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::__cinit() {
        ::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index = 12;
        ::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Mask = (1 << ::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index);
}
void ::ProjectZ::InGame::GameObjects::Enemies::EnemyBooBuddy::__cinit() {
        ::ProjectZ::InGame::GameObjects::Enemies::EnemyBooBuddy::_positionRadiant = 0.76f;
}
void ::ProjectZ::InGame::GameObjects::Enemies::EnemyWaterTektite::__cinit() {
        ::ProjectZ::InGame::GameObjects::Enemies::EnemyWaterTektite::Directions = ::System::Array<::Microsoft::Xna::Framework::Vector2>::Of({::Microsoft::Xna::Framework::Vector2(-1.0f, -1.0f), ::Microsoft::Xna::Framework::Vector2(-1.0f, 1.0f), ::Microsoft::Xna::Framework::Vector2(1.0f, 1.0f), ::Microsoft::Xna::Framework::Vector2(1.0f, -1.0f)});
}
void ::ProjectZ::InGame::GameObjects::Effects::ObjPowerupSparks::__cinit() {
        ::ProjectZ::InGame::GameObjects::Effects::ObjPowerupSparks::_convergeOffset = ::Microsoft::Xna::Framework::Vector2(-4.0f, -28.0f);
}
void ::ProjectZ::InGame::GameObjects::Things::ObjLeafClassic::__cinit() {
        ::ProjectZ::InGame::GameObjects::Things::ObjLeafClassic::FrameData = reinterpret_cast<::System::Array2<::System::ValueTuple<int32_t, int32_t, ::Microsoft::Xna::Framework::Graphics::SpriteEffects>>*>(::System::Array2<::System::ValueTuple<int32_t, int32_t, ::Microsoft::Xna::Framework::Graphics::SpriteEffects>>::Of({{::System::ValueTuple<int32_t, int32_t, ::Microsoft::Xna::Framework::Graphics::SpriteEffects>(::System::ValueTuple<int32_t, int32_t, ::Microsoft::Xna::Framework::Graphics::SpriteEffects>(-4, 2, static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0))), ::System::ValueTuple<int32_t, int32_t, ::Microsoft::Xna::Framework::Graphics::SpriteEffects>(4, -5, static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(3)), ::System::ValueTuple<int32_t, int32_t, ::Microsoft::Xna::Framework::Graphics::SpriteEffects>(::System::ValueTuple<int32_t, int32_t, ::Microsoft::Xna::Framework::Graphics::SpriteEffects>(6, 5, static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0))), ::System::ValueTuple<int32_t, int32_t, ::Microsoft::Xna::Framework::Graphics::SpriteEffects>(::System::ValueTuple<int32_t, int32_t, ::Microsoft::Xna::Framework::Graphics::SpriteEffects>(10, 1, static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(1)))}, {::System::ValueTuple<int32_t, int32_t, ::Microsoft::Xna::Framework::Graphics::SpriteEffects>(::System::ValueTuple<int32_t, int32_t, ::Microsoft::Xna::Framework::Graphics::SpriteEffects>(-1, 1, static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0))), ::System::ValueTuple<int32_t, int32_t, ::Microsoft::Xna::Framework::Graphics::SpriteEffects>(4, -7, static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(3)), ::System::ValueTuple<int32_t, int32_t, ::Microsoft::Xna::Framework::Graphics::SpriteEffects>(::System::ValueTuple<int32_t, int32_t, ::Microsoft::Xna::Framework::Graphics::SpriteEffects>(6, 8, static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0))), ::System::ValueTuple<int32_t, int32_t, ::Microsoft::Xna::Framework::Graphics::SpriteEffects>(::System::ValueTuple<int32_t, int32_t, ::Microsoft::Xna::Framework::Graphics::SpriteEffects>(7, 2, static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(1)))}, {::System::ValueTuple<int32_t, int32_t, ::Microsoft::Xna::Framework::Graphics::SpriteEffects>(::System::ValueTuple<int32_t, int32_t, ::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0, 0, static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(1))), ::System::ValueTuple<int32_t, int32_t, ::Microsoft::Xna::Framework::Graphics::SpriteEffects>(2, -8, static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(3)), ::System::ValueTuple<int32_t, int32_t, ::Microsoft::Xna::Framework::Graphics::SpriteEffects>(::System::ValueTuple<int32_t, int32_t, ::Microsoft::Xna::Framework::Graphics::SpriteEffects>(4, 4, static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(1))), ::System::ValueTuple<int32_t, int32_t, ::Microsoft::Xna::Framework::Graphics::SpriteEffects>(::System::ValueTuple<int32_t, int32_t, ::Microsoft::Xna::Framework::Graphics::SpriteEffects>(7, 10, static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(1)))}, {::System::ValueTuple<int32_t, int32_t, ::Microsoft::Xna::Framework::Graphics::SpriteEffects>(::System::ValueTuple<int32_t, int32_t, ::Microsoft::Xna::Framework::Graphics::SpriteEffects>(1, -2, static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(1))), ::System::ValueTuple<int32_t, int32_t, ::Microsoft::Xna::Framework::Graphics::SpriteEffects>(1, 4, static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(3)), ::System::ValueTuple<int32_t, int32_t, ::Microsoft::Xna::Framework::Graphics::SpriteEffects>(::System::ValueTuple<int32_t, int32_t, ::Microsoft::Xna::Framework::Graphics::SpriteEffects>(5, 4, static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(1))), ::System::ValueTuple<int32_t, int32_t, ::Microsoft::Xna::Framework::Graphics::SpriteEffects>(::System::ValueTuple<int32_t, int32_t, ::Microsoft::Xna::Framework::Graphics::SpriteEffects>(7, 12, static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(1)))}, {::System::ValueTuple<int32_t, int32_t, ::Microsoft::Xna::Framework::Graphics::SpriteEffects>(::System::ValueTuple<int32_t, int32_t, ::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0, -3, static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(1))), ::System::ValueTuple<int32_t, int32_t, ::Microsoft::Xna::Framework::Graphics::SpriteEffects>(-2, 4, static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(3)), ::System::ValueTuple<int32_t, int32_t, ::Microsoft::Xna::Framework::Graphics::SpriteEffects>(::System::ValueTuple<int32_t, int32_t, ::Microsoft::Xna::Framework::Graphics::SpriteEffects>(8, 8, static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(1))), ::System::ValueTuple<int32_t, int32_t, ::Microsoft::Xna::Framework::Graphics::SpriteEffects>(::System::ValueTuple<int32_t, int32_t, ::Microsoft::Xna::Framework::Graphics::SpriteEffects>(9, 14, static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(1)))}, {::System::ValueTuple<int32_t, int32_t, ::Microsoft::Xna::Framework::Graphics::SpriteEffects>(::System::ValueTuple<int32_t, int32_t, ::Microsoft::Xna::Framework::Graphics::SpriteEffects>(-1, -4, static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0))), ::System::ValueTuple<int32_t, int32_t, ::Microsoft::Xna::Framework::Graphics::SpriteEffects>(::System::ValueTuple<int32_t, int32_t, ::Microsoft::Xna::Framework::Graphics::SpriteEffects>(-6, 4, static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(2))), ::System::ValueTuple<int32_t, int32_t, ::Microsoft::Xna::Framework::Graphics::SpriteEffects>(::System::ValueTuple<int32_t, int32_t, ::Microsoft::Xna::Framework::Graphics::SpriteEffects>(9, 8, static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(1))), ::System::ValueTuple<int32_t, int32_t, ::Microsoft::Xna::Framework::Graphics::SpriteEffects>(::System::ValueTuple<int32_t, int32_t, ::Microsoft::Xna::Framework::Graphics::SpriteEffects>(10, 15, static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0)))}, {::System::ValueTuple<int32_t, int32_t, ::Microsoft::Xna::Framework::Graphics::SpriteEffects>(::System::ValueTuple<int32_t, int32_t, ::Microsoft::Xna::Framework::Graphics::SpriteEffects>(-2, -5, static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0))), ::System::ValueTuple<int32_t, int32_t, ::Microsoft::Xna::Framework::Graphics::SpriteEffects>(::System::ValueTuple<int32_t, int32_t, ::Microsoft::Xna::Framework::Graphics::SpriteEffects>(-7, 3, static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(2))), ::System::ValueTuple<int32_t, int32_t, ::Microsoft::Xna::Framework::Graphics::SpriteEffects>(::System::ValueTuple<int32_t, int32_t, ::Microsoft::Xna::Framework::Graphics::SpriteEffects>(12, 8, static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0))), ::System::ValueTuple<int32_t, int32_t, ::Microsoft::Xna::Framework::Graphics::SpriteEffects>(::System::ValueTuple<int32_t, int32_t, ::Microsoft::Xna::Framework::Graphics::SpriteEffects>(11, 17, static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0)))}, {::System::ValueTuple<int32_t, int32_t, ::Microsoft::Xna::Framework::Graphics::SpriteEffects>(::System::ValueTuple<int32_t, int32_t, ::Microsoft::Xna::Framework::Graphics::SpriteEffects>(-3, -6, static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0))), ::System::ValueTuple<int32_t, int32_t, ::Microsoft::Xna::Framework::Graphics::SpriteEffects>(::System::ValueTuple<int32_t, int32_t, ::Microsoft::Xna::Framework::Graphics::SpriteEffects>(-9, 1, static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(2))), ::System::ValueTuple<int32_t, int32_t, ::Microsoft::Xna::Framework::Graphics::SpriteEffects>(::System::ValueTuple<int32_t, int32_t, ::Microsoft::Xna::Framework::Graphics::SpriteEffects>(13, 9, static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0))), ::System::ValueTuple<int32_t, int32_t, ::Microsoft::Xna::Framework::Graphics::SpriteEffects>(::System::ValueTuple<int32_t, int32_t, ::Microsoft::Xna::Framework::Graphics::SpriteEffects>(12, 15, static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0)))}}));
        ::ProjectZ::InGame::GameObjects::Things::ObjLeafClassic::SwampTint = ::Microsoft::Xna::Framework::Color(139, 100, 60);
}
void ::ProjectZ::InGame::GameObjects::Things::ObjMusic::__cinit() {
        ::ProjectZ::InGame::GameObjects::Things::ObjMusic::SongToDungeon = ([&]() -> ::System::Collections::Generic::Dictionary<int32_t, int32_t>* { auto __t1 = ::System::gc_new<::System::Collections::Generic::Dictionary<int32_t, int32_t>>(); __t1->Add(19, 1); __t1->Add(20, 2); __t1->Add(21, 3); __t1->Add(22, 4); __t1->Add(74, 5); __t1->Add(87, 6); __t1->Add(90, 7); __t1->Add(89, 8); return __t1; }());
}
void ::ProjectZ::InGame::GameObjects::Things::ObjOverworldTeleporter::__cinit() {
        ::ProjectZ::InGame::GameObjects::Things::ObjOverworldTeleporter::TeleporterDictionary = ::System::gc_new<::System::Collections::Generic::Dictionary<int32_t, ::ProjectZ::InGame::GameObjects::Things::ObjOverworldTeleporter*>>();
}
void ::ProjectZ::InGame::GameObjects::EnemyLives::__cinit() {
        ::ProjectZ::InGame::GameObjects::EnemyLives::AnglerFry = 1;
        ::ProjectZ::InGame::GameObjects::EnemyLives::AntiFairy = 4;
        ::ProjectZ::InGame::GameObjects::EnemyLives::AntiKirby = 8;
        ::ProjectZ::InGame::GameObjects::EnemyLives::ArmMimic = 4;
        ::ProjectZ::InGame::GameObjects::EnemyLives::Armos = 4;
        ::ProjectZ::InGame::GameObjects::EnemyLives::Beetle = 1;
        ::ProjectZ::InGame::GameObjects::EnemyLives::Bloober = 1;
        ::ProjectZ::InGame::GameObjects::EnemyLives::Bomber = 3;
        ::ProjectZ::InGame::GameObjects::EnemyLives::Bombite = 4;
        ::ProjectZ::InGame::GameObjects::EnemyLives::BombiteGreen = 4;
        ::ProjectZ::InGame::GameObjects::EnemyLives::BonePutter = 1;
        ::ProjectZ::InGame::GameObjects::EnemyLives::BonePutterWing = 3;
        ::ProjectZ::InGame::GameObjects::EnemyLives::BooBuddy = 4;
        ::ProjectZ::InGame::GameObjects::EnemyLives::BuzzBlob = 4;
        ::ProjectZ::InGame::GameObjects::EnemyLives::CamoGoblin = 1;
        ::ProjectZ::InGame::GameObjects::EnemyLives::CheepCheep = 1;
        ::ProjectZ::InGame::GameObjects::EnemyLives::Crab = 2;
        ::ProjectZ::InGame::GameObjects::EnemyLives::Crow = 2;
        ::ProjectZ::InGame::GameObjects::EnemyLives::Darknut = 2;
        ::ProjectZ::InGame::GameObjects::EnemyLives::DarknutSpear = 2;
        ::ProjectZ::InGame::GameObjects::EnemyLives::Fish = 1;
        ::ProjectZ::InGame::GameObjects::EnemyLives::FlyingTile = 1;
        ::ProjectZ::InGame::GameObjects::EnemyLives::Gel = 1;
        ::ProjectZ::InGame::GameObjects::EnemyLives::Ghini = 8;
        ::ProjectZ::InGame::GameObjects::EnemyLives::GhiniGiant = 8;
        ::ProjectZ::InGame::GameObjects::EnemyLives::Gibdo = 6;
        ::ProjectZ::InGame::GameObjects::EnemyLives::Goomba = 1;
        ::ProjectZ::InGame::GameObjects::EnemyLives::GopongaFlower = 4;
        ::ProjectZ::InGame::GameObjects::EnemyLives::GopongaGiant = 4;
        ::ProjectZ::InGame::GameObjects::EnemyLives::GreenZol = 1;
        ::ProjectZ::InGame::GameObjects::EnemyLives::HardhatBeetle = 4;
        ::ProjectZ::InGame::GameObjects::EnemyLives::IronMask = 2;
        ::ProjectZ::InGame::GameObjects::EnemyLives::Karakoro = 2;
        ::ProjectZ::InGame::GameObjects::EnemyLives::Keese = 1;
        ::ProjectZ::InGame::GameObjects::EnemyLives::Leever = 2;
        ::ProjectZ::InGame::GameObjects::EnemyLives::LikeLike = 2;
        ::ProjectZ::InGame::GameObjects::EnemyLives::MadBomber = 4;
        ::ProjectZ::InGame::GameObjects::EnemyLives::MaskMimic = 2;
        ::ProjectZ::InGame::GameObjects::EnemyLives::MiniMoldorm = 2;
        ::ProjectZ::InGame::GameObjects::EnemyLives::Moblin = 2;
        ::ProjectZ::InGame::GameObjects::EnemyLives::MoblinSword = 2;
        ::ProjectZ::InGame::GameObjects::EnemyLives::MoblinPig = 2;
        ::ProjectZ::InGame::GameObjects::EnemyLives::MoblinPigSword = 2;
        ::ProjectZ::InGame::GameObjects::EnemyLives::Octorok = 1;
        ::ProjectZ::InGame::GameObjects::EnemyLives::OctorokWinged = 1;
        ::ProjectZ::InGame::GameObjects::EnemyLives::Pairodd = 2;
        ::ProjectZ::InGame::GameObjects::EnemyLives::Peahat = 1;
        ::ProjectZ::InGame::GameObjects::EnemyLives::Pincer = 2;
        ::ProjectZ::InGame::GameObjects::EnemyLives::PiranhaPlant = 1;
        ::ProjectZ::InGame::GameObjects::EnemyLives::Pokey = 2;
        ::ProjectZ::InGame::GameObjects::EnemyLives::PokeyPart = 1;
        ::ProjectZ::InGame::GameObjects::EnemyLives::PolsVoice = 4;
        ::ProjectZ::InGame::GameObjects::EnemyLives::Raven = 2;
        ::ProjectZ::InGame::GameObjects::EnemyLives::RedZol = 1;
        ::ProjectZ::InGame::GameObjects::EnemyLives::RiverZora = 1;
        ::ProjectZ::InGame::GameObjects::EnemyLives::Rope = 1;
        ::ProjectZ::InGame::GameObjects::EnemyLives::SeaUrchin = 1;
        ::ProjectZ::InGame::GameObjects::EnemyLives::ShroudedStalfos = 2;
        ::ProjectZ::InGame::GameObjects::EnemyLives::SpikedBeetle = 2;
        ::ProjectZ::InGame::GameObjects::EnemyLives::SpinyBeetle = 1;
        ::ProjectZ::InGame::GameObjects::EnemyLives::StalfosGreen = 2;
        ::ProjectZ::InGame::GameObjects::EnemyLives::StalfosKnight = 2;
        ::ProjectZ::InGame::GameObjects::EnemyLives::StalfosOrange = 2;
        ::ProjectZ::InGame::GameObjects::EnemyLives::Star = 1;
        ::ProjectZ::InGame::GameObjects::EnemyLives::Tektite = 2;
        ::ProjectZ::InGame::GameObjects::EnemyLives::Vacuum = 1;
        ::ProjectZ::InGame::GameObjects::EnemyLives::Vire = 3;
        ::ProjectZ::InGame::GameObjects::EnemyLives::WaterTektite = 1;
        ::ProjectZ::InGame::GameObjects::EnemyLives::Wizzrobe = 4;
        ::ProjectZ::InGame::GameObjects::EnemyLives::Zombie = 1;
        ::ProjectZ::InGame::GameObjects::EnemyLives::ArmosKnight = 12;
        ::ProjectZ::InGame::GameObjects::EnemyLives::BaCSoldier = 8;
        ::ProjectZ::InGame::GameObjects::EnemyLives::Blaino = 8;
        ::ProjectZ::InGame::GameObjects::EnemyLives::CueBall = 8;
        ::ProjectZ::InGame::GameObjects::EnemyLives::DesertLanmola = 8;
        ::ProjectZ::InGame::GameObjects::EnemyLives::DodongoSnake = 3;
        ::ProjectZ::InGame::GameObjects::EnemyLives::GiantBuzzBlob = 12;
        ::ProjectZ::InGame::GameObjects::EnemyLives::Ghoma = 12;
        ::ProjectZ::InGame::GameObjects::EnemyLives::GrimCreeperFly = 1;
        ::ProjectZ::InGame::GameObjects::EnemyLives::Hinox = 8;
        ::ProjectZ::InGame::GameObjects::EnemyLives::KingMoblin = 8;
        ::ProjectZ::InGame::GameObjects::EnemyLives::MStalfos = 3;
        ::ProjectZ::InGame::GameObjects::EnemyLives::MStalfosMid = 2;
        ::ProjectZ::InGame::GameObjects::EnemyLives::RollingBones = 8;
        ::ProjectZ::InGame::GameObjects::EnemyLives::Smasher = 8;
        ::ProjectZ::InGame::GameObjects::EnemyLives::StoneHinox = 8;
        ::ProjectZ::InGame::GameObjects::EnemyLives::TurtleRock = 16;
        ::ProjectZ::InGame::GameObjects::EnemyLives::AnglerFish = 10;
        ::ProjectZ::InGame::GameObjects::EnemyLives::EvilEagle = 12;
        ::ProjectZ::InGame::GameObjects::EnemyLives::Facade = 18;
        ::ProjectZ::InGame::GameObjects::EnemyLives::F_GiantZol = 3;
        ::ProjectZ::InGame::GameObjects::EnemyLives::F_Agahnim = 4;
        ::ProjectZ::InGame::GameObjects::EnemyLives::F_Moldorm = 16;
        ::ProjectZ::InGame::GameObjects::EnemyLives::F_Ganon = 24;
        ::ProjectZ::InGame::GameObjects::EnemyLives::F_DethI = 16;
        ::ProjectZ::InGame::GameObjects::EnemyLives::Genie = 8;
        ::ProjectZ::InGame::GameObjects::EnemyLives::GenieBottle = 3;
        ::ProjectZ::InGame::GameObjects::EnemyLives::HardHitBeetle = 1;
        ::ProjectZ::InGame::GameObjects::EnemyLives::HotHead = 28;
        ::ProjectZ::InGame::GameObjects::EnemyLives::Moldorm = 4;
        ::ProjectZ::InGame::GameObjects::EnemyLives::SlimeEel = 8;
        ::ProjectZ::InGame::GameObjects::EnemyLives::SlimeEye = 2;
        ::ProjectZ::InGame::GameObjects::EnemyLives::SlimeEyeHalf = 5;
}
void ::ProjectZ::InGame::GameObjects::GameObjectTemplates::__cinit() {
        ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates = ::System::gc_new<::System::Collections::Generic::Dictionary<::System::String*, ::ProjectZ::InGame::GameObjects::GameObjectTemplate*>>();
        ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectSpawner = ::System::gc_new<::System::Collections::Generic::Dictionary<::System::String*, ::System::Delegate<::ProjectZ::InGame::GameObjects::Base::GameObject*(::System::Array<::System::Object*>*)>*>>();
        ::ProjectZ::InGame::GameObjects::GameObjectTemplates::GameObjectParameter = ::System::gc_new<::System::Collections::Generic::Dictionary<::System::String*, ::System::Array<::System::Reflection::ParameterInfo*>*>>();
}
void ::ProjectZ::InGame::GameObjects::NPCs::ObjPhotoMouse::__cinit() {
        ::ProjectZ::InGame::GameObjects::NPCs::ObjPhotoMouse::SwimTime = 2000;
}
void ::ProjectZ::InGame::GameObjects::ObjLink::__cinit() {
        ::ProjectZ::InGame::GameObjects::ObjLink::BlinkTime = 66;
        ::ProjectZ::InGame::GameObjects::ObjLink::CooldownTime = (::ProjectZ::InGame::GameObjects::ObjLink::BlinkTime * ::ProjectZ::InGame::Things::GameSettings::DmgCooldown);
}
void ::ProjectZ::InGame::Graphics::DrawHelper::__cinit() {
        ::ProjectZ::InGame::Graphics::DrawHelper::IndexDataShadow = ::System::Array<int16_t>::New(6000);
        ::ProjectZ::InGame::Graphics::DrawHelper::ShadowVertexArray = ::System::Array<::ProjectZ::InGame::Graphics::DrawHelper_VertexPositionPositionColorTexture>::New(4000);
}
void ::ProjectZ::InGame::Graphics::DrawHelper_VertexPositionPositionColorTexture::__cinit() {
        ::System::Array<::Microsoft::Xna::Framework::Graphics::VertexElement>* elements = ::System::Array<::Microsoft::Xna::Framework::Graphics::VertexElement>::Of({::Microsoft::Xna::Framework::Graphics::VertexElement(0, static_cast<::Microsoft::Xna::Framework::Graphics::VertexElementFormat>(1), static_cast<::Microsoft::Xna::Framework::Graphics::VertexElementUsage>(0), 0), ::Microsoft::Xna::Framework::Graphics::VertexElement(8, static_cast<::Microsoft::Xna::Framework::Graphics::VertexElementFormat>(1), static_cast<::Microsoft::Xna::Framework::Graphics::VertexElementUsage>(2), 0), ::Microsoft::Xna::Framework::Graphics::VertexElement(16, static_cast<::Microsoft::Xna::Framework::Graphics::VertexElementFormat>(1), static_cast<::Microsoft::Xna::Framework::Graphics::VertexElementUsage>(2), 1), ::Microsoft::Xna::Framework::Graphics::VertexElement(24, static_cast<::Microsoft::Xna::Framework::Graphics::VertexElementFormat>(1), static_cast<::Microsoft::Xna::Framework::Graphics::VertexElementUsage>(2), 2), ::Microsoft::Xna::Framework::Graphics::VertexElement(32, static_cast<::Microsoft::Xna::Framework::Graphics::VertexElementFormat>(4), static_cast<::Microsoft::Xna::Framework::Graphics::VertexElementUsage>(1), 0)});
        (::ProjectZ::InGame::Graphics::DrawHelper_VertexPositionPositionColorTexture::VertexDeclaration = ::System::gc_new<::Microsoft::Xna::Framework::Graphics::VertexDeclaration>(elements));
}
void ::ProjectZ::InGame::Graphics::HdTexture::__cinit() {
        ::ProjectZ::InGame::Graphics::HdTexture::_scales = ::System::gc_new<::System::Runtime::CompilerServices::ConditionalWeakTable<::Microsoft::Xna::Framework::Graphics::Texture2D*, ::ProjectZ::InGame::Graphics::HdTexture_ScaleBox*>>();
        ::ProjectZ::InGame::Graphics::HdTexture::_supported = true;
}
void ::ProjectZ::InGame::Graphics::ItemDrawHelper::__cinit() {
        ::ProjectZ::InGame::Graphics::ItemDrawHelper::_heartsDistanceA = 1;
        ::ProjectZ::InGame::Graphics::ItemDrawHelper::_heartsDistanceB = 1;
        ::ProjectZ::InGame::Graphics::ItemDrawHelper::LetterMargin = 1;
        ::ProjectZ::InGame::Graphics::ItemDrawHelper::_paddingHud = 4;
        ::ProjectZ::InGame::Graphics::ItemDrawHelper::_relictColorOne = ::Microsoft::Xna::Framework::Color(0, 135, 115);
        ::ProjectZ::InGame::Graphics::ItemDrawHelper::_relictColorTwo = ::Microsoft::Xna::Framework::Color(255, 255, 255);
        ::ProjectZ::InGame::Graphics::ItemDrawHelper::_recRelicts = ::Microsoft::Xna::Framework::Rectangle(224, 128, 16, 16);
        ::ProjectZ::InGame::Graphics::ItemDrawHelper::LetterWidth = 6;
        ::ProjectZ::InGame::Graphics::ItemDrawHelper::LetterHeight = 6;
        ::ProjectZ::InGame::Graphics::ItemDrawHelper::CloakColors = ::System::Array<::Microsoft::Xna::Framework::Color>::Of({::Microsoft::Xna::Framework::Color(16, 173, 66), ::Microsoft::Xna::Framework::Color(24, 132, 255), ::Microsoft::Xna::Framework::Color(255, 8, 41)});
        ::ProjectZ::InGame::Graphics::ItemDrawHelper::tunic_red_r = 255;
        ::ProjectZ::InGame::Graphics::ItemDrawHelper::tunic_red_g = 8;
        ::ProjectZ::InGame::Graphics::ItemDrawHelper::tunic_red_b = 41;
        ::ProjectZ::InGame::Graphics::ItemDrawHelper::tunic_grn_r = 16;
        ::ProjectZ::InGame::Graphics::ItemDrawHelper::tunic_grn_g = 173;
        ::ProjectZ::InGame::Graphics::ItemDrawHelper::tunic_grn_b = 66;
        ::ProjectZ::InGame::Graphics::ItemDrawHelper::tunic_blu_r = 24;
        ::ProjectZ::InGame::Graphics::ItemDrawHelper::tunic_blu_g = 132;
        ::ProjectZ::InGame::Graphics::ItemDrawHelper::tunic_blu_b = 255;
        ::ProjectZ::InGame::Graphics::ItemDrawHelper::instrument_color_cycle = true;
}
void ::ProjectZ::InGame::Graphics::MipChain::__cinit() {
        ::ProjectZ::InGame::Graphics::MipChain::Enabled = true;
        ::ProjectZ::InGame::Graphics::MipChain::MipFileRegex = ::System::gc_new<::System::Text::RegularExpressions::Regex>(__S(2929), static_cast<::System::Text::RegularExpressions::RegexOptions>(513));
}
void ::ProjectZ::InGame::Graphics::Resources::__cinit() {
        ::ProjectZ::InGame::Graphics::Resources::TilesetSizes = ::System::gc_new<::System::Collections::Generic::Dictionary<::System::String*, int32_t>>(static_cast<::System::Collections::Generic::IEqualityComparer<::System::String*>*>(::System::StringComparer::get_OrdinalIgnoreCase()));
        ::ProjectZ::InGame::Graphics::Resources::SoundEffects = ::System::gc_new<::System::Collections::Generic::Dictionary<::System::String*, ::Microsoft::Xna::Framework::Audio::SoundEffect*>>(static_cast<::System::Collections::Generic::IEqualityComparer<::System::String*>*>(::System::StringComparer::get_OrdinalIgnoreCase()));
        ::ProjectZ::InGame::Graphics::Resources::TextureList = ::System::gc_new<::System::Collections::Generic::Dictionary<::System::String*, ::Microsoft::Xna::Framework::Graphics::Texture2D*>>(static_cast<::System::Collections::Generic::IEqualityComparer<::System::String*>*>(::System::StringComparer::get_OrdinalIgnoreCase()));
        ::ProjectZ::InGame::Graphics::Resources::GameFontHeight = 10;
        ::ProjectZ::InGame::Graphics::Resources::_atlasPathCache = ::System::gc_new<::System::Collections::Generic::Dictionary<::System::String*, ::System::String*>>(static_cast<::System::Collections::Generic::IEqualityComparer<::System::String*>*>(::System::StringComparer::get_OrdinalIgnoreCase()));
        ::ProjectZ::InGame::Graphics::Resources::SpriteAtlas = ::System::gc_new<::System::Collections::Generic::Dictionary<::System::String*, ::ProjectZ::InGame::Graphics::DictAtlasEntry*>>(static_cast<::System::Collections::Generic::IEqualityComparer<::System::String*>*>(::System::StringComparer::get_OrdinalIgnoreCase()));
        ::ProjectZ::InGame::Graphics::Resources::SpriteAtlasChn = ::System::gc_new<::System::Collections::Generic::Dictionary<::System::String*, ::ProjectZ::InGame::Graphics::DictAtlasEntry*>>(static_cast<::System::Collections::Generic::IEqualityComparer<::System::String*>*>(::System::StringComparer::get_OrdinalIgnoreCase()));
        ::ProjectZ::InGame::Graphics::Resources::SpriteAtlasDeu = ::System::gc_new<::System::Collections::Generic::Dictionary<::System::String*, ::ProjectZ::InGame::Graphics::DictAtlasEntry*>>(static_cast<::System::Collections::Generic::IEqualityComparer<::System::String*>*>(::System::StringComparer::get_OrdinalIgnoreCase()));
        ::ProjectZ::InGame::Graphics::Resources::SpriteAtlasEsp = ::System::gc_new<::System::Collections::Generic::Dictionary<::System::String*, ::ProjectZ::InGame::Graphics::DictAtlasEntry*>>(static_cast<::System::Collections::Generic::IEqualityComparer<::System::String*>*>(::System::StringComparer::get_OrdinalIgnoreCase()));
        ::ProjectZ::InGame::Graphics::Resources::SpriteAtlasFre = ::System::gc_new<::System::Collections::Generic::Dictionary<::System::String*, ::ProjectZ::InGame::Graphics::DictAtlasEntry*>>(static_cast<::System::Collections::Generic::IEqualityComparer<::System::String*>*>(::System::StringComparer::get_OrdinalIgnoreCase()));
        ::ProjectZ::InGame::Graphics::Resources::SpriteAtlasInd = ::System::gc_new<::System::Collections::Generic::Dictionary<::System::String*, ::ProjectZ::InGame::Graphics::DictAtlasEntry*>>(static_cast<::System::Collections::Generic::IEqualityComparer<::System::String*>*>(::System::StringComparer::get_OrdinalIgnoreCase()));
        ::ProjectZ::InGame::Graphics::Resources::SpriteAtlasIta = ::System::gc_new<::System::Collections::Generic::Dictionary<::System::String*, ::ProjectZ::InGame::Graphics::DictAtlasEntry*>>(static_cast<::System::Collections::Generic::IEqualityComparer<::System::String*>*>(::System::StringComparer::get_OrdinalIgnoreCase()));
        ::ProjectZ::InGame::Graphics::Resources::SpriteAtlasPor = ::System::gc_new<::System::Collections::Generic::Dictionary<::System::String*, ::ProjectZ::InGame::Graphics::DictAtlasEntry*>>(static_cast<::System::Collections::Generic::IEqualityComparer<::System::String*>*>(::System::StringComparer::get_OrdinalIgnoreCase()));
        ::ProjectZ::InGame::Graphics::Resources::SpriteAtlasRus = ::System::gc_new<::System::Collections::Generic::Dictionary<::System::String*, ::ProjectZ::InGame::Graphics::DictAtlasEntry*>>(static_cast<::System::Collections::Generic::IEqualityComparer<::System::String*>*>(::System::StringComparer::get_OrdinalIgnoreCase()));
        ::ProjectZ::InGame::Graphics::Resources::SpriteAtlasSwe = ::System::gc_new<::System::Collections::Generic::Dictionary<::System::String*, ::ProjectZ::InGame::Graphics::DictAtlasEntry*>>(static_cast<::System::Collections::Generic::IEqualityComparer<::System::String*>*>(::System::StringComparer::get_OrdinalIgnoreCase()));
        ::ProjectZ::InGame::Graphics::Resources::SpriteAtlasRedux = ::System::gc_new<::System::Collections::Generic::Dictionary<::System::String*, ::ProjectZ::InGame::Graphics::DictAtlasEntry*>>(static_cast<::System::Collections::Generic::IEqualityComparer<::System::String*>*>(::System::StringComparer::get_OrdinalIgnoreCase()));
        ::ProjectZ::InGame::Graphics::Resources::SpriteAtlasChnRedux = ::System::gc_new<::System::Collections::Generic::Dictionary<::System::String*, ::ProjectZ::InGame::Graphics::DictAtlasEntry*>>(static_cast<::System::Collections::Generic::IEqualityComparer<::System::String*>*>(::System::StringComparer::get_OrdinalIgnoreCase()));
        ::ProjectZ::InGame::Graphics::Resources::SpriteAtlasDeuRedux = ::System::gc_new<::System::Collections::Generic::Dictionary<::System::String*, ::ProjectZ::InGame::Graphics::DictAtlasEntry*>>(static_cast<::System::Collections::Generic::IEqualityComparer<::System::String*>*>(::System::StringComparer::get_OrdinalIgnoreCase()));
        ::ProjectZ::InGame::Graphics::Resources::SpriteAtlasEspRedux = ::System::gc_new<::System::Collections::Generic::Dictionary<::System::String*, ::ProjectZ::InGame::Graphics::DictAtlasEntry*>>(static_cast<::System::Collections::Generic::IEqualityComparer<::System::String*>*>(::System::StringComparer::get_OrdinalIgnoreCase()));
        ::ProjectZ::InGame::Graphics::Resources::SpriteAtlasFreRedux = ::System::gc_new<::System::Collections::Generic::Dictionary<::System::String*, ::ProjectZ::InGame::Graphics::DictAtlasEntry*>>(static_cast<::System::Collections::Generic::IEqualityComparer<::System::String*>*>(::System::StringComparer::get_OrdinalIgnoreCase()));
        ::ProjectZ::InGame::Graphics::Resources::SpriteAtlasIndRedux = ::System::gc_new<::System::Collections::Generic::Dictionary<::System::String*, ::ProjectZ::InGame::Graphics::DictAtlasEntry*>>(static_cast<::System::Collections::Generic::IEqualityComparer<::System::String*>*>(::System::StringComparer::get_OrdinalIgnoreCase()));
        ::ProjectZ::InGame::Graphics::Resources::SpriteAtlasItaRedux = ::System::gc_new<::System::Collections::Generic::Dictionary<::System::String*, ::ProjectZ::InGame::Graphics::DictAtlasEntry*>>(static_cast<::System::Collections::Generic::IEqualityComparer<::System::String*>*>(::System::StringComparer::get_OrdinalIgnoreCase()));
        ::ProjectZ::InGame::Graphics::Resources::SpriteAtlasPorRedux = ::System::gc_new<::System::Collections::Generic::Dictionary<::System::String*, ::ProjectZ::InGame::Graphics::DictAtlasEntry*>>(static_cast<::System::Collections::Generic::IEqualityComparer<::System::String*>*>(::System::StringComparer::get_OrdinalIgnoreCase()));
        ::ProjectZ::InGame::Graphics::Resources::SpriteAtlasRusRedux = ::System::gc_new<::System::Collections::Generic::Dictionary<::System::String*, ::ProjectZ::InGame::Graphics::DictAtlasEntry*>>(static_cast<::System::Collections::Generic::IEqualityComparer<::System::String*>*>(::System::StringComparer::get_OrdinalIgnoreCase()));
        ::ProjectZ::InGame::Graphics::Resources::SpriteAtlasSweRedux = ::System::gc_new<::System::Collections::Generic::Dictionary<::System::String*, ::ProjectZ::InGame::Graphics::DictAtlasEntry*>>(static_cast<::System::Collections::Generic::IEqualityComparer<::System::String*>*>(::System::StringComparer::get_OrdinalIgnoreCase()));
        ::ProjectZ::InGame::Graphics::Resources::Atlases = ([&]() -> ::System::Collections::Generic::Dictionary<::System::ValueTuple<::ProjectZ::InGame::Graphics::Resources_AtlasLanguage, ::ProjectZ::InGame::Graphics::Resources_AtlasVariant>, ::System::Collections::Generic::Dictionary<::System::String*, ::ProjectZ::InGame::Graphics::DictAtlasEntry*>*>* { auto __t1 = ::System::gc_new<::System::Collections::Generic::Dictionary<::System::ValueTuple<::ProjectZ::InGame::Graphics::Resources_AtlasLanguage, ::ProjectZ::InGame::Graphics::Resources_AtlasVariant>, ::System::Collections::Generic::Dictionary<::System::String*, ::ProjectZ::InGame::Graphics::DictAtlasEntry*>*>>(); __t1->Add(::System::ValueTuple<::ProjectZ::InGame::Graphics::Resources_AtlasLanguage, ::ProjectZ::InGame::Graphics::Resources_AtlasVariant>(::System::ValueTuple<::ProjectZ::InGame::Graphics::Resources_AtlasLanguage, ::ProjectZ::InGame::Graphics::Resources_AtlasVariant>(::ProjectZ::InGame::Graphics::Resources_AtlasLanguage::English, ::ProjectZ::InGame::Graphics::Resources_AtlasVariant::Default)), ::ProjectZ::InGame::Graphics::Resources::SpriteAtlas); __t1->Add(::System::ValueTuple<::ProjectZ::InGame::Graphics::Resources_AtlasLanguage, ::ProjectZ::InGame::Graphics::Resources_AtlasVariant>(::System::ValueTuple<::ProjectZ::InGame::Graphics::Resources_AtlasLanguage, ::ProjectZ::InGame::Graphics::Resources_AtlasVariant>(::ProjectZ::InGame::Graphics::Resources_AtlasLanguage::English, ::ProjectZ::InGame::Graphics::Resources_AtlasVariant::Redux)), ::ProjectZ::InGame::Graphics::Resources::SpriteAtlasRedux); __t1->Add(::System::ValueTuple<::ProjectZ::InGame::Graphics::Resources_AtlasLanguage, ::ProjectZ::InGame::Graphics::Resources_AtlasVariant>(::System::ValueTuple<::ProjectZ::InGame::Graphics::Resources_AtlasLanguage, ::ProjectZ::InGame::Graphics::Resources_AtlasVariant>(::ProjectZ::InGame::Graphics::Resources_AtlasLanguage::Chinese, ::ProjectZ::InGame::Graphics::Resources_AtlasVariant::Default)), ::ProjectZ::InGame::Graphics::Resources::SpriteAtlasChn); __t1->Add(::System::ValueTuple<::ProjectZ::InGame::Graphics::Resources_AtlasLanguage, ::ProjectZ::InGame::Graphics::Resources_AtlasVariant>(::System::ValueTuple<::ProjectZ::InGame::Graphics::Resources_AtlasLanguage, ::ProjectZ::InGame::Graphics::Resources_AtlasVariant>(::ProjectZ::InGame::Graphics::Resources_AtlasLanguage::Chinese, ::ProjectZ::InGame::Graphics::Resources_AtlasVariant::Redux)), ::ProjectZ::InGame::Graphics::Resources::SpriteAtlasChnRedux); __t1->Add(::System::ValueTuple<::ProjectZ::InGame::Graphics::Resources_AtlasLanguage, ::ProjectZ::InGame::Graphics::Resources_AtlasVariant>(::System::ValueTuple<::ProjectZ::InGame::Graphics::Resources_AtlasLanguage, ::ProjectZ::InGame::Graphics::Resources_AtlasVariant>(::ProjectZ::InGame::Graphics::Resources_AtlasLanguage::German, ::ProjectZ::InGame::Graphics::Resources_AtlasVariant::Default)), ::ProjectZ::InGame::Graphics::Resources::SpriteAtlasDeu); __t1->Add(::System::ValueTuple<::ProjectZ::InGame::Graphics::Resources_AtlasLanguage, ::ProjectZ::InGame::Graphics::Resources_AtlasVariant>(::System::ValueTuple<::ProjectZ::InGame::Graphics::Resources_AtlasLanguage, ::ProjectZ::InGame::Graphics::Resources_AtlasVariant>(::ProjectZ::InGame::Graphics::Resources_AtlasLanguage::German, ::ProjectZ::InGame::Graphics::Resources_AtlasVariant::Redux)), ::ProjectZ::InGame::Graphics::Resources::SpriteAtlasDeuRedux); __t1->Add(::System::ValueTuple<::ProjectZ::InGame::Graphics::Resources_AtlasLanguage, ::ProjectZ::InGame::Graphics::Resources_AtlasVariant>(::System::ValueTuple<::ProjectZ::InGame::Graphics::Resources_AtlasLanguage, ::ProjectZ::InGame::Graphics::Resources_AtlasVariant>(::ProjectZ::InGame::Graphics::Resources_AtlasLanguage::Spanish, ::ProjectZ::InGame::Graphics::Resources_AtlasVariant::Default)), ::ProjectZ::InGame::Graphics::Resources::SpriteAtlasEsp); __t1->Add(::System::ValueTuple<::ProjectZ::InGame::Graphics::Resources_AtlasLanguage, ::ProjectZ::InGame::Graphics::Resources_AtlasVariant>(::System::ValueTuple<::ProjectZ::InGame::Graphics::Resources_AtlasLanguage, ::ProjectZ::InGame::Graphics::Resources_AtlasVariant>(::ProjectZ::InGame::Graphics::Resources_AtlasLanguage::Spanish, ::ProjectZ::InGame::Graphics::Resources_AtlasVariant::Redux)), ::ProjectZ::InGame::Graphics::Resources::SpriteAtlasEspRedux); __t1->Add(::System::ValueTuple<::ProjectZ::InGame::Graphics::Resources_AtlasLanguage, ::ProjectZ::InGame::Graphics::Resources_AtlasVariant>(::System::ValueTuple<::ProjectZ::InGame::Graphics::Resources_AtlasLanguage, ::ProjectZ::InGame::Graphics::Resources_AtlasVariant>(::ProjectZ::InGame::Graphics::Resources_AtlasLanguage::French, ::ProjectZ::InGame::Graphics::Resources_AtlasVariant::Default)), ::ProjectZ::InGame::Graphics::Resources::SpriteAtlasFre); __t1->Add(::System::ValueTuple<::ProjectZ::InGame::Graphics::Resources_AtlasLanguage, ::ProjectZ::InGame::Graphics::Resources_AtlasVariant>(::System::ValueTuple<::ProjectZ::InGame::Graphics::Resources_AtlasLanguage, ::ProjectZ::InGame::Graphics::Resources_AtlasVariant>(::ProjectZ::InGame::Graphics::Resources_AtlasLanguage::French, ::ProjectZ::InGame::Graphics::Resources_AtlasVariant::Redux)), ::ProjectZ::InGame::Graphics::Resources::SpriteAtlasFreRedux); __t1->Add(::System::ValueTuple<::ProjectZ::InGame::Graphics::Resources_AtlasLanguage, ::ProjectZ::InGame::Graphics::Resources_AtlasVariant>(::System::ValueTuple<::ProjectZ::InGame::Graphics::Resources_AtlasLanguage, ::ProjectZ::InGame::Graphics::Resources_AtlasVariant>(::ProjectZ::InGame::Graphics::Resources_AtlasLanguage::Indonesian, ::ProjectZ::InGame::Graphics::Resources_AtlasVariant::Default)), ::ProjectZ::InGame::Graphics::Resources::SpriteAtlasInd); __t1->Add(::System::ValueTuple<::ProjectZ::InGame::Graphics::Resources_AtlasLanguage, ::ProjectZ::InGame::Graphics::Resources_AtlasVariant>(::System::ValueTuple<::ProjectZ::InGame::Graphics::Resources_AtlasLanguage, ::ProjectZ::InGame::Graphics::Resources_AtlasVariant>(::ProjectZ::InGame::Graphics::Resources_AtlasLanguage::Indonesian, ::ProjectZ::InGame::Graphics::Resources_AtlasVariant::Redux)), ::ProjectZ::InGame::Graphics::Resources::SpriteAtlasIndRedux); __t1->Add(::System::ValueTuple<::ProjectZ::InGame::Graphics::Resources_AtlasLanguage, ::ProjectZ::InGame::Graphics::Resources_AtlasVariant>(::System::ValueTuple<::ProjectZ::InGame::Graphics::Resources_AtlasLanguage, ::ProjectZ::InGame::Graphics::Resources_AtlasVariant>(::ProjectZ::InGame::Graphics::Resources_AtlasLanguage::Italian, ::ProjectZ::InGame::Graphics::Resources_AtlasVariant::Default)), ::ProjectZ::InGame::Graphics::Resources::SpriteAtlasIta); __t1->Add(::System::ValueTuple<::ProjectZ::InGame::Graphics::Resources_AtlasLanguage, ::ProjectZ::InGame::Graphics::Resources_AtlasVariant>(::System::ValueTuple<::ProjectZ::InGame::Graphics::Resources_AtlasLanguage, ::ProjectZ::InGame::Graphics::Resources_AtlasVariant>(::ProjectZ::InGame::Graphics::Resources_AtlasLanguage::Italian, ::ProjectZ::InGame::Graphics::Resources_AtlasVariant::Redux)), ::ProjectZ::InGame::Graphics::Resources::SpriteAtlasItaRedux); __t1->Add(::System::ValueTuple<::ProjectZ::InGame::Graphics::Resources_AtlasLanguage, ::ProjectZ::InGame::Graphics::Resources_AtlasVariant>(::System::ValueTuple<::ProjectZ::InGame::Graphics::Resources_AtlasLanguage, ::ProjectZ::InGame::Graphics::Resources_AtlasVariant>(::ProjectZ::InGame::Graphics::Resources_AtlasLanguage::Portuguese, ::ProjectZ::InGame::Graphics::Resources_AtlasVariant::Default)), ::ProjectZ::InGame::Graphics::Resources::SpriteAtlasPor); __t1->Add(::System::ValueTuple<::ProjectZ::InGame::Graphics::Resources_AtlasLanguage, ::ProjectZ::InGame::Graphics::Resources_AtlasVariant>(::System::ValueTuple<::ProjectZ::InGame::Graphics::Resources_AtlasLanguage, ::ProjectZ::InGame::Graphics::Resources_AtlasVariant>(::ProjectZ::InGame::Graphics::Resources_AtlasLanguage::Portuguese, ::ProjectZ::InGame::Graphics::Resources_AtlasVariant::Redux)), ::ProjectZ::InGame::Graphics::Resources::SpriteAtlasPorRedux); __t1->Add(::System::ValueTuple<::ProjectZ::InGame::Graphics::Resources_AtlasLanguage, ::ProjectZ::InGame::Graphics::Resources_AtlasVariant>(::System::ValueTuple<::ProjectZ::InGame::Graphics::Resources_AtlasLanguage, ::ProjectZ::InGame::Graphics::Resources_AtlasVariant>(::ProjectZ::InGame::Graphics::Resources_AtlasLanguage::Russian, ::ProjectZ::InGame::Graphics::Resources_AtlasVariant::Default)), ::ProjectZ::InGame::Graphics::Resources::SpriteAtlasRus); __t1->Add(::System::ValueTuple<::ProjectZ::InGame::Graphics::Resources_AtlasLanguage, ::ProjectZ::InGame::Graphics::Resources_AtlasVariant>(::System::ValueTuple<::ProjectZ::InGame::Graphics::Resources_AtlasLanguage, ::ProjectZ::InGame::Graphics::Resources_AtlasVariant>(::ProjectZ::InGame::Graphics::Resources_AtlasLanguage::Russian, ::ProjectZ::InGame::Graphics::Resources_AtlasVariant::Redux)), ::ProjectZ::InGame::Graphics::Resources::SpriteAtlasRusRedux); __t1->Add(::System::ValueTuple<::ProjectZ::InGame::Graphics::Resources_AtlasLanguage, ::ProjectZ::InGame::Graphics::Resources_AtlasVariant>(::System::ValueTuple<::ProjectZ::InGame::Graphics::Resources_AtlasLanguage, ::ProjectZ::InGame::Graphics::Resources_AtlasVariant>(::ProjectZ::InGame::Graphics::Resources_AtlasLanguage::Swedish, ::ProjectZ::InGame::Graphics::Resources_AtlasVariant::Default)), ::ProjectZ::InGame::Graphics::Resources::SpriteAtlasSwe); __t1->Add(::System::ValueTuple<::ProjectZ::InGame::Graphics::Resources_AtlasLanguage, ::ProjectZ::InGame::Graphics::Resources_AtlasVariant>(::System::ValueTuple<::ProjectZ::InGame::Graphics::Resources_AtlasLanguage, ::ProjectZ::InGame::Graphics::Resources_AtlasVariant>(::ProjectZ::InGame::Graphics::Resources_AtlasLanguage::Swedish, ::ProjectZ::InGame::Graphics::Resources_AtlasVariant::Redux)), ::ProjectZ::InGame::Graphics::Resources::SpriteAtlasSweRedux); return __t1; }());
        ::ProjectZ::InGame::Graphics::Resources::_languageSet = ([&]() -> ::System::Collections::Generic::HashSet<::System::String*>* { auto __t1 = ::System::gc_new<::System::Collections::Generic::HashSet<::System::String*>>(static_cast<::System::Collections::Generic::IEqualityComparer<::System::String*>*>(::System::StringComparer::get_OrdinalIgnoreCase())); __t1->Add(__S(56)); __t1->Add(__S(2939)); __t1->Add(__S(2940)); __t1->Add(__S(2941)); __t1->Add(__S(2942)); __t1->Add(__S(2943)); __t1->Add(__S(2944)); __t1->Add(__S(2945)); __t1->Add(__S(2946)); __t1->Add(__S(2947)); return __t1; }());
        ::ProjectZ::InGame::Graphics::Resources::_textureFallbackNameCache = ::System::gc_new<::System::Collections::Generic::Dictionary<::System::String*, ::System::String*>>(static_cast<::System::Collections::Generic::IEqualityComparer<::System::String*>*>(::System::StringComparer::get_OrdinalIgnoreCase()));
}
void ::ProjectZ::InGame::Graphics::SpriteAtlasSerialization::__cinit() {
        ::ProjectZ::InGame::Graphics::SpriteAtlasSerialization::_atlasCache = ::System::gc_new<::System::Collections::Generic::Dictionary<::System::String*, ::ProjectZ::InGame::Graphics::SpriteAtlasSerialization_SpriteAtlas*>>(static_cast<::System::Collections::Generic::IEqualityComparer<::System::String*>*>(::System::StringComparer::get_OrdinalIgnoreCase()));
}
void ::ProjectZ::InGame::Interface::InterfaceElement::__cinit() {
        ::ProjectZ::InGame::Interface::InterfaceElement::UiRasterizer = ([&]() -> ::Microsoft::Xna::Framework::Graphics::RasterizerState* { auto __t1 = ::System::gc_new<::Microsoft::Xna::Framework::Graphics::RasterizerState>(); __t1->set_CullMode(static_cast<::Microsoft::Xna::Framework::Graphics::CullMode>(0)); __t1->set_ScissorTestEnable(false); return __t1; }());
        ::ProjectZ::InGame::Interface::InterfaceElement::UiScissorRasterizer = ([&]() -> ::Microsoft::Xna::Framework::Graphics::RasterizerState* { auto __t1 = ::System::gc_new<::Microsoft::Xna::Framework::Graphics::RasterizerState>(); __t1->set_CullMode(static_cast<::Microsoft::Xna::Framework::Graphics::CullMode>(0)); __t1->set_ScissorTestEnable(true); return __t1; }());
        ::ProjectZ::InGame::Interface::InterfaceElement::ActiveRasterizer = ::ProjectZ::InGame::Interface::InterfaceElement::UiRasterizer;
        ::ProjectZ::InGame::Interface::InterfaceElement::label_text_color_red = 255;
        ::ProjectZ::InGame::Interface::InterfaceElement::label_text_color_grn = 255;
        ::ProjectZ::InGame::Interface::InterfaceElement::label_text_color_blu = 255;
}
void ::ProjectZ::InGame::Interface::InterfaceSlider::__cinit() {
        ::ProjectZ::InGame::Interface::InterfaceSlider::_scrollStartTime = 350;
        ::ProjectZ::InGame::Interface::InterfaceSlider::_scrollTime = 75;
}
void ::ProjectZ::InGame::Interface::PageTooltip::__cinit() {
        ::ProjectZ::InGame::Interface::PageTooltip::paddingX = (10.0f * ::ProjectZ::InGame::Interface::PageTooltip::get_tooltip_scale());
        ::ProjectZ::InGame::Interface::PageTooltip::paddingY = (10.0f * ::ProjectZ::InGame::Interface::PageTooltip::get_tooltip_scale());
        ::ProjectZ::InGame::Interface::PageTooltip::widthScale = 0.85f;
        ::ProjectZ::InGame::Interface::PageTooltip::backgroundColor = ::Microsoft::Xna::Framework::Color::get_Black();
        ::ProjectZ::InGame::Interface::PageTooltip::backgroundAlpha = 0.95f;
        ::ProjectZ::InGame::Interface::PageTooltip::borderColor = ::ProjectZ::InGame::Interface::InterfaceElement::MainTextColor;
        ::ProjectZ::InGame::Interface::PageTooltip::borderAlpha = 0.95f;
        ::ProjectZ::InGame::Interface::PageTooltip::borderThickness = ((::ProjectZ::InGame::Interface::PageTooltip::get_tooltip_scale() == 1.0f) ? 1 : static_cast<int32_t>((2.0f * ::ProjectZ::InGame::Interface::PageTooltip::get_tooltip_scale())));
}
void ::ProjectZ::InGame::Map::MapManager::__cinit() {
        ::ProjectZ::InGame::Map::MapManager::LightBlendState = ::System::gc_new<::Microsoft::Xna::Framework::Graphics::BlendState>();
}
void ::ProjectZ::InGame::Pages::PageManager::__cinit() {
        ::ProjectZ::InGame::Pages::PageManager::_nonResumablePages = ::System::Array<::System::Type*>::Of({::System::TypeOf<::ProjectZ::InGame::Pages::QuitGamePage>(), ::System::TypeOf<::ProjectZ::InGame::Pages::ExitGamePage>(), ::System::TypeOf<::ProjectZ::InGame::Pages::GameOverPage>()});
}
void ::ProjectZ::InGame::Pages::AchievementsPage::__cinit() {
        ::ProjectZ::InGame::Pages::AchievementsPage::_scrollButtons = ::System::Array<::System::ValueTuple<::ProjectZ::InGame::Controls::CButtons, int32_t>>::Of({::System::ValueTuple<::ProjectZ::InGame::Controls::CButtons, int32_t>(::System::ValueTuple<::ProjectZ::InGame::Controls::CButtons, int32_t>(::ProjectZ::InGame::Controls::CButtons::LT, -10)), ::System::ValueTuple<::ProjectZ::InGame::Controls::CButtons, int32_t>(::System::ValueTuple<::ProjectZ::InGame::Controls::CButtons, int32_t>(::ProjectZ::InGame::Controls::CButtons::RT, 10)), ::System::ValueTuple<::ProjectZ::InGame::Controls::CButtons, int32_t>(::System::ValueTuple<::ProjectZ::InGame::Controls::CButtons, int32_t>(::ProjectZ::InGame::Controls::CButtons::LB, -5)), ::System::ValueTuple<::ProjectZ::InGame::Controls::CButtons, int32_t>(::System::ValueTuple<::ProjectZ::InGame::Controls::CButtons, int32_t>(::ProjectZ::InGame::Controls::CButtons::RB, 5)), ::System::ValueTuple<::ProjectZ::InGame::Controls::CButtons, int32_t>(::System::ValueTuple<::ProjectZ::InGame::Controls::CButtons, int32_t>(::ProjectZ::InGame::Controls::CButtons::Left, -2)), ::System::ValueTuple<::ProjectZ::InGame::Controls::CButtons, int32_t>(::System::ValueTuple<::ProjectZ::InGame::Controls::CButtons, int32_t>(::ProjectZ::InGame::Controls::CButtons::Right, 2))});
}
void ::ProjectZ::InGame::Pages::ControlMappingPage::__cinit() {
        ::ProjectZ::InGame::Pages::ControlMappingPage::_buttonLabels = ::System::Array<::ProjectZ::InGame::Interface::InterfaceLabel*>::New(14);
}
void ::ProjectZ::InGame::SaveLoad::AchievementManager::__cinit() {
        ::ProjectZ::InGame::SaveLoad::AchievementManager::Count = 110;
        ::ProjectZ::InGame::SaveLoad::AchievementManager::_earned = ::System::Array<bool>::New(::ProjectZ::InGame::SaveLoad::AchievementManager::Count);
}
void ::ProjectZ::InGame::SaveLoad::SaveCondition::__cinit() {
        ::ProjectZ::InGame::SaveLoad::SaveCondition::BracketDictionary = ::System::gc_new<::System::Collections::Generic::Dictionary<int32_t, ::System::String*>>();
}
void ::ProjectZ::InGame::SaveLoad::SaveGameSaveLoad::__cinit() {
        ::ProjectZ::InGame::SaveLoad::SaveGameSaveLoad::SaveFileName = __S(3571);
        ::ProjectZ::InGame::SaveLoad::SaveGameSaveLoad::SaveFileNameGame = __S(3572);
}
void ::ProjectZ::InGame::SaveLoad::SaveStateManager::__cinit() {
        ::ProjectZ::InGame::SaveLoad::SaveStateManager::SaveStates = ::System::Array<::ProjectZ::InGame::SaveLoad::SaveStateManager_SaveState*>::New(4);
}
void ::ProjectZ::Game1::__cinit() {
        ::ProjectZ::Game1::AudioManager = (::System::gc_alloc<::ProjectZ::InGame::Audio::AudioManager>())->__ctor();
        ::ProjectZ::Game1::UiManager = (::System::gc_alloc<::ProjectZ::Base::UI::UiManager>())->__ctor();
        ::ProjectZ::Game1::ScreenManager = (::System::gc_alloc<::ProjectZ::InGame::Screens::ScreenManager>())->__ctor();
        ::ProjectZ::Game1::UiPageManager = (::System::gc_alloc<::ProjectZ::InGame::Pages::PageManager>())->__ctor();
        ::ProjectZ::Game1::LanguageManager = (::System::gc_alloc<::ProjectZ::InGame::Things::Language>())->__ctor();
        ::ProjectZ::Game1::GbsPlayer = (::System::gc_alloc<::GBSPlayer::GbsPlayer>())->__ctor();
        ::ProjectZ::Game1::RandomNumber = ::System::gc_new<::System::Random>();
        ::ProjectZ::Game1::CameraObjects = (::System::gc_alloc<::ProjectZ::InGame::Map::CameraField>())->__ctor();
        ::ProjectZ::Game1::__p_PlatformFileSystem = static_cast<::ProjectZ::IPlatformFileSystem*>((::System::gc_alloc<::ProjectZ::LocalPlatformFileSystem>())->__ctor(static_cast<::System::String*>(nullptr)));
        ::ProjectZ::Game1::__p_UserDataPaths = static_cast<::ProjectZ::IUserDataPaths*>((::System::gc_alloc<::ProjectZ::LocalUserDataPaths>())->__ctor(static_cast<::System::String*>(nullptr)));
        ::ProjectZ::Game1::__p_SharedSaveService = static_cast<::ProjectZ::ISharedSaveService*>((::System::gc_alloc<::ProjectZ::UnavailableSharedSaveService>())->__ctor());
        ::ProjectZ::Game1::__p_PlatformInput = static_cast<::ProjectZ::IPlatformInput*>((::System::gc_alloc<::ProjectZ::NullPlatformInput>())->__ctor());
        ::ProjectZ::Game1::__p_TextInputService = static_cast<::ProjectZ::ITextInputService*>((::System::gc_alloc<::ProjectZ::NullTextInputService>())->__ctor());
        ::ProjectZ::Game1::__p_PlatformWindow = static_cast<::ProjectZ::IPlatformWindow*>((::System::gc_alloc<::ProjectZ::DefaultPlatformWindow>())->__ctor(true, true, false));
        ::ProjectZ::Game1::__p_GraphicsCapabilities = static_cast<::ProjectZ::IGraphicsCapabilities*>((::System::gc_alloc<::ProjectZ::GraphicsCapabilities>())->__ctor(false, true, true, true, true));
        ::ProjectZ::Game1::__p_PlatformPresentation = static_cast<::ProjectZ::IPlatformPresentation*>((::System::gc_alloc<::ProjectZ::PlatformPresentation>())->__ctor(256, false, false, 0));
        ::ProjectZ::Game1::__p_FileDialogService = static_cast<::ProjectZ::IFileDialogService*>((::System::gc_alloc<::ProjectZ::UnavailableFileDialogService>())->__ctor());
        ::ProjectZ::Game1::__p_PhotoPrintService = static_cast<::ProjectZ::IPhotoPrintService*>((::System::gc_alloc<::ProjectZ::UnavailablePhotoPrintService>())->__ctor());
        ::ProjectZ::Game1::_avgTotalMs = (::System::gc_alloc<::ProjectZ::Base::DoubleAverage>())->__ctor(30);
        ::ProjectZ::Game1::_avgTimeMult = (::System::gc_alloc<::ProjectZ::Base::DoubleAverage>())->__ctor(30);
        ::ProjectZ::Game1::DebugTimeScale = 1.0f;
        ::ProjectZ::Game1::DebugEditor = static_cast<::Microsoft::Xna::Framework::Input::Keys>(27);
        ::ProjectZ::Game1::DebugToggleText = static_cast<::Microsoft::Xna::Framework::Input::Keys>(112);
        ::ProjectZ::Game1::DebugToggleMode = static_cast<::Microsoft::Xna::Framework::Input::Keys>(113);
        ::ProjectZ::Game1::DebugBox = static_cast<::Microsoft::Xna::Framework::Input::Keys>(114);
        ::ProjectZ::Game1::DebugReloadMap = static_cast<::Microsoft::Xna::Framework::Input::Keys>(115);
        ::ProjectZ::Game1::DebugSaveKey = static_cast<::Microsoft::Xna::Framework::Input::Keys>(116);
        ::ProjectZ::Game1::DebugLoadKey = static_cast<::Microsoft::Xna::Framework::Input::Keys>(117);
        ::ProjectZ::Game1::DebugShadowKey = static_cast<::Microsoft::Xna::Framework::Input::Keys>(120);
        ::ProjectZ::Game1::DebugStepStart = static_cast<::Microsoft::Xna::Framework::Input::Keys>(45);
        ::ProjectZ::Game1::DebugStepNext = static_cast<::Microsoft::Xna::Framework::Input::Keys>(36);
        ::ProjectZ::Game1::DebugTimeScaleUp = static_cast<::Microsoft::Xna::Framework::Input::Keys>(107);
        ::ProjectZ::Game1::DebugTimeScaleDown = static_cast<::Microsoft::Xna::Framework::Input::Keys>(109);
}
void ::GBSPlayer::OpCycle::__cinit() {
        ::GBSPlayer::OpCycle::CycleArray = ::System::Array<uint8_t>::Of({((uint8_t)4), ((uint8_t)12), ((uint8_t)8), ((uint8_t)8), ((uint8_t)4), ((uint8_t)4), ((uint8_t)8), ((uint8_t)4), ((uint8_t)20), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)4), ((uint8_t)4), ((uint8_t)8), ((uint8_t)4), ((uint8_t)4), ((uint8_t)12), ((uint8_t)8), ((uint8_t)8), ((uint8_t)4), ((uint8_t)4), ((uint8_t)8), ((uint8_t)4), ((uint8_t)12), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)4), ((uint8_t)4), ((uint8_t)8), ((uint8_t)4), ((uint8_t)8), ((uint8_t)12), ((uint8_t)8), ((uint8_t)8), ((uint8_t)4), ((uint8_t)4), ((uint8_t)8), ((uint8_t)4), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)4), ((uint8_t)4), ((uint8_t)8), ((uint8_t)4), ((uint8_t)8), ((uint8_t)12), ((uint8_t)8), ((uint8_t)8), ((uint8_t)12), ((uint8_t)12), ((uint8_t)12), ((uint8_t)4), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)4), ((uint8_t)4), ((uint8_t)8), ((uint8_t)4), ((uint8_t)4), ((uint8_t)4), ((uint8_t)4), ((uint8_t)4), ((uint8_t)4), ((uint8_t)4), ((uint8_t)8), ((uint8_t)4), ((uint8_t)4), ((uint8_t)4), ((uint8_t)4), ((uint8_t)4), ((uint8_t)4), ((uint8_t)4), ((uint8_t)8), ((uint8_t)4), ((uint8_t)4), ((uint8_t)4), ((uint8_t)4), ((uint8_t)4), ((uint8_t)4), ((uint8_t)4), ((uint8_t)8), ((uint8_t)4), ((uint8_t)4), ((uint8_t)4), ((uint8_t)4), ((uint8_t)4), ((uint8_t)4), ((uint8_t)4), ((uint8_t)8), ((uint8_t)4), ((uint8_t)4), ((uint8_t)4), ((uint8_t)4), ((uint8_t)4), ((uint8_t)4), ((uint8_t)4), ((uint8_t)8), ((uint8_t)4), ((uint8_t)4), ((uint8_t)4), ((uint8_t)4), ((uint8_t)4), ((uint8_t)4), ((uint8_t)4), ((uint8_t)8), ((uint8_t)4), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)4), ((uint8_t)8), ((uint8_t)4), ((uint8_t)4), ((uint8_t)4), ((uint8_t)4), ((uint8_t)4), ((uint8_t)4), ((uint8_t)8), ((uint8_t)4), ((uint8_t)4), ((uint8_t)4), ((uint8_t)4), ((uint8_t)4), ((uint8_t)4), ((uint8_t)4), ((uint8_t)8), ((uint8_t)4), ((uint8_t)4), ((uint8_t)4), ((uint8_t)4), ((uint8_t)4), ((uint8_t)4), ((uint8_t)4), ((uint8_t)8), ((uint8_t)4), ((uint8_t)4), ((uint8_t)4), ((uint8_t)4), ((uint8_t)4), ((uint8_t)4), ((uint8_t)4), ((uint8_t)8), ((uint8_t)4), ((uint8_t)4), ((uint8_t)4), ((uint8_t)4), ((uint8_t)4), ((uint8_t)4), ((uint8_t)4), ((uint8_t)8), ((uint8_t)4), ((uint8_t)4), ((uint8_t)4), ((uint8_t)4), ((uint8_t)4), ((uint8_t)4), ((uint8_t)4), ((uint8_t)8), ((uint8_t)4), ((uint8_t)4), ((uint8_t)4), ((uint8_t)4), ((uint8_t)4), ((uint8_t)4), ((uint8_t)4), ((uint8_t)8), ((uint8_t)4), ((uint8_t)4), ((uint8_t)4), ((uint8_t)4), ((uint8_t)4), ((uint8_t)4), ((uint8_t)4), ((uint8_t)8), ((uint8_t)4), ((uint8_t)4), ((uint8_t)4), ((uint8_t)4), ((uint8_t)4), ((uint8_t)4), ((uint8_t)4), ((uint8_t)8), ((uint8_t)4), ((uint8_t)8), ((uint8_t)12), ((uint8_t)12), ((uint8_t)16), ((uint8_t)12), ((uint8_t)16), ((uint8_t)8), ((uint8_t)16), ((uint8_t)8), ((uint8_t)16), ((uint8_t)12), ((uint8_t)0), ((uint8_t)12), ((uint8_t)24), ((uint8_t)8), ((uint8_t)16), ((uint8_t)8), ((uint8_t)12), ((uint8_t)12), ((uint8_t)0), ((uint8_t)12), ((uint8_t)16), ((uint8_t)8), ((uint8_t)16), ((uint8_t)8), ((uint8_t)16), ((uint8_t)12), ((uint8_t)0), ((uint8_t)12), ((uint8_t)0), ((uint8_t)8), ((uint8_t)16), ((uint8_t)12), ((uint8_t)12), ((uint8_t)8), ((uint8_t)0), ((uint8_t)0), ((uint8_t)16), ((uint8_t)8), ((uint8_t)16), ((uint8_t)16), ((uint8_t)4), ((uint8_t)16), ((uint8_t)0), ((uint8_t)0), ((uint8_t)0), ((uint8_t)8), ((uint8_t)16), ((uint8_t)12), ((uint8_t)12), ((uint8_t)8), ((uint8_t)4), ((uint8_t)0), ((uint8_t)16), ((uint8_t)8), ((uint8_t)16), ((uint8_t)12), ((uint8_t)8), ((uint8_t)16), ((uint8_t)4), ((uint8_t)0), ((uint8_t)0), ((uint8_t)8), ((uint8_t)16)});
        ::GBSPlayer::OpCycle::CycleCbArray = ::System::Array<uint8_t>::Of({((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)16), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)16), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)16), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)16), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)16), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)16), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)16), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)16), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)12), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)12), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)12), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)12), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)12), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)12), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)12), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)12), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)16), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)16), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)16), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)16), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)16), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)16), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)16), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)16), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)16), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)16), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)16), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)16), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)16), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)16), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)16), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)8), ((uint8_t)16), ((uint8_t)8)});
}
void ::GBSPlayer::OpLength::__cinit() {
        ::GBSPlayer::OpLength::LengthTable = ::System::Array<uint8_t>::Of({((uint8_t)1), ((uint8_t)3), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)2), ((uint8_t)1), ((uint8_t)3), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)2), ((uint8_t)1), ((uint8_t)1), ((uint8_t)3), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)2), ((uint8_t)1), ((uint8_t)2), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)2), ((uint8_t)1), ((uint8_t)2), ((uint8_t)3), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)2), ((uint8_t)1), ((uint8_t)2), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)2), ((uint8_t)1), ((uint8_t)2), ((uint8_t)3), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)2), ((uint8_t)1), ((uint8_t)2), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)2), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)3), ((uint8_t)3), ((uint8_t)3), ((uint8_t)1), ((uint8_t)2), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)3), ((uint8_t)1), ((uint8_t)3), ((uint8_t)3), ((uint8_t)2), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)3), ((uint8_t)0), ((uint8_t)3), ((uint8_t)1), ((uint8_t)2), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)3), ((uint8_t)0), ((uint8_t)3), ((uint8_t)0), ((uint8_t)2), ((uint8_t)1), ((uint8_t)2), ((uint8_t)1), ((uint8_t)1), ((uint8_t)0), ((uint8_t)0), ((uint8_t)1), ((uint8_t)2), ((uint8_t)1), ((uint8_t)2), ((uint8_t)1), ((uint8_t)3), ((uint8_t)0), ((uint8_t)0), ((uint8_t)0), ((uint8_t)2), ((uint8_t)1), ((uint8_t)2), ((uint8_t)1), ((uint8_t)1), ((uint8_t)1), ((uint8_t)0), ((uint8_t)1), ((uint8_t)2), ((uint8_t)1), ((uint8_t)2), ((uint8_t)1), ((uint8_t)3), ((uint8_t)1), ((uint8_t)0), ((uint8_t)0), ((uint8_t)2), ((uint8_t)1)});
}
namespace ProjectZ::Base {
    ::ProjectZ::Base::Box Box::Empty{};
}
namespace ProjectZ::Base {
    bool InputHandler::MergeControllerInput{};
    ::Microsoft::Xna::Framework::Input::KeyboardState InputHandler::_keyboardState{};
    ::Microsoft::Xna::Framework::Input::KeyboardState InputHandler::_lastKeyboardState{};
    ::Microsoft::Xna::Framework::Input::MouseState InputHandler::_mouseState{};
    ::Microsoft::Xna::Framework::Input::MouseState InputHandler::_lastMouseState{};
    ::System::Array<::Microsoft::Xna::Framework::Input::GamePadState>* InputHandler::_gamePadStates{};
    ::System::Array<::Microsoft::Xna::Framework::Input::GamePadState>* InputHandler::_lastGamePadStates{};
    ::Microsoft::Xna::Framework::Input::GamePadState InputHandler::_gamePadState{};
    ::Microsoft::Xna::Framework::Input::GamePadState InputHandler::_lastGamePadState{};
    float InputHandler::_gamePadAccuracy{};
    ::System::String* InputHandler::_textInputBuffer{};
    bool InputHandler::_textInputEnabled{};
    int32_t InputHandler::_gamePadIndex{};
    ::System::Array<::Microsoft::Xna::Framework::Input::Buttons>* InputHandler::_digitalButtons{};
    bool InputHandler::_useAnalogTriggerFallback{};
}
namespace ProjectZ::Base {
    ::ProjectZ::Base::RectangleF RectangleF::Empty{};
}
namespace ProjectZ::Base::UI {
    bool UiManager::HideOverlay{};
}
namespace ProjectZ::Base::UI {
    ::Microsoft::Xna::Framework::Color UiRectangle::OpaqueHudColor{};
}
namespace ProjectZ::InGame::Overlay {
    ::System::Collections::Generic::Queue<int32_t>* AchievementOverlay::_pending{};
}
namespace ProjectZ::InGame::Overlay {
    ::Microsoft::Xna::Framework::Point DungeonOverlay::DungeonPoint{};
}
namespace ProjectZ::InGame::Overlay {
    ::Microsoft::Xna::Framework::Rectangle InventoryOverlay::RecItemselection{};
}
namespace ProjectZ::InGame::Overlay {
    ::Microsoft::Xna::Framework::Rectangle ItemSlotOverlay::RecItemselection{};
    int32_t ItemSlotOverlay::DistX{};
    int32_t ItemSlotOverlay::DistY{};
    ::System::Array<::Microsoft::Xna::Framework::Rectangle>* ItemSlotOverlay::_itemSlots{};
    ::System::Array<::ProjectZ::Base::UI::UiRectangle*>* ItemSlotOverlay::_uiBackgroundBoxes{};
}
namespace ProjectZ::InGame::Things {
    ::System::Collections::Generic::Dictionary<::System::String*, ::System::Collections::Generic::List<::System::ValueTuple<::System::String*, ::System::String*>>*>* ModFile::_advancedCache{};
}
namespace ProjectZ::InGame::Things {
    ::System::String* Values::VersionString{};
    ::Microsoft::Xna::Framework::Color Values::ColorBackgroundLight{};
    ::Microsoft::Xna::Framework::Color Values::ColorBackgroundDark{};
    ::Microsoft::Xna::Framework::Color Values::ColorUiEditor{};
    ::Microsoft::Xna::Framework::Color Values::TextboxBackgroundColor{};
    ::Microsoft::Xna::Framework::Color Values::TextboxBlurColor{};
    ::Microsoft::Xna::Framework::Color Values::MapTransitionColor{};
    ::Microsoft::Xna::Framework::Color Values::MapFirstTransitionColor{};
    ::Microsoft::Xna::Framework::Color Values::OverlayBackgroundColor{};
    ::Microsoft::Xna::Framework::Color Values::OverlayBackgroundBlurColor{};
    ::System::String* Values::PathDataFolder{};
    ::System::String* Values::_resolvedMods{};
    int32_t Values::TileSize{};
    int32_t Values::FieldWidth{};
    int32_t Values::FieldHeight{};
    int32_t Values::ToolBarHeight{};
    int32_t Values::LayerBackground{};
    int32_t Values::LayerBottom{};
    int32_t Values::LayerPlayer{};
    int32_t Values::LayerTop{};
    int32_t Values::LightLayer0{};
    int32_t Values::LightLayer1{};
    int32_t Values::LightLayer2{};
    int32_t Values::LightLayer3{};
    int32_t Values::HandItemSlots{};
    int32_t Values::MinWidth{};
    double Values::MenuHeaderSize{};
    double Values::MenuContentSize{};
    double Values::MenuFooterSize{};
    int32_t Values::LetterWidth{};
    int32_t Values::LetterHeight{};
    int32_t Values::GameSaveBlackScreen{};
    int32_t Values::GameRespawnBlackScreen{};
    float Values::ShadowHeightDefault{};
    float Values::ShadowRotationDefault{};
    int32_t Values::SaveRetries{};
    int32_t Values::LoadRetries{};
}
namespace ProjectZ::InGame::Things {
    int32_t GameManager::CloakGreen{};
    int32_t GameManager::CloakBlue{};
    int32_t GameManager::CloakRed{};
    ::System::Array<::System::String*>* GameManager::_dungeonItemTypes{};
    ::System::Array<::System::String*>* GameManager::_dungeonItemLocations{};
    ::System::Array<::System::String*>* GameManager::_equipmentTypes{};
}
namespace ProjectZ::InGame::Things {
    int32_t GameSettings::MenuBorder{};
    bool GameSettings::ClassicSword{};
    bool GameSettings::StoreSavePos{};
    bool GameSettings::Autosave{};
    bool GameSettings::SharedStorage{};
    int32_t GameSettings::LastSavePos{};
    bool GameSettings::ItemsOnRight{};
    bool GameSettings::HideAchievement{};
    bool GameSettings::StreamAssets{};
    bool GameSettings::ThreadMapLoad{};
    int32_t GameSettings::MapTeleport{};
    bool GameSettings::VarWidthFont{};
    bool GameSettings::NoHelperText{};
    bool GameSettings::DialogSkip{};
    bool GameSettings::Uncensored{};
    bool GameSettings::Unmissables{};
    bool GameSettings::PhotosColor{};
    bool GameSettings::NoAnimalDamage{};
    int32_t GameSettings::CameraMode{};
    bool GameSettings::ModernFogEnabled{};
    bool GameSettings::ModernFogDungeon{};
    float GameSettings::ModernFogSharp{};
    float GameSettings::ModernFogOpacity{};
    int32_t GameSettings::ModernFogFade{};
    int32_t GameSettings::ClassicBorder{};
    float GameSettings::ClassicAlpha{};
    int32_t GameSettings::ClassicBias{};
    bool GameSettings::ClassicScrolling{};
    bool GameSettings::ClassicScaling{};
    bool GameSettings::ClassicItemDrop{};
    bool GameSettings::CameraLock{};
    bool GameSettings::SmoothCamera{};
    bool GameSettings::ClassicOverworld{};
    bool GameSettings::ClassicHouses{};
    bool GameSettings::ClassicCaves{};
    bool GameSettings::ClassicDungeons{};
    bool GameSettings::ClassicCastle{};
    bool GameSettings::ClassicEgg{};
    bool GameSettings::Classic2DMaps{};
    bool GameSettings::ClassicBosses{};
    int32_t GameSettings::WindowWidth{};
    int32_t GameSettings::WindowHeight{};
    int32_t GameSettings::WindowPosX{};
    int32_t GameSettings::WindowPosY{};
    int32_t GameSettings::GameScale{};
    int32_t GameSettings::UiScale{};
    int32_t GameSettings::ScreenMode{};
    bool GameSettings::VerticalSync{};
    bool GameSettings::DisableUiBlur{};
    bool GameSettings::PixelSnapping{};
    bool GameSettings::PixelGrid{};
    bool GameSettings::EpilepsySafe{};
    int32_t GameSettings::SeqScaleAmplify{};
    bool GameSettings::ColorCorrection{};
    bool GameSettings::EnableShadows{};
    bool GameSettings::FogEffects{};
    bool GameSettings::GlobalLights{};
    bool GameSettings::ObjectLights{};
    bool GameSettings::ScreenShake{};
    bool GameSettings::ExScreenShake{};
    bool GameSettings::ClassicSprites{};
    int32_t GameSettings::_musicVolume{};
    int32_t GameSettings::_effectVolume{};
    bool GameSettings::ClassicMusic{};
    bool GameSettings::MuteInactive{};
    bool GameSettings::HeartBeep{};
    bool GameSettings::MutePowerups{};
    bool GameSettings::MuteAchievement{};
    float GameSettings::DeadZone{};
    ::System::String* GameSettings::Controller{};
    bool GameSettings::TriggersScale{};
    bool GameSettings::SixButtons{};
    bool GameSettings::SwapButtons{};
    bool GameSettings::OldMovement{};
    bool GameSettings::DigitalAnalog{};
    int32_t GameSettings::TouchGridSize{};
    int32_t GameSettings::TouchControls{};
    int32_t GameSettings::TouchMovement{};
    int32_t GameSettings::TouchOpacity{};
    int32_t GameSettings::ShadowOpacity{};
    int32_t GameSettings::TouchScaling{};
    bool GameSettings::TouchSticks{};
    ::System::Collections::Generic::Dictionary<::System::String*, ::Microsoft::Xna::Framework::Vector2>* GameSettings::TouchLayout{};
    int32_t GameSettings::EnemyBonusHP{};
    int32_t GameSettings::DamageFactor{};
    int32_t GameSettings::DmgCooldown{};
    float GameSettings::MoveSpeedAdded{};
    bool GameSettings::NoHeartDrops{};
    bool GameSettings::NoDamageLaunch{};
    bool GameSettings::MirrorReflects{};
    bool GameSettings::SwGrabNormal{};
    bool GameSettings::SwGrabWorldItem{};
    bool GameSettings::SwGrabFairy{};
    bool GameSettings::SwGrabSmallKey{};
    bool GameSettings::SwBoomerang{};
    bool GameSettings::SwSmackBombs{};
    bool GameSettings::SwMissileBlock{};
    bool GameSettings::SwBreakPots{};
    bool GameSettings::SwBeamShrubs{};
    bool GameSettings::ChInvincibility{};
    bool GameSettings::ChInfinRupees{};
    bool GameSettings::ChInfinPowder{};
    bool GameSettings::ChInfinBombs{};
    bool GameSettings::ChInfinArrows{};
    bool GameSettings::ChNoClipping{};
    bool GameSettings::ChOneHitKills{};
    bool GameSettings::ChGiveAllItems{};
}
namespace ProjectZ::InGame::Things {
    ::System::Array<::ProjectZ::InGame::Things::ItemDropTable_LootTable>* ItemDropTable::ItemDrops{};
    ::System::Array<::ProjectZ::InGame::Things::ItemDropTable_RandomTable>* ItemDropTable::RandomDrops{};
}
namespace ProjectZ::InGame::Things {
    ::System::Random* GameMath::_rand{};
}
namespace ProjectZ::InGame::Controls {
    ::System::Collections::Generic::Dictionary<::ProjectZ::InGame::Controls::CButtons, ::ProjectZ::InGame::Controls::ButtonMapper*>* ControlHandler::ButtonDictionary{};
    ::ProjectZ::InGame::Controls::CButtons ControlHandler::DebugButtons{};
    ::ProjectZ::InGame::Controls::CButtons ControlHandler::ConfirmButton{};
    ::ProjectZ::InGame::Controls::CButtons ControlHandler::CancelButton{};
    bool ControlHandler::LastKeyboardDown{};
    bool ControlHandler::LastDirectionDPad{};
    float ControlHandler::_scrollCounter{};
    bool ControlHandler::_initDirection{};
    ::System::Array<::System::String*>* ControlHandler::ControllerNames{};
    ::System::Array2<::System::String*>* ControlHandler::ControllerLabels{};
    int32_t ControlHandler::ControllerIndex{};
    bool ControlHandler::reverse_trendy_labels{};
    bool ControlHandler::reverse_teleport_labels{};
    bool ControlHandler::reverse_settings_labels{};
    ::System::Collections::Generic::Dictionary<::System::String*, int32_t>* ControlHandler::ButtonIndexMap{};
}
namespace ProjectZ::InGame::Controls {
    ::System::Collections::Generic::List<::ProjectZ::InGame::Controls::VirtualButton*>* VirtualController::_buttons{};
    ::ProjectZ::InGame::Controls::VirtualButton* VirtualController::_controllerButton{};
    ::ProjectZ::InGame::Controls::VirtualStick* VirtualController::_leftStick{};
    ::ProjectZ::InGame::Controls::VirtualStick* VirtualController::_rightStick{};
    ::ProjectZ::InGame::Graphics::DictAtlasEntry* VirtualController::_dPadSprite{};
    ::Microsoft::Xna::Framework::Rectangle VirtualController::_dPadBounds{};
    ::Microsoft::Xna::Framework::Rectangle VirtualController::_dPadDefaultBounds{};
    bool VirtualController::_dPadActive{};
    bool VirtualController::_dPadEditorOnly{};
    float VirtualController::_controllerHideTimer{};
    bool VirtualController::_controllerButtonHidden{};
    float VirtualController::DPadButtonAlpha{};
    float VirtualController::DPadShadowAlpha{};
    bool VirtualController::menu{};
    int32_t VirtualController::_screenWidth{};
    int32_t VirtualController::_screenHeight{};
    ::System::Array<::System::String*>* VirtualController::LayoutKeys{};
    bool VirtualController::__p_EditMode{};
    ::Microsoft::Xna::Framework::Color VirtualController::EditGridColor{};
    int32_t VirtualController::_editKeepAlive{};
    float VirtualController::_editTime{};
    ::System::Nullable<int32_t> VirtualController::_dragTouchId{};
    ::System::String* VirtualController::_dragKey{};
    ::Microsoft::Xna::Framework::Vector2 VirtualController::_dragStartTouch{};
    ::Microsoft::Xna::Framework::Vector2 VirtualController::_dragStartOffset{};
    bool VirtualController::_dragMoved{};
    ::System::String* VirtualController::_lastTapKey{};
    float VirtualController::_lastTapTime{};
}
namespace ProjectZ::InGame::GameObjects::Base {
    ::System::Array<::Microsoft::Xna::Framework::Vector2>* AnimationHelper::DirectionOffset{};
}
namespace ProjectZ::InGame::GameObjects::Base::Components {
    int32_t AiComponent::Index{};
    int32_t AiComponent::Mask{};
}
namespace ProjectZ::InGame::GameObjects::Base::Components {
    int32_t BaseAnimationComponent::Index{};
    int32_t BaseAnimationComponent::Mask{};
}
namespace ProjectZ::InGame::GameObjects::Base::Components {
    int32_t BlurDrawComponent::Index{};
    int32_t BlurDrawComponent::Mask{};
}
namespace ProjectZ::InGame::GameObjects::Base::Components {
    int32_t BodyComponent::Index{};
    int32_t BodyComponent::Mask{};
}
namespace ProjectZ::InGame::GameObjects::Base::Components {
    ::Microsoft::Xna::Framework::Rectangle BodyDrawComponent::_sourceGrass{};
    ::Microsoft::Xna::Framework::Rectangle BodyDrawComponent::_sourceWater{};
}
namespace ProjectZ::InGame::GameObjects::Base::Components {
    int32_t CarriableComponent::Index{};
    int32_t CarriableComponent::Mask{};
}
namespace ProjectZ::InGame::GameObjects::Base::Components {
    int32_t CollisionComponent::Index{};
    int32_t CollisionComponent::Mask{};
}
namespace ProjectZ::InGame::GameObjects::Base::Components {
    int32_t Component::Index{};
}
namespace ProjectZ::InGame::GameObjects::Base::Components {
    int32_t DamageFieldComponent::Index{};
    int32_t DamageFieldComponent::Mask{};
}
namespace ProjectZ::InGame::GameObjects::Base::Components {
    int32_t DrawComponent::Index{};
    int32_t DrawComponent::Mask{};
}
namespace ProjectZ::InGame::GameObjects::Base::Components {
    int32_t DrawShadowComponent::Index{};
    int32_t DrawShadowComponent::Mask{};
}
namespace ProjectZ::InGame::GameObjects::Base::Components {
    int32_t HittableComponent::Index{};
    int32_t HittableComponent::Mask{};
}
namespace ProjectZ::InGame::GameObjects::Base::Components {
    int32_t InteractComponent::Index{};
    int32_t InteractComponent::Mask{};
}
namespace ProjectZ::InGame::GameObjects::Base::Components {
    int32_t KeyChangeListenerComponent::Index{};
    int32_t KeyChangeListenerComponent::Mask{};
}
namespace ProjectZ::InGame::GameObjects::Base::Components {
    int32_t LightDrawComponent::Index{};
    int32_t LightDrawComponent::Mask{};
}
namespace ProjectZ::InGame::GameObjects::Base::Components {
    int32_t MovingSolidComponent::Index{};
    int32_t MovingSolidComponent::Mask{};
}
namespace ProjectZ::InGame::GameObjects::Base::Components {
    int32_t ObjectCollisionComponent::Index{};
    int32_t ObjectCollisionComponent::Mask{};
}
namespace ProjectZ::InGame::GameObjects::Base::Components {
    int32_t OcarinaListenerComponent::Index{};
    int32_t OcarinaListenerComponent::Mask{};
}
namespace ProjectZ::InGame::GameObjects::Base::Components {
    int32_t PushableComponent::Index{};
    int32_t PushableComponent::Mask{};
}
namespace ProjectZ::InGame::GameObjects::Base::Components {
    int32_t UpdateComponent::Index{};
    int32_t UpdateComponent::Mask{};
}
namespace ProjectZ::InGame::GameObjects::Enemies {
    float EnemyBooBuddy::_positionRadiant{};
}
namespace ProjectZ::InGame::GameObjects::Enemies {
    ::System::Array<::Microsoft::Xna::Framework::Vector2>* EnemyWaterTektite::Directions{};
}
namespace ProjectZ::InGame::GameObjects::Effects {
    ::Microsoft::Xna::Framework::Vector2 ObjPowerupSparks::_convergeOffset{};
}
namespace ProjectZ::InGame::GameObjects::Things {
    ::System::Array2<::System::ValueTuple<int32_t, int32_t, ::Microsoft::Xna::Framework::Graphics::SpriteEffects>>* ObjLeafClassic::FrameData{};
    ::Microsoft::Xna::Framework::Color ObjLeafClassic::SwampTint{};
}
namespace ProjectZ::InGame::GameObjects::Things {
    ::ProjectZ::InGame::GameObjects::Things::ObjMoveStone* ObjMoveStone::_activePushStone{};
}
namespace ProjectZ::InGame::GameObjects::Things {
    ::System::Collections::Generic::Dictionary<int32_t, int32_t>* ObjMusic::SongToDungeon{};
}
namespace ProjectZ::InGame::GameObjects::Things {
    ::System::Collections::Generic::Dictionary<int32_t, ::ProjectZ::InGame::GameObjects::Things::ObjOverworldTeleporter*>* ObjOverworldTeleporter::TeleporterDictionary{};
}
namespace ProjectZ::InGame::GameObjects::Things {
    ::ProjectZ::InGame::Map::Map* ObjPositionDialog::CurrentMap{};
}
namespace ProjectZ::InGame::GameObjects::Things {
    float ObjPullLever::LeverState{};
}
namespace ProjectZ::InGame::GameObjects::Things {
    ::Microsoft::Xna::Framework::Vector2 ObjWaterfallSound::_maxPosition{};
    float ObjWaterfallSound::_maxDistance{};
    double ObjWaterfallSound::_lastTime{};
    float ObjWaterfallSound::_soundTimer{};
}
namespace ProjectZ::InGame::GameObjects {
    ::System::Collections::Generic::Dictionary<::System::String*, int32_t>* EnemyLives::_defaultValues{};
    int32_t EnemyLives::AnglerFry{};
    int32_t EnemyLives::AntiFairy{};
    int32_t EnemyLives::AntiKirby{};
    int32_t EnemyLives::ArmMimic{};
    int32_t EnemyLives::Armos{};
    int32_t EnemyLives::Beetle{};
    int32_t EnemyLives::Bloober{};
    int32_t EnemyLives::Bomber{};
    int32_t EnemyLives::Bombite{};
    int32_t EnemyLives::BombiteGreen{};
    int32_t EnemyLives::BonePutter{};
    int32_t EnemyLives::BonePutterWing{};
    int32_t EnemyLives::BooBuddy{};
    int32_t EnemyLives::BuzzBlob{};
    int32_t EnemyLives::CamoGoblin{};
    int32_t EnemyLives::CheepCheep{};
    int32_t EnemyLives::Crab{};
    int32_t EnemyLives::Crow{};
    int32_t EnemyLives::Darknut{};
    int32_t EnemyLives::DarknutSpear{};
    int32_t EnemyLives::Fish{};
    int32_t EnemyLives::FlyingTile{};
    int32_t EnemyLives::Gel{};
    int32_t EnemyLives::Ghini{};
    int32_t EnemyLives::GhiniGiant{};
    int32_t EnemyLives::Gibdo{};
    int32_t EnemyLives::Goomba{};
    int32_t EnemyLives::GopongaFlower{};
    int32_t EnemyLives::GopongaGiant{};
    int32_t EnemyLives::GreenZol{};
    int32_t EnemyLives::HardhatBeetle{};
    int32_t EnemyLives::IronMask{};
    int32_t EnemyLives::Karakoro{};
    int32_t EnemyLives::Keese{};
    int32_t EnemyLives::Leever{};
    int32_t EnemyLives::LikeLike{};
    int32_t EnemyLives::MadBomber{};
    int32_t EnemyLives::MaskMimic{};
    int32_t EnemyLives::MiniMoldorm{};
    int32_t EnemyLives::Moblin{};
    int32_t EnemyLives::MoblinSword{};
    int32_t EnemyLives::MoblinPig{};
    int32_t EnemyLives::MoblinPigSword{};
    int32_t EnemyLives::Octorok{};
    int32_t EnemyLives::OctorokWinged{};
    int32_t EnemyLives::Pairodd{};
    int32_t EnemyLives::Peahat{};
    int32_t EnemyLives::Pincer{};
    int32_t EnemyLives::PiranhaPlant{};
    int32_t EnemyLives::Pokey{};
    int32_t EnemyLives::PokeyPart{};
    int32_t EnemyLives::PolsVoice{};
    int32_t EnemyLives::Raven{};
    int32_t EnemyLives::RedZol{};
    int32_t EnemyLives::RiverZora{};
    int32_t EnemyLives::Rope{};
    int32_t EnemyLives::SeaUrchin{};
    int32_t EnemyLives::ShroudedStalfos{};
    int32_t EnemyLives::SpikedBeetle{};
    int32_t EnemyLives::SpinyBeetle{};
    int32_t EnemyLives::StalfosGreen{};
    int32_t EnemyLives::StalfosKnight{};
    int32_t EnemyLives::StalfosOrange{};
    int32_t EnemyLives::Star{};
    int32_t EnemyLives::Tektite{};
    int32_t EnemyLives::Vacuum{};
    int32_t EnemyLives::Vire{};
    int32_t EnemyLives::WaterTektite{};
    int32_t EnemyLives::Wizzrobe{};
    int32_t EnemyLives::Zombie{};
    int32_t EnemyLives::ArmosKnight{};
    int32_t EnemyLives::BaCSoldier{};
    int32_t EnemyLives::Blaino{};
    int32_t EnemyLives::CueBall{};
    int32_t EnemyLives::DesertLanmola{};
    int32_t EnemyLives::DodongoSnake{};
    int32_t EnemyLives::GiantBuzzBlob{};
    int32_t EnemyLives::Ghoma{};
    int32_t EnemyLives::GrimCreeperFly{};
    int32_t EnemyLives::Hinox{};
    int32_t EnemyLives::KingMoblin{};
    int32_t EnemyLives::MStalfos{};
    int32_t EnemyLives::MStalfosMid{};
    int32_t EnemyLives::RollingBones{};
    int32_t EnemyLives::Smasher{};
    int32_t EnemyLives::StoneHinox{};
    int32_t EnemyLives::TurtleRock{};
    int32_t EnemyLives::AnglerFish{};
    int32_t EnemyLives::EvilEagle{};
    int32_t EnemyLives::Facade{};
    int32_t EnemyLives::F_GiantZol{};
    int32_t EnemyLives::F_Agahnim{};
    int32_t EnemyLives::F_Moldorm{};
    int32_t EnemyLives::F_Ganon{};
    int32_t EnemyLives::F_DethI{};
    int32_t EnemyLives::Genie{};
    int32_t EnemyLives::GenieBottle{};
    int32_t EnemyLives::HardHitBeetle{};
    int32_t EnemyLives::HotHead{};
    int32_t EnemyLives::Moldorm{};
    int32_t EnemyLives::SlimeEel{};
    int32_t EnemyLives::SlimeEye{};
    int32_t EnemyLives::SlimeEyeHalf{};
}
namespace ProjectZ::InGame::GameObjects {
    ::System::Collections::Generic::Dictionary<::System::String*, ::ProjectZ::InGame::GameObjects::GameObjectTemplate*>* GameObjectTemplates::ObjectTemplates{};
    ::System::Collections::Generic::Dictionary<::System::String*, ::System::Delegate<::ProjectZ::InGame::GameObjects::Base::GameObject*(::System::Array<::System::Object*>*)>*>* GameObjectTemplates::ObjectSpawner{};
    ::System::Collections::Generic::Dictionary<::System::String*, ::System::Array<::System::Reflection::ParameterInfo*>*>* GameObjectTemplates::GameObjectParameter{};
}
namespace ProjectZ::InGame::GameObjects::Identifiers {
    ::Microsoft::Xna::Framework::Vector2 ObjOverworld::GridOrigin{};
}
namespace ProjectZ::InGame::GameObjects::NPCs {
    ::ProjectZ::InGame::GameObjects::NPCs::ObjFish* ObjLinkFishing::HookedFish{};
    ::Microsoft::Xna::Framework::Vector2 ObjLinkFishing::HookPosition{};
    bool ObjLinkFishing::HasFish{};
}
namespace ProjectZ::InGame::GameObjects::NPCs {
    int32_t ObjPhotoMouse::SwimTime{};
}
namespace ProjectZ::InGame::GameObjects {
    int32_t ObjLink::BlinkTime{};
    int32_t ObjLink::CooldownTime{};
}
namespace ProjectZ::InGame::Graphics {
    int32_t DrawHelper::CurrentShadowIndex{};
    ::System::Array<int16_t>* DrawHelper::IndexDataShadow{};
    float DrawHelper::ShadowHeight{};
    float DrawHelper::ShadowOffset{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* DrawHelper::LastShadowTexture{};
    ::Microsoft::Xna::Framework::Matrix DrawHelper::projectionMatrix{};
    ::Microsoft::Xna::Framework::Matrix DrawHelper::outMatrix{};
    ::System::Array<::ProjectZ::InGame::Graphics::DrawHelper_VertexPositionPositionColorTexture>* DrawHelper::ShadowVertexArray{};
}
namespace ProjectZ::InGame::Graphics {
    ::Microsoft::Xna::Framework::Graphics::VertexDeclaration* DrawHelper_VertexPositionPositionColorTexture::VertexDeclaration{};
}
namespace ProjectZ::InGame::Graphics {
    ::System::Runtime::CompilerServices::ConditionalWeakTable<::Microsoft::Xna::Framework::Graphics::Texture2D*, ::ProjectZ::InGame::Graphics::HdTexture_ScaleBox*>* HdTexture::_scales{};
    bool HdTexture::_supported{};
}
namespace ProjectZ::InGame::Graphics {
    ::ProjectZ::InGame::Graphics::DictAtlasEntry* ItemDrawHelper::SpriteLetter{};
    ::ProjectZ::InGame::Graphics::DictAtlasEntry* ItemDrawHelper::SpriteHeart{};
    ::ProjectZ::InGame::Graphics::DictAtlasEntry* ItemDrawHelper::SpriteRubee{};
    ::ProjectZ::InGame::Graphics::DictAtlasEntry* ItemDrawHelper::SpriteKey{};
    ::Microsoft::Xna::Framework::Rectangle ItemDrawHelper::RecLetters{};
    ::Microsoft::Xna::Framework::Rectangle ItemDrawHelper::RecHeart{};
    ::Microsoft::Xna::Framework::Rectangle ItemDrawHelper::RecRubee{};
    ::Microsoft::Xna::Framework::Rectangle ItemDrawHelper::RecKey{};
    int32_t ItemDrawHelper::_heartsDistanceA{};
    int32_t ItemDrawHelper::_heartsDistanceB{};
    int32_t ItemDrawHelper::LetterMargin{};
    ::Microsoft::Xna::Framework::Point ItemDrawHelper::RubeeSize{};
    ::Microsoft::Xna::Framework::Point ItemDrawHelper::KeySize{};
    int32_t ItemDrawHelper::_paddingHud{};
    ::Microsoft::Xna::Framework::Color ItemDrawHelper::_relictColorOne{};
    ::Microsoft::Xna::Framework::Color ItemDrawHelper::_relictColorTwo{};
    ::Microsoft::Xna::Framework::Rectangle ItemDrawHelper::_recRelicts{};
    float ItemDrawHelper::_colorCounter{};
    int32_t ItemDrawHelper::LetterWidth{};
    int32_t ItemDrawHelper::LetterHeight{};
    float ItemDrawHelper::_rubyCounter{};
    float ItemDrawHelper::_rubyTime{};
    float ItemDrawHelper::_rubySoundIndex{};
    int32_t ItemDrawHelper::_rubyStart{};
    int32_t ItemDrawHelper::_rubyEnd{};
    int32_t ItemDrawHelper::_rubyCount{};
    bool ItemDrawHelper::_rubyAnimation{};
    float ItemDrawHelper::_heartCounter{};
    int32_t ItemDrawHelper::_heartCount{};
    bool ItemDrawHelper::_heartAnimation{};
    bool ItemDrawHelper::_heartSounds{};
    ::System::Array<::Microsoft::Xna::Framework::Color>* ItemDrawHelper::CloakColors{};
    int32_t ItemDrawHelper::tunic_red_r{};
    int32_t ItemDrawHelper::tunic_red_g{};
    int32_t ItemDrawHelper::tunic_red_b{};
    int32_t ItemDrawHelper::tunic_grn_r{};
    int32_t ItemDrawHelper::tunic_grn_g{};
    int32_t ItemDrawHelper::tunic_grn_b{};
    int32_t ItemDrawHelper::tunic_blu_r{};
    int32_t ItemDrawHelper::tunic_blu_g{};
    int32_t ItemDrawHelper::tunic_blu_b{};
    bool ItemDrawHelper::instrument_color_cycle{};
}
namespace ProjectZ::InGame::Graphics {
    bool MipChain::Enabled{};
    ::System::Text::RegularExpressions::Regex* MipChain::MipFileRegex{};
}
namespace ProjectZ::InGame::Graphics {
    ::Microsoft::Xna::Framework::Graphics::Effect* Resources::RoundedCornerEffect{};
    ::Microsoft::Xna::Framework::Graphics::Effect* Resources::BlurEffect{};
    ::Microsoft::Xna::Framework::Graphics::Effect* Resources::RoundedCornerBlurEffect{};
    ::Microsoft::Xna::Framework::Graphics::Effect* Resources::BlurEffectV{};
    ::Microsoft::Xna::Framework::Graphics::Effect* Resources::BlurEffectH{};
    ::Microsoft::Xna::Framework::Graphics::Effect* Resources::BBlurEffectV{};
    ::Microsoft::Xna::Framework::Graphics::Effect* Resources::BBlurEffectH{};
    ::Microsoft::Xna::Framework::Graphics::Effect* Resources::BBlurMapping{};
    ::Microsoft::Xna::Framework::Graphics::Effect* Resources::FullShadowEffect{};
    ::Microsoft::Xna::Framework::Graphics::Effect* Resources::SaturationEffect{};
    ::Microsoft::Xna::Framework::Graphics::Effect* Resources::WobbleEffect{};
    ::Microsoft::Xna::Framework::Graphics::Effect* Resources::CircleShader{};
    ::Microsoft::Xna::Framework::Graphics::Effect* Resources::LightShader{};
    ::Microsoft::Xna::Framework::Graphics::Effect* Resources::LightFadeShader{};
    ::Microsoft::Xna::Framework::Graphics::Effect* Resources::ThanosShader{};
    ::Microsoft::Xna::Framework::Graphics::Effect* Resources::PixelGrid{};
    ::Microsoft::Xna::Framework::Graphics::Effect* Resources::ColorCorrect{};
    ::ProjectZ::InGame::Graphics::SpriteShader* Resources::DamageSpriteShader0{};
    ::ProjectZ::InGame::Graphics::SpriteShader* Resources::DamageSpriteShader1{};
    ::ProjectZ::InGame::Graphics::SpriteShader* Resources::CloudShader{};
    ::ProjectZ::InGame::Graphics::SpriteShader* Resources::ThanosSpriteShader0{};
    ::ProjectZ::InGame::Graphics::SpriteShader* Resources::ThanosSpriteShader1{};
    ::ProjectZ::InGame::Graphics::SpriteShader* Resources::WindFishShader{};
    ::ProjectZ::InGame::Graphics::SpriteShader* Resources::ColorShader{};
    ::ProjectZ::InGame::Graphics::SpriteShader* Resources::ShockShader0{};
    ::ProjectZ::InGame::Graphics::SpriteShader* Resources::ShockShader1{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* Resources::SprButtons{};
    ::Microsoft::Xna::Framework::Graphics::SpriteFont* Resources::EditorFont{};
    ::Microsoft::Xna::Framework::Graphics::SpriteFont* Resources::EditorFontMonoSpace{};
    ::Microsoft::Xna::Framework::Graphics::SpriteFont* Resources::EditorFontSmallMonoSpace{};
    ::Microsoft::Xna::Framework::Graphics::SpriteFont* Resources::GameHeaderFont{};
    ::Microsoft::Xna::Framework::Graphics::SpriteFont* Resources::FontCredits{};
    ::Microsoft::Xna::Framework::Graphics::SpriteFont* Resources::FontCreditsHeader{};
    ::Microsoft::Xna::Framework::Graphics::SpriteFont* Resources::smallFont{};
    ::Microsoft::Xna::Framework::Graphics::SpriteFont* Resources::smallFont_redux{};
    ::Microsoft::Xna::Framework::Graphics::SpriteFont* Resources::smallFont_vwf{};
    ::Microsoft::Xna::Framework::Graphics::SpriteFont* Resources::smallFont_vwf_redux{};
    ::MonoGame::Extended::BitmapFonts::BitmapFont* Resources::smallFont_chn{};
    ::MonoGame::Extended::BitmapFonts::BitmapFont* Resources::smallFont_chn_redux{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* Resources::EditorEyeOpen{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* Resources::EditorEyeClosed{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* Resources::EditorIconDelete{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* Resources::SprWhite{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* Resources::SprTiledBlock{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* Resources::SprObjectsAnimated{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* Resources::SprNpCs{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* Resources::SprNpCsRedux{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* Resources::SprEnemies{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* Resources::SprMidBoss{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* Resources::SprNightmares{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* Resources::SprShadow{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* Resources::SprBlurTileset{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* Resources::SprLink{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* Resources::SprLinkCloak{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* Resources::SprGameSequences{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* Resources::SprGameSequencesFinal{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* Resources::SprFog{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* Resources::SprLight{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* Resources::SprLightRoomH{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* Resources::SprLightRoomV{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* Resources::SprMamuLight{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* Resources::NoiseTexture{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* Resources::SprIconOptions{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* Resources::SprIconErase{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* Resources::SprIconCopy{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* Resources::EditorIconEdit{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* Resources::EditorIconSelect{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* Resources::sgbBorder{};
    ::System::Collections::Generic::Dictionary<::System::String*, int32_t>* Resources::TilesetSizes{};
    ::System::Collections::Generic::Dictionary<::System::String*, ::Microsoft::Xna::Framework::Audio::SoundEffect*>* Resources::SoundEffects{};
    ::System::Collections::Generic::Dictionary<::System::String*, ::Microsoft::Xna::Framework::Graphics::Texture2D*>* Resources::TextureList{};
    int32_t Resources::GameFontHeight{};
    int32_t Resources::EditorFontHeight{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* Resources::SprPhotosEng{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* Resources::SprPhotosChn{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* Resources::SprPhotosDeu{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* Resources::SprPhotosEsp{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* Resources::SprPhotosFre{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* Resources::SprPhotosInd{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* Resources::SprPhotosIta{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* Resources::SprPhotosPor{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* Resources::SprPhotosRus{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* Resources::SprPhotosSwe{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* Resources::SprPhotosEngRedux{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* Resources::SprPhotosChnRedux{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* Resources::SprPhotosDeuRedux{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* Resources::SprPhotosEspRedux{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* Resources::SprPhotosFreRedux{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* Resources::SprPhotosIndRedux{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* Resources::SprPhotosItaRedux{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* Resources::SprPhotosPorRedux{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* Resources::SprPhotosRusRedux{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* Resources::SprPhotosSweRedux{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* Resources::SprObjectsEng{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* Resources::SprObjectsChn{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* Resources::SprObjectsDeu{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* Resources::SprObjectsEsp{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* Resources::SprObjectsFre{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* Resources::SprObjectsInd{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* Resources::SprObjectsIta{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* Resources::SprObjectsPor{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* Resources::SprObjectsRus{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* Resources::SprObjectsSwe{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* Resources::SprMiniMapEng{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* Resources::SprMiniMapChn{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* Resources::SprMiniMapDeu{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* Resources::SprMiniMapEsp{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* Resources::SprMiniMapFre{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* Resources::SprMiniMapInd{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* Resources::SprMiniMapIta{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* Resources::SprMiniMapPor{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* Resources::SprMiniMapRus{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* Resources::SprMiniMapSwe{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* Resources::SprItemEng{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* Resources::SprItemChn{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* Resources::SprItemDeu{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* Resources::SprItemEsp{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* Resources::SprItemFre{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* Resources::SprItemInd{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* Resources::SprItemIta{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* Resources::SprItemPor{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* Resources::SprItemRus{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* Resources::SprItemSwe{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* Resources::SprItemEngRedux{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* Resources::SprItemChnRedux{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* Resources::SprItemDeuRedux{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* Resources::SprItemEspRedux{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* Resources::SprItemFreRedux{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* Resources::SprItemIndRedux{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* Resources::SprItemItaRedux{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* Resources::SprItemPorRedux{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* Resources::SprItemRusRedux{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* Resources::SprItemSweRedux{};
    ::System::Collections::Generic::Dictionary<::System::String*, ::System::String*>* Resources::_atlasPathCache{};
    ::System::Collections::Generic::Dictionary<::System::String*, ::ProjectZ::InGame::Graphics::DictAtlasEntry*>* Resources::SpriteAtlas{};
    ::System::Collections::Generic::Dictionary<::System::String*, ::ProjectZ::InGame::Graphics::DictAtlasEntry*>* Resources::SpriteAtlasChn{};
    ::System::Collections::Generic::Dictionary<::System::String*, ::ProjectZ::InGame::Graphics::DictAtlasEntry*>* Resources::SpriteAtlasDeu{};
    ::System::Collections::Generic::Dictionary<::System::String*, ::ProjectZ::InGame::Graphics::DictAtlasEntry*>* Resources::SpriteAtlasEsp{};
    ::System::Collections::Generic::Dictionary<::System::String*, ::ProjectZ::InGame::Graphics::DictAtlasEntry*>* Resources::SpriteAtlasFre{};
    ::System::Collections::Generic::Dictionary<::System::String*, ::ProjectZ::InGame::Graphics::DictAtlasEntry*>* Resources::SpriteAtlasInd{};
    ::System::Collections::Generic::Dictionary<::System::String*, ::ProjectZ::InGame::Graphics::DictAtlasEntry*>* Resources::SpriteAtlasIta{};
    ::System::Collections::Generic::Dictionary<::System::String*, ::ProjectZ::InGame::Graphics::DictAtlasEntry*>* Resources::SpriteAtlasPor{};
    ::System::Collections::Generic::Dictionary<::System::String*, ::ProjectZ::InGame::Graphics::DictAtlasEntry*>* Resources::SpriteAtlasRus{};
    ::System::Collections::Generic::Dictionary<::System::String*, ::ProjectZ::InGame::Graphics::DictAtlasEntry*>* Resources::SpriteAtlasSwe{};
    ::System::Collections::Generic::Dictionary<::System::String*, ::ProjectZ::InGame::Graphics::DictAtlasEntry*>* Resources::SpriteAtlasRedux{};
    ::System::Collections::Generic::Dictionary<::System::String*, ::ProjectZ::InGame::Graphics::DictAtlasEntry*>* Resources::SpriteAtlasChnRedux{};
    ::System::Collections::Generic::Dictionary<::System::String*, ::ProjectZ::InGame::Graphics::DictAtlasEntry*>* Resources::SpriteAtlasDeuRedux{};
    ::System::Collections::Generic::Dictionary<::System::String*, ::ProjectZ::InGame::Graphics::DictAtlasEntry*>* Resources::SpriteAtlasEspRedux{};
    ::System::Collections::Generic::Dictionary<::System::String*, ::ProjectZ::InGame::Graphics::DictAtlasEntry*>* Resources::SpriteAtlasFreRedux{};
    ::System::Collections::Generic::Dictionary<::System::String*, ::ProjectZ::InGame::Graphics::DictAtlasEntry*>* Resources::SpriteAtlasIndRedux{};
    ::System::Collections::Generic::Dictionary<::System::String*, ::ProjectZ::InGame::Graphics::DictAtlasEntry*>* Resources::SpriteAtlasItaRedux{};
    ::System::Collections::Generic::Dictionary<::System::String*, ::ProjectZ::InGame::Graphics::DictAtlasEntry*>* Resources::SpriteAtlasPorRedux{};
    ::System::Collections::Generic::Dictionary<::System::String*, ::ProjectZ::InGame::Graphics::DictAtlasEntry*>* Resources::SpriteAtlasRusRedux{};
    ::System::Collections::Generic::Dictionary<::System::String*, ::ProjectZ::InGame::Graphics::DictAtlasEntry*>* Resources::SpriteAtlasSweRedux{};
    ::System::Collections::Generic::Dictionary<::System::ValueTuple<::ProjectZ::InGame::Graphics::Resources_AtlasLanguage, ::ProjectZ::InGame::Graphics::Resources_AtlasVariant>, ::System::Collections::Generic::Dictionary<::System::String*, ::ProjectZ::InGame::Graphics::DictAtlasEntry*>*>* Resources::Atlases{};
    ::System::Collections::Generic::HashSet<::System::String*>* Resources::_languageSet{};
    ::System::Collections::Generic::Dictionary<::System::String*, ::System::String*>* Resources::_textureFallbackNameCache{};
}
namespace ProjectZ::InGame::Graphics {
    ::System::Collections::Generic::Dictionary<::System::String*, ::ProjectZ::InGame::Graphics::SpriteAtlasSerialization_SpriteAtlas*>* SpriteAtlasSerialization::_atlasCache{};
}
namespace ProjectZ::InGame::Interface {
    ::Microsoft::Xna::Framework::Graphics::RasterizerState* InterfaceElement::UiRasterizer{};
    ::Microsoft::Xna::Framework::Graphics::RasterizerState* InterfaceElement::UiScissorRasterizer{};
    ::Microsoft::Xna::Framework::Graphics::RasterizerState* InterfaceElement::ActiveRasterizer{};
    ::Microsoft::Xna::Framework::Color InterfaceElement::MainTextColor{};
    int32_t InterfaceElement::label_text_color_red{};
    int32_t InterfaceElement::label_text_color_grn{};
    int32_t InterfaceElement::label_text_color_blu{};
}
namespace ProjectZ::InGame::Interface {
    float InterfaceSlider::_scrollCounter{};
    int32_t InterfaceSlider::_scrollStartTime{};
    int32_t InterfaceSlider::_scrollTime{};
}
namespace ProjectZ::InGame::Interface {
    float PageTooltip::paddingX{};
    float PageTooltip::paddingY{};
    float PageTooltip::widthScale{};
    ::Microsoft::Xna::Framework::Color PageTooltip::backgroundColor{};
    float PageTooltip::backgroundAlpha{};
    ::Microsoft::Xna::Framework::Color PageTooltip::borderColor{};
    float PageTooltip::borderAlpha{};
    int32_t PageTooltip::borderThickness{};
}
namespace ProjectZ::InGame::Map {
    bool Camera::LockCamera{};
    bool Camera::SnapCamera{};
    float Camera::SnapCameraTimer{};
    bool Camera::SnapCameraOnce{};
    bool Camera::ForceClassic{};
}
namespace ProjectZ::InGame::Map {
    ::ProjectZ::InGame::Map::Camera* MapManager::Camera{};
    ::ProjectZ::InGame::GameObjects::ObjLink* MapManager::ObjLink{};
    ::Microsoft::Xna::Framework::Graphics::BlendState* MapManager::LightBlendState{};
    ::Microsoft::Xna::Framework::Vector2 MapManager::CameraOffset{};
}
namespace ProjectZ::InGame::Map {
    ::Microsoft::Xna::Framework::Graphics::Effect* ObjectManager::CurrentEffect{};
    ::Microsoft::Xna::Framework::Rectangle ObjectManager::UpdateField{};
    ::Microsoft::Xna::Framework::Rectangle ObjectManager::ActualField{};
    int32_t ObjectManager::ViewportX{};
    int32_t ObjectManager::ViewportY{};
    int32_t ObjectManager::ViewportW{};
    int32_t ObjectManager::ViewportH{};
}
namespace ProjectZ::InGame::Pages {
    ::System::Array<::System::Type*>* PageManager::_nonResumablePages{};
}
namespace ProjectZ::InGame::Pages {
    ::System::Array<::System::ValueTuple<::ProjectZ::InGame::Controls::CButtons, int32_t>>* AchievementsPage::_scrollButtons{};
}
namespace ProjectZ::InGame::Pages {
    ::System::Array<::ProjectZ::InGame::Interface::InterfaceLabel*>* ControlMappingPage::_buttonLabels{};
}
namespace ProjectZ::InGame::SaveLoad {
    int32_t AchievementManager::Count{};
    ::System::Array<bool>* AchievementManager::_earned{};
}
namespace ProjectZ::InGame::SaveLoad {
    ::System::Collections::Generic::Dictionary<int32_t, ::System::String*>* SaveCondition::BracketDictionary{};
}
namespace ProjectZ::InGame::SaveLoad {
    ::ProjectZ::InGame::SaveLoad::SaveManager* SaveGameSaveLoad::playerSaveState{};
    ::System::String* SaveGameSaveLoad::SaveFileName{};
    ::System::String* SaveGameSaveLoad::SaveFileNameGame{};
}
namespace ProjectZ::InGame::SaveLoad {
    ::System::Array<::ProjectZ::InGame::SaveLoad::SaveStateManager_SaveState*>* SaveStateManager::SaveStates{};
}
namespace ProjectZ::InGame::Screens {
    ::Microsoft::Xna::Framework::Graphics::Texture2D* IntroScreen::_sprIntro_eng{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* IntroScreen::_sprIntro_chn{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* IntroScreen::_sprIntro_deu{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* IntroScreen::_sprIntro_esp{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* IntroScreen::_sprIntro_fre{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* IntroScreen::_sprIntro_ind{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* IntroScreen::_sprIntro_ita{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* IntroScreen::_sprIntro_por{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* IntroScreen::_sprIntro_rus{};
    ::Microsoft::Xna::Framework::Graphics::Texture2D* IntroScreen::_sprIntro_swe{};
    bool IntroScreen::PixelGridRequested{};
    float IntroScreen::PixelGridScale{};
    ::Microsoft::Xna::Framework::Vector2 IntroScreen::PixelGridOffset{};
}
namespace ProjectZ {
    ::ProjectZ::Game1* Game1::Instance{};
    ::Microsoft::Xna::Framework::GraphicsDeviceManager* Game1::Graphics{};
    ::Microsoft::Xna::Framework::Graphics::SpriteBatch* Game1::SpriteBatch{};
    ::ProjectZ::InGame::Audio::AudioManager* Game1::AudioManager{};
    ::ProjectZ::Base::UI::UiManager* Game1::UiManager{};
    ::ProjectZ::InGame::Screens::ScreenManager* Game1::ScreenManager{};
    ::ProjectZ::InGame::Pages::PageManager* Game1::UiPageManager{};
    ::ProjectZ::InGame::Things::Language* Game1::LanguageManager{};
    ::ProjectZ::InGame::Things::GameManager* Game1::GameManager{};
    ::GBSPlayer::GbsPlayer* Game1::GbsPlayer{};
    ::System::Random* Game1::RandomNumber{};
    ::ProjectZ::InGame::Map::CameraField* Game1::CameraObjects{};
    ::ProjectZ::IEditorManager* Game1::EditorManager{};
    ::ProjectZ::IPlatformFileSystem* Game1::__p_PlatformFileSystem{};
    ::ProjectZ::IUserDataPaths* Game1::__p_UserDataPaths{};
    ::ProjectZ::ISharedSaveService* Game1::__p_SharedSaveService{};
    ::ProjectZ::IPlatformInput* Game1::__p_PlatformInput{};
    ::ProjectZ::ITextInputService* Game1::__p_TextInputService{};
    ::ProjectZ::IPlatformWindow* Game1::__p_PlatformWindow{};
    ::ProjectZ::IPlatformWindowLifecycle* Game1::__p_PlatformWindowLifecycle{};
    ::ProjectZ::IGraphicsCapabilities* Game1::__p_GraphicsCapabilities{};
    ::ProjectZ::IPlatformPresentation* Game1::__p_PlatformPresentation{};
    ::ProjectZ::IFileDialogService* Game1::__p_FileDialogService{};
    ::ProjectZ::IPhotoPrintService* Game1::__p_PhotoPrintService{};
    int32_t Game1::WindowWidth{};
    int32_t Game1::WindowHeight{};
    int32_t Game1::WindowWidthEnd{};
    int32_t Game1::WindowHeightEnd{};
    int32_t Game1::RenderWidth{};
    int32_t Game1::RenderHeight{};
    bool Game1::FullScreen{};
    bool Game1::FpsSettingChanged{};
    double Game1::FreezeTime{};
    float Game1::TimeMultiplier{};
    float Game1::DeltaTime{};
    double Game1::TotalTime{};
    double Game1::TotalGameTime{};
    double Game1::TotalGameTimeLast{};
    ::ProjectZ::Base::DoubleAverage* Game1::_avgTotalMs{};
    ::ProjectZ::Base::DoubleAverage* Game1::_avgTimeMult{};
    ::Microsoft::Xna::Framework::Graphics::RenderTarget2D* Game1::MainRenderTarget{};
    ::Microsoft::Xna::Framework::Graphics::RenderTarget2D* Game1::_renderTarget1{};
    ::Microsoft::Xna::Framework::Graphics::RenderTarget2D* Game1::_renderTarget2{};
    ::Microsoft::Xna::Framework::Graphics::RenderTarget2D* Game1::_finalRenderTarget{};
    bool Game1::_initRenderTargets{};
    int32_t Game1::MaxGameScale{};
    int32_t Game1::UiScale{};
    bool Game1::ScaleChanged{};
    bool Game1::WasActive{};
    bool Game1::UpdateGame{};
    bool Game1::ForceDialogUpdate{};
    bool Game1::EditorMode{};
    bool Game1::EditorOpen{};
    bool Game1::SaveAndExitGame{};
    bool Game1::AutoLoadSave{};
    int32_t Game1::AutoLoadSlot{};
    bool Game1::_finishedLoading{};
    bool Game1::_isExiting{};
    ::System::String* Game1::DebugText{};
    float Game1::DebugTimeScale{};
    bool Game1::DebugStepper{};
    int32_t Game1::DebugLightMode{};
    int32_t Game1::DebugBoxMode{};
    bool Game1::DebugMode{};
    bool Game1::ShowDebugText{};
    ::Microsoft::Xna::Framework::Input::Keys Game1::DebugEditor{};
    ::Microsoft::Xna::Framework::Input::Keys Game1::DebugToggleText{};
    ::Microsoft::Xna::Framework::Input::Keys Game1::DebugToggleMode{};
    ::Microsoft::Xna::Framework::Input::Keys Game1::DebugBox{};
    ::Microsoft::Xna::Framework::Input::Keys Game1::DebugReloadMap{};
    ::Microsoft::Xna::Framework::Input::Keys Game1::DebugSaveKey{};
    ::Microsoft::Xna::Framework::Input::Keys Game1::DebugLoadKey{};
    ::Microsoft::Xna::Framework::Input::Keys Game1::DebugShadowKey{};
    ::Microsoft::Xna::Framework::Input::Keys Game1::DebugStepStart{};
    ::Microsoft::Xna::Framework::Input::Keys Game1::DebugStepNext{};
    ::Microsoft::Xna::Framework::Input::Keys Game1::DebugTimeScaleUp{};
    ::Microsoft::Xna::Framework::Input::Keys Game1::DebugTimeScaleDown{};
    bool Game1::InProgress{};
    float Game1::PixelGridAlpha{};
}
namespace GBSPlayer {
    ::System::Array<uint8_t>* OpCycle::CycleArray{};
    ::System::Array<uint8_t>* OpCycle::CycleCbArray{};
}
namespace GBSPlayer {
    ::System::Array<uint8_t>* OpLength::LengthTable{};
}
void __init_statics() {
    ::ProjectZ::Base::Box::__cinit();
    ::ProjectZ::Base::InputHandler::__cinit();
    ::ProjectZ::Base::RectangleF::__cinit();
    ::ProjectZ::Base::UI::UiManager::__cinit();
    ::ProjectZ::Base::UI::UiRectangle::__cinit();
    ::ProjectZ::InGame::Overlay::AchievementOverlay::__cinit();
    ::ProjectZ::InGame::Overlay::DungeonOverlay::__cinit();
    ::ProjectZ::InGame::Overlay::InventoryOverlay::__cinit();
    ::ProjectZ::InGame::Overlay::ItemSlotOverlay::__cinit();
    ::ProjectZ::InGame::Things::Values::__cinit();
    ::ProjectZ::InGame::Things::GameManager::__cinit();
    ::ProjectZ::Game1::__cinit();
    ::ProjectZ::InGame::Things::GameSettings::__cinit();
    ::ProjectZ::InGame::Things::ItemDropTable::__cinit();
    ::ProjectZ::InGame::Things::GameMath::__cinit();
    ::ProjectZ::InGame::Controls::ControlHandler::__cinit();
    ::ProjectZ::InGame::Controls::VirtualController::__cinit();
    ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::__cinit();
    ::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::__cinit();
    ::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::__cinit();
    ::ProjectZ::InGame::GameObjects::Base::Components::BlurDrawComponent::__cinit();
    ::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::__cinit();
    ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::__cinit();
    ::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::__cinit();
    ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::__cinit();
    ::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent::__cinit();
    ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::__cinit();
    ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::__cinit();
    ::ProjectZ::InGame::GameObjects::Base::Components::InteractComponent::__cinit();
    ::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent::__cinit();
    ::ProjectZ::InGame::GameObjects::Base::Components::LightDrawComponent::__cinit();
    ::ProjectZ::InGame::GameObjects::Base::Components::MovingSolidComponent::__cinit();
    ::ProjectZ::InGame::GameObjects::Base::Components::ObjectCollisionComponent::__cinit();
    ::ProjectZ::InGame::GameObjects::Base::Components::OcarinaListenerComponent::__cinit();
    ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::__cinit();
    ::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::__cinit();
    ::ProjectZ::InGame::GameObjects::Enemies::EnemyBooBuddy::__cinit();
    ::ProjectZ::InGame::GameObjects::Enemies::EnemyWaterTektite::__cinit();
    ::ProjectZ::InGame::GameObjects::Effects::ObjPowerupSparks::__cinit();
    ::ProjectZ::InGame::GameObjects::Things::ObjLeafClassic::__cinit();
    ::ProjectZ::InGame::GameObjects::Things::ObjMusic::__cinit();
    ::ProjectZ::InGame::GameObjects::Things::ObjOverworldTeleporter::__cinit();
    ::ProjectZ::InGame::GameObjects::EnemyLives::__cinit();
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::__cinit();
    ::ProjectZ::InGame::GameObjects::NPCs::ObjPhotoMouse::__cinit();
    ::ProjectZ::InGame::GameObjects::ObjLink::__cinit();
    ::ProjectZ::InGame::Graphics::DrawHelper::__cinit();
    ::ProjectZ::InGame::Graphics::DrawHelper_VertexPositionPositionColorTexture::__cinit();
    ::ProjectZ::InGame::Graphics::HdTexture::__cinit();
    ::ProjectZ::InGame::Graphics::ItemDrawHelper::__cinit();
    ::ProjectZ::InGame::Graphics::MipChain::__cinit();
    ::ProjectZ::InGame::Graphics::Resources::__cinit();
    ::ProjectZ::InGame::Graphics::SpriteAtlasSerialization::__cinit();
    ::ProjectZ::InGame::Interface::InterfaceElement::__cinit();
    ::ProjectZ::InGame::Interface::InterfaceSlider::__cinit();
    ::ProjectZ::InGame::Interface::PageTooltip::__cinit();
    ::ProjectZ::InGame::Map::MapManager::__cinit();
    ::ProjectZ::InGame::Pages::PageManager::__cinit();
    ::ProjectZ::InGame::Pages::AchievementsPage::__cinit();
    ::ProjectZ::InGame::Pages::ControlMappingPage::__cinit();
    ::ProjectZ::InGame::SaveLoad::AchievementManager::__cinit();
    ::ProjectZ::InGame::SaveLoad::SaveCondition::__cinit();
    ::ProjectZ::InGame::SaveLoad::SaveGameSaveLoad::__cinit();
    ::ProjectZ::InGame::SaveLoad::SaveStateManager::__cinit();
    ::GBSPlayer::OpCycle::__cinit();
    ::GBSPlayer::OpLength::__cinit();
}
void __trace_statics() {
    ::System::gc_mark(::ProjectZ::Base::InputHandler::_gamePadStates);
    ::System::gc_mark(::ProjectZ::Base::InputHandler::_lastGamePadStates);
    ::System::gc_mark(::ProjectZ::Base::InputHandler::_textInputBuffer);
    ::System::gc_mark(::ProjectZ::Base::InputHandler::_digitalButtons);
    ::System::gc_mark(::ProjectZ::InGame::Overlay::AchievementOverlay::_pending);
    ::System::gc_mark(::ProjectZ::InGame::Overlay::ItemSlotOverlay::_itemSlots);
    ::System::gc_mark(::ProjectZ::InGame::Overlay::ItemSlotOverlay::_uiBackgroundBoxes);
    ::System::gc_mark(::ProjectZ::InGame::Things::ModFile::_advancedCache);
    ::System::gc_mark(::ProjectZ::InGame::Things::Values::VersionString);
    ::System::gc_mark(::ProjectZ::InGame::Things::Values::PathDataFolder);
    ::System::gc_mark(::ProjectZ::InGame::Things::Values::_resolvedMods);
    ::System::gc_mark(::ProjectZ::InGame::Things::GameManager::_dungeonItemTypes);
    ::System::gc_mark(::ProjectZ::InGame::Things::GameManager::_dungeonItemLocations);
    ::System::gc_mark(::ProjectZ::InGame::Things::GameManager::_equipmentTypes);
    ::System::gc_mark(::ProjectZ::InGame::Things::GameSettings::Controller);
    ::System::gc_mark(::ProjectZ::InGame::Things::GameSettings::TouchLayout);
    ::System::gc_mark(::ProjectZ::InGame::Things::ItemDropTable::ItemDrops);
    ::System::gc_mark(::ProjectZ::InGame::Things::ItemDropTable::RandomDrops);
    ::System::gc_mark(::ProjectZ::InGame::Things::GameMath::_rand);
    ::System::gc_mark(::ProjectZ::InGame::Controls::ControlHandler::ButtonDictionary);
    ::System::gc_mark(::ProjectZ::InGame::Controls::ControlHandler::ControllerNames);
    ::System::gc_mark(::ProjectZ::InGame::Controls::ControlHandler::ControllerLabels);
    ::System::gc_mark(::ProjectZ::InGame::Controls::ControlHandler::ButtonIndexMap);
    ::System::gc_mark(::ProjectZ::InGame::Controls::VirtualController::_buttons);
    ::System::gc_mark(::ProjectZ::InGame::Controls::VirtualController::_controllerButton);
    ::System::gc_mark(::ProjectZ::InGame::Controls::VirtualController::_leftStick);
    ::System::gc_mark(::ProjectZ::InGame::Controls::VirtualController::_rightStick);
    ::System::gc_mark(::ProjectZ::InGame::Controls::VirtualController::_dPadSprite);
    ::System::gc_mark(::ProjectZ::InGame::Controls::VirtualController::LayoutKeys);
    ::System::gc_mark(::ProjectZ::InGame::Controls::VirtualController::_dragKey);
    ::System::gc_mark(::ProjectZ::InGame::Controls::VirtualController::_lastTapKey);
    ::System::gc_mark(::ProjectZ::InGame::GameObjects::Base::AnimationHelper::DirectionOffset);
    ::System::gc_mark(::ProjectZ::InGame::GameObjects::Enemies::EnemyWaterTektite::Directions);
    ::System::gc_mark(::ProjectZ::InGame::GameObjects::Things::ObjLeafClassic::FrameData);
    ::System::gc_mark(::ProjectZ::InGame::GameObjects::Things::ObjMoveStone::_activePushStone);
    ::System::gc_mark(::ProjectZ::InGame::GameObjects::Things::ObjMusic::SongToDungeon);
    ::System::gc_mark(::ProjectZ::InGame::GameObjects::Things::ObjOverworldTeleporter::TeleporterDictionary);
    ::System::gc_mark(::ProjectZ::InGame::GameObjects::Things::ObjPositionDialog::CurrentMap);
    ::System::gc_mark(::ProjectZ::InGame::GameObjects::EnemyLives::_defaultValues);
    ::System::gc_mark(::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates);
    ::System::gc_mark(::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectSpawner);
    ::System::gc_mark(::ProjectZ::InGame::GameObjects::GameObjectTemplates::GameObjectParameter);
    ::System::gc_mark(::ProjectZ::InGame::GameObjects::NPCs::ObjLinkFishing::HookedFish);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::DrawHelper::IndexDataShadow);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::DrawHelper::LastShadowTexture);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::DrawHelper::ShadowVertexArray);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::DrawHelper_VertexPositionPositionColorTexture::VertexDeclaration);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::HdTexture::_scales);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::ItemDrawHelper::SpriteLetter);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::ItemDrawHelper::SpriteHeart);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::ItemDrawHelper::SpriteRubee);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::ItemDrawHelper::SpriteKey);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::ItemDrawHelper::CloakColors);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::MipChain::MipFileRegex);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::RoundedCornerEffect);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::BlurEffect);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::RoundedCornerBlurEffect);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::BlurEffectV);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::BlurEffectH);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::BBlurEffectV);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::BBlurEffectH);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::BBlurMapping);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::FullShadowEffect);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SaturationEffect);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::WobbleEffect);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::CircleShader);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::LightShader);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::LightFadeShader);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::ThanosShader);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::PixelGrid);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::ColorCorrect);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::DamageSpriteShader0);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::DamageSpriteShader1);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::CloudShader);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::ThanosSpriteShader0);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::ThanosSpriteShader1);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::WindFishShader);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::ColorShader);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::ShockShader0);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::ShockShader1);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SprButtons);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::EditorFont);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::EditorFontMonoSpace);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::EditorFontSmallMonoSpace);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::GameHeaderFont);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::FontCredits);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::FontCreditsHeader);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::smallFont);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::smallFont_redux);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::smallFont_vwf);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::smallFont_vwf_redux);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::smallFont_chn);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::smallFont_chn_redux);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::EditorEyeOpen);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::EditorEyeClosed);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::EditorIconDelete);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SprWhite);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SprTiledBlock);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SprObjectsAnimated);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SprNpCs);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SprNpCsRedux);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SprEnemies);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SprMidBoss);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SprNightmares);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SprShadow);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SprBlurTileset);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SprLink);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SprLinkCloak);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SprGameSequences);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SprGameSequencesFinal);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SprFog);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SprLight);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SprLightRoomH);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SprLightRoomV);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SprMamuLight);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::NoiseTexture);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SprIconOptions);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SprIconErase);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SprIconCopy);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::EditorIconEdit);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::EditorIconSelect);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::sgbBorder);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::TilesetSizes);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SoundEffects);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::TextureList);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SprPhotosEng);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SprPhotosChn);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SprPhotosDeu);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SprPhotosEsp);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SprPhotosFre);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SprPhotosInd);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SprPhotosIta);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SprPhotosPor);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SprPhotosRus);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SprPhotosSwe);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SprPhotosEngRedux);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SprPhotosChnRedux);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SprPhotosDeuRedux);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SprPhotosEspRedux);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SprPhotosFreRedux);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SprPhotosIndRedux);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SprPhotosItaRedux);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SprPhotosPorRedux);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SprPhotosRusRedux);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SprPhotosSweRedux);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SprObjectsEng);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SprObjectsChn);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SprObjectsDeu);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SprObjectsEsp);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SprObjectsFre);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SprObjectsInd);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SprObjectsIta);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SprObjectsPor);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SprObjectsRus);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SprObjectsSwe);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SprMiniMapEng);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SprMiniMapChn);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SprMiniMapDeu);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SprMiniMapEsp);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SprMiniMapFre);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SprMiniMapInd);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SprMiniMapIta);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SprMiniMapPor);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SprMiniMapRus);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SprMiniMapSwe);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SprItemEng);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SprItemChn);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SprItemDeu);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SprItemEsp);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SprItemFre);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SprItemInd);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SprItemIta);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SprItemPor);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SprItemRus);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SprItemSwe);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SprItemEngRedux);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SprItemChnRedux);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SprItemDeuRedux);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SprItemEspRedux);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SprItemFreRedux);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SprItemIndRedux);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SprItemItaRedux);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SprItemPorRedux);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SprItemRusRedux);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SprItemSweRedux);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::_atlasPathCache);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SpriteAtlas);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SpriteAtlasChn);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SpriteAtlasDeu);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SpriteAtlasEsp);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SpriteAtlasFre);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SpriteAtlasInd);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SpriteAtlasIta);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SpriteAtlasPor);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SpriteAtlasRus);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SpriteAtlasSwe);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SpriteAtlasRedux);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SpriteAtlasChnRedux);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SpriteAtlasDeuRedux);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SpriteAtlasEspRedux);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SpriteAtlasFreRedux);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SpriteAtlasIndRedux);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SpriteAtlasItaRedux);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SpriteAtlasPorRedux);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SpriteAtlasRusRedux);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::SpriteAtlasSweRedux);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::Atlases);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::_languageSet);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::Resources::_textureFallbackNameCache);
    ::System::gc_mark(::ProjectZ::InGame::Graphics::SpriteAtlasSerialization::_atlasCache);
    ::System::gc_mark(::ProjectZ::InGame::Interface::InterfaceElement::UiRasterizer);
    ::System::gc_mark(::ProjectZ::InGame::Interface::InterfaceElement::UiScissorRasterizer);
    ::System::gc_mark(::ProjectZ::InGame::Interface::InterfaceElement::ActiveRasterizer);
    ::System::gc_mark(::ProjectZ::InGame::Map::MapManager::Camera);
    ::System::gc_mark(::ProjectZ::InGame::Map::MapManager::ObjLink);
    ::System::gc_mark(::ProjectZ::InGame::Map::MapManager::LightBlendState);
    ::System::gc_mark(::ProjectZ::InGame::Map::ObjectManager::CurrentEffect);
    ::System::gc_mark(::ProjectZ::InGame::Pages::PageManager::_nonResumablePages);
    ::System::gc_mark(::ProjectZ::InGame::Pages::AchievementsPage::_scrollButtons);
    ::System::gc_mark(::ProjectZ::InGame::Pages::ControlMappingPage::_buttonLabels);
    ::System::gc_mark(::ProjectZ::InGame::SaveLoad::AchievementManager::_earned);
    ::System::gc_mark(::ProjectZ::InGame::SaveLoad::SaveCondition::BracketDictionary);
    ::System::gc_mark(::ProjectZ::InGame::SaveLoad::SaveGameSaveLoad::playerSaveState);
    ::System::gc_mark(::ProjectZ::InGame::SaveLoad::SaveGameSaveLoad::SaveFileName);
    ::System::gc_mark(::ProjectZ::InGame::SaveLoad::SaveGameSaveLoad::SaveFileNameGame);
    ::System::gc_mark(::ProjectZ::InGame::SaveLoad::SaveStateManager::SaveStates);
    ::System::gc_mark(::ProjectZ::InGame::Screens::IntroScreen::_sprIntro_eng);
    ::System::gc_mark(::ProjectZ::InGame::Screens::IntroScreen::_sprIntro_chn);
    ::System::gc_mark(::ProjectZ::InGame::Screens::IntroScreen::_sprIntro_deu);
    ::System::gc_mark(::ProjectZ::InGame::Screens::IntroScreen::_sprIntro_esp);
    ::System::gc_mark(::ProjectZ::InGame::Screens::IntroScreen::_sprIntro_fre);
    ::System::gc_mark(::ProjectZ::InGame::Screens::IntroScreen::_sprIntro_ind);
    ::System::gc_mark(::ProjectZ::InGame::Screens::IntroScreen::_sprIntro_ita);
    ::System::gc_mark(::ProjectZ::InGame::Screens::IntroScreen::_sprIntro_por);
    ::System::gc_mark(::ProjectZ::InGame::Screens::IntroScreen::_sprIntro_rus);
    ::System::gc_mark(::ProjectZ::InGame::Screens::IntroScreen::_sprIntro_swe);
    ::System::gc_mark(::ProjectZ::Game1::Instance);
    ::System::gc_mark(::ProjectZ::Game1::Graphics);
    ::System::gc_mark(::ProjectZ::Game1::SpriteBatch);
    ::System::gc_mark(::ProjectZ::Game1::AudioManager);
    ::System::gc_mark(::ProjectZ::Game1::UiManager);
    ::System::gc_mark(::ProjectZ::Game1::ScreenManager);
    ::System::gc_mark(::ProjectZ::Game1::UiPageManager);
    ::System::gc_mark(::ProjectZ::Game1::LanguageManager);
    ::System::gc_mark(::ProjectZ::Game1::GameManager);
    ::System::gc_mark(::ProjectZ::Game1::GbsPlayer);
    ::System::gc_mark(::ProjectZ::Game1::RandomNumber);
    ::System::gc_mark(::ProjectZ::Game1::CameraObjects);
    ::System::gc_mark(::ProjectZ::Game1::EditorManager);
    ::System::gc_mark(::ProjectZ::Game1::__p_PlatformFileSystem);
    ::System::gc_mark(::ProjectZ::Game1::__p_UserDataPaths);
    ::System::gc_mark(::ProjectZ::Game1::__p_SharedSaveService);
    ::System::gc_mark(::ProjectZ::Game1::__p_PlatformInput);
    ::System::gc_mark(::ProjectZ::Game1::__p_TextInputService);
    ::System::gc_mark(::ProjectZ::Game1::__p_PlatformWindow);
    ::System::gc_mark(::ProjectZ::Game1::__p_PlatformWindowLifecycle);
    ::System::gc_mark(::ProjectZ::Game1::__p_GraphicsCapabilities);
    ::System::gc_mark(::ProjectZ::Game1::__p_PlatformPresentation);
    ::System::gc_mark(::ProjectZ::Game1::__p_FileDialogService);
    ::System::gc_mark(::ProjectZ::Game1::__p_PhotoPrintService);
    ::System::gc_mark(::ProjectZ::Game1::_avgTotalMs);
    ::System::gc_mark(::ProjectZ::Game1::_avgTimeMult);
    ::System::gc_mark(::ProjectZ::Game1::MainRenderTarget);
    ::System::gc_mark(::ProjectZ::Game1::_renderTarget1);
    ::System::gc_mark(::ProjectZ::Game1::_renderTarget2);
    ::System::gc_mark(::ProjectZ::Game1::_finalRenderTarget);
    ::System::gc_mark(::ProjectZ::Game1::DebugText);
    ::System::gc_mark(::GBSPlayer::OpCycle::CycleArray);
    ::System::gc_mark(::GBSPlayer::OpCycle::CycleCbArray);
    ::System::gc_mark(::GBSPlayer::OpLength::LengthTable);
}

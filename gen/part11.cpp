// Generated. Do not edit.
#include "types_impl.h"
void __releaseDiscardedPools(::ProjectZ::InGame::Map::ObjectManager* om);   // gen/part14.cpp
void __streamUpdate(::ProjectZ::InGame::Map::ObjectManager* om);            // [perf-stream] gen/part14.cpp
void __streamTrimItems(::ProjectZ::InGame::Map::ObjectManager* om);
namespace dual { void loadingTick(float progress); void loadingDone(); }   // runtime/load_indicator.cpp
// ---- UiElement.cs
auto ::ProjectZ::Base::UI::UiElement::__ctor(::System::String* elementId, ::System::String* screen) -> ::ProjectZ::Base::UI::UiElement* {
    this->BackgroundColor = ::ProjectZ::InGame::Things::Values::ColorUiEditor;
    this->FontColor = ::Microsoft::Xna::Framework::Color(255, 255, 255);
    this->IsVisible = true;
    (this->ElementId = elementId);
    (this->Screens = screen->ToUpper()->Split((char16_t)58, static_cast<::System::StringSplitOptions>(0)));
    (this->Font = ::ProjectZ::InGame::Graphics::Resources::EditorFont);
    return this;
}

auto ::ProjectZ::Base::UI::UiElement::Update() -> void {
    (this->Selected = ::ProjectZ::Base::InputHandler::MouseIntersect(this->Rectangle));
    { auto __t1 = this->UpdateFunction; if (__t1 != nullptr) { __t1->Invoke(this); } };
}

auto ::ProjectZ::Base::UI::UiElement::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
}

auto ::ProjectZ::Base::UI::UiElement::DrawBlur(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
}

// ---- AudioManager.cs
auto ::ProjectZ::InGame::Audio::AudioManager::IsVillageMusic(int32_t musicTrack) -> bool {
    return ((musicTrack == 3) || (musicTrack == 10));
}

auto ::ProjectZ::InGame::Audio::AudioManager::IsPowerupMusic(int32_t musicTrack) -> bool {
    return ((musicTrack == 38) || (musicTrack == 72));
}

auto ::ProjectZ::InGame::Audio::AudioManager::HandleInactiveWindow(bool IsActive) -> void {
    if ((IsActive != this->_lastStateSet))
    {
        if (((!IsActive) && ::ProjectZ::InGame::Things::GameSettings::MuteInactive))
        {
            ::ProjectZ::Game1::GbsPlayer->SetVolume(0.0f);
            this->_musicPlayer->SetVolume(0.0f);
            (this->_muteInactive = true);
        }
        else
        {
            float vol = (static_cast<float>(::ProjectZ::InGame::Things::GameSettings::get_MusicVolume()) / 100.0f);
            ::ProjectZ::Game1::GbsPlayer->SetVolume(vol);
            this->_musicPlayer->SetVolume(vol);
            (this->_muteInactive = false);
        }
        (this->_curEffectVolume = (this->_muteInactive ? 0 : ::ProjectZ::InGame::Things::GameSettings::get_EffectVolume()));
        for (::System::Collections::Generic::KeyValuePair<::System::String*, ::ProjectZ::InGame::Audio::AudioManager_PlayingSoundEffect*> soundEffect : ::System::iter(*(this->CurrentSoundEffects)))
        {
            (soundEffect).get_Value()->Instance->set_Volume(((((soundEffect).get_Value()->Volume * static_cast<float>(this->_curEffectVolume)) / 100.0f) * 0.85f));
        }
    }
    (this->_lastStateSet = IsActive);
}

auto ::ProjectZ::InGame::Audio::AudioManager::InitGuardianAcorn() -> void {
    if (this->get_GM()->PieceOfPowerIsActive)
    {
        ::ProjectZ::InGame::SaveLoad::AchievementManager::Earn(7, true);
        this->StopPieceOfPower();
    }
    (this->get_GM()->GuardianAcornIsActive = true);
    (this->get_GM()->GuardianAcornDamageCount = 0);
    if ((!::ProjectZ::InGame::Things::GameSettings::MutePowerups))
    {
        this->StartPowerupMusic(0);
    }
    else
    {
        this->PlaySoundEffect_s_b_f_f_b_f(__S(529), true, 1.0f, 0.0f, false, 0.0f);
    }
}

auto ::ProjectZ::InGame::Audio::AudioManager::StopGuardianAcorn() -> void {
    this->StopPowerupMusic();
    (this->get_GM()->GuardianAcornIsActive = false);
}

auto ::ProjectZ::InGame::Audio::AudioManager::InitPieceOfPower() -> void {
    if (this->get_GM()->GuardianAcornIsActive)
    {
        ::ProjectZ::InGame::SaveLoad::AchievementManager::Earn(7, true);
        this->StopGuardianAcorn();
    }
    (this->get_GM()->PieceOfPowerIsActive = true);
    (this->get_GM()->PieceOfPowerDamageCount = 0);
    if ((!::ProjectZ::InGame::Things::GameSettings::MutePowerups))
    {
        this->StartPowerupMusic(0);
    }
    else
    {
        this->PlaySoundEffect_s_b_f_f_b_f(__S(529), true, 1.0f, 0.0f, false, 0.0f);
    }
}

auto ::ProjectZ::InGame::Audio::AudioManager::StopPieceOfPower() -> void {
    this->StopPowerupMusic();
    (this->get_GM()->PieceOfPowerIsActive = false);
}

auto ::ProjectZ::InGame::Audio::AudioManager::StartPowerupMusic(int32_t Variation) -> void {
    int32_t trackId = ((Variation == 0) ? 38 : 72);
    this->SetMusic(trackId, 1, true);
    if ((Variation == 0))
    {
        (::ProjectZ::Game1::GbsPlayer->CurrentTrack = ((uint8_t)72));
        (this->_musicArray->at(1) = 72);
    }
}

auto ::ProjectZ::InGame::Audio::AudioManager::StopPowerupMusic() -> void {
    if ((this->IsPowerupMusic(this->_musicArray->at(0)) && this->IsVillageMusic(this->_musicArray->at(1))))
    {
        (this->_musicArray->at(0) = this->_musicArray->at(1));
        (this->_musicArray->at(1) = -1);
        return;
    }
    this->SetMusic(-1, 1, true);
}

auto ::ProjectZ::InGame::Audio::AudioManager::UpdateMusic() -> void {
    {
        int32_t i = 0;
        for (; (i < 3); (i++))
        {
            if ((this->_musicCounter->at(i) == 0.0f))
            {
                continue;
            }
            (this->_musicCounter->at(i) -= ::ProjectZ::Game1::DeltaTime);
            if ((this->_musicCounter->at(i) <= 0.0f))
            {
                (this->_musicArray->at(i) = -1);
                (this->_musicCounter->at(i) = 0.0f);
                this->PlayMusic(true);
            }
        }
    }
    if (this->_fadeOut)
    {
        (this->_fadeOutTimeTick += ::ProjectZ::Game1::DeltaTime);
        float playerVolume = (static_cast<float>(::ProjectZ::InGame::Things::GameSettings::get_MusicVolume()) / 100.0f);
        float transitionState = (this->_fadeOutTimeTick / this->_fadeOutDuration);
        float newVolume = (playerVolume - ::Microsoft::Xna::Framework::MathHelper::Clamp(transitionState, 0.0f, playerVolume));
        bool overworldNoFade = ((((::ProjectZ::InGame::Map::MapManager::ObjLink->get_HasPowerup() && (this->_fadeOutNextSong != 13)) && (this->_musicArray->at(2) != 13)) && (!this->IsVillageMusic(this->_fadeOutNextSong))) && (!this->IsVillageMusic(this->_musicArray->at(1))));
        ::System::Array<bool>* conditions = ::System::Array<bool>::New(4);
        (conditions->at(0) = (newVolume <= 0.0f));
        (conditions->at(1) = this->get_Link()->IsTransitioning);
        (conditions->at(2) = (this->_musicArray->at(2) == 33));
        (conditions->at(3) = overworldNoFade);
        {
            int32_t i = 0;
            for (; (i < conditions->get_Length()); (i++))
            {
                if (conditions->at(i))
                {
                    if ((this->_backgroundSong > -1))
                    {
                        this->SetMusic(this->_backgroundSong, this->_backgroundPriority, false);
                        (this->_backgroundSong = -1);
                        (this->_backgroundPriority = -1);
                    }
                    ::ProjectZ::Game1::AudioManager->SetMusicVolume(playerVolume);
                    ::ProjectZ::Game1::AudioManager->SetMusic(this->_fadeOutNextSong, this->_fadeOutPriority, true);
                    (this->_fadeOut = false);
                    (this->_fadeOutPriority = -1);
                    (this->_fadeOutDuration = 0.0f);
                    (this->_fadeOutTimeTick = 0.0f);
                    return;
                }
            }
        }
        ::ProjectZ::Game1::AudioManager->SetMusicVolume(newVolume);
    }
}

auto ::ProjectZ::InGame::Audio::AudioManager::CheckSetMusicConditions(int32_t trackID, int32_t priority) -> bool {
    if ((((trackID == 4) && (this->_musicArray->at(priority) == 48)) && !::System::String::op_Equality(this->get_GM()->SaveManager->GetString_s(__S(442)), __S(464))))
    {
        return false;
    }
    if (((priority != 2) && (this->_musicArray->at(2) == 62)))
    {
        return false;
    }
    if ((((this->IsVillageMusic(trackID) && this->IsPowerupMusic(this->_musicArray->at(1))) && (priority == 0)) && (!this->get_Link()->IsTransitioning)))
    {
        (this->_musicArray->at(0) = 72);
        (this->_musicArray->at(1) = trackID);
    }
    else
    {
        if (((((!this->IsVillageMusic(trackID)) && this->IsPowerupMusic(this->_musicArray->at(0))) && (priority == 0)) && (!this->get_Link()->IsTransitioning)))
        {
            (this->_musicArray->at(0) = trackID);
            (this->_musicArray->at(1) = 72);
        }
        else
        {
            (this->_musicArray->at(priority) = trackID);
        }
    }
    return true;
}

auto ::ProjectZ::InGame::Audio::AudioManager::SetMusic(int32_t trackID, int32_t priority, bool startPlaying) -> void {
    if (this->CheckSetMusicConditions(trackID, priority))
    {
        this->PlayMusic(startPlaying);
    }
}

auto ::ProjectZ::InGame::Audio::AudioManager::SetMusicFadeTransition(int32_t trackID, int32_t priority, float fadeTime) -> void {
    if ((priority >= this->_fadeOutPriority))
    {
        if (((priority > this->_fadeOutPriority) && (this->_fadeOutPriority > -1)))
        {
            this->SetMusic(this->_fadeOutNextSong, this->_fadeOutPriority, false);
        }
        (this->_fadeOut = true);
        (this->_fadeOutNextSong = trackID);
        (this->_fadeOutPriority = priority);
        (this->_fadeOutDuration = fadeTime);
        (this->_fadeOutTimeTick = 0.0f);
    }
    else
    {
        (this->_backgroundSong = trackID);
        (this->_backgroundPriority = priority);
    }
}

auto ::ProjectZ::InGame::Audio::AudioManager::GetMusicTracks() -> ::System::Array<int32_t>* {
    return this->_musicArray;
}

auto ::ProjectZ::InGame::Audio::AudioManager::IsMusicPlayerActive() -> bool {
    return this->_musicPlayer->get_IsPlaying();
}

auto ::ProjectZ::InGame::Audio::AudioManager::SetMusicPlayerStopTime(float seconds) -> void {
    this->_musicPlayer->SetStopTime(seconds);
}

auto ::ProjectZ::InGame::Audio::AudioManager::IsMusicPlayerStopped() -> bool {
    return this->_musicPlayer->get_WasStopped();
}

auto ::ProjectZ::InGame::Audio::AudioManager::GetModMusicPath(int32_t trackId) -> ::System::String* {
    ::System::String* path = ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::get_PathMusicMods(), ::System::String::Concat({::System::ToStr(trackId), __S(613)}));
    return (::ProjectZ::InGame::Things::GameFS::Exists(path) ? path : static_cast<::System::String*>(nullptr));
}

auto ::ProjectZ::InGame::Audio::AudioManager::PlayMusic(bool startPlaying) -> void {
    if (((startPlaying && (static_cast<::System::Object*>(this->get_Link()) != static_cast<::System::Object*>(nullptr))) && this->get_Link()->IsTransitioning))
    {
        (startPlaying = false);
    }
    {
        int32_t i = 2;
        for (; (i >= 0); (i--))
        {
            if ((this->_musicArray->at(i) >= 0))
            {
                uint8_t songNumber = static_cast<uint8_t>(this->_musicArray->at(i));
                ::System::String* songPath = this->GetModMusicPath(static_cast<int32_t>(songNumber));
                if ((!::System::String::IsNullOrEmpty(songPath)))
                {
                    ::ProjectZ::Game1::GbsPlayer->Stop();
                    if (startPlaying)
                    {
                        this->_musicPlayer->SetVolume((this->_muteInactive ? 0.0f : (static_cast<float>(::ProjectZ::InGame::Things::GameSettings::get_MusicVolume()) / 100.0f)));
                        this->_musicPlayer->Play(songPath, static_cast<int32_t>(songNumber));
                    }
                    else
                    {
                        if ((this->_musicPlayer->get_CurrentTrack() != static_cast<int32_t>(songNumber)))
                        {
                            this->_musicPlayer->Stop();
                        }
                    }
                    return;
                }
                this->_musicPlayer->Stop();
                if ((static_cast<int32_t>(::ProjectZ::Game1::GbsPlayer->CurrentTrack) != static_cast<int32_t>(songNumber)))
                {
                    ::ProjectZ::Game1::GbsPlayer->StartTrack(songNumber);
                }
                if (startPlaying)
                {
                    ::ProjectZ::Game1::GbsPlayer->Play();
                }
                return;
            }
        }
    }
    this->_musicPlayer->Stop();
    ::ProjectZ::Game1::GbsPlayer->Stop();
}

auto ::ProjectZ::InGame::Audio::AudioManager::StopMusic_b(bool reset) -> void {
    if (reset)
    {
        this->ResetMusic();
    }
    this->_musicPlayer->Stop();
    ::ProjectZ::Game1::GbsPlayer->Stop();
}

auto ::ProjectZ::InGame::Audio::AudioManager::StopMusic_i_i(int32_t time_, int32_t priority) -> void {
    (this->_musicCounter->at(priority) = static_cast<float>(time_));
}

auto ::ProjectZ::InGame::Audio::AudioManager::StopAllMusic(int32_t time_) -> void {
    {
        int32_t i = 0;
        for (; (i < 3); (i++))
        {
            this->StopMusic_i_i(time_, i);
        }
    }
}

auto ::ProjectZ::InGame::Audio::AudioManager::SetMusicStopTime(float stopTime) -> void {
    ::ProjectZ::Game1::GbsPlayer->SoundGenerator->SetStopTime(stopTime);
    this->SetMusicPlayerStopTime(stopTime);
}

auto ::ProjectZ::InGame::Audio::AudioManager::GetMusicStopTimeExpired() -> bool {
    if (this->IsMusicPlayerActive())
    {
        return this->_musicPlayer->get_WasStopped();
    }
    return (::ProjectZ::Game1::GbsPlayer->SoundGenerator->WasStopped && ::ProjectZ::Game1::GbsPlayer->SoundGenerator->FinishedPlaying());
}

auto ::ProjectZ::InGame::Audio::AudioManager::PauseMusic() -> void {
    if (this->MusicLocked)
    {
        return;
    }
    (this->_mp3WasPlaying = this->_musicPlayer->get_IsPlaying());
    if (this->_mp3WasPlaying)
    {
        this->_musicPlayer->Pause();
    }
    else
    {
        ::ProjectZ::Game1::GbsPlayer->Pause();
    }
}

auto ::ProjectZ::InGame::Audio::AudioManager::ResumeMusic() -> void {
    if (this->MusicLocked)
    {
        return;
    }
    if (this->_mp3WasPlaying)
    {
        this->_musicPlayer->Resume();
    }
    else
    {
        ::ProjectZ::Game1::GbsPlayer->Resume();
    }
}

auto ::ProjectZ::InGame::Audio::AudioManager::ResetMusic() -> void {
    {
        int32_t i = 0;
        for (; (i < 3); (i++))
        {
            (this->_musicArray->at(i) = -1);
            (this->_musicCounter->at(i) = 0.0f);
        }
    }
}

auto ::ProjectZ::InGame::Audio::AudioManager::GetMusicVolumeMultiplier() -> float {
    return this->_musicVolumeMultiplier;
}

auto ::ProjectZ::InGame::Audio::AudioManager::SetMusicVolume(float volume) -> void {
    ::ProjectZ::Game1::GbsPlayer->SetVolume(volume);
    this->_musicPlayer->SetVolume(volume);
}

auto ::ProjectZ::InGame::Audio::AudioManager::ApplyMusicVolumeMultiplier() -> void {
    float combined = (this->_musicVolumeMultiplier * this->_duckMultiplier);
    ::ProjectZ::Game1::GbsPlayer->SetVolumeMultiplier(combined);
    this->_musicPlayer->SetVolumeMultiplier(combined);
}

auto ::ProjectZ::InGame::Audio::AudioManager::SetMusicVolumeMultiplier(float mult) -> void {
    (this->_musicVolumeMultiplier = mult);
    this->ApplyMusicVolumeMultiplier();
}

auto ::ProjectZ::InGame::Audio::AudioManager::SetMusicPlaybackSpeed(float speed) -> void {
    ::ProjectZ::Game1::GbsPlayer->SetPlaybackSpeed(speed);
    this->_musicPlayer->SetPlaybackSpeed(speed);
}

auto ::ProjectZ::InGame::Audio::AudioManager::GetCurrentMusic() -> int32_t {
    {
        int32_t i = (this->_musicArray->get_Length() - 1);
        for (; (i >= 0); (i--))
        {
            if ((this->_musicArray->at(i) >= 0))
            {
                return this->_musicArray->at(i);
            }
        }
    }
    return -1;
}

auto ::ProjectZ::InGame::Audio::AudioManager::UpdateSoundEffects() -> void {
    bool lowerVolume = false;
    (this->_curEffectVolume = (this->_muteInactive ? 0 : ::ProjectZ::InGame::Things::GameSettings::get_EffectVolume()));
    if (this->CurrentSoundEffects->get_Count() > 0)
    {
        for (::System::Collections::Generic::KeyValuePair<::System::String*, ::ProjectZ::InGame::Audio::AudioManager_PlayingSoundEffect*> soundEffect : ::System::iter(*(::System::Linq::Enumerable::ToList<::System::Collections::Generic::KeyValuePair<::System::String*, ::ProjectZ::InGame::Audio::AudioManager_PlayingSoundEffect*>>(static_cast<::System::Collections::Generic::IEnumerable<::System::Collections::Generic::KeyValuePair<::System::String*, ::ProjectZ::InGame::Audio::AudioManager_PlayingSoundEffect*>>*>(this->CurrentSoundEffects)))))
        {
            if (this->CurrentSoundEffects->get_Item((soundEffect).get_Key())->LowerMusicVolume)
            {
                (lowerVolume = true);
            }
            (soundEffect).get_Value()->Instance->set_Volume((((this->CurrentSoundEffects->get_Item((soundEffect).get_Key())->Volume * static_cast<float>(this->_curEffectVolume)) / 100.0f) * 0.85f));
            (soundEffect).get_Value()->Instance->set_IsLooped(false);
            if ((((soundEffect).get_Value()->EndTime != 0.0) && ((soundEffect).get_Value()->EndTime < ::ProjectZ::Game1::TotalGameTime)))
            {
                (soundEffect).get_Value()->Instance->Stop();
            }
            if (((soundEffect).get_Value()->Instance->get_State() == static_cast<::Microsoft::Xna::Framework::Audio::SoundState>(2)))
            {
                this->CurrentSoundEffects->Remove((soundEffect).get_Key());
            }
        }
    }
    if (lowerVolume)
    {
        (this->_duckMultiplier = 0.35f);
        this->ApplyMusicVolumeMultiplier();
    }
    else
    {
        if (((static_cast<::System::Object*>(this->get_Link()) == static_cast<::System::Object*>(nullptr)) || (!this->get_Link()->IsTransitioning)))
        {
            (this->_duckMultiplier = 1.0f);
            this->ApplyMusicVolumeMultiplier();
        }
    }
}

auto ::ProjectZ::InGame::Audio::AudioManager::PauseSoundEffects() -> void {
    for (::System::Collections::Generic::KeyValuePair<::System::String*, ::ProjectZ::InGame::Audio::AudioManager_PlayingSoundEffect*> soundEffect : ::System::iter(*(this->CurrentSoundEffects)))
    {
        if (((soundEffect).get_Value()->Instance->get_State() == static_cast<::Microsoft::Xna::Framework::Audio::SoundState>(0)))
        {
            (soundEffect).get_Value()->Instance->Pause();
        }
    }
}

auto ::ProjectZ::InGame::Audio::AudioManager::ContinueSoundEffects() -> void {
    for (::System::Collections::Generic::KeyValuePair<::System::String*, ::ProjectZ::InGame::Audio::AudioManager_PlayingSoundEffect*> soundEffect : ::System::iter(*(this->CurrentSoundEffects)))
    {
        if (((soundEffect).get_Value()->Instance->get_State() == static_cast<::Microsoft::Xna::Framework::Audio::SoundState>(1)))
        {
            (soundEffect).get_Value()->Instance->Resume();
        }
    }
}

auto ::ProjectZ::InGame::Audio::AudioManager::PlaySoundEffect_s_b_Vector2_f(::System::String* name, bool restart, ::Microsoft::Xna::Framework::Vector2 position, float range) -> void {
    ::Microsoft::Xna::Framework::Vector2 playerDistance = (this->get_Link()->EntityPosition->get_Position() - position);
    float volume = (1.0f - ((playerDistance).Length() / range));
    if ((volume > 0.0f))
    {
        this->PlaySoundEffect_s_b_f_f_b_f(name, restart, volume, 0.0f, false, 0.0f);
    }
}

auto ::ProjectZ::InGame::Audio::AudioManager::PlaySoundEffect_s_b_f_f_b_f(::System::String* name, bool restart, float volume, float pitch, bool lowerMusicVolume, float playtime) -> void {
    ::ProjectZ::InGame::Audio::AudioManager_PlayingSoundEffect* entry{};
    this->CurrentSoundEffects->TryGetValue(name, entry);
    if (((restart && (static_cast<::System::Object*>(entry) != static_cast<::System::Object*>(nullptr))) && (static_cast<::System::Object*>(entry->Instance) != static_cast<::System::Object*>(nullptr))))
    {
        entry->Instance->Stop();
        this->CurrentSoundEffects->Remove(name);
    }
    if ((((!restart) && (static_cast<::System::Object*>(entry) != static_cast<::System::Object*>(nullptr))) && (static_cast<::System::Object*>(entry->Instance) != static_cast<::System::Object*>(nullptr))))
    {
        (entry->Volume = volume);
        if ((playtime != 0.0f))
        {
            (entry->EndTime = (::ProjectZ::Game1::TotalGameTime + static_cast<double>(playtime)));
        }
        entry->Instance->set_Volume((((volume * static_cast<float>(this->_curEffectVolume)) / 100.0f) * 0.85f));
        entry->Instance->set_Pitch(pitch);
        return;
    }
    (entry = ([&]() -> ::ProjectZ::InGame::Audio::AudioManager_PlayingSoundEffect* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::Audio::AudioManager_PlayingSoundEffect>())->__ctor(); (__t1->Volume = volume); (__t1->LowerMusicVolume = lowerMusicVolume); return __t1; }()));
    (entry->Instance = ::ProjectZ::InGame::Graphics::Resources::SoundEffects->get_Item(name)->CreateInstance());
    entry->Instance->set_Volume((((volume * static_cast<float>(this->_curEffectVolume)) / 100.0f) * 0.85f));
    entry->Instance->set_Pitch(pitch);
    if ((playtime != 0.0f))
    {
        entry->Instance->set_IsLooped(true);
        (entry->EndTime = (::ProjectZ::Game1::TotalGameTime + static_cast<double>(playtime)));
    }
    entry->Instance->Play();
    this->CurrentSoundEffects->Add(name, entry);
}

auto ::ProjectZ::InGame::Audio::AudioManager::StopSoundEffect(::System::String* name) -> void {
    ::ProjectZ::InGame::Audio::AudioManager_PlayingSoundEffect* entry{};
    if (this->CurrentSoundEffects->TryGetValue(name, entry))
    {
        entry->Instance->Stop();
    }
}

auto ::ProjectZ::InGame::Audio::AudioManager::IsPlaying(::System::String* name) -> bool {
    ::ProjectZ::InGame::Audio::AudioManager_PlayingSoundEffect* entry{};
    if (this->CurrentSoundEffects->TryGetValue(name, entry))
    {
        return (entry->Instance->get_State() == static_cast<::Microsoft::Xna::Framework::Audio::SoundState>(0));
    }
    return false;
}

auto ::ProjectZ::InGame::Audio::AudioManager::get_GM() -> ::ProjectZ::InGame::Things::GameManager* {
    return ::ProjectZ::Game1::GameManager;
}

auto ::ProjectZ::InGame::Audio::AudioManager::get_Link() -> ::ProjectZ::InGame::GameObjects::ObjLink* {
    return ::ProjectZ::InGame::Map::MapManager::ObjLink;
}

// ---- BossFinalBossParticle.cs
auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBossParticle::__ctor(::ProjectZ::InGame::Map::Map* map, ::Microsoft::Xna::Framework::Vector2 position, ::Microsoft::Xna::Framework::Vector2 velocity) -> ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBossParticle* {
    this->_transparency = 1.0f;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f((position).X, (position).Y, 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -8, 16, 16));
    ::ProjectZ::InGame::GameObjects::Base::Animator* animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(864), false);
    animator->Play_s(__S(96));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -5, -5, 10, 10, 8); (__t1->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_f_f((position).X, (position).Y))); (__t1->FieldLocked = false); (__t1->Velocity = ::Microsoft::Xna::Framework::Vector3(velocity, 0.0f)); (__t1->Drag = 0.94f); (__t1->CollisionTypes = ::ProjectZ::InGame::Things::Values_CollisionTypes::None); return __t1; }()));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t2 = this; return ::System::Delegate<void()>::Method((intptr_t)232, __t2, [__t2]() -> void { __t2->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent>())->__ctor(this->_sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBossParticle::Update() -> void {
    if (((this->_body->Velocity).Length() < 0.125f))
    {
        (this->_transparency -= (::ProjectZ::Game1::TimeMultiplier * 0.165f));
        (this->_sprite->Color = (::Microsoft::Xna::Framework::Color::get_White() * this->_transparency));
        if ((this->_transparency <= 0.0f))
        {
            this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
        }
    }
}

// ---- BossHotHead.cs
auto ::ProjectZ::InGame::GameObjects::Bosses::BossHotHead::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Bosses::BossHotHead* {
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::HotHead;
    this->_facePosition = ::System::Array<::Microsoft::Xna::Framework::Vector2>::New(2);
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(936));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossHotHead::__ctor_Map_i_i_s(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* saveKey) -> ::ProjectZ::InGame::GameObjects::Bosses::BossHotHead* {
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::HotHead;
    this->_facePosition = ::System::Array<::Microsoft::Xna::Framework::Vector2>::New(2);
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-16, -32, 32, 32));
    (this->_spawnPosition = this->EntityPosition->get_Position());
    (this->_saveKey = saveKey);
    if (((!::System::String::IsNullOrEmpty(saveKey)) && ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(saveKey), __S(73))))
    {
        this->SpawnHeart();
        (this->IsDead = true);
        return this;
    }
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(937), false));
    this->_animator->Play_s(__S(938));
    (this->_animatorFaceTrail = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(937), false));
    this->_animatorFaceTrail->Play_s(__S(939));
    (this->_sprite = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition); (__t1->IsVisible = false); return __t1; }()));
    (this->_animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2::get_Zero()));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -9, -12, 18, 12, 8); (__t2->Gravity = -0.075f); (__t2->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_i_i(posX, posY))); (__t2->MoveCollision = ([&]() { auto __t3 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)303, __t3, [__t3](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t3->OnMoveCollision(__a0); }); }())); return __t2; }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateIdle = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)304, __t4, [__t4]() -> void { __t4->UpdateIdle(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateEndIdle = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateEndIdle->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(1000, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)305, __t5, [__t5]() -> void { __t5->EndIdle(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateJumping = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t7 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)306, __t6, [__t6]() -> void { __t6->UpdateJumping(); }); }())); (__t7->Init = ([&]() { auto __t8 = this; return ::System::Delegate<void()>::Method((intptr_t)307, __t8, [__t8]() -> void { __t8->InitJump(); }); }())); return __t7; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateHidden = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t9 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t9->Init = ([&]() { auto __t10 = this; return ::System::Delegate<void()>::Method((intptr_t)308, __t10, [__t10]() -> void { __t10->InitHidden(); }); }())); return __t9; }());
    stateHidden->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(500, static_cast<::System::Delegate<void(double)>*>(nullptr), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(940), false);
            return;
        }), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateDamaged = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t11 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t11->Init = ([&]() { auto __t12 = this; return ::System::Delegate<void()>::Method((intptr_t)309, __t12, [__t12]() -> void { __t12->InitDamaged(); }); }())); return __t11; }());
    stateDamaged->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(1000, ([&]() { auto __t13 = this; return ::System::Delegate<void(double)>::Method((intptr_t)310, __t13, [__t13](double __a0) -> void { __t13->TickDamaged(__a0); }); }()), ([&]() { auto __t14 = this; return ::System::Delegate<void()>::Method((intptr_t)311, __t14, [__t14]() -> void { __t14->DamageEnd(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateMoving = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t16 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t15 = this; return ::System::Delegate<void()>::Method((intptr_t)312, __t15, [__t15]() -> void { __t15->UpdateMoving(); }); }())); (__t16->Init = ([&]() { auto __t17 = this; return ::System::Delegate<void()>::Method((intptr_t)313, __t17, [__t17]() -> void { __t17->InitMoving(); }); }())); return __t16; }());
    stateMoving->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown* { auto __t19 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(100, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t18 = this; return ::System::Delegate<void()>::Method((intptr_t)314, __t18, [__t18]() -> void { __t18->UpdateFaceTrail(); }); }()), true); (__t19->ResetAfterEnd = true); return __t19; }())));
    stateMoving->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((this->_hitMoveReset = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(200, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t20 = this; return ::System::Delegate<void()>::Method((intptr_t)315, __t20, [__t20]() -> void { __t20->ContinueMoving(); }); }()), false))));
    stateMoving->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(2500, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t21 = this; return ::System::Delegate<void()>::Method((intptr_t)316, __t21, [__t21]() -> void { __t21->FallDown(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateBreaking = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t22 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t22->Init = ([&]() { auto __t23 = this; return ::System::Delegate<void()>::Method((intptr_t)317, __t23, [__t23]() -> void { __t23->InitBreaking(); }); }())); return __t22; }());
    stateBreaking->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(1000, ([&]() { auto __t24 = this; return ::System::Delegate<void(double)>::Method((intptr_t)310, __t24, [__t24](double __a0) -> void { __t24->TickDamaged(__a0); }); }()), ([&]() { auto __t25 = this; return ::System::Delegate<void()>::Method((intptr_t)318, __t25, [__t25]() -> void { __t25->BreakingEnd(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateBroken = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateBroken->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(1000, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t26 = this; return ::System::Delegate<void()>::Method((intptr_t)316, __t26, [__t26]() -> void { __t26->FallDown(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateFrozen = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t27 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t27->Init = ([&]() { auto __t28 = this; return ::System::Delegate<void()>::Method((intptr_t)319, __t28, [__t28]() -> void { __t28->InitFrozen(); }); }())); return __t27; }());
    stateFrozen->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(250, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t29 = this; return ::System::Delegate<void()>::Method((intptr_t)320, __t29, [__t29]() -> void { __t29->EndFreeze(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateDead = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerUpdate>())->__ctor(([&]() { auto __t30 = this; return ::System::Delegate<void()>::Method((intptr_t)321, __t30, [__t30]() -> void { __t30->CheckLavaDamage(); }); }()))));
    this->_aiComponent->States->Add(__S(96), stateIdle);
    this->_aiComponent->States->Add(__S(941), stateEndIdle);
    this->_aiComponent->States->Add(__S(940), stateJumping);
    this->_aiComponent->States->Add(__S(759), stateHidden);
    this->_aiComponent->States->Add(__S(729), stateDamaged);
    this->_aiComponent->States->Add(__S(709), stateMoving);
    this->_aiComponent->States->Add(__S(942), stateBreaking);
    this->_aiComponent->States->Add(__S(943), stateBroken);
    this->_aiComponent->States->Add(__S(944), stateFrozen);
    this->_aiComponent->States->Add(__S(945), stateDead);
    (this->_damageState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState* { auto __t31 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, this->_aiComponent, this->_sprite, this->_lives, 0, false, false, 396); (__t31->HitMultiplierX = 0.0f); (__t31->HitMultiplierY = 0.0f); (__t31->ExplosionOffsetY = 4); (__t31->BossHitSound = true); (__t31->PlayDeathSound = false); (__t31->PlayDeathExplosions = true); return __t31; }()));
    this->_damageState->AddBossDamageState(([&]() { auto __t32 = this; return ::System::Delegate<void()>::Method((intptr_t)322, __t32, [__t32]() -> void { __t32->OnDeath(); }); }()));
    this->_aiComponent->ChangeState(__S(96), false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition* drawPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(this->EntityPosition->get_X(), this->EntityPosition->get_Y(), 0.0f);
    drawPosition->SetParent(this->EntityPosition, ::Microsoft::Xna::Framework::Vector2::get_Zero(), true);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageCollider = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -7.0f, -11.0f, 0.0f, 14.0f, 11.0f, 8.0f, true);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -8.0f, -14.0f, 0.0f, 16.0f, 14.0f, 8.0f, true);
    ([&]() { auto __t33 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t34 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent* { auto __t35 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageCollider, ::ProjectZ::InGame::Things::HitType::Enemy, 16); (__t35->OnDamagedPlayer = ([&]() { auto __t36 = this; return ::System::Delegate<void()>::Method((intptr_t)323, __t36, [__t36]() -> void { __t36->OnDamagedPlayer(); }); }())); return __t35; }()))); this->AddComponent(__t33, __t34); }());
    ([&]() { auto __t37 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t38 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* { auto __t40 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableBox, ([&]() { auto __t39 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)324, __t39, [__t39](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t39->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())); (__t40->MagicRodMultiplier = true); return __t40; }()))); this->AddComponent(__t37, __t38); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent>())->__ctor_DrawTemplate_i_CPosition(([&]() { auto __t41 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)325, __t41, [__t41](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t41->Draw(__a0); }); }()), ::ProjectZ::InGame::Things::Values::LayerPlayer, drawPosition)));
    ([&]() { auto __t42 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index; auto __t43 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent* { auto __t44 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent>())->__ctor(this->_body, this->_sprite); (__t44->ShadowWidth = 20); (__t44->ShadowHeight = 6); return __t44; }())); this->AddComponent(__t42, __t43); }());
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow>())->__ctor_Map_GameObject_i_s(map, static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(839));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossHotHead::OnDamagedPlayer() -> void {
    (this->DealtPlayerDamage = true);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossHotHead::CheckLavaDamage() -> void {
    if (::ProjectZ::InGame::Map::MapManager::ObjLink->DrownedInLava())
    {
        (this->DealtPlayerDamage = true);
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossHotHead::UpdateIdle() -> void {
    if ((this->_body->FieldRectangle).Contains_Vector2(::ProjectZ::InGame::Map::MapManager::ObjLink->get_CenterPosition()))
    {
        ::ProjectZ::Game1::GameManager->StartDialogPath(__S(946));
        this->_aiComponent->ChangeState(__S(941), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossHotHead::EndIdle() -> void {
    (this->_hasSpawned = true);
    this->_aiComponent->ChangeState(__S(940), false);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossHotHead::InitHidden() -> void {
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_sprite->IsVisible = false);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossHotHead::InitJump() -> void {
    ::Microsoft::Xna::Framework::Vector2 newPosition = ::Microsoft::Xna::Framework::Vector2((((this->_body->FieldRectangle).get_Center()).X - 8.0f), ((this->_body->FieldRectangle).get_Center()).Y);
    int32_t dir = ((::ProjectZ::Game1::RandomNumber->Next(0, 2) * 2) - 1);
    ((newPosition).X = (::System::MathF::Round((newPosition).X) - static_cast<float>((dir * ::ProjectZ::Game1::RandomNumber->Next(24, 32)))));
    ((newPosition).Y = ((::System::MathF::Round((newPosition).Y) - 14.0f) + static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(0, 36))));
    this->EntityPosition->Set_Vector2(newPosition);
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2((static_cast<float>(dir) * 1.35f), (static_cast<float>((::ProjectZ::Game1::RandomNumber->Next(0, 9) - 4)) / 12.0f)));
    ((this->_body->Velocity).Z = 1.5f);
    (this->_sprite->IsVisible = true);
    this->_animator->Play_s((this->_damaged ? __S(729) : __S(938)));
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(947), true, 1.0f, 0.0f, false, 0.0f);
    this->SpawnSplashAnimation();
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossHotHead::UpdateJumping() -> void {
    if ((!this->_body->IsGrounded))
    {
        return;
    }
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(948), true, 1.0f, 0.0f, false, 0.0f);
    this->SpawnSplashAnimation();
    this->SpawnSplashParticles();
    this->_aiComponent->ChangeState(__S(759), false);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossHotHead::InitFrozen() -> void {
    (this->_body->IsActive = false);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossHotHead::EndFreeze() -> void {
    (this->_body->IsActive = true);
    this->_aiComponent->ChangeState(__S(940), true);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossHotHead::FallDown() -> void {
    (this->_body->IsActive = true);
    (this->_body->IgnoresZ = false);
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    this->_aiComponent->ChangeState(__S(940), true);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossHotHead::InitMoving() -> void {
    (this->_body->IsActive = true);
    (this->_body->IgnoresZ = true);
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2(1.0f, 1.0f));
    (this->_body->VelocityTarget).Normalize();
    (this->_body->VelocityTarget *= 2.0f);
    (this->_facePosition->at(0) = ::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() - this->EntityPosition->Z)));
    (this->_facePosition->at(1) = ::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() - this->EntityPosition->Z)));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossHotHead::UpdateMoving() -> void {
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(949), false, 1.0f, 0.0f, false, 0.0f);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossHotHead::ContinueMoving() -> void {
    (this->_body->IsActive = true);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossHotHead::UpdateFaceTrail() -> void {
    (this->_facePosition->at(0) = this->_facePosition->at(1));
    (this->_facePosition->at(1) = ::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() - this->EntityPosition->Z)));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossHotHead::InitDamaged() -> void {
    (this->_body->IsActive = false);
    (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3::get_Zero());
    this->_animator->Play_s(__S(950));
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_s_s_b(this->Map, (static_cast<int32_t>(this->EntityPosition->get_X()) - 16), static_cast<int32_t>(((this->EntityPosition->get_Y() - this->EntityPosition->Z) - 32.0f)), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(688), __S(196), true)));
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_s_s_b(this->Map, static_cast<int32_t>(this->EntityPosition->get_X()), static_cast<int32_t>(((this->EntityPosition->get_Y() - this->EntityPosition->Z) - 32.0f)), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(688), __S(196), true)));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossHotHead::TickDamaged(double counter) -> void {
    ((this->_animationComponent->SpriteOffset).X = (::System::MathF::Sin((((static_cast<float>(::ProjectZ::Game1::TotalGameTime) / 1000.0f) * 30.0f) * 3.1415927f)) / 2.0f));
    this->_animationComponent->UpdateSprite();
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossHotHead::DamageEnd() -> void {
    ((this->_animationComponent->SpriteOffset).X = 0.0f);
    this->_animationComponent->UpdateSprite();
    this->_aiComponent->ChangeState(__S(709), false);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossHotHead::InitBreaking() -> void {
    (this->_body->IsActive = false);
    (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3::get_Zero());
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossHotHead::BreakingEnd() -> void {
    ((this->_animationComponent->SpriteOffset).X = 0.0f);
    this->_animationComponent->UpdateSprite();
    this->FaceBreak();
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossHotHead::FaceBreak() -> void {
    (this->_damaged = true);
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(927), true, 1.0f, 0.0f, false, 0.0f);
    this->_animator->Play_s(__S(729));
    this->_aiComponent->ChangeState(__S(943), false);
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Enemies::BossHotHeadFace>())->__ctor(this->Map, ::Microsoft::Xna::Framework::Vector3((this->EntityPosition->get_X() - 7.0f), this->EntityPosition->get_Y(), this->EntityPosition->Z), ::Microsoft::Xna::Framework::Vector3(-1.0f, 0.125f, 0.25f), __S(951))));
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Enemies::BossHotHeadFace>())->__ctor(this->Map, ::Microsoft::Xna::Framework::Vector3((this->EntityPosition->get_X() + 7.0f), this->EntityPosition->get_Y(), this->EntityPosition->Z), ::Microsoft::Xna::Framework::Vector3(1.0f, 0.125f, 0.25f), __S(952))));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossHotHead::SpawnSplashAnimation() -> void {
    ::ProjectZ::InGame::GameObjects::Effects::ObjAnimator* splashAnimator = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_i_i_s_s_b(this->Map, 0, 0, 0, 0, ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(937), __S(953), true);
    splashAnimator->EntityPosition->Set_Vector2(::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() + 0.01f)));
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(splashAnimator));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossHotHead::SpawnSplashParticles() -> void {
    float speedMult = 0.65f;
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Bosses::BossHotHeadSplash>())->__ctor(this->Map, this, ::Microsoft::Xna::Framework::Vector2((this->EntityPosition->get_X() - 8.0f), (this->EntityPosition->get_Y() - 8.0f)), (::Microsoft::Xna::Framework::Vector2(-1.0f, -1.0f) * speedMult))));
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Bosses::BossHotHeadSplash>())->__ctor(this->Map, this, ::Microsoft::Xna::Framework::Vector2((this->EntityPosition->get_X() - 8.0f), this->EntityPosition->get_Y()), (::Microsoft::Xna::Framework::Vector2(-1.0f, 1.0f) * speedMult))));
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Bosses::BossHotHeadSplash>())->__ctor(this->Map, this, ::Microsoft::Xna::Framework::Vector2((this->EntityPosition->get_X() + 8.0f), (this->EntityPosition->get_Y() - 8.0f)), (::Microsoft::Xna::Framework::Vector2(1.0f, -1.0f) * speedMult))));
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Bosses::BossHotHeadSplash>())->__ctor(this->Map, this, ::Microsoft::Xna::Framework::Vector2((this->EntityPosition->get_X() + 8.0f), this->EntityPosition->get_Y()), (::Microsoft::Xna::Framework::Vector2(1.0f, 1.0f) * speedMult))));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossHotHead::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    if ((!this->_hasSpawned))
    {
        return;
    }
    if (::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(709)))
    {
        {
            int32_t i = 0;
            for (; (i < this->_facePosition->get_Length()); (i++))
            {
                this->_animatorFaceTrail->Draw(spriteBatch, this->_facePosition->at(i), ::Microsoft::Xna::Framework::Color::get_White());
            }
        }
    }
    this->_sprite->Draw(spriteBatch);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossHotHead::OnDeath() -> void {
    if ((!::System::String::IsNullOrEmpty(this->_saveKey)))
    {
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_saveKey, __S(73));
    }
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    ::Microsoft::Xna::Framework::Vector2 spawnPosition = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((static_cast<int32_t>((::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->get_X() / 16.0f)) * 16)), static_cast<float>((static_cast<int32_t>(((::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->get_Y() - 1.0f) / 16.0f)) * 16)));
    if ((this->Map->GetFieldState_Vector2(spawnPosition) != ::ProjectZ::InGame::Map::MapStates_FieldStates::None))
    {
        (spawnPosition = ::Microsoft::Xna::Framework::Vector2(static_cast<float>(static_cast<int32_t>((this->_spawnPosition).X)), static_cast<float>((static_cast<int32_t>((this->_spawnPosition).Y) + 32))));
    }
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(717), true, 1.0f, 0.0f, false, 0.0f);
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjItem>())->__ctor_Map_i_i_s_s_s_s_b(this->Map, static_cast<int32_t>((spawnPosition).X), static_cast<int32_t>((spawnPosition).Y), __S(691), __S(954), __S(438), static_cast<::System::String*>(nullptr), false)));
    if ((!this->DealtPlayerDamage))
    {
        ::ProjectZ::InGame::SaveLoad::AchievementManager::Earn(97, true);
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossHotHead::SpawnHeart() -> void {
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjItem>())->__ctor_Map_i_i_s_s_s_s_b(this->Map, static_cast<int32_t>((this->_spawnPosition).X), (static_cast<int32_t>((this->_spawnPosition).Y) + 32), __S(691), __S(954), __S(438), static_cast<::System::String*>(nullptr), false)));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossHotHead::OnMoveCollision(::ProjectZ::InGame::Things::Values_BodyCollision collision) -> void {
    if (::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(709)))
    {
        if (((collision & ::ProjectZ::InGame::Things::Values_BodyCollision::Horizontal) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)))
        {
            ((this->_body->VelocityTarget).X = (-(this->_body->VelocityTarget).X));
        }
        if (((collision & ::ProjectZ::InGame::Things::Values_BodyCollision::Vertical) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)))
        {
            ((this->_body->VelocityTarget).Y = (-(this->_body->VelocityTarget).Y));
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossHotHead::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if ((this->_damageState->CurrentLives <= 0))
    {
        (this->_damageField->IsActive = false);
        (this->_hitComponent->IsActive = false);
    }
    if ((((hitType != ::ProjectZ::InGame::Things::HitType::MagicRod) && (hitType != ::ProjectZ::InGame::Things::HitType::SwordShot)) || (this->_damageState->CurrentLives <= 0)))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    if (((::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(942)) || ::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(943))) || this->_damageState->IsInDamageState()))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::Enemy;
    }
    if (((!this->_damaged) && ::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(940))))
    {
        this->_damageState->SetDamageState(true);
        this->_aiComponent->ChangeState(__S(729), false);
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(686), true, 1.0f, 0.0f, false, 0.0f);
        return ::ProjectZ::InGame::Things::Values_HitCollision::Enemy;
    }
    if ((::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(709)) || ::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(729))))
    {
        this->_damageState->OnHit(gameObject, direction, hitType, damage, pieceOfPower);
        if (((!this->_damaged) && (this->_damageState->CurrentLives <= 8)))
        {
            this->_aiComponent->ChangeState(__S(942), false);
            return ::ProjectZ::InGame::Things::Values_HitCollision::Enemy;
        }
        (this->_body->IsActive = false);
        this->_hitMoveReset->Restart();
        return ::ProjectZ::InGame::Things::Values_HitCollision::Enemy;
    }
    if ((this->_damaged && ::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(940))))
    {
        if ((this->_damageState->CurrentLives > 2))
        {
            this->_aiComponent->ChangeState(__S(944), false);
        }
        else
        {
            this->_aiComponent->ChangeState(__S(945), false);
        }
        this->_damageState->OnHit(gameObject, direction, hitType, damage, pieceOfPower);
        if ((this->_damageState->CurrentLives <= 0))
        {
            ::ProjectZ::Game1::AudioManager->SetMusicFadeTransition(93, 2, 350.0f);
            ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(689), true, 1.0f, 0.0f, false, 0.0f);
            (this->_body->IsActive = false);
            ::ProjectZ::Game1::GameManager->StartDialogPath(__S(955));
        }
        return ::ProjectZ::InGame::Things::Values_HitCollision::Enemy;
    }
    return ::ProjectZ::InGame::Things::Values_HitCollision::None;
}

// ---- ObjSparkingEffect.cs
auto ::ProjectZ::InGame::GameObjects::Effects::ObjSparkingEffect::__ctor(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, int32_t offsetX, int32_t offsetY) -> ::ProjectZ::InGame::GameObjects::Effects::ObjSparkingEffect* {
    this->light_source = true;
    this->light_red = 255;
    this->light_grn = 255;
    this->light_blu = 200;
    this->light_bright = 0.8f;
    this->light_size = 26;
    this->light_fade = 0.15f;
    this->::ProjectZ::InGame::GameObjects::Effects::ObjAnimator::__ctor_Map_i_i_i_i_i_s_s_b(map, posX, posY, offsetX, offsetY, ::ProjectZ::InGame::Things::Values::LayerTop, __S(1411), __S(196), true);
    ::System::String* modFile = ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::get_PathLAHDMods(), __S(1412));
    ::ProjectZ::InGame::Things::ModFile::Parse(modFile, static_cast<::System::Object*>(this));
    this->ConfigureLight(this->light_source, this->light_red, this->light_grn, this->light_blu, this->light_bright, this->light_size, this->light_fade);
    return this;
}

// ---- EnemyArmMimic.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyArmMimic::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyArmMimic* {
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::ArmMimic;
    this->_dropIndex = 5;
    this->_offsetY = 1;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1042));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyArmMimic::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyArmMimic* {
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::ArmMimic;
    this->_dropIndex = 5;
    this->_offsetY = 1;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->ResetPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -16, 16, 16));
    (this->CanReset = true);
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)454, __t1, [__t1]() -> void { __t1->Reset(); }); }()));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1043), false));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition);
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animatorComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, sprite, ::Microsoft::Xna::Framework::Vector2(-8.0f, -16.0f));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -7, -14, 14, 14, 4); (__t2->MoveCollision = ([&]() { auto __t3 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)455, __t3, [__t3](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t3->OnMoveCollision(__a0); }); }())); (__t2->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_i_i(posX, posY))); (__t2->CollisionTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(1048593)); (__t2->AvoidTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(130)); (__t2->IsSlider = true); (__t2->AbsorbPercentage = 0.75f); (__t2->IgnoreInsideCollision = false); (__t2->InsideCollisionEscape = 0.5f); (__t2->MaxSlideDistance = 4.0f); return __t2; }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateUpdate = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((this->_repelTimer = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerTimer>())->__ctor(500))));
    this->_aiComponent->States->Add(__S(96), stateUpdate);
    (this->_damageState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState* { auto __t4 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, this->_aiComponent, sprite, this->_lives, this->_dropIndex, true, true, 396); (__t4->OnBurn = ([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)456, __t5, [__t5]() -> void { __t5->OnBurn(); }); }())); return __t4; }()));
    (this->_aiStunnedState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiStunnedState* { auto __t6 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiStunnedState>())->__ctor(this->_body, this->_aiComponent, animatorComponent, 3300, 900); (__t6->OnStun = ([&]() { auto __t7 = this; return ::System::Delegate<void()>::Method((intptr_t)457, __t7, [__t7]() -> void { __t7->OnStun(); }); }())); (__t6->OnStunRelease = ([&]() { auto __t8 = this; return ::System::Delegate<void()>::Method((intptr_t)458, __t8, [__t8]() -> void { __t8->OnStunRelease(); }); }())); return __t6; }()));
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiFallState>())->__ctor(this->_aiComponent, this->_body, static_cast<::System::Delegate<void()>*>(nullptr), static_cast<::System::Delegate<void()>*>(nullptr), 300);
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDeepWaterState>())->__ctor(this->_body);
    this->_aiComponent->ChangeState(__S(96), false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -3.0f, -10.0f, 2.0f, 7.0f, 8.0f, 4.0f, false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -6.0f, -12.0f, 0.0f, 12.0f, 12.0f, 4.0f, false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* pushableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -5.0f, -10.0f, 0.0f, 10.0f, 10.0f, 4.0f, false);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animatorComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    ([&]() { auto __t9 = ::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent::Index; auto __t10 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_carriableComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent* { auto __t14 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent>())->__ctor((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CRectangle>())->__ctor_CPosition_Rectangle_b(this->EntityPosition, ::Microsoft::Xna::Framework::Rectangle(-6, -12, 12, 12), false), ([&]() { auto __t11 = this; return ::System::Delegate<::Microsoft::Xna::Framework::Vector3()>::Method((intptr_t)459, __t11, [__t11]() -> ::Microsoft::Xna::Framework::Vector3 { return __t11->CarryInit(); }); }()), ([&]() { auto __t12 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector3)>::Method((intptr_t)460, __t12, [__t12](::Microsoft::Xna::Framework::Vector3 __a0) -> bool { return __t12->CarryUpdate(__a0); }); }()), ([&]() { auto __t13 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Vector2)>::Method((intptr_t)461, __t13, [__t13](::Microsoft::Xna::Framework::Vector2 __a0) -> void { __t13->CarryThrow(__a0); }); }())); (__t14->IsInstant = true); (__t14->StartGrabbing = ([&]() { auto __t15 = this; return ::System::Delegate<void()>::Method((intptr_t)462, __t15, [__t15]() -> void { __t15->StartGrabbing(); }); }())); (__t14->IsActive = false); return __t14; }()))); this->AddComponent(__t9, __t10); }());
    ([&]() { auto __t16 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t17 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageBox, ::ProjectZ::InGame::Things::HitType::Enemy, 12))); this->AddComponent(__t16, __t17); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent>())->__ctor(this->_body, sprite)));
    ([&]() { auto __t18 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t19 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* { auto __t21 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableBox, ([&]() { auto __t20 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)463, __t20, [__t20](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t20->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())); (__t21->StunHookshot = true); (__t21->StunBoomerang = true); (__t21->StunThrown = true); return __t21; }()))); this->AddComponent(__t18, __t19); }());
    ([&]() { auto __t22 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t23 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_pushComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(pushableBox, ([&]() { auto __t24 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)464, __t24, [__t24](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t24->OnPush(__a0, __a1); }); }())))); this->AddComponent(__t22, __t23); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t25 = this; return ::System::Delegate<void()>::Method((intptr_t)465, __t25, [__t25]() -> void { __t25->Update(); }); }()))));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyArmMimic::Reset() -> void {
    if (this->_carriableComponent->IsPickedUp)
    {
        return;
    }
    this->_animator->Continue();
    (this->_damageField->IsActive = true);
    (this->_hitComponent->IsActive = true);
    (this->_pushComponent->IsActive = true);
    (this->_carriableComponent->IsActive = false);
    this->_aiComponent->ChangeState(__S(96), false);
    this->_aiComponent->ChangeState(__S(96), false);
    (this->_damageState->CurrentLives = ::ProjectZ::InGame::GameObjects::EnemyLives::ArmMimic);
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_isThrown = false);
    (this->_wasColliding = true);
    this->_aiStunnedState->EndStun();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyArmMimic::OnBurn() -> void {
    this->_animator->Pause();
    (this->_damageField->IsActive = false);
    (this->_hitComponent->IsActive = false);
    (this->_pushComponent->IsActive = false);
    (this->_carriableComponent->IsActive = false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyArmMimic::OnStun() -> void {
    (this->_carriableComponent->IsActive = true);
    (this->_damageField->IsActive = false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyArmMimic::OnStunRelease() -> void {
    (this->_carriableComponent->IsActive = false);
    (this->_damageField->IsActive = true);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyArmMimic::Update() -> void {
    if (this->_isThrown)
    {
        ::Microsoft::Xna::Framework::Vector3 pos = ::Microsoft::Xna::Framework::Vector3((this->EntityPosition->get_X() - 7.0f), (this->EntityPosition->get_Y() - 14.0f), this->EntityPosition->Z);
        ::Microsoft::Xna::Framework::Vector3 size = ::Microsoft::Xna::Framework::Vector3(14.0f, 14.0f, 8.0f);
        ::ProjectZ::Base::Box throwBox = ::ProjectZ::Base::Box(pos, size);
        if ((this->Map->Objects->Hit_GameObject_Vector2_Box_HitType_i_b_b(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), (throwBox).get_Center(), throwBox, ::ProjectZ::InGame::Things::HitType::ThrownObject, 2, false, true) != static_cast<::ProjectZ::InGame::Things::Values_HitCollision>(0)))
        {
            ((this->_body->Velocity).X = ((-(this->_body->Velocity).X) * 0.5f));
            ((this->_body->Velocity).Y = ((-(this->_body->Velocity).Y) * 0.5f));
        }
    }
    if (this->_aiStunnedState->Active)
    {
        return;
    }
    bool moved = false;
    if ((this->_body->FieldRectangle).Contains_Vector2(::ProjectZ::InGame::Map::MapManager::ObjLink->get_CenterPosition()))
    {
        if (this->_wasColliding)
        {
            ::Microsoft::Xna::Framework::Vector2 moveVelocity = (-::ProjectZ::InGame::Map::MapManager::ObjLink->LastMoveVector);
            ::Microsoft::Xna::Framework::Vector2 diff = ((::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - this->_lastPosition) / ::ProjectZ::Game1::TimeMultiplier);
            (moveVelocity = ::Microsoft::Xna::Framework::Vector2((::System::Math::Min(::System::Math::Abs((moveVelocity).X), ::System::Math::Abs((diff).X)) * static_cast<float>(::System::Math::Sign((moveVelocity).X))), (::System::Math::Min(::System::Math::Abs((moveVelocity).Y), ::System::Math::Abs((diff).Y)) * static_cast<float>(::System::Math::Sign((moveVelocity).Y)))));
            (this->_body->VelocityTarget = moveVelocity);
            if (((moveVelocity).Length() > 0.01f))
            {
                (moved = true);
                if ((!::ProjectZ::InGame::Map::MapManager::ObjLink->IsChargingState()))
                {
                    (this->_direction = ::ProjectZ::InGame::Map::MapManager::ObjLink->ToDirection(moveVelocity));
                }
                if (!::System::String::op_Equality(this->_animator->get_CurrentAnimation()->Id, ::System::String::Concat(__S(1044), ::System::ToStr(this->_direction))))
                {
                    this->_animator->Play_s(::System::String::Concat(__S(1044), ::System::ToStr(this->_direction)));
                }
                else
                {
                    this->_animator->Continue();
                }
            }
        }
        (this->_wasColliding = true);
        (this->_lastPosition = ::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position());
    }
    else
    {
        (this->_wasColliding = false);
        (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    }
    if ((!moved))
    {
        this->_animator->Pause();
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyArmMimic::StartGrabbing() -> void {
    if (this->_isThrown)
    {
        (::ProjectZ::InGame::Map::MapManager::ObjLink->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyArmMimic::CarryInit() -> ::Microsoft::Xna::Framework::Vector3 {
    (this->_body->IsActive = false);
    (this->_body->BodyBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, -4.0f, static_cast<float>((-8 + this->_offsetY)), 8.0f, 8.0f, 12.0f));
    return ::Microsoft::Xna::Framework::Vector3(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() - static_cast<float>(this->_offsetY)), this->EntityPosition->Z);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyArmMimic::CarryUpdate(::Microsoft::Xna::Framework::Vector3 newPosition) -> bool {
    this->_aiStunnedState->ResetStun();
    this->EntityPosition->set_X((newPosition).X);
    this->EntityPosition->set_Y(((newPosition).Y - static_cast<float>(this->_offsetY)));
    (this->EntityPosition->Z = (newPosition).Z);
    this->EntityPosition->NotifyListeners();
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyArmMimic::CarryThrow(::Microsoft::Xna::Framework::Vector2 velocity) -> void {
    (this->_isThrown = true);
    (this->_carriableComponent->Thrown = true);
    (this->_body->IsGrounded = false);
    (this->_body->IsActive = true);
    (this->_body->Velocity = (::Microsoft::Xna::Framework::Vector3((velocity).X, (velocity).Y, 0.0f) * 2.0f));
    (this->_body->Level = ::ProjectZ::InGame::Map::MapStates::GetLevel(::ProjectZ::InGame::Map::MapManager::ObjLink->get_Body()->CurrentFieldState));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyArmMimic::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    if ((type == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact))
    {
        (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3(((direction).X * 2.5f), ((direction).Y * 2.5f), (this->_body->Velocity).Z));
    }
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyArmMimic::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if (((((hitType == ::ProjectZ::InGame::Things::HitType::Bow) || (hitType == ::ProjectZ::InGame::Things::HitType::Bomb)) || (hitType == ::ProjectZ::InGame::Things::HitType::MagicPowder)) || (hitType == ::ProjectZ::InGame::Things::HitType::MagicRod)))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::Blocking;
    }
    if ((!this->_repelTimer->State))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    this->_repelTimer->Reset();
    (damage = ((damage <= 1) ? 0 : 4));
    ::ProjectZ::InGame::Things::Values_HitCollision hit = this->_damageState->OnHit(gameObject, direction, hitType, damage, pieceOfPower);
    if ((this->_damageState->CurrentLives <= 0))
    {
        (this->_damageField->IsActive = false);
        (this->_hitComponent->IsActive = false);
        (this->_pushComponent->IsActive = false);
        (this->_carriableComponent->IsActive = false);
    }
    return hit;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyArmMimic::OnMoveCollision(::ProjectZ::InGame::Things::Values_BodyCollision direction) -> void {
    if ((this->_isThrown && ((direction & ::ProjectZ::InGame::Things::Values_BodyCollision::Floor) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0))))
    {
        (this->_isThrown = false);
        (this->_carriableComponent->Thrown = false);
        this->_aiStunnedState->ResetBodyState();
    }
}

// ---- EnemyFlameFountainFireball.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyFlameFountainFireball::__ctor(::ProjectZ::InGame::Map::Map* map, ::Microsoft::Xna::Framework::Vector2 position, ::Microsoft::Xna::Framework::Vector2 velocity, ::ProjectZ::InGame::GameObjects::Enemies::EnemyFlameFountain_LightSettings light) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyFlameFountainFireball* {
    this->_liveCounter = 800.0;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f((position).X, (position).Y, 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -8, 16, 18));
    (this->CanReset = false);
    (this->_light = light);
    ::ProjectZ::InGame::GameObjects::Base::Animator* animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1147), false);
    animator->Play_s(__S(96));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2::get_Zero());
    ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -4, -6, 8, 8, 8); (__t1->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_f_f((position).X, (position).Y))); (__t1->IgnoresZ = true); (__t1->IgnoreHoles = true); (__t1->CollisionTypes = ::ProjectZ::InGame::Things::Values_CollisionTypes::None); return __t1; }());
    (body->VelocityTarget = velocity);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -3.0f, -3.0f, 0.0f, 6.0f, 6.0f, 32.0f, false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* pushBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -3.0f, -3.0f, 0.0f, 6.0f, 12.0f, 8.0f, false);
    ([&]() { auto __t2 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t3 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent* { auto __t4 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageBox, ::ProjectZ::InGame::Things::HitType::Enemy, 10); (__t4->OnDamage = ([&]() { auto __t5 = this; return ::System::Delegate<bool()>::Method((intptr_t)686, __t5, [__t5]() -> bool { return __t5->HitPlayer(); }); }())); return __t4; }()))); this->AddComponent(__t2, __t3); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(pushBox, ([&]() { auto __t6 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)687, __t6, [__t6](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t6->OnPush(__a0, __a1); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t7 = this; return ::System::Delegate<void()>::Method((intptr_t)688, __t7, [__t7]() -> void { __t7->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent>())->__ctor(this->_sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::LightDrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::LightDrawComponent>())->__ctor_DrawTemplate(([&]() { auto __t8 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)689, __t8, [__t8](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t8->DrawLight(__a0); }); }()))));
    this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_Vector2_f(__S(683), true, position, 256.0f);
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyFlameFountainFireball::HitPlayer() -> bool {
    return ::ProjectZ::InGame::Map::MapManager::ObjLink->HitPlayer_Vector2_HitType_i_b_d(::Microsoft::Xna::Framework::Vector2(0.0f, 3.0f), ::ProjectZ::InGame::Things::HitType::Enemy, this->_damageComponent->Strength, false, static_cast<double>((::ProjectZ::InGame::GameObjects::ObjLink::CooldownTime / 2)));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyFlameFountainFireball::Update() -> void {
    if (::ProjectZ::InGame::Map::MapManager::ObjLink->FreezeWorldForEvents)
    {
        return;
    }
    if ((this->_light).Shader)
    {
        (this->_sprite->SpriteShader = ((::System::fmod_(::ProjectZ::Game1::TotalGameTime, 132.0) < 66.0) ? ::ProjectZ::InGame::Graphics::Resources::DamageSpriteShader0 : static_cast<::ProjectZ::InGame::Graphics::SpriteShader*>(nullptr)));
    }
    (this->_liveCounter -= static_cast<double>(::ProjectZ::Game1::DeltaTime));
    if ((this->_liveCounter <= 75.0))
    {
        if ((this->_sprite->Color == ::Microsoft::Xna::Framework::Color::get_White()))
        {
            (::System::cast<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>(this->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index))->IsActive = false);
            (::System::cast<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>(this->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index))->IsActive = false);
        }
        (this->_sprite->Color = (::Microsoft::Xna::Framework::Color::get_White() * (static_cast<float>(this->_liveCounter) / 75.0f)));
    }
    if ((this->_liveCounter < 0.0))
    {
        this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyFlameFountainFireball::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    if ((((::ProjectZ::Game1::GameManager->ShieldLevel == 2) && (::ProjectZ::InGame::Map::MapManager::ObjLink->Direction == 1)) && (type == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact)))
    {
        float distanceMultiplier = static_cast<float>((this->_liveCounter / 800.0));
        (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Body()->Velocity += (::Microsoft::Xna::Framework::Vector3(0.0f, 1.0f, 0.0f) * (0.4f + (distanceMultiplier * 0.15f))));
        this->SpawnFlames();
        return false;
    }
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyFlameFountainFireball::SpawnFlames() -> void {
    (::System::cast<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>(this->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index))->IsActive = false);
    if ((this->_liveCounter > 75.0))
    {
        (this->_liveCounter = 75.0);
    }
    (this->_damageComponent->IsActive = false);
    ::ProjectZ::InGame::GameObjects::Enemies::EnemyFlameFountainFireballRepelled* flameLeft = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Enemies::EnemyFlameFountainFireballRepelled>())->__ctor(this->Map, ::Microsoft::Xna::Framework::Vector2((this->EntityPosition->get_X() - 3.0f), (this->EntityPosition->get_Y() - 7.0f)), (::Microsoft::Xna::Framework::Vector2(-1.0f, 1.0f) * 0.75f), this->_light);
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(flameLeft));
    ::ProjectZ::InGame::GameObjects::Enemies::EnemyFlameFountainFireballRepelled* flameRight = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Enemies::EnemyFlameFountainFireballRepelled>())->__ctor(this->Map, ::Microsoft::Xna::Framework::Vector2((this->EntityPosition->get_X() + 3.0f), (this->EntityPosition->get_Y() - 7.0f)), (::Microsoft::Xna::Framework::Vector2(1.0f, 1.0f) * 0.75f), this->_light);
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(flameRight));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyFlameFountainFireball::DrawLight(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    if ((this->_light).Enabled)
    {
        ::ProjectZ::InGame::Graphics::DrawHelper::DrawLight(spriteBatch, ::Microsoft::Xna::Framework::Rectangle((static_cast<int32_t>(this->EntityPosition->get_X()) - ((this->_light).Size / 2)), (static_cast<int32_t>(this->EntityPosition->get_Y()) - ((this->_light).Size / 2)), (this->_light).Size, (this->_light).Size), ((::Microsoft::Xna::Framework::Color((this->_light).Red, (this->_light).Green, (this->_light).Blue) * (this->_light).Brightness) * (static_cast<float>((this->_sprite->Color).get_A()) / 255.0f)));
    }
}

// ---- EnemyMadBomber.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMadBomber::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyMadBomber* {
    this->_holeOffsets = ::System::Array<::Microsoft::Xna::Framework::Vector2>::Of({::Microsoft::Xna::Framework::Vector2(0.0f, 0.0f), ::Microsoft::Xna::Framework::Vector2(3.0f, -1.0f), ::Microsoft::Xna::Framework::Vector2(-3.0f, -1.0f), ::Microsoft::Xna::Framework::Vector2(0.0f, -3.0f), ::Microsoft::Xna::Framework::Vector2(-2.0f, 2.0f), ::Microsoft::Xna::Framework::Vector2(2.0f, 2.0f)});
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::MadBomber;
    this->_dropIndex = 0;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1205));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMadBomber::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyMadBomber* {
    this->_holeOffsets = ::System::Array<::Microsoft::Xna::Framework::Vector2>::Of({::Microsoft::Xna::Framework::Vector2(0.0f, 0.0f), ::Microsoft::Xna::Framework::Vector2(3.0f, -1.0f), ::Microsoft::Xna::Framework::Vector2(-3.0f, -1.0f), ::Microsoft::Xna::Framework::Vector2(0.0f, -3.0f), ::Microsoft::Xna::Framework::Vector2(-2.0f, 2.0f), ::Microsoft::Xna::Framework::Vector2(2.0f, 2.0f)});
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::MadBomber;
    this->_dropIndex = 0;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    if (::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(__S(1206)), __S(73)))
    {
        (this->IsDead = true);
        return this;
    }
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 15)), 0.0f));
    (this->ResetPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 15)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -15, 16, 16));
    (this->CanReset = true);
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)870, __t1, [__t1]() -> void { __t1->Reset(); }); }()));
    (this->_spawnPosition = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((posX + 8)), static_cast<float>((posY + 15))));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1207), false));
    (this->_sprite = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition); (__t2->IsVisible = false); return __t2; }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2(-8.0f, -15.0f));
    ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t3 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -7, -14, 14, 14, 8); (__t3->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_i_i(posX, posY))); (__t3->CollisionTypes = ::ProjectZ::InGame::Things::Values_CollisionTypes::Field); (__t3->IgnoreHoles = true); return __t3; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateCooldown = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateCooldown->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(759), false);
            return;
        }), 1000, 1500)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateHidden = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)871, __t4, [__t4]() -> void { __t4->UpdateHidden(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateComing = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)872, __t5, [__t5]() -> void { __t5->UpdateComing(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateLeaving = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)873, __t6, [__t6]() -> void { __t6->UpdateLeaving(); }); }()));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->States->Add(__S(1063), stateCooldown);
    this->_aiComponent->States->Add(__S(759), stateHidden);
    this->_aiComponent->States->Add(__S(1208), stateComing);
    this->_aiComponent->States->Add(__S(1202), stateLeaving);
    (this->_aiStunnedState = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiStunnedState>())->__ctor(body, this->_aiComponent, animationComponent, 3300, 900));
    (this->_aiStunnedState->StunKnockbackSpeed = 0.0f);
    this->_aiComponent->ChangeState(__S(759), false);
    (this->_damageState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState* { auto __t7 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), body, this->_aiComponent, this->_sprite, this->_lives, this->_dropIndex, false, false, 396); (__t7->MoveBody = false); (__t7->IsActive = false); (__t7->SpawnPowerups = false); (__t7->HitMultiplierX = 0.0f); (__t7->HitMultiplierY = 0.0f); (__t7->OnDeath = ([&]() { auto __t8 = this; return ::System::Delegate<void(bool)>::Method((intptr_t)874, __t8, [__t8](bool __a0) -> void { __t8->OnDeath(__a0); }); }())); return __t7; }()));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -3.0f, -8.0f, 2.0f, 6.0f, 6.0f, 4.0f, true);
    ([&]() { auto __t9 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t10 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageBox, ::ProjectZ::InGame::Things::HitType::Enemy, 2))); this->AddComponent(__t9, __t10); }());
    ([&]() { auto __t11 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t12 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* { auto __t14 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(body->BodyBox, ([&]() { auto __t13 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)875, __t13, [__t13](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t13->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())); (__t14->StunHookshot = true); return __t14; }())); this->AddComponent(__t11, __t12); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(body, this->_sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMadBomber::Reset() -> void {
    this->_aiComponent->ChangeState(__S(759), false);
    this->_aiComponent->ChangeState(__S(759), false);
    (this->_damageState->CurrentLives = ::ProjectZ::InGame::GameObjects::EnemyLives::MadBomber);
    this->_aiStunnedState->EndStun();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMadBomber::TryReleaseStun() -> void {
    if ((!this->_aiStunnedState->Active))
    {
        (this->_damageField->IsActive = true);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMadBomber::OnDeath(bool pieceofpower) -> void {
    ::Microsoft::Xna::Framework::Vector2 playerDirection = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - this->EntityPosition->get_Position());
    if ((playerDirection != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
    {
        (playerDirection).Normalize();
    }
    (playerDirection *= 2.25f);
    ::ProjectZ::InGame::GameObjects::Things::ObjItem* objLeaf = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjItem>())->__ctor_Map_i_i_s_s_s_s_b(this->Map, 0, 0, static_cast<::System::String*>(nullptr), __S(1206), __S(118), static_cast<::System::String*>(nullptr), false);
    objLeaf->EntityPosition->Set_Vector3(::Microsoft::Xna::Framework::Vector3(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() + 1.0f), 1.0f));
    objLeaf->SetVelocity(::Microsoft::Xna::Framework::Vector3((playerDirection).X, (playerDirection).Y, 1.5f));
    (objLeaf->Collectable = false);
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(objLeaf));
    this->_damageState->BaseOnDeath(pieceofpower);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMadBomber::ToCooldown() -> void {
    this->_aiComponent->ChangeState(__S(1063), false);
    (this->_sprite->IsVisible = false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMadBomber::UpdateHidden() -> void {
    ::Microsoft::Xna::Framework::Vector2 playerDirection = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - ::Microsoft::Xna::Framework::Vector2((this->_spawnPosition).X, ((this->_spawnPosition).Y - 15.0f)));
    if (((playerDirection).Length() < 64.0f))
    {
        this->ToComing();
    }
    this->TryReleaseStun();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMadBomber::ToComing() -> void {
    int32_t tryCounter = 0;
    while ((tryCounter < 10))
    {
        (tryCounter++);
        int32_t randomNum = ::ProjectZ::Game1::RandomNumber->Next(0, this->_holeOffsets->get_Length());
        ::Microsoft::Xna::Framework::Vector2 holePosition = (this->_spawnPosition + (this->_holeOffsets->at(randomNum) * 16.0f));
        ::Microsoft::Xna::Framework::Vector2 direction = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - holePosition);
        if (((direction).Length() > 48.0f))
        {
            this->_aiComponent->ChangeState(__S(1208), false);
            this->EntityPosition->Set_Vector2(holePosition);
            bool playerOnTheRight = (this->EntityPosition->get_X() < ::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->get_X());
            this->_animator->Play_s((playerOnTheRight ? __S(1209) : __S(1210)));
            (this->_sprite->IsVisible = true);
            (this->_damageState->IsActive = true);
            (this->_damageField->IsActive = true);
            (this->_wasHit = false);
            return;
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMadBomber::UpdateComing() -> void {
    if ((!this->_animator->IsPlaying))
    {
        if ((!this->_wasHit))
        {
            this->ThrowBomb();
        }
        this->ToLeaving();
    }
    this->TryReleaseStun();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMadBomber::ToLeaving() -> void {
    this->_aiComponent->ChangeState(__S(1202), false);
    this->_animator->Play_s(__S(733));
    (this->_damageState->IsActive = false);
    (this->_damageField->IsActive = false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMadBomber::ThrowBomb() -> void {
    ::Microsoft::Xna::Framework::Vector2 throwDirection = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - this->EntityPosition->get_Position());
    if ((throwDirection != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
    {
        (throwDirection).Normalize();
    }
    (throwDirection *= 0.8f);
    ::ProjectZ::InGame::GameObjects::Things::ObjBomb* bomb = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjBomb>())->__ctor(this->Map, 0.0f, 0.0f, false, true, 1500, 1.75f);
    bomb->EntityPosition->Set_Vector3(::Microsoft::Xna::Framework::Vector3(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() + 1.0f), 6.0f));
    (bomb->Body->Velocity = ::Microsoft::Xna::Framework::Vector3((throwDirection).X, (throwDirection).Y, 1.5f));
    (bomb->Body->Gravity = -0.1f);
    (bomb->Body->DragAir = 1.0f);
    (bomb->Body->Bounciness = 0.25f);
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(bomb));
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1040), true, 1.0f, 0.0f, false, 0.0f);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMadBomber::UpdateLeaving() -> void {
    if ((!this->_animator->IsPlaying))
    {
        this->ToCooldown();
    }
    this->TryReleaseStun();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMadBomber::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if (((hitType == ::ProjectZ::InGame::Things::HitType::Bomb) || this->_damageState->IsInDamageState()))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    if (::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(1208)))
    {
        (this->_wasHit = true);
    }
    ::ProjectZ::InGame::Things::Values_HitCollision hitReturn = this->_damageState->OnHit(gameObject, direction, hitType, damage, pieceOfPower);
    if ((this->_damageState->CurrentLives <= 0))
    {
        this->_animator->Pause();
        (this->_damageState->HasDamageState = true);
    }
    return hitReturn;
}

// ---- EnemyPiranhaPlant.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPiranhaPlant::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyPiranhaPlant* {
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::PiranhaPlant;
    this->_dropIndex = 2;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1255));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPiranhaPlant::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyPiranhaPlant* {
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::PiranhaPlant;
    this->_dropIndex = 2;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->ResetPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -32, 16, 32));
    (this->CanReset = false);
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1053, __t1, [__t1]() -> void { __t1->Reset(); }); }()));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1256), false));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2(-8.0f, -16.0f));
    (this->_body = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -6, -11, 12, 11, 8));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateHidden = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateHidden->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(2500, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t2 = this; return ::System::Delegate<void()>::Method((intptr_t)1054, __t2, [__t2]() -> void { __t2->ToIdle(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateIdle = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t3 = this; return ::System::Delegate<void()>::Method((intptr_t)1055, __t3, [__t3]() -> void { __t3->UpdateIdle(); }); }()));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->States->Add(__S(759), stateHidden);
    this->_aiComponent->States->Add(__S(96), stateIdle);
    this->_aiComponent->ChangeState(__S(759), false);
    (this->_headPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>(posY), 0.0f));
    (this->_headBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->_headPosition, -6.0f, 0.0f, 12.0f, 14.0f, 8.0f));
    (this->_aiDamageState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState* { auto __t4 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, this->_aiComponent, this->_sprite, this->_lives, this->_dropIndex, true, true, 396); (__t4->MoveBody = false); (__t4->OnBurn = ([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)1056, __t5, [__t5]() -> void { __t5->OnBurn(); }); }())); return __t4; }()));
    ([&]() { auto __t6 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t7 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(this->_headBox, ::ProjectZ::InGame::Things::HitType::Enemy, 2))); this->AddComponent(__t6, __t7); }());
    ([&]() { auto __t8 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t9 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* { auto __t11 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(this->_headBox, ([&]() { auto __t10 = this->_aiDamageState; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)514, __t10, [__t10](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t10->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())); (__t11->BoomerangMultiplier = true); return __t11; }()))); this->AddComponent(__t8, __t9); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, this->_sprite, ::ProjectZ::InGame::Things::Values::LayerBottom)));
    this->Deactivate();
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPiranhaPlant::Reset() -> void {
    this->_animator->Continue();
    (this->_damageField->IsActive = true);
    (this->_hitComponent->IsActive = true);
    this->_aiComponent->ChangeState(__S(759), false);
    this->_aiComponent->ChangeState(__S(759), false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPiranhaPlant::OnBurn() -> void {
    this->_animator->Pause();
    (this->_damageField->IsActive = false);
    (this->_hitComponent->IsActive = false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPiranhaPlant::ToIdle() -> void {
    float distance = ((this->EntityPosition->get_Position()).X - (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position()).X);
    if ((::System::Math::Abs(distance) < 16.0f))
    {
        this->_aiComponent->ChangeState(__S(759), false);
        return;
    }
    this->_animator->Play_s(__S(752));
    this->_aiComponent->ChangeState(__S(96), false);
    this->Activate();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPiranhaPlant::UpdateIdle() -> void {
    this->_headPosition->Set_Vector2(::Microsoft::Xna::Framework::Vector2(this->_headPosition->get_X(), (this->_sprite->Position->get_Y() + (this->_sprite->DrawOffset).Y)));
    (this->_aiDamageState->ExplosionOffsetY = (static_cast<int32_t>((this->_headPosition->get_Y() - this->EntityPosition->get_Y())) + 16));
    ((this->_aiDamageState->FlameOffset).Y = this->_aiDamageState->ExplosionOffsetY);
    if ((!this->_animator->IsPlaying))
    {
        this->_aiComponent->ChangeState(__S(759), false);
        this->Deactivate();
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPiranhaPlant::Activate() -> void {
    (this->_sprite->IsVisible = true);
    (this->_damageField->IsActive = true);
    (this->_aiDamageState->IsActive = true);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPiranhaPlant::Deactivate() -> void {
    (this->_sprite->IsVisible = false);
    (this->_damageField->IsActive = false);
    (this->_aiDamageState->IsActive = false);
}

// ---- EnemySpear.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemySpear::__ctor(::ProjectZ::InGame::Map::Map* map, ::Microsoft::Xna::Framework::Vector3 position, ::Microsoft::Xna::Framework::Vector2 velocity, int32_t direction) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemySpear* {
    this->_despawnPercentage = 1.0f;
    this->_despawnTime = 500;
    this->_playSound = true;
    this->_collisionBoxSize = ::System::Array<::Microsoft::Xna::Framework::Point>::Of({::Microsoft::Xna::Framework::Point(12, 4), ::Microsoft::Xna::Framework::Point(4, 12), ::Microsoft::Xna::Framework::Point(12, 4), ::Microsoft::Xna::Framework::Point(4, 12)});
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->ShieldDeflect = true);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_Vector3(position));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -8, 16, 16));
    (this->CanReset = true);
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1158, __t1, [__t1]() -> void { __t1->Reset(); }); }()));
    (this->_startPosition = this->EntityPosition->get_Position());
    (this->_dir = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::GetDirection(velocity, 3.926991f));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1285), false));
    this->_animator->Play_s(::System::Prim<int32_t>::ToString(this->_dir));
    (this->_drawComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, this->_drawComponent, ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, ((-(this->_collisionBoxSize->at(this->_dir)).X) / 2), ((-(this->_collisionBoxSize->at(this->_dir)).Y) / 2), (this->_collisionBoxSize->at(this->_dir)).X, (this->_collisionBoxSize->at(this->_dir)).Y, 8); (__t2->CollisionTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(1048577)); (__t2->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_f_f((position).X, (position).Y))); (__t2->MoveCollision = ([&]() { auto __t3 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)1159, __t3, [__t3](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t3->OnCollision(__a0); }); }())); (__t2->VelocityTarget = velocity); (__t2->Bounciness = 0.35f); (__t2->Drag = 0.75f); (__t2->IgnoreHeight = true); (__t2->IgnoresZ = true); return __t2; }()));
    (this->_damageCollider = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -5.0f, -5.0f, 0.0f, 10.0f, 10.0f, 4.0f, true));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateDespawn = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t4 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t4->Init = ([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)1160, __t5, [__t5]() -> void { __t5->InitDespawn(); }); }())); return __t4; }());
    stateDespawn->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(this->_despawnTime, ([&]() { auto __t6 = this; return ::System::Delegate<void(double)>::Method((intptr_t)1161, __t6, [__t6](double __a0) -> void { __t6->TickDespawn(__a0); }); }()), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->TickDespawn(0.0);
            return;
        }), true)));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->States->Add(__S(96), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t7 = this; return ::System::Delegate<void()>::Method((intptr_t)1162, __t7, [__t7]() -> void { __t7->UpdateIdle(); }); }())));
    this->_aiComponent->States->Add(__S(758), stateDespawn);
    this->_aiComponent->ChangeState(__S(96), false);
    (this->_direction = direction);
    ([&]() { auto __t8 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t9 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent* { auto __t10 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(this->_damageCollider, ::ProjectZ::InGame::Things::HitType::Projectile, 2); (__t10->OnDamage = ([&]() { auto __t11 = this; return ::System::Delegate<bool()>::Method((intptr_t)1163, __t11, [__t11]() -> bool { return __t11->OnDamage(); }); }())); (__t10->Direction = this->_direction); return __t10; }()))); this->AddComponent(__t8, __t9); }());
    ([&]() { auto __t12 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t13 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(this->_body->BodyBox, ([&]() { auto __t14 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)1164, __t14, [__t14](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t14->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())))); this->AddComponent(__t12, __t13); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    ([&]() { auto __t15 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t16 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent* { auto __t18 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(this->_body->BodyBox, ([&]() { auto __t17 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)1165, __t17, [__t17](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t17->OnPush(__a0, __a1); }); }())); (__t18->RepelMultiplier = 0.2f); return __t18; }())); this->AddComponent(__t15, __t16); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    ([&]() { auto __t19 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index; auto __t20 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_bodyDrawComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent* { auto __t21 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, this->_drawComponent, ::ProjectZ::InGame::Things::Values::LayerPlayer); (__t21->Grass = false); return __t21; }()))); this->AddComponent(__t19, __t20); }());
    ([&]() { auto __t22 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index; auto __t23 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_shadowBody = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::ShadowBodyDrawComponent>())->__ctor(this->EntityPosition))); this->AddComponent(__t22, __t23); }());
    this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemySpear::Reset() -> void {
    (this->_damageField->IsActive = false);
    (this->_drawComponent->IsVisible = false);
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemySpear::Init() -> void {
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1064), true, 1.0f, 0.0f, false, 0.0f);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemySpear::UpdateIdle() -> void {
    if (::ProjectZ::InGame::Map::Camera::get_ClassicMode())
    {
        ::Microsoft::Xna::Framework::Rectangle curField = ::ProjectZ::InGame::Map::MapManager::ObjLink->CurrentField;
        ::Microsoft::Xna::Framework::Rectangle barrier = ::Microsoft::Xna::Framework::Rectangle(((curField).X - 16), ((curField).Y - 16), 192, 160);
        if (((!(curField).Contains(this->EntityPosition->get_Position())) && (barrier).Contains(this->EntityPosition->get_Position())))
        {
            this->OnCollision(::ProjectZ::InGame::Things::Values_BodyCollision::None);
            return;
        }
    }
    ::Microsoft::Xna::Framework::Vector2 distance = (this->_startPosition - this->EntityPosition->get_Position());
    if (((::System::MathF::Abs((distance).X) > 112.0f) || (::System::Math::Abs((distance).Y) > 96.0f)))
    {
        (this->_body->IgnoresZ = false);
    }
    if (this->_reflected)
    {
        ::ProjectZ::InGame::Things::Values_HitCollision collision = this->Map->Objects->Hit_GameObject_Vector2_Box_HitType_i_b_b(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(::ProjectZ::InGame::Map::MapManager::ObjLink), this->EntityPosition->get_Position(), this->_damageCollider->Box, ::ProjectZ::InGame::Things::HitType::Bow, 2, false, false);
        if (((collision & ::ProjectZ::InGame::Things::Values_HitCollision::Enemy) != static_cast<::ProjectZ::InGame::Things::Values_HitCollision>(0)))
        {
            this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemySpear::InitDespawn() -> void {
    (this->_body->IgnoresZ = false);
    (this->_damageField->IsActive = false);
    (this->_bodyDrawComponent->Grass = true);
    this->_animator->Play_s(__S(908));
    this->_animator->SetFrame(((this->_dir + 1) % 4));
    if (this->_playSound)
    {
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(238), true, 1.0f, 0.0f, false, 0.0f);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemySpear::TickDespawn(double time_) -> void {
    (this->_despawnPercentage = static_cast<float>((time_ / static_cast<double>((this->_despawnTime / 2)))));
    if ((this->_despawnPercentage > 1.0f))
    {
        (this->_despawnPercentage = 1.0f);
    }
    (this->_drawComponent->Color = (::Microsoft::Xna::Framework::Color::get_White() * this->_despawnPercentage));
    (this->_shadowBody->Transparency = this->_despawnPercentage);
    if ((time_ <= 0.0))
    {
        this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemySpear::OnDamage() -> bool {
    (this->_playSound = false);
    bool damaged = this->_damageField->DamagePlayer();
    if (damaged)
    {
        this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    }
    else
    {
        if (::ProjectZ::InGame::Map::MapManager::ObjLink->Reflected(this->_direction, ::System::Array<bool>::Of({(!this->_reflected)})))
        {
            this->Reflect();
        }
        else
        {
            this->OnCollision(::ProjectZ::InGame::Things::Values_BodyCollision::None);
        }
    }
    return damaged;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemySpear::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    if ((this->_despawnPercentage < 1.0f))
    {
        return false;
    }
    if (!::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(758)))
    {
        this->_aiComponent->ChangeState(__S(758), false);
    }
    (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3(((direction).X * 0.25f), ((direction).Y * 0.25f), 1.5f));
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemySpear::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    bool swordBlock = (::ProjectZ::InGame::Things::GameSettings::SwMissileBlock ? (((hitType & ::ProjectZ::InGame::Things::HitType::Sword) == static_cast<::ProjectZ::InGame::Things::HitType>(0)) && ((hitType & ::ProjectZ::InGame::Things::HitType::SwordHold) != static_cast<::ProjectZ::InGame::Things::HitType>(0))) : true);
    if (swordBlock)
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    if ((this->_despawnPercentage < 1.0f))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    if (!::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(758)))
    {
        this->_aiComponent->ChangeState(__S(758), false);
    }
    (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3((direction).X, (direction).Y, 1.5f));
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    return ::ProjectZ::InGame::Things::Values_HitCollision::Enemy;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemySpear::Reflect() -> void {
    (this->_reflected = true);
    (this->_hitComponent->IsActive = false);
    (this->_damageField->IsActive = false);
    ::Microsoft::Xna::Framework::Vector2 newVelocity = ((-this->_body->VelocityTarget) * 1.35f);
    (this->_startPosition = ::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position());
    (this->_dir = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::GetDirection(newVelocity, 3.926991f));
    this->_animator->Play_s(::System::Prim<int32_t>::ToString(this->_dir));
    (this->_body->VelocityTarget = newVelocity);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemySpear::OnCollision(::ProjectZ::InGame::Things::Values_BodyCollision direction) -> void {
    if (::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(758)))
    {
        return;
    }
    this->_aiComponent->ChangeState(__S(758), false);
    if (((direction & ::ProjectZ::InGame::Things::Values_BodyCollision::Floor) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)))
    {
        (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3(((this->_body->VelocityTarget).X * 0.75f), ((this->_body->VelocityTarget).Y * 0.75f), 1.5f));
    }
    else
    {
        (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3(((-(this->_body->VelocityTarget).X) * 0.25f), ((-(this->_body->VelocityTarget).Y) * 0.25f), 1.5f));
    }
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
}

// ---- GameObjectItem.cs
auto ::ProjectZ::InGame::GameObjects::GameObjectItem::__ctor(::System::String* index_, ::System::Array<::System::Object*>* parameter) -> ::ProjectZ::InGame::GameObjects::GameObjectItem* {
    (this->Index = index_);
    (this->Parameter = parameter);
    return this;
}

auto ::ProjectZ::InGame::GameObjects::GameObjectItem::CompareTo(::System::Object* compareObject) -> int32_t {
    ::ProjectZ::InGame::GameObjects::GameObjectItem* item{};
    if ((!(((item = dynamic_cast<::ProjectZ::InGame::GameObjects::GameObjectItem*>(compareObject)) != nullptr))))
    {
        return 0;
    }
    if (((item->Parameter->get_Length() >= 3) && (this->Parameter->get_Length() >= 3)))
    {
        return (((this->Index->CompareTo(item->Index) * 4) + (::System::Prim<int32_t>::CompareTo(::System::unbox<int32_t>(this->Parameter->at(1)), ::System::unbox<int32_t>(item->Parameter->at(1))) * 2)) + ::System::Prim<int32_t>::CompareTo(::System::unbox<int32_t>(this->Parameter->at(2)), ::System::unbox<int32_t>(item->Parameter->at(2))));
    }
    return this->Index->CompareTo(item->Index);
}

// ---- ObjCastle.cs
auto ::ProjectZ::InGame::GameObjects::Identifiers::ObjCastle::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Identifiers::ObjCastle* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(2337));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Identifiers::ObjCastle::__ctor_Map_i_i_s_b(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* dungeonName, bool updatePosition) -> ::ProjectZ::InGame::GameObjects::Identifiers::ObjCastle* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    if ((!::System::String::IsNullOrEmpty(dungeonName)))
    {
        ::ProjectZ::Game1::GameManager->SetCastle(dungeonName);
    }
    return this;
}

// ---- ObjDungeon.cs
auto ::ProjectZ::InGame::GameObjects::Identifiers::ObjDungeon::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Identifiers::ObjDungeon* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(2337));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Identifiers::ObjDungeon::__ctor_Map_i_i_s_b_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* dungeonName, bool updatePosition, int32_t dungeonLevel) -> ::ProjectZ::InGame::GameObjects::Identifiers::ObjDungeon* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    if ((!::System::String::IsNullOrEmpty(dungeonName)))
    {
        ::ProjectZ::Game1::GameManager->SetDungeon(dungeonName, dungeonLevel);
    }
    if (updatePosition)
    {
        this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1696, __t1, [__t1]() -> void { __t1->Update(); }); }()))));
    }
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Identifiers::ObjDungeon::Update() -> void {
    ::Microsoft::Xna::Framework::Point playerPosition = ::Microsoft::Xna::Framework::Point((static_cast<int32_t>((::ProjectZ::InGame::Map::MapManager::ObjLink->get_PosX() - static_cast<float>((this->Map->MapOffsetX * 16)))) / 160), (static_cast<int32_t>((::ProjectZ::InGame::Map::MapManager::ObjLink->get_PosY() - static_cast<float>((this->Map->MapOffsetY * 16)))) / 128));
    ::ProjectZ::Game1::GameManager->DungeonUpdatePlayerPosition(playerPosition);
}

// ---- MBossBlaino.cs
auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossBlaino::__ctor_0() -> ::ProjectZ::InGame::GameObjects::MidBoss::MBossBlaino* {
    this->_swingOrigin = ::Microsoft::Xna::Framework::Vector2(0.0f, -10.0f);
    this->_direction = -1;
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::Blaino;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(2364));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossBlaino::__ctor_Map_i_i_s_s(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* saveKey, ::System::String* resetDoor) -> ::ProjectZ::InGame::GameObjects::MidBoss::MBossBlaino* {
    this->_swingOrigin = ::Microsoft::Xna::Framework::Vector2(0.0f, -10.0f);
    this->_direction = -1;
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::Blaino;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    if (((!::System::String::IsNullOrEmpty(saveKey)) && ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(saveKey), __S(73))))
    {
        (this->IsDead = true);
        return this;
    }
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-16, -32, 32, 32));
    (this->_saveKey = saveKey);
    (this->_resetDoor = resetDoor);
    (this->_spawnPosition = this->EntityPosition->get_Position());
    (this->_gloveSprite = ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(2365)));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(2366), false));
    this->_animator->Play_s(__S(1087));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    (this->_animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2::get_Zero()));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -7, -12, 14, 12, 8); (__t1->SimpleMovement = false); (__t1->Drag = 0.65f); (__t1->DragAir = 0.75f); (__t1->Gravity = -0.15f); (__t1->MoveCollision = ([&]() { auto __t2 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)1726, __t2, [__t2](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t2->OnMoveCollision(__a0); }); }())); (__t1->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_i_i(posX, posY))); return __t1; }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateWaiting = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t3 = this; return ::System::Delegate<void()>::Method((intptr_t)1727, __t3, [__t3]() -> void { __t3->UpdateWaiting(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateJumping = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t5 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)1728, __t4, [__t4]() -> void { __t4->UpdateJumping(); }); }())); (__t5->Init = ([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)1729, __t6, [__t6]() -> void { __t6->InitJump(); }); }())); return __t5; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t7 = this; return ::System::Delegate<void()>::Method((intptr_t)1730, __t7, [__t7]() -> void { __t7->UpdateBox(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateHit0 = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t9 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t8 = this; return ::System::Delegate<void()>::Method((intptr_t)1731, __t8, [__t8]() -> void { __t8->UpdateHit0(); }); }())); (__t9->Init = ([&]() { auto __t10 = this; return ::System::Delegate<void()>::Method((intptr_t)1732, __t10, [__t10]() -> void { __t10->InitHit(); }); }())); return __t9; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateHit1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateHit1->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(300, ([&]() { auto __t11 = this; return ::System::Delegate<void(double)>::Method((intptr_t)1733, __t11, [__t11](double __a0) -> void { __t11->TickHit1(__a0); }); }()), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->TickHit1(0.0);
            return;
        }), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateHit2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateHit2->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(400, ([&]() { auto __t12 = this; return ::System::Delegate<void(double)>::Method((intptr_t)1734, __t12, [__t12](double __a0) -> void { __t12->TickHit2(__a0); }); }()), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->TickHit2(0.0);
            return;
        }), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateHit3 = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t13 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t13->Init = ([&]() { auto __t14 = this; return ::System::Delegate<void()>::Method((intptr_t)1735, __t14, [__t14]() -> void { __t14->InitHit3(); }); }())); return __t13; }());
    stateHit3->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(350, ([&]() { auto __t15 = this; return ::System::Delegate<void(double)>::Method((intptr_t)1736, __t15, [__t15](double __a0) -> void { __t15->TickHit3(__a0); }); }()), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->TickHit3(0.0);
            return;
        }), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateHitBlocked = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateHitBlocked->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(250, static_cast<::System::Delegate<void(double)>*>(nullptr), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(2367), false);
            return;
        }), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateSwing0 = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t16 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t16->Init = ([&]() { auto __t17 = this; return ::System::Delegate<void()>::Method((intptr_t)1737, __t17, [__t17]() -> void { __t17->InitSwing0(); }); }())); return __t16; }());
    stateSwing0->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(2000, ([&]() { auto __t18 = this; return ::System::Delegate<void(double)>::Method((intptr_t)1738, __t18, [__t18](double __a0) -> void { __t18->TickSwing0(__a0); }); }()), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->TickSwing0(0.0);
            return;
        }), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateSwing1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateSwing1->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(200, static_cast<::System::Delegate<void(double)>*>(nullptr), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(2368), false);
            return;
        }), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateSwing2 = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t19 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t19->Init = ([&]() { auto __t20 = this; return ::System::Delegate<void()>::Method((intptr_t)1739, __t20, [__t20]() -> void { __t20->InitSwing2(); }); }())); return __t19; }());
    stateSwing2->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(400, ([&]() { auto __t21 = this; return ::System::Delegate<void(double)>::Method((intptr_t)1740, __t21, [__t21](double __a0) -> void { __t21->TickSwing2(__a0); }); }()), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->TickSwing2(0.0);
            return;
        }), true)));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->States->Add(__S(708), stateWaiting);
    this->_aiComponent->States->Add(__S(940), stateJumping);
    this->_aiComponent->States->Add(__S(2369), stateBox);
    this->_aiComponent->States->Add(__S(2370), stateHit0);
    this->_aiComponent->States->Add(__S(2371), stateHit1);
    this->_aiComponent->States->Add(__S(2372), stateHit2);
    this->_aiComponent->States->Add(__S(2367), stateHit3);
    this->_aiComponent->States->Add(__S(2373), stateHitBlocked);
    this->_aiComponent->States->Add(__S(2374), stateSwing0);
    this->_aiComponent->States->Add(__S(2362), stateSwing1);
    this->_aiComponent->States->Add(__S(2368), stateSwing2);
    (this->_damageState = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, this->_aiComponent, this->_sprite, this->_lives, 0, true, false, 396));
    this->_damageState->AddBossDamageState(([&]() { auto __t22 = this; return ::System::Delegate<void()>::Method((intptr_t)1741, __t22, [__t22]() -> void { __t22->OnDeath(); }); }()));
    (this->_damageState->ExplosionOffsetY = 8);
    (this->_damageState->BossHitSound = true);
    this->_aiComponent->ChangeState(__S(708), false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -7.0f, -14.0f, 0.0f, 14.0f, 14.0f, 8.0f, true);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -8.0f, -14.0f, 0.0f, 16.0f, 14.0f, 8.0f, true);
    ([&]() { auto __t23 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t24 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageFieldComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageBox, ::ProjectZ::InGame::Things::HitType::Enemy, 4))); this->AddComponent(__t23, __t24); }());
    ([&]() { auto __t25 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t26 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* { auto __t28 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableBox, ([&]() { auto __t27 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)1742, __t27, [__t27](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t27->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())); (__t28->ArrowMultiplier = true); (__t28->BombMultiplier = true); (__t28->BoomerangMultiplier = true); (__t28->MagicRodMultiplier = true); return __t28; }()))); this->AddComponent(__t25, __t26); }());
    ([&]() { auto __t29 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t30 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_pushComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(damageBox, ([&]() { auto __t31 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)1743, __t31, [__t31](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t31->OnPush(__a0, __a1); }); }())))); this->AddComponent(__t29, __t30); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_DrawFunc_i(this->_body, ([&]() { auto __t32 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)1744, __t32, [__t32](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t32->Draw(__a0); }); }()), ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowCSpriteComponent>())->__ctor(this->_sprite)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t33 = this; return ::System::Delegate<void()>::Method((intptr_t)1745, __t33, [__t33]() -> void { __t33->Update(); }); }()))));
    (this->_objGlove = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::MidBoss::MBossBlainoGlove>())->__ctor(map, this, this->EntityPosition->get_Position(), resetDoor));
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_objGlove));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossBlaino::Update() -> void {
    if ((this->_ignoreHitsCounter > 0.0))
    {
        (this->_ignoreHitsCounter -= static_cast<double>(::ProjectZ::Game1::DeltaTime));
    }
    if ((this->_attackCooldown > 0.0))
    {
        (this->_attackCooldown -= static_cast<double>(::ProjectZ::Game1::DeltaTime));
    }
    if (this->_objGlove->get_IsActive())
    {
        this->_objGlove->EntityPosition->Set_Vector2((this->EntityPosition->get_Position() + this->_gloveBodyOffset));
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossBlaino::UpdateWaiting() -> void {
    if (this->_body->IsGrounded)
    {
        ::Microsoft::Xna::Framework::Vector2 targetDirection = (this->_spawnPosition - this->EntityPosition->get_Position());
        if ((targetDirection == ::Microsoft::Xna::Framework::Vector2::get_Zero()))
        {
            (targetDirection = ::Microsoft::Xna::Framework::Vector2(-1.0f, -0.25f));
        }
        (targetDirection).Normalize();
        (this->_body->VelocityTarget = (targetDirection * 0.25f));
        ((this->_body->Velocity).Z = 1.0f);
    }
    if ((this->_body->FieldRectangle).Contains_Vector2(::ProjectZ::InGame::Map::MapManager::ObjLink->get_CenterPosition()))
    {
        ::ProjectZ::Game1::AudioManager->SetMusicFadeTransition(79, 2, 350.0f);
        (this->_attackCooldown = 2133.0);
        this->_aiComponent->ChangeState(__S(940), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossBlaino::InitJump() -> void {
    this->_animator->Play_s(__S(1087));
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossBlaino::UpdateJumping() -> void {
    this->GloveAnimationUpdate();
    if ((!this->_body->IsGrounded))
    {
        return;
    }
    ::Microsoft::Xna::Framework::Vector2 playerPosition = ::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position();
    ::Microsoft::Xna::Framework::Vector2 playerDirection = (this->EntityPosition->get_Position() - playerPosition);
    if ((::System::Math::Abs((playerDirection).X) > 8.0f))
    {
        (this->_direction = (((playerDirection).X < 0.0f) ? 1 : -1));
    }
    this->_animationComponent->set_MirroredH((this->_direction == 1));
    if (this->TryStartAttack(::Microsoft::Xna::Framework::Vector2::Distance(this->EntityPosition->get_Position(), playerPosition)))
    {
        return;
    }
    float verticalDistance = (::System::Math::Abs((this->EntityPosition->get_Y() - ::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->get_Y())) / 2.0f);
    float sinDist = ::System::MathF::Sin((static_cast<float>(::ProjectZ::Game1::TotalGameTime) / 500.0f));
    float distanceToPlayer = ((26.0f + (sinDist * 2.0f)) + verticalDistance);
    ::Microsoft::Xna::Framework::Vector2 targetPosition = ::Microsoft::Xna::Framework::Vector2((this->EntityPosition->get_X() + (static_cast<float>(this->_direction) * distanceToPlayer)), this->EntityPosition->get_Y());
    ::Microsoft::Xna::Framework::Vector2 targetDirection = (playerPosition - targetPosition);
    float distance = (targetDirection).Length();
    if ((this->_jumpFollowDelay <= 0))
    {
        float speedMultiplier = ::Microsoft::Xna::Framework::MathHelper::Clamp((distance / 12.0f), 0.25f, 1.0f);
        if ((targetDirection != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
        {
            (targetDirection).Normalize();
        }
        (this->_body->VelocityTarget = (targetDirection * speedMultiplier));
    }
    else
    {
        (this->_jumpFollowDelay--);
    }
    ((this->_body->Velocity).Z = 1.0f);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossBlaino::TryStartAttack(float distanceToPlayer) -> bool {
    if (::ProjectZ::InGame::Map::MapManager::ObjLink->IsStunned())
    {
        if ((distanceToPlayer < 44.0f))
        {
            this->BeginHaymaker();
            return true;
        }
        return false;
    }
    if (((this->_attackCooldown > 0.0) || (distanceToPlayer >= 44.0f)))
    {
        return false;
    }
    if ((this->_openingAttacks < 5))
    {
        (this->_openingAttacks++);
        this->BeginJab();
        return true;
    }
    switch (::ProjectZ::Game1::RandomNumber->Next(0, 4))
    {
    case 1:
    {
        this->BeginLunge();
        break;
    }
    case 2:
    {
        this->BeginHaymaker();
        break;
    }
    default:
    {
        this->BeginJab();
        break;
    }
    }
    return true;
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossBlaino::EndAttack() -> void {
    (this->_currentAttack = ::ProjectZ::InGame::GameObjects::MidBoss::BlainoAttack::None);
    (this->_knockoutWindow = false);
    (this->_drawGlove = false);
    this->_objGlove->set_IsActive(false);
    (this->_attackCooldown = static_cast<double>(::ProjectZ::Game1::RandomNumber->Next(800, 1801)));
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossBlaino::BeginJab() -> void {
    (this->_currentAttack = ::ProjectZ::InGame::GameObjects::MidBoss::BlainoAttack::Jab);
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    this->_objGlove->SetHitDirection(this->_direction);
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1064), true, 1.0f, 0.0f, false, 0.0f);
    this->_animator->Play_s(__S(2375));
    this->_aiComponent->ChangeState(__S(2369), false);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossBlaino::UpdateBox() -> void {
    this->GloveAnimationUpdate();
    if (this->_animator->IsPlaying)
    {
        return;
    }
    if ((::ProjectZ::Game1::RandomNumber->Next(0, 4) == 0))
    {
        this->EndAttack();
        this->_aiComponent->ChangeState(__S(940), false);
        return;
    }
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1064), true, 1.0f, 0.0f, false, 0.0f);
    this->_animator->Play_s(__S(2375));
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossBlaino::BeginLunge() -> void {
    (this->_currentAttack = ::ProjectZ::InGame::GameObjects::MidBoss::BlainoAttack::Lunge);
    this->_objGlove->SetHitDirection(this->_direction);
    this->_aiComponent->ChangeState(__S(2370), false);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossBlaino::InitHit() -> void {
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    this->_animator->Play_s(__S(2370));
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossBlaino::UpdateHit0() -> void {
    if ((!this->_animator->IsPlaying))
    {
        (this->_startPosition = this->EntityPosition->get_Position());
        (this->_targetPosition = (this->_startPosition + ::Microsoft::Xna::Framework::Vector2(static_cast<float>(((-this->_direction) * 6)), 0.0f)));
        (this->_lastPosition = ::Microsoft::Xna::Framework::Vector2::get_Zero());
        this->_objGlove->set_IsActive(true);
        this->_objGlove->SetHitDirection(this->_direction);
        (this->_drawGlove = true);
        this->_animator->Play_s(__S(2371));
        this->_aiComponent->ChangeState(__S(2371), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossBlaino::TickHit1(double time_) -> void {
    float percentage = (1.0f - static_cast<float>((time_ / 300.0)));
    this->BodyMove(percentage);
    this->SetGlovePosition(::Microsoft::Xna::Framework::Vector2(5.0f, -14.0f));
    if ((time_ == 0.0))
    {
        (this->_startPosition = this->EntityPosition->get_Position());
        (this->_targetPosition = (this->_startPosition + ::Microsoft::Xna::Framework::Vector2(static_cast<float>((this->_direction * 22)), 0.0f)));
        (this->_lastPosition = ::Microsoft::Xna::Framework::Vector2::get_Zero());
        this->TickHit2(400.0);
        this->_animator->Play_s(__S(2372));
        this->_aiComponent->ChangeState(__S(2372), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossBlaino::TickHit2(double time_) -> void {
    float percentageGlove = ::Microsoft::Xna::Framework::MathHelper::Clamp((static_cast<float>(((400.0 - time_) - 25.0)) / 125.0f), 0.0f, 1.0f);
    float sPercentageGlove = (1.0f - ::System::MathF::Cos(((percentageGlove * 3.1415927f) / 2.0f)));
    float percentage = ::Microsoft::Xna::Framework::MathHelper::Clamp((static_cast<float>(((400.0 - time_) - 75.0)) / 125.0f), 0.0f, 1.0f);
    float sPercentage = (1.0f - ::System::MathF::Cos(((percentage * 3.1415927f) / 2.0f)));
    this->BodyMove(sPercentage);
    this->SetGlovePosition(::Microsoft::Xna::Framework::Vector2::Lerp(::Microsoft::Xna::Framework::Vector2(-15.0f, -11.0f), ::Microsoft::Xna::Framework::Vector2(-31.0f, -11.0f), sPercentageGlove));
    if ((time_ == 0.0))
    {
        this->_aiComponent->ChangeState(__S(2367), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossBlaino::InitHit3() -> void {
    (this->_gloveStartPosition = this->_glovePosition);
    (this->_gloveTargetPosition = ::Microsoft::Xna::Framework::Vector2(-15.0f, -11.0f));
    (this->_startPosition = this->EntityPosition->get_Position());
    (this->_targetPosition = (this->_startPosition + ::Microsoft::Xna::Framework::Vector2(static_cast<float>(((-this->_direction) * 34)), 0.0f)));
    (this->_lastPosition = ::Microsoft::Xna::Framework::Vector2::get_Zero());
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossBlaino::TickHit3(double time_) -> void {
    float percentage = (1.0f - static_cast<float>((time_ / 350.0)));
    this->BodyMove(::System::MathF::Sin(((percentage * 3.1415927f) / 2.0f)));
    this->SetGlovePosition(::Microsoft::Xna::Framework::Vector2::Lerp(this->_gloveStartPosition, this->_gloveTargetPosition, percentage));
    if ((time_ == 0.0))
    {
        this->EndAttack();
        this->_aiComponent->ChangeState(__S(940), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossBlaino::BeginHaymaker() -> void {
    (this->_currentAttack = ::ProjectZ::InGame::GameObjects::MidBoss::BlainoAttack::Haymaker);
    this->_aiComponent->ChangeState(__S(2374), false);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossBlaino::InitSwing0() -> void {
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_startPosition = this->EntityPosition->get_Position());
    (this->_targetPosition = (this->_startPosition + ::Microsoft::Xna::Framework::Vector2(static_cast<float>(((-this->_direction) * 23)), 0.0f)));
    (this->_lastPosition = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    this->_objGlove->set_IsActive(true);
    this->_objGlove->SetHitDirection(this->_direction);
    (this->_drawGlove = true);
    this->_animator->Play_s(__S(2371));
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(2376), true, 1.0f, 0.0f, false, 0.0f);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossBlaino::TickSwing0(double counter) -> void {
    float percentage = (((static_cast<float>((2000.0 - counter)) / 110.0f) + 1.5707964f) - ::System::MathF::Asin(0.75f));
    bool finishedSwing = false;
    if (((::System::fmod_(this->_lastSwingRotation, 3.1415927f) > ::System::fmod_(percentage, 3.1415927f)) && ((percentage / 3.1415927f) >= 5.0f)))
    {
        (percentage = 3.1415927f);
        (finishedSwing = true);
    }
    float movePercentage = ::Microsoft::Xna::Framework::MathHelper::Clamp(static_cast<float>(((2000.0 - counter) / 750.0)), 0.0f, 1.0f);
    this->BodyMove(::System::MathF::Sin(((movePercentage * 3.1415927f) / 2.0f)));
    ::Microsoft::Xna::Framework::Vector2 offset = ::Microsoft::Xna::Framework::Vector2(((2.0f - (::System::MathF::Cos(percentage) * 4.0f)) + (::System::MathF::Sin(percentage) * 2.0f)), (-6.0f + (::System::MathF::Sin(percentage) * 8.0f)));
    this->SetGlovePosition((::Microsoft::Xna::Framework::Vector2(5.0f, -14.0f) + offset));
    if (((counter == 0.0) || finishedSwing))
    {
        this->_aiComponent->ChangeState(__S(2362), false);
    }
    (this->_lastSwingRotation = percentage);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossBlaino::InitSwing2() -> void {
    (this->_knockoutWindow = true);
    (this->_startPosition = this->EntityPosition->get_Position());
    (this->_targetPosition = (this->_startPosition + ::Microsoft::Xna::Framework::Vector2(static_cast<float>((this->_direction * 36)), 0.0f)));
    (this->_lastPosition = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    ::Microsoft::Xna::Framework::Vector2 originDirection = (::Microsoft::Xna::Framework::Vector2(((this->_glovePosition).X + 5.5f), ((this->_glovePosition).Y + 5.5f)) - this->_swingOrigin);
    (this->_swingStartDistance = (originDirection).Length());
    (this->_swingStartRotation = ::System::MathF::Atan2((originDirection).Y, (originDirection).X));
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossBlaino::TickSwing2(double counter) -> void {
    float percentage = ::Microsoft::Xna::Framework::MathHelper::Clamp(static_cast<float>(((400.0 - counter) / 325.0)), 0.0f, 1.0f);
    float newRotation = ::Microsoft::Xna::Framework::MathHelper::Lerp(this->_swingStartRotation, (this->_swingStartRotation + 3.75f), percentage);
    this->BodyMove(::System::MathF::Sin(((percentage * 3.1415927f) / 2.0f)));
    this->SetGlovePosition((::Microsoft::Xna::Framework::Vector2(((this->_swingOrigin).X - 5.5f), ((this->_swingOrigin).Y - 5.5f)) + (::Microsoft::Xna::Framework::Vector2(::System::MathF::Cos(newRotation), ::System::MathF::Sin(newRotation)) * this->_swingStartDistance)));
    if ((newRotation > (this->_swingStartRotation + 1.85f)))
    {
        this->_animator->Play_s(__S(2372));
    }
    if ((counter == 0.0))
    {
        this->EndAttack();
        this->_aiComponent->ChangeState(__S(940), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossBlaino::BodyMove(float percentage) -> void {
    if ((this->_lastPosition != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
    {
        ::Microsoft::Xna::Framework::Vector2 positionOffset = (this->EntityPosition->get_Position() - this->_lastPosition);
        (this->_startPosition += positionOffset);
        (this->_targetPosition += positionOffset);
    }
    ::Microsoft::Xna::Framework::Vector2 targetPosition = ::Microsoft::Xna::Framework::Vector2::Lerp(this->_startPosition, this->_targetPosition, percentage);
    ((targetPosition).X = ::Microsoft::Xna::Framework::MathHelper::Clamp((targetPosition).X, ((this->_body->FieldRectangle).X + 7.0f), ((this->_body->FieldRectangle).get_Right() - 7.0f)));
    this->EntityPosition->Set_Vector2(targetPosition);
    (this->_lastPosition = targetPosition);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossBlaino::SetGlovePosition(::Microsoft::Xna::Framework::Vector2 newPosition) -> void {
    (this->_glovePosition = newPosition);
    ::Microsoft::Xna::Framework::Vector2 world = ::Microsoft::Xna::Framework::Vector2(((this->EntityPosition->get_X() + ((this->_glovePosition).X * static_cast<float>((-this->_direction)))) - static_cast<float>(((this->_direction == 1) ? 11 : 0))), ((this->EntityPosition->get_Y() - this->EntityPosition->Z) + (this->_glovePosition).Y));
    (this->_gloveBodyOffset = (world - this->EntityPosition->get_Position()));
    this->_objGlove->EntityPosition->Set_Vector2(world);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossBlaino::GloveAnimationUpdate() -> void {
    if ((this->_animator->CollisionRectangle != ::Microsoft::Xna::Framework::Rectangle::get_Empty()))
    {
        this->_objGlove->set_IsActive(true);
        ::Microsoft::Xna::Framework::Vector2 world = (this->EntityPosition->get_Position() + ::Microsoft::Xna::Framework::Vector2(static_cast<float>((((this->_animator->CollisionRectangle).X * (-this->_direction)) - ((this->_direction == 1) ? 11 : 0))), static_cast<float>((this->_animator->CollisionRectangle).Y)));
        (this->_gloveBodyOffset = (world - this->EntityPosition->get_Position()));
        this->_objGlove->EntityPosition->Set_Vector2(world);
    }
    else
    {
        this->_objGlove->set_IsActive(false);
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossBlaino::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    this->_sprite->Draw(spriteBatch);
    if (this->_drawGlove)
    {
        ::ProjectZ::InGame::Graphics::DrawHelper::DrawNormalized_SpriteBatch_DictAtlasEntry_Vector2_Color(spriteBatch, this->_gloveSprite, ::Microsoft::Xna::Framework::Vector2(((this->EntityPosition->get_X() + ((this->_glovePosition).X * static_cast<float>((-this->_direction)))) - static_cast<float>(((this->_direction == 1) ? 11 : 0))), ((this->EntityPosition->get_Y() - this->EntityPosition->Z) + (this->_glovePosition).Y)), ::Microsoft::Xna::Framework::Color::get_White());
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossBlaino::OnMoveCollision(::ProjectZ::InGame::Things::Values_BodyCollision collision) -> void {
    if ((((collision & ::ProjectZ::InGame::Things::Values_BodyCollision::Horizontal) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)) && ::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(940))))
    {
        (this->_direction = (-this->_direction));
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossBlaino::IsInvulnerable() -> bool {
    return ((((this->_ignoreHitsCounter > 0.0) || this->_damageState->IsInDamageState()) || ::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(677))) || ::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(958)));
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossBlaino::PlayerFacingAway() -> bool {
    return (((this->_direction == -1) && (::ProjectZ::InGame::Map::MapManager::ObjLink->Direction == 2)) || ((this->_direction == 1) && (::ProjectZ::InGame::Map::MapManager::ObjLink->Direction == 0)));
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossBlaino::GloveParried(::Microsoft::Xna::Framework::Vector2 direction) -> void {
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(194), true, 1.0f, 0.0f, false, 0.0f);
    ::Microsoft::Xna::Framework::Vector2 awayFromBlaino = (::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->get_Position() - this->EntityPosition->get_Position());
    if ((awayFromBlaino != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
    {
        (awayFromBlaino).Normalize();
    }
    else
    {
        (awayFromBlaino = ::Microsoft::Xna::Framework::Vector2(static_cast<float>(this->_direction), 0.0f));
    }
    if (((this->_currentAttack == ::ProjectZ::InGame::GameObjects::MidBoss::BlainoAttack::Haymaker) && this->_knockoutWindow))
    {
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1006), true, 1.0f, 0.0f, false, 0.0f);
        ::ProjectZ::InGame::Map::MapManager::ObjLink->Knockout(::Microsoft::Xna::Framework::Vector2((static_cast<float>(this->_direction) * 0.75f), -1.0f), this->_resetDoor);
        return;
    }
    float pushStrength = float{};
    switch (this->_currentAttack)
    {
    case ::ProjectZ::InGame::GameObjects::MidBoss::BlainoAttack::Jab:
    {
        (this->_ignoreHitsCounter = 267.0);
        (pushStrength = 2.5f);
        break;
    }
    case ::ProjectZ::InGame::GameObjects::MidBoss::BlainoAttack::Lunge:
    {
        (this->_ignoreHitsCounter = 533.0);
        (pushStrength = 2.5f);
        break;
    }
    default:
    {
        (this->_ignoreHitsCounter = 133.0);
        (pushStrength = 1.5f);
        break;
    }
    }
    (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Body()->Velocity += ::Microsoft::Xna::Framework::Vector3(((awayFromBlaino).X * pushStrength), ((awayFromBlaino).Y * pushStrength), 0.0f));
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    ((this->_body->Velocity).X -= ((awayFromBlaino).X * 4.0f));
    ((this->_body->Velocity).Y -= ((awayFromBlaino).Y * 4.0f));
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossBlaino::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType pushType) -> bool {
    if ((pushType == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact))
    {
        (this->_jumpFollowDelay = 2);
        float mult = 2.25f;
        (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3(((direction).X * mult), ((direction).Y * mult), (this->_body->Velocity).Z));
        (this->_body->VelocityTarget = (direction * 0.125f));
    }
    return true;
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossBlaino::NoHitKnockback(::Microsoft::Xna::Framework::Vector2 direction) -> void {
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    ((this->_body->Velocity).X += ((direction).X * 4.0f));
    ((this->_body->Velocity).Y += ((direction).Y * 4.0f));
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(194), true, 1.0f, 0.0f, false, 0.0f);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossBlaino::GlovePush(::Microsoft::Xna::Framework::Vector2 direction) -> void {
    this->_objGlove->set_IsActive(false);
    this->_aiComponent->ChangeState(__S(2373), false);
    (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3((direction).X, (direction).Y, (this->_body->Velocity).Z));
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossBlaino::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if (this->IsInvulnerable())
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    if ((((hitType == ::ProjectZ::InGame::Things::HitType::Bomb) || (hitType == ::ProjectZ::InGame::Things::HitType::Bow)) || (hitType == ::ProjectZ::InGame::Things::HitType::MagicRod)))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::Enemy;
    }
    if (((hitType & ::ProjectZ::InGame::Things::HitType::SwordSpin) == static_cast<::ProjectZ::InGame::Things::HitType>(0)))
    {
        int32_t hitDir = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::GetDirection(direction, 3.926991f);
        if ((((hitDir == 2) && (this->_direction == -1)) || ((hitDir == 0) && (this->_direction == 1))))
        {
            this->NoHitKnockback(direction);
            (this->_ignoreHitsCounter = 133.0);
            return ::ProjectZ::InGame::Things::Values_HitCollision::Blocking;
        }
    }
    (this->_body->DragAir = 0.75f);
    this->_damageState->OnHit(gameObject, direction, hitType, damage, pieceOfPower);
    if ((this->_damageState->CurrentLives <= 0))
    {
        this->_objGlove->OnDeath();
        (this->_damageFieldComponent->IsActive = false);
        (this->_hitComponent->IsActive = false);
        (this->_pushComponent->IsActive = false);
        (this->_animator->IsPlaying = false);
        (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
        this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_objGlove));
    }
    return ::ProjectZ::InGame::Things::Values_HitCollision::Enemy;
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossBlaino::OnDeath() -> void {
    if ((!::System::String::IsNullOrEmpty(this->_saveKey)))
    {
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_saveKey, __S(73));
    }
    ::ProjectZ::Game1::AudioManager->SetMusicFadeTransition(-1, 2, 350.0f);
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(197), true, 1.0f, 0.0f, false, 0.0f);
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonFairy>())->__ctor_Map_i_i_i_s(this->Map, static_cast<int32_t>(this->EntityPosition->get_X()), static_cast<int32_t>(this->EntityPosition->get_Y()), 8, static_cast<::System::String*>(nullptr))));
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossBlaino::get_DamageState() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState* {
    return this->_damageState;
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossBlaino::get_AiComponent() -> ::ProjectZ::InGame::GameObjects::Base::Components::AiComponent* {
    return this->_aiComponent;
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossBlaino::get_CurrentAttack() -> ::ProjectZ::InGame::GameObjects::MidBoss::BlainoAttack {
    return this->_currentAttack;
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossBlaino::get_KnockoutWindow() -> bool {
    return this->_knockoutWindow;
}

// ---- ObjOwl.cs
auto ::ProjectZ::InGame::GameObjects::NPCs::ObjOwl::__ctor_0() -> ::ProjectZ::InGame::GameObjects::NPCs::ObjOwl* {
    this->_landingCurve = (::System::gc_alloc<::ProjectZ::InGame::Graphics::CubicBezier>())->__ctor(100, ::Microsoft::Xna::Framework::Vector2(0.35f, 1.0f), ::Microsoft::Xna::Framework::Vector2(0.8f, 1.0f));
    this->_leavingCurve = (::System::gc_alloc<::ProjectZ::InGame::Graphics::CubicBezier>())->__ctor(100, ::Microsoft::Xna::Framework::Vector2(0.25f, 0.04f), ::Microsoft::Xna::Framework::Vector2(0.35f, 0.11f));
    this->_enterTime = 2000;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1507));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjOwl::__ctor_Map_i_i_s_Rectangle_b_s_i_b(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* keyCondition, ::Microsoft::Xna::Framework::Rectangle triggerRectangle, bool hoverMode, ::System::String* strKey, int32_t mode, bool noIntro) -> ::ProjectZ::InGame::GameObjects::NPCs::ObjOwl* {
    this->_landingCurve = (::System::gc_alloc<::ProjectZ::InGame::Graphics::CubicBezier>())->__ctor(100, ::Microsoft::Xna::Framework::Vector2(0.35f, 1.0f), ::Microsoft::Xna::Framework::Vector2(0.8f, 1.0f));
    this->_leavingCurve = (::System::gc_alloc<::ProjectZ::InGame::Graphics::CubicBezier>())->__ctor(100, ::Microsoft::Xna::Framework::Vector2(0.25f, 0.04f), ::Microsoft::Xna::Framework::Vector2(0.35f, 0.11f));
    this->_enterTime = 2000;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->FreezePersist = true);
    this->set_IsVisible(false);
    (this->_strKey = strKey);
    (this->_keyCondition = keyCondition);
    (this->_hoverMode = hoverMode);
    (this->_mode = mode);
    (this->_noIntro = noIntro);
    (this->originX = (posX + 8));
    (this->originY = (posY + 16));
    (this->_owlPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f((this->_startPosition).X, (this->_startPosition).Y, (this->_startPosition).Z));
    ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->_owlPosition, -6, -8, 12, 8, 8); (__t1->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_i_i(posX, posY))); (__t1->FieldLocked = false); (__t1->IgnoresZ = true); return __t1; }());
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(2733), false));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->_owlPosition));
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2::get_Zero());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateWait = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t2 = this; return ::System::Delegate<void()>::Method((intptr_t)2204, __t2, [__t2]() -> void { __t2->UpdateWait(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateEnter = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t4 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t3 = this; return ::System::Delegate<void()>::Method((intptr_t)2205, __t3, [__t3]() -> void { __t3->UpdateEnter(); }); }())); (__t4->Init = ([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)2206, __t5, [__t5]() -> void { __t5->InitEnter(); }); }())); return __t4; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateTalk = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t7 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)2207, __t6, [__t6]() -> void { __t6->UpdateTalk(); }); }())); (__t7->Init = ([&]() { auto __t8 = this; return ::System::Delegate<void()>::Method((intptr_t)2208, __t8, [__t8]() -> void { __t8->InitTalking(); }); }())); return __t7; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateTalked = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t9 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t9->Init = ([&]() { auto __t10 = this; return ::System::Delegate<void()>::Method((intptr_t)2209, __t10, [__t10]() -> void { __t10->InitTalked(); }); }())); return __t9; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateLeave = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t12 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t11 = this; return ::System::Delegate<void()>::Method((intptr_t)2210, __t11, [__t11]() -> void { __t11->UpdateLeave(); }); }())); (__t12->Init = ([&]() { auto __t13 = this; return ::System::Delegate<void()>::Method((intptr_t)2211, __t13, [__t13]() -> void { __t13->InitLeave(); }); }())); return __t12; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateSit = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t14 = this; return ::System::Delegate<void()>::Method((intptr_t)2212, __t14, [__t14]() -> void { __t14->UpdateSit(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateFadeout = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t16 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t15 = this; return ::System::Delegate<void()>::Method((intptr_t)2213, __t15, [__t15]() -> void { __t15->UpdateFadeout(); }); }())); (__t16->Init = ([&]() { auto __t17 = this; return ::System::Delegate<void()>::Method((intptr_t)2214, __t17, [__t17]() -> void { __t17->InitFadeout(); }); }())); return __t16; }());
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->States->Add(__S(1018), stateWait);
    this->_aiComponent->States->Add(__S(2734), stateEnter);
    this->_aiComponent->States->Add(__S(2599), stateTalk);
    this->_aiComponent->States->Add(__S(2735), stateTalked);
    this->_aiComponent->States->Add(__S(733), stateLeave);
    this->_aiComponent->States->Add(__S(273), stateSit);
    this->_aiComponent->States->Add(__S(2440), stateFadeout);
    this->_aiComponent->ChangeState(__S(1018), false);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    ([&]() { auto __t18 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index; auto __t19 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_drawComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(body, this->_sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer))); this->AddComponent(__t18, __t19); }());
    ([&]() { auto __t20 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index; auto __t21 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_drawShadowComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent* { auto __t22 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent>())->__ctor(body, this->_sprite); (__t22->OffsetY = 0); return __t22; }()))); this->AddComponent(__t20, __t21); }());
    ::Microsoft::Xna::Framework::Rectangle enterRectangle = ::Microsoft::Xna::Framework::Rectangle(((posX + 8) + (triggerRectangle).X), ((posY + 8) + (triggerRectangle).Y), (triggerRectangle).Width, (triggerRectangle).Height);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::ObjectCollisionComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::ObjectCollisionComponent>())->__ctor_Rectangle_ObjectCollisionTemplate(enterRectangle, ([&]() { auto __t23 = this; return ::System::Delegate<void(::ProjectZ::InGame::GameObjects::Base::GameObject*)>::Method((intptr_t)2215, __t23, [__t23](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0) -> void { __t23->OnCollision(__a0); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t24 = this; return ::System::Delegate<void()>::Method((intptr_t)2216, __t24, [__t24]() -> void { __t24->UpdateSpriteShadow(); }); }()))));
    this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    (this->_sprite->Color = ::Microsoft::Xna::Framework::Color::get_Transparent());
    (this->_drawComponent->IsActive = false);
    (this->_drawShadowComponent->IsActive = false);
    if ((mode == 2))
    {
        if (::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s_s(this->_keyCondition, __S(7)), __S(73)))
        {
            (this->IsDead = true);
            return this;
        }
        (this->_isAlive = true);
        (this->_sitMode = true);
    }
    else
    {
        this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent>())->__ctor_KeyChangeTemplate(([&]() { auto __t25 = this; return ::System::Delegate<void()>::Method((intptr_t)2217, __t25, [__t25]() -> void { __t25->KeyChanged(); }); }()))));
        if ((!::System::String::IsNullOrEmpty(this->_keyCondition)))
        {
            this->KeyChanged();
        }
    }
    return this;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjOwl::PlaceOwlWaiting() -> void {
    (this->_landPosition = ::Microsoft::Xna::Framework::Vector3(static_cast<float>(this->originX), static_cast<float>(this->originY), 0.0f));
    (this->_leavePosition = ((this->_hoverMode || (this->_mode == 2)) ? ::Microsoft::Xna::Framework::Vector3(static_cast<float>(this->originX), static_cast<float>((this->originY - 64)), 64.0f) : ::Microsoft::Xna::Framework::Vector3(static_cast<float>((this->originX + 64)), static_cast<float>((this->originY - 64)), 64.0f)));
    this->_owlPosition->Set_Vector3(this->_landPosition);
    this->_animator->Play_s(__S(96));
    (this->_sprite->Color = ::Microsoft::Xna::Framework::Color::get_White());
    (this->_drawComponent->IsActive = true);
    this->set_IsVisible(true);
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjOwl::KeyChanged() -> void {
    ::System::String* value = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s_s(this->_strKey, __S(7));
    (this->_isAlive = ::System::String::op_Equality(value, this->_keyCondition));
    if ((this->_isAlive && this->_noIntro))
    {
        this->PlaceOwlWaiting();
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjOwl::OnCollision(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject) -> void {
    if (((!this->_wasTriggered) && this->_isAlive))
    {
        (this->_triggerCollided = true);
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjOwl::UpdateSpriteShadow() -> void {
    if ((static_cast<::System::Object*>(this->_spriteShadow) == static_cast<::System::Object*>(nullptr)))
    {
        (this->_spriteShadow = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow>())->__ctor_Map_f_f_i_s(this->Map, ((this->_owlPosition->get_Position()).X - 8.0f), ((this->_owlPosition->get_Position()).Y - 14.0f), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(924)));
    }
    this->_spriteShadow->UpdateVisibility(((!::ProjectZ::InGame::Things::GameSettings::EnableShadows) && this->get_IsVisible()));
    if (((!::ProjectZ::InGame::Things::GameSettings::EnableShadows) && (static_cast<::System::Object*>(this->_spriteShadow) != static_cast<::System::Object*>(nullptr))))
    {
        this->_spriteShadow->EntityPosition->Set_CPosition((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(((this->_owlPosition->get_Position()).X - 8.0f), ((this->_owlPosition->get_Position()).Y - 14.0f), 0.0f));
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjOwl::UpdateSit() -> void {
    ::Microsoft::Xna::Framework::Vector2 playerDirection = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - this->_owlPosition->get_Position());
    if ((((playerDirection).Length() < 64.0f) && ::ProjectZ::InGame::Map::MapManager::ObjLink->IsGrounded()))
    {
        ::ProjectZ::Game1::AudioManager->SetMusic(33, 2, true);
        (this->_leavePosition = ::Microsoft::Xna::Framework::Vector3(static_cast<float>(this->originX), static_cast<float>((this->originY - 90)), 90.0f));
        this->_aiComponent->ChangeState(__S(2599), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjOwl::UpdateWait() -> void {
    if (((this->_triggerCollided && (!::ProjectZ::InGame::Map::MapManager::ObjLink->IsRailJumping())) && (!::ProjectZ::InGame::Map::MapManager::ObjLink->IsTransitioning)))
    {
        this->_aiComponent->ChangeState(__S(2734), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjOwl::InitEnter() -> void {
    this->set_IsVisible(true);
    if (this->_wasTriggered)
    {
        return;
    }
    int32_t offsetX = (((this->_mode == 2) || this->_hoverMode) ? 0 : 64);
    ::System::String* animation = (this->_hoverMode ? __S(2736) : __S(1086));
    this->_animator->Play_s(animation);
    (this->_startPosition = ::Microsoft::Xna::Framework::Vector3(static_cast<float>((this->originX - offsetX)), static_cast<float>((this->originY - 64)), 64.0f));
    (this->_landPosition = ::Microsoft::Xna::Framework::Vector3(static_cast<float>(this->originX), static_cast<float>(this->originY), 0.0f));
    (this->_leavePosition = ::Microsoft::Xna::Framework::Vector3(static_cast<float>((this->originX + offsetX)), static_cast<float>((this->originY - 64)), 64.0f));
    (this->_airCount = 0.0f);
    (this->_flySoundCount = 0.0f);
    if ((::ProjectZ::Game1::AudioManager->GetCurrentMusic() != 88))
    {
        ::ProjectZ::Game1::AudioManager->SetMusic(33, 2, true);
    }
    ::ProjectZ::InGame::GameObjects::ObjLink* Link = ::ProjectZ::InGame::Map::MapManager::ObjLink;
    if (Link->IsFlying())
    {
        Link->ReleaseCarriedObject();
    }
    if ((Link->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::FinalStand))
    {
        Link->Animation->Play_s(::System::String::Concat(__S(1132), ::System::ToStr(Link->Direction)));
        (Link->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle);
    }
    (Link->EntityPosition->Z = 0.0f);
    if ((!::System::String::op_Equality(this->_keyCondition, __S(1508)) && !::System::String::op_Equality(this->_keyCondition, __S(212))))
    {
        Link->FreezeAnimations(true);
        Link->DisableInventory(true);
    }
    Link->FreezePlayer();
    (this->_wasTriggered = true);
    (this->_drawComponent->IsActive = true);
    if ((!this->_hoverMode))
    {
        (this->_drawShadowComponent->IsActive = true);
    }
    if ((this->_isAlive && this->_noIntro))
    {
        this->_owlPosition->Set_Vector3(this->_landPosition);
        this->_animator->Play_s((this->_hoverMode ? __S(2736) : __S(96)));
        (this->_sprite->Color = ::Microsoft::Xna::Framework::Color::get_White());
        this->_aiComponent->ChangeState(__S(2599), false);
        return;
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjOwl::UpdateEnter() -> void {
    ::ProjectZ::InGame::Map::MapManager::ObjLink->FreezePlayer();
    (this->_airCount += ::ProjectZ::Game1::DeltaTime);
    (this->_flySoundCount -= ::ProjectZ::Game1::DeltaTime);
    if ((this->_flySoundCount < 0.0f))
    {
        (this->_flySoundCount = 500.0f);
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1127), false, 1.0f, 0.0f, false, 0.0f);
    }
    if ((this->_airCount > static_cast<float>(this->_enterTime)))
    {
        (this->_airCount = static_cast<float>(this->_enterTime));
    }
    float time_ = (this->_airCount / static_cast<float>(this->_enterTime));
    if ((this->_airCount < static_cast<float>(this->_enterTime)))
    {
        ::Microsoft::Xna::Framework::Vector3 currentPosition = ::Microsoft::Xna::Framework::Vector3::Lerp(this->_startPosition, this->_landPosition, this->_landingCurve->EvaluateX(time_));
        this->_owlPosition->Set_Vector3(currentPosition);
        if (((!this->_hoverMode) && (static_cast<double>(time_) > 0.9)))
        {
            this->_animator->Play_s(__S(96));
        }
    }
    else
    {
        if ((!this->_hoverMode))
        {
            this->_animator->Play_s(__S(96));
        }
        this->_owlPosition->Set_Vector3(this->_landPosition);
        this->_aiComponent->ChangeState(__S(2599), false);
    }
    if ((this->_airCount > static_cast<float>((this->_enterTime - 1000))))
    {
        ::Microsoft::Xna::Framework::Vector2 playerDir = (this->_owlPosition->get_Position() - ::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position());
        (::ProjectZ::InGame::Map::MapManager::ObjLink->Direction = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::GetDirection(playerDir, 3.926991f));
    }
    if ((time_ <= 0.1f))
    {
        (this->_sprite->Color = (::Microsoft::Xna::Framework::Color::get_White() * (time_ / 0.1f)));
    }
    else
    {
        (this->_sprite->Color = ::Microsoft::Xna::Framework::Color::get_White());
    }
    (::ProjectZ::Game1::GameManager->InGameOverlay->DisableInventoryToggle = true);
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjOwl::InitTalking() -> void {
    (this->_hoverCounter = 0.0);
    if (this->_sitMode)
    {
        ::ProjectZ::Game1::GameManager->StartDialogPath(this->_keyCondition);
    }
    else
    {
        ::ProjectZ::Game1::GameManager->StartDialogPath(this->_strKey);
    }
    (::ProjectZ::Game1::GameManager->InGameOverlay->TextboxOverlay->OwlMode = true);
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjOwl::UpdateTalk() -> void {
    ::ProjectZ::InGame::Map::MapManager::ObjLink->FreezePlayer();
    if (this->_hoverMode)
    {
        (this->_hoverCounter += static_cast<double>(::ProjectZ::Game1::DeltaTime));
        ::Microsoft::Xna::Framework::Vector3 hoverPosition = this->_landPosition;
        ((hoverPosition).Y -= ((::System::MathF::Sin(((((this->GetHoverState((static_cast<float>(this->_hoverCounter) / 1000.0f), 0.0f) - 0.0f) * 3.1415927f) * 2.0f) - 1.5707964f)) * 3.0f) + 3.0f));
        this->_owlPosition->Set_Vector3(hoverPosition);
    }
    if ((!::ProjectZ::Game1::GameManager->InGameOverlay->TextboxOverlay->IsOpen))
    {
        if (this->_hoverMode)
        {
            this->_aiComponent->ChangeState(__S(2440), false);
        }
        else
        {
            this->_aiComponent->ChangeState((((this->_mode == 0) || (this->_mode == 2)) ? __S(733) : __S(2735)), false);
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjOwl::InitFadeout() -> void {
    (this->_airCount = 0.0f);
    ::ProjectZ::Game1::AudioManager->SetMusic(-1, 2, true);
    ::ProjectZ::InGame::Map::MapManager::ObjLink->FreezeAnimations(false);
    ::ProjectZ::InGame::Map::MapManager::ObjLink->DisableInventory(false);
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(2592), true, 1.0f, 0.0f, false, 0.0f);
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjOwl::UpdateFadeout() -> void {
    (this->_airCount += ::ProjectZ::Game1::DeltaTime);
    (this->_hoverCounter += static_cast<double>(::ProjectZ::Game1::DeltaTime));
    ::Microsoft::Xna::Framework::Vector3 hoverPosition = this->_landPosition;
    ((hoverPosition).Y -= ((::System::MathF::Sin(((((this->GetHoverState((static_cast<float>(this->_hoverCounter) / 1000.0f), 0.0f) - 0.0f) * 3.1415927f) * 2.0f) - 1.5707964f)) * 3.0f) + 3.0f));
    this->_owlPosition->Set_Vector3(hoverPosition);
    float fadeTime = 2000.0f;
    float time_ = (this->_airCount / fadeTime);
    if ((time_ >= 1.0f))
    {
        this->set_IsVisible(false);
        if ((static_cast<::System::Object*>(this->_spriteShadow) != static_cast<::System::Object*>(nullptr)))
        {
            this->_spriteShadow->Destroy();
        }
        this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    }
    else
    {
        (this->_sprite->Color = (::Microsoft::Xna::Framework::Color::get_White() * (1.0f - time_)));
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjOwl::GetHoverState(float _hoverCounter, float startPercentage) -> float {
    float gradient = 0.9f;
    float timeX = (0.5f * gradient);
    (_hoverCounter += (startPercentage * gradient));
    (_hoverCounter = ((float)::System::fmod_(_hoverCounter, 1.0f)));
    if ((_hoverCounter < timeX))
    {
        return (_hoverCounter / gradient);
    }
    else
    {
        return ((timeX / gradient) + (((1.0f - (timeX / gradient)) * (_hoverCounter - timeX)) / (1.0f - timeX)));
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjOwl::InitLeave() -> void {
    (this->_airCount = 0.0f);
    ((this->_landPosition).X = this->_owlPosition->get_X());
    ((this->_landPosition).Y = this->_owlPosition->get_Y());
    if ((!this->_hoverMode))
    {
        this->_animator->Play_s(__S(1086));
        (this->_animator->SpeedMultiplier = 1.5f);
    }
    ::ProjectZ::Game1::AudioManager->SetMusic(-1, 2, true);
    ::ProjectZ::InGame::Map::MapManager::ObjLink->FreezeAnimations(false);
    ::ProjectZ::InGame::Map::MapManager::ObjLink->DisableInventory(false);
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjOwl::UpdateLeave() -> void {
    (this->_flySoundCount -= ::ProjectZ::Game1::DeltaTime);
    if ((this->_flySoundCount < 0.0f))
    {
        (this->_flySoundCount = 175.0f);
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1445), true, 1.0f, 0.0f, false, 0.0f);
    }
    (this->_airCount += ::ProjectZ::Game1::DeltaTime);
    if ((this->_airCount > static_cast<float>(this->_enterTime)))
    {
        (this->_airCount = static_cast<float>(this->_enterTime));
    }
    float time_ = (this->_airCount / static_cast<float>(this->_enterTime));
    if ((this->_airCount < static_cast<float>(this->_enterTime)))
    {
        ::Microsoft::Xna::Framework::Vector3 currentPosition = ::Microsoft::Xna::Framework::Vector3::Lerp(this->_landPosition, this->_leavePosition, this->_leavingCurve->EvaluateX(time_));
        this->_owlPosition->Set_Vector3(currentPosition);
    }
    else
    {
        this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    }
    if ((time_ >= 0.9f))
    {
        this->set_IsVisible(false);
        this->_spriteShadow->Destroy();
        (this->_sprite->Color = (::Microsoft::Xna::Framework::Color::get_White() * ((1.0f - time_) / 0.1f)));
    }
    else
    {
        (this->_sprite->Color = ::Microsoft::Xna::Framework::Color::get_White());
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjOwl::InitTalked() -> void {
    ::ProjectZ::Game1::AudioManager->SetMusic(-1, 2, true);
}

// ---- ObjChest.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjChest::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Things::ObjChest* {
    this->_isActive = true;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1478));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjChest::__ctor_Map_i_i_s_s_s_i_b(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* itemName, ::System::String* itemBounding, ::System::String* itemKey, int32_t spriteType, bool hitMode) -> ::ProjectZ::InGame::GameObjects::Things::ObjChest* {
    this->_isActive = true;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->FreezePersist = true);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>((posY + 13)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(0, -13, 16, 16));
    (this->_itemName = itemName);
    (this->_locationBound = itemBounding);
    (this->ItemKey = itemKey);
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown* openingTrigger = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(300, ([&]() { auto __t1 = this; return ::System::Delegate<void(double)>::Method((intptr_t)1486, __t1, [__t1](double __a0) -> void { __t1->OpeningTick(__a0); }); }()), ([&]() { auto __t2 = this; return ::System::Delegate<void()>::Method((intptr_t)1487, __t2, [__t2]() -> void { __t2->OpeningEnd(); }); }()), true);
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown* fadingTrigger = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(175, ([&]() { auto __t3 = this; return ::System::Delegate<void(double)>::Method((intptr_t)1488, __t3, [__t3](double __a0) -> void { __t3->FadeTick(__a0); }); }()), ([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)1489, __t4, [__t4]() -> void { __t4->FadeEnd(); }); }()), true);
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->States->Add(__S(1020), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0());
    ([&]() { auto __t5 = this->_aiComponent->States; auto __t6 = __S(1479); auto __t7 = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t8 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t8->Init = ([&]() { auto __t9 = this; return ::System::Delegate<void()>::Method((intptr_t)1490, __t9, [__t9]() -> void { __t9->InitOpen(); }); }())); auto __t10 = __t8->Trigger; __t10->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>(openingTrigger)); return __t8; }()); __t5->Add(__t6, __t7); }());
    ([&]() { auto __t11 = this->_aiComponent->States; auto __t12 = __S(1395); auto __t13 = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t14 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t14->Init = ([&]() { auto __t15 = this; return ::System::Delegate<void()>::Method((intptr_t)1490, __t15, [__t15]() -> void { __t15->InitOpen(); }); }())); return __t14; }()); __t11->Add(__t12, __t13); }());
    this->_aiComponent->States->Add(__S(1480), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t16 = this; return ::System::Delegate<void()>::Method((intptr_t)1491, __t16, [__t16]() -> void { __t16->UpdateTextBox(); }); }())));
    this->_aiComponent->States->Add(__S(1091), ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t17 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); auto __t18 = __t17->Trigger; __t18->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>(fadingTrigger)); return __t17; }()));
    this->_aiComponent->ChangeState(__S(1020), false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CRectangle* grabBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CRectangle>())->__ctor_CPosition_Rectangle_b(this->EntityPosition, ::Microsoft::Xna::Framework::Rectangle(1, -11, 14, 13), false);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    ([&]() { auto __t19 = ::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent::Index; auto __t20 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_carriableComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent* { auto __t21 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent>())->__ctor(grabBox, static_cast<::System::Delegate<::Microsoft::Xna::Framework::Vector3()>*>(nullptr), static_cast<::System::Delegate<bool(::Microsoft::Xna::Framework::Vector3)>*>(nullptr), static_cast<::System::Delegate<void(::Microsoft::Xna::Framework::Vector2)>*>(nullptr)); (__t21->IsCollision = true); return __t21; }()))); this->AddComponent(__t19, __t20); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BoxCollisionComponent>())->__ctor((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_f_f_f_f_f_f(static_cast<float>(posX), static_cast<float>((posY + 3)), 0.0f, 16.0f, 11.0f, 12.0f), static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(1025))));
    if ((!hitMode))
    {
        this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::InteractComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::InteractComponent>())->__ctor((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_f_f_f_f_f_f(static_cast<float>((posX + 4)), static_cast<float>((posY + 3)), 0.0f, 8.0f, 13.0f, 16.0f), ([&]() { auto __t22 = this; return ::System::Delegate<bool()>::Method((intptr_t)1492, __t22, [__t22]() -> bool { return __t22->Interact(); }); }()))));
    }
    else
    {
        this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_f_f_f_f_f_f(static_cast<float>((posX + 4)), static_cast<float>((posY + 3)), 0.0f, 8.0f, 13.0f, 16.0f), ([&]() { auto __t23 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)1493, __t23, [__t23](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t23->OnHit(__a0, __a1, __a2, __a3, __a4); }); }()))));
    }
    (this->_spriteBack = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_s_CPosition_Vector2(__S(1481), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), (static_cast<float>(posY) + 12.9f), 0.0f), ::Microsoft::Xna::Framework::Vector2(0.0f, -12.9f)));
    ((this->_spriteBack->SourceRectangle).X += (spriteType * 32));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent>())->__ctor(this->_spriteBack, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    (this->_spriteFront = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSprite>())->__ctor_Map_i_i_s_Vector2_i_s(map, posX, (posY + 13), __S(1482), ::Microsoft::Xna::Framework::Vector2::get_Zero(), ::ProjectZ::InGame::Things::Values::LayerPlayer, static_cast<::System::String*>(nullptr)));
    ((this->_spriteFront->Sprite->SourceRectangle).X += (spriteType * 32));
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_spriteFront));
    if ((!this->CheckOpened()))
    {
        if (::System::String::op_Equality(this->_itemName, __S(1483)))
        {
            ::ProjectZ::InGame::GameObjects::Enemies::EnemyGreenZol* greenZol = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Enemies::EnemyGreenZol>())->__ctor_Map_i_i_i_b_GameObject(this->Map, posX, posY, 8, false, static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(nullptr));
            greenZol->SpawnDelay();
            (this->_spawnObject = static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(greenZol));
        }
        else
        {
            if ((!::System::String::op_Equality(this->_itemName, static_cast<::System::String*>(nullptr)) && this->_itemName->StartsWith(__S(1484))))
            {
                (this->_dialogPath = this->_itemName->Remove(0, 7));
            }
            else
            {
                if (::System::String::op_Equality(this->_itemName, static_cast<::System::String*>(nullptr)))
                {
                    (this->IsDead = true);
                }
                (this->_item = ::ProjectZ::Game1::GameManager->ItemManager->get_Item(this->_itemName));
                if ((static_cast<::System::Object*>(this->_item) == static_cast<::System::Object*>(nullptr)))
                {
                    (this->IsDead = true);
                }
            }
        }
    }
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjChest::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* originObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType type, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if (((type & ::ProjectZ::InGame::Things::HitType::ThrownObject) != static_cast<::ProjectZ::InGame::Things::HitType>(0)))
    {
        this->OpenChest();
        return ::ProjectZ::InGame::Things::Values_HitCollision::Blocking;
    }
    return ::ProjectZ::InGame::Things::Values_HitCollision::None;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjChest::CheckOpened() -> bool {
    if (((!::System::String::IsNullOrEmpty(this->ItemKey)) && ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(this->ItemKey), __S(73))))
    {
        this->_aiComponent->ChangeState(__S(1395), false);
        return true;
    }
    return false;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjChest::CreateItem() -> void {
    (this->_item = ::ProjectZ::Game1::GameManager->ItemManager->get_Item(this->_itemName));
    ::Microsoft::Xna::Framework::Rectangle itemSource = ::Microsoft::Xna::Framework::Rectangle{};
    if ((static_cast<::System::Object*>(this->_item->MapSprite) != static_cast<::System::Object*>(nullptr)))
    {
        (itemSource = this->_item->MapSprite->ScaledRectangle);
    }
    else
    {
        if ((this->_item->SourceRectangle).HasValue)
        {
            (itemSource = (this->_item->SourceRectangle).get_Value());
        }
        else
        {
            ::ProjectZ::InGame::Things::GameItem* baseItem = ::ProjectZ::Game1::GameManager->ItemManager->get_Item(this->_item->Name);
            (itemSource = (baseItem->SourceRectangle).get_Value());
        }
    }
    (this->_itemSprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSprite>())->__ctor_Map_i_i_Texture2D_Rectangle_Vector2_i(this->Map, 0, 0, ::ProjectZ::InGame::Graphics::Resources::get_SprItem(), itemSource, ::Microsoft::Xna::Framework::Vector2(0.0f, static_cast<float>(((-(itemSource).Height) + 1))), ::ProjectZ::InGame::Things::Values::LayerPlayer));
    this->_itemSprite->EntityPosition->Set_Vector2(::Microsoft::Xna::Framework::Vector2(((this->EntityPosition->get_X() + 8.0f) - (static_cast<float>((itemSource).Width) / 2.0f)), (this->EntityPosition->get_Y() - 0.05f)));
    (this->_itemSprite->Sprite->Color = ::Microsoft::Xna::Framework::Color::get_Transparent());
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_itemSprite));
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjChest::InitOpen() -> void {
    if (this->_opened)
    {
        return;
    }
    (this->_opened = true);
    ((this->_spriteBack->SourceRectangle).X += 16);
    ((this->_spriteFront->Sprite->SourceRectangle).X += 16);
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjChest::OpeningTick(double tick) -> void {
    ::ProjectZ::InGame::Map::MapManager::ObjLink->FreezePlayer();
    (::ProjectZ::InGame::Map::MapManager::ObjLink->FreezeWorldForEvents = true);
    (this->_itemSprite->EntityPosition->Z = (static_cast<float>(::System::Math::Sin(((static_cast<double>((static_cast<float>((300.0 - tick)) / 300.0f)) * 3.141592653589793) / 1.5499999523162842))) * 12.0f));
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjChest::OpeningEnd() -> void {
    this->OpeningTick(0.0);
    this->PickUpItem();
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjChest::PickUpItem() -> void {
    this->_aiComponent->ChangeState(__S(1480), false);
    ::ProjectZ::InGame::Things::GameItemCollected* collectedItem = ([&]() -> ::ProjectZ::InGame::Things::GameItemCollected* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::Things::GameItemCollected>())->__ctor(this->_itemName); (__t1->Count = this->_item->Count); (__t1->LocationBounding = this->_locationBound); return __t1; }());
    ::ProjectZ::InGame::Map::MapManager::ObjLink->PickUpItem(collectedItem, true, true, true);
    this->SetKey();
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjChest::UpdateTextBox() -> void {
    if ((this->_item->ShowAnimation != 0))
    {
        this->FadeEnd();
    }
    else
    {
        this->_aiComponent->ChangeState(__S(1091), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjChest::FadeTick(double time_) -> void {
    (this->_itemSprite->Sprite->Color = (::Microsoft::Xna::Framework::Color::get_White() * static_cast<float>((time_ / 175.0))));
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjChest::FadeEnd() -> void {
    (this->_itemSprite->Sprite->Color = ::Microsoft::Xna::Framework::Color::get_Transparent());
    this->_aiComponent->ChangeState(__S(1395), false);
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjChest::SpawnObject() -> void {
    this->Map->Objects->SpawnObject_GameObject(this->_spawnObject);
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjChest::SetKey() -> void {
    if ((!::System::String::IsNullOrEmpty(this->ItemKey)))
    {
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->ItemKey, __S(73));
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjChest::TryEarnAchievement() -> void {
    ::ProjectZ::InGame::SaveLoad::SaveManager* saveManager = ::ProjectZ::Game1::GameManager->SaveManager;
    if ((!::System::String::IsNullOrEmpty(saveManager->GetString_s(__S(1485)))))
    {
        if ((!::System::String::op_Equality(this->ItemKey, __S(1486)) && !::System::String::op_Equality(this->ItemKey, __S(1487))))
        {
            return;
        }
        int32_t dreamAchieveCount = (saveManager->GetInt_s_i(__S(1488), 0) + 1);
        saveManager->SetInt(__S(1488), dreamAchieveCount);
        if ((dreamAchieveCount == 2))
        {
            ::ProjectZ::InGame::SaveLoad::AchievementManager::Earn(45, true);
            saveManager->RemoveInt(__S(1488));
            saveManager->RemoveString(__S(1485));
        }
    }
    if (::System::String::op_Equality(this->ItemKey, __S(1489)))
    {
        int32_t caveAchieveCount = (saveManager->GetInt_s_i(__S(1490), 0) + 1);
        saveManager->SetInt(__S(1490), caveAchieveCount);
        if ((caveAchieveCount == 5))
        {
            ::ProjectZ::InGame::SaveLoad::AchievementManager::Earn(85, true);
            saveManager->RemoveInt(__S(1490));
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjChest::OpenChest() -> bool {
    if (!::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(1020)))
    {
        return false;
    }
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1197), true, 1.0f, 0.0f, false, 0.0f);
    if ((static_cast<::System::Object*>(this->_spawnObject) != static_cast<::System::Object*>(nullptr)))
    {
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(35), true, 1.0f, 0.0f, false, 0.0f);
        this->_aiComponent->ChangeState(__S(1395), false);
        this->SpawnObject();
        this->SetKey();
    }
    else
    {
        if (!::System::String::op_Equality(this->_dialogPath, static_cast<::System::String*>(nullptr)))
        {
            this->_aiComponent->ChangeState(__S(1395), false);
            ::ProjectZ::Game1::GameManager->StartDialogPath(this->_dialogPath);
            this->SetKey();
        }
        else
        {
            this->CreateItem();
            this->_aiComponent->ChangeState(__S(1479), false);
            (this->_itemSprite->Sprite->Color = ::Microsoft::Xna::Framework::Color::get_White());
        }
    }
    this->TryEarnAchievement();
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjChest::Interact() -> bool {
    if ((::ProjectZ::InGame::Map::MapManager::ObjLink->Direction != 1))
    {
        return false;
    }
    return this->OpenChest();
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjChest::get_IsActive() -> bool {
    return this->_isActive;
}

void ::ProjectZ::InGame::GameObjects::Things::ObjChest::set_IsActive(bool value) {
    (this->_isActive = value);
    this->_spriteFront->set_IsActive(value);
    if ((static_cast<::System::Object*>(this->_itemSprite) != static_cast<::System::Object*>(nullptr)))
    {
        (this->_itemSprite->Sprite->Color = ::Microsoft::Xna::Framework::Color::get_Transparent());
    }
    this->CheckOpened();
}

// ---- ObjMarinDungeonEntry.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjMarinDungeonEntry::__ctor(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, int32_t offsetX, int32_t offsetY) -> ::ProjectZ::InGame::GameObjects::Things::ObjMarinDungeonEntry* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EditorIconSource = ::Microsoft::Xna::Framework::Rectangle(0, 0, 16, 16));
    (this->EditorColor = ::Microsoft::Xna::Framework::Color::get_Blue());
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(0, 0, 16, 16));
    (this->_offsetX = offsetX);
    (this->_offsetY = offsetY);
    (this->_rectangle = ::Microsoft::Xna::Framework::Rectangle(posX, posY, 16, 16));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1585, __t1, [__t1]() -> void { __t1->Update(); }); }()))));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjMarinDungeonEntry::Init() -> void {
    if (::System::nullable_eq(::ProjectZ::InGame::Map::MapManager::ObjLink->NextMapPositionStart, ::System::Nullable<::Microsoft::Xna::Framework::Vector2>{}))
    {
        return;
    }
    ::Microsoft::Xna::Framework::Vector2 linkPosition = (::ProjectZ::InGame::Map::MapManager::ObjLink->NextMapPositionStart).get_Value();
    if ((this->_rectangle).Contains(::Microsoft::Xna::Framework::Point(static_cast<int32_t>((linkPosition).X), static_cast<int32_t>((linkPosition).Y))))
    {
        ::System::String* itemMarin = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(__S(1382));
        if (((!::System::String::IsNullOrEmpty(itemMarin)) && ::System::String::op_Equality(itemMarin, __S(73))))
        {
            ::ProjectZ::InGame::GameObjects::NPCs::ObjMarin* marin = ::ProjectZ::InGame::Map::MapManager::ObjLink->GetMarin();
            if ((static_cast<::System::Object*>(marin) != static_cast<::System::Object*>(nullptr)))
            {
                marin->LeaveDungeonSequence(this->EntityPosition->get_Position(), this->_offsetX, this->_offsetY);
            }
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjMarinDungeonEntry::Update() -> void {
    if ((::ProjectZ::InGame::Map::MapManager::ObjLink->get_BodyRectangle()).Intersects(::ProjectZ::Base::RectangleF::op_Implicit(this->_rectangle)))
    {
        ::System::String* itemMarin = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(__S(1382));
        if (((!::System::String::IsNullOrEmpty(itemMarin)) && ::System::String::op_Equality(itemMarin, __S(73))))
        {
            ::ProjectZ::InGame::GameObjects::NPCs::ObjMarin* marin = ::ProjectZ::InGame::Map::MapManager::ObjLink->GetMarin();
            if ((static_cast<::System::Object*>(marin) != static_cast<::System::Object*>(nullptr)))
            {
                (marin->EnterDungeonMessage = true);
            }
        }
    }
}

// ---- ObjOnPushDialog.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjOnPushDialog::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Things::ObjOnPushDialog* {
    this->_frameDelay = 0;
    this->_frameCount = 0;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1607));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjOnPushDialog::__ctor_Map_i_i_s_i_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* signText, int32_t width, int32_t height, int32_t frameDelay) -> ::ProjectZ::InGame::GameObjects::Things::ObjOnPushDialog* {
    this->_frameDelay = 0;
    this->_frameCount = 0;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(0, 0, width, height));
    (this->_signText = signText);
    (this->_frameDelay = frameDelay);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* box = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, 0.0f, 0.0f, static_cast<float>(width), static_cast<float>(height), 16.0f);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BoxCollisionComponent>())->__ctor(box, static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(16385))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(box, ([&]() { auto __t1 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)1611, __t1, [__t1](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t1->OnPush(__a0, __a1); }); }()))));
    (this->_frameDelay = frameDelay);
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjOnPushDialog::__ctor_Map_i_i_i_i_s(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, int32_t width, int32_t height, ::System::String* signText) -> ::ProjectZ::InGame::GameObjects::Things::ObjOnPushDialog* {
    this->_frameDelay = 0;
    this->_frameCount = 0;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(0, 0, width, height));
    (this->_signText = signText);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* box = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, 0.0f, 0.0f, static_cast<float>(width), static_cast<float>(height), 16.0f);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BoxCollisionComponent>())->__ctor(box, static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(16385))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(box, ([&]() { auto __t1 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)1611, __t1, [__t1](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t1->OnPush(__a0, __a1); }); }()))));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjOnPushDialog::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    if ((this->_frameCount >= this->_frameDelay))
    {
        (this->_frameCount = 0);
        if ((type == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact))
        {
            return false;
        }
        ::ProjectZ::Game1::GameManager->StartDialogPath(this->_signText);
        return true;
    }
    (this->_frameCount++);
    return false;
}

// ---- ObjRollbandEdge.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjRollBandEdge::__ctor(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Things::ObjRollBandEdge* {
    this->_collidingObjects = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->SprEditorImage = ::ProjectZ::InGame::Graphics::Resources::SprWhite);
    (this->EditorIconSource = ::Microsoft::Xna::Framework::Rectangle(0, 0, 16, 16));
    (this->EditorColor = (::Microsoft::Xna::Framework::Color::get_Sienna() * 0.5f));
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(0, 0, 16, 8));
    (this->_collisionBox = ::ProjectZ::Base::Box(static_cast<float>(posX), static_cast<float>(posY), 0.0f, 16.0f, 8.0f, 8.0f));
    (this->_itemDetectionBox = ::ProjectZ::Base::Box(static_cast<float>(posX), static_cast<float>(posY), 0.0f, 16.0f, 10.0f, 8.0f));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1646, __t1, [__t1]() -> void { __t1->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent>())->__ctor_CollisionTemplate(([&]() { auto __t2 = this; return ::System::Delegate<bool(::ProjectZ::Base::Box, int32_t, int32_t, ::ProjectZ::Base::Box&)>::Method((intptr_t)1647, __t2, [__t2](::ProjectZ::Base::Box __a0, int32_t __a1, int32_t __a2, ::ProjectZ::Base::Box& __a3) -> bool { return __t2->Collision(__a0, __a1, __a2, __a3); }); }()))));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjRollBandEdge::Update() -> void {
    this->_collidingObjects->Clear();
    this->Map->Objects->GetComponentList(this->_collidingObjects, static_cast<int32_t>((this->_itemDetectionBox).get_Left()), static_cast<int32_t>((this->_itemDetectionBox).get_Back()), static_cast<int32_t>((this->_itemDetectionBox).Width), static_cast<int32_t>((this->_itemDetectionBox).Height), ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Mask);
    for (::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject : ::System::iter(*(this->_collidingObjects)))
    {
        ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* gameObjectBody = ::System::cast<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>(gameObject->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index));
        if ((this->_itemDetectionBox).Contains_Box(gameObjectBody->BodyBox->Box))
        {
            (gameObjectBody->AdditionalMovementVT = ::Microsoft::Xna::Framework::Vector2::get_Zero());
            gameObjectBody->Position->Set_Vector3(::Microsoft::Xna::Framework::Vector3(gameObjectBody->Position->get_X(), ((this->EntityPosition->get_Y() + gameObjectBody->get_Height()) + 8.0f), (((this->EntityPosition->get_Y() + gameObjectBody->get_Height()) + 8.0f) - gameObjectBody->Position->get_Y())));
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjRollBandEdge::Collision(::ProjectZ::Base::Box box, int32_t dir, int32_t level, ::ProjectZ::Base::Box& collidingBox) -> bool {
    if (((dir != 1) || (!(this->_collisionBox).Intersects(box))))
    {
        return false;
    }
    (collidingBox = this->_collisionBox);
    return true;
}

// ---- ObjStoneSpawner.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjStoneSpawner::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Things::ObjStoneSpawner* {
    this->_objSprites = ::System::Array<::ProjectZ::InGame::GameObjects::Things::ObjSprite*>::New(4);
    this->_stoneRectangleSource = ::System::Array<::ProjectZ::InGame::Graphics::DictAtlasEntry*>::New(2);
    this->_isActive = true;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1640));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjStoneSpawner::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Things::ObjStoneSpawner* {
    this->_objSprites = ::System::Array<::ProjectZ::InGame::GameObjects::Things::ObjSprite*>::New(4);
    this->_stoneRectangleSource = ::System::Array<::ProjectZ::InGame::Graphics::DictAtlasEntry*>::New(2);
    this->_isActive = true;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->_stoneRectangleSource->at(0) = ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(1641)));
    (this->_stoneRectangleSource->at(1) = ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(1642)));
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(0, 0, 16, 16));
    (this->_holeX = (posX / 16));
    (this->_holeY = (posY / 16));
    ::Microsoft::Xna::Framework::Point position = ::Microsoft::Xna::Framework::Point(posX, posY);
    int32_t stoneCount = ((((((position).X + (position).Y) / (::ProjectZ::InGame::Things::Values::TileSize * 2)) % 2) * 2) + 1);
    {
        int32_t i = 0;
        for (; (i < 4); (i++))
        {
            int32_t stoneIndex = ((stoneCount & 2) >> 1);
            (stoneCount++);
            int32_t fieldX = ((i % 2) * 8);
            int32_t fieldY = ((i / 2) * 8);
            int32_t offsetIndex = ((((position).X + (position).Y) / 8) + i);
            int32_t offsetX = (offsetIndex % (8 - (this->_stoneRectangleSource->at(stoneIndex)->SourceRectangle).Width));
            int32_t offsetY = (offsetIndex % (8 - (this->_stoneRectangleSource->at(stoneIndex)->SourceRectangle).Height));
            ::Microsoft::Xna::Framework::Vector2 stonePosition = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((fieldX + offsetX)), static_cast<float>((fieldY + offsetY)));
            int32_t centerX = ((this->_stoneRectangleSource->at(stoneIndex)->ScaledRectangle).Width / 2);
            ::System::String* strStoneSprite = ::System::String::Concat(__S(1643), ::System::ToStr(stoneIndex));
            (this->_objSprites->at(i) = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSprite>())->__ctor_Map_i_i_s_Vector2_i_s(this->Map, (((position).X + static_cast<int32_t>((stonePosition).X)) + centerX), (((position).Y + 5) + static_cast<int32_t>((stonePosition).Y)), strStoneSprite, ::Microsoft::Xna::Framework::Vector2::get_Zero(), ::ProjectZ::InGame::Things::Values::LayerBottom, static_cast<::System::String*>(nullptr)));
            this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_objSprites->at(i)));
        }
    }
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1669, __t1, [__t1]() -> void { __t1->Update(); }); }()))));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjStoneSpawner::Update() -> void {
    if ((((!this->get_Hidden()) && (static_cast<::System::Object*>(this->Map->HoleMap) != static_cast<::System::Object*>(nullptr))) && (this->Map->HoleMap->ArrayTileMap->at(this->_holeX, this->_holeY, 0) != -1)))
    {
        this->set_Hidden(true);
    }
    if (((this->get_Hidden() && (static_cast<::System::Object*>(this->Map->HoleMap) != static_cast<::System::Object*>(nullptr))) && (this->Map->HoleMap->ArrayTileMap->at(this->_holeX, this->_holeY, 0) == -1)))
    {
        this->set_Hidden(false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjStoneSpawner::get_IsActive() -> bool {
    return this->_isActive;
}

void ::ProjectZ::InGame::GameObjects::Things::ObjStoneSpawner::set_IsActive(bool value) {
    {
        int32_t i = 0;
        for (; (i < this->_objSprites->get_Length()); (i++))
        {
            this->_objSprites->at(i)->set_IsActive(value);
        }
    }
    (this->_isActive = value);
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjStoneSpawner::get_Hidden() -> bool {
    return this->_hidden;
}

void ::ProjectZ::InGame::GameObjects::Things::ObjStoneSpawner::set_Hidden(bool value) {
    {
        int32_t i = 0;
        for (; (i < this->_objSprites->get_Length()); (i++))
        {
            this->_objSprites->at(i)->set_IsActive((!value));
        }
    }
    (this->_hidden = value);
}

// ---- MapTransitionSystem.cs
auto ::ProjectZ::InGame::GameSystems::MapTransitionSystem::__ctor(::ProjectZ::InGame::Map::MapManager* gameMapManager) -> ::ProjectZ::InGame::GameSystems::MapTransitionSystem* {
    this->CurrentState = ::ProjectZ::InGame::GameSystems::MapTransitionSystem_TransitionState::Idle;
    this->::ProjectZ::InGame::GameSystems::GameSystem::__ctor();
    (this->_gameMapManager = gameMapManager);
    (this->_transitionObject = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjTransition>())->__ctor(this->_gameMapManager->CurrentMap));
    return this;
}

auto ::ProjectZ::InGame::GameSystems::MapTransitionSystem::OnLoad() -> void {
    (this->_nextMapName = static_cast<::System::String*>(nullptr));
}

auto ::ProjectZ::InGame::GameSystems::MapTransitionSystem::Update() -> void {
    if (!::System::String::op_Equality(this->_nextMapName, static_cast<::System::String*>(nullptr)))
    {
        if ((!::System::String::IsNullOrEmpty(this->_nextMapPosition)))
        {
            ::ProjectZ::InGame::Map::MapManager::ObjLink->SetNextMapPosition_s(this->_nextMapPosition);
        }
        this->LoadMapFromFile(this->_nextMapName, this->_nextMapCenter, this->_nextMapStartInMiddle, this->_nextMapColor, this->_nextColorMode);
        (this->_nextMapName = static_cast<::System::String*>(nullptr));
    }
    if (this->_transitionEnded)
    {
        (this->_transitionEnded = false);
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(__S(2906), __S(7));
    }
    if ((this->CurrentState != ::ProjectZ::InGame::GameSystems::MapTransitionSystem_TransitionState::Idle))
    {
        (::ProjectZ::Game1::GameManager->InGameOverlay->DisableOverlayToggle = true);
    }
    if ((this->CurrentState == ::ProjectZ::InGame::GameSystems::MapTransitionSystem_TransitionState::TransitionOut))
    {
        (this->_changeMapCount += ::ProjectZ::Game1::DeltaTime);
        float transitionState = (this->_changeMapCount / 350.0f);
        float percentage = ::Microsoft::Xna::Framework::MathHelper::Clamp(static_cast<float>((::System::Math::Sin((static_cast<double>(transitionState) * 1.1)) / ::System::Math::Sin(1.1))), 0.0f, 1.0f);
        ::ProjectZ::InGame::Map::MapManager::ObjLink->UpdateMapTransitionOut(percentage);
        if (((!this->_wobbleTransitionOut) && (!this->_knockoutTransition)))
        {
            (::ProjectZ::Game1::GameManager->DrawPlayerOnTopPercentage = percentage);
        }
        float newVolume = (1.0f - ::Microsoft::Xna::Framework::MathHelper::Clamp(transitionState, 0.0f, 1.0f));
        ::ProjectZ::Game1::AudioManager->SetMusicVolumeMultiplier(newVolume);
        if (this->_wobbleTransitionOut)
        {
            float wobblePercentage = ::Microsoft::Xna::Framework::MathHelper::Clamp((this->_changeMapCount / 350.0f), 0.0f, 1.0f);
            (this->_transitionObject->Brightness = wobblePercentage);
            (this->_transitionObject->WobblePercentage = ((static_cast<float>(this->_wobbleTransitionTime) + this->_changeMapCount) / static_cast<float>((this->_wobbleTransitionTime + 350))));
        }
        if ((this->_changeMapCount >= 350.0f))
        {
            (this->CurrentState = ::ProjectZ::InGame::GameSystems::MapTransitionSystem_TransitionState::TransitionBlank_0);
        }
    }
    else
    {
        if ((this->CurrentState == ::ProjectZ::InGame::GameSystems::MapTransitionSystem_TransitionState::TransitionBlank_0))
        {
            (this->_changeMapCount += ::ProjectZ::Game1::DeltaTime);
            ::ProjectZ::InGame::Map::MapManager::ObjLink->UpdateMapTransitionOut(1.0f);
            if ((this->_finishedLoading && (this->_changeMapCount >= static_cast<float>((425 + this->AdditionalBlackScreenDelay)))))
            {
                if ((static_cast<::System::Object*>(this->_loadingException) != static_cast<::System::Object*>(nullptr)))
                {
                    throw ::System::gc_new<::System::Exception>(__S(2907), this->_loadingException);
                }
                this->FinishLoading();
                (this->CurrentState = ::ProjectZ::InGame::GameSystems::MapTransitionSystem_TransitionState::TransitionBlank_1);
                if (::ProjectZ::InGame::Map::Camera::get_ClassicMode())
                {
                    (::ProjectZ::InGame::Map::Camera::SnapCamera = true);
                }
                if ((::ProjectZ::InGame::Map::Camera::get_ClassicMode() || this->_wasClassicEnabled))
                {
                    (::ProjectZ::Game1::ScaleChanged = true);
                    (this->_wasClassicEnabled = false);
                }
            }
        }
        else
        {
            if ((this->CurrentState == ::ProjectZ::InGame::GameSystems::MapTransitionSystem_TransitionState::TransitionBlank_1))
            {
                (this->_changeMapCount += ::ProjectZ::Game1::DeltaTime);
                ::ProjectZ::InGame::Map::MapManager::ObjLink->UpdateMapTransitionIn(0.0f);
                if ((this->_changeMapCount >= static_cast<float>((500 + this->AdditionalBlackScreenDelay))))
                {
                    (this->CurrentState = ::ProjectZ::InGame::GameSystems::MapTransitionSystem_TransitionState::TransitionIn);
                    if (this->_wobbleTransitionIn)
                    {
                        (this->_changeMapCount = static_cast<float>(this->_wobbleTransitionTime));
                    }
                    else
                    {
                        (this->_transitionObject->WobbleTransition = false);
                        (this->_changeMapCount = 350.0f);
                    }
                }
            }
            else
            {
                if ((this->CurrentState == ::ProjectZ::InGame::GameSystems::MapTransitionSystem_TransitionState::TransitionIn))
                {
                    (this->_changeMapCount -= ::ProjectZ::Game1::DeltaTime);
                    float percentage = ::Microsoft::Xna::Framework::MathHelper::Clamp((this->_changeMapCount / 350.0f), 0.0f, 1.0f);
                    ::ProjectZ::InGame::Map::MapManager::ObjLink->UpdateMapTransitionIn((1.0f - static_cast<float>((::System::Math::Sin((static_cast<double>(percentage) * 1.1)) / ::System::Math::Sin(1.1)))));
                    float newVolume = (1.0f - percentage);
                    if ((::ProjectZ::Game1::AudioManager->GetMusicVolumeMultiplier() < 1.0f))
                    {
                        ::ProjectZ::Game1::AudioManager->SetMusicVolumeMultiplier(newVolume);
                    }
                    if ((((!this->_wobbleTransitionOut) && (!this->_knockoutTransition)) && (!this->_introTransition)))
                    {
                        (::ProjectZ::Game1::GameManager->DrawPlayerOnTopPercentage = percentage);
                    }
                    if (this->_wobbleTransitionOut)
                    {
                        float wobblePercentage = (1.0f - ::Microsoft::Xna::Framework::MathHelper::Clamp(((static_cast<float>(this->_wobbleTransitionTime) - this->_changeMapCount) / 350.0f), 0.0f, 1.0f));
                        (this->_transitionObject->Brightness = wobblePercentage);
                        (this->_transitionObject->WobblePercentage = (this->_changeMapCount / static_cast<float>(this->_wobbleTransitionTime)));
                    }
                    if ((this->_changeMapCount <= 0.0f))
                    {
                        (this->_transitionEnded = true);
                        ::ProjectZ::Game1::GameManager->SaveManager->SetString(__S(2906), __S(73));
                        (this->CurrentState = ::ProjectZ::InGame::GameSystems::MapTransitionSystem_TransitionState::Idle);
                        this->EndTransition();
                    }
                }
            }
        }
    }
    if (this->_knockoutTransition)
    {
        float percentage = ::Microsoft::Xna::Framework::MathHelper::Clamp(((this->_changeMapCount - 100.0f) / 250.0f), 0.0f, 1.0f);
        (this->_transitionObject->TransitionColor = (this->_nextMapColor * percentage));
        (this->_transitionObject->Percentage = 1.0f);
        (::ProjectZ::Game1::GameManager->MapManager->UpdateCameraX = false);
        (::ProjectZ::Game1::GameManager->MapManager->UpdateCameraY = false);
    }
    if (this->_fullColorMode)
    {
        (this->_transitionObject->Percentage = 1.0f);
        (this->_transitionObject->TransitionColor = (this->_nextMapColor * this->TransitionPercentage()));
    }
    else
    {
        if ((!this->_knockoutTransition))
        {
            (this->_transitionObject->Percentage = static_cast<float>(::System::Math::Sin(((static_cast<double>(this->TransitionPercentage()) * 3.141592653589793) / 2.0))));
        }
    }
}

auto ::ProjectZ::InGame::GameSystems::MapTransitionSystem::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    if ((this->CurrentState == ::ProjectZ::InGame::GameSystems::MapTransitionSystem_TransitionState::Idle))
    {
        return;
    }
    if (((::ProjectZ::InGame::Map::Camera::get_ClassicMode() || (::ProjectZ::InGame::Things::GameSettings::CameraMode == 1)) || ::ProjectZ::InGame::Map::MapManager::ObjLink->BlackScreenOverride))
    {
        (::ProjectZ::Game1::GameManager->DrawPlayerOnTopPercentage = 0.0f);
    }
    this->_transitionObject->Draw(spriteBatch);
}

auto ::ProjectZ::InGame::GameSystems::MapTransitionSystem::SetColorMode(::Microsoft::Xna::Framework::Color color, float colorTransparency, bool playerOnTop) -> void {
    if ((colorTransparency > 0.0f))
    {
        (this->CurrentState = ::ProjectZ::InGame::GameSystems::MapTransitionSystem_TransitionState::ColorMode);
    }
    else
    {
        (this->CurrentState = ::ProjectZ::InGame::GameSystems::MapTransitionSystem_TransitionState::Idle);
    }
    (this->_changeMapCount = 350.0f);
    (this->_transitionObject->TransitionColor = (color * colorTransparency));
    if (playerOnTop)
    {
        (::ProjectZ::Game1::GameManager->DrawPlayerOnTopPercentage = colorTransparency);
    }
}

auto ::ProjectZ::InGame::GameSystems::MapTransitionSystem::IsTransitioningOut() -> bool {
    return (this->CurrentState == ::ProjectZ::InGame::GameSystems::MapTransitionSystem_TransitionState::TransitionOut);
}

auto ::ProjectZ::InGame::GameSystems::MapTransitionSystem::IsTransitioningIn() -> bool {
    return (this->CurrentState == ::ProjectZ::InGame::GameSystems::MapTransitionSystem_TransitionState::TransitionIn);
}

auto ::ProjectZ::InGame::GameSystems::MapTransitionSystem::StartTransition() -> void {
    ::ProjectZ::InGame::Map::MapManager::ObjLink->StartTransitioning();
    (this->_introTransition = !::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s_s(__S(1547), __S(7)), __S(73)));
    if ((!this->_introTransition))
    {
        (::ProjectZ::Game1::GameManager->DrawPlayerOnTopPercentage = 1.0f);
    }
    if (::ProjectZ::InGame::Map::Camera::get_ClassicMode())
    {
        (this->_wasClassicEnabled = true);
        if ((::ProjectZ::InGame::Map::MapManager::ObjLink->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::OcarinaTeleport))
        {
            ::ProjectZ::Game1::CameraObjects->FindClosestCoords();
        }
    }
}

auto ::ProjectZ::InGame::GameSystems::MapTransitionSystem::EndTransition() -> void {
    (this->_knockoutTransition = false);
    ::ProjectZ::InGame::Map::MapManager::ObjLink->EndTransitioning();
    ::ProjectZ::Game1::AudioManager->SetMusicVolumeMultiplier(1.0f);
    ::ProjectZ::Game1::AudioManager->PlayMusic(true);
    (::ProjectZ::InGame::Map::Camera::SnapCamera = false);
    ::ProjectZ::InGame::Map::MapManager::Camera->SoftUpdate(::ProjectZ::Game1::GameManager->MapManager->GetCameraTarget());
    ::ProjectZ::Game1::CameraObjects->ClearList();
}

auto ::ProjectZ::InGame::GameSystems::MapTransitionSystem::TransitionPercentage() -> float {
    return ::Microsoft::Xna::Framework::MathHelper::Clamp((this->_changeMapCount / 350.0f), 0.0f, 1.0f);
}

auto ::ProjectZ::InGame::GameSystems::MapTransitionSystem::AppendMapChange_s_s(::System::String* mapName, ::System::String* position) -> void {
    this->AppendMapChange_s_s_b_b_Color_b(mapName, position, false, false, ::ProjectZ::InGame::Things::Values::MapTransitionColor, false);
}

auto ::ProjectZ::InGame::GameSystems::MapTransitionSystem::AppendMapChange_s_s_b_b_Color_b(::System::String* mapName, ::System::String* position, bool centerCamera, bool startFromMiddle, ::Microsoft::Xna::Framework::Color transitionColor, bool colorMode) -> void {
    (this->_nextMapName = mapName);
    (this->_nextMapPosition = position);
    (this->_nextMapCenter = centerCamera);
    (this->_nextMapStartInMiddle = startFromMiddle);
    (this->_nextMapColor = transitionColor);
    (this->_nextColorMode = colorMode);
    ::ProjectZ::InGame::Map::MapManager::ObjLink->OnAppendMapChange();
}

auto ::ProjectZ::InGame::GameSystems::MapTransitionSystem::LoadMapFromFile(::System::String* mapFileName, bool centerCamera, bool startFromMiddle, ::Microsoft::Xna::Framework::Color transitionColor, bool colorMode) -> void {
    auto __c_mapFileName = ::System::gc_new<::System::Cell<::System::String*>>(mapFileName);
    if (((static_cast<::System::Object*>(this->_loadingThread) != static_cast<::System::Object*>(nullptr)) && this->_loadingThread->get_IsAlive()))
    {
        this->_loadingThread->Join();
    }
    (this->_finishedLoading = false);
    if (startFromMiddle)
    {
        (this->_changeMapCount = 350.0f);
        (this->CurrentState = ::ProjectZ::InGame::GameSystems::MapTransitionSystem_TransitionState::TransitionBlank_0);
    }
    else
    {
        (this->_changeMapCount = 0.0f);
        (this->CurrentState = ::ProjectZ::InGame::GameSystems::MapTransitionSystem_TransitionState::TransitionOut);
    }
    (this->_centerCamera = centerCamera);
    (this->_knockoutTransition = false);
    (this->_fullColorMode = colorMode);
    (this->_nextMapColor = transitionColor);
    (this->_wobbleTransitionOut = false);
    (this->_wobbleTransitionIn = false);
    (this->_transitionObject->WobbleTransition = false);
    (this->_transitionObject->TransitionColor = transitionColor);
    (this->_transitionObject->Percentage = static_cast<float>((startFromMiddle ? 1 : 0)));
    this->StartTransition();
    if (this->StartDreamTransition)
    {
        (this->StartDreamTransition = false);
        this->DreamTransition();
    }
    if (this->StartTeleportTransition)
    {
        (this->StartTeleportTransition = false);
        this->TeleportTransition();
    }
    if (this->StartKnockoutTransition)
    {
        (this->StartKnockoutTransition = false);
        this->KnockoutTransition();
    }
    (this->_loadingThread = ::System::gc_new<::System::Threading::Thread>(::System::Delegate<void(::System::Object*)>::New({static_cast<::System::Object*>(this), __c_mapFileName}, [=, this](::System::Object* o) -> void
        {
            this->ThreadLoading(__c_mapFileName->v);
            return;
        })));
    this->_loadingThread->Start();
}

auto ::ProjectZ::InGame::GameSystems::MapTransitionSystem::DreamTransition() -> void {
    (this->_transitionObject->WobbleTransition = true);
    (this->_fullColorMode = true);
    (this->_wobbleTransitionOut = true);
    (::ProjectZ::Game1::GameManager->DrawPlayerOnTopPercentage = 0.0f);
    (this->_nextMapColor = ::Microsoft::Xna::Framework::Color::get_White());
    (this->_changeMapCount = -3000.0f);
    (this->_wobbleTransitionTime = 3000);
    (this->AdditionalBlackScreenDelay = 500);
}

auto ::ProjectZ::InGame::GameSystems::MapTransitionSystem::TeleportTransition() -> void {
    (this->_transitionObject->WobbleTransition = true);
    (this->_fullColorMode = true);
    (this->_wobbleTransitionOut = true);
    (this->_wobbleTransitionIn = true);
    (::ProjectZ::Game1::GameManager->DrawPlayerOnTopPercentage = 0.0f);
    (this->_nextMapColor = ::Microsoft::Xna::Framework::Color::get_White());
    (this->_changeMapCount = -1650.0f);
    (this->_wobbleTransitionTime = 1650);
    (this->AdditionalBlackScreenDelay = 500);
}

auto ::ProjectZ::InGame::GameSystems::MapTransitionSystem::KnockoutTransition() -> void {
    (this->_knockoutTransition = true);
    (::ProjectZ::Game1::GameManager->DrawPlayerOnTopPercentage = 0.0f);
    (this->_nextMapColor = ::Microsoft::Xna::Framework::Color::get_White());
    (this->AdditionalBlackScreenDelay = 750);
}

auto ::ProjectZ::InGame::GameSystems::MapTransitionSystem::ResetTransition() -> void {
    (this->_transitionObject->WobbleTransition = false);
    (this->_fullColorMode = false);
    (this->_wobbleTransitionOut = false);
    (this->_wobbleTransitionIn = false);
    (this->AdditionalBlackScreenDelay = 0);
}

auto ::ProjectZ::InGame::GameSystems::MapTransitionSystem::ThreadLoading(::System::String* mapFileName) -> void {
    {
        ::System::Finally __finally([&] {
            (this->_finishedLoading = true);
        });
        try
        {
            // [perf-update] The C# loader thread slept 75 ms before starting; here the
            // load runs synchronously inside Thread::Start, so the sleep only stalled
            // the frame. Skipped.
            for (int __i = 0; __i < ::System::gc::kPerfSlots; __i++) { ::System::gc::g_perfUs[__i] = 0; ::System::gc::g_perfCount[__i] = 0; }
            int64_t __perfT0 = ::System::gc::nowUs();
            ::dual::loadingTick(-1.0f);
            ::System::Finally __loadingDone([] { ::dual::loadingDone(); });
            size_t __perfA0 = ::System::gc::totalAllocs(), __perfG0 = ::System::gc::collections();
            size_t __deadAtStart = ::System::gc::pendingDead();   // [drainbudget]
            ::ProjectZ::InGame::Map::Map* nextMap = ([&]() -> ::ProjectZ::InGame::Map::Map* { auto __t1 = this->_gameMapManager; return __t1 != nullptr ? (::ProjectZ::InGame::Map::Map*)__t1->NextMap : static_cast<::ProjectZ::InGame::Map::Map*>(nullptr); }());
            if ((static_cast<::System::Object*>(nextMap) == static_cast<::System::Object*>(nullptr)))
            {
                throw static_cast<::System::Exception*>(::System::gc_new<::System::NullReferenceException>(__S(2903)));
            }
            // NextMap still holds the map from two transitions ago (for the
            // overworld: ~500k objects, ~20 MB). Drop its objects before loading
            // so the collector can free them during the load; otherwise two
            // overworlds are alive at once and the heap runs out.
            __releaseDiscardedPools(nextMap->Objects);   // [perf-update] see gen/part14.cpp (also on the host, so both builds behave the same)
            (nextMap->Objects = (::System::gc_alloc<::ProjectZ::InGame::Map::ObjectManager>())->__ctor(nextMap));
#ifndef __3DS__
            // Host profiling aid: LADXHD_PERF_RELOAD=N loads the map N extra times first.
            if (const char* __re = std::getenv("LADXHD_PERF_RELOAD")) {
                for (int __n = std::atoi(__re); __n > 0; --__n) {
                    (nextMap->Objects = (::System::gc_alloc<::ProjectZ::InGame::Map::ObjectManager>())->__ctor(nextMap));
                    ::ProjectZ::InGame::SaveLoad::SaveLoadMap::LoadMap_s_Map(mapFileName, nextMap);
                    nextMap->Objects->LoadObjects();
                }
                (nextMap->Objects = (::System::gc_alloc<::ProjectZ::InGame::Map::ObjectManager>())->__ctor(nextMap));
                for (int __i = 0; __i < ::System::gc::kPerfSlots; __i++) { ::System::gc::g_perfUs[__i] = 0; ::System::gc::g_perfCount[__i] = 0; }
                __perfT0 = ::System::gc::nowUs();
            }
#endif
            ::ProjectZ::InGame::SaveLoad::SaveLoadMap::LoadMap_s_Map(mapFileName, nextMap);
            int64_t __perfT1 = ::System::gc::nowUs();
            (nextMap->Objects != nullptr ? nextMap->Objects : (nextMap->Objects = (::System::gc_alloc<::ProjectZ::InGame::Map::ObjectManager>())->__ctor(nextMap)));
            (this->_objectsLoadedInThread = ::ProjectZ::InGame::Things::GameSettings::ThreadMapLoad);
            if (this->_objectsLoadedInThread)
            {
                nextMap->Objects->LoadObjects();
                // [perf-update] The map's object descriptions (GameObjectItem with
                // boxed/string parameters, ~17k on the overworld) are only read by
                // LoadObjects and by the editor's map saving. Outside editor mode
                // nothing reads them again, so drop them to shrink the live set.
                if (!::ProjectZ::Game1::EditorMode) __streamTrimItems(nextMap->Objects);   // [perf-stream] keeps the streamed items
            }
            {
                int64_t t2 = ::System::gc::nowUs();
                char line[200];
                std::snprintf(line, sizeof line, "[load] %s: file=%.0f ms objects=%.0f ms total=%.0f ms allocs=%u gcs=%u deadAtStart=%u deadLeft=%u",
                              mapFileName ? mapFileName->utf8().c_str() : "?", (__perfT1 - __perfT0) / 1000.0, (t2 - __perfT1) / 1000.0,
                              (t2 - __perfT0) / 1000.0, (unsigned)(::System::gc::totalAllocs() - __perfA0), (unsigned)(::System::gc::collections() - __perfG0),
                              (unsigned)__deadAtStart, (unsigned)::System::gc::pendingDead());
                ::System::gc::memLogLine(line);
                ::System::gc::perfReport(mapFileName ? mapFileName->utf8().c_str() : "?", t2 - __perfT0);
            }
            (this->_loadingException = static_cast<::System::Exception*>(nullptr));
        }
        catch (::System::Exception* ex)
        {
            {
                (this->_loadingException = ex);
                (this->_objectsLoadedInThread = false);
            }
        }
    }
}

auto ::ProjectZ::InGame::GameSystems::MapTransitionSystem::SetUpMusic(::ProjectZ::InGame::Map::MapManager* mm, int32_t stage) -> void {
    ::ProjectZ::InGame::Things::GameManager* gm = ::ProjectZ::Game1::GameManager;
    ::ProjectZ::InGame::Map::Map* map = mm->CurrentMap;
    if ((stage == 1))
    {
        int32_t nextTrack = -1;
        {
            int32_t i = 0;
            for (; (i < map->MapMusic->get_Length()); (i++))
            {
                if ((map->MapMusic->at(i) >= 0))
                {
                    (nextTrack = map->MapMusic->at(i));
                }
            }
        }
        bool introMusic = ::System::String::op_Equality(gm->SaveManager->GetString_s_s(__S(1597), __S(7)), __S(73));
        bool restart1 = ((!introMusic) && (map->IsOverworld || (((!map->IsDungeon) && (!map->IsCastle)) && (!map->IsCave))));
        bool restart2 = (!::ProjectZ::InGame::Map::MapManager::ObjLink->get_HasPowerup());
        bool restart3 = map->IsOverworld;
        if (restart1)
        {
            ::ProjectZ::Game1::AudioManager->SetMusic(-1, 0, true);
        }
        if (restart2)
        {
            ::ProjectZ::Game1::AudioManager->SetMusic(-1, 1, true);
        }
        if (restart3)
        {
            ::ProjectZ::Game1::AudioManager->SetMusic(-1, 2, true);
        }
        if (restart1)
        {
            ::ProjectZ::Game1::AudioManager->StopMusic_b(false);
            ::ProjectZ::Game1::GbsPlayer->Pump();
        }
    }
    if ((stage == 2))
    {
        {
            int32_t i = 0;
            for (; (i < map->MapMusic->get_Length()); (i++))
            {
                if ((map->MapMusic->at(i) >= 0))
                {
                    ::ProjectZ::Game1::AudioManager->SetMusic(map->MapMusic->at(i), i, false);
                }
            }
        }
    }
}

auto ::ProjectZ::InGame::GameSystems::MapTransitionSystem::FinishLoading() -> void {
    int64_t __perfF0 = ::System::gc::nowUs();
    ::System::Finally __perfFin([&] { ::System::gc::perfReport("FinishLoading", ::System::gc::nowUs() - __perfF0); });
    (this->AdditionalBlackScreenDelay = 0);
    if ((static_cast<::System::Object*>(this->_loadingException) != static_cast<::System::Object*>(nullptr)))
    {
        ::System::Diagnostics::Debug::WriteLine(__S(2907));
    }
    ::ProjectZ::InGame::Map::MapManager* mm = ::ProjectZ::Game1::GameManager->MapManager;
    ::ProjectZ::InGame::Map::Map* oldMap = mm->CurrentMap;
    (mm->CurrentMap = mm->NextMap);
    (mm->NextMap = oldMap);
    (mm->CurrentMap->Objects != nullptr ? mm->CurrentMap->Objects : (mm->CurrentMap->Objects = (::System::gc_alloc<::ProjectZ::InGame::Map::ObjectManager>())->__ctor(mm->CurrentMap)));
    if ((!this->_objectsLoadedInThread))
    {
        ::ProjectZ::InGame::Map::Map* restoreNext = mm->NextMap;
        (mm->NextMap = mm->CurrentMap);
        {
            ::System::Finally __finally([&] {
                (mm->NextMap = restoreNext);
            });
            {
                mm->CurrentMap->Objects->LoadObjects();
                if (!::ProjectZ::Game1::EditorMode) __streamTrimItems(mm->CurrentMap->Objects); // [perf-update] see ThreadLoading
            }
        }
    }
    this->SetUpMusic(mm, 1);
    mm->FinishLoadingMap(mm->CurrentMap);
    if ((::ProjectZ::InGame::Map::Camera::get_ClassicMode() && (::ProjectZ::InGame::Map::MapManager::ObjLink->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::OcarinaTeleport)))
    {
        ::ProjectZ::Game1::CameraObjects->FindClosestCoords();
    }
    ::ProjectZ::InGame::Map::MapManager::ObjLink->UpdateMapTransitionIn(0.0f);
    this->SetUpMusic(mm, 2);
    ::Microsoft::Xna::Framework::Vector2 goalPosition = mm->GetCameraTarget();
    if (this->_centerCamera)
    {
        ::ProjectZ::InGame::Map::MapManager::Camera->ForceUpdate(goalPosition);
    }
    else
    {
        ::ProjectZ::InGame::Map::MapManager::Camera->SoftUpdate(goalPosition);
    }
    __streamUpdate(mm->CurrentMap->Objects);   // [perf-stream] objects around the camera exist before the first frame
    // [perf-stream] Drop the previous map's ObjectManager immediately after switching maps
    // (instead of keeping ~450k overworld objects alive in NextMap while indoors).
    if (mm->NextMap && mm->NextMap != mm->CurrentMap) {
        // [lazysweep] a big map (overworld) just became garbage: collect it at the end
        // of this frame, while the small map is shown, instead of in the middle of the
        // next load (1.2 s there on hardware: stack scan + destroying it all at once).
        auto* oldObjects = mm->NextMap->Objects;
        bool bigMap = oldObjects && oldObjects->ObjectList && oldObjects->ObjectList->get_Count() > 1000;
        __releaseDiscardedPools(mm->NextMap->Objects);
        mm->NextMap->Objects = (::System::gc_alloc<::ProjectZ::InGame::Map::ObjectManager>())->__ctor(mm->NextMap);
        if (bigMap) ::System::gc::requestCollectSoon();
    }
}

// ---- FinalSequence.cs
auto ::ProjectZ::InGame::Overlay::Sequences::FinalSequence::__ctor() -> ::ProjectZ::InGame::Overlay::Sequences::FinalSequence* {
    this->ScreenFadeTime = 250.0f;
    this->ScreenFadeTimeWait = 500.0f;
    this->_waveSoundCounter = 5000.0f;
    this->_s4Water = ::System::Array<::ProjectZ::InGame::Overlay::Sequences::SeqAnimation*>::New(24);
    this->_marinSeagullScree = ::System::Array<bool>::New(3);
    this->::ProjectZ::InGame::Overlay::Sequences::GameSequence::__ctor();
    (this->_useUiScale = false);
    (this->_textBoxOffset = false);
    (this->_usePixelGrid = true);
    (this->_sequenceWidth = 360);
    (this->_sequenceHeight = 180);
    return this;
}

auto ::ProjectZ::InGame::Overlay::Sequences::FinalSequence::OnStart() -> void {
    ::System::String* finalState = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(__S(251));
    if (((!::System::String::IsNullOrEmpty(finalState)) && ::System::String::op_Equality(finalState, __S(73))))
    {
        this->InitScreen1();
    }
    else
    {
        this->InitScreen0();
    }
    this->::ProjectZ::InGame::Overlay::Sequences::GameSequence::OnStart();
}

auto ::ProjectZ::InGame::Overlay::Sequences::FinalSequence::InitScreen0() -> void {
    this->Sprites->Clear();
    this->SpriteDict->Clear();
    (this->_cameraPosition = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_screenIndex = 0);
    (this->_screen0Counter = 0.0f);
    (this->_playedIslandSound = false);
    ::Microsoft::Xna::Framework::Vector2 position = ::Microsoft::Xna::Framework::Vector2(static_cast<float>(((this->_sequenceWidth / 2) - 80)), static_cast<float>((((this->_sequenceHeight / 2) + 72) - 128)));
    this->Sprites->Add(static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqColor>())->__ctor(::Microsoft::Xna::Framework::Rectangle(0, 0, this->_sequenceWidth, (static_cast<int32_t>((position).Y) + 80)), ::Microsoft::Xna::Framework::Color(122, 156, 253), 1)));
    this->Sprites->Add(static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqColor>())->__ctor(::Microsoft::Xna::Framework::Rectangle(0, (static_cast<int32_t>((position).Y) + 80), this->_sequenceWidth, ((this->_sequenceHeight - static_cast<int32_t>((position).Y)) - 80)), ::Microsoft::Xna::Framework::Color(24, 33, 154), 1)));
    this->Sprites->Add(static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqSprite>())->__ctor(__S(252), position, 2, false)));
    this->Sprites->Add(static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>(([&]() -> ::ProjectZ::InGame::Overlay::Sequences::SeqSprite* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqSprite>())->__ctor(__S(253), ::Microsoft::Xna::Framework::Vector2(((position).X + 8.0f), ((position).Y + 16.0f)), 3, false); (__t1->Shader = ::ProjectZ::InGame::Graphics::Resources::ThanosSpriteShader1); return __t1; }())));
    {
        int32_t i = 0;
        for (; (i < 8); (i++))
        {
            this->Sprites->Add(static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqAnimation>())->__ctor(__S(254), __S(96), ::Microsoft::Xna::Framework::Vector2(((position).X - static_cast<float>((16 * i))), ((position).Y + 80.0f)), 3)));
            this->Sprites->Add(static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqAnimation>())->__ctor(__S(254), __S(96), ::Microsoft::Xna::Framework::Vector2((((position).X + 144.0f) + static_cast<float>((16 * i))), ((position).Y + 80.0f)), 3)));
        }
    }
}

auto ::ProjectZ::InGame::Overlay::Sequences::FinalSequence::InitScreen1() -> void {
    this->Sprites->Clear();
    this->SpriteDict->Clear();
    (this->_cameraPosition = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_screenIndex = 1);
    (this->_screen1Counter = 0.0f);
    ::Microsoft::Xna::Framework::Vector2 position = ::Microsoft::Xna::Framework::Vector2::get_Zero();
    ::Microsoft::Xna::Framework::Vector2 screenPosition = ::Microsoft::Xna::Framework::Vector2(static_cast<float>(((this->_sequenceWidth / 2) - 80)), static_cast<float>(((this->_sequenceHeight / 2) - 72)));
    this->Sprites->Add(static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqSprite>())->__ctor(__S(255), position, 0, false)));
    this->Sprites->Add(static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>((this->_screen1FadeColor = (::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqColor>())->__ctor(::Microsoft::Xna::Framework::Rectangle(0, 0, this->_sequenceWidth, this->_sequenceHeight), ::Microsoft::Xna::Framework::Color::get_White(), 2))));
    this->Sprites->Add(static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>((this->_s1Seagull0 = (::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqAnimation>())->__ctor(__S(256), __S(257), ::Microsoft::Xna::Framework::Vector2(((screenPosition).X + 16.0f), ((screenPosition).Y + 8.0f)), 1))));
    this->Sprites->Add(static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>((this->_s1Seagull1 = (::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqAnimation>())->__ctor(__S(256), __S(258), ::Microsoft::Xna::Framework::Vector2(((screenPosition).X + 128.0f), ((screenPosition).Y + 104.0f)), 1))));
    this->_s1Seagull0->Animator->SetFrame(::ProjectZ::Game1::RandomNumber->Next(1, 4));
    this->_s1Seagull0->Animator->SetTime(static_cast<double>(::ProjectZ::Game1::RandomNumber->Next(0, 500)));
    this->_s1Seagull1->Animator->SetTime(static_cast<double>(::ProjectZ::Game1::RandomNumber->Next(0, 500)));
    (this->_fadeCounter = 1600.0f);
}

auto ::ProjectZ::InGame::Overlay::Sequences::FinalSequence::InitScreen2() -> void {
    this->Sprites->Clear();
    this->SpriteDict->Clear();
    (this->_cameraPosition = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_screenIndex = 2);
    (this->_screen2Counter = 0.0f);
    ::Microsoft::Xna::Framework::Vector2 position = ::Microsoft::Xna::Framework::Vector2(static_cast<float>(((this->_sequenceWidth / 2) - 80)), static_cast<float>((((this->_sequenceHeight / 2) - 72) + 8)));
    this->Sprites->Add(static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqColor>())->__ctor(::Microsoft::Xna::Framework::Rectangle(0, 0, this->_sequenceWidth, (static_cast<int32_t>((position).Y) + 56)), ::Microsoft::Xna::Framework::Color(66, 89, 254), 0)));
    this->Sprites->Add(static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqColor>())->__ctor(::Microsoft::Xna::Framework::Rectangle(0, (static_cast<int32_t>((position).Y) + 56), this->_sequenceWidth, ((this->_sequenceHeight - static_cast<int32_t>((position).Y)) - 56)), ::Microsoft::Xna::Framework::Color(24, 33, 154), 0)));
    this->Sprites->Add(static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqSprite>())->__ctor(__S(259), ::Microsoft::Xna::Framework::Vector2(0.0f, (position).Y), 1, false)));
    {
        int32_t i = 0;
        for (; (i < 24); (i++))
        {
            this->Sprites->Add(static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqAnimation>())->__ctor(__S(254), __S(96), ::Microsoft::Xna::Framework::Vector2(((position).X + static_cast<float>((16 * (i - 7)))), ((position).Y + 48.0f)), 2)));
        }
    }
    (this->_s2LinkPosY = ((position).Y + 82.0f));
    this->Sprites->Add(static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>((this->_s2Link = (::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqAnimation>())->__ctor(__S(260), __S(96), ::Microsoft::Xna::Framework::Vector2(((position).X + 64.0f), this->_s2LinkPosY), 1))));
    (this->_s2Log0PosY = ((position).Y + 90.0f));
    this->Sprites->Add(static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>((this->_s2Log0 = (::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqSprite>())->__ctor(__S(261), ::Microsoft::Xna::Framework::Vector2(((position).X + 32.0f), this->_s2Log0PosY), 1, false))));
    (this->_s2Log1PosY = ((position).Y + 80.0f));
    this->Sprites->Add(static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>((this->_s2Log1 = (::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqSprite>())->__ctor(__S(261), ::Microsoft::Xna::Framework::Vector2(((position).X + 112.0f), this->_s2Log1PosY), 1, false))));
}

auto ::ProjectZ::InGame::Overlay::Sequences::FinalSequence::InitScreen3() -> void {
    this->Sprites->Clear();
    this->SpriteDict->Clear();
    (this->_cameraPosition = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    ::ProjectZ::Game1::AudioManager->SetMusic(60, 2, true);
    (this->_screenIndex = 3);
    (this->_screen3Counter = 0.0f);
    (this->_s3LinkAwoken = false);
    ::Microsoft::Xna::Framework::Vector2 position = ::Microsoft::Xna::Framework::Vector2(static_cast<float>(((this->_sequenceWidth / 2) - 80)), static_cast<float>(((this->_sequenceHeight / 2) - 72)));
    this->Sprites->Add(static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqColor>())->__ctor(::Microsoft::Xna::Framework::Rectangle(0, 0, this->_sequenceWidth, (static_cast<int32_t>((position).Y) + 56)), ::Microsoft::Xna::Framework::Color(66, 89, 254), 0)));
    this->Sprites->Add(static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqColor>())->__ctor(::Microsoft::Xna::Framework::Rectangle(0, (static_cast<int32_t>((position).Y) + 56), this->_sequenceWidth, ((this->_sequenceHeight - static_cast<int32_t>((position).Y)) - 56)), ::Microsoft::Xna::Framework::Color(24, 33, 154), 0)));
    this->Sprites->Add(static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqSprite>())->__ctor(__S(262), ::Microsoft::Xna::Framework::Vector2(0.0f, (position).Y), 1, false)));
    {
        int32_t i = 0;
        for (; (i < 24); (i++))
        {
            this->Sprites->Add(static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqAnimation>())->__ctor(__S(254), __S(96), ::Microsoft::Xna::Framework::Vector2(((position).X + static_cast<float>((16 * (i - 7)))), ((position).Y + 48.0f)), 1)));
        }
    }
    (this->_s3LinkPosY = ((position).Y + 130.0f));
    this->Sprites->Add(static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>((this->_s3Shadow = (::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqAnimation>())->__ctor(__S(263), __S(264), ::Microsoft::Xna::Framework::Vector2(((position).X + 16.0f), this->_s3LinkPosY), 2))));
    this->Sprites->Add(static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>((this->_s3Link = (::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqAnimation>())->__ctor(__S(263), __S(265), ::Microsoft::Xna::Framework::Vector2(((position).X + 16.0f), this->_s3LinkPosY), 2))));
    this->Sprites->Add(static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>((this->_s3Seagull = (::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqAnimation>())->__ctor(__S(266), __S(96), ::Microsoft::Xna::Framework::Vector2(((position).X + 16.0f), ((position).Y + 72.0f)), 2))));
    (this->_s3LogPosY = ((position).Y + 72.0f));
    this->Sprites->Add(static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>((this->_s3Log = (::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqSprite>())->__ctor(__S(267), ::Microsoft::Xna::Framework::Vector2(((position).X + 16.0f), this->_s3LogPosY), 1, false))));
    (this->_s3Barrel0PosY = ((position).Y + 70.0f));
    this->Sprites->Add(static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>((this->_s3Barrel0 = ([&]() -> ::ProjectZ::InGame::Overlay::Sequences::SeqSprite* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqSprite>())->__ctor(__S(268), ::Microsoft::Xna::Framework::Vector2(((position).X + 116.0f), this->_s3Barrel0PosY), 1, false); (__t1->SpriteEffect = static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(1)); return __t1; }()))));
    (this->_s3Barrel1PosY = ((position).Y + 78.0f));
    this->Sprites->Add(static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>((this->_s3Barrel1 = (::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqSprite>())->__ctor(__S(268), ::Microsoft::Xna::Framework::Vector2(((position).X + 148.0f), this->_s3Barrel1PosY), 1, false))));
}

auto ::ProjectZ::InGame::Overlay::Sequences::FinalSequence::InitScreen4() -> void {
    this->Sprites->Clear();
    this->SpriteDict->Clear();
    (this->_cameraPosition = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_screenIndex = 4);
    (this->_screen4Counter = 0.0f);
    (this->_s4CameraPosition = 720.0f);
    (this->_s4Brightness = 255.0f);
    (this->_s4MoveCamera = false);
    (this->_s4LookedUp = false);
    ::Microsoft::Xna::Framework::Vector2 position = ::Microsoft::Xna::Framework::Vector2(static_cast<float>(((this->_sequenceWidth / 2) - 80)), static_cast<float>(((this->_sequenceHeight / 2) - 72)));
    this->Sprites->Add(static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>((this->_s4Background = (::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqSprite>())->__ctor(__S(255), ::Microsoft::Xna::Framework::Vector2::get_Zero(), 0, false))));
    ::Microsoft::Xna::Framework::Vector2 sunPosition = ::Microsoft::Xna::Framework::Vector2(((position).X + 64.0f), ((position).Y + 48.0f));
    this->Sprites->Add(static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqSprite>())->__ctor(__S(269), sunPosition, 1, false)));
    this->Sprites->Add(static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>((this->_s4Sun0 = ([&]() -> ::ProjectZ::InGame::Overlay::Sequences::SeqSprite* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqSprite>())->__ctor(__S(270), ::Microsoft::Xna::Framework::Vector2(((sunPosition).X + 29.0f), ((sunPosition).Y + 29.0f)), 1, false); (__t1->Color = ::Microsoft::Xna::Framework::Color::get_Transparent()); return __t1; }()))));
    this->Sprites->Add(static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>((this->_s4Sun1 = ([&]() -> ::ProjectZ::InGame::Overlay::Sequences::SeqSprite* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqSprite>())->__ctor(__S(271), ::Microsoft::Xna::Framework::Vector2(((sunPosition).X + 34.0f), ((sunPosition).Y + 34.0f)), 2, false); (__t2->Color = ::Microsoft::Xna::Framework::Color::get_Transparent()); return __t2; }()))));
    this->Sprites->Add(static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>((this->_s4Sun2 = ([&]() -> ::ProjectZ::InGame::Overlay::Sequences::SeqSprite* { auto __t3 = (::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqSprite>())->__ctor(__S(272), ::Microsoft::Xna::Framework::Vector2(((sunPosition).X + 38.0f), ((sunPosition).Y + 38.0f)), 3, false); (__t3->Color = ::Microsoft::Xna::Framework::Color::get_Transparent()); return __t3; }()))));
    this->Sprites->Add(static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>((this->_s4Link = ([&]() { auto __t4 = __S(263); auto __t5 = __S(273); auto __t6 = ([&]() { auto __t7 = ((position).X + 56.0f); auto __t8 = (this->_s4LinkPosY = (((position).Y + 784.0f) + 4.0f)); return ::Microsoft::Xna::Framework::Vector2(__t7, __t8); }()); auto __t9 = 2; return (::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqAnimation>())->__ctor(__t4, __t5, __t6, __t9); }()))));
    this->Sprites->Add(static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>((this->_s4Wale = ([&]() -> ::ProjectZ::InGame::Overlay::Sequences::SeqSprite* { auto __t10 = (::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqSprite>())->__ctor(__S(274), ::Microsoft::Xna::Framework::Vector2(((position).X + 80.0f), ((position).Y + 56.0f)), 2, false); (__t10->RoundPosition = true); return __t10; }()))));
    {
        int32_t i = 0;
        for (; (i < this->_s4Water->get_Length()); (i++))
        {
            this->Sprites->Add(static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>((this->_s4Water->at(i) = (::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqAnimation>())->__ctor(__S(254), __S(96), ::Microsoft::Xna::Framework::Vector2(((position).X + static_cast<float>((16 * (i - 7)))), ((position).Y + 800.0f)), 1))));
        }
    }
}

auto ::ProjectZ::InGame::Overlay::Sequences::FinalSequence::InitScreen5() -> void {
    this->Sprites->Clear();
    this->SpriteDict->Clear();
    (this->_cameraPosition = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_screenIndex = 5);
    (this->_screen5Counter = 0.0f);
    (this->_screen5Smile = false);
    ::Microsoft::Xna::Framework::Vector2 position = ::Microsoft::Xna::Framework::Vector2(static_cast<float>(((this->_sequenceWidth / 2) - 80)), static_cast<float>(((this->_sequenceHeight / 2) - 72)));
    this->Sprites->Add(static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>((this->_s5Link = (::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqAnimation>())->__ctor(__S(263), __S(275), ::Microsoft::Xna::Framework::Vector2(((position).X + 48.0f), (((position).Y + 64.0f) + 18.0f)), 2))));
    int32_t brighness = 100;
    (this->_s5Link->Color = ::Microsoft::Xna::Framework::Color(brighness, brighness, brighness));
    this->Sprites->Add(static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>((this->_s5Background = (::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqSprite>())->__ctor(__S(276), ::Microsoft::Xna::Framework::Vector2::get_Zero(), 0, false))));
}

auto ::ProjectZ::InGame::Overlay::Sequences::FinalSequence::InitScreen6() -> void {
    this->Sprites->Clear();
    this->SpriteDict->Clear();
    (this->_cameraPosition = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_marinEndingTriggered = false);
    (this->_s6MarinTransparency = 0.0f);
    (this->_marinEnding = (::ProjectZ::Game1::GameManager->DeathCount == 0));
    (this->_finishedCredits = false);
    (this->_creditCounter = -2500.0f);
    (this->_creditsHeaderIndex = -1);
    (this->_creditsContentIndex = 0);
    (this->_screenIndex = 6);
    (this->_s6CameraPosition = 144.0f);
    (this->_screen6Counter = 0.0f);
    (this->_creditsHeader = static_cast<::System::String*>(nullptr));
    (this->_creditsContent = static_cast<::System::String*>(nullptr));
    ::Microsoft::Xna::Framework::Vector2 position = ::Microsoft::Xna::Framework::Vector2(static_cast<float>(((this->_sequenceWidth / 2) - 80)), static_cast<float>(((this->_sequenceHeight / 2) - 72)));
    this->Sprites->Add(static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqSprite>())->__ctor(__S(277), ::Microsoft::Xna::Framework::Vector2::get_Zero(), 0, false)));
    this->Sprites->Add(static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>((this->_s6Marin = ([&]() -> ::ProjectZ::InGame::Overlay::Sequences::SeqSprite* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqSprite>())->__ctor(__S(278), ::Microsoft::Xna::Framework::Vector2(155.0f, 58.0f), 0, false); (__t1->Color = ::Microsoft::Xna::Framework::Color::get_Transparent()); return __t1; }()))));
    {
        int32_t i = 0;
        for (; (i < 24); (i++))
        {
            this->Sprites->Add(static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqAnimation>())->__ctor(__S(254), __S(96), ::Microsoft::Xna::Framework::Vector2(((position).X + static_cast<float>((16 * (i - 7)))), ((position).Y + 240.0f)), 1)));
        }
    }
    (this->_s6LinkPosition = (((position).Y + 240.0f) + 7.0f));
    this->Sprites->Add(static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>((this->_s6Link = (::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqAnimation>())->__ctor(__S(260), __S(279), ::Microsoft::Xna::Framework::Vector2(((position).X + 64.0f), this->_s6LinkPosition), 2))));
    this->Sprites->Add(static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>((this->_s6Wale = ([&]() -> ::ProjectZ::InGame::Overlay::Sequences::SeqAnimation* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqAnimation>())->__ctor(__S(280), __S(96), ::Microsoft::Xna::Framework::Vector2(32.0f, 80.0f), 2); (__t2->RoundPosition = true); return __t2; }()))));
}

auto ::ProjectZ::InGame::Overlay::Sequences::FinalSequence::Update() -> void {
    (this->_scale = ::Microsoft::Xna::Framework::MathHelper::Min((::ProjectZ::Game1::WindowWidth / 160), (::ProjectZ::Game1::WindowHeight / 144)));
    if ((this->_screenFadeCounter > this->ScreenFadeTime))
    {
        (this->_screenFadeCounter -= ::ProjectZ::Game1::DeltaTime);
        if ((this->_screenFadeCounter <= this->ScreenFadeTime))
        {
            (this->_screenFadeCounter = this->ScreenFadeTime);
            (this->_screenFadeWaitCounter = this->ScreenFadeTimeWait);
        }
    }
    else
    {
        if ((this->_screenFadeCounter == this->ScreenFadeTime))
        {
            (this->_screenFadeWaitCounter -= ::ProjectZ::Game1::DeltaTime);
            if ((this->_screenFadeWaitCounter <= 0.0f))
            {
                (this->_screenFadeCounter -= ::ProjectZ::Game1::DeltaTime);
            }
        }
        else
        {
            if ((this->_screenFadeCounter > 0.0f))
            {
                (this->_screenFadeCounter -= ::ProjectZ::Game1::DeltaTime);
            }
            else
            {
                (this->_screenFadeCounter = 0.0f);
            }
        }
    }
    switch (this->_screenIndex)
    {
    case 0:
    {
        {
            this->UpdateScreen0();
            break;
        }
    }
    case 1:
    {
        {
            this->UpdateScreen1();
            break;
        }
    }
    case 2:
    {
        {
            this->UpdateScreen2();
            break;
        }
    }
    case 3:
    {
        {
            this->UpdateScreen3();
            break;
        }
    }
    case 4:
    {
        {
            this->UpdateScreen4();
            break;
        }
    }
    case 5:
    {
        {
            this->UpdateScreen5();
            break;
        }
    }
    case 6:
    {
        {
            this->UpdateScreen6();
            break;
        }
    }
    }
    this->::ProjectZ::InGame::Overlay::Sequences::GameSequence::Update();
}

auto ::ProjectZ::InGame::Overlay::Sequences::FinalSequence::UpdateScreen0() -> void {
    (this->_screen0Counter += ::ProjectZ::Game1::DeltaTime);
    if (((this->_screen0Counter > 3000.0f) && (!this->_playedIslandSound)))
    {
        (this->_playedIslandSound = true);
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(281), true, 1.0f, 0.0f, false, 0.0f);
    }
    float percentage = ::Microsoft::Xna::Framework::MathHelper::Clamp(((this->_screen0Counter - 3000.0f) / 3000.0f), 0.0f, 1.0f);
    float sinPercentage = (1.0f - (::System::MathF::Sin((-1.4137167f + ((percentage * 3.1415927f) * 0.45f))) / ::System::MathF::Sin(-1.4137167f)));
    ::ProjectZ::InGame::Graphics::Resources::ThanosSpriteShader1->FloatParameter->set_Item(__S(282), sinPercentage);
    if (((this->_screen0Counter > (8000.0f - this->ScreenFadeTime)) && (this->_screenFadeCounter == 0.0f)))
    {
        (this->_screenFadeCounter = (this->ScreenFadeTime * 2.0f));
    }
    if ((this->_screen0Counter > 8000.0f))
    {
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(__S(251), __S(73));
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(__S(283), __S(73));
        ::ProjectZ::Game1::GameManager->InGameOverlay->CloseOverlay();
        ::ProjectZ::Game1::AudioManager->StopMusic_b(false);
        ::ProjectZ::InGame::Map::MapManager::ObjLink->InitEnding();
    }
}

auto ::ProjectZ::InGame::Overlay::Sequences::FinalSequence::UpdateSeaSounds() -> void {
    (this->_segullSoundCounter -= ::ProjectZ::Game1::DeltaTime);
    if ((this->_segullSoundCounter < 0.0f))
    {
        (this->_segullSoundCounter += static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(1500, 2500)));
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(284), true, 1.0f, 0.0f, false, 0.0f);
    }
    (this->_waveSoundCounter -= ::ProjectZ::Game1::DeltaTime);
    if ((this->_waveSoundCounter < 0.0f))
    {
        (this->_waveSoundCounter += 3500.0f);
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(285), true, 1.0f, 0.0f, false, 0.0f);
    }
}

auto ::ProjectZ::InGame::Overlay::Sequences::FinalSequence::UpdateScreen1() -> void {
    this->UpdateSeaSounds();
    (this->_screen1Counter += ::ProjectZ::Game1::DeltaTime);
    if (((this->_screen1Counter > (10000.0f - this->ScreenFadeTime)) && (this->_screenFadeCounter == 0.0f)))
    {
        (this->_screenFadeCounter = (this->ScreenFadeTime * 2.0f));
    }
    if (((this->_screen1Counter > 10000.0f) && (this->_screenFadeCounter <= this->ScreenFadeTime)))
    {
        this->InitScreen2();
        return;
    }
    (this->_fadeCounter -= ::ProjectZ::Game1::DeltaTime);
    if ((this->_fadeCounter < 0.0f))
    {
        (this->_fadeCounter = 0.0f);
    }
    float percentage = ::System::MathF::Sin((this->_fadeCounter / 1600.0f));
    (this->_screen1FadeColor->Color = (::Microsoft::Xna::Framework::Color::get_White() * percentage));
    ((this->_s1Seagull0->Position).X += (0.16666667f * ::ProjectZ::Game1::TimeMultiplier));
    ((this->_s1Seagull1->Position).X -= (0.16666667f * ::ProjectZ::Game1::TimeMultiplier));
}

auto ::ProjectZ::InGame::Overlay::Sequences::FinalSequence::UpdateScreen2() -> void {
    this->UpdateSeaSounds();
    (this->_screen2Counter += ::ProjectZ::Game1::DeltaTime);
    if (((this->_screen2Counter > (10000.0f - this->ScreenFadeTime)) && (this->_screenFadeCounter == 0.0f)))
    {
        (this->_screenFadeCounter = (this->ScreenFadeTime * 2.0f));
    }
    if (((this->_screen2Counter > 10000.0f) && (this->_screenFadeCounter <= this->ScreenFadeTime)))
    {
        this->InitScreen3();
        return;
    }
    ((this->_s2Link->Position).Y = (this->_s2LinkPosY + ::System::MathF::Round(::System::MathF::Sin((((this->_screen2Counter / 2000.0f) * 3.1415927f) * 2.0f)))));
    ((this->_s2Log0->Position).Y = (this->_s2Log0PosY + ::System::MathF::Round((0.5f + (::System::MathF::Sin(((((this->_screen2Counter - 450.0f) / 2000.0f) * 3.1415927f) * 2.0f)) * 0.5f)))));
    ((this->_s2Log1->Position).Y = (this->_s2Log1PosY + ::System::MathF::Round((0.5f + (::System::MathF::Sin(((((this->_screen2Counter + 350.0f) / 2000.0f) * 3.1415927f) * 2.0f)) * 0.5f)))));
}

auto ::ProjectZ::InGame::Overlay::Sequences::FinalSequence::UpdateScreen3() -> void {
    this->UpdateSeaSounds();
    (this->_screen3Counter += ::ProjectZ::Game1::DeltaTime);
    if (((this->_screen3Counter > 5000.0f) && (!this->_s3LinkAwoken)))
    {
        (this->_s3LinkAwoken = true);
        this->_s3Link->Animator->Play_s(__S(286));
    }
    if (((this->_screen3Counter > (17500.0f - this->ScreenFadeTime)) && (this->_screenFadeCounter == 0.0f)))
    {
        (this->_screenFadeCounter = (this->ScreenFadeTime * 2.0f));
    }
    if (((this->_screen3Counter > 17500.0f) && (this->_screenFadeCounter <= this->ScreenFadeTime)))
    {
        this->InitScreen4();
    }
    ((this->_s3Shadow->Position).Y = (this->_s3LinkPosY + ::System::MathF::Round((::System::MathF::Sin((((this->_screen3Counter / 3300.0f) * 3.1415927f) * 2.0f)) * 6.0f))));
    ((this->_s3Link->Position).Y = (this->_s3LinkPosY + ::System::MathF::Round((::System::MathF::Sin((((this->_screen3Counter / 3300.0f) * 3.1415927f) * 2.0f)) * 6.0f))));
    ((this->_s3Log->Position).Y = (this->_s3LogPosY + ::System::MathF::Round((0.5f + (::System::MathF::Sin(((((this->_screen3Counter + 250.0f) / 3300.0f) * 3.1415927f) * 2.0f)) * 1.5f)))));
    ((this->_s3Barrel0->Position).Y = (this->_s3Barrel0PosY + ::System::MathF::Round((::System::MathF::Sin((((((this->_screen3Counter + 750.0f) + 0.0f) / 3300.0f) * 3.1415927f) * 2.0f)) * 2.0f))));
    ((this->_s3Barrel1->Position).Y = (this->_s3Barrel1PosY + ::System::MathF::Round((::System::MathF::Sin((((((this->_screen3Counter + 750.0f) + 200.0f) / 3300.0f) * 3.1415927f) * 2.0f)) * 2.0f))));
    ((this->_s3Seagull->Position).X += (0.5f * ::ProjectZ::Game1::TimeMultiplier));
    ((this->_s3Seagull->Position).Y -= (0.33333334f * ::ProjectZ::Game1::TimeMultiplier));
}

auto ::ProjectZ::InGame::Overlay::Sequences::FinalSequence::UpdateScreen4() -> void {
    (this->_screen4Counter += ::ProjectZ::Game1::DeltaTime);
    if (((this->_screen4Counter > (25500.0f - this->ScreenFadeTime)) && (this->_screenFadeCounter == 0.0f)))
    {
        (this->_screenFadeCounter = (this->ScreenFadeTime * 2.0f));
    }
    if (((this->_screen4Counter > 25500.0f) && (this->_screenFadeCounter <= this->ScreenFadeTime)))
    {
        this->InitScreen5();
    }
    if (((!this->_s4MoveCamera) && (this->_screen4Counter > 7500.0f)))
    {
        (this->_s4Brightness = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::MoveToTarget_f_f_f(this->_s4Brightness, 155.0f, (6.0f * ::ProjectZ::Game1::TimeMultiplier)));
    }
    if ((this->_screen4Counter > 10500.0f))
    {
        (this->_s4MoveCamera = true);
    }
    if (this->_s4MoveCamera)
    {
        float cameraPercentage = (0.5f + (::System::MathF::Sin((-1.5707964f + (::Microsoft::Xna::Framework::MathHelper::Clamp(((this->_screen4Counter - 10500.0f) / 4500.0f), 0.0f, 1.0f) * 3.1415927f))) / 2.0f));
        (this->_s4CameraPosition = ::Microsoft::Xna::Framework::MathHelper::Lerp(720.0f, 0.0f, cameraPercentage));
    }
    (this->_cameraPosition = ::Microsoft::Xna::Framework::Vector2(0.0f, this->_s4CameraPosition));
    if ((this->_s4CameraPosition < 144.0f))
    {
        ((this->_s4Wale->Position).Y -= (0.125f * ::ProjectZ::Game1::TimeMultiplier));
    }
    if (((!this->_s4LookedUp) && (this->_screen4Counter > 8800.0f)))
    {
        (this->_s4LookedUp = true);
        this->_s4Link->Animator->Play_s(__S(287));
    }
    if (((!this->_playedWaleSound0) && ((this->_s4Wale->Position).Y < 62.0f)))
    {
        (this->_playedWaleSound0 = true);
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(288), true, 1.0f, 0.0f, false, 0.0f);
    }
    if (((!this->_playedWaleSound1) && ((this->_s4Wale->Position).Y < 32.0f)))
    {
        (this->_playedWaleSound1 = true);
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(288), true, 1.0f, 0.0f, false, 0.0f);
    }
    if (((this->_s4Wale->Position).Y < 24.0f))
    {
        (this->_s4Sun0->Color = ::Microsoft::Xna::Framework::Color::get_White());
        (this->_s4Brightness = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::MoveToTarget_f_f_f(this->_s4Brightness, 255.0f, (2.0f * ::ProjectZ::Game1::TimeMultiplier)));
    }
    if (((this->_s4Wale->Position).Y < 15.0f))
    {
        (this->_s4Sun1->Color = ::Microsoft::Xna::Framework::Color::get_White());
    }
    if (((this->_s4Wale->Position).Y < 10.0f))
    {
        (this->_s4Sun2->Color = ::Microsoft::Xna::Framework::Color::get_White());
    }
    ((this->_s4Link->Position).Y = (this->_s4LinkPosY + ::System::MathF::Round((::System::MathF::Sin((((this->_screen4Counter / 3300.0f) * 3.1415927f) * 2.0f)) * 4.0f))));
    ::Microsoft::Xna::Framework::Color colorBrightness = ::Microsoft::Xna::Framework::Color(static_cast<int32_t>(this->_s4Brightness), static_cast<int32_t>(this->_s4Brightness), static_cast<int32_t>(this->_s4Brightness));
    (this->_s4Link->Color = colorBrightness);
    (this->_s4Background->Color = colorBrightness);
    {
        int32_t i = 0;
        for (; (i < this->_s4Water->get_Length()); (i++))
        {
            (this->_s4Water->at(i)->Color = colorBrightness);
        }
    }
}

auto ::ProjectZ::InGame::Overlay::Sequences::FinalSequence::UpdateScreen5() -> void {
    (this->_screen5Counter += ::ProjectZ::Game1::DeltaTime);
    if (((this->_screen5Counter > 3500.0f) && (!this->_screen5Smile)))
    {
        (this->_screen5Smile = true);
        this->_s5Link->Animator->Play_s(__S(289));
    }
    if (((this->_screen5Counter > (14000.0f - this->ScreenFadeTime)) && (this->_screenFadeCounter == 0.0f)))
    {
        (this->_screenFadeCounter = (this->ScreenFadeTime * 2.0f));
    }
    if (((this->_screen5Counter > 14000.0f) && (this->_screenFadeCounter <= this->ScreenFadeTime)))
    {
        this->InitScreen6();
    }
    int32_t brighness = (155 + static_cast<int32_t>((100.0f * ::Microsoft::Xna::Framework::MathHelper::Clamp(((this->_screen5Counter - 750.0f) / 500.0f), 0.0f, 1.0f))));
    (this->_s5Link->Color = ::Microsoft::Xna::Framework::Color(brighness, brighness, brighness));
    float posY = ::System::MathF::Ceiling(((static_cast<float>((::ProjectZ::Game1::WindowHeight - (this->_sequenceHeight * this->_scale))) / 2.0f) / static_cast<float>(this->_scale)));
    if ((posY > 0.0f))
    {
        (posY = 0.0f);
    }
    ((this->_s5Link->Position).Y = ((static_cast<float>(this->_sequenceHeight) + posY) + ::System::MathF::Round((2.0f + (::System::MathF::Sin((((this->_screen5Counter / 3000.0f) * 3.1415927f) * 2.0f)) * 2.0f)))));
    ((this->_s5Background->Position).Y = posY);
}

auto ::ProjectZ::InGame::Overlay::Sequences::FinalSequence::UpdateScreen6() -> void {
    if (this->_finishedCredits)
    {
        ::ProjectZ::InGame::SaveLoad::AchievementManager::Earn(108, true);
        if (this->_marinEndingTriggered)
        {
            if (this->_marinEnding)
            {
                ::ProjectZ::InGame::SaveLoad::AchievementManager::Earn(109, true);
            }
            (this->_screen6Counter += ::ProjectZ::Game1::DeltaTime);
            if (((this->_screen6Counter > 7500.0f) && (!this->_marinSeagull)))
            {
                (this->_marinSeagull = true);
                (this->_marSeagull = (::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqAnimation>())->__ctor(__S(266), __S(96), ::Microsoft::Xna::Framework::Vector2(((this->_s6Marin->Position).X + 25.0f), ((this->_s6Marin->Position).Y + 33.0f)), 2));
                (this->_marSeagull->Color = (::Microsoft::Xna::Framework::Color::get_White() * 0.0f));
                this->Sprites->Add(static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>(this->_marSeagull));
                ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(290), true, 1.0f, 0.0f, false, 0.0f);
            }
            if ((this->_screen6Counter <= 7500.0f))
            {
                float fadeInDuration = 2250.0f;
                float t = ::System::Math::Min((this->_screen6Counter / fadeInDuration), 1.0f);
                (this->_s6MarinTransparency = ::Microsoft::Xna::Framework::MathHelper::Lerp(0.0f, 1.0f, t));
                if ((static_cast<::System::Object*>(this->_marSeagull) != static_cast<::System::Object*>(nullptr)))
                {
                    (this->_marSeagull->Color = (::Microsoft::Xna::Framework::Color::get_White() * 0.0f));
                }
                ::ProjectZ::Game1::AudioManager->SetMusicVolumeMultiplier(t);
            }
            else
            {
                if (((this->_screen6Counter > 7500.0f) && (this->_screen6Counter <= 12000.0f)))
                {
                    float t = ((this->_screen6Counter - 7500.0f) / 4500.0f);
                    (this->_s6MarinTransparency = ::Microsoft::Xna::Framework::MathHelper::Lerp(1.0f, 0.0f, t));
                    float seagullAlpha = ::Microsoft::Xna::Framework::MathHelper::Lerp(0.0f, 1.0f, t);
                    if ((static_cast<::System::Object*>(this->_marSeagull) != static_cast<::System::Object*>(nullptr)))
                    {
                        (this->_marSeagull->Color = (::Microsoft::Xna::Framework::Color::get_White() * seagullAlpha));
                    }
                    ::ProjectZ::Game1::AudioManager->SetMusicVolumeMultiplier((1.0f - t));
                }
                else
                {
                    (this->_s6MarinTransparency = 0.0f);
                    if ((static_cast<::System::Object*>(this->_marSeagull) != static_cast<::System::Object*>(nullptr)))
                    {
                        (this->_marSeagull->Color = ::Microsoft::Xna::Framework::Color::get_White());
                    }
                    ::ProjectZ::Game1::AudioManager->SetMusicVolumeMultiplier(0.0f);
                }
            }
            if (((this->_screen6Counter > 12500.0f) && (!this->_marinSeagullScree->at(0))))
            {
                ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(284), true, 1.0f, 0.0f, false, 0.0f);
                (this->_marinSeagullScree->at(0) = true);
            }
            if (((this->_screen6Counter > 14500.0f) && (!this->_marinSeagullScree->at(1))))
            {
                ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(284), true, 1.0f, 0.0f, false, 0.0f);
                (this->_marinSeagullScree->at(1) = true);
            }
            if (((this->_screen6Counter > 16500.0f) && (!this->_marinSeagullScree->at(2))))
            {
                ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(284), true, 1.0f, 0.0f, false, 0.0f);
                (this->_marinSeagullScree->at(2) = true);
            }
            if (((this->_screen6Counter > 14200.0f) && (static_cast<::System::Object*>(this->_marSeagull) != static_cast<::System::Object*>(nullptr))))
            {
                ((this->_marSeagull->Position).X += (0.5f * ::ProjectZ::Game1::TimeMultiplier));
                ((this->_marSeagull->Position).Y -= (0.36363637f * ::ProjectZ::Game1::TimeMultiplier));
            }
            (this->_s6Marin->Color = (::Microsoft::Xna::Framework::Color::get_White() * this->_s6MarinTransparency));
            if ((this->_screen6Counter > 20000.0f))
            {
                {
                    int32_t i = 0;
                    for (; (i < this->_marinSeagullScree->get_Length()); (i++))
                    {
                        (this->_marinSeagullScree->at(i) = false);
                    }
                }
                (this->_screen6Counter = 0.0f);
                (this->_marSeagull = static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqAnimation*>(nullptr));
                (this->_marinSeagull = false);
                this->ExitToIntro();
            }
        }
        if ((::ProjectZ::InGame::Controls::ControlHandler::ButtonPressed(::ProjectZ::InGame::Controls::CButtons::Start, false) || ::ProjectZ::InGame::Controls::ControlHandler::ButtonPressed(::ProjectZ::InGame::Controls::ControlHandler::ConfirmButton, false)))
        {
            if ((this->_marinEnding || ::ProjectZ::InGame::Things::GameSettings::Unmissables))
            {
                (this->_creditsHeader = static_cast<::System::String*>(nullptr));
                (this->_creditsContent = static_cast<::System::String*>(nullptr));
                (this->_marinEndingTriggered = true);
                ::ProjectZ::Game1::AudioManager->SetMusic(46, 2, true);
            }
            else
            {
                this->ExitToIntro();
            }
        }
        return;
    }
    (this->_screen6Counter += ::ProjectZ::Game1::DeltaTime);
    if ((this->_screen6Counter > 72500.0f))
    {
        (this->_s6CameraPosition -= (0.125f * ::ProjectZ::Game1::TimeMultiplier));
        if ((this->_s6CameraPosition < 0.0f))
        {
            (this->_s6CameraPosition = 0.0f);
        }
    }
    (this->_cameraPosition = ::Microsoft::Xna::Framework::Vector2(0.0f, this->_s6CameraPosition));
    ((this->_s6Link->Position).Y = (this->_s6LinkPosition + ::System::MathF::Round((::System::MathF::Sin((((this->_screen6Counter / 3000.0f) * 3.1415927f) * 2.0f)) * 2.0f))));
    if ((this->_s6CameraPosition < 128.0f))
    {
        ((this->_s6Wale->Position).X += (0.125f * ::ProjectZ::Game1::TimeMultiplier));
        ((this->_s6Wale->Position).Y -= (0.03125f * ::ProjectZ::Game1::TimeMultiplier));
    }
    {
        (this->_creditCounter += ::ProjectZ::Game1::DeltaTime);
        if ((this->_creditCounter > 3350.0f))
        {
            (this->_creditCounter -= 3350.0f);
            if ((!this->NextCredits()))
            {
                (this->_screen6Counter = 0.0f);
                (this->_finishedCredits = true);
            }
        }
    }
}

auto ::ProjectZ::InGame::Overlay::Sequences::FinalSequence::ExitToIntro() -> void {
    ::ProjectZ::InGame::Map::MapManager::Camera->StopOffset();
    ::ProjectZ::InGame::SaveLoad::SaveGameSaveLoad::ClearSaveState();
    ::ProjectZ::Game1::GameManager->SaveManager->RevertHistory();
    ::ProjectZ::Game1::GameManager->SaveManager->DisableHistory();
    ::ProjectZ::Game1::GameManager->SaveManager->RemoveString(__S(291));
    ::ProjectZ::Game1::GameManager->SaveManager->RemoveString(__S(292));
    ::ProjectZ::Game1::GameManager->SaveManager->RemoveString(__S(293));
    ::ProjectZ::Game1::ScreenManager->ChangeScreen(__S(294));
    ::ProjectZ::Game1::GameManager->InGameOverlay->CloseOverlay();
    (::ProjectZ::Game1::GameManager->GameCleared = true);
    ::ProjectZ::InGame::SaveLoad::SaveGameSaveLoad::SaveGame(::ProjectZ::Game1::GameManager, true);
    ::ProjectZ::InGame::Map::MapManager::ObjLink->DisableOptions(false);
}

auto ::ProjectZ::InGame::Overlay::Sequences::FinalSequence::NextCredits() -> bool {
    (this->_creditsContentIndex++);
    ::System::String* newContent = ::ProjectZ::Game1::LanguageManager->GetString(::System::String::Concat(::System::String::Concat(::System::String::Concat(__S(295), ::System::ToStr(this->_creditsHeaderIndex)), __S(97)), ::System::ToStr(this->_creditsContentIndex)), static_cast<::System::String*>(nullptr), true, false);
    if (::System::String::op_Equality(newContent, static_cast<::System::String*>(nullptr)))
    {
        (this->_creditsHeaderIndex++);
        ::System::String* newHeader = ::ProjectZ::Game1::LanguageManager->GetString(::System::String::Concat(__S(295), ::System::ToStr(this->_creditsHeaderIndex)), static_cast<::System::String*>(nullptr), true, false);
        if (!::System::String::op_Equality(newHeader, static_cast<::System::String*>(nullptr)))
        {
            (this->_creditsHeader = newHeader);
            (this->_creditsContentIndex = 0);
            (this->_creditsContent = ::ProjectZ::Game1::LanguageManager->GetString(::System::String::Concat(::System::String::Concat(::System::String::Concat(__S(295), ::System::ToStr(this->_creditsHeaderIndex)), __S(97)), ::System::ToStr(this->_creditsContentIndex)), static_cast<::System::String*>(nullptr), true, false));
        }
        else
        {
            return false;
        }
    }
    else
    {
        (this->_creditsContent = newContent);
    }
    return true;
}

auto ::ProjectZ::InGame::Overlay::Sequences::FinalSequence::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch, float transparency) -> void {
    this->::ProjectZ::InGame::Overlay::Sequences::GameSequence::Draw(spriteBatch, transparency);
    this->DrawSidebars(spriteBatch);
    if ((this->_screenFadeCounter > 0.0f))
    {
        float percentage = ::System::MathF::Sin(((this->_screenFadeCounter / (this->ScreenFadeTime * 2.0f)) * 3.1415927f));
        spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprWhite, ::Microsoft::Xna::Framework::Rectangle(0, 0, ::ProjectZ::Game1::WindowWidth, ::ProjectZ::Game1::WindowHeight), (::Microsoft::Xna::Framework::Color::get_White() * percentage));
    }
}

auto ::ProjectZ::InGame::Overlay::Sequences::FinalSequence::DrawScaled(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    if ((this->_screenIndex != 6))
    {
        return;
    }
    if (!::System::String::op_Equality(this->_creditsHeader, static_cast<::System::String*>(nullptr)))
    {
        ::Microsoft::Xna::Framework::Vector2 textSize = ::ProjectZ::InGame::Graphics::Resources::FontCreditsHeader->MeasureString(this->_creditsHeader);
        ::Microsoft::Xna::Framework::Vector2 position = ::Microsoft::Xna::Framework::Vector2(::System::MathF::Round(((static_cast<float>(this->_sequenceWidth) / 2.0f) - ((textSize).X / 2.0f))), ((this->_cameraPosition).Y + 66.0f));
        spriteBatch->DrawString(::ProjectZ::InGame::Graphics::Resources::FontCreditsHeader, this->_creditsHeader, position, ::Microsoft::Xna::Framework::Color::get_White());
    }
    if (!::System::String::op_Equality(this->_creditsContent, static_cast<::System::String*>(nullptr)))
    {
        ::Microsoft::Xna::Framework::Vector2 textSize = ::ProjectZ::InGame::Graphics::Resources::FontCredits->MeasureString(this->_creditsContent);
        ::Microsoft::Xna::Framework::Vector2 position = ::Microsoft::Xna::Framework::Vector2(::System::MathF::Round(((static_cast<float>(this->_sequenceWidth) / 2.0f) - ((textSize).X / 2.0f))), ((this->_cameraPosition).Y + 88.0f));
        spriteBatch->DrawString(::ProjectZ::InGame::Graphics::Resources::FontCredits, this->_creditsContent, position, ::Microsoft::Xna::Framework::Color::get_White());
    }
}

auto ::ProjectZ::InGame::Overlay::Sequences::FinalSequence::DrawSidebars(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    int32_t width = static_cast<int32_t>(::System::MathF::Ceiling(static_cast<float>(((::ProjectZ::Game1::WindowWidth - (this->_sequenceWidth * this->_scale)) / 2))));
    if ((width > 0))
    {
        spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprWhite, ::Microsoft::Xna::Framework::Rectangle(0, 0, width, ::ProjectZ::Game1::WindowHeight), ::Microsoft::Xna::Framework::Color::get_Black());
        spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprWhite, ::Microsoft::Xna::Framework::Rectangle(((::ProjectZ::Game1::WindowWidth / 2) + ((this->_sequenceWidth / 2) * this->_scale)), 0, (width + 1), ::ProjectZ::Game1::WindowHeight), ::Microsoft::Xna::Framework::Color::get_Black());
    }
    int32_t height = static_cast<int32_t>(::System::MathF::Ceiling(static_cast<float>(((::ProjectZ::Game1::WindowHeight - (this->_sequenceHeight * this->_scale)) / 2))));
    if ((height > 0))
    {
        spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprWhite, ::Microsoft::Xna::Framework::Rectangle(0, 0, ::ProjectZ::Game1::WindowWidth, height), ::Microsoft::Xna::Framework::Color::get_Black());
        spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprWhite, ::Microsoft::Xna::Framework::Rectangle(0, ((::ProjectZ::Game1::WindowHeight / 2) + ((this->_sequenceHeight / 2) * this->_scale)), ::ProjectZ::Game1::WindowWidth, (height + 1)), ::Microsoft::Xna::Framework::Color::get_Black());
    }
}

// ---- ItemManager.cs
auto ::ProjectZ::InGame::Things::ItemManager::Load() -> void {
    this->_items->Clear();
    this->_items->Add(__S(102), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(102)), static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), false, __S(102), static_cast<::System::String*>(nullptr), __S(478), -1, false, 0, 1, 9, 1, false, false, false, false, ::ProjectZ::InGame::Things::GameSettings::SwGrabSmallKey, 0, 250, 8, 14, -1, 0));
    this->_items->Add(__S(479), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(102)), static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), false, __S(102), __S(102), __S(480), -1, true, 0, 1, 0, 1, false, false, false, false, false, 0, 250, 8, 14, -1, 0));
    this->_items->Add(__S(101), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(101)), static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), false, __S(101), __S(101), __S(480), -1, true, -1, 0, 1, 2, false, false, false, false, false, 0, 250, -1, -1, 0, 0));
    this->_items->Add(__S(99), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(99)), static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), false, __S(99), __S(99), __S(480), -1, true, 0, 1, 1, 2, false, false, false, false, false, 0, 250, -1, -1, 0, 0));
    this->_items->Add(__S(98), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(98)), static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), false, __S(98), __S(98), __S(480), -1, true, 0, 1, 1, 2, false, false, false, false, false, 0, 250, -1, -1, 0, 0));
    this->_items->Add(__S(100), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(100)), static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), false, __S(100), __S(100), __S(480), -1, true, 0, 1, 1, 2, false, false, false, false, false, 0, 250, -1, -1, 0, 0));
    this->_items->Add(__S(115), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(115)), static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), false, __S(115), __S(115), __S(480), -1, true, 0, 1, 1, 2, false, false, false, false, false, 0, 250, -1, -1, 0, 0));
    this->_items->Add(__S(481), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), false, __S(115), static_cast<::System::String*>(nullptr), __S(480), -1, true, 0, 1, 0, 2, false, false, false, false, false, 1, 250, -1, -1, 0, 0));
    this->_items->Add(__S(117), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(117)), ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(482)), false, __S(117), __S(387), __S(478), -1, false, 0, 1, 0, 2, false, false, false, false, ::ProjectZ::InGame::Things::GameSettings::SwGrabNormal, 0, 250, 8, 14, 0, 0));
    this->_items->Add(__S(483), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(117)), ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(482)), false, __S(117), __S(387), __S(480), -1, true, 0, 1, 0, 2, false, false, false, false, false, 0, 250, -1, -1, 0, 0));
    this->_items->Add(__S(484), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(485)), static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), false, __S(117), __S(387), __S(478), -1, false, 0, 1, 0, 2, false, false, false, false, false, 3, 250, 10, 10, 3, -2));
    this->_items->Add(__S(118), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(486)), ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(118)), false, __S(118), __S(118), __S(487), -1, true, 0, 1, 0, 2, false, false, false, false, ::ProjectZ::InGame::Things::GameSettings::SwGrabWorldItem, 1, 1500, 8, 15, 0, 0));
    this->_items->Add(__S(488), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(488)), static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), false, __S(488), __S(488), static_cast<::System::String*>(nullptr), -1, false, 0, 1, 1, 2, true, false, false, true, ::ProjectZ::InGame::Things::GameSettings::SwGrabWorldItem, 1, 1500, 16, 16, 0, 0));
    this->_items->Add(__S(489), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(489)), static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), false, __S(489), __S(489), static_cast<::System::String*>(nullptr), -1, false, 0, 1, 1, 2, true, false, false, true, ::ProjectZ::InGame::Things::GameSettings::SwGrabWorldItem, 1, 1500, 16, 16, 0, 0));
    this->_items->Add(__S(490), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(490)), static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), false, __S(490), __S(490), static_cast<::System::String*>(nullptr), -1, false, 0, 1, 1, 2, true, false, false, true, ::ProjectZ::InGame::Things::GameSettings::SwGrabWorldItem, 1, 1500, 16, 16, 0, 0));
    this->_items->Add(__S(491), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(491)), static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), false, __S(491), __S(491), static_cast<::System::String*>(nullptr), -1, false, 0, 1, 1, 2, true, false, false, true, ::ProjectZ::InGame::Things::GameSettings::SwGrabWorldItem, 1, 1500, 16, 16, 0, 0));
    this->_items->Add(__S(492), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(492)), static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), false, __S(492), __S(492), static_cast<::System::String*>(nullptr), -1, false, 0, 1, 1, 2, true, false, false, true, ::ProjectZ::InGame::Things::GameSettings::SwGrabWorldItem, 1, 1500, 16, 16, 0, 0));
    this->_items->Add(__S(493), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(493)), static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), false, __S(493), __S(493), static_cast<::System::String*>(nullptr), -1, false, 0, 1, 1, 2, true, false, false, true, ::ProjectZ::InGame::Things::GameSettings::SwGrabWorldItem, 1, 1500, 16, 16, 0, 0));
    this->_items->Add(__S(456), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(456)), static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), false, __S(456), __S(456), static_cast<::System::String*>(nullptr), -1, false, 0, 1, 1, 2, true, false, false, true, ::ProjectZ::InGame::Things::GameSettings::SwGrabWorldItem, 1, 1500, 16, 16, 0, 0));
    this->_items->Add(__S(457), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(457)), static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), false, __S(457), __S(457), static_cast<::System::String*>(nullptr), -1, false, 0, 1, 1, 2, true, false, false, true, ::ProjectZ::InGame::Things::GameSettings::SwGrabWorldItem, 1, 1500, 16, 16, 0, 0));
    this->_items->Add(__S(494), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(494)), static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), false, __S(494), __S(495), __S(487), -1, true, 0, 1, 1, 2, false, true, false, false, false, 1, 250, 12, 12, 0, -1));
    this->_items->Add(__S(496), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(496)), static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), false, __S(496), static_cast<::System::String*>(nullptr), __S(487), -1, true, 0, 1, 1, 2, false, true, false, false, false, 1, 250, 12, 12, 0, -1));
    this->_items->Add(__S(497), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(497)), static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), false, __S(497), static_cast<::System::String*>(nullptr), __S(487), -1, true, 0, 1, 1, 2, false, true, false, false, false, 1, 250, 12, 12, 0, -1));
    this->_items->Add(__S(498), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(498)), static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), false, __S(498), static_cast<::System::String*>(nullptr), __S(487), -1, true, 0, 1, 1, 2, false, true, false, false, false, 1, 250, 12, 12, 0, -1));
    this->_items->Add(__S(499), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(499)), static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), false, __S(499), __S(499), __S(487), -1, true, 0, 1, 1, 2, false, true, false, false, false, 1, 250, 12, 12, 0, -1));
    this->_items->Add(__S(500), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(500)), ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(501)), false, __S(500), __S(500), __S(487), -1, true, 0, 1, 1, 2, false, true, false, false, false, 1, 250, 12, 12, 0, -1));
    this->_items->Add(__S(502), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(502)), static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), false, __S(502), __S(503), __S(487), -1, true, 0, 1, 1, 2, false, true, false, false, false, 1, 250, 12, 12, 0, -1));
    this->_items->Add(__S(504), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(504)), static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), false, __S(504), __S(504), __S(487), -1, true, 0, 1, 1, 2, false, true, false, false, false, 1, 250, 12, 12, 0, -1));
    this->_items->Add(__S(505), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(505)), static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), false, __S(505), __S(505), __S(487), -1, true, 0, 1, 1, 2, false, true, false, false, false, 1, 250, 12, 12, 0, -1));
    this->_items->Add(__S(506), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(506)), static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), false, __S(506), __S(506), __S(487), -1, true, 0, 1, 1, 2, false, true, false, false, false, 1, 250, 12, 12, 0, -1));
    this->_items->Add(__S(507), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(507)), static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), false, __S(507), __S(507), __S(487), -1, true, 0, 1, 1, 2, false, true, false, false, false, 1, 250, 12, 12, 0, -1));
    this->_items->Add(__S(508), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(508)), static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), false, __S(508), __S(508), __S(487), -1, true, 0, 1, 1, 2, false, true, false, false, false, 1, 250, 12, 12, 0, -1));
    this->_items->Add(__S(509), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(509)), static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), false, __S(509), __S(509), __S(487), -1, true, 0, 1, 1, 2, false, true, false, false, false, 1, 250, 12, 12, 0, -1));
    this->_items->Add(__S(436), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(436)), static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), false, __S(436), __S(436), __S(487), -1, true, 0, 1, 1, 2, false, true, false, false, ::ProjectZ::InGame::Things::GameSettings::SwGrabWorldItem, 1, 250, 12, 12, 0, -1));
    this->_items->Add(__S(316), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(510)), static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), false, __S(316), __S(511), __S(487), -1, true, 0, 1, 1, 2, false, false, false, false, false, 1, 250, -1, -1, 0, 0));
    this->_items->Add(__S(512), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(510)), static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), false, __S(512), __S(512), static_cast<::System::String*>(nullptr), -1, false, 0, 1, 1, 2, false, false, false, false, false, 0, 250, -1, -1, 0, 0));
    this->_items->Add(__S(513), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(510)), static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), false, __S(513), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), -1, false, 0, 1, 1, 2, false, false, false, false, false, 0, 250, -1, -1, 0, 0));
    this->_items->Add(__S(77), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(514)), static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), false, __S(77), static_cast<::System::String*>(nullptr), __S(515), -1, false, 0, 1, 999, 2, false, false, false, false, ::ProjectZ::InGame::Things::GameSettings::SwGrabNormal, 0, 250, 8, 14, -1, 0));
    this->_items->Add(__S(516), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(516)), static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), true, __S(77), static_cast<::System::String*>(nullptr), __S(515), -1, false, 0, 5, 0, 2, false, false, false, false, false, 0, 250, 8, 14, -1, 0));
    this->_items->Add(__S(517), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(518)), static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), false, __S(77), static_cast<::System::String*>(nullptr), __S(515), -1, false, 0, 5, 0, 2, false, false, false, false, false, 0, 250, 8, 14, -1, 0));
    this->_items->Add(__S(519), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(514)), static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), false, __S(77), static_cast<::System::String*>(nullptr), __S(515), -1, false, 0, 10, 0, 2, false, false, false, false, false, 0, 250, 8, 14, -1, 0));
    this->_items->Add(__S(392), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), false, __S(77), __S(392), __S(480), -1, true, 0, 20, 0, 2, false, false, false, false, false, 0, 250, 8, 14, -1, 0));
    this->_items->Add(__S(393), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(518)), static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), false, __S(77), __S(393), __S(515), -1, false, 0, 30, 0, 2, false, false, false, false, false, 0, 250, 8, 14, -1, 0));
    this->_items->Add(__S(394), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), false, __S(77), __S(394), __S(480), -1, true, 0, 50, 0, 2, false, false, false, false, false, 0, 250, 8, 14, -1, 0));
    this->_items->Add(__S(395), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), false, __S(77), __S(395), __S(480), -1, true, 0, 100, 0, 2, false, false, false, false, false, 0, 250, 8, 14, -1, 0));
    this->_items->Add(__S(396), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(514)), static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), false, __S(77), __S(396), __S(480), -1, true, 0, 200, 0, 2, false, false, false, false, false, 0, 250, 8, 14, -1, 0));
    this->_items->Add(__S(82), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(82)), static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), false, __S(82), static_cast<::System::String*>(nullptr), __S(520), -1, false, 0, 1, 999, 2, false, false, false, false, ::ProjectZ::InGame::Things::GameSettings::SwGrabNormal, 0, 250, 8, 7, -1, 0));
    this->_items->Add(__S(521), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(82)), static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), false, __S(82), __S(82), __S(520), -1, false, 0, 1, 999, 2, false, false, false, false, false, 0, 250, 8, 7, -1, 0));
    this->_items->Add(__S(522), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(82)), static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), false, __S(82), static_cast<::System::String*>(nullptr), __S(478), -1, false, 0, 3, 999, 2, false, false, false, false, ::ProjectZ::InGame::Things::GameSettings::SwGrabNormal, 0, 250, 8, 7, -1, 0));
    this->_items->Add(__S(119), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(119)), static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), false, __S(119), __S(119), __S(487), -1, true, 0, 1, 99, 2, false, false, false, false, ::ProjectZ::InGame::Things::GameSettings::SwGrabWorldItem, 1, 250, 12, 12, 2, -2));
    this->_items->Add(__S(523), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), false, __S(119), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), -1, false, 0, 1, 0, 2, false, false, false, false, false, 0, 250, 12, 12, 2, -2));
    this->_items->Add(__S(438), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(438)), static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), false, __S(438), __S(438), static_cast<::System::String*>(nullptr), -1, false, 0, 4, 0, 2, false, false, false, false, ::ProjectZ::InGame::Things::GameSettings::SwGrabWorldItem, 1, 1750, 12, 12, 1, 0));
    this->_items->Add(__S(524), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(524)), static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), false, __S(524), __S(524), __S(487), -1, true, 0, 1, 1, 2, false, false, false, false, ::ProjectZ::InGame::Things::GameSettings::SwGrabWorldItem, 1, 250, 8, 14, 0, 0));
    this->_items->Add(__S(525), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(525)), static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), false, __S(525), __S(525), __S(487), -1, true, 0, 1, 1, 2, false, false, false, false, ::ProjectZ::InGame::Things::GameSettings::SwGrabWorldItem, 1, 250, 8, 14, 0, 0));
    this->_items->Add(__S(526), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(526)), static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), false, __S(526), __S(526), __S(487), -1, true, 0, 1, 1, 2, false, false, false, false, ::ProjectZ::InGame::Things::GameSettings::SwGrabWorldItem, 1, 250, 8, 14, 0, 0));
    this->_items->Add(__S(527), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(527)), static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), false, __S(527), __S(527), __S(487), -1, true, 0, 1, 1, 2, false, false, false, false, ::ProjectZ::InGame::Things::GameSettings::SwGrabWorldItem, 1, 250, 8, 14, 0, 0));
    this->_items->Add(__S(528), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(528)), static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), false, __S(528), __S(528), __S(487), -1, true, 0, 1, 1, 2, false, false, false, false, ::ProjectZ::InGame::Things::GameSettings::SwGrabWorldItem, 1, 250, 8, 14, 0, 0));
    this->_items->Add(__S(390), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(390)), static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), false, __S(390), __S(390), __S(529), -1, false, 0, 0, 0, 2, false, false, false, false, ::ProjectZ::InGame::Things::GameSettings::SwGrabNormal, 2, 250, 8, 14, 0, 0));
    this->_items->Add(__S(391), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(391)), static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), false, __S(391), __S(391), __S(529), -1, false, 0, 0, 0, 2, false, false, false, false, ::ProjectZ::InGame::Things::GameSettings::SwGrabNormal, 2, 250, 12, 12, 0, 0));
    this->_items->Add(__S(530), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(531)), static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), false, __S(530), __S(391), __S(529), -1, false, 0, 0, 0, 2, false, false, false, false, false, 2, 250, -1, -1, 0, 0));
    this->_items->Add(__S(532), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(533)), static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), false, __S(532), __S(391), __S(529), -1, false, 0, 0, 0, 2, false, false, false, false, false, 2, 250, -1, -1, 0, 0));
    this->_items->Add(__S(406), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(406)), static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), false, __S(406), __S(534), static_cast<::System::String*>(nullptr), -1, false, 1, 1, 1, 2, false, false, true, true, false, 1, 4000, 8, 16, 0, 0));
    this->_items->Add(__S(407), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(407)), ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(535)), false, __S(407), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), -1, false, 2, 1, 1, 2, false, false, true, false, false, 2, 250, -1, -1, 0, 0));
    this->_items->Add(__S(80), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(80)), static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), false, __S(80), __S(536), __S(487), -1, true, 1, 1, 1, 2, false, false, true, false, false, 1, 250, 8, 10, 0, 0));
    this->_items->Add(__S(537), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(80)), static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), false, __S(80), __S(80), __S(478), -1, false, 1, 1, 1, 2, false, false, true, false, false, 0, 250, 8, 10, 0, 0));
    this->_items->Add(__S(477), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(80)), static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), false, __S(80), static_cast<::System::String*>(nullptr), __S(478), -1, false, 1, 1, 1, 2, false, false, true, false, ::ProjectZ::InGame::Things::GameSettings::SwGrabNormal, 0, 250, 8, 10, 0, 0));
    this->_items->Add(__S(81), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(538)), static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), false, __S(81), __S(81), __S(487), -1, true, 2, 1, 1, 2, false, false, true, false, false, 1, 250, -1, -1, 0, 0));
    this->_items->Add(__S(437), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(437)), ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(539)), false, __S(437), __S(437), __S(487), -1, true, -1, 1, 1, 2, false, false, true, false, ::ProjectZ::InGame::Things::GameSettings::SwGrabWorldItem, 1, 250, 10, 11, 0, 0));
    this->_items->Add(__S(408), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(408)), static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), false, __S(408), __S(408), __S(487), -1, true, -1, 1, 1, 2, false, false, true, false, false, 0, 250, -1, -1, 0, 0));
    this->_items->Add(__S(409), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(540)), (::ProjectZ::InGame::Things::GameSettings::ClassicSprites ? ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(409)) : ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(540))), false, __S(409), __S(541), __S(487), -1, true, 1, 1, 1, 2, false, false, true, false, false, 1, 250, -1, -1, 0, 0));
    this->_items->Add(__S(410), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(542)), static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), false, __S(410), __S(543), __S(487), -1, true, 2, 1, 1, 2, false, false, true, false, false, 1, 250, -1, -1, 0, 0));
    this->_items->Add(__S(411), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(411)), static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), false, __S(411), __S(411), __S(487), -1, true, -1, 1, 1, 2, false, false, true, false, false, 0, 250, -1, -1, 0, 0));
    this->_items->Add(__S(412), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(412)), static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), false, __S(412), __S(412), __S(487), -1, true, -1, 1, 1, 2, false, false, true, false, false, 1, 250, -1, -1, 0, 0));
    this->_items->Add(__S(114), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(114)), static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), false, __S(114), __S(114), __S(487), -1, true, 0, 1, 1, 2, false, false, false, false, false, 0, 250, -1, -1, 0, 0));
    this->_items->Add(__S(413), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(413)), (::ProjectZ::InGame::Things::GameSettings::ClassicSprites ? ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(544)) : ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(413))), false, __S(413), __S(413), __S(487), -1, true, -1, 1, 1, 2, false, false, true, false, false, 1, 250, -1, -1, 0, 0));
    this->_items->Add(__S(111), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(111)), static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), false, __S(111), __S(111), __S(487), -1, true, -1, 1, 1, 2, false, false, true, false, false, 0, 250, -1, -1, 0, 0));
    this->_items->Add(__S(435), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(111)), static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), false, __S(435), __S(545), __S(487), -1, true, 0, 1, 1, 2, false, false, false, false, false, 1, 250, -1, -1, 0, 0));
    this->_items->Add(__S(433), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(111)), static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), false, __S(433), __S(546), __S(487), -1, true, 0, 1, 1, 2, false, false, false, false, false, 1, 250, -1, -1, 0, 0));
    this->_items->Add(__S(434), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(111)), static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), false, __S(434), __S(547), __S(487), -1, true, 0, 1, 1, 2, false, false, false, false, false, 1, 250, -1, -1, 0, 0));
    this->_items->Add(__S(414), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(414)), (::ProjectZ::InGame::Things::GameSettings::ClassicSprites ? ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(548)) : ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(414))), false, __S(414), __S(414), __S(487), -1, true, -1, 1, 1, 2, false, false, true, false, false, 1, 250, -1, -1, 0, 0));
    this->_items->Add(__S(415), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(415)), static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), false, __S(415), __S(415), __S(487), -1, true, -1, 1, 1, 2, false, false, true, false, false, 1, 250, -1, -1, 0, 0));
    this->_items->Add(__S(83), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(83)), static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), false, __S(83), static_cast<::System::String*>(nullptr), __S(478), -1, true, 0, 20, 20, 2, false, false, true, false, false, 0, 250, 8, 14, 0, 0));
    this->_items->Add(__S(549), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(83)), static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), false, __S(83), __S(83), __S(478), -1, false, 0, 10, 0, 2, false, false, false, false, false, 0, 250, 8, 14, 0, 0));
    this->_items->Add(__S(476), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), false, __S(83), static_cast<::System::String*>(nullptr), __S(478), -1, false, 0, 1, 0, 2, false, false, false, false, ::ProjectZ::InGame::Things::GameSettings::SwGrabNormal, 0, 250, 8, 14, 0, 0));
    this->_items->Add(__S(550), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), false, __S(83), static_cast<::System::String*>(nullptr), __S(478), -1, false, 0, 10, 0, 2, false, false, false, false, false, 0, 250, 8, 14, 0, 0));
    this->_items->Add(__S(551), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), false, __S(83), __S(83), __S(480), -1, true, 0, 20, 0, 2, false, false, false, false, false, 2, 250, 8, 14, 0, 0));
    this->_items->Add(__S(85), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(85)), static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), false, __S(85), static_cast<::System::String*>(nullptr), __S(478), -1, false, 0, 10, 30, 2, false, false, true, false, false, 0, 250, 8, 14, 0, 0));
    this->_items->Add(__S(552), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), false, __S(85), __S(85), __S(480), -1, true, 0, 1, 0, 2, false, false, false, false, false, 0, 250, -1, -1, 0, 0));
    this->_items->Add(__S(474), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), false, __S(85), static_cast<::System::String*>(nullptr), __S(478), -1, false, 0, 1, 0, 2, false, false, false, false, ::ProjectZ::InGame::Things::GameSettings::SwGrabNormal, 0, 250, 8, 14, 0, 0));
    this->_items->Add(__S(553), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), false, __S(85), static_cast<::System::String*>(nullptr), __S(478), -1, false, 0, 10, 0, 2, false, false, false, false, false, 0, 250, 8, 14, 0, 0));
    this->_items->Add(__S(79), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(79)), static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), false, __S(79), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), -1, false, 0, 10, 30, 2, false, false, true, false, false, 0, 250, -1, -1, 0, 0));
    this->_items->Add(__S(78), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(78)), static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), false, __S(78), static_cast<::System::String*>(nullptr), __S(478), -1, false, 0, 10, 0, 2, false, false, false, false, false, 0, 250, -1, -1, 0, 0));
    this->_items->Add(__S(475), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(78)), static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), false, __S(78), static_cast<::System::String*>(nullptr), __S(478), -1, false, 0, 1, 0, 2, false, false, false, false, ::ProjectZ::InGame::Things::GameSettings::SwGrabNormal, 0, 250, -1, -1, 0, 0));
    this->_items->Add(__S(432), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(554)), static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), false, __S(432), __S(555), __S(480), -1, true, -1, 1, 1, 2, false, false, false, false, false, 1, 250, -1, -1, 0, 0));
    this->_items->Add(__S(431), (::System::gc_alloc<::ProjectZ::InGame::Things::GameItem>())->__ctor(::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(554)), static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr), false, __S(431), __S(556), __S(480), -1, true, -1, 1, 1, 2, false, false, false, false, false, 1, 250, -1, -1, 0, 0));
}

auto ::ProjectZ::InGame::Things::ItemManager::get_Items() -> ::System::Collections::Generic::Dictionary<::System::String*, ::ProjectZ::InGame::Things::GameItem*>* {
    return this->_items;
}

auto ::ProjectZ::InGame::Things::ItemManager::get_Item(::System::String* key) -> ::ProjectZ::InGame::Things::GameItem* {
    return ((!::System::String::op_Equality(key, static_cast<::System::String*>(nullptr)) && this->_items->ContainsKey(key)) ? this->_items->get_Item(key) : static_cast<::ProjectZ::InGame::Things::GameItem*>(nullptr));
}


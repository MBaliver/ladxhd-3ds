// Generated. Do not edit.
#include "types_impl.h"
namespace anipack { bool read(const std::u16string& path, std::vector<uint8_t>& out); }   // runtime/anipack.cpp
// ---- UiImage.cs
auto ::ProjectZ::Base::UI::UiImage::__ctor(::Microsoft::Xna::Framework::Graphics::Texture2D* sprImage, ::Microsoft::Xna::Framework::Rectangle drawRectangle, ::Microsoft::Xna::Framework::Rectangle sourceRectangle, ::System::String* elementId, ::System::String* screen, ::Microsoft::Xna::Framework::Color color, ::System::Delegate<void(::ProjectZ::Base::UI::UiElement*)>* update) -> ::ProjectZ::Base::UI::UiImage* {
    this->::ProjectZ::Base::UI::UiElement::__ctor(elementId, screen);
    (this->SprImage = sprImage);
    (this->Rectangle = drawRectangle);
    (this->SourceRectangle = sourceRectangle);
    (this->BackgroundColor = color);
    (this->UpdateFunction = update);
    return this;
}

auto ::ProjectZ::Base::UI::UiImage::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    if ((static_cast<::System::Object*>(this->SprImage) != static_cast<::System::Object*>(nullptr)))
    {
        spriteBatch->Draw(this->SprImage, this->Rectangle, ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(this->SourceRectangle)), this->BackgroundColor);
    }
}

// ---- MusicPlayer.cs
auto ::ProjectZ::InGame::Audio::MusicPlayer::SetGain(float gain) -> void {
    (this->_gain = ::System::Math::Max(0.0f, gain));
}

auto ::ProjectZ::InGame::Audio::MusicPlayer::Play(::System::String* path, int32_t trackId) -> void {
    auto __c_path = ::System::gc_new<::System::Cell<::System::String*>>(path);
    if ((::System::String::op_Equality(this->_currentPath, __c_path->v) && this->get_IsPlaying()))
    {
        return;
    }
    this->Stop();
    (this->_currentPath = __c_path->v);
    (this->_currentTrack = trackId);
    (this->_cts = ::System::gc_new<::System::Threading::CancellationTokenSource>());
    (this->_streamThread = ([&]() -> ::System::Threading::Thread* { auto __t1 = ::System::gc_new<::System::Threading::Thread>(::System::Delegate<void()>::New({static_cast<::System::Object*>(this), __c_path}, [=, this]() -> void
        {
            this->StreamLoop(__c_path->v, this->_cts->get_Token());
            return;
        })); __t1->set_IsBackground(true); __t1->set_Name(__S(614)); return __t1; }()));
    this->_streamThread->Start();
}

auto ::ProjectZ::InGame::Audio::MusicPlayer::Stop() -> void {
    { auto __t1 = this->_cts; if (__t1 != nullptr) { __t1->Cancel(); } };
    { auto __t2 = this->_streamThread; if (__t2 != nullptr) { __t2->Join(500); } };
    (this->_streamThread = static_cast<::System::Threading::Thread*>(nullptr));
    {
        ::System::Lock __lock2(this->_lock);
        {
            { auto __t3 = this->_instance; if (__t3 != nullptr) { __t3->Stop(); } };
            { auto __t4 = this->_instance; if (__t4 != nullptr) { __t4->Dispose(); } };
            (this->_instance = static_cast<::Microsoft::Xna::Framework::Audio::DynamicSoundEffectInstance*>(nullptr));
        }
    }
    (this->_currentPath = static_cast<::System::String*>(nullptr));
    (this->_currentTrack = -1);
    (this->_wasStopped = false);
    (this->_stopTime = 0.0);
}

auto ::ProjectZ::InGame::Audio::MusicPlayer::SetStopTime(float seconds) -> void {
    (this->_stopTime = static_cast<double>(seconds));
    (this->_wasStopped = false);
}

auto ::ProjectZ::InGame::Audio::MusicPlayer::Pause() -> void {
    {
        ::System::Lock __lock2(this->_lock);
        {
            if (::System::nullable_eq(([&]() -> ::System::Nullable<::Microsoft::Xna::Framework::Audio::SoundState> { auto __t1 = this->_instance; return __t1 != nullptr ? (::System::Nullable<::Microsoft::Xna::Framework::Audio::SoundState>)::System::Nullable<::Microsoft::Xna::Framework::Audio::SoundState>(__t1->get_State()) : ::System::Nullable<::Microsoft::Xna::Framework::Audio::SoundState>{}; }()), ::System::Nullable<::Microsoft::Xna::Framework::Audio::SoundState>((::Microsoft::Xna::Framework::Audio::SoundState)(static_cast<::Microsoft::Xna::Framework::Audio::SoundState>(0)))))
            {
                this->_instance->Pause();
            }
        }
    }
}

auto ::ProjectZ::InGame::Audio::MusicPlayer::Resume() -> void {
    {
        ::System::Lock __lock2(this->_lock);
        {
            if (::System::nullable_eq(([&]() -> ::System::Nullable<::Microsoft::Xna::Framework::Audio::SoundState> { auto __t1 = this->_instance; return __t1 != nullptr ? (::System::Nullable<::Microsoft::Xna::Framework::Audio::SoundState>)::System::Nullable<::Microsoft::Xna::Framework::Audio::SoundState>(__t1->get_State()) : ::System::Nullable<::Microsoft::Xna::Framework::Audio::SoundState>{}; }()), ::System::Nullable<::Microsoft::Xna::Framework::Audio::SoundState>((::Microsoft::Xna::Framework::Audio::SoundState)(static_cast<::Microsoft::Xna::Framework::Audio::SoundState>(1)))))
            {
                this->_instance->Resume();
            }
        }
    }
}

auto ::ProjectZ::InGame::Audio::MusicPlayer::SetVolume(float volume) -> void {
    (this->_volume = volume);
    this->ApplyVolume();
}

auto ::ProjectZ::InGame::Audio::MusicPlayer::SetVolumeMultiplier(float mult) -> void {
    (this->_volumeMultiplier = mult);
    this->ApplyVolume();
}

auto ::ProjectZ::InGame::Audio::MusicPlayer::GetVolumeMultiplier() -> float {
    return this->_volumeMultiplier;
}

auto ::ProjectZ::InGame::Audio::MusicPlayer::SetPlaybackSpeed(float speed) -> void {
    if ((speed <= 0.0f))
    {
        (speed = 1.0f);
    }
    (this->_playbackSpeed = speed);
}

auto ::ProjectZ::InGame::Audio::MusicPlayer::ApplyVolume() -> void {
    {
        ::System::Lock __lock2(this->_lock);
        {
            if ((static_cast<::System::Object*>(this->_instance) != static_cast<::System::Object*>(nullptr)))
            {
                this->_instance->set_Volume(::Microsoft::Xna::Framework::MathHelper::Clamp((this->_volume * this->_volumeMultiplier), 0.0f, 1.0f));
            }
        }
    }
}

auto ::ProjectZ::InGame::Audio::MusicPlayer::GetGain(::NVorbis::VorbisReader* vorbis) -> float {
    ::NVorbis::Contracts::ITagData* tags = vorbis->get_Tags();
    if ((static_cast<::System::Object*>(tags) != static_cast<::System::Object*>(nullptr)))
    {
        ::System::String* volumeTag = tags->GetTagSingle(__S(615), false);
        float volume{};
        if ((!::System::String::op_Equality(volumeTag, static_cast<::System::String*>(nullptr)) && ::System::Prim<float>::TryParse(volumeTag->Trim(), static_cast<::System::Globalization::NumberStyles>(167), static_cast<::System::IFormatProvider*>(::System::Globalization::CultureInfo::get_InvariantCulture()), volume)))
        {
            return (volume / 100.0f);
        }
    }
    ::System::String* gainFile = ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::get_PathMusicMods(), __S(616));
    float globalGain{};
    if ((::ProjectZ::InGame::Things::GameFS::Exists(gainFile) && ::System::Prim<float>::TryParse(::ProjectZ::InGame::Things::GameFS::ReadAllText(gainFile)->Trim(), static_cast<::System::Globalization::NumberStyles>(167), static_cast<::System::IFormatProvider*>(::System::Globalization::CultureInfo::get_InvariantCulture()), globalGain)))
    {
        return (globalGain / 100.0f);
    }
    return 1.0f;
}

auto ::ProjectZ::InGame::Audio::MusicPlayer::StreamLoop(::System::String* path, ::System::Threading::CancellationToken ct) -> void {
    ::System::String* ext = ::System::IO::Path::GetExtension(path)->ToLowerInvariant();
    if (::System::String::op_Equality(ext, __S(613)))
    {
        this->StreamLoopOgg(path, ct);
    }
}

auto ::ProjectZ::InGame::Audio::MusicPlayer::GetLoopPoints(::NVorbis::VorbisReader* vorbis, ::System::String* audioPath) -> ::ProjectZ::InGame::Audio::MusicPlayer_LoopPoints {
    int64_t start = ((int64_t)0LL);
    int64_t end = ((int64_t)-1LL);
    ::NVorbis::Contracts::ITagData* tags = vorbis->get_Tags();
    if ((static_cast<::System::Object*>(tags) != static_cast<::System::Object*>(nullptr)))
    {
        int64_t startSample{};
        if (::System::Prim<int64_t>::TryParse(tags->GetTagSingle(__S(617), false), startSample))
        {
            (start = startSample);
        }
        int64_t length{};
        if (::System::Prim<int64_t>::TryParse(tags->GetTagSingle(__S(618), false), length))
        {
            (end = (start + length));
        }
        else
        {
            int64_t endSample{};
            if (::System::Prim<int64_t>::TryParse(tags->GetTagSingle(__S(619), false), endSample))
            {
                (end = endSample);
            }
        }
        if ((start > ((int64_t)0LL)))
        {
            return ([&]() -> ::ProjectZ::InGame::Audio::MusicPlayer_LoopPoints { auto __t1 = ::ProjectZ::InGame::Audio::MusicPlayer_LoopPoints{}; (__t1.StartSample = start); (__t1.EndSample = end); return __t1; }());
        }
    }
    ::System::String* loopFile = ::System::IO::Path::ChangeExtension(audioPath, __S(620));
    if (::ProjectZ::InGame::Things::GameFS::Exists(loopFile))
    {
        ::System::Array<::System::String*>* lines = ::ProjectZ::InGame::Things::GameFS::ReadAllLines(loopFile);
        double startSeconds{};
        if (((lines->get_Length() >= 1) && ::System::Prim<double>::TryParse(lines->at(0)->Trim(), static_cast<::System::Globalization::NumberStyles>(167), static_cast<::System::IFormatProvider*>(::System::Globalization::CultureInfo::get_InvariantCulture()), startSeconds)))
        {
            (start = static_cast<int64_t>((startSeconds * static_cast<double>(vorbis->get_SampleRate()))));
        }
        double endSeconds{};
        if (((lines->get_Length() >= 2) && ::System::Prim<double>::TryParse(lines->at(1)->Trim(), static_cast<::System::Globalization::NumberStyles>(167), static_cast<::System::IFormatProvider*>(::System::Globalization::CultureInfo::get_InvariantCulture()), endSeconds)))
        {
            (end = static_cast<int64_t>((endSeconds * static_cast<double>(vorbis->get_SampleRate()))));
        }
    }
    return ([&]() -> ::ProjectZ::InGame::Audio::MusicPlayer_LoopPoints { auto __t2 = ::ProjectZ::InGame::Audio::MusicPlayer_LoopPoints{}; (__t2.StartSample = start); (__t2.EndSample = end); return __t2; }());
}

auto ::ProjectZ::InGame::Audio::MusicPlayer::StreamLoopOgg(::System::String* path, ::System::Threading::CancellationToken ct) -> void {
    {
        try
        {
            ::System::IO::MemoryStream* fs = ::System::gc_new<::System::IO::MemoryStream>(::ProjectZ::InGame::Things::GameFS::ReadAllBytes_s(path));
            ::System::Finally __dispose_fs([&]{ if (fs) fs->Dispose(); });
            ::NVorbis::VorbisReader* vorbis = ::System::gc_new<::NVorbis::VorbisReader>(static_cast<::System::IO::Stream*>(fs), false);
            ::System::Finally __dispose_vorbis([&]{ if (vorbis) vorbis->Dispose(); });
            int32_t sampleRate = vorbis->get_SampleRate();
            int32_t channels = vorbis->get_Channels();
            ::Microsoft::Xna::Framework::Audio::AudioChannels audioChannels = ((channels == 1) ? static_cast<::Microsoft::Xna::Framework::Audio::AudioChannels>(1) : static_cast<::Microsoft::Xna::Framework::Audio::AudioChannels>(2));
            ::ProjectZ::InGame::Audio::MusicPlayer_LoopPoints loop = ::ProjectZ::InGame::Audio::MusicPlayer::GetLoopPoints(vorbis, path);
            float gain = (::ProjectZ::InGame::Audio::MusicPlayer::GetGain(vorbis) * this->_gain);
            {
                ::System::Lock __lock4(this->_lock);
                {
                    { auto __t1 = this->_instance; if (__t1 != nullptr) { __t1->Dispose(); } };
                    (this->_instance = ::System::gc_new<::Microsoft::Xna::Framework::Audio::DynamicSoundEffectInstance>(static_cast<int32_t>((static_cast<float>(sampleRate) * this->_playbackSpeed)), audioChannels));
                    this->_instance->set_Volume(::Microsoft::Xna::Framework::MathHelper::Clamp((this->_volume * this->_volumeMultiplier), 0.0f, 1.0f));
                    this->_instance->Play();
                }
            }
            int32_t samplesPerChunk = 4096;
            ::System::Array<float>* floatBuf = ::System::Array<float>::New((4096 * channels));
            ::System::Array<uint8_t>* byteBuf = ::System::Array<uint8_t>::New((floatBuf->get_Length() * 2));
            double elapsed = 0.0;
            while ((!(ct).get_IsCancellationRequested()))
            {
                while (((!(ct).get_IsCancellationRequested()) && (this->_instance->get_PendingBufferCount() < 3)))
                {
                    if (((this->_stopTime > 0.0) && (elapsed >= this->_stopTime)))
                    {
                        (this->_wasStopped = true);
                        this->_cts->Cancel();
                        return;
                    }
                    int32_t samplesToRead = floatBuf->get_Length();
                    if (((loop).EndSample >= ((int64_t)0LL)))
                    {
                        int64_t samplesRemaining = ((loop).EndSample - vorbis->get_SamplePosition());
                        if ((samplesRemaining <= ((int64_t)0LL)))
                        {
                            vorbis->SeekTo((loop).StartSample, static_cast<::System::IO::SeekOrigin>(0));
                            break;
                        }
                        (samplesToRead = static_cast<int32_t>(::System::Math::Min(static_cast<int64_t>(samplesToRead), (samplesRemaining * static_cast<int64_t>(channels)))));
                    }
                    int32_t read = vorbis->ReadSamples(floatBuf, 0, samplesToRead);
                    if ((read == 0))
                    {
                        vorbis->SeekTo((loop).StartSample, static_cast<::System::IO::SeekOrigin>(0));
                        break;
                    }
                    {
                        int32_t i = 0;
                        for (; (i < read); (i++))
                        {
                            int16_t s = static_cast<int16_t>(::Microsoft::Xna::Framework::MathHelper::Clamp(((floatBuf->at(i) * gain) * 32767.0f), -32768.0f, 32767.0f));
                            (byteBuf->at((i * 2)) = static_cast<uint8_t>((static_cast<int32_t>(s) & 255)));
                            (byteBuf->at(((i * 2) + 1)) = static_cast<uint8_t>((static_cast<int32_t>(s) >> 8)));
                        }
                    }
                    {
                        ::System::Lock __lock6(this->_lock);
                        {
                            { auto __t2 = this->_instance; if (__t2 != nullptr) { __t2->SubmitBuffer(byteBuf, 0, (read * 2)); } };
                        }
                    }
                    (elapsed += ((static_cast<double>(read) / static_cast<double>(channels)) / static_cast<double>(sampleRate)));
                }
                ::System::Threading::Thread::Sleep(10);
            }
        }
        catch (::System::OperationCanceledException* __ex)
        {
            {
            }
        }
        catch (::System::Exception* ex)
        {
            {
                ::System::Diagnostics::Debug::WriteLine(::System::String::Concat({__S(621), ex->get_Message()}));
            }
        }
    }
}

auto ::ProjectZ::InGame::Audio::MusicPlayer::get_WasStopped() -> bool {
    return this->_wasStopped;
}

auto ::ProjectZ::InGame::Audio::MusicPlayer::get_IsPlaying() -> bool {
    return ::System::nullable_eq(([&]() -> ::System::Nullable<::Microsoft::Xna::Framework::Audio::SoundState> { auto __t1 = this->_instance; return __t1 != nullptr ? (::System::Nullable<::Microsoft::Xna::Framework::Audio::SoundState>)::System::Nullable<::Microsoft::Xna::Framework::Audio::SoundState>(__t1->get_State()) : ::System::Nullable<::Microsoft::Xna::Framework::Audio::SoundState>{}; }()), ::System::Nullable<::Microsoft::Xna::Framework::Audio::SoundState>((::Microsoft::Xna::Framework::Audio::SoundState)(static_cast<::Microsoft::Xna::Framework::Audio::SoundState>(0))));
}

auto ::ProjectZ::InGame::Audio::MusicPlayer::get_CurrentTrack() -> int32_t {
    return this->_currentTrack;
}

// ---- BossAnglerFish.cs
auto ::ProjectZ::InGame::GameObjects::Bosses::BossAnglerFish::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Bosses::BossAnglerFish* {
    this->_lightColor = ::Microsoft::Xna::Framework::Color(255, 200, 200);
    this->_fishBarrier = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Bosses::BossAnglerBarrier*>>();
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::AnglerFish;
    this->_currentLives = ::ProjectZ::InGame::GameObjects::EnemyLives::AnglerFish;
    this->_isAlive = true;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(706));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossAnglerFish::__ctor_Map_i_i_s(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* saveKey) -> ::ProjectZ::InGame::GameObjects::Bosses::BossAnglerFish* {
    this->_lightColor = ::Microsoft::Xna::Framework::Color(255, 200, 200);
    this->_fishBarrier = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Bosses::BossAnglerBarrier*>>();
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::AnglerFish;
    this->_currentLives = ::ProjectZ::InGame::GameObjects::EnemyLives::AnglerFish;
    this->_isAlive = true;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 16)), static_cast<float>(posY), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-26, -7, 56, 48));
    (this->_startPosition = this->EntityPosition->get_Position());
    (this->_saveKey = saveKey);
    if (((!::System::String::IsNullOrWhiteSpace(saveKey)) && ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(saveKey), __S(73))))
    {
        this->SpawnHeart();
        (this->IsDead = true);
        return this;
    }
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(707), false));
    this->_animator->Play_s(__S(96));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2(-28.0f, -8.0f));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -20, -7, 50, 48, 8); (__t1->CollisionTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(129)); (__t1->Bounciness = 0.25f); (__t1->Drag = 0.85f); (__t1->IgnoresZ = true); (__t1->IsGrounded = false); (__t1->MoveCollision = ([&]() { auto __t2 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)37, __t2, [__t2](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t2->OnCollision(__a0); }); }())); (__t1->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_i_i(posX, posY))); (__t1->FieldLocked = false); return __t1; }()));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableRectangle = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, -22.0f, 0.0f, 26.0f, 26.0f, 8.0f);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageCollider = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, -18.0f, -4.0f, 47.0f, 38.0f, 8.0f);
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateWaiting = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t3 = this; return ::System::Delegate<void()>::Method((intptr_t)38, __t3, [__t3]() -> void { __t3->UpdateWaiting(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateMoving = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateMoving->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)39, __t4, [__t4]() -> void { __t4->StartAttacking(); }); }()), 5000, 7500)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* statePreAttack = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    statePreAttack->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(500, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)40, __t5, [__t5]() -> void { __t5->ToAttack(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateAttack = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateShaking = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateShaking->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(800, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)41, __t6, [__t6]() -> void { __t6->ToRetrieving(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* statePostAttack = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t7 = this; return ::System::Delegate<void()>::Method((intptr_t)42, __t7, [__t7]() -> void { __t7->UpdatePostAttack(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateBlink = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateBlink->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(1000, ([&]() { auto __t8 = this; return ::System::Delegate<void(double)>::Method((intptr_t)43, __t8, [__t8](double __a0) -> void { __t8->DamageTick(__a0); }); }()), ([&]() { auto __t9 = this; return ::System::Delegate<void()>::Method((intptr_t)44, __t9, [__t9]() -> void { __t9->ToDeath(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateDeath = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t10 = this; return ::System::Delegate<void()>::Method((intptr_t)45, __t10, [__t10]() -> void { __t10->UpdateDeath(); }); }()));
    stateDeath->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(2000, ([&]() { auto __t11 = this; return ::System::Delegate<void(double)>::Method((intptr_t)43, __t11, [__t11](double __a0) -> void { __t11->DamageTick(__a0); }); }()), ([&]() { auto __t12 = this; return ::System::Delegate<void()>::Method((intptr_t)46, __t12, [__t12]() -> void { __t12->RemoveObject(); }); }()), true)));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((this->_damageCountdown = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(350, ([&]() { auto __t13 = this; return ::System::Delegate<void(double)>::Method((intptr_t)43, __t13, [__t13](double __a0) -> void { __t13->DamageTick(__a0); }); }()), ([&]() { auto __t14 = this; return ::System::Delegate<void()>::Method((intptr_t)47, __t14, [__t14]() -> void { __t14->FinishDamage(); }); }()), true))));
    this->_aiComponent->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((this->_stoneCountdown = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(1500, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t15 = this; return ::System::Delegate<void()>::Method((intptr_t)48, __t15, [__t15]() -> void { __t15->SpawnStone(); }); }()), true))));
    this->_aiComponent->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((this->_fishCountdown = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime* { auto __t17 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(([&]() { auto __t16 = this; return ::System::Delegate<void()>::Method((intptr_t)49, __t16, [__t16]() -> void { __t16->SpawnFish(); }); }()), 2000, 5000); (__t17->IsRunning = false); return __t17; }()))));
    this->_aiComponent->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((this->_blobCountdown = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(([&]() { auto __t18 = this; return ::System::Delegate<void()>::Method((intptr_t)50, __t18, [__t18]() -> void { __t18->SpawnBlob(); }); }()), 1000, 1500))));
    this->_aiComponent->States->Add(__S(708), stateWaiting);
    this->_aiComponent->States->Add(__S(709), stateMoving);
    this->_aiComponent->States->Add(__S(710), statePreAttack);
    this->_aiComponent->States->Add(__S(236), stateAttack);
    this->_aiComponent->States->Add(__S(711), stateShaking);
    this->_aiComponent->States->Add(__S(712), statePostAttack);
    this->_aiComponent->States->Add(__S(713), stateBlink);
    this->_aiComponent->States->Add(__S(714), stateDeath);
    this->_aiComponent->ChangeState(__S(708), false);
    ([&]() { auto __t19 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t20 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_pushComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(this->_body->BodyBox, ([&]() { auto __t21 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)51, __t21, [__t21](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t21->OnPush(__a0, __a1); }); }())))); this->AddComponent(__t19, __t20); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    ([&]() { auto __t22 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t23 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent* { auto __t24 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageCollider, ::ProjectZ::InGame::Things::HitType::Enemy, 6); (__t24->IsActive = false); (__t24->OnDamagedPlayer = ([&]() { auto __t25 = this; return ::System::Delegate<void()>::Method((intptr_t)52, __t25, [__t25]() -> void { __t25->OnDamagedPlayer(); }); }())); return __t24; }()))); this->AddComponent(__t22, __t23); }());
    ([&]() { auto __t26 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t27 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* { auto __t29 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableRectangle, ([&]() { auto __t28 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)53, __t28, [__t28](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t28->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())); (__t29->IsActive = false); (__t29->BombMultiplier = true); return __t29; }()))); this->AddComponent(__t26, __t27); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent>())->__ctor(this->_sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::LightDrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::LightDrawComponent>())->__ctor_DrawTemplate(([&]() { auto __t30 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)54, __t30, [__t30](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t30->DrawLight(__a0); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t31 = this; return ::System::Delegate<void()>::Method((intptr_t)55, __t31, [__t31]() -> void { __t31->Update(); }); }()))));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossAnglerFish::OnDamagedPlayer() -> void {
    (this->DealtPlayerDamage = true);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossAnglerFish::UpdateWaiting() -> void {
    (this->_waitingCounter += ::ProjectZ::Game1::DeltaTime);
    this->EntityPosition->Set_Vector2(::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), ((this->_startPosition).Y + (::System::MathF::Sin((this->_waitingCounter / 500.0f)) * 7.5f))));
    if ((::ProjectZ::InGame::Map::MapManager::ObjLink->get_PosY() > 160.0f))
    {
        this->StartMoving();
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossAnglerFish::StartMoving() -> void {
    ::ProjectZ::Game1::GameManager->StartDialogPath(__S(715));
    this->SpawnBarrier();
    this->_aiComponent->ChangeState(__S(709), false);
    ((this->_body->VelocityTarget).Y = 0.5f);
    this->_fishCountdown->OnInit();
    (this->_damageField->IsActive = true);
    (this->_hitComponent->IsActive = true);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossAnglerFish::SpawnBarrier() -> void {
    int32_t pipePosX = 16;
    int32_t pipePosY = 96;
    {
        int32_t x = 0;
        for (; (x < 2); (x++))
        {
            {
                int32_t y = 0;
                for (; (y < 2); (y++))
                {
                    this->_fishBarrier->Add((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Bosses::BossAnglerBarrier>())->__ctor_Map_i_i_b(this->Map, pipePosX, pipePosY, true));
                    (pipePosY += 16);
                }
            }
            (pipePosX += 144);
            (pipePosY = 96);
        }
    }
    int32_t brickPosX = 16;
    int32_t brickPosY = 128;
    {
        int32_t i = 0;
        for (; (i < 10); (i++))
        {
            this->_fishBarrier->Add((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Bosses::BossAnglerBarrier>())->__ctor_Map_i_i_b(this->Map, brickPosX, brickPosY, false));
            (brickPosX += 16);
        }
    }
    for (::ProjectZ::InGame::GameObjects::Bosses::BossAnglerBarrier* barrier : ::System::iter(*(this->_fishBarrier)))
    {
        if ((!::ProjectZ::InGame::Map::Camera::get_ClassicMode()))
        {
            ::ProjectZ::InGame::GameObjects::Effects::ObjAnimator* explosionAnimation = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_s_s_b(this->Map, barrier->get_PosX(), barrier->get_PosY(), ::ProjectZ::InGame::Things::Values::LayerTop, __S(688), __S(196), true);
            this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(explosionAnimation));
            this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(explosionAnimation));
        }
        this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(barrier));
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossAnglerFish::DestroyBarrier() -> void {
    for (::ProjectZ::InGame::GameObjects::Bosses::BossAnglerBarrier* barrier : ::System::iter(*(this->_fishBarrier)))
    {
        if ((!::ProjectZ::InGame::Map::Camera::get_ClassicMode()))
        {
            ::ProjectZ::InGame::GameObjects::Effects::ObjDeathExplodeEffect* explosionAnimation = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjDeathExplodeEffect>())->__ctor(this->Map, barrier->get_PosX(), barrier->get_PosY(), 0, 0, false);
            this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(explosionAnimation));
            this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(explosionAnimation));
        }
        this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(barrier));
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossAnglerFish::Update() -> void {
    if (::ProjectZ::InGame::Map::MapManager::ObjLink->IsDying())
    {
        this->DestroyBarrier();
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossAnglerFish::StartAttacking() -> void {
    this->_aiComponent->ChangeState(__S(710), false);
    (this->_animator->SpeedMultiplier = 2.75f);
    (this->_preAttackVelocity = this->_body->VelocityTarget);
    ((this->_body->VelocityTarget).Y = 0.0f);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossAnglerFish::ToAttack() -> void {
    this->_aiComponent->ChangeState(__S(236), false);
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(716), true, 1.0f, 0.0f, false, 0.0f);
    ((this->_body->VelocityTarget).X = -3.0f);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossAnglerFish::ToShaking() -> void {
    this->_aiComponent->ChangeState(__S(711), false);
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(333), true, 1.0f, 0.0f, false, 0.0f);
    if (::ProjectZ::InGame::Things::GameSettings::ScreenShake)
    {
        ::ProjectZ::Game1::GameManager->ShakeScreen(750, 3.0f, 0.0f, 8.5f, 0.0f, 1, 1);
    }
    ((this->_body->VelocityTarget).X = 0.0f);
    (this->_stoneCount = ::ProjectZ::Game1::RandomNumber->Next(2, 4));
    this->_stoneCountdown->OnInit();
    (this->_stoneCountdown->CurrentTime = 1.0);
    (this->_stoneCountdown->StartTime = (1500 + ::ProjectZ::Game1::RandomNumber->Next(0, 1000)));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossAnglerFish::ToRetrieving() -> void {
    this->_aiComponent->ChangeState(__S(712), false);
    ((this->_body->VelocityTarget).X = 2.0f);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossAnglerFish::UpdatePostAttack() -> void {
    if ((this->EntityPosition->get_X() > (this->_startPosition).X))
    {
        this->_aiComponent->ChangeState(__S(709), false);
        (this->_animator->SpeedMultiplier = 1.0f);
        (this->_body->VelocityTarget = this->_preAttackVelocity);
        this->EntityPosition->Set_Vector2(::Microsoft::Xna::Framework::Vector2((this->_startPosition).X, this->EntityPosition->get_Y()));
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossAnglerFish::SpawnStone() -> void {
    (this->_stoneCount--);
    if (((this->_stoneCount > 0) && this->_isAlive))
    {
        this->_stoneCountdown->OnInit();
    }
    float randomX = (::System::Math::Clamp(::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->get_X(), (((this->_body->FieldRectangle).get_Left() + 25.0f) + 8.0f), (((this->_body->FieldRectangle).get_Right() - 25.0f) - 8.0f)) + static_cast<float>((::ProjectZ::Game1::RandomNumber->Next(0, 50) - 25)));
    ::ProjectZ::InGame::GameObjects::Bosses::BossAnglerFishStone* objStone = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Bosses::BossAnglerFishStone>())->__ctor(this->Map, this, static_cast<int32_t>(randomX), 16);
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(objStone));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossAnglerFish::SpawnFish() -> void {
    if ((this->_isAlive || (this->_currentLives < this->_lives)))
    {
        this->_fishCountdown->OnInit();
    }
    int32_t randomDir = ((::ProjectZ::Game1::RandomNumber->Next(0, 2) * 2) - 1);
    int32_t randomX = (80 + (randomDir * 88));
    float randomY = (::System::Math::Clamp(::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->get_Y(), 159.0f, 221.0f) + static_cast<float>((::ProjectZ::Game1::RandomNumber->Next(0, 70) - 35)));
    ::ProjectZ::InGame::GameObjects::Enemies::EnemyAnglerFry* objFish = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Enemies::EnemyAnglerFry>())->__ctor_Map_BossAnglerFish_i_i_i(this->Map, this, randomX, static_cast<int32_t>(randomY), (-randomDir));
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(objFish));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossAnglerFish::SpawnBlob() -> void {
    if (this->_isAlive)
    {
        this->_blobCountdown->OnInit();
    }
    int32_t posX = (static_cast<int32_t>(this->EntityPosition->get_X()) - 20);
    int32_t posY = ((static_cast<int32_t>(this->EntityPosition->get_Y()) - 12) + 16);
    ::ProjectZ::InGame::GameObjects::Bosses::BossAnglerBlob* objBlob = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Bosses::BossAnglerBlob>())->__ctor(this->Map, posX, posY);
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(objBlob));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossAnglerFish::OnCollision(::ProjectZ::InGame::Things::Values_BodyCollision collision) -> void {
    if (((collision & ::ProjectZ::InGame::Things::Values_BodyCollision::Vertical) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)))
    {
        ((this->_body->VelocityTarget).Y = (-(this->_body->VelocityTarget).Y));
    }
    else
    {
        if (::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(236)))
        {
            this->ToShaking();
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossAnglerFish::ToDeath() -> void {
    this->_aiComponent->ChangeState(__S(714), false);
    this->SetDamageSprite(false);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossAnglerFish::DamageTick(double time_) -> void {
    bool useDamageSprite = (::System::fmod_(time_, 133.0) < 66.0);
    this->SetDamageSprite(useDamageSprite);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossAnglerFish::SetDamageSprite(bool useDamageSprite) -> void {
    if ((useDamageSprite && ((this->_sprite->SourceRectangle).X < 40)))
    {
        ((this->_sprite->SourceRectangle).X += 64);
    }
    if (((!useDamageSprite) && ((this->_sprite->SourceRectangle).X > 40)))
    {
        ((this->_sprite->SourceRectangle).X -= 64);
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossAnglerFish::UpdateDeath() -> void {
    (this->_deathCount += ::ProjectZ::Game1::DeltaTime);
    if ((this->_deathCount > 100.0f))
    {
        (this->_deathCount -= 100.0f);
    }
    else
    {
        return;
    }
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(685), true, 1.0f, 0.0f, false, 0.0f);
    int32_t posX = ((static_cast<int32_t>(this->EntityPosition->get_X()) + ::ProjectZ::Game1::RandomNumber->Next(0, 28)) - 34);
    int32_t posY = (((static_cast<int32_t>(this->EntityPosition->get_Y()) - static_cast<int32_t>(this->EntityPosition->Z)) + ::ProjectZ::Game1::RandomNumber->Next(0, 28)) - 10);
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_s_s_b(this->Map, posX, posY, ::ProjectZ::InGame::Things::Values::LayerTop, __S(688), __S(196), true)));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossAnglerFish::RemoveObject() -> void {
    this->SetDamageSprite(false);
    if ((!::System::String::IsNullOrEmpty(this->_saveKey)))
    {
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_saveKey, __S(73));
    }
    this->SpawnHeart();
    ::ProjectZ::Game1::AudioManager->StopAllMusic(20);
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(717), true, 1.0f, 0.0f, false, 0.0f);
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    this->DestroyBarrier();
    if ((!this->DealtPlayerDamage))
    {
        ::ProjectZ::InGame::SaveLoad::AchievementManager::Earn(58, true);
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossAnglerFish::SpawnHeart() -> void {
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjItem>())->__ctor_Map_i_i_s_s_s_s_b(this->Map, (static_cast<int32_t>(this->EntityPosition->get_X()) - 20), (static_cast<int32_t>(this->EntityPosition->get_Y()) + 8), __S(0), __S(718), __S(438), static_cast<::System::String*>(nullptr), false)));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossAnglerFish::FinishDamage() -> void {
    if (((this->_sprite->SourceRectangle).X > 40))
    {
        ((this->_sprite->SourceRectangle).X -= 64);
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossAnglerFish::DrawLight(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    if (::ProjectZ::InGame::Things::GameSettings::ObjectLights)
    {
        spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprLight, ::Microsoft::Xna::Framework::Rectangle(((static_cast<int32_t>(this->EntityPosition->get_X()) - 22) - 32), ((static_cast<int32_t>(this->EntityPosition->get_Y()) - 18) - 16), 64, 64), this->_lightColor);
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossAnglerFish::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if ((this->_currentLives <= 0))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    if ((this->_damageCountdown->CurrentTime <= 0.0))
    {
        (this->_currentLives -= damage);
        if ((this->_currentLives <= 0))
        {
            ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(689), true, 1.0f, 0.0f, false, 0.0f);
            this->_aiComponent->ChangeState(__S(713), false);
            (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
            (this->_damageField->IsActive = false);
            (this->_hitComponent->IsActive = false);
            (this->_pushComponent->IsActive = false);
            return ::ProjectZ::InGame::Things::Values_HitCollision::Repelling;
        }
        else
        {
            ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(686), true, 1.0f, 0.0f, false, 0.0f);
        }
        this->_damageCountdown->OnInit();
        return ::ProjectZ::InGame::Things::Values_HitCollision::Repelling;
    }
    return ::ProjectZ::InGame::Things::Values_HitCollision::None;
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossAnglerFish::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossAnglerFish::get_Body() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* {
    return this->_body;
}

// ---- ObjDungeonColorSwitch.cs
auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonColorSwitch::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonColorSwitch* {
    this->_neighborSwitches = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->red_colorswitch_red = 255;
    this->red_colorswitch_grn = 8;
    this->red_colorswitch_blu = 42;
    this->yel_colorswitch_red = 254;
    this->yel_colorswitch_grn = 123;
    this->yel_colorswitch_blu = 8;
    this->blu_colorswitch_red = 25;
    this->blu_colorswitch_grn = 132;
    this->blu_colorswitch_blu = 255;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1348));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonColorSwitch::__ctor_Map_i_i_s_i_i_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* strKey, int32_t stateCount, int32_t stateIndex, int32_t position, int32_t neighbors) -> ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonColorSwitch* {
    this->_neighborSwitches = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->red_colorswitch_red = 255;
    this->red_colorswitch_grn = 8;
    this->red_colorswitch_blu = 42;
    this->yel_colorswitch_red = 254;
    this->yel_colorswitch_grn = 123;
    this->yel_colorswitch_blu = 8;
    this->blu_colorswitch_red = 25;
    this->blu_colorswitch_grn = 132;
    this->blu_colorswitch_blu = 255;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    ::System::String* modFile = ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::get_PathLAHDMods(), __S(1349));
    ::ProjectZ::InGame::Things::ModFile::Parse(modFile, static_cast<::System::Object*>(this));
    (this->_colors = ::System::Array<::Microsoft::Xna::Framework::Color>::Of({::Microsoft::Xna::Framework::Color(this->blu_colorswitch_red, this->blu_colorswitch_grn, this->blu_colorswitch_blu), ::Microsoft::Xna::Framework::Color(this->red_colorswitch_red, this->red_colorswitch_grn, this->red_colorswitch_blu), ::Microsoft::Xna::Framework::Color(this->yel_colorswitch_red, this->yel_colorswitch_grn, this->yel_colorswitch_blu)}));
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 14)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -14, 16, 16));
    (this->_strKey = strKey);
    (this->_stateCount = stateCount);
    (this->_stateIndex = stateIndex);
    (this->_positionIndex = (1 << position));
    (this->_neighbors = neighbors);
    (this->_strKeyMoved = ::System::String::Concat(this->_strKey, __S(1350)));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_f_f_f_f_f_f(static_cast<float>((posX + 4)), static_cast<float>((posY + 4)), 0.0f, 8.0f, 8.0f, 16.0f);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* collisionBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_f_f_f_f_f_f(static_cast<float>((posX + 1)), static_cast<float>((posY + 5)), 0.0f, 14.0f, 10.0f, 16.0f);
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1351), false));
    this->_animator->Play_s(__S(96));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    bool activated = ((!::System::String::IsNullOrEmpty(strKey)) && ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(strKey), __S(73)));
    if (activated)
    {
        (this->_stateIndex = 0);
    }
    else
    {
        if ((!::System::String::IsNullOrEmpty(strKey)))
        {
            this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent>())->__ctor_KeyChangeTemplate(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1358, __t1, [__t1]() -> void { __t1->OnKeyChange(); }); }()))));
        }
        this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableBox, ([&]() { auto __t2 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)1359, __t2, [__t2](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t2->OnHit(__a0, __a1, __a2, __a3, __a4); }); }()))));
    }
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BoxCollisionComponent>())->__ctor(collisionBox, ::ProjectZ::InGame::Things::Values_CollisionTypes::Normal)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2(0.0f, 2.0f))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t3 = this; return ::System::Delegate<void()>::Method((intptr_t)1360, __t3, [__t3]() -> void { __t3->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent>())->__ctor_DrawTemplate_i_CPosition(([&]() { auto __t4 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)1361, __t4, [__t4](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t4->Draw(__a0); }); }()), ::ProjectZ::InGame::Things::Values::LayerPlayer, this->EntityPosition)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowCSpriteComponent>())->__ctor(this->_sprite)));
    ::ProjectZ::Game1::GameManager->SaveManager->SetInt(this->_strKeyMoved, -1);
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonColorSwitch::Init() -> void {
    ::Microsoft::Xna::Framework::Rectangle fieldRectangle = this->Map->GetField_Vector2(this->EntityPosition->get_Position());
    this->Map->Objects->GetObjectsOfType_ListGameObject_Type_i_i_i_i(this->_neighborSwitches, ::System::TypeOf<::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonColorSwitch>(), (fieldRectangle).X, (fieldRectangle).Y, (fieldRectangle).Width, (fieldRectangle).Height);
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonColorSwitch::IsBlue() -> bool {
    return ((!this->_moving) && (this->_stateIndex == 0));
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonColorSwitch::OnKeyChange() -> void {
    int32_t keyState = ::ProjectZ::Game1::GameManager->SaveManager->GetInt_s_i(this->_strKeyMoved, -1);
    if ((keyState >= 0))
    {
        if ((keyState == this->_positionIndex))
        {
            (this->_resetKey = true);
            this->StartMoving();
        }
        else
        {
            if (((keyState & this->_neighbors) != 0))
            {
                this->StartMoving();
            }
        }
    }
    ::System::String* keyValue = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s_s(this->_strKey, __S(7));
    if (::System::String::op_Equality(keyValue, __S(73)))
    {
        (this->_finished = true);
    }
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonColorSwitch::CheckNeighbors() -> bool {
    for (::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject : ::System::iter(*(this->_neighborSwitches)))
    {
        ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonColorSwitch* neighborSwitch{};
        if (((((neighborSwitch = dynamic_cast<::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonColorSwitch*>(gameObject)) != nullptr)) && (!neighborSwitch->IsBlue())))
        {
            return false;
        }
    }
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonColorSwitch::StartMoving() -> void {
    if (this->_moving)
    {
        this->IncreaseIndex();
    }
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(682), true, 1.0f, 0.0f, false, 0.0f);
    (this->_moving = true);
    (this->_colorChanged = false);
    this->_animator->Play_s(__S(833));
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonColorSwitch::IncreaseIndex() -> void {
    (this->_stateIndex = ((this->_stateIndex + 1) % this->_stateCount));
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonColorSwitch::Update() -> void {
    if (this->_resetKey)
    {
        (this->_resetKey = false);
        ::ProjectZ::Game1::GameManager->SaveManager->SetInt(this->_strKeyMoved, -1);
    }
    if (this->_moving)
    {
        if (((!this->_colorChanged) && (this->_animator->get_CurrentFrameIndex() >= 1)))
        {
            (this->_colorChanged = true);
            this->IncreaseIndex();
        }
        if ((!this->_animator->IsPlaying))
        {
            this->StopMoving();
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonColorSwitch::StopMoving() -> void {
    (this->_moving = false);
    this->_animator->Play_s(__S(96));
    if (this->CheckNeighbors())
    {
        (this->_finished = true);
        if (((!::System::String::IsNullOrEmpty(this->_strKey)) && !::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(this->_strKey), __S(73))))
        {
            ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_strKey, __S(73));
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonColorSwitch::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    this->_sprite->Draw(spriteBatch);
    ::Microsoft::Xna::Framework::Rectangle sourceRectangle = this->_sprite->SourceRectangle;
    ((this->_sprite->SourceRectangle).Y += static_cast<int32_t>((16.0f / this->_sprite->Scale)));
    (this->_sprite->Color = this->_colors->at(this->_stateIndex));
    this->_sprite->Draw(spriteBatch);
    (this->_sprite->Color = ::Microsoft::Xna::Framework::Color::get_White());
    (this->_sprite->SourceRectangle = sourceRectangle);
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonColorSwitch::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if ((this->_moving || this->_finished))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    ::ProjectZ::Game1::GameManager->SaveManager->SetInt(this->_strKeyMoved, this->_positionIndex);
    return ::ProjectZ::InGame::Things::Values_HitCollision::Enemy;
}

// ---- ObjTower.cs
auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjTower::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Dungeon::ObjTower* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1388));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjTower::__ctor_Map_i_i_s(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* strKey) -> ::ProjectZ::InGame::GameObjects::Dungeon::ObjTower* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX - 16)), static_cast<float>((posY - 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(0, 0, 80, 80));
    (this->_strKey = strKey);
    ::System::String* hasCollapsed = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(__S(1389));
    if (!::System::String::op_Equality(hasCollapsed, static_cast<::System::String*>(nullptr)))
    {
        (this->_collapsed = ::System::String::op_Equality(hasCollapsed, __S(73)));
    }
    (this->_animatorTop0 = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1390), false));
    this->_animatorTop0->Play_s(__S(96));
    this->_animatorTop0->Pause();
    (this->_animatorTop1 = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1391), false));
    if ((!this->_collapsed))
    {
        this->_animatorTop1->Play_s(__S(96));
    }
    else
    {
        this->_animatorTop1->Play_s(__S(1392));
    }
    this->_animatorTop1->Pause();
    (this->_animatorTop2 = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1393), false));
    this->_animatorTop2->Play_s(__S(96));
    (this->_animatorBottom = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1394), false));
    this->_animatorBottom->Play_s(__S(96));
    this->_animatorBottom->Pause();
    bool inactive = ((!::System::String::IsNullOrEmpty(strKey)) && ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(strKey), __S(73)));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* collider = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_f_f_f_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 48)), 0.0f, 16.0f, 16.0f, 16.0f);
    ([&]() { auto __t1 = ::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index; auto __t2 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_collisionComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BoxCollisionComponent>())->__ctor(collider, ::ProjectZ::InGame::Things::Values_CollisionTypes::Normal))); this->AddComponent(__t1, __t2); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent>())->__ctor_DrawTemplate_i_CPosition(([&]() { auto __t3 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)1398, __t3, [__t3](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t3->Draw(__a0); }); }()), ::ProjectZ::InGame::Things::Values::LayerBottom, this->EntityPosition)));
    if (inactive)
    {
        (this->_collisionComponent->IsActive = false);
        this->_animatorBottom->Play_s(__S(1395));
    }
    else
    {
        (this->_collisionComponent->IsActive = true);
        this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent>())->__ctor_KeyChangeTemplate(([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)1399, __t4, [__t4]() -> void { __t4->OnKeyChange(); }); }()))));
        this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)1400, __t5, [__t5]() -> void { __t5->Update(); }); }()))));
    }
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjTower::Open() -> void {
    if ((this->_opening || this->_opened))
    {
        return;
    }
    this->_animatorTop0->Continue();
    this->_animatorTop1->Continue();
    this->_animatorBottom->Continue();
    (this->_opening = true);
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1197), true, 1.0f, 0.0f, false, 0.0f);
    ::ProjectZ::Game1::AudioManager->StopMusic_b(false);
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjTower::OnKeyChange() -> void {
    if ((!::System::String::IsNullOrEmpty(this->_strKey)))
    {
        ::System::String* keyState = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(this->_strKey);
        if (::System::String::op_Equality(keyState, __S(73)))
        {
            this->Open();
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjTower::Update() -> void {
    if (((!this->_opening) || this->_opened))
    {
        return;
    }
    ::ProjectZ::InGame::Map::MapManager::ObjLink->FreezePlayer();
    (::ProjectZ::Game1::GameManager->InGameOverlay->DisableInventoryToggle = true);
    this->_animatorTop0->Update();
    this->_animatorTop1->Update();
    this->_animatorBottom->Update();
    (this->_shakeCounter += ::ProjectZ::Game1::DeltaTime);
    if (((!this->_shakeScreen) && (this->_shakeCounter > 2000.0f)))
    {
        (this->_shakeScreen = true);
        if (::ProjectZ::InGame::Things::GameSettings::ScreenShake)
        {
            ::ProjectZ::Game1::GameManager->ShakeScreen(2750, 1.0f, 0.0f, 5.0f, 5.0f, 1, 1);
        }
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(989), true, 1.0f, 0.0f, false, 0.0f);
    }
    if ((this->_opening && (!this->_animatorTop0->IsPlaying)))
    {
        if ((!this->_isRotating))
        {
            (this->_isRotating = true);
            this->_animatorTop0->Play_s(__S(908));
            this->_animatorTop1->Play_s(__S(908));
            this->_animatorBottom->Play_s(__S(908));
            ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1396), true, 1.0f, 0.0f, false, 0.0f);
        }
        else
        {
            if (this->_isRotating)
            {
                (this->_opened = true);
                ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1343), true, 1.0f, 0.0f, false, 0.0f);
                ::ProjectZ::Game1::AudioManager->PlayMusic(true);
                (this->_collisionComponent->IsActive = false);
            }
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjTower::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    this->_animatorTop0->Draw(spriteBatch, ::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), this->EntityPosition->get_Y()), ::Microsoft::Xna::Framework::Color::get_White());
    if ((!this->_collapsed))
    {
        this->_animatorTop1->Draw(spriteBatch, ::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), this->EntityPosition->get_Y()), ::Microsoft::Xna::Framework::Color::get_White());
        this->_animatorTop2->Draw(spriteBatch, ::Microsoft::Xna::Framework::Vector2((this->EntityPosition->get_X() + 16.0f), (this->EntityPosition->get_Y() - 96.0f)), ::Microsoft::Xna::Framework::Color::get_White());
    }
    else
    {
        this->_animatorTop1->Draw(spriteBatch, ::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() + 40.0f)), ::Microsoft::Xna::Framework::Color::get_White());
        this->_animatorTop2->Draw(spriteBatch, ::Microsoft::Xna::Framework::Vector2((this->EntityPosition->get_X() + 16.0f), (this->EntityPosition->get_Y() - 56.0f)), ::Microsoft::Xna::Framework::Color::get_White());
    }
    this->_animatorBottom->Draw(spriteBatch, ::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), this->EntityPosition->get_Y()), ::Microsoft::Xna::Framework::Color::get_White());
}

// ---- EnemyBonePutter.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBonePutter::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyBonePutter* {
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::BonePutter;
    this->_livesWings = ::ProjectZ::InGame::GameObjects::EnemyLives::BonePutterWing;
    this->_dropIndex = 2;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1083));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBonePutter::__ctor_Map_i_i_b(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, bool hasWings) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyBonePutter* {
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::BonePutter;
    this->_livesWings = ::ProjectZ::InGame::GameObjects::EnemyLives::BonePutterWing;
    this->_dropIndex = 2;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 16.0f));
    (this->ResetPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 16.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -32, 16, 32));
    (this->CanReset = true);
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)553, __t1, [__t1]() -> void { __t1->Reset(); }); }()));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1084), false));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition);
    (this->_animatorComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, sprite, ::Microsoft::Xna::Framework::Vector2::get_Zero()));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -4, -8, 8, 8, 8); (__t2->MoveCollision = ([&]() { auto __t3 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)554, __t3, [__t3](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t3->OnCollision(__a0); }); }())); (__t2->HoleOnPull = ([&]() { auto __t4 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Vector2, float)>::Method((intptr_t)555, __t4, [__t4](::Microsoft::Xna::Framework::Vector2 __a0, float __a1) -> void { __t4->OnHolePull(__a0, __a1); }); }())); (__t2->IgnoresZ = true); (__t2->Gravity = -0.075f); (__t2->DragAir = 0.875f); (__t2->CollisionTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(1048577)); (__t2->AvoidTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(130)); (__t2->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_i_i(posX, posY))); return __t2; }()));
    (this->_hasWings = hasWings);
    ::Microsoft::Xna::Framework::Rectangle roomRectangle = map->GetField_i_i(posX, posY);
    (this->_roomCenter = ::Microsoft::Xna::Framework::Vector2(static_cast<float>(((roomRectangle).get_Center()).X), static_cast<float>((((roomRectangle).get_Center()).Y + 8))));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateFlying = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t6 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)556, __t5, [__t5]() -> void { __t5->UpdateFlying(); }); }())); (__t6->Init = ([&]() { auto __t7 = this; return ::System::Delegate<void()>::Method((intptr_t)557, __t7, [__t7]() -> void { __t7->InitFlying(); }); }())); return __t6; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateJumping = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t9 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t8 = this; return ::System::Delegate<void()>::Method((intptr_t)558, __t8, [__t8]() -> void { __t8->UpdateJumping(); }); }())); (__t9->Init = ([&]() { auto __t10 = this; return ::System::Delegate<void()>::Method((intptr_t)559, __t10, [__t10]() -> void { __t10->InitJumping(); }); }())); return __t9; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateHole = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    this->_aiComponent->States->Add(__S(885), stateFlying);
    this->_aiComponent->States->Add(__S(940), stateJumping);
    this->_aiComponent->States->Add(__S(1085), stateHole);
    this->_aiComponent->ChangeState((this->_hasWings ? __S(885) : __S(940)), false);
    (this->_damageState = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, this->_aiComponent, sprite, (this->_hasWings ? this->_livesWings : this->_lives), this->_dropIndex, false, true, 396));
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiFallState>())->__ctor(this->_aiComponent, this->_body, static_cast<::System::Delegate<void()>*>(nullptr), static_cast<::System::Delegate<void()>*>(nullptr), 200);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -3.0f, -8.0f, 2.0f, 6.0f, 6.0f, 4.0f, true);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -6.0f, -15.0f, 2.0f, 12.0f, 14.0f, 8.0f, true);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* pushableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -6.0f, -15.0f, 2.0f, 12.0f, 14.0f, 4.0f, true);
    ([&]() { auto __t11 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t12 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent* { auto __t13 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageBox, ::ProjectZ::InGame::Things::HitType::Enemy, 2); (__t13->IsActive = (!this->_hasWings)); return __t13; }()))); this->AddComponent(__t11, __t12); }());
    ([&]() { auto __t14 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t15 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* { auto __t17 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableBox, ([&]() { auto __t16 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)560, __t16, [__t16](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t16->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())); (__t17->ArrowMultiplier = true); (__t17->BoomerangMultiplier = true); return __t17; }()))); this->AddComponent(__t14, __t15); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_animatorComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(pushableBox, ([&]() { auto __t18 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)561, __t18, [__t18](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t18->OnPush(__a0, __a1); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent>())->__ctor(this->_body, sprite)));
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow>())->__ctor_Map_GameObject_i_s(map, static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(924));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBonePutter::Reset() -> void {
    this->_aiComponent->ChangeState((this->_hasWings ? __S(885) : __S(940)), false);
    this->_aiComponent->ChangeState((this->_hasWings ? __S(885) : __S(940)), false);
    (this->_hitComponent->ArrowMultiplier = (this->_hasWings ? true : false));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBonePutter::StartJump() -> bool {
    return ((::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(940)) && this->_body->IsGrounded) && (this->EntityPosition->Z <= 0.0f));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBonePutter::InitFlying() -> void {
    this->_animator->Play_s(__S(1086));
    (this->_startPosition = this->EntityPosition->get_Position());
    (this->_targetPosition = this->_startPosition);
    (this->_flyCounter = 0.0f);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBonePutter::UpdateFlying() -> void {
    (this->_flyCounter -= ::ProjectZ::Game1::DeltaTime);
    if ((this->_flyCounter > 0.0f))
    {
        float lerpPercentage = (0.5f - (::System::MathF::Sin((((this->_flyCounter / this->_flyTime) * 3.1415927f) - 1.5707964f)) * 0.5f));
        ::Microsoft::Xna::Framework::Vector2 newPosition = ::Microsoft::Xna::Framework::Vector2::Lerp(this->_startPosition, this->_targetPosition, lerpPercentage);
        this->EntityPosition->Set_Vector2(newPosition);
    }
    else
    {
        this->ThrowBomb();
        this->EntityPosition->Set_Vector2(this->_targetPosition);
        (this->_startPosition = this->_targetPosition);
        ::Microsoft::Xna::Framework::Vector2 centerDirection = (this->EntityPosition->get_Position() - this->_roomCenter);
        float centerDistance = (centerDirection).Length();
        if ((centerDirection != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
        {
            (centerDirection).Normalize();
        }
        float centerRadian = ::System::MathF::Atan2((centerDirection).Y, (centerDirection).X);
        float centerOffset = ::System::Math::Clamp(((50.0f - centerDistance) / 25.0f), 0.0f, 1.0f);
        float randomRotation = (centerRadian - ((3.1415927f + (static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(0, 628)) / 100.0f)) * centerOffset));
        int32_t randomDistance = ::ProjectZ::Game1::RandomNumber->Next(12, 20);
        ((this->_targetPosition).X = ((this->_startPosition).X - (::System::MathF::Cos(randomRotation) * static_cast<float>(randomDistance))));
        ((this->_targetPosition).Y = ((this->_startPosition).Y - (::System::MathF::Sin(randomRotation) * static_cast<float>(randomDistance))));
        this->_animatorComponent->set_MirroredH(((this->_targetPosition).X > (this->_startPosition).X));
        this->_animatorComponent->UpdateSprite();
        (this->_flyTime = static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(600, 800)));
        (this->_flyCounter = this->_flyTime);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBonePutter::ThrowBomb() -> void {
    (this->_bombThrowCounter--);
    if ((this->_bombThrowCounter > 0))
    {
        return;
    }
    ::Microsoft::Xna::Framework::Vector2 playerDistance = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - this->EntityPosition->get_Position());
    if (((playerDistance).Length() > 64.0f))
    {
        return;
    }
    (this->_bombThrowCounter = ::ProjectZ::Game1::RandomNumber->Next(2, 6));
    ::ProjectZ::InGame::GameObjects::Things::ObjBomb* bomb = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjBomb>())->__ctor(this->Map, 0.0f, 0.0f, false, true, 1500, 1.75f);
    bomb->EntityPosition->Set_Vector3(::Microsoft::Xna::Framework::Vector3(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() + 1.0f), 18.0f));
    (bomb->Body->Velocity = ::Microsoft::Xna::Framework::Vector3(0.0f, 0.0f, 0.25f));
    (bomb->Body->Gravity = -0.1f);
    (bomb->Body->Bounciness = 0.4f);
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(bomb));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBonePutter::InitJumping() -> void {
    this->_animator->Play_s(__S(1087));
    (this->_body->IgnoresZ = false);
    (this->_body->IsGrounded = false);
    (this->_body->JumpStartHeight = 0.0f);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBonePutter::UpdateJumping() -> void {
    if (this->_body->IsGrounded)
    {
        this->Jump();
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBonePutter::Jump() -> void {
    float randomRotation = (static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(0, 628)) / 100.0f);
    ((this->_body->VelocityTarget).X = ((-::System::MathF::Cos(randomRotation)) * 0.25f));
    ((this->_body->VelocityTarget).Y = ((-::System::MathF::Sin(randomRotation)) * 0.25f));
    ((this->_body->Velocity).Z = 1.5f);
    this->_animatorComponent->set_MirroredH(((this->_body->VelocityTarget).X > 0.0f));
    this->_animatorComponent->UpdateSprite();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBonePutter::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* originObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if (::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(885)))
    {
        if ((((hitType == ::ProjectZ::InGame::Things::HitType::Bomb) || (hitType == ::ProjectZ::InGame::Things::HitType::BombArrow)) || (hitType == ::ProjectZ::InGame::Things::HitType::Hookshot)))
        {
            return ::ProjectZ::InGame::Things::Values_HitCollision::Blocking;
        }
        if (((hitType == ::ProjectZ::InGame::Things::HitType::SwordShot) || ((hitType & ::ProjectZ::InGame::Things::HitType::AnySword) != static_cast<::ProjectZ::InGame::Things::HitType>(0))))
        {
            this->_aiComponent->ChangeState(__S(940), false);
            (this->_hitComponent->ArrowMultiplier = false);
            (this->_damageField->IsActive = true);
        }
        else
        {
            if ((hitType == ::ProjectZ::InGame::Things::HitType::Bow))
            {
                (this->_damageState->DropTableIndex = 7);
                (this->_damageState->ExplosionOffsetY = -16);
            }
            else
            {
                if ((hitType == ::ProjectZ::InGame::Things::HitType::MagicRod))
                {
                    this->_aiComponent->ChangeState(__S(940), false);
                    (this->_damageState->DropTableIndex = 0);
                }
                else
                {
                    if (((hitType == ::ProjectZ::InGame::Things::HitType::Boomerang) || (hitType == ::ProjectZ::InGame::Things::HitType::MagicPowder)))
                    {
                        this->_damageState->NullifyDeathEffects(false);
                        (this->_damageState->DropTableIndex = 9);
                        this->_damageState->BaseOnDeath(pieceOfPower);
                        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(682), true, 1.0f, 0.0f, false, 0.0f);
                        ::ProjectZ::InGame::GameObjects::Effects::ObjAnimator* explosionAnimation = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_s_s_b(this->Map, (static_cast<int32_t>(this->EntityPosition->get_X()) - 8), (static_cast<int32_t>(this->EntityPosition->get_Y()) - 26), ::ProjectZ::InGame::Things::Values::LayerTop, __S(688), __S(196), true);
                        this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(explosionAnimation));
                        return ::ProjectZ::InGame::Things::Values_HitCollision::Blocking;
                    }
                }
            }
        }
    }
    ::ProjectZ::InGame::Things::Values_HitCollision hit = this->_damageState->OnHit(originObject, direction, hitType, damage, pieceOfPower);
    if ((this->_damageState->CurrentLives <= 0))
    {
        (this->_damageField->IsActive = false);
        (this->_hitComponent->IsActive = false);
    }
    return hit;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBonePutter::OnHolePull(::Microsoft::Xna::Framework::Vector2 direction, float percentage) -> void {
    if ((percentage < 0.5f))
    {
        return;
    }
    this->_aiComponent->ChangeState(__S(1085), false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBonePutter::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    if ((type == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact))
    {
        (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3(((direction).X * 2.5f), ((direction).Y * 2.5f), (this->_body->Velocity).Z));
    }
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBonePutter::OnCollision(::ProjectZ::InGame::Things::Values_BodyCollision collision) -> void {
    if (((collision & ::ProjectZ::InGame::Things::Values_BodyCollision::Horizontal) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)))
    {
        ((this->_body->Velocity).X = ((-(this->_body->Velocity).X) * 0.5f));
    }
    if (((collision & ::ProjectZ::InGame::Things::Values_BodyCollision::Vertical) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)))
    {
        ((this->_body->Velocity).Y = ((-(this->_body->Velocity).Y) * 0.5f));
    }
}

// ---- EnemyGopongaFlower.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGopongaFlower::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyGopongaFlower* {
    this->_blockSound = false;
    this->_dealsDamage = true;
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::GopongaFlower;
    this->_dropIndex = 4;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1176));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGopongaFlower::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyGopongaFlower* {
    this->_blockSound = false;
    this->_dealsDamage = true;
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::GopongaFlower;
    this->_dropIndex = 4;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 8)), 0.0f));
    (this->ResetPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 8)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -8, 16, 16));
    (this->CanReset = true);
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)765, __t1, [__t1]() -> void { __t1->Reset(); }); }()));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1177), false));
    this->_animator->Play_s(__S(96));
    for (::ProjectZ::InGame::GameObjects::Base::Frame* frame : ::System::iter(*(this->_animator->get_CurrentAnimation()->Frames)))
    {
        (this->_animationLength += frame->get_FrameTime());
    }
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition);
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, sprite, ::Microsoft::Xna::Framework::Vector2(-8.0f, -8.0f));
    ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -8, -8, 16, 16, 8); (__t2->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_i_i(posX, posY))); (__t2->CollisionTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(1048577)); (__t2->IgnoresZ = true); return __t2; }());
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->States->Add(__S(96), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0());
    this->_aiComponent->ChangeState(__S(96), false);
    (this->_damageState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState* { auto __t3 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), body, this->_aiComponent, sprite, this->_lives, this->_dropIndex, true, true, 396); (__t3->HitMultiplierX = 0.0f); (__t3->HitMultiplierY = 0.0f); (__t3->OnBurn = ([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)766, __t4, [__t4]() -> void { __t4->OnBurn(); }); }())); return __t3; }()));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, -6.0f, -6.0f, 12.0f, 12.0f, 8.0f);
    (this->_collisionBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, -5.0f, -5.0f, 10.0f, 10.0f, 8.0f));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, -8.0f, -8.0f, 16.0f, 16.0f, 8.0f);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    ([&]() { auto __t5 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t6 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageBox, ::ProjectZ::InGame::Things::HitType::Enemy, 4))); this->AddComponent(__t5, __t6); }());
    ([&]() { auto __t7 = ::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index; auto __t8 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_collisionComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BoxCollisionComponent>())->__ctor(this->_collisionBox, ::ProjectZ::InGame::Things::Values_CollisionTypes::Enemy))); this->AddComponent(__t7, __t8); }());
    ([&]() { auto __t9 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t10 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* { auto __t12 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableBox, ([&]() { auto __t11 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)767, __t11, [__t11](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t11->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())); (__t12->BoomerangMultiplier = true); return __t12; }()))); this->AddComponent(__t9, __t10); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t13 = this; return ::System::Delegate<void()>::Method((intptr_t)768, __t13, [__t13]() -> void { __t13->Update(); }); }()))));
    ([&]() { auto __t14 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t15 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_pushComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(body->BodyBox, ([&]() { auto __t16 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)769, __t16, [__t16](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t16->OnPush(__a0, __a1); }); }())))); this->AddComponent(__t14, __t15); }());
    ([&]() { auto __t17 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index; auto __t18 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent* { auto __t19 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(body, sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer); (__t19->WaterOutline = false); return __t19; }())); this->AddComponent(__t17, __t18); }());
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGopongaFlower::Reset() -> void {
    this->_animator->Continue();
    (this->_damageField->IsActive = true);
    (this->_hitComponent->IsActive = true);
    (this->_pushComponent->IsActive = true);
    this->_aiComponent->ChangeState(__S(96), false);
    this->_aiComponent->ChangeState(__S(96), false);
    if ((static_cast<::System::Object*>(this->_collisionComponent) == static_cast<::System::Object*>(nullptr)))
    {
        ([&]() { auto __t1 = ::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index; auto __t2 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_collisionComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BoxCollisionComponent>())->__ctor(this->_collisionBox, ::ProjectZ::InGame::Things::Values_CollisionTypes::Enemy))); this->AddComponent(__t1, __t2); }());
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGopongaFlower::OnBurn() -> void {
    this->_animator->Pause();
    (this->_dealsDamage = false);
    (this->_damageField->IsActive = false);
    (this->_hitComponent->IsActive = false);
    (this->_pushComponent->IsActive = false);
    this->RemoveComponent(::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index);
    (this->_collisionComponent = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::BoxCollisionComponent*>(nullptr));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGopongaFlower::Update() -> void {
    if (this->_blockSound)
    {
        (this->_soundCooldown += ::ProjectZ::Game1::DeltaTime);
        if ((this->_soundCooldown > 220.0f))
        {
            (this->_soundCooldown = 0.0f);
            (this->_blockSound = false);
        }
    }
    this->_animator->SetFrame(0);
    this->_animator->SetTime(::System::fmod_(::ProjectZ::Game1::TotalGameTime, static_cast<double>(this->_animationLength)));
    this->_animator->Update();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGopongaFlower::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGopongaFlower::ValidateHit(::ProjectZ::InGame::Things::HitType hitType, bool pieceOfPower) -> bool {
    if ((((hitType & ::ProjectZ::InGame::Things::HitType::PegasusBootsSword) != static_cast<::ProjectZ::InGame::Things::HitType>(0)) && (::ProjectZ::Game1::GameManager->SwordLevel == 2)))
    {
        return true;
    }
    if (((((((hitType == ::ProjectZ::InGame::Things::HitType::BowWow) || (hitType == ::ProjectZ::InGame::Things::HitType::Hookshot)) || (hitType == ::ProjectZ::InGame::Things::HitType::MagicRod)) || (hitType == ::ProjectZ::InGame::Things::HitType::Boomerang)) || (((hitType & ::ProjectZ::InGame::Things::HitType::Sword2) != static_cast<::ProjectZ::InGame::Things::HitType>(0)) && ((hitType & ::ProjectZ::InGame::Things::HitType::SwordSpin) != static_cast<::ProjectZ::InGame::Things::HitType>(0)))) || (((hitType & ::ProjectZ::InGame::Things::HitType::Sword2) != static_cast<::ProjectZ::InGame::Things::HitType>(0)) && pieceOfPower)))
    {
        return true;
    }
    return false;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGopongaFlower::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* originObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if (this->ValidateHit(hitType, pieceOfPower))
    {
        if (((hitType != ::ProjectZ::InGame::Things::HitType::BowWow) && ((hitType == ::ProjectZ::InGame::Things::HitType::MagicRod) || (damage >= this->_damageState->CurrentLives))))
        {
            (this->_damageState->HitMultiplierX = 4.0f);
            (this->_damageState->HitMultiplierY = 4.0f);
        }
        if (this->_dealsDamage)
        {
            if (this->_damageState->IsInDamageState())
            {
                (this->_damageState->DamageTrigger->CurrentTime = 0.0);
            }
            ::ProjectZ::InGame::Things::Values_HitCollision hit = this->_damageState->OnHit(originObject, direction, hitType, damage, pieceOfPower);
            if ((this->_damageState->CurrentLives <= 0))
            {
                (this->_damageField->IsActive = false);
                (this->_hitComponent->IsActive = false);
                (this->_pushComponent->IsActive = false);
            }
            return hit;
        }
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    if ((!this->_blockSound))
    {
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(194), true, 1.0f, 0.0f, false, 0.0f);
        (this->_blockSound = true);
    }
    return ::ProjectZ::InGame::Things::Values_HitCollision::Blocking;
}

// ---- EnemyMoblinPigSwordSword.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinPigSwordSword::__ctor(::ProjectZ::InGame::Map::Map* map, ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinPigSword* owner) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinPigSwordSword* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->_owner = owner);
    this->_owner->EntityPosition->AddPositionListener(::System::TypeOf<::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinSwordSword>(), ([&]() { auto __t1 = this; return ::System::Delegate<void(::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition*)>::Method((intptr_t)932, __t1, [__t1](::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition* __a0) -> void { __t1->PositionChange(__a0); }); }()));
    (this->_direction = this->_owner->get_Direction());
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(owner->EntityPosition->get_X(), (owner->EntityPosition->get_Y() - 1.0f), owner->EntityPosition->Z));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-22, -32, 44, 48));
    (this->CanReset = false);
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1227), false));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2(-8.0f, -15.0f));
    (this->_damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_f_f_f_f_f_f(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 4.0f));
    (this->_collisionBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_f_f_f_f_f_f(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 4.0f));
    this->UpdateBoxes();
    ([&]() { auto __t2 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t3 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(this->_damageBox, ::ProjectZ::InGame::Things::HitType::Enemy, 2))); this->AddComponent(__t2, __t3); }());
    ([&]() { auto __t4 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t5 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(this->_collisionBox, ([&]() { auto __t6 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)933, __t6, [__t6](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t6->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())))); this->AddComponent(__t4, __t5); }());
    ([&]() { auto __t7 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t8 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_pushComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent* { auto __t10 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(this->_damageBox, ([&]() { auto __t9 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)934, __t9, [__t9](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t9->OnPush(__a0, __a1); }); }())); (__t10->RepelParticle = true); return __t10; }()))); this->AddComponent(__t7, __t8); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t11 = this; return ::System::Delegate<void()>::Method((intptr_t)935, __t11, [__t11]() -> void { __t11->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent>())->__ctor(this->_sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinPigSwordSword::PositionChange(::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition* position) -> void {
    this->EntityPosition->Set_Vector2(::Microsoft::Xna::Framework::Vector2(position->get_X(), ((position->get_Y() - position->Z) - 1.0f)));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinPigSwordSword::Update() -> void {
    (this->_direction = this->_owner->get_Direction());
    this->UpdateBoxes();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinPigSwordSword::UpdateBoxes() -> void {
    ((this->_damageBox->Box).X = ((this->EntityPosition->get_X() - 8.0f) + static_cast<float>((this->_animator->CollisionRectangle).X)));
    ((this->_damageBox->Box).Y = ((this->EntityPosition->get_Y() - 15.0f) + static_cast<float>((this->_animator->CollisionRectangle).Y)));
    ((this->_damageBox->Box).Width = static_cast<float>((this->_animator->CollisionRectangle).Width));
    ((this->_damageBox->Box).Height = static_cast<float>((this->_animator->CollisionRectangle).Height));
    int32_t collisionX = static_cast<int32_t>((this->_damageBox->Box).X);
    int32_t collisionY = static_cast<int32_t>((this->_damageBox->Box).Y);
    int32_t collisionW = static_cast<int32_t>((this->_damageBox->Box).Width);
    int32_t collisionH = static_cast<int32_t>((this->_damageBox->Box).Height);
    switch (this->_direction)
    {
    case 0:
    {
        {
            (collisionW = ((static_cast<int32_t>((this->_damageBox->Box).Width) * 4) / 6));
            (collisionX += (static_cast<int32_t>((this->_damageBox->Box).Width) - collisionW));
            break;
        }
    }
    case 1:
    {
        {
            (collisionH = ((static_cast<int32_t>((this->_damageBox->Box).Height) * 4) / 6));
            (collisionY += (static_cast<int32_t>((this->_damageBox->Box).Height) - collisionH));
            break;
        }
    }
    case 2:
    {
        {
            (collisionW = ((static_cast<int32_t>((this->_damageBox->Box).Width) * 4) / 6));
            break;
        }
    }
    case 3:
    {
        {
            (collisionH = ((static_cast<int32_t>((this->_damageBox->Box).Height) * 4) / 6));
            break;
        }
    }
    }
    ((this->_collisionBox->Box).X = static_cast<float>(collisionX));
    ((this->_collisionBox->Box).Y = static_cast<float>(collisionY));
    ((this->_collisionBox->Box).Width = static_cast<float>(collisionW));
    ((this->_collisionBox->Box).Height = static_cast<float>(collisionH));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinPigSwordSword::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    if ((type == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact))
    {
        ((this->_owner->get_Body()->Velocity).X = ((direction).X * 2.5f));
        ((this->_owner->get_Body()->Velocity).Y = ((direction).Y * 2.5f));
    }
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinPigSwordSword::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if (((((((hitType == ::ProjectZ::InGame::Things::HitType::MagicRod) || (hitType == ::ProjectZ::InGame::Things::HitType::MagicPowder)) || (hitType == ::ProjectZ::InGame::Things::HitType::Bow)) || (hitType == ::ProjectZ::InGame::Things::HitType::Hookshot)) || (hitType == ::ProjectZ::InGame::Things::HitType::Boomerang)) || ((this->_lastHitTime != 0.0) && ((::ProjectZ::Game1::TotalGameTime - this->_lastHitTime) < 250.0))))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    (this->_lastHitTime = ::ProjectZ::Game1::TotalGameTime);
    ((this->_owner->get_Body()->Velocity).X = ((direction).X * 1.5f));
    ((this->_owner->get_Body()->Velocity).Y = ((direction).Y * 1.5f));
    return static_cast<::ProjectZ::InGame::Things::Values_HitCollision>(152);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinPigSwordSword::get_Animator() -> ::ProjectZ::InGame::GameObjects::Base::Animator* {
    return this->_animator;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinPigSwordSword::get_Sprite() -> ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* {
    return this->_sprite;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinPigSwordSword::get_DamageField() -> ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent* {
    return this->_damageField;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinPigSwordSword::get_HitComponent() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* {
    return this->_hitComponent;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinPigSwordSword::get_PushComponent() -> ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent* {
    return this->_pushComponent;
}

// ---- EnemyPokey.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPokey::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyPokey* {
    this->_moveSpeed = 0.33333334f;
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::Pokey;
    this->_dropIndex = 2;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1261));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPokey::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyPokey* {
    this->_moveSpeed = 0.33333334f;
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::Pokey;
    this->_dropIndex = 2;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->ResetPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-10, -48, 20, 48));
    (this->CanReset = true);
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1065, __t1, [__t1]() -> void { __t1->Reset(); }); }()));
    (this->_spriteHead = ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(1261)));
    (this->_spriteBody = ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(1262)));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_s_CPosition(__S(1262), this->EntityPosition));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -7, -14, 14, 14, 8); (__t2->CollisionTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(1048593)); (__t2->AvoidTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(130)); (__t2->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_i_i(posX, posY))); (__t2->AbsorbPercentage = 0.75f); (__t2->Gravity = -0.15f); (__t2->Bounciness = 0.35f); (__t2->Drag = 0.8f); (__t2->DragAir = 0.8f); (__t2->MaxJumpHeight = 4.0f); (__t2->IgnoreHeight = true); return __t2; }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateMoving = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t3 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t3->Init = ([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)1066, __t4, [__t4]() -> void { __t4->InitWalking(); }); }())); return __t3; }());
    stateMoving->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)1067, __t5, [__t5]() -> void { __t5->ChangeDirection(); }); }()), 550, 850)));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->States->Add(__S(709), stateMoving);
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiFallState>())->__ctor(this->_aiComponent, this->_body, static_cast<::System::Delegate<void()>*>(nullptr), static_cast<::System::Delegate<void()>*>(nullptr), 600);
    (this->_damageState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState* { auto __t6 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, this->_aiComponent, this->_sprite, this->_lives, this->_dropIndex, true, true, 396); (__t6->OnBurn = ([&]() { auto __t7 = this; return ::System::Delegate<void()>::Method((intptr_t)1068, __t7, [__t7]() -> void { __t7->OnBurn(); }); }())); return __t6; }()));
    this->_aiComponent->ChangeState(__S(709), false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -3.0f, -8.0f, 0.0f, 6.0f, 6.0f, 16.0f, false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -7.0f, -14.0f, 0.0f, 14.0f, 14.0f, 24.0f, false);
    ([&]() { auto __t8 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t9 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageBox, ::ProjectZ::InGame::Things::HitType::Enemy, 2))); this->AddComponent(__t8, __t9); }());
    ([&]() { auto __t10 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t11 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* { auto __t13 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableBox, ([&]() { auto __t12 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)1069, __t12, [__t12](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t12->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())); (__t13->BoomerangMultiplier = true); (__t13->MagicRodMultiplier = true); return __t13; }()))); this->AddComponent(__t10, __t11); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    ([&]() { auto __t14 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t15 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_pushComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(this->_body->BodyBox, ([&]() { auto __t16 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)1070, __t16, [__t16](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t16->OnPush(__a0, __a1); }); }())))); this->AddComponent(__t14, __t15); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent>())->__ctor_DrawTemplate_i_CPosition(([&]() { auto __t17 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)1071, __t17, [__t17](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t17->Draw(__a0); }); }()), ::ProjectZ::InGame::Things::Values::LayerPlayer, this->EntityPosition)));
    ([&]() { auto __t18 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index; auto __t19 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent* { auto __t20 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent>())->__ctor(this->_body, this->_sprite); (__t20->ShadowWidth = 10); (__t20->ShadowHeight = 5); return __t20; }())); this->AddComponent(__t18, __t19); }());
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPokey::Reset() -> void {
    (this->_state = 0);
    this->_sprite->SetSprite(this->_spriteBody);
    (this->_damageField->IsActive = true);
    (this->_hitComponent->IsActive = true);
    (this->_pushComponent->IsActive = true);
    (this->_damageState->CurrentLives = ::ProjectZ::InGame::GameObjects::EnemyLives::Pokey);
    this->_aiComponent->ChangeState(__S(709), false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPokey::OnBurn() -> void {
    (this->_damageField->IsActive = false);
    (this->_hitComponent->IsActive = false);
    (this->_pushComponent->IsActive = false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPokey::InitWalking() -> void {
    this->ChangeDirection();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPokey::ChangeDirection() -> void {
    (this->_direction = ::ProjectZ::Game1::RandomNumber->Next(0, 4));
    (this->_body->VelocityTarget = (::ProjectZ::InGame::GameObjects::Base::AnimationHelper::DirectionOffset->at(this->_direction) * this->_moveSpeed));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPokey::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPokey::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    if ((static_cast<::System::Object*>(this->_sprite->SpriteShader) != static_cast<::System::Object*>(nullptr)))
    {
        spriteBatch->End();
        ::ProjectZ::InGame::Map::ObjectManager::SpriteBatchBegin(spriteBatch, this->_sprite->SpriteShader);
    }
    float posY = (this->EntityPosition->get_Y() - this->EntityPosition->Z);
    if ((this->_state == 0))
    {
        ::ProjectZ::InGame::Graphics::DrawHelper::DrawNormalized_SpriteBatch_DictAtlasEntry_Vector2_Color(spriteBatch, this->_spriteBody, ::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), posY), this->_sprite->Color);
        (posY -= 12.0f);
    }
    float offsetX = 0.0f;
    if ((this->_state <= 1))
    {
        if ((this->_state == 0))
        {
            (offsetX = static_cast<float>(::System::Math::Sin((::ProjectZ::Game1::TotalGameTime * 0.0125))));
        }
        ::ProjectZ::InGame::Graphics::DrawHelper::DrawNormalized_SpriteBatch_DictAtlasEntry_Vector2_Color(spriteBatch, this->_spriteBody, ::Microsoft::Xna::Framework::Vector2((this->EntityPosition->get_X() + offsetX), posY), this->_sprite->Color);
        (posY -= 12.0f);
    }
    (offsetX = ((-static_cast<float>(::System::Math::Sin((::ProjectZ::Game1::TotalGameTime * 0.0125)))) * static_cast<float>(((this->_state == 0) ? 2 : 1))));
    ::ProjectZ::InGame::Graphics::DrawHelper::DrawNormalized_SpriteBatch_DictAtlasEntry_Vector2_Color(spriteBatch, this->_spriteHead, ::Microsoft::Xna::Framework::Vector2((this->EntityPosition->get_X() + offsetX), posY), this->_sprite->Color);
    if ((this->_state >= 2))
    {
        ((this->_sprite->DrawOffset).X = offsetX);
    }
    if ((static_cast<::System::Object*>(this->_sprite->SpriteShader) != static_cast<::System::Object*>(nullptr)))
    {
        spriteBatch->End();
        ::ProjectZ::InGame::Map::ObjectManager::SpriteBatchBegin(spriteBatch, static_cast<::ProjectZ::InGame::Graphics::SpriteShader*>(nullptr));
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPokey::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if (this->_damageState->IsInDamageState())
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    (damage = ((damage <= 1) ? ((this->_state < 2) ? 0 : 1) : damage));
    (this->_damageState->PlayHitSound = ((damage == 0) ? false : true));
    if ((!this->_damageState->PlayHitSound))
    {
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(682), true, 1.0f, 0.0f, false, 0.0f);
    }
    (this->_damageState->HitMultiplierX = static_cast<float>(((damage == 0) ? 0 : 5)));
    (this->_damageState->HitMultiplierY = static_cast<float>(((damage == 0) ? 0 : 5)));
    if (((this->_damageState->CurrentLives > 0) && (damage <= 1)))
    {
        (this->_state += 1);
        if ((this->_state <= 2))
        {
            (this->EntityPosition->Z = 14.0f);
            ((this->_body->Velocity).Z = -0.5f);
            ::ProjectZ::InGame::GameObjects::Enemies::EnemyPokeyPart* bodyPart = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Enemies::EnemyPokeyPart>())->__ctor(this->Map, this->EntityPosition->get_X(), this->EntityPosition->get_Y(), (direction * 2.0f), this->_body->Velocity);
            this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(bodyPart));
        }
    }
    if ((this->_state == 2))
    {
        this->_sprite->SetSprite(this->_spriteHead);
    }
    ::ProjectZ::InGame::Things::Values_HitCollision hit = this->_damageState->OnHit(gameObject, direction, hitType, damage, pieceOfPower);
    if ((this->_damageState->CurrentLives <= 0))
    {
        (this->_damageField->IsActive = false);
        (this->_hitComponent->IsActive = false);
        (this->_pushComponent->IsActive = false);
    }
    return hit;
}

// ---- EnemyThwimp.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyThwimp::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyThwimp* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1306));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyThwimp::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyThwimp* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Damage);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->ResetPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -64, 16, 114));
    (this->CanReset = true);
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1238, __t1, [__t1]() -> void { __t1->Reset(); }); }()));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1307), false));
    this->_animator->Play_s(__S(96));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -7, -16, 14, 16, 8); (__t2->MoveCollision = ([&]() { auto __t3 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)1239, __t3, [__t3](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t3->OnCollision(__a0); }); }())); (__t2->Drag = 0.8f); (__t2->IgnoresZ = true); (__t2->Gravity2D = 0.165f); return __t2; }()));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition);
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, sprite, ::Microsoft::Xna::Framework::Vector2(-8.0f, -16.0f));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateIdle = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)1240, __t4, [__t4]() -> void { __t4->UpdateIdle(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateFall = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t5 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t5->Init = ([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)1241, __t6, [__t6]() -> void { __t6->InitFall(); }); }())); return __t5; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateWait = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t7 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t7->Init = ([&]() { auto __t8 = this; return ::System::Delegate<void()>::Method((intptr_t)1242, __t8, [__t8]() -> void { __t8->InitWait(); }); }())); return __t7; }());
    stateWait->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(700, static_cast<::System::Delegate<void(double)>*>(nullptr), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(909), false);
            return;
        }), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateReturn = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t9 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t9->Init = ([&]() { auto __t10 = this; return ::System::Delegate<void()>::Method((intptr_t)1243, __t10, [__t10]() -> void { __t10->InitReturn(); }); }())); return __t9; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateReturned = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t11 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t11->Init = ([&]() { auto __t12 = this; return ::System::Delegate<void()>::Method((intptr_t)1244, __t12, [__t12]() -> void { __t12->InitReturned(); }); }())); return __t11; }());
    stateReturned->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(550, static_cast<::System::Delegate<void(double)>*>(nullptr), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(96), false);
            return;
        }), true)));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->States->Add(__S(96), stateIdle);
    this->_aiComponent->States->Add(__S(1183), stateFall);
    this->_aiComponent->States->Add(__S(1018), stateWait);
    this->_aiComponent->States->Add(__S(909), stateReturn);
    this->_aiComponent->States->Add(__S(1308), stateReturned);
    this->_aiComponent->ChangeState(__S(96), false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -5.0f, -10.0f, 0.0f, 10.0f, 8.0f, 4.0f, false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -5.0f, -10.0f, 0.0f, 10.0f, 8.0f, 8.0f, false);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageBox, ::ProjectZ::InGame::Things::HitType::Enemy, 2)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableBox, ([&]() { auto __t13 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)1245, __t13, [__t13](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t13->OnHit(__a0, __a1, __a2, __a3, __a4); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent>())->__ctor(sprite, ::ProjectZ::InGame::Things::Values::LayerBottom)));
    this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyThwimp::Reset() -> void {
    this->_aiComponent->ChangeState(__S(96), false);
    (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3::get_Zero());
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_body->IgnoresZ = true);
    this->_animator->Play_s(__S(96));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyThwimp::UpdateIdle() -> void {
    ::Microsoft::Xna::Framework::Vector2 distance = (this->EntityPosition->get_Position() - ::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position());
    float distanceH = ::System::Math::Abs((distance).X);
    bool angry = (distanceH < 40.0f);
    this->_animator->Play_s((angry ? __S(1309) : __S(96)));
    if ((distanceH < 22.0f))
    {
        this->_aiComponent->ChangeState(__S(1183), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyThwimp::InitFall() -> void {
    (this->_body->IgnoresZ = false);
    this->_animator->Play_s(__S(1309));
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1040), true, 1.0f, 0.0f, false, 0.0f);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyThwimp::InitWait() -> void {
    this->_animator->Play_s(__S(96));
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(194), true, 1.0f, 0.0f, false, 0.0f);
    if (::ProjectZ::InGame::Things::GameSettings::ExScreenShake)
    {
        ::ProjectZ::Game1::GameManager->ShakeScreen(35, 0.0f, 0.75f, 0.0f, 50.0f, 1, 1);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyThwimp::InitReturn() -> void {
    (this->_body->IgnoresZ = true);
    ((this->_body->VelocityTarget).Y = -0.5f);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyThwimp::InitReturned() -> void {
    ((this->_body->VelocityTarget).Y = 0.0f);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyThwimp::OnCollision(::ProjectZ::InGame::Things::Values_BodyCollision collision) -> void {
    if ((((collision & ::ProjectZ::InGame::Things::Values_BodyCollision::Bottom) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)) && ::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(1183))))
    {
        this->_aiComponent->ChangeState(__S(1018), false);
    }
    else
    {
        if ((((collision & ::ProjectZ::InGame::Things::Values_BodyCollision::Top) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)) && ::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(909))))
        {
            this->_aiComponent->ChangeState(__S(1308), false);
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyThwimp::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* originObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    return ::ProjectZ::InGame::Things::Values_HitCollision::RepellingParticle;
}

// ---- MBossBlainoGlove.cs
auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossBlainoGlove::__ctor(::ProjectZ::InGame::Map::Map* map, ::ProjectZ::InGame::GameObjects::MidBoss::MBossBlaino* blaino, ::Microsoft::Xna::Framework::Vector2 position, ::System::String* resetDoor) -> ::ProjectZ::InGame::GameObjects::MidBoss::MBossBlainoGlove* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f((position).X, (position).Y, 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(0, 0, 11, 11));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, 0.0f, 0.0f, 0.0f, 11.0f, 11.0f, 8.0f, false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, 0.0f, 0.0f, 0.0f, 11.0f, 11.0f, 8.0f, false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* pushableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, 0.0f, 0.0f, 0.0f, 11.0f, 11.0f, 8.0f, false);
    ([&]() { auto __t1 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t2 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent* { auto __t3 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageBox, ::ProjectZ::InGame::Things::HitType::Enemy, 4); (__t3->OnDamage = ([&]() { auto __t4 = this; return ::System::Delegate<bool()>::Method((intptr_t)1746, __t4, [__t4]() -> bool { return __t4->DamagePlayer(); }); }())); (__t3->PushMultiplier = 2.25f); return __t3; }()))); this->AddComponent(__t1, __t2); }());
    ([&]() { auto __t5 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t6 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableBox, ([&]() { auto __t7 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)1747, __t7, [__t7](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t7->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())))); this->AddComponent(__t5, __t6); }());
    ([&]() { auto __t8 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t9 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_pushComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(pushableBox, ([&]() { auto __t10 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)1748, __t10, [__t10](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t10->OnPush(__a0, __a1); }); }())))); this->AddComponent(__t8, __t9); }());
    (this->_blaino = blaino);
    (this->_resetDoor = resetDoor);
    return this;
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossBlainoGlove::SetHitDirection(int32_t direction) -> void {
    (this->_hitDirection = direction);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossBlainoGlove::SetPosition(::Microsoft::Xna::Framework::Vector2 newPosition) -> void {
    this->EntityPosition->Set_Vector2(newPosition);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossBlainoGlove::DamagePlayer() -> bool {
    if ((((this->_blaino->get_CurrentAttack() != ::ProjectZ::InGame::GameObjects::MidBoss::BlainoAttack::None) && ::ProjectZ::InGame::Map::MapManager::ObjLink->IsBlockingState()) && (((this->_hitDirection == -1) && (::ProjectZ::InGame::Map::MapManager::ObjLink->Direction != 0)) || ((this->_hitDirection == 1) && (::ProjectZ::InGame::Map::MapManager::ObjLink->Direction != 2)))))
    {
        this->_blaino->GlovePush(::Microsoft::Xna::Framework::Vector2((static_cast<float>((-this->_hitDirection)) * 3.5f), 0.0f));
        (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Body()->Velocity += ::Microsoft::Xna::Framework::Vector3((static_cast<float>(this->_hitDirection) * 3.5f), 0.0f, 0.0f));
        return false;
    }
    if ((!this->_damageField->DamagePlayer()))
    {
        return false;
    }
    {
        auto __t2 = this->_blaino->get_CurrentAttack();
        if (((__t2 == ::ProjectZ::InGame::GameObjects::MidBoss::BlainoAttack::Haymaker) && this->_blaino->get_KnockoutWindow()))
        {
            ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1006), true, 1.0f, 0.0f, false, 0.0f);
            ::ProjectZ::InGame::Map::MapManager::ObjLink->Knockout(::Microsoft::Xna::Framework::Vector2((static_cast<float>(this->_hitDirection) * 0.75f), -1.0f), this->_resetDoor);
            goto __sw_end1;
        }
        else if ((__t2 == ::ProjectZ::InGame::GameObjects::MidBoss::BlainoAttack::Lunge))
        {
            ::ProjectZ::InGame::Map::MapManager::ObjLink->Stun(2667, true);
            goto __sw_end1;
        }
    }
    __sw_end1:;
    return true;
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossBlainoGlove::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if (this->_blaino->IsInvulnerable())
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    if (((hitType & ::ProjectZ::InGame::Things::HitType::AnySword) == static_cast<::ProjectZ::InGame::Things::HitType>(0)))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    if ((((hitType & ::ProjectZ::InGame::Things::HitType::SwordSpin) != static_cast<::ProjectZ::InGame::Things::HitType>(0)) || this->_blaino->PlayerFacingAway()))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    this->_blaino->GloveParried(direction);
    return ::ProjectZ::InGame::Things::Values_HitCollision::Blocking;
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossBlainoGlove::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    if ((this->_blaino->get_CurrentAttack() != ::ProjectZ::InGame::GameObjects::MidBoss::BlainoAttack::None))
    {
        return false;
    }
    this->_blaino->OnPush(direction, type);
    return true;
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossBlainoGlove::OnDeath() -> void {
    (this->_damageField->IsActive = false);
    (this->_hitComponent->IsActive = false);
    (this->_pushComponent->IsActive = false);
}

// ---- MBossSmasher.cs
auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossSmasher::__ctor(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* saveKey) -> ::ProjectZ::InGame::GameObjects::MidBoss::MBossSmasher* {
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::Smasher;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map_s(map, __S(2496));
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->ResetPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-7, -12, 14, 12));
    (this->CanReset = false);
    (this->_saveKey = saveKey);
    if (((!::System::String::IsNullOrEmpty(this->_saveKey)) && ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(this->_saveKey), __S(73))))
    {
        (this->IsDead = true);
        return this;
    }
    if ((static_cast<::System::Object*>(map) != static_cast<::System::Object*>(nullptr)))
    {
        (this->_fieldRectangle = map->GetField_i_i(posX, posY));
    }
    this->EntityPosition->AddPositionListener(::System::TypeOf<::ProjectZ::InGame::GameObjects::MidBoss::MBossSmasher>(), ([&]() { auto __t1 = this; return ::System::Delegate<void(::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition*)>::Method((intptr_t)1936, __t1, [__t1](::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition* __a0) -> void { __t1->OnPositionChange(__a0); }); }()));
    (this->_pickupCurveX = (::System::gc_alloc<::ProjectZ::InGame::Graphics::CubicBezier>())->__ctor(100, ::Microsoft::Xna::Framework::Vector2(0.6f, 0.8f), ::Microsoft::Xna::Framework::Vector2(0.7f, 1.0f)));
    (this->_pickupCurveY = (::System::gc_alloc<::ProjectZ::InGame::Graphics::CubicBezier>())->__ctor(100, ::Microsoft::Xna::Framework::Vector2(0.15f, 0.55f), ::Microsoft::Xna::Framework::Vector2(0.15f, 1.0f)));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(2497), false));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2(0.0f, 0.0f));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -7, -12, 14, 12, 8); (__t2->MoveCollision = ([&]() { auto __t3 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)1937, __t3, [__t3](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t3->OnCollision(__a0); }); }())); (__t2->Drag = 0.65f); (__t2->DragAir = 0.75f); (__t2->Gravity = -0.125f); (__t2->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_i_i(posX, posY))); return __t2; }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateWaiting = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t4 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t4->Init = ([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)1938, __t5, [__t5]() -> void { __t5->InitWaiting(); }); }())); return __t4; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateWalk = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t7 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)1939, __t6, [__t6]() -> void { __t6->UpdateWalk(); }); }())); (__t7->Init = ([&]() { auto __t8 = this; return ::System::Delegate<void()>::Method((intptr_t)1940, __t8, [__t8]() -> void { __t8->InitWalk(); }); }())); return __t7; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* statePickup = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t9 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t9->Init = ([&]() { auto __t10 = this; return ::System::Delegate<void()>::Method((intptr_t)1941, __t10, [__t10]() -> void { __t10->InitPickup(); }); }())); return __t9; }());
    statePickup->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(500, ([&]() { auto __t11 = this; return ::System::Delegate<void(double)>::Method((intptr_t)1942, __t11, [__t11](double __a0) -> void { __t11->TickPickup(__a0); }); }()), ([&]() { auto __t12 = this; return ::System::Delegate<void()>::Method((intptr_t)1943, __t12, [__t12]() -> void { __t12->PickupEnd(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateCarry = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t14 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t13 = this; return ::System::Delegate<void()>::Method((intptr_t)1944, __t13, [__t13]() -> void { __t13->UpdateCarry(); }); }())); (__t14->Init = ([&]() { auto __t15 = this; return ::System::Delegate<void()>::Method((intptr_t)1945, __t15, [__t15]() -> void { __t15->InitCarrying(); }); }())); return __t14; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* statePostThrow = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    statePostThrow->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(550, static_cast<::System::Delegate<void(double)>*>(nullptr), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(232), false);
            return;
        }), true)));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerUpdate>())->__ctor(([&]() { auto __t16 = this; return ::System::Delegate<void()>::Method((intptr_t)1946, __t16, [__t16]() -> void { __t16->Update(); }); }()))));
    this->_aiComponent->States->Add(__S(708), stateWaiting);
    this->_aiComponent->States->Add(__S(232), stateWalk);
    this->_aiComponent->States->Add(__S(2498), statePickup);
    this->_aiComponent->States->Add(__S(2499), stateCarry);
    this->_aiComponent->States->Add(__S(2500), statePostThrow);
    (this->_damageState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState* { auto __t17 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, this->_aiComponent, this->_sprite, this->_lives, 0, true, true, 396); (__t17->BossHitSound = true); (__t17->ExplosionOffsetY = 6); (__t17->OnLiveZeroed = ([&]() { auto __t18 = this; return ::System::Delegate<void()>::Method((intptr_t)1947, __t18, [__t18]() -> void { __t18->OnLiveZeroed(); }); }())); return __t17; }()));
    this->_damageState->AddBossDamageState(([&]() { auto __t19 = this; return ::System::Delegate<void()>::Method((intptr_t)1948, __t19, [__t19]() -> void { __t19->RemoveObject(); }); }()));
    this->_aiComponent->ChangeState(__S(708), false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageCollider = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -7.0f, -12.0f, 0.0f, 14.0f, 12.0f, 14.0f, true);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -7.0f, -12.0f, 0.0f, 14.0f, 12.0f, 14.0f, true);
    ([&]() { auto __t20 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t21 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageCollider, ::ProjectZ::InGame::Things::HitType::Enemy, 4))); this->AddComponent(__t20, __t21); }());
    ([&]() { auto __t22 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t23 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* { auto __t25 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableBox, ([&]() { auto __t24 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)1949, __t24, [__t24](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t24->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())); (__t25->ArrowMultiplier = true); (__t25->BombMultiplier = true); (__t25->MagicRodMultiplier = true); return __t25; }()))); this->AddComponent(__t22, __t23); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    ([&]() { auto __t26 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t27 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_pushComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(this->_body->BodyBox, ([&]() { auto __t28 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)1950, __t28, [__t28](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t28->OnPush(__a0, __a1); }); }())))); this->AddComponent(__t26, __t27); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, this->_sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    ([&]() { auto __t29 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index; auto __t30 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent* { auto __t31 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent>())->__ctor(this->_body, this->_sprite); (__t31->ShadowWidth = 18); (__t31->ShadowHeight = 6); return __t31; }())); this->AddComponent(__t29, __t30); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t32 = this; return ::System::Delegate<void()>::Method((intptr_t)1946, __t32, [__t32]() -> void { __t32->Update(); }); }()))));
    (this->_moveDirection = ::Microsoft::Xna::Framework::Vector2(-1.2f, 0.0f));
    this->_animator->Play_s(__S(890));
    (this->_ball = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::MidBoss::MBossSmasherBall>())->__ctor(map, ::Microsoft::Xna::Framework::Vector2((this->EntityPosition->get_X() + 56.0f), (this->EntityPosition->get_Y() + 16.0f)), this));
    map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_ball));
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow>())->__ctor_Map_GameObject_i_s(map, static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(839));
    this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossSmasher::Update() -> void {
    if (this->_isDying)
    {
        return;
    }
    if (((!this->_initialized) && this->get__playerInField()))
    {
        if ((::ProjectZ::Game1::AudioManager->GetCurrentMusic() != 79))
        {
            ::ProjectZ::Game1::AudioManager->SetMusicFadeTransition(79, 2, 350.0f);
        }
        this->_aiComponent->ChangeState(__S(232), false);
        (this->_hitComponent->IsActive = true);
        (this->_initialized = true);
    }
    else
    {
        if ((this->_initialized && (!this->get__playerInField())))
        {
            ::ProjectZ::Game1::AudioManager->SetMusicFadeTransition(-1, 2, 350.0f);
            this->_animator->Play_s(__S(890));
            (this->_animator->SpeedMultiplier = 1.0f);
            this->_aiComponent->ChangeState(__S(708), false);
            (this->_damageState->CurrentLives = this->_lives);
            (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
            (this->_hitComponent->IsActive = false);
            (this->_initialized = false);
            if ((!::ProjectZ::InGame::Map::Camera::get_ClassicMode()))
            {
                ::ProjectZ::InGame::GameObjects::Effects::ObjAnimator* anim = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_s_s_b(this->Map, static_cast<int32_t>(this->EntityPosition->get_X()), (static_cast<int32_t>(this->EntityPosition->get_Y()) - 8), ::ProjectZ::InGame::Things::Values::LayerTop, __S(195), __S(196), true);
                this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(anim));
                (anim->Animator->SpeedMultiplier = 1.75f);
                ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1080), true, 1.0f, 0.0f, false, 0.0f);
                (this->_resetTimer = 200.0f);
                (this->_sprite->IsVisible = false);
            }
            else
            {
                this->EntityPosition->Set_CPosition(this->ResetPosition);
            }
        }
    }
    if ((this->_resetTimer > 0.0f))
    {
        (this->_resetTimer -= ::ProjectZ::Game1::DeltaTime);
        if ((this->_resetTimer <= 0.0f))
        {
            (this->_resetTimer = 0.0f);
            (this->_sprite->IsVisible = true);
            this->EntityPosition->Set_CPosition(this->ResetPosition);
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossSmasher::InitWaiting() -> void {
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossSmasher::InitPickup() -> void {
    if ((!this->_ball->InitPickup()))
    {
        this->_aiComponent->ChangeState(__S(232), false);
        return;
    }
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(2501), true, 1.0f, 0.0f, false, 0.0f);
    (this->_pickupStart = ::Microsoft::Xna::Framework::Vector2((this->_ball->EntityPosition->get_Position()).X, (this->EntityPosition->get_Y() - (this->_ball->EntityPosition->get_Position()).Y)));
    (this->_direction = (((this->_ball->EntityPosition->get_Position()).X < this->EntityPosition->get_X()) ? 0 : 1));
    this->_animator->Play_s(::System::String::Concat(__S(2502), ::System::ToStr(this->_direction)));
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossSmasher::TickPickup(double countdownState) -> void {
    ::Microsoft::Xna::Framework::Vector2 ballTargetPosition = ::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), 15.0f);
    float percentage = static_cast<float>(((500.0 - countdownState) / 500.0));
    float percentageX = this->_pickupCurveX->EvaluateX(percentage);
    float percentageY = this->_pickupCurveY->EvaluateX(percentage);
    ::Microsoft::Xna::Framework::Vector2 newBallPosition = ::Microsoft::Xna::Framework::Vector2(::Microsoft::Xna::Framework::MathHelper::Lerp((this->_pickupStart).X, (ballTargetPosition).X, percentageX), ::Microsoft::Xna::Framework::MathHelper::Lerp((this->_pickupStart).Y, (ballTargetPosition).Y, percentageY));
    this->_ball->EntityPosition->Set_Vector3(::Microsoft::Xna::Framework::Vector3((newBallPosition).X, (this->EntityPosition->get_Y() + 1.0f), (newBallPosition).Y));
    ::ProjectZ::InGame::GameObjects::ObjLink_State _linkState = this->get__objLink()->CurrentState;
    ::ProjectZ::InGame::GameObjects::Base::GameObject* _carriedObject = this->get__objLink()->get_CarriedObject();
    if ((((_linkState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Pulling) || (_linkState == ::ProjectZ::InGame::GameObjects::ObjLink_State::PreCarrying)) || (_linkState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Carrying)))
    {
        if (((static_cast<::System::Object*>(_carriedObject) == static_cast<::System::Object*>(nullptr)) || (_carriedObject->GetType() != ::System::TypeOf<::ProjectZ::InGame::GameObjects::MidBoss::MBossSmasherBall>())))
        {
            return;
        }
        this->_ball->DisableDamageField();
        this->_aiComponent->ChangeState(__S(232), false);
        this->_ball->EndPickup();
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossSmasher::PickupEnd() -> void {
    this->_ball->EntityPosition->Set_Vector3(::Microsoft::Xna::Framework::Vector3(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() + 1.0f), 15.0f));
    this->_aiComponent->ChangeState(__S(2499), false);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossSmasher::InitWalk() -> void {
    (this->_jumpCount = 0);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossSmasher::UpdateWalk() -> void {
    if (((this->_body->Velocity).Z < 0.0f))
    {
        this->_animator->Play_s(::System::String::Concat(__S(1041), ::System::ToStr(this->_direction)));
    }
    if (this->_body->IsGrounded)
    {
        if (this->_ball->IsAvailable())
        {
            this->JumpTowardsBall();
        }
        else
        {
            this->JumpRandom();
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossSmasher::JumpRandom() -> void {
    if (::System::String::op_Equality(this->_saveKey, __S(2503)))
    {
        (this->_body->CollisionTypes = ::ProjectZ::InGame::Things::Values_CollisionTypes::Normal);
    }
    if ((this->_jumpCount <= 0))
    {
        (this->_jumpCount = ::ProjectZ::Game1::RandomNumber->Next(2, 5));
        int32_t dirX = ((::ProjectZ::Game1::RandomNumber->Next(0, 2) * 2) - 1);
        int32_t dirY = ((::ProjectZ::Game1::RandomNumber->Next(0, 2) * 2) - 1);
        (this->_jumpDirection = ::Microsoft::Xna::Framework::Vector2((static_cast<float>(dirX) * 0.75f), (static_cast<float>(dirY) * 0.25f)));
    }
    this->Jump(this->_jumpDirection, __S(2502));
    (this->_jumpCount--);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossSmasher::JumpTowardsBall() -> void {
    if (::System::String::op_Equality(this->_saveKey, __S(2503)))
    {
        (this->_body->CollisionTypes = ::ProjectZ::InGame::Things::Values_CollisionTypes::NPCWall);
    }
    ::Microsoft::Xna::Framework::Vector2 targetPosition = ::Microsoft::Xna::Framework::Vector2(this->_ball->EntityPosition->get_X(), (this->_ball->EntityPosition->get_Y() - 2.0f));
    ::Microsoft::Xna::Framework::Vector2 ballDirection = (targetPosition - this->EntityPosition->get_Position());
    if (((::System::Math::Abs((ballDirection).X) < 12.0f) && (::System::Math::Abs((ballDirection).Y) < 12.0f)))
    {
        this->_aiComponent->ChangeState(__S(2498), false);
        (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
        return;
    }
    (ballDirection).Normalize();
    this->Jump((ballDirection * 1.0f), __S(1041));
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossSmasher::Jump(::Microsoft::Xna::Framework::Vector2 velocity, ::System::String* animationName) -> void {
    (this->_direction = (((velocity).X < 0.0f) ? 0 : 1));
    this->_animator->Play_s(::System::String::Concat(animationName, ::System::ToStr(this->_direction)));
    (this->_body->VelocityTarget = velocity);
    (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3(0.0f, 0.0f, 0.8f));
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossSmasher::OnPositionChange(::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition* newPosition) -> void {
    if (!::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(2499)))
    {
        return;
    }
    this->_ball->EntityPosition->Set_Vector3(::Microsoft::Xna::Framework::Vector3(newPosition->get_X(), newPosition->get_Y(), (newPosition->Z + 15.0f)));
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossSmasher::InitCarrying() -> void {
    (this->_jumpCount = 0);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossSmasher::AlcoveExitDirection() -> ::Microsoft::Xna::Framework::Vector2 {
    ::Microsoft::Xna::Framework::Vector2 exit_ = ::Microsoft::Xna::Framework::Vector2::get_Zero();
    if ((this->EntityPosition->get_Y() > static_cast<float>(((this->_fieldRectangle).get_Bottom() - 16))))
    {
        ((exit_).Y = -1.0f);
    }
    else
    {
        if ((this->EntityPosition->get_Y() < static_cast<float>(((this->_fieldRectangle).get_Top() + 16))))
        {
            ((exit_).Y = 1.0f);
        }
    }
    if ((this->EntityPosition->get_X() < static_cast<float>(((this->_fieldRectangle).get_Left() + 16))))
    {
        ((exit_).X = 1.0f);
    }
    else
    {
        if ((this->EntityPosition->get_X() > static_cast<float>(((this->_fieldRectangle).get_Right() - 16))))
        {
            ((exit_).X = -1.0f);
        }
    }
    return exit_;
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossSmasher::UpdateCarry() -> void {
    if ((((this->_jumpCount > 2) && ((this->_body->Velocity).Z < 0.0f)) && (!this->get__inAlcove())))
    {
        this->ThrowBall();
        return;
    }
    if ((!this->_body->IsGrounded))
    {
        return;
    }
    (this->_jumpCount++);
    if (this->get__inAlcove())
    {
        ::Microsoft::Xna::Framework::Vector2 exitDirection = this->AlcoveExitDirection();
        if ((exitDirection != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
        {
            (exitDirection).Normalize();
            (this->_direction = (((this->get__objLink()->get_Position()).X < this->EntityPosition->get_X()) ? 0 : 1));
            this->_animator->Play_s(::System::String::Concat(__S(2502), ::System::ToStr(this->_direction)));
            (this->_body->VelocityTarget = (exitDirection * 0.5f));
            (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3(0.0f, 0.0f, 0.8f));
            return;
        }
    }
    ::Microsoft::Xna::Framework::Vector2 ballDirection = (this->get__objLink()->get_Position() - this->EntityPosition->get_Position());
    if (((ballDirection).Length() > 5.0f))
    {
        (ballDirection).Normalize();
        (this->_direction = (((ballDirection).X < 0.0f) ? 0 : 1));
        this->_animator->Play_s(::System::String::Concat(__S(2502), ::System::ToStr(this->_direction)));
        (this->_body->VelocityTarget = (ballDirection * 0.25f));
        (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3(0.0f, 0.0f, 0.8f));
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossSmasher::ThrowBall() -> void {
    this->_aiComponent->ChangeState(__S(2500), false);
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1040), true, 1.0f, 0.0f, false, 0.0f);
    this->_animator->Play_s(::System::String::Concat(__S(1041), ::System::ToStr(this->_direction)));
    (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3(0.0f, 0.0f, 1.75f));
    float throwZVelocity = 1.5f;
    float gravity = 0.125f;
    float launchHeight = this->_ball->EntityPosition->Z;
    float airtime = ((throwZVelocity + ::System::MathF::Sqrt(((throwZVelocity * throwZVelocity) + ((2.0f * gravity) * launchHeight)))) / gravity);
    ::Microsoft::Xna::Framework::Vector2 playerDirection = (::Microsoft::Xna::Framework::Vector2((this->get__objLink()->get_Position()).X, ((this->get__objLink()->get_Position()).Y - 2.0f)) - this->EntityPosition->get_Position());
    float playerDistance = (playerDirection).Length();
    if ((playerDistance > 0.0f))
    {
        (playerDirection).Normalize();
    }
    float horizontalSpeed = ((airtime > 0.0f) ? (playerDistance / airtime) : 0.0f);
    (playerDirection *= ::System::Math::Clamp(horizontalSpeed, 0.0f, 4.0f));
    ::Microsoft::Xna::Framework::Vector3 throwDirection = ::Microsoft::Xna::Framework::Vector3(playerDirection, throwZVelocity);
    this->_ball->Throw(throwDirection);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossSmasher::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    if ((type == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact))
    {
        (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3((direction).X, (direction).Y, (this->_body->Velocity).Z));
    }
    return true;
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossSmasher::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if ((hitType == ::ProjectZ::InGame::Things::HitType::Boomerang))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::Blocking;
    }
    if (this->_damageState->IsInDamageState())
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    if (((hitType & ::ProjectZ::InGame::Things::HitType::ThrownObject) != static_cast<::ProjectZ::InGame::Things::HitType>(0)))
    {
        this->_damageState->OnHit(gameObject, direction, hitType, damage, pieceOfPower);
        (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    }
    if ((this->_damageState->CurrentLives <= 0))
    {
        (this->_isDying = true);
        (this->_damageField->IsActive = false);
        (this->_hitComponent->IsActive = false);
        (this->_pushComponent->IsActive = false);
    }
    return static_cast<::ProjectZ::InGame::Things::Values_HitCollision>(280);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossSmasher::OnCollision(::ProjectZ::InGame::Things::Values_BodyCollision direction) -> void {
    if (((::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(940)) && ((direction & ::ProjectZ::InGame::Things::Values_BodyCollision::Horizontal) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0))) && (::System::Math::Sign((this->_body->Velocity).X) == ::System::Math::Sign((this->_moveDirection).X))))
    {
        this->_aiComponent->ChangeState(__S(2490), false);
        ((this->_moveDirection).X = (-(this->_moveDirection).X));
        ((this->_body->Velocity).X = ((-(this->_body->Velocity).X) * 0.125f));
        this->_animator->Play_s(::System::String::Concat(__S(1041), ::System::ToStr((((this->_moveDirection).X < 0.0f) ? 0 : 1))));
    }
    if (((direction & ::ProjectZ::InGame::Things::Values_BodyCollision::Floor) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)))
    {
        if (::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(940)))
        {
            this->_aiComponent->ChangeState(__S(96), false);
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossSmasher::OnLiveZeroed() -> void {
    if ((static_cast<::System::Object*>(this->_ball) != static_cast<::System::Object*>(nullptr)))
    {
        this->_ball->Destroy();
        (this->_ball = static_cast<::ProjectZ::InGame::GameObjects::MidBoss::MBossSmasherBall*>(nullptr));
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossSmasher::RemoveObject() -> void {
    if ((!::System::String::IsNullOrEmpty(this->_saveKey)))
    {
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_saveKey, __S(73));
    }
    ::ProjectZ::Game1::AudioManager->SetMusicFadeTransition(-1, 2, 350.0f);
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(197), true, 1.0f, 0.0f, false, 0.0f);
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonFairy>())->__ctor_Map_i_i_i_s(this->Map, static_cast<int32_t>(this->EntityPosition->get_X()), static_cast<int32_t>(this->EntityPosition->get_Y()), 8, static_cast<::System::String*>(nullptr))));
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossSmasher::get__inAlcove() -> bool {
    return ((((this->EntityPosition->get_Y() > static_cast<float>(((this->_fieldRectangle).get_Bottom() - 16))) || (this->EntityPosition->get_Y() < static_cast<float>(((this->_fieldRectangle).get_Top() + 16)))) || (this->EntityPosition->get_X() < static_cast<float>(((this->_fieldRectangle).get_Left() + 16)))) || (this->EntityPosition->get_X() > static_cast<float>(((this->_fieldRectangle).get_Right() - 16))));
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossSmasher::get__playerInField() -> bool {
    return (this->_fieldRectangle).Contains(::ProjectZ::InGame::Map::MapManager::ObjLink->get_CenterPosition());
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossSmasher::get_IsDying() -> bool {
    return this->_isDying;
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossSmasher::get__objLink() -> ::ProjectZ::InGame::GameObjects::ObjLink* {
    return ::ProjectZ::InGame::Map::MapManager::ObjLink;
}

// ---- ObjMonkey.cs
auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMonkey::__ctor_0() -> ::ProjectZ::InGame::GameObjects::NPCs::ObjMonkey* {
    this->_currentLives = 5;
    this->_directionChangeCounter = 0;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(2273));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMonkey::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::NPCs::ObjMonkey* {
    this->_currentLives = 5;
    this->_directionChangeCounter = 0;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->ResetPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -16, 16, 16));
    (this->CanReset = true);
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)2171, __t1, [__t1]() -> void { __t1->Reset(); }); }()));
    ::System::String* value = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(__S(1440));
    if (::System::String::op_Equality(value, __S(464)))
    {
        (this->IsDead = true);
        return this;
    }
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -6, -10, 12, 10, 8); (__t2->MoveCollision = ([&]() { auto __t3 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)2172, __t3, [__t3](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t3->OnCollision(__a0); }); }())); (__t2->CollisionTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(129)); (__t2->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_i_i(posX, posY))); (__t2->FieldLocked = false); (__t2->MaxJumpHeight = 4.0f); (__t2->DragAir = 0.99f); (__t2->Drag = 0.85f); (__t2->Gravity = -0.15f); return __t2; }()));
    (this->_objectField = map->GetField_i_i(posX, posY));
    float randomDir = (((static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(0, 50)) / 50.0f) * 3.1415927f) * 2.0f);
    (this->_endPosition = (::Microsoft::Xna::Framework::Vector2((this->EntityPosition->get_X() + 8.0f), (this->EntityPosition->get_Y() - 24.0f)) + (::Microsoft::Xna::Framework::Vector2(::System::MathF::Sin(randomDir), ::System::MathF::Cos(randomDir)) * 150.0f)));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(2726), false));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2(-8.0f, -16.0f));
    (this->_hitCooldown = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerSwitch>())->__ctor(250));
    (this->_waitTimer = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerSwitch>())->__ctor(150));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateWaiting = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)2173, __t4, [__t4]() -> void { __t4->UpdateWaiting(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateSitInit = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateSitInit->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)2174, __t5, [__t5]() -> void { __t5->ToJump(); }); }()), 125, 1000)));
    stateSitInit->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>(this->_hitCooldown));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateSit = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)2175, __t6, [__t6]() -> void { __t6->UpdateSit(); }); }()));
    stateSit->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>(this->_hitCooldown));
    stateSit->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(([&]() { auto __t7 = this; return ::System::Delegate<void()>::Method((intptr_t)2174, __t7, [__t7]() -> void { __t7->ToJump(); }); }()), 750, 1500)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateJump = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t8 = this; return ::System::Delegate<void()>::Method((intptr_t)2176, __t8, [__t8]() -> void { __t8->UpdateJump(); }); }()));
    stateJump->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>(this->_hitCooldown));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateFlee = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t10 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t9 = this; return ::System::Delegate<void()>::Method((intptr_t)2177, __t9, [__t9]() -> void { __t9->UpdateFlee(); }); }())); (__t10->Init = ([&]() { auto __t11 = this; return ::System::Delegate<void()>::Method((intptr_t)2178, __t11, [__t11]() -> void { __t11->ToFlee(); }); }())); return __t10; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateFleeSit = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t12 = this; return ::System::Delegate<void()>::Method((intptr_t)2179, __t12, [__t12]() -> void { __t12->UpdateFleeSit(); }); }()));
    stateFleeSit->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(1093), false);
            return;
        }), 250, 300)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateReset = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t13 = this; return ::System::Delegate<void()>::Method((intptr_t)2180, __t13, [__t13]() -> void { __t13->UpdateReset(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateBanana = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t14 = this; return ::System::Delegate<void()>::Method((intptr_t)2181, __t14, [__t14]() -> void { __t14->UpdateBusiness(); }); }()));
    stateBanana->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(1500, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t15 = this; return ::System::Delegate<void()>::Method((intptr_t)2182, __t15, [__t15]() -> void { __t15->ToBusiness(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateBusiness = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t16 = this; return ::System::Delegate<void()>::Method((intptr_t)2181, __t16, [__t16]() -> void { __t16->UpdateBusiness(); }); }()));
    stateBusiness->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(250, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t17 = this; return ::System::Delegate<void()>::Method((intptr_t)2183, __t17, [__t17]() -> void { __t17->ChangeDirection(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateLeave = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t18 = this; return ::System::Delegate<void()>::Method((intptr_t)2184, __t18, [__t18]() -> void { __t18->UpdateLeave(); }); }()));
    stateLeave->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>(this->_waitTimer));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateFade = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateFade->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(150, ([&]() { auto __t19 = this; return ::System::Delegate<void(double)>::Method((intptr_t)2185, __t19, [__t19](double __a0) -> void { __t19->TickFade(__a0); }); }()), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->TickFade(0.0);
            return;
        }), true)));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->States->Add(__S(708), stateWaiting);
    this->_aiComponent->States->Add(__S(2615), stateSitInit);
    this->_aiComponent->States->Add(__S(273), stateSit);
    this->_aiComponent->States->Add(__S(1087), stateJump);
    this->_aiComponent->States->Add(__S(1093), stateFlee);
    this->_aiComponent->States->Add(__S(2727), stateFleeSit);
    this->_aiComponent->States->Add(__S(1477), stateReset);
    this->_aiComponent->States->Add(__S(1787), stateBanana);
    this->_aiComponent->States->Add(__S(2728), stateBusiness);
    this->_aiComponent->States->Add(__S(733), stateLeave);
    this->_aiComponent->States->Add(__S(1174), stateFade);
    (this->_direction = ::ProjectZ::Game1::RandomNumber->Next(0, 2));
    this->_animator->Play_s(::System::String::Concat(__S(1041), ::System::ToStr(this->_direction)));
    this->_aiComponent->ChangeState(__S(708), false);
    (this->_drawComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, this->_sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::InteractComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::InteractComponent>())->__ctor(this->_body->BodyBox, ([&]() { auto __t20 = this; return ::System::Delegate<bool()>::Method((intptr_t)2186, __t20, [__t20]() -> bool { return __t20->OnInteract(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(this->_body->BodyBox, ([&]() { auto __t21 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)2187, __t21, [__t21](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t21->OnHit(__a0, __a1, __a2, __a3, __a4); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyCollisionComponent>())->__ctor(this->_body, static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(278529))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent>())->__ctor_DrawTemplate_i_CPosition(([&]() { auto __t22 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)2188, __t22, [__t22](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t22->Draw(__a0); }); }()), ::ProjectZ::InGame::Things::Values::LayerPlayer, this->EntityPosition)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent>())->__ctor(this->_body, this->_sprite)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent>())->__ctor_KeyChangeTemplate(([&]() { auto __t23 = this; return ::System::Delegate<void()>::Method((intptr_t)2189, __t23, [__t23]() -> void { __t23->KeyChanged(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t24 = this; return ::System::Delegate<void()>::Method((intptr_t)2190, __t24, [__t24]() -> void { __t24->Update(); }); }()))));
    if (::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s_s(__S(1381), __S(7)), __S(73)))
    {
        (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
        (this->_bowWow = ::System::cast<::ProjectZ::InGame::GameObjects::NPCs::ObjBowWow>(this->Map->Objects->GetObjectOfType((static_cast<int32_t>(this->EntityPosition->get_X()) - 120), (static_cast<int32_t>(this->EntityPosition->get_Y()) - 120), 240, 240, ::System::TypeOf<::ProjectZ::InGame::GameObjects::NPCs::ObjBowWow>())));
        (this->_hitCooldown->State = true);
    }
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow>())->__ctor_Map_GameObject_i_s(map, static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(924));
    this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMonkey::Reset() -> void {
    (this->_fightMode = false);
    this->_animator->Play_s(::System::String::Concat(__S(1041), ::System::ToStr(this->_direction)));
    this->_aiComponent->ChangeState(__S(708), false);
    (this->_currentLives = 5);
    (this->_damageCounter = 0.0f);
    (this->_directionChangeCounter = 0);
    (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3::get_Zero());
    (this->_body->CollisionTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(129));
    this->EntityPosition->Set_CPosition(this->ResetPosition);
    (this->_fadeDirection = 0);
    (this->_fadeCounter = 150.0f);
    (this->_sprite->Color = ::Microsoft::Xna::Framework::Color::get_White());
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMonkey::Update() -> void {
    if (this->_body->IsGrounded)
    {
        (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3::get_Zero());
    }
    this->UpdateFade();
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMonkey::UpdateFade() -> void {
    if ((this->_fadeDirection == 0))
    {
        return;
    }
    (this->_fadeCounter = ::Microsoft::Xna::Framework::MathHelper::Clamp((this->_fadeCounter + (static_cast<float>(this->_fadeDirection) * ::ProjectZ::Game1::DeltaTime)), 0.0f, 150.0f));
    (this->_sprite->Color = (::Microsoft::Xna::Framework::Color::get_White() * (this->_fadeCounter / 150.0f)));
    if (((this->_fadeCounter <= 0.0f) || (this->_fadeCounter >= 150.0f)))
    {
        (this->_fadeDirection = 0);
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMonkey::StartFadeOut() -> void {
    (this->_fadeCounter = 150.0f);
    (this->_fadeDirection = -1);
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMonkey::StartFadeIn() -> void {
    (this->_sprite->Color = ::Microsoft::Xna::Framework::Color::get_Transparent());
    (this->_fadeCounter = 0.0f);
    (this->_fadeDirection = 1);
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMonkey::KeyChanged() -> void {
    ::System::String* value = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(__S(1440));
    if (((!this->_initBusiness) && ::System::String::op_Equality(value, __S(73))))
    {
        (this->_initBusiness = true);
        this->ToBanana();
    }
    else
    {
        if (((!::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(733)) && !::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(1174))) && ::System::String::op_Equality(value, __S(464))))
        {
            this->ToLeave();
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMonkey::OnInteract() -> bool {
    ::ProjectZ::Game1::GameManager->StartDialogPath(__S(354));
    return true;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMonkey::StartBowWowFight() -> void {
    if (this->_fightMode)
    {
        return;
    }
    (this->_fightMode = true);
    this->_aiComponent->ChangeState(__S(273), false);
    ::ProjectZ::Game1::GameManager->StartDialogPath(__S(354));
    ::ProjectZ::InGame::SaveLoad::AchievementManager::Earn(30, true);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->_bowWow = ::System::cast<::ProjectZ::InGame::GameObjects::NPCs::ObjBowWow>(this->Map->Objects->GetObjectOfType((static_cast<int32_t>(this->EntityPosition->get_X()) - 80), (static_cast<int32_t>(this->EntityPosition->get_Y()) - 40), 160, 160, ::System::TypeOf<::ProjectZ::InGame::GameObjects::NPCs::ObjBowWow>())));
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMonkey::UpdateWaiting() -> void {
    ::Microsoft::Xna::Framework::Vector2 distance = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - this->EntityPosition->get_Position());
    if (((distance).Length() < 24.0f))
    {
        ::System::String* bowWowState = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(__S(208));
        if ((::System::String::op_Equality(bowWowState, __S(88)) || ::System::String::op_Equality(bowWowState, __S(464))))
        {
            this->StartBowWowFight();
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMonkey::ToSit() -> void {
    this->_aiComponent->ChangeState(__S(273), false);
    (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3::get_Zero());
    this->_animator->Play_s(::System::String::Concat(__S(1041), ::System::ToStr(this->_direction)));
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMonkey::UpdateSit() -> void {
    this->DamageTick();
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMonkey::ToJump() -> void {
    this->_aiComponent->ChangeState(__S(1087), false);
    ::Microsoft::Xna::Framework::Vector2 direction = ::Microsoft::Xna::Framework::Vector2{};
    if ((static_cast<::System::Object*>(this->_bowWow) != static_cast<::System::Object*>(nullptr)))
    {
        if ((!(this->_body->FieldRectangle).Contains_Vector2(this->_bowWow->EntityPosition->get_Position())))
        {
            this->_aiComponent->ChangeState(__S(273), false);
            return;
        }
        (direction = (this->_bowWow->EntityPosition->get_Position() - this->EntityPosition->get_Position()));
        if ((direction != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
        {
            (direction).Normalize();
        }
    }
    else
    {
        float rotation = (static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(0, 628)) / 100.0f);
        (direction = ((::Microsoft::Xna::Framework::Vector2(static_cast<float>(::System::Math::Sin(static_cast<double>(rotation))), static_cast<float>(::System::Math::Cos(static_cast<double>(rotation)))) * static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(25, 40))) / 50.0f));
    }
    (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3(((direction).X * 1.5f), ((direction).Y * 1.5f), 1.75f));
    (this->_direction = (((direction).X < 0.0f) ? 0 : 1));
    this->_animator->Play_s(::System::String::Concat(__S(2492), ::System::ToStr(this->_direction)));
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMonkey::UpdateJump() -> void {
    this->DamageTick();
    if (this->_body->IsGrounded)
    {
        this->ToSit();
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMonkey::ToFlee() -> void {
    if ((this->EntityPosition->get_Y() < (this->ResetPosition->get_Y() - 90.0f)))
    {
        this->_aiComponent->ChangeState(__S(1477), false);
        this->_animator->Play_s(::System::String::Concat(__S(1041), ::System::ToStr(this->_direction)));
        (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::None);
        this->StartFadeOut();
        return;
    }
    (this->_direction = ((this->EntityPosition->get_X() < this->ResetPosition->get_X()) ? 1 : 0));
    (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3(((this->_direction == 0) ? -1.2f : 1.2f), -1.2f, 2.0f));
    this->_animator->Play_s(::System::String::Concat(__S(2492), ::System::ToStr(this->_direction)));
    (this->_body->CollisionTypes = ::ProjectZ::InGame::Things::Values_CollisionTypes::None);
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMonkey::UpdateFlee() -> void {
    this->DamageTick();
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMonkey::UpdateFleeSit() -> void {
    this->_animator->Play_s(::System::String::Concat(__S(2729), ::System::ToStr(this->_direction)));
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMonkey::UpdateReset() -> void {
    ::Microsoft::Xna::Framework::Vector2 distance = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - this->ResetPosition->get_Position());
    if ((((distance).Length() > 128.0f) || ::ProjectZ::InGame::Map::MapManager::ObjLink->FieldTransition(this->_objectField)))
    {
        (this->_currentLives = 5);
        this->EntityPosition->Set_CPosition(this->ResetPosition);
        this->_aiComponent->ChangeState(__S(708), false);
        (this->_damageCounter = 0.0f);
        (this->_body->CollisionTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(129));
        this->Reset();
        this->StartFadeIn();
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMonkey::ToBanana() -> void {
    this->_animator->Play_s(__S(2730));
    this->_aiComponent->ChangeState(__S(1787), false);
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(480), true, 1.0f, 0.0f, false, 0.0f);
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMonkey::ToBusiness() -> void {
    ::ProjectZ::Game1::GameManager->StartDialogPath(__S(1442));
    this->_aiComponent->ChangeState(__S(2728), false);
    this->_animator->Play_s(__S(240));
    (this->_direction = 1);
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMonkey::UpdateBusiness() -> void {
    ::ProjectZ::InGame::Map::MapManager::ObjLink->FreezePlayer();
    (::ProjectZ::Game1::GameManager->InGameOverlay->DisableInventoryToggle = true);
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMonkey::ChangeDirection() -> void {
    if ((this->_directionChangeCounter < 3))
    {
        (this->_directionChangeCounter++);
        (this->_direction = ((this->_direction + 1) % 2));
        this->_animator->Play_s(::System::String::Concat(__S(1041), ::System::ToStr(this->_direction)));
    }
    this->_aiComponent->ChangeState(__S(2728), false);
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMonkey::ToLeave() -> void {
    (this->_body->CollisionTypes = ::ProjectZ::InGame::Things::Values_CollisionTypes::None);
    this->_aiComponent->ChangeState(__S(733), false);
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMonkey::UpdateLeave() -> void {
    if (((!this->_body->IsGrounded) || (!this->_waitTimer->State)))
    {
        return;
    }
    ::Microsoft::Xna::Framework::Vector2 direction = (this->_endPosition - this->EntityPosition->get_Position());
    float distance = (direction).Length();
    (direction).Normalize();
    float strength = (static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(150, 200)) / 100.0f);
    (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3(((direction).X * strength), ((direction).Y * strength), 1.75f));
    (this->_direction = (((direction).X < 0.0f) ? 0 : 1));
    this->_animator->Play_s(::System::String::Concat(__S(2492), ::System::ToStr(this->_direction)));
    if ((distance < 48.0f))
    {
        this->_aiComponent->ChangeState(__S(1174), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMonkey::TickFade(double time_) -> void {
    (this->_sprite->Color = (::Microsoft::Xna::Framework::Color::get_White() * static_cast<float>((time_ / 150.0))));
    if ((time_ <= 0.0))
    {
        this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMonkey::DamageTick() -> void {
    if ((this->_damageCounter > 0.0f))
    {
        (this->_damageCounter -= ::ProjectZ::Game1::DeltaTime);
    }
    (this->_sprite->SpriteShader = ((::System::fmod_(this->_damageCounter, 133.0f) > 66.0f) ? ::ProjectZ::InGame::Graphics::Resources::DamageSpriteShader0 : static_cast<::ProjectZ::InGame::Graphics::SpriteShader*>(nullptr)));
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMonkey::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    this->_drawComponent->Draw->Invoke(spriteBatch);
    if (!::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(1787)))
    {
        return;
    }
    ::System::Nullable<::Microsoft::Xna::Framework::Rectangle> sourceRectangle = ::ProjectZ::Game1::GameManager->ItemManager->get_Item(__S(498))->SourceRectangle;
    spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::get_SprItem(), ::Microsoft::Xna::Framework::Vector2((this->EntityPosition->get_X() - 8.0f), (this->EntityPosition->get_Y() - 30.0f)), sourceRectangle, ::Microsoft::Xna::Framework::Color::get_White());
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMonkey::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if (((!this->_hitCooldown->State) || (hitType != ::ProjectZ::InGame::Things::HitType::BowWow)))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    if ((hitType == ::ProjectZ::InGame::Things::HitType::BowWow))
    {
        this->StartBowWowFight();
    }
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(682), true, 1.0f, 0.0f, false, 0.0f);
    (this->_damageCounter = 400.0f);
    (this->_currentLives--);
    if ((this->_currentLives <= 0))
    {
        this->_aiComponent->ChangeState(__S(1093), false);
    }
    this->_hitCooldown->Reset();
    ((this->_body->Velocity).X += ((direction).X * 4.0f));
    ((this->_body->Velocity).Y += ((direction).Y * 4.0f));
    return ::ProjectZ::InGame::Things::Values_HitCollision::Blocking;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMonkey::OnCollision(::ProjectZ::InGame::Things::Values_BodyCollision moveCollision) -> void {
    if ((::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(733)) && ::System::Obj_HasFlag(moveCollision, ::ProjectZ::InGame::Things::Values_BodyCollision::Floor)))
    {
        this->_waitTimer->Reset();
        if (((this->_body->Velocity).Y > 0.0f))
        {
            this->_animator->Play_s(::System::String::Concat(__S(1041), ::System::ToStr(this->_direction)));
        }
        else
        {
            this->_animator->Play_s(::System::String::Concat(__S(2729), ::System::ToStr(this->_direction)));
        }
        (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3::get_Zero());
    }
    if ((::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(1093)) && ::System::Obj_HasFlag(moveCollision, ::ProjectZ::InGame::Things::Values_BodyCollision::Floor)))
    {
        this->_aiComponent->ChangeState(__S(2727), false);
    }
    if (!::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(1087)))
    {
        return;
    }
    if (::System::Obj_HasFlag(moveCollision, ::ProjectZ::InGame::Things::Values_BodyCollision::Horizontal))
    {
        ((this->_body->Velocity).X *= -0.25f);
    }
    else
    {
        if (::System::Obj_HasFlag(moveCollision, ::ProjectZ::InGame::Things::Values_BodyCollision::Vertical))
        {
            ((this->_body->Velocity).Y *= -0.25f);
        }
    }
}

// ---- ObjDoor2d.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjDoor2d::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Things::ObjDoor2d* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1500));
    (this->EditorColor = (::Microsoft::Xna::Framework::Color::get_Orange() * 0.65f));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjDoor2d::__ctor_Map_i_i_i_i_s_s_s(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, int32_t width, int32_t height, ::System::String* entryId, ::System::String* nextMapId, ::System::String* exitId) -> ::ProjectZ::InGame::GameObjects::Things::ObjDoor2d* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(0, 0, width, height));
    (this->_transitionPosition = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((posX + 8)), static_cast<float>((posY + 16))));
    (this->_collisionRectangle = ::Microsoft::Xna::Framework::Rectangle((posX + 6), posY, 4, height));
    (this->_entryId = entryId);
    if ((!::System::String::op_Equality(this->_entryId, static_cast<::System::String*>(nullptr)) && ::System::String::op_Equality(::ProjectZ::InGame::Map::MapManager::ObjLink->NextMapPositionId, this->_entryId)))
    {
        this->PlacePlayer();
    }
    (this->_nextMap = nextMapId);
    (this->_exitId = exitId);
    if (((!::System::String::IsNullOrEmpty(this->_nextMap)) && (!::System::String::IsNullOrEmpty(this->_exitId))))
    {
        this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1510, __t1, [__t1]() -> void { __t1->Update(); }); }()))));
        this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::ObjectCollisionComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::ObjectCollisionComponent>())->__ctor_Rectangle_ObjectCollisionTemplate(this->_collisionRectangle, ([&]() { auto __t2 = this; return ::System::Delegate<void(::ProjectZ::InGame::GameObjects::Base::GameObject*)>::Method((intptr_t)1511, __t2, [__t2](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0) -> void { __t2->OnCollision(__a0); }); }()))));
    }
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjDoor2d::Update() -> void {
    if (this->_isTransitioning)
    {
        return;
    }
    (this->_wasColliding = this->_isColliding);
    (this->_isColliding = false);
    if ((((::ProjectZ::InGame::Map::MapManager::ObjLink->IsGrounded() && (!::ProjectZ::InGame::Map::MapManager::ObjLink->IsTransitioning)) && this->_wasColliding) && ((::ProjectZ::InGame::Controls::ControlHandler::GetMoveVector2()).Y < 0.0f)))
    {
        (this->_isTransitioning = true);
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1504), true, 1.0f, 0.0f, false, 0.0f);
        (::ProjectZ::InGame::Map::MapManager::ObjLink->MapTransitionStart = ::System::Nullable<::Microsoft::Xna::Framework::Vector2>((::Microsoft::Xna::Framework::Vector2)(::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position())));
        (::ProjectZ::InGame::Map::MapManager::ObjLink->MapTransitionEnd = ::System::Nullable<::Microsoft::Xna::Framework::Vector2>((::Microsoft::Xna::Framework::Vector2)(this->_transitionPosition)));
        (::ProjectZ::InGame::Map::MapManager::ObjLink->TransitionOutWalking = true);
        (::ProjectZ::InGame::Map::MapManager::ObjLink->Direction = 1);
        ::ProjectZ::InGame::GameSystems::MapTransitionSystem* transitionSystem = ::System::cast<::ProjectZ::InGame::GameSystems::MapTransitionSystem>(::ProjectZ::Game1::GameManager->GameSystems->get_Item(::System::TypeOf<::ProjectZ::InGame::GameSystems::MapTransitionSystem>()));
        transitionSystem->AppendMapChange_s_s_b_b_Color_b(this->_nextMap, this->_exitId, false, false, ::ProjectZ::InGame::Things::Values::MapTransitionColor, false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjDoor2d::OnCollision(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject) -> void {
    (this->_isColliding = true);
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjDoor2d::PlacePlayer() -> void {
    (this->_isColliding = true);
    (this->_wasColliding = true);
    (::ProjectZ::InGame::Map::MapManager::ObjLink->NextMapPositionStart = ::System::Nullable<::Microsoft::Xna::Framework::Vector2>((::Microsoft::Xna::Framework::Vector2)(this->_transitionPosition)));
    (::ProjectZ::InGame::Map::MapManager::ObjLink->NextMapPositionEnd = ::System::Nullable<::Microsoft::Xna::Framework::Vector2>((::Microsoft::Xna::Framework::Vector2)(this->_transitionPosition)));
    (::ProjectZ::InGame::Map::MapManager::ObjLink->TransitionInWalking = false);
    (::ProjectZ::InGame::Map::MapManager::ObjLink->DirectionEntry = 3);
}

// ---- ObjHoleTeleporter.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjHoleTeleporter::__ctor(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* roomName, ::System::String* entryId) -> ::ProjectZ::InGame::GameObjects::Things::ObjHoleTeleporter* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->SprEditorImage = ::ProjectZ::InGame::Graphics::Resources::SprWhite);
    (this->EditorIconSource = ::Microsoft::Xna::Framework::Rectangle(0, 0, 16, 16));
    (this->EditorColor = (::Microsoft::Xna::Framework::Color::get_HotPink() * 0.75f));
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(0, 0, 16, 16));
    (this->_roomName = roomName);
    (this->_entryId = entryId);
    ::Microsoft::Xna::Framework::Rectangle collisionRectangle = ::Microsoft::Xna::Framework::Rectangle(posX, posY, 16, 16);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::ObjectCollisionComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::ObjectCollisionComponent>())->__ctor_Rectangle_ObjectCollisionTemplate(collisionRectangle, ([&]() { auto __t1 = this; return ::System::Delegate<void(::ProjectZ::InGame::GameObjects::Base::GameObject*)>::Method((intptr_t)1535, __t1, [__t1](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0) -> void { __t1->OnCollision(__a0); }); }()))));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjHoleTeleporter::OnCollision(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject) -> void {
    (::ProjectZ::InGame::Map::MapManager::ObjLink->HoleResetRoom = this->_roomName);
    (::ProjectZ::InGame::Map::MapManager::ObjLink->HoleResetEntryId = this->_entryId);
    (::ProjectZ::InGame::Map::MapManager::ObjLink->MapTransitionStart = ::System::Nullable<::Microsoft::Xna::Framework::Vector2>{});
    (::ProjectZ::InGame::Map::MapManager::ObjLink->MapTransitionEnd = ::System::Nullable<::Microsoft::Xna::Framework::Vector2>{});
}

// ---- ObjItem.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjItem::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Things::ObjItem* {
    this->_sourceRectangleWing = ::Microsoft::Xna::Framework::Rectangle(2, 250, 8, 15);
    this->_shadowSourceRectangle = ::Microsoft::Xna::Framework::Rectangle(0, 0, 65, 66);
    this->_color = ::Microsoft::Xna::Framework::Color::get_White();
    this->_despawnTime = 350;
    this->_fadeStart = 250;
    this->_moveStopTime = 250;
    this->_fieldChangeReset = (::ProjectZ::InGame::Things::GameSettings::ClassicItemDrop ? ::System::Array<::System::String*>::Of({__S(117), __S(525)}) : ::System::Array<::System::String*>::Of({__S(117), __S(525), __S(77), __S(82), __S(391), __S(390), __S(474), __S(475), __S(476)}));
    this->_shadowListSmall = ::System::Array<::System::String*>::Of({__S(82), __S(475)});
    this->_shadowListMedium = ::System::Array<::System::String*>::Of({__S(77), __S(474), __S(391), __S(390), __S(549), __S(521), __S(393), __S(537)});
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1557));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjItem::__ctor_Map_i_i_s_s_s_s_b(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* strType, ::System::String* saveKey, ::System::String* itemName, ::System::String* locationBound, bool despawn) -> ::ProjectZ::InGame::GameObjects::Things::ObjItem* {
    this->_sourceRectangleWing = ::Microsoft::Xna::Framework::Rectangle(2, 250, 8, 15);
    this->_shadowSourceRectangle = ::Microsoft::Xna::Framework::Rectangle(0, 0, 65, 66);
    this->_color = ::Microsoft::Xna::Framework::Color::get_White();
    this->_despawnTime = 350;
    this->_fadeStart = 250;
    this->_moveStopTime = 250;
    this->_fieldChangeReset = (::ProjectZ::InGame::Things::GameSettings::ClassicItemDrop ? ::System::Array<::System::String*>::Of({__S(117), __S(525)}) : ::System::Array<::System::String*>::Of({__S(117), __S(525), __S(77), __S(82), __S(391), __S(390), __S(474), __S(475), __S(476)}));
    this->_shadowListSmall = ::System::Array<::System::String*>::Of({__S(82), __S(475)});
    this->_shadowListMedium = ::System::Array<::System::String*>::Of({__S(77), __S(474), __S(391), __S(390), __S(549), __S(521), __S(393), __S(537)});
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->_item = ::ProjectZ::Game1::GameManager->ItemManager->get_Item(itemName));
    (this->_itemName = itemName);
    (this->_locationBound = locationBound);
    (this->_despawn = despawn);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Item);
    this->set_IsVisible(true);
    (this->CanReset = ::System::Linq::Enumerable::Contains<::System::String*>(static_cast<::System::Collections::Generic::IEnumerable<::System::String*>*>(this->_fieldChangeReset), this->_itemName));
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1548, __t1, [__t1]() -> void { __t1->Reset_0(); }); }()));
    if ((!this->ItemAndSaveKeyValid(this->_item, saveKey)))
    {
        return this;
    }
    ::ProjectZ::InGame::Things::GameItem* baseItem = ((this->_item->SourceRectangle).HasValue ? this->_item : ::ProjectZ::Game1::GameManager->ItemManager->get_Item(this->_item->Name));
    if ((static_cast<::System::Object*>(baseItem->MapSprite) != static_cast<::System::Object*>(nullptr)))
    {
        (this->_sourceRectangle = baseItem->MapSprite->SourceRectangle);
    }
    else
    {
        (this->_sourceRectangle = (baseItem->SourceRectangle).get_Value());
    }
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>(((posY + 8) + 3)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-9, -16, 18, 18));
    if ((::System::String::op_Equality(this->_itemName, __S(119)) || ::System::String::op_Equality(this->_itemName, __S(438))))
    {
        this->EntityPosition->set_Y(static_cast<float>(this->EntityPosition->get_Y() + 5.0f));
    }
    if (this->_item->TradeItem)
    {
        this->EntityPosition->set_Y(static_cast<float>(this->EntityPosition->get_Y() + 3.0f));
    }
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -4, -8, 8, 8, 8); (__t2->RestAdditionalMovement = false); (__t2->Gravity = -0.1f); (__t2->Bounciness = 0.7f); (__t2->IgnoreHeight = true); (__t2->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_i_i(posX, posY))); (__t2->CollisionTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(1048641)); (__t2->HoleAbsorb = ([&]() { auto __t3 = this; return ::System::Delegate<void()>::Method((intptr_t)1549, __t3, [__t3]() -> void { __t3->OnHoleAbsorb(); }); }())); (__t2->MoveCollision = ([&]() { auto __t4 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)1550, __t4, [__t4](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t4->OnMoveCollision(__a0); }); }())); return __t2; }()));
    this->TrySetItemType(strType);
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateIdle = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)1551, __t5, [__t5]() -> void { __t5->UpdateIdle(); }); }()));
    if (((::System::String::IsNullOrEmpty(saveKey) && (!this->_isFlying)) && (!this->Collectable)))
    {
        stateIdle->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(15000, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)1552, __t6, [__t6]() -> void { __t6->ToFading(); }); }()), true)));
    }
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateDelay = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateHoleFall = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateHoleFall->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(125, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t7 = this; return ::System::Delegate<void()>::Method((intptr_t)1553, __t7, [__t7]() -> void { __t7->HoleDespawn(); }); }()), true)));
    stateDelay->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((this->_delayCountdown = ([&]() { auto __t8 = 0; auto __t9 = static_cast<::System::Delegate<void(double)>*>(nullptr); auto __t10 = ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->set_IsVisible(true);
            this->_aiComponent->ChangeState(__S(96), false);
            ((this->_body->Velocity).Z = (this->Map->Is2dMap ? -1.0f : 1.0f));
            this->EntityPosition->Set_Vector3(::Microsoft::Xna::Framework::Vector3(this->EntityPosition->get_X(), this->EntityPosition->get_Y(), 0.0f));
            return;
        }); auto __t11 = true; return (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(__t8, __t9, __t10, __t11); }()))));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->States->Add(__S(96), stateIdle);
    this->_aiComponent->States->Add(__S(415), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0());
    this->_aiComponent->States->Add(__S(1091), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t12 = this; return ::System::Delegate<void()>::Method((intptr_t)1554, __t12, [__t12]() -> void { __t12->UpdateFading(); }); }())));
    this->_aiComponent->States->Add(__S(1558), stateDelay);
    this->_aiComponent->States->Add(__S(1559), stateHoleFall);
    this->_aiComponent->ChangeState(__S(96), false);
    ::Microsoft::Xna::Framework::Rectangle collectRect = this->_item->CreateCollectRectangle(this->_sourceRectangle);
    (this->_collectionBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, static_cast<float>(((-(this->_sourceRectangle).Width) / 2)), static_cast<float>((collectRect).Y), static_cast<float>((this->_sourceRectangle).Width), static_cast<float>((collectRect).Height), 16.0f));
    (this->_collectionRect = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CRectangle>())->__ctor_CPosition_Rectangle_b(this->EntityPosition, collectRect, false));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::ObjectCollisionComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::ObjectCollisionComponent>())->__ctor_CRectangle_ObjectCollisionTemplate(this->_collectionRect, ([&]() { auto __t13 = this; return ::System::Delegate<void(::ProjectZ::InGame::GameObjects::Base::GameObject*)>::Method((intptr_t)1555, __t13, [__t13](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0) -> void { __t13->OnCollision(__a0); }); }()))));
    ([&]() { auto __t14 = ::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index; auto __t15 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_collisionComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BoxCollisionComponent>())->__ctor(this->_collectionBox, ::ProjectZ::InGame::Things::Values_CollisionTypes::Item))); this->AddComponent(__t14, __t15); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(this->_collectionBox, ([&]() { auto __t16 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)1556, __t16, [__t16](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t16->OnHit(__a0, __a1, __a2, __a3, __a4); }); }()))));
    if (this->_item->Instrument)
    {
        (this->_collisionComponent->CollisionType = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(4194560));
    }
    (this->_bodyDrawComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_DrawFunc_i(this->_body, ([&]() { auto __t17 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)1557, __t17, [__t17](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t17->Draw(__a0); }); }()), ::ProjectZ::InGame::Things::Values::LayerPlayer));
    int32_t offsetX = (((-(this->_sourceRectangle).Width) / 2) - 1);
    int32_t offsetY = (((-(this->_sourceRectangle).Width) / 4) - 2);
    ::Microsoft::Xna::Framework::Vector2 drawOffset = ::Microsoft::Xna::Framework::Vector2(static_cast<float>(offsetX), static_cast<float>(offsetY));
    (this->_shadowComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowSpriteComponent* { auto __t18 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowSpriteComponent>())->__ctor_CSprite_Texture2D_CPosition_Rectangle_Vector2_Nullablef_Nullablef(static_cast<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite*>(nullptr), ::ProjectZ::InGame::Graphics::Resources::SprShadow, this->EntityPosition, this->_shadowSourceRectangle, drawOffset, ::System::Nullable<float>((float)(1.0f)), ::System::Nullable<float>((float)(0.0f))); (__t18->Width = static_cast<float>(((this->_sourceRectangle).Width + 2))); (__t18->Height = static_cast<float>((((this->_sourceRectangle).Width / 2) + 2))); return __t18; }()));
    if ((!this->_isSwimming))
    {
        this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_bodyDrawComponent));
        this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_shadowComponent));
    }
    if (::System::String::op_Equality(this->_itemName, __S(484)))
    {
        (this->_shadowComponent->IsActive = false);
        (this->_bodyDrawComponent->Layer = ::ProjectZ::InGame::Things::Values::LayerBottom);
    }
    if (::System::String::op_Equality(this->_itemName, __S(407)))
    {
        (this->_bodyDrawComponent->Layer = ::ProjectZ::InGame::Things::Values::LayerBottom);
    }
    if ((::System::String::op_Equality(strType, __S(1560)) || ::System::String::op_Equality(strType, __S(1561))))
    {
        (this->SpriteShadow = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow>())->__ctor_Map_GameObject_i_s(this->Map, static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(924)));
    }
    else
    {
        if (::System::Linq::Enumerable::Contains<::System::String*>(static_cast<::System::Collections::Generic::IEnumerable<::System::String*>*>(this->_shadowListSmall), itemName))
        {
            (this->SpriteShadow = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow>())->__ctor_Map_GameObject_i_s(this->Map, static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(1162)));
        }
        else
        {
            if (::System::Linq::Enumerable::Contains<::System::String*>(static_cast<::System::Collections::Generic::IEnumerable<::System::String*>*>(this->_shadowListMedium), itemName))
            {
                (this->SpriteShadow = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow>())->__ctor_Map_GameObject_i_s(this->Map, static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(924)));
            }
        }
    }
    if ((static_cast<::System::Object*>(this->SpriteShadow) != static_cast<::System::Object*>(nullptr)))
    {
        this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->SpriteShadow));
    }
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjItem::Init() -> void {
    (this->_body->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(this->Map->GetField_Vector2(this->EntityPosition->get_Position())));
    (this->_lastFieldTime = this->Map->GetUpdateState_Vector2(this->EntityPosition->get_Position()));
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjItem::Reset_0() -> void {
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjItem::GetBodyFieldState() -> ::ProjectZ::InGame::Map::MapStates_FieldStates {
    return ::ProjectZ::InGame::GameObjects::Base::Systems::SystemBody::GetFieldState(this->_body);
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjItem::ItemAndSaveKeyValid(::ProjectZ::InGame::Things::GameItem* item, ::System::String* saveKey) -> bool {
    bool valid = true;
    if ((static_cast<::System::Object*>(item) == static_cast<::System::Object*>(nullptr)))
    {
        (valid = false);
    }
    if ((valid && (!::System::String::IsNullOrEmpty(saveKey))))
    {
        (this->SaveKey = saveKey);
        if (::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(this->SaveKey), __S(73)))
        {
            (valid = false);
        }
    }
    if ((!valid))
    {
        (this->IsDead = true);
    }
    return valid;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjItem::TrySetItemType(::System::String* strType) -> void {
    if ((!::System::String::IsNullOrEmpty(strType)))
    {
        if (::System::String::op_Equality(strType, __S(691)))
        {
            (this->IsJumping = true);
            if ((!this->Map->Is2dMap))
            {
                ((this->_body->Velocity).Z = 1.0f);
            }
            else
            {
                (this->Collectable = true);
                ((this->_body->Velocity).Y = -1.0f);
            }
            (this->_body->IsGrounded = false);
        }
        else
        {
            if (::System::String::op_Equality(strType, __S(1560)))
            {
                (this->IsJumping = true);
                (this->EntityPosition->Z = 60.0f);
                (this->_body->IsGrounded = false);
                (this->_body->RestAdditionalMovement = true);
            }
            else
            {
                if (::System::String::op_Equality(strType, __S(1561)))
                {
                    (this->_body->IsActive = false);
                    (this->EntityPosition->Z = 10.0f);
                    (this->Collectable = true);
                    (this->_isFlying = true);
                }
                else
                {
                    if (::System::String::op_Equality(strType, __S(1562)))
                    {
                        (this->_isSwimming = true);
                    }
                }
            }
        }
    }
    else
    {
        (this->Collectable = true);
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjItem::SpawnBoatSequence() -> void {
    ((this->_collectionRect->OffsetSize).X = static_cast<int32_t>((static_cast<float>((this->_collectionRect->OffsetSize).X) * 0.25f)));
    ((this->_collectionRect->OffsetSize).Width = static_cast<int32_t>((static_cast<float>((this->_collectionRect->OffsetSize).Width) * 0.25f)));
    (this->_bodyDrawComponent->Layer = ::ProjectZ::InGame::Things::Values::LayerTop);
    (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3(1.0f, -2.25f, 0.0f));
    (this->_body->DragAir = 1.0f);
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjItem::SetVelocity(::Microsoft::Xna::Framework::Vector3 velocity) -> void {
    (this->_body->Velocity = velocity);
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjItem::InitCollection() -> void {
    (this->_body->IgnoresZ = true);
    (this->Collectable = true);
    this->_aiComponent->ChangeState(__S(415), false);
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjItem::SetSpawnDelay(int32_t delay) -> void {
    this->set_IsVisible(false);
    (this->_delayCountdown->StartTime = delay);
    this->_aiComponent->ChangeState(__S(1558), false);
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjItem::UpdateIdle() -> void {
    (this->_body->CollisionTypes = (::ProjectZ::InGame::Map::Camera::get_ClassicMode() ? static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(1048641) : static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(65)));
    if (this->_body->IsGrounded)
    {
        (this->Collectable = true);
    }
    int32_t updateState = this->Map->GetUpdateState_Vector2(this->EntityPosition->get_Position());
    if (((this->_lastFieldTime < updateState) && this->_despawn))
    {
        this->ToFading();
    }
    if ((!this->_body->IsActive))
    {
        (this->EntityPosition->Z = (static_cast<float>((20 - ((this->_sourceRectangle).Height / 2))) + (static_cast<float>(::System::Math::Sin((((::ProjectZ::Game1::TotalGameTime / 1050.0) * 3.141592653589793) * 2.0))) * 1.5f)));
    }
    if (((!this->_isSwimming) && (!this->Map->Is2dMap)))
    {
        if ((this->_body->IsGrounded && ::System::Obj_HasFlag(this->_body->CurrentFieldState, ::ProjectZ::InGame::Map::MapStates_FieldStates::DeepWater)))
        {
            (this->_deepWaterCounter -= static_cast<double>(::ProjectZ::Game1::DeltaTime));
            if ((this->_deepWaterCounter <= 0.0))
            {
                ::ProjectZ::InGame::GameObjects::Effects::ObjAnimator* fallAnimation = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_s_s_b(this->Map, static_cast<int32_t>(((this->_body->Position->get_X() + this->_body->get_OffsetX()) + (this->_body->get_Width() / 2.0f))), static_cast<int32_t>(((this->_body->Position->get_Y() + this->_body->get_OffsetY()) + (this->_body->get_Height() / 2.0f))), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(693), __S(96), true);
                this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(fallAnimation));
                this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
                this->RemoveSpriteShadow();
            }
        }
        else
        {
            (this->_deepWaterCounter = 125.0);
        }
    }
    if ((!this->Map->Is2dMap))
    {
        (this->_shadowComponent->Color = (::Microsoft::Xna::Framework::Color::get_White() * ((128.0f + this->EntityPosition->Z) / 128.0f)));
    }
    else
    {
        (this->_shadowComponent->Color = (this->_body->IsGrounded ? ::Microsoft::Xna::Framework::Color::get_White() : ::Microsoft::Xna::Framework::Color::get_Transparent()));
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjItem::ToFading() -> void {
    if ((static_cast<::System::Object*>(this->SpriteShadow) != static_cast<::System::Object*>(nullptr)))
    {
        (this->SpriteShadow->ForceDraw = true);
    }
    (this->_body->IgnoresZ = true);
    this->_aiComponent->ChangeState(__S(1091), false);
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjItem::UpdateFading() -> void {
    (this->_despawnCount += ::ProjectZ::Game1::DeltaTime);
    if ((this->Collected && (this->_despawnCount < static_cast<float>(this->_moveStopTime))))
    {
        (this->_fadeOffset = ((-static_cast<float>(::System::Math::Sin(((static_cast<double>((this->_despawnCount / static_cast<float>(this->_moveStopTime))) * 3.141592653589793) / 1.5)))) * 10.0f));
    }
    if ((static_cast<float>(this->_fadeStart) <= this->_despawnCount))
    {
        (this->_color = (::Microsoft::Xna::Framework::Color::get_White() * (1.0f - ((this->_despawnCount - static_cast<float>(this->_fadeStart)) / static_cast<float>((this->_despawnTime - this->_fadeStart))))));
    }
    (this->_shadowComponent->Color = this->_color);
    if ((this->_despawnCount > static_cast<float>(this->_despawnTime)))
    {
        this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
        this->RemoveSpriteShadow();
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjItem::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    if ((!this->get_IsVisible()))
    {
        return;
    }
    ::ProjectZ::InGame::Graphics::ItemDrawHelper::DrawItem(spriteBatch, this->_item, ::Microsoft::Xna::Framework::Vector2((this->EntityPosition->get_X() - (static_cast<float>((this->_sourceRectangle).Width) / 2.0f)), (((this->EntityPosition->get_Y() - this->EntityPosition->Z) - static_cast<float>((this->_sourceRectangle).Height)) + this->_fadeOffset)), this->_color, 1, true);
    if ((!this->_isFlying))
    {
        return;
    }
    ::Microsoft::Xna::Framework::Graphics::SpriteEffects wingFlap = ((::System::fmod_(::ProjectZ::Game1::TotalGameTime, 266.66668701171875) < 133.33334350585938) ? static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(2) : static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0));
    float baseX = (::ProjectZ::InGame::Things::GameSettings::PixelSnapping ? ::System::MathF::Round(this->EntityPosition->get_X()) : this->EntityPosition->get_X());
    float baseY = (::ProjectZ::InGame::Things::GameSettings::PixelSnapping ? ::System::MathF::Round(((((this->EntityPosition->get_Y() - this->EntityPosition->Z) - static_cast<float>(((this->_sourceRectangle).Height / 2))) - 10.0f) + this->_fadeOffset)) : ((((this->EntityPosition->get_Y() - this->EntityPosition->Z) - static_cast<float>(((this->_sourceRectangle).Height / 2))) - 10.0f) + this->_fadeOffset));
    spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::get_SprItem(), ::Microsoft::Xna::Framework::Vector2(((baseX - static_cast<float>((this->_sourceRectangleWing).Width)) - 4.0f), baseY), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(this->_sourceRectangleWing)), this->_color, 0.0f, ::Microsoft::Xna::Framework::Vector2::get_Zero(), ::Microsoft::Xna::Framework::Vector2::get_One(), (static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0) | wingFlap), 0.0f);
    spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::get_SprItem(), ::Microsoft::Xna::Framework::Vector2((baseX + 4.0f), baseY), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(this->_sourceRectangleWing)), this->_color, 0.0f, ::Microsoft::Xna::Framework::Vector2::get_Zero(), ::Microsoft::Xna::Framework::Vector2::get_One(), (static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(1) | wingFlap), 0.0f);
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjItem::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if (this->_item->Instrument)
    {
        if (((hitType & ::ProjectZ::InGame::Things::HitType::Sword) != static_cast<::ProjectZ::InGame::Things::HitType>(0)))
        {
            if (this->_item->SwordCollect)
            {
                this->Collect();
            }
            return ::ProjectZ::InGame::Things::Values_HitCollision::None;
        }
        if ((((hitType & ::ProjectZ::InGame::Things::HitType::Hookshot) != static_cast<::ProjectZ::InGame::Things::HitType>(0)) || ((hitType & ::ProjectZ::InGame::Things::HitType::Boomerang) != static_cast<::ProjectZ::InGame::Things::HitType>(0))))
        {
            return ::ProjectZ::InGame::Things::Values_HitCollision::RepellingParticle;
        }
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    if ((((hitType & ::ProjectZ::InGame::Things::HitType::Sword) != static_cast<::ProjectZ::InGame::Things::HitType>(0)) && this->_item->SwordCollect))
    {
        (this->_swordCollected = true);
        this->Collect();
    }
    return ::ProjectZ::InGame::Things::Values_HitCollision::None;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjItem::OnMoveCollision(::ProjectZ::InGame::Things::Values_BodyCollision collision) -> void {
    if (((((collision & ::ProjectZ::InGame::Things::Values_BodyCollision::Floor) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)) && ((this->_body->Velocity).Z > 0.55f)) || ((((collision & ::ProjectZ::InGame::Things::Values_BodyCollision::Bottom) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)) && ((this->_body->Velocity).Y < 0.0f)) && this->Map->Is2dMap)))
    {
        if ((::System::String::op_Equality(this->_item->Name, __S(102)) || ::System::String::op_Equality(this->_item->Name, __S(407))))
        {
            ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1335), true, 1.0f, 0.0f, false, 0.0f);
        }
        else
        {
            ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(194), true, 1.0f, 0.0f, false, 0.0f);
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjItem::OnHoleAbsorb() -> void {
    if (this->Collected)
    {
        return;
    }
    (this->_body->IsActive = false);
    if (!::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(1559)))
    {
        this->_aiComponent->ChangeState(__S(1559), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjItem::HoleDespawn() -> void {
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(695), true, 1.0f, 0.0f, false, 0.0f);
    ::ProjectZ::InGame::GameObjects::Effects::ObjAnimator* fallAnimation = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_s_s_b(this->Map, (static_cast<int32_t>(this->EntityPosition->get_X()) - 5), (static_cast<int32_t>(this->EntityPosition->get_Y()) - 8), ::ProjectZ::InGame::Things::Values::LayerBottom, __S(696), __S(96), true);
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(fallAnimation));
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    this->RemoveSpriteShadow();
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjItem::OnCollision(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject) -> void {
    if ((::ProjectZ::InGame::Map::MapManager::ObjLink->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Falling))
    {
        return;
    }
    if (((::System::Math::Abs((this->EntityPosition->Z - ::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->Z)) < 8.0f) && ((!this->_isSwimming) || ::ProjectZ::InGame::Map::MapManager::ObjLink->IsDiving())))
    {
        this->Collect();
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjItem::RemoveSpriteShadow() -> void {
    if ((static_cast<::System::Object*>(this->SpriteShadow) != static_cast<::System::Object*>(nullptr)))
    {
        this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->SpriteShadow));
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjItem::Collect() -> void {
    if (((!this->Collectable) || this->Collected))
    {
        return;
    }
    if ((this->_isFlying && (::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->Z < 7.0f)))
    {
        return;
    }
    if ((((this->_item->ShowAnimation != 0) && (!this->_swordCollected)) && (((!this->Map->Is2dMap) && (!::ProjectZ::InGame::Map::MapManager::ObjLink->IsGrounded())) || ((this->Map->Is2dMap && (!::ProjectZ::InGame::Map::MapManager::ObjLink->IsGrounded())) && (!::ProjectZ::InGame::Map::MapManager::ObjLink->IsInWater2D())))))
    {
        return;
    }
    (this->Collected = true);
    (this->_body->IsActive = false);
    (this->_bodyDrawComponent->WaterOutline = false);
    if (this->Map->Is2dMap)
    {
        ((this->_body->Velocity).Y = 0.0f);
    }
    else
    {
        ((this->_body->Velocity).Z = 0.0f);
    }
    ::ProjectZ::InGame::Things::GameItemCollected* cItem = ([&]() -> ::ProjectZ::InGame::Things::GameItemCollected* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::Things::GameItemCollected>())->__ctor(this->_itemName); (__t1->Count = this->_item->Count); (__t1->LocationBounding = this->_locationBound); return __t1; }());
    ::ProjectZ::InGame::Map::MapManager::ObjLink->PickUpItem(cItem, true, true, true);
    if ((this->_item->ShowAnimation != 0))
    {
        this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
        this->RemoveSpriteShadow();
    }
    else
    {
        this->ToFading();
    }
    if (!::System::String::op_Equality(this->SaveKey, static_cast<::System::String*>(nullptr)))
    {
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->SaveKey, __S(73));
        if (::System::String::op_Equality(this->SaveKey, __S(1563)))
        {
            ::ProjectZ::InGame::SaveLoad::AchievementManager::Earn(65, true);
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjItem::get_Body() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* {
    return this->_body;
}

// ---- InterfaceSlider.cs
auto ::ProjectZ::InGame::Interface::InterfaceSlider::__ctor_0() -> ::ProjectZ::InGame::Interface::InterfaceSlider* {
    this->_sliderSize = ::Microsoft::Xna::Framework::Point(2, 2);
    this->_animationTime = 66;
    this->_sliderHeight = 3;
    this->_lastStep = -1;
    this->custom_slider_color_red = 40;
    this->custom_slider_color_grn = 64;
    this->custom_slider_color_blu = 128;
    this->custom_slider_select_red = 90;
    this->custom_slider_select_grn = 110;
    this->custom_slider_select_blu = 170;
    this->custom_slider_color_disabled_red = 100;
    this->custom_slider_color_disabled_grn = 100;
    this->custom_slider_color_disabled_blu = 100;
    this->custom_slider_select_disabled_red = 150;
    this->custom_slider_select_disabled_grn = 150;
    this->custom_slider_select_disabled_blu = 150;
    this->custom_slider_color_bg_red = 79;
    this->custom_slider_color_bg_grn = 79;
    this->custom_slider_color_bg_blu = 79;
    this->::ProjectZ::InGame::Interface::InterfaceElement::__ctor();
    ::System::String* modFile = ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::get_PathLAHDMods(), __S(3110));
    ::ProjectZ::InGame::Things::ModFile::Parse(modFile, static_cast<::System::Object*>(this));
    (this->ColorSlider = ::Microsoft::Xna::Framework::Color(this->custom_slider_color_red, this->custom_slider_color_grn, this->custom_slider_color_blu));
    (this->ColorSliderBackground = ::Microsoft::Xna::Framework::Color(this->custom_slider_color_bg_red, this->custom_slider_color_bg_grn, this->custom_slider_color_bg_blu));
    (this->SelectionColor = ::Microsoft::Xna::Framework::Color(this->custom_slider_select_red, this->custom_slider_select_grn, this->custom_slider_select_blu));
    (this->TextColor = ::ProjectZ::InGame::Interface::InterfaceElement::MainTextColor);
    (this->Backup_ColorSlider = this->ColorSlider);
    (this->Backup_ColorSliderBackground = this->SelectionColor);
    (this->Selectable = true);
    return this;
}

auto ::ProjectZ::InGame::Interface::InterfaceSlider::__ctor_s_i_i_Point_i_i_i_i_BFunction(::System::String* key, int32_t width, int32_t baseHeight, ::Microsoft::Xna::Framework::Point margin, int32_t start, int32_t end, int32_t stepSize, int32_t current, ::System::Delegate<void(int32_t)>* numberChanged) -> ::ProjectZ::InGame::Interface::InterfaceSlider* {
    this->::ProjectZ::InGame::Interface::InterfaceSlider::__ctor_0();
    (this->Size = ::Microsoft::Xna::Framework::Point(width, (baseHeight + ((this->_sliderSize).Y * 4))));
    (this->Margin = margin);
    (this->Start = start);
    (this->End = end);
    (this->StepSize = stepSize);
    (this->NumberChanged = numberChanged);
    (this->_sliderBackgroundRectangle = ::Microsoft::Xna::Framework::Rectangle(((this->_sliderSize).X * 2), 2, (width - ((this->_sliderSize).X * 4)), this->_sliderHeight));
    (this->_sliderRectangle = ::Microsoft::Xna::Framework::Rectangle((this->_sliderSize).X, ((this->_sliderBackgroundRectangle).Y - (this->_sliderSize).Y), (this->_sliderHeight + ((this->_sliderSize).X * 2)), (this->_sliderHeight + ((this->_sliderSize).Y * 2))));
    (this->_steps = ((this->End - this->Start) + 1));
    (this->_stepWidth = (static_cast<float>(((this->_sliderBackgroundRectangle).Width - 4)) / (static_cast<float>(this->_steps) - 1.0f)));
    (this->CurrentStep = ::Microsoft::Xna::Framework::MathHelper::Clamp((current - this->Start), 0, (this->_steps - 1)));
    (this->_animationStepPosition = (this->_stepWidth * static_cast<float>(this->CurrentStep)));
    if (!::System::String::op_Equality(key, static_cast<::System::String*>(nullptr)))
    {
        (this->_textKey = key);
        this->UpdateLanguageText();
    }
    return this;
}

auto ::ProjectZ::InGame::Interface::InterfaceSlider::UpdateStepSize(int32_t start, int32_t end, int32_t stepSize) -> void {
    if (((start == this->Start) && (end == this->End)))
    {
        return;
    }
    (this->_updateText = true);
    int32_t currentValue = (this->Start + this->CurrentStep);
    (this->Start = start);
    (this->End = end);
    (this->StepSize = stepSize);
    (this->_steps = ((this->End - this->Start) + 1));
    (this->_stepWidth = (static_cast<float>(((this->_sliderBackgroundRectangle).Width - 4)) / (static_cast<float>(this->_steps) - 1.0f)));
    (this->CurrentStep = ::Microsoft::Xna::Framework::MathHelper::Clamp((currentValue - this->Start), 0, (this->_steps - 1)));
    (this->_animationStepStart = (this->_stepWidth * static_cast<float>(this->CurrentStep)));
    (this->_animationStepPosition = (this->_stepWidth * static_cast<float>(this->CurrentStep)));
}

auto ::ProjectZ::InGame::Interface::InterfaceSlider::SetValue(int32_t value) -> void {
    (this->CurrentStep = ::Microsoft::Xna::Framework::MathHelper::Clamp((value - this->Start), 0, (this->_steps - 1)));
    (this->_lastStep = this->CurrentStep);
    (this->_animationCounter = 0.0f);
    (this->_animationStepStart = (this->_stepWidth * static_cast<float>(this->CurrentStep)));
    (this->_animationStepPosition = (this->_stepWidth * static_cast<float>(this->CurrentStep)));
    this->UpdateLanguageText();
}

auto ::ProjectZ::InGame::Interface::InterfaceSlider::PressedButton(::ProjectZ::InGame::Controls::CButtons pressedButton) -> ::ProjectZ::InGame::Interface::InterfaceElement_InputEventReturn {
    std::function<bool(::ProjectZ::InGame::Controls::CButtons)> Pressed;
    (this->_lastStep = this->CurrentStep);
    if ((::ProjectZ::InGame::Interface::InterfaceSlider::_scrollCounter < 0.0f))
    {
        (::ProjectZ::InGame::Interface::InterfaceSlider::_scrollCounter += static_cast<float>(::ProjectZ::InGame::Interface::InterfaceSlider::_scrollTime));
    }
    if ((((((::ProjectZ::InGame::Controls::ControlHandler::ButtonDown(::ProjectZ::InGame::Controls::CButtons::Left) || ::ProjectZ::InGame::Controls::ControlHandler::ButtonDown(::ProjectZ::InGame::Controls::CButtons::Right)) || ::ProjectZ::InGame::Controls::ControlHandler::ButtonDown(::ProjectZ::InGame::Controls::CButtons::LB)) || ::ProjectZ::InGame::Controls::ControlHandler::ButtonDown(::ProjectZ::InGame::Controls::CButtons::RB)) || ::ProjectZ::InGame::Controls::ControlHandler::ButtonDown(::ProjectZ::InGame::Controls::CButtons::LT)) || ::ProjectZ::InGame::Controls::ControlHandler::ButtonDown(::ProjectZ::InGame::Controls::CButtons::RT)))
    {
        (::ProjectZ::InGame::Interface::InterfaceSlider::_scrollCounter -= ::ProjectZ::Game1::DeltaTime);
    }
    else
    {
        (::ProjectZ::InGame::Interface::InterfaceSlider::_scrollCounter = static_cast<float>(::ProjectZ::InGame::Interface::InterfaceSlider::_scrollStartTime));
    }
    Pressed = [&](::ProjectZ::InGame::Controls::CButtons b) -> bool
    {
        return (::ProjectZ::InGame::Controls::ControlHandler::ButtonPressed(b, false) || (::ProjectZ::InGame::Controls::ControlHandler::ButtonDown(b) && (::ProjectZ::InGame::Interface::InterfaceSlider::_scrollCounter < 0.0f)));
    };
    int32_t direction{};
    int32_t multiplier{};
    ([&]() { auto __t1 = (Pressed(::ProjectZ::InGame::Controls::CButtons::Left) ? ::System::ValueTuple<int32_t, int32_t>(-1, 1) : (Pressed(::ProjectZ::InGame::Controls::CButtons::Right) ? ::System::ValueTuple<int32_t, int32_t>(1, 1) : (Pressed(::ProjectZ::InGame::Controls::CButtons::LB) ? ::System::ValueTuple<int32_t, int32_t>(-1, 5) : (Pressed(::ProjectZ::InGame::Controls::CButtons::RB) ? ::System::ValueTuple<int32_t, int32_t>(1, 5) : (Pressed(::ProjectZ::InGame::Controls::CButtons::LT) ? ::System::ValueTuple<int32_t, int32_t>(-1, 10) : (Pressed(::ProjectZ::InGame::Controls::CButtons::RT) ? ::System::ValueTuple<int32_t, int32_t>(1, 10) : ::System::ValueTuple<int32_t, int32_t>(0, 0))))))); direction = __t1.Item1; multiplier = __t1.Item2; }());
    if ((direction == 0))
    {
        return ::ProjectZ::InGame::Interface::InterfaceElement_InputEventReturn::Nothing;
    }
    (this->CurrentStep = ::Microsoft::Xna::Framework::MathHelper::Clamp((this->CurrentStep + ((direction * this->StepSize) * multiplier)), 0, (this->_steps - 1)));
    (this->_animationCounter = static_cast<float>(this->_animationTime));
    (this->_animationStepStart = (this->_stepWidth * static_cast<float>(this->_lastStep)));
    { auto __t2 = this->NumberChanged; if (__t2 != nullptr) { __t2->Invoke((this->Start + this->CurrentStep)); } };
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(41), true, 1.0f, 0.0f, false, 0.0f);
    return ::ProjectZ::InGame::Interface::InterfaceElement_InputEventReturn::Something;
}

auto ::ProjectZ::InGame::Interface::InterfaceSlider::SetText(::System::String* strText) -> void {
    this->set_Text(strText);
    if ((this->SetString != static_cast<::System::Delegate<::System::String*(int32_t)>*>(nullptr)))
    {
        (this->TextPostfix = this->SetString->Invoke((this->Start + this->CurrentStep)));
    }
    (this->_textSize = ::ProjectZ::InGame::Graphics::DrawHelper::MeasureString(::System::String::Concat(this->get_Text(), this->TextPostfix)));
    if ((this->Size != ::Microsoft::Xna::Framework::Point::get_Zero()))
    {
        (this->_drawOffset = ::Microsoft::Xna::Framework::Vector2((static_cast<float>(((this->Size).X / 2)) - ((this->_textSize).X / 2.0f)), (this->_textSize).Y));
    }
}

auto ::ProjectZ::InGame::Interface::InterfaceSlider::UpdateLanguageText() -> void {
    this->SetText(::ProjectZ::Game1::LanguageManager->GetString(this->_textKey, __S(38), false, false));
}

auto ::ProjectZ::InGame::Interface::InterfaceSlider::Update() -> void {
    this->::ProjectZ::InGame::Interface::InterfaceElement::Update();
    (this->_animationCounter -= ::ProjectZ::Game1::DeltaTime);
    if ((this->_animationCounter < 0.0f))
    {
        (this->_animationCounter = 0.0f);
    }
    (this->_animationStepPosition = ::Microsoft::Xna::Framework::MathHelper::Lerp(this->_animationStepStart, (this->_stepWidth * static_cast<float>(this->CurrentStep)), static_cast<float>(::System::Math::Sin(((static_cast<double>((1.0f - (this->_animationCounter / static_cast<float>(this->_animationTime)))) * 3.141592653589793) / 2.0)))));
}

auto ::ProjectZ::InGame::Interface::InterfaceSlider::ToggleSliderColors(bool disableSetting) -> void {
    if (disableSetting)
    {
        (this->ColorSlider = ::Microsoft::Xna::Framework::Color(this->custom_slider_color_red, this->custom_slider_color_grn, this->custom_slider_color_blu));
        (this->SelectionColor = ::Microsoft::Xna::Framework::Color(this->custom_slider_select_red, this->custom_slider_select_grn, this->custom_slider_select_blu));
    }
    else
    {
        (this->ColorSlider = ::Microsoft::Xna::Framework::Color(this->custom_slider_color_disabled_red, this->custom_slider_color_disabled_grn, this->custom_slider_color_disabled_blu));
        (this->SelectionColor = ::Microsoft::Xna::Framework::Color(this->custom_slider_select_disabled_red, this->custom_slider_select_disabled_grn, this->custom_slider_select_disabled_blu));
    }
}

auto ::ProjectZ::InGame::Interface::InterfaceSlider::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch, ::Microsoft::Xna::Framework::Vector2 drawPosition, float scale, float transparency) -> void {
    this->::ProjectZ::InGame::Interface::InterfaceElement::Draw(spriteBatch, drawPosition, scale, transparency);
    ::ProjectZ::InGame::Graphics::Resources::RoundedCornerEffect->get_Parameters()->get_Item(__S(13))->SetValue(::ProjectZ::Game1::UiPageManager->get_MenuScale());
    spriteBatch->End();
    spriteBatch->Begin(static_cast<::Microsoft::Xna::Framework::Graphics::SpriteSortMode>(1), static_cast<::Microsoft::Xna::Framework::Graphics::BlendState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::SamplerState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::DepthStencilState*>(nullptr), ::ProjectZ::InGame::Interface::InterfaceElement::ActiveRasterizer, ::ProjectZ::InGame::Graphics::Resources::RoundedCornerEffect, ::System::Nullable<::Microsoft::Xna::Framework::Matrix>((::Microsoft::Xna::Framework::Matrix)(::ProjectZ::Game1::get_GetMatrix())));
    ::ProjectZ::InGame::Graphics::Resources::RoundedCornerEffect->get_Parameters()->get_Item(__S(14))->SetValue(2.0f);
    ::ProjectZ::InGame::Graphics::Resources::RoundedCornerEffect->get_Parameters()->get_Item(__S(11))->SetValue((this->_sliderBackgroundRectangle).Width);
    ::ProjectZ::InGame::Graphics::Resources::RoundedCornerEffect->get_Parameters()->get_Item(__S(12))->SetValue((this->_sliderBackgroundRectangle).Height);
    spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprWhite, ::Microsoft::Xna::Framework::Rectangle(static_cast<int32_t>(((drawPosition).X + (static_cast<float>((this->_sliderBackgroundRectangle).X) * scale))), static_cast<int32_t>((((drawPosition).Y + (static_cast<float>((this->_sliderBackgroundRectangle).Y) * scale)) + ((this->_drawOffset).Y * scale))), static_cast<int32_t>((static_cast<float>((this->_sliderBackgroundRectangle).Width) * scale)), static_cast<int32_t>((static_cast<float>((this->_sliderBackgroundRectangle).Height) * scale))), (this->ColorSliderBackground * transparency));
    ::ProjectZ::InGame::Graphics::Resources::RoundedCornerEffect->get_Parameters()->get_Item(__S(14))->SetValue(2.0f);
    ::ProjectZ::InGame::Graphics::Resources::RoundedCornerEffect->get_Parameters()->get_Item(__S(11))->SetValue((this->_sliderRectangle).Width);
    ::ProjectZ::InGame::Graphics::Resources::RoundedCornerEffect->get_Parameters()->get_Item(__S(12))->SetValue((this->_sliderRectangle).Height);
    float sliderPosition = (static_cast<float>((this->_sliderRectangle).X) + this->_animationStepPosition);
    spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprWhite, ::Microsoft::Xna::Framework::Rectangle(static_cast<int32_t>(((drawPosition).X + (sliderPosition * scale))), static_cast<int32_t>((((drawPosition).Y + (static_cast<float>((this->_sliderRectangle).Y) * scale)) + ((this->_drawOffset).Y * scale))), static_cast<int32_t>((static_cast<float>((this->_sliderRectangle).Width) * scale)), static_cast<int32_t>((static_cast<float>((this->_sliderRectangle).Height) * scale))), (this->ColorSlider * transparency));
    spriteBatch->End();
    spriteBatch->Begin(static_cast<::Microsoft::Xna::Framework::Graphics::SpriteSortMode>(0), static_cast<::Microsoft::Xna::Framework::Graphics::BlendState*>(nullptr), ::Microsoft::Xna::Framework::Graphics::SamplerState::PointWrap, static_cast<::Microsoft::Xna::Framework::Graphics::DepthStencilState*>(nullptr), ::ProjectZ::InGame::Interface::InterfaceElement::ActiveRasterizer, static_cast<::Microsoft::Xna::Framework::Graphics::Effect*>(nullptr), ::System::Nullable<::Microsoft::Xna::Framework::Matrix>((::Microsoft::Xna::Framework::Matrix)(::ProjectZ::Game1::get_GetMatrix())));
    if ((((!::System::String::op_Equality(this->_textKey, static_cast<::System::String*>(nullptr)) && !::System::String::op_Equality(::ProjectZ::Game1::LanguageManager->GetString(this->_textKey, __S(38), false, false), this->get_Text())) || (this->CurrentStep != this->_lastStep)) || this->_updateText))
    {
        this->UpdateLanguageText();
    }
    (this->_updateText = false);
    if (::System::String::op_Equality(this->get_Text(), static_cast<::System::String*>(nullptr)))
    {
        return;
    }
    ::ProjectZ::InGame::Graphics::DrawHelper::DrawString_SpriteBatch_s_Vector2_Color_f_Vector2_f_SpriteEffects_f(spriteBatch, ::System::String::Concat(this->get_Text(), this->TextPostfix), ::Microsoft::Xna::Framework::Vector2(static_cast<float>(static_cast<int32_t>(((drawPosition).X + ((this->_drawOffset).X * scale)))), static_cast<float>(static_cast<int32_t>(((drawPosition).Y + scale)))), (this->TextColor * transparency), 0.0f, ::Microsoft::Xna::Framework::Vector2::get_Zero(), scale, static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0), 0.0f);
}

// ---- MapOverlaySequence.cs
auto ::ProjectZ::InGame::Overlay::Sequences::MapOverlaySequence::__ctor() -> ::ProjectZ::InGame::Overlay::Sequences::MapOverlaySequence* {
    this->::ProjectZ::InGame::Overlay::Sequences::GameSequence::__ctor();
    (this->_sequenceWidth = 144);
    (this->_sequenceHeight = 144);
    (this->_usePixelGrid = true);
    (this->_mapOverlay = (::System::gc_alloc<::ProjectZ::InGame::Overlay::MapOverlay>())->__ctor(this->_sequenceWidth, this->_sequenceHeight, 0, true));
    this->_mapOverlay->Load();
    (this->_mapOverlay->IsSelected = true);
    return this;
}

auto ::ProjectZ::InGame::Overlay::Sequences::MapOverlaySequence::OnStart() -> void {
    this->::ProjectZ::InGame::Overlay::Sequences::GameSequence::OnStart();
    this->_mapOverlay->OnFocus();
}

auto ::ProjectZ::InGame::Overlay::Sequences::MapOverlaySequence::Update() -> void {
    this->::ProjectZ::InGame::Overlay::Sequences::GameSequence::Update();
    this->_mapOverlay->UpdateRenderTarget();
    this->_mapOverlay->Update();
    if ((::ProjectZ::InGame::Controls::ControlHandler::ButtonPressed(::ProjectZ::InGame::Controls::ControlHandler::CancelButton, false) && (!::ProjectZ::Game1::GameManager->InGameOverlay->TextboxOverlay->IsOpen)))
    {
        ::ProjectZ::Game1::GameManager->InGameOverlay->CloseOverlay();
        (::ProjectZ::InGame::Map::MapManager::ObjLink->ManboTeleport = false);
    }
}

auto ::ProjectZ::InGame::Overlay::Sequences::MapOverlaySequence::DrawRT(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    this->_mapOverlay->DrawRenderTarget(spriteBatch);
    ::ProjectZ::Game1::Graphics->get_GraphicsDevice()->SetRenderTarget(static_cast<::Microsoft::Xna::Framework::Graphics::RenderTarget2D*>(nullptr));
}

auto ::ProjectZ::InGame::Overlay::Sequences::MapOverlaySequence::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch, float transparency) -> void {
    spriteBatch->End();
    int32_t width = this->_sequenceWidth;
    int32_t height = this->_sequenceHeight;
    this->_mapOverlay->Draw(spriteBatch, ::Microsoft::Xna::Framework::Rectangle(static_cast<int32_t>((static_cast<float>((::ProjectZ::Game1::WindowWidth / 2)) - ((static_cast<float>(width) * this->get__scale()) / 2.0f))), static_cast<int32_t>((static_cast<float>((::ProjectZ::Game1::WindowHeight / 2)) - ((static_cast<float>(height) * this->get__scale()) / 2.0f))), width, height), (::Microsoft::Xna::Framework::Color::get_White() * transparency), ::System::Nullable<::Microsoft::Xna::Framework::Matrix>((::Microsoft::Xna::Framework::Matrix)(::ProjectZ::Game1::get_GetMatrix())));
    spriteBatch->Begin(static_cast<::Microsoft::Xna::Framework::Graphics::SpriteSortMode>(0), static_cast<::Microsoft::Xna::Framework::Graphics::BlendState*>(nullptr), ::Microsoft::Xna::Framework::Graphics::SamplerState::PointClamp, static_cast<::Microsoft::Xna::Framework::Graphics::DepthStencilState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::RasterizerState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::Effect*>(nullptr), ::System::Nullable<::Microsoft::Xna::Framework::Matrix>{});
    ::System::String* selectStr = __S(0);
    if ((::ProjectZ::InGame::Controls::ControlHandler::LastKeyboardDown && (::ProjectZ::InGame::Controls::ControlHandler::ButtonDictionary->get_Item(::ProjectZ::InGame::Controls::ControlHandler::CancelButton)->Keys->get_Length() > 0)))
    {
        (selectStr = ::System::Obj_ToString(::ProjectZ::InGame::Controls::ControlHandler::ButtonDictionary->get_Item(::ProjectZ::InGame::Controls::ControlHandler::CancelButton)->Keys->at(0)));
    }
    if (((!::ProjectZ::InGame::Controls::ControlHandler::LastKeyboardDown) && (::ProjectZ::InGame::Controls::ControlHandler::ButtonDictionary->get_Item(::ProjectZ::InGame::Controls::ControlHandler::CancelButton)->Buttons->get_Length() > 0)))
    {
        (selectStr = ::ProjectZ::InGame::Controls::ControlHandler::GetButtonName(::ProjectZ::InGame::Controls::ControlHandler::ButtonDictionary->get_Item(::ProjectZ::InGame::Controls::ControlHandler::CancelButton)->Buttons->at(0)));
    }
    ::System::String* inputHelper = ::System::String::Concat(::System::String::Concat(selectStr, __S(61)), ::ProjectZ::Game1::LanguageManager->GetString(__S(305), __S(38), false, false));
    ::ProjectZ::InGame::Graphics::DrawHelper::DrawString_SpriteBatch_s_Vector2_Color_f_Vector2_f_SpriteEffects_f(spriteBatch, inputHelper, ::Microsoft::Xna::Framework::Vector2((8.0f * this->get__scale()), (static_cast<float>(::ProjectZ::Game1::WindowHeight) - (16.0f * this->get__scale()))), (::ProjectZ::InGame::Interface::InterfaceElement::MainTextColor * transparency), 0.0f, ::Microsoft::Xna::Framework::Vector2::get_Zero(), this->get__scale(), static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0), 0.0f);
    ::Microsoft::Xna::Framework::Point nodeSelected = this->_mapOverlay->get_SelectionPosition();
    ::Microsoft::Xna::Framework::Vector2 __t1{};
    if (::ProjectZ::Game1::GameManager->InGameOverlay->TryGetMapTeleportTarget(nodeSelected, __t1))
    {
        int32_t dungeonLevel = ((::ProjectZ::Game1::GameManager->InGameOverlay->TeleportMap->get_Item(nodeSelected)).Item1 - 1);
        ::ProjectZ::InGame::Things::GameItemCollected* instrument = ::ProjectZ::Game1::GameManager->GetItem(::System::String::Concat(__S(113), ::System::ToStr(dungeonLevel)));
        bool hasInstrument = ((static_cast<::System::Object*>(instrument) != static_cast<::System::Object*>(nullptr)) && (instrument->Count > 0));
        bool isManboPond = ((dungeonLevel < 0) && ::ProjectZ::InGame::Map::MapManager::ObjLink->ManboTeleport);
        if ((((dungeonLevel < 99) && (!hasInstrument)) && (!isManboPond)))
        {
            return;
        }
        ::ProjectZ::InGame::Controls::CButtons button = (::ProjectZ::InGame::Controls::ControlHandler::get_ReverseTeleportLabels() ? ::ProjectZ::InGame::Controls::CButtons::Y : ::ProjectZ::InGame::Controls::CButtons::X);
        ::System::String* teleStart = __S(0);
        if ((::ProjectZ::InGame::Controls::ControlHandler::LastKeyboardDown && (::ProjectZ::InGame::Controls::ControlHandler::ButtonDictionary->get_Item(::ProjectZ::InGame::Controls::CButtons::X)->Keys->get_Length() > 0)))
        {
            (teleStart = ::System::Obj_ToString(::ProjectZ::InGame::Controls::ControlHandler::ButtonDictionary->get_Item(button)->Keys->at(0)));
        }
        if (((!::ProjectZ::InGame::Controls::ControlHandler::LastKeyboardDown) && (::ProjectZ::InGame::Controls::ControlHandler::ButtonDictionary->get_Item(::ProjectZ::InGame::Controls::CButtons::X)->Buttons->get_Length() > 0)))
        {
            (teleStart = ::ProjectZ::InGame::Controls::ControlHandler::GetButtonName(::ProjectZ::InGame::Controls::ControlHandler::ButtonDictionary->get_Item(button)->Buttons->at(0)));
        }
        ::System::String* teleString = ::System::String::Concat(::System::String::Concat(teleStart, __S(61)), ::ProjectZ::Game1::LanguageManager->GetString(__S(216), __S(38), false, false));
        ::Microsoft::Xna::Framework::Vector2 teleTextSize = ::ProjectZ::InGame::Graphics::DrawHelper::MeasureString(teleString);
        ::Microsoft::Xna::Framework::Vector2 teleDrawPos = ::Microsoft::Xna::Framework::Vector2((static_cast<float>(::ProjectZ::Game1::WindowWidth) - (((teleTextSize).X + 6.0f) * this->get__scale())), (static_cast<float>(::ProjectZ::Game1::WindowHeight) - (16.0f * this->get__scale())));
        ::ProjectZ::InGame::Graphics::DrawHelper::DrawString_SpriteBatch_s_Vector2_Color_f_Vector2_f_SpriteEffects_f(spriteBatch, teleString, teleDrawPos, ::ProjectZ::InGame::Interface::InterfaceElement::MainTextColor, 0.0f, ::Microsoft::Xna::Framework::Vector2::get_Zero(), this->get__scale(), static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0), 0.0f);
    }
}

auto ::ProjectZ::InGame::Overlay::Sequences::MapOverlaySequence::get__scale() -> float {
    return ::ProjectZ::Game1::GameManager->InGameOverlay->get_Scale();
}

// ---- GameMenuPage.cs
auto ::ProjectZ::InGame::Pages::GameMenuPage::__ctor(int32_t width, int32_t height) -> ::ProjectZ::InGame::Pages::GameMenuPage* {
    this->::ProjectZ::InGame::Interface::InterfacePage::__ctor();
    ::ProjectZ::InGame::Interface::InterfaceListLayout* mainLayout = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t1->Size = ::Microsoft::Xna::Framework::Point(width, height)); (__t1->Selectable = true); return __t1; }());
    mainLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(([&]() -> ::ProjectZ::InGame::Interface::InterfaceLabel* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceLabel>())->__ctor_SpriteFont_s_Point_Point(::ProjectZ::InGame::Graphics::Resources::GameHeaderFont, __S(3143), ::Microsoft::Xna::Framework::Point(150, static_cast<int32_t>((static_cast<double>(height) * ::ProjectZ::InGame::Things::Values::MenuHeaderSize))), ::Microsoft::Xna::Framework::Point(0, 0)); (__t2->TextColor = ::ProjectZ::InGame::Interface::InterfaceElement::MainTextColor); return __t2; }())));
    ::ProjectZ::InGame::Interface::InterfaceListLayout* contentLayout = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t3 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t3->AutoSize = true); (__t3->Selectable = true); return __t3; }());
    contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(([&]() -> ::ProjectZ::InGame::Interface::InterfaceButton* { auto __t4 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceButton>())->__ctor_Point_Point_s_BFunction(::Microsoft::Xna::Framework::Point(150, 25), ::Microsoft::Xna::Framework::Point::get_Zero(), __S(3144), ::System::Delegate<void(::ProjectZ::InGame::Interface::InterfaceElement*)>::New({static_cast<::System::Object*>(this)}, [=, this](::ProjectZ::InGame::Interface::InterfaceElement* e) -> void
        {
            this->ClosePage();
            return;
        })); (__t4->Margin = ::Microsoft::Xna::Framework::Point(0, 2)); return __t4; }())));
    contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(([&]() -> ::ProjectZ::InGame::Interface::InterfaceButton* { auto __t6 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceButton>())->__ctor_Point_Point_s_BFunction(::Microsoft::Xna::Framework::Point(150, 25), ::Microsoft::Xna::Framework::Point::get_Zero(), __S(3145), ([&]() { auto __t5 = this; return ::System::Delegate<void(::ProjectZ::InGame::Interface::InterfaceElement*)>::Method((intptr_t)2299, __t5, [__t5](::ProjectZ::InGame::Interface::InterfaceElement* __a0) -> void { __t5->OnClickSaveContinue(__a0); }); }())); (__t6->Margin = ::Microsoft::Xna::Framework::Point(0, 2)); return __t6; }())));
    contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(([&]() -> ::ProjectZ::InGame::Interface::InterfaceButton* { auto __t8 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceButton>())->__ctor_Point_Point_s_BFunction(::Microsoft::Xna::Framework::Point(150, 25), ::Microsoft::Xna::Framework::Point::get_Zero(), __S(3146), ([&]() { auto __t7 = this; return ::System::Delegate<void(::ProjectZ::InGame::Interface::InterfaceElement*)>::Method((intptr_t)2300, __t7, [__t7](::ProjectZ::InGame::Interface::InterfaceElement* __a0) -> void { __t7->OnClickSettings(__a0); }); }())); (__t8->Margin = ::Microsoft::Xna::Framework::Point(0, 2)); return __t8; }())));
    contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(([&]() -> ::ProjectZ::InGame::Interface::InterfaceButton* { auto __t10 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceButton>())->__ctor_Point_Point_s_BFunction(::Microsoft::Xna::Framework::Point(150, 25), ::Microsoft::Xna::Framework::Point::get_Zero(), __S(3147), ([&]() { auto __t9 = this; return ::System::Delegate<void(::ProjectZ::InGame::Interface::InterfaceElement*)>::Method((intptr_t)2301, __t9, [__t9](::ProjectZ::InGame::Interface::InterfaceElement* __a0) -> void { __t9->OnClickBackToMenu(__a0); }); }())); (__t10->Margin = ::Microsoft::Xna::Framework::Point(0, 2)); return __t10; }())));
    contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(([&]() -> ::ProjectZ::InGame::Interface::InterfaceButton* { auto __t12 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceButton>())->__ctor_Point_Point_s_BFunction(::Microsoft::Xna::Framework::Point(150, 25), ::Microsoft::Xna::Framework::Point::get_Zero(), __S(3148), ([&]() { auto __t11 = this; return ::System::Delegate<void(::ProjectZ::InGame::Interface::InterfaceElement*)>::Method((intptr_t)2302, __t11, [__t11](::ProjectZ::InGame::Interface::InterfaceElement* __a0) -> void { __t11->OnClickExitGame(__a0); }); }())); (__t12->Margin = ::Microsoft::Xna::Framework::Point(0, 2)); return __t12; }())));
    mainLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(contentLayout));
    mainLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t13 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t13->Size = ::Microsoft::Xna::Framework::Point(width, static_cast<int32_t>((static_cast<double>(height) * ::ProjectZ::InGame::Things::Values::MenuFooterSize)))); return __t13; }())));
    (this->PageLayout = static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(mainLayout));
    this->PageLayout->Select(::ProjectZ::InGame::Interface::InterfaceElement_Directions::Top, false);
    return this;
}

auto ::ProjectZ::InGame::Pages::GameMenuPage::OnLoad(::System::Collections::Generic::Dictionary<::System::String*, ::System::Object*>* intent) -> void {
    ::ProjectZ::Game1::AudioManager->PauseMusic();
    this->PageLayout->Deselect(false);
    this->PageLayout->Select(::ProjectZ::InGame::Interface::InterfaceElement_Directions::Top, false);
}

auto ::ProjectZ::InGame::Pages::GameMenuPage::OnPop(::System::Collections::Generic::Dictionary<::System::String*, ::System::Object*>* intent) -> void {
    ::ProjectZ::Game1::AudioManager->ResumeMusic();
}

auto ::ProjectZ::InGame::Pages::GameMenuPage::Update(::ProjectZ::InGame::Controls::CButtons pressedButtons, ::Microsoft::Xna::Framework::GameTime* gameTime) -> void {
    this->::ProjectZ::InGame::Interface::InterfacePage::Update(pressedButtons, gameTime);
    if ((::ProjectZ::InGame::Controls::ControlHandler::ButtonPressed(::ProjectZ::InGame::Controls::CButtons::Start, false) || ::ProjectZ::InGame::Controls::ControlHandler::ButtonPressed(::ProjectZ::InGame::Controls::ControlHandler::CancelButton, false)))
    {
        this->ClosePage();
    }
}

auto ::ProjectZ::InGame::Pages::GameMenuPage::ClosePage() -> void {
    (::ProjectZ::InGame::Map::MapManager::ObjLink->DisableItems = true);
    (::ProjectZ::InGame::Map::MapManager::ObjLink->DisableItemCounter = 350.0f);
    ::ProjectZ::Game1::GameManager->InGameOverlay->CloseOverlay();
}

auto ::ProjectZ::InGame::Pages::GameMenuPage::OnClickSaveContinue(::ProjectZ::InGame::Interface::InterfaceElement* element) -> void {
    (::ProjectZ::InGame::Map::MapManager::ObjLink->DisableItems = true);
    (::ProjectZ::InGame::Map::MapManager::ObjLink->DisableItemCounter = 350.0f);
    ::ProjectZ::InGame::SaveLoad::SettingsSaveLoad::SaveSettings();
    ::ProjectZ::InGame::SaveLoad::SaveGameSaveLoad::SaveGame(::ProjectZ::Game1::GameManager, true);
    ::ProjectZ::InGame::SaveLoad::AchievementManager::Save();
    ::ProjectZ::Game1::GameManager->InGameOverlay->CloseOverlay();
}

auto ::ProjectZ::InGame::Pages::GameMenuPage::OnClickSettings(::ProjectZ::InGame::Interface::InterfaceElement* element) -> void {
    ::ProjectZ::Game1::UiPageManager->ChangePage_Type(::System::TypeOf<::ProjectZ::InGame::Pages::SettingsPage>());
}

auto ::ProjectZ::InGame::Pages::GameMenuPage::OnClickBackToMenu(::ProjectZ::InGame::Interface::InterfaceElement* element) -> void {
    ::ProjectZ::Game1::UiPageManager->ChangePage_Type(::System::TypeOf<::ProjectZ::InGame::Pages::QuitGamePage>());
}

auto ::ProjectZ::InGame::Pages::GameMenuPage::OnClickExitGame(::ProjectZ::InGame::Interface::InterfaceElement* element) -> void {
    (::ProjectZ::Game1::SaveAndExitGame = true);
    ::ProjectZ::Game1::UiPageManager->ChangePage_Type(::System::TypeOf<::ProjectZ::InGame::Pages::ExitGamePage>());
}

// ---- CheatsSettingsPage.cs
auto ::ProjectZ::InGame::Pages::CheatsSettingsPage::__ctor(int32_t width, int32_t height) -> ::ProjectZ::InGame::Pages::CheatsSettingsPage* {
    this->_tooltips = ::System::gc_new<::System::Collections::Generic::List<::System::String*>>();
    this->::ProjectZ::InGame::Interface::InterfacePage::__ctor();
    (this->EnableTooltips = true);
    int32_t buttonWidth = 320;
    int32_t buttonHeight = 14;
    (this->_cheatsOptionsList = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t1->Size = ::Microsoft::Xna::Framework::Point(width, (height - 12))); (__t1->Selectable = true); return __t1; }()));
    this->_cheatsOptionsList->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>((::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceLabel>())->__ctor_SpriteFont_s_Point_Point(::ProjectZ::InGame::Graphics::Resources::GameHeaderFont, __S(3285), ::Microsoft::Xna::Framework::Point(buttonWidth, static_cast<int32_t>((static_cast<double>(height) * ::ProjectZ::InGame::Things::Values::MenuHeaderSize))), ::Microsoft::Xna::Framework::Point(0, 0))));
    (this->_contentLayout = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t2->Size = ::Microsoft::Xna::Framework::Point(width, (static_cast<int32_t>((static_cast<double>(height) * ::ProjectZ::InGame::Things::Values::MenuContentSize)) - 12))); (__t2->Selectable = true); (__t2->ContentAlignment = ::ProjectZ::InGame::Interface::InterfaceElement_Gravities::Top); (__t2->Scrollable = false); return __t2; }()));
    (this->_toggleInvincibility = ([&]() { auto __t3 = ::Microsoft::Xna::Framework::Point(buttonWidth, buttonHeight); auto __t4 = ::Microsoft::Xna::Framework::Point(5, 2); auto __t5 = __S(3286); auto __t6 = ::ProjectZ::InGame::Things::GameSettings::ChInvincibility; auto __t7 = ::System::Delegate<void(bool)>::New({}, [=](bool newState) -> void
        {
            (::ProjectZ::InGame::Things::GameSettings::ChInvincibility = newState);
            return;
        }); auto __t8 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); auto __t9 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); return ::ProjectZ::InGame::Interface::InterfaceToggle::GetToggleButton(__t3, __t4, __t5, __t6, __t7, __t8, __t9); }()));
    this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_toggleInvincibility));
    this->_tooltips->Add(__S(3287));
    (this->_toggleInfiniteRupees = ([&]() { auto __t10 = ::Microsoft::Xna::Framework::Point(buttonWidth, buttonHeight); auto __t11 = ::Microsoft::Xna::Framework::Point(5, 2); auto __t12 = __S(3288); auto __t13 = ::ProjectZ::InGame::Things::GameSettings::ChInfinRupees; auto __t14 = ::System::Delegate<void(bool)>::New({}, [=](bool newState) -> void
        {
            (::ProjectZ::InGame::Things::GameSettings::ChInfinRupees = newState);
            return;
        }); auto __t15 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); auto __t16 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); return ::ProjectZ::InGame::Interface::InterfaceToggle::GetToggleButton(__t10, __t11, __t12, __t13, __t14, __t15, __t16); }()));
    this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_toggleInfiniteRupees));
    this->_tooltips->Add(__S(3289));
    (this->_toggleInfiniteMagicPowder = ([&]() { auto __t17 = ::Microsoft::Xna::Framework::Point(buttonWidth, buttonHeight); auto __t18 = ::Microsoft::Xna::Framework::Point(5, 2); auto __t19 = __S(3290); auto __t20 = ::ProjectZ::InGame::Things::GameSettings::ChInfinPowder; auto __t21 = ::System::Delegate<void(bool)>::New({}, [=](bool newState) -> void
        {
            (::ProjectZ::InGame::Things::GameSettings::ChInfinPowder = newState);
            return;
        }); auto __t22 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); auto __t23 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); return ::ProjectZ::InGame::Interface::InterfaceToggle::GetToggleButton(__t17, __t18, __t19, __t20, __t21, __t22, __t23); }()));
    this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_toggleInfiniteMagicPowder));
    this->_tooltips->Add(__S(3291));
    (this->_toggleInfiniteBombs = ([&]() { auto __t24 = ::Microsoft::Xna::Framework::Point(buttonWidth, buttonHeight); auto __t25 = ::Microsoft::Xna::Framework::Point(5, 2); auto __t26 = __S(3292); auto __t27 = ::ProjectZ::InGame::Things::GameSettings::ChInfinBombs; auto __t28 = ::System::Delegate<void(bool)>::New({}, [=](bool newState) -> void
        {
            (::ProjectZ::InGame::Things::GameSettings::ChInfinBombs = newState);
            return;
        }); auto __t29 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); auto __t30 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); return ::ProjectZ::InGame::Interface::InterfaceToggle::GetToggleButton(__t24, __t25, __t26, __t27, __t28, __t29, __t30); }()));
    this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_toggleInfiniteBombs));
    this->_tooltips->Add(__S(3293));
    (this->_toggleInfiniteArrows = ([&]() { auto __t31 = ::Microsoft::Xna::Framework::Point(buttonWidth, buttonHeight); auto __t32 = ::Microsoft::Xna::Framework::Point(5, 2); auto __t33 = __S(3294); auto __t34 = ::ProjectZ::InGame::Things::GameSettings::ChInfinArrows; auto __t35 = ::System::Delegate<void(bool)>::New({}, [=](bool newState) -> void
        {
            (::ProjectZ::InGame::Things::GameSettings::ChInfinArrows = newState);
            return;
        }); auto __t36 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); auto __t37 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); return ::ProjectZ::InGame::Interface::InterfaceToggle::GetToggleButton(__t31, __t32, __t33, __t34, __t35, __t36, __t37); }()));
    this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_toggleInfiniteArrows));
    this->_tooltips->Add(__S(3295));
    (this->_toggleDisableClipping = ::ProjectZ::InGame::Interface::InterfaceToggle::GetToggleButton(::Microsoft::Xna::Framework::Point(buttonWidth, buttonHeight), ::Microsoft::Xna::Framework::Point(5, 2), __S(3296), ::ProjectZ::InGame::Things::GameSettings::ChNoClipping, ::System::Delegate<void(bool)>::New({static_cast<::System::Object*>(this)}, [=, this](bool newState) -> void
        {
            this->ToggleNoClipping(newState);
            return;
        }), ::System::Nullable<::Microsoft::Xna::Framework::Color>(), ::System::Nullable<::Microsoft::Xna::Framework::Color>()));
    this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_toggleDisableClipping));
    this->_tooltips->Add(__S(3297));
    (this->_toggleOneHitKills = ([&]() { auto __t38 = ::Microsoft::Xna::Framework::Point(buttonWidth, buttonHeight); auto __t39 = ::Microsoft::Xna::Framework::Point(5, 2); auto __t40 = __S(3298); auto __t41 = ::ProjectZ::InGame::Things::GameSettings::ChOneHitKills; auto __t42 = ::System::Delegate<void(bool)>::New({}, [=](bool newState) -> void
        {
            (::ProjectZ::InGame::Things::GameSettings::ChOneHitKills = newState);
            return;
        }); auto __t43 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); auto __t44 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); return ::ProjectZ::InGame::Interface::InterfaceToggle::GetToggleButton(__t38, __t39, __t40, __t41, __t42, __t43, __t44); }()));
    this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_toggleOneHitKills));
    this->_tooltips->Add(__S(3299));
    (this->_toggleGiveAllItems = ::ProjectZ::InGame::Interface::InterfaceToggle::GetToggleButton(::Microsoft::Xna::Framework::Point(buttonWidth, buttonHeight), ::Microsoft::Xna::Framework::Point(5, 2), __S(3300), ::ProjectZ::InGame::Things::GameSettings::ChGiveAllItems, ::System::Delegate<void(bool)>::New({static_cast<::System::Object*>(this)}, [=, this](bool newState) -> void
        {
            this->ToggleGiveAllItems(newState);
            return;
        }), ::System::Nullable<::Microsoft::Xna::Framework::Color>(), ::System::Nullable<::Microsoft::Xna::Framework::Color>()));
    this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_toggleGiveAllItems));
    this->_tooltips->Add(__S(3301));
    (this->_bottomBar = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t45 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t45->Size = ::Microsoft::Xna::Framework::Point(width, static_cast<int32_t>((static_cast<double>(height) * ::ProjectZ::InGame::Things::Values::MenuFooterSize)))); (__t45->Selectable = true); (__t45->HorizontalMode = true); return __t45; }()));
    this->_bottomBar->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>((::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceButton>())->__ctor_Point_Point_s_BFunction(::Microsoft::Xna::Framework::Point(100, 18), ::Microsoft::Xna::Framework::Point(2, 4), __S(3197), ::System::Delegate<void(::ProjectZ::InGame::Interface::InterfaceElement*)>::New({}, [=](::ProjectZ::InGame::Interface::InterfaceElement* element) -> void
        {
            ::ProjectZ::Game1::UiPageManager->PopPage(static_cast<::System::Collections::Generic::Dictionary<::System::String*, ::System::Object*>*>(nullptr), ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::RightToLeft, ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::RightToLeft, false);
            return;
        }))));
    this->_cheatsOptionsList->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_contentLayout));
    this->_cheatsOptionsList->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_bottomBar));
    (this->PageLayout = static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_cheatsOptionsList));
    return this;
}

auto ::ProjectZ::InGame::Pages::CheatsSettingsPage::SetCheatInvincibility(bool state) -> void {
    this->_toggleInvincibility->get_Toggle()->SetValue(state);
}

auto ::ProjectZ::InGame::Pages::CheatsSettingsPage::SetCheatInfiniteRupees(bool state) -> void {
    this->_toggleInfiniteRupees->get_Toggle()->SetValue(state);
}

auto ::ProjectZ::InGame::Pages::CheatsSettingsPage::SetCheatInfinitePowder(bool state) -> void {
    this->_toggleInfiniteMagicPowder->get_Toggle()->SetValue(state);
}

auto ::ProjectZ::InGame::Pages::CheatsSettingsPage::SetCheatInfiniteBombs(bool state) -> void {
    this->_toggleInfiniteBombs->get_Toggle()->SetValue(state);
}

auto ::ProjectZ::InGame::Pages::CheatsSettingsPage::SetCheatInfiniteArrows(bool state) -> void {
    this->_toggleInfiniteArrows->get_Toggle()->SetValue(state);
}

auto ::ProjectZ::InGame::Pages::CheatsSettingsPage::SetCheatDisableClipping(bool state) -> void {
    this->_toggleDisableClipping->get_Toggle()->SetValue(state);
}

auto ::ProjectZ::InGame::Pages::CheatsSettingsPage::SetCheatOneHitKills(bool state) -> void {
    this->_toggleOneHitKills->get_Toggle()->SetValue(state);
}

auto ::ProjectZ::InGame::Pages::CheatsSettingsPage::SetCheatGiveAllItems(bool state) -> void {
    this->_toggleGiveAllItems->get_Toggle()->SetValue(state);
}

auto ::ProjectZ::InGame::Pages::CheatsSettingsPage::Update(::ProjectZ::InGame::Controls::CButtons pressedButtons, ::Microsoft::Xna::Framework::GameTime* gameTime) -> void {
    this->::ProjectZ::InGame::Interface::InterfacePage::Update(pressedButtons, gameTime);
    if (::ProjectZ::InGame::Controls::ControlHandler::ButtonPressed(::ProjectZ::InGame::Controls::ControlHandler::CancelButton, false))
    {
        ::ProjectZ::Game1::UiPageManager->PopPage(static_cast<::System::Collections::Generic::Dictionary<::System::String*, ::System::Object*>*>(nullptr), ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::RightToLeft, ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::RightToLeft, false);
    }
    if (::ProjectZ::InGame::Controls::ControlHandler::ButtonPressed(::ProjectZ::InGame::Controls::CButtons::Y, false))
    {
        (this->_showTooltip = (!this->_showTooltip));
        if (this->_showTooltip)
        {
            ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(34), true, 1.0f, 0.0f, false, 0.0f);
        }
    }
    else
    {
        if (::ProjectZ::InGame::Controls::ControlHandler::AnyButtonPressed())
        {
            (this->_showTooltip = false);
        }
    }
}

auto ::ProjectZ::InGame::Pages::CheatsSettingsPage::OnLoad(::System::Collections::Generic::Dictionary<::System::String*, ::System::Object*>* intent) -> void {
    this->_bottomBar->Deselect(false);
    this->_bottomBar->Select(::ProjectZ::InGame::Interface::InterfaceElement_Directions::Left, false);
    this->_bottomBar->Deselect(false);
    this->PageLayout->Deselect(false);
    this->PageLayout->Select(::ProjectZ::InGame::Interface::InterfaceElement_Directions::Top, false);
}

auto ::ProjectZ::InGame::Pages::CheatsSettingsPage::ToggleNoClipping(bool newState) -> void {
    (::ProjectZ::InGame::Things::GameSettings::ChNoClipping = newState);
    if (::ProjectZ::Game1::InProgress)
    {
        ::ProjectZ::InGame::GameSystems::CheatSystem::ToggleNoClipping();
    }
}

auto ::ProjectZ::InGame::Pages::CheatsSettingsPage::ToggleGiveAllItems(bool newState) -> void {
    (::ProjectZ::InGame::Things::GameSettings::ChGiveAllItems = newState);
    if (::ProjectZ::Game1::InProgress)
    {
        if (newState)
        {
            ::ProjectZ::InGame::GameSystems::CheatSystem::EnableGiveAllItems();
        }
        else
        {
            ::ProjectZ::InGame::GameSystems::CheatSystem::DisableGiveAllItems();
        }
    }
}

auto ::ProjectZ::InGame::Pages::CheatsSettingsPage::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch, ::Microsoft::Xna::Framework::Vector2 position, float height, float alpha) -> void {
    this->::ProjectZ::InGame::Interface::InterfacePage::Draw(spriteBatch, position, height, alpha);
    if (this->_showTooltip)
    {
        ::System::String* tooltipText = ::ProjectZ::InGame::Interface::PageTooltip::GetTooltipIndex(this->_cheatsOptionsList, this->_contentLayout, this->_tooltips);
        ::ProjectZ::InGame::Interface::PageTooltip::Draw(spriteBatch, tooltipText);
    }
}

// ---- AnimatorSaveLoad.cs
// [perf-update] Animator files are parsed once per (path, redux) and kept as
// templates; later loads copy the template instead of re-opening and
// re-parsing the file from the SD card. Each caller still gets its own
// Animator and Animation objects (game code mutates those, e.g.
// CurrentAnimation->LoopCount); only the Frame objects (never modified after
// loading) and the immutable strings are shared.
namespace {
struct AnimatorCacheEntry { ::ProjectZ::InGame::GameObjects::Base::Animator* tmpl = nullptr; };
std::unordered_map<std::u16string, AnimatorCacheEntry>& animatorCache() {
    static std::unordered_map<std::u16string, AnimatorCacheEntry> m;
    return m;
}
::ProjectZ::InGame::GameObjects::Base::Animator* cloneAnimatorTemplate(::ProjectZ::InGame::GameObjects::Base::Animator* t) {
    using namespace ::ProjectZ::InGame::GameObjects::Base;
    Animator* a = (::System::gc_alloc<Animator>())->__ctor();
    (a->SpritePath = t->SpritePath);
    (a->SprTexture = ::ProjectZ::InGame::Graphics::Resources::GetTexture(a->SpritePath));
    if ((static_cast<::System::Object*>(a->SprTexture) == static_cast<::System::Object*>(nullptr))) return nullptr;
    a->Animations->items.reserve(t->Animations->items.size());
    for (Animation* src : t->Animations->items) {
        Animation* d = ::System::gc_alloc<Animation>();
        d->Frames = ::System::cast<::System::Array<Frame*>>(src->Frames->Clone());
        d->Offset = src->Offset;
        d->Id = src->Id;
        d->NextAnimation = src->NextAnimation;
        d->AnimationLeft = src->AnimationLeft;
        d->AnimationRight = src->AnimationRight;
        d->AnimationTop = src->AnimationTop;
        d->AnimationBottom = src->AnimationBottom;
        d->AnimationWidth = src->AnimationWidth;
        d->AnimationHeight = src->AnimationHeight;
        d->LoopCount = src->LoopCount;
        a->AddAnimation(d);
    }
    return a;
}
} // namespace

auto ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(::System::String* animatorId, bool redux) -> ::ProjectZ::InGame::GameObjects::Base::Animator* {
    // [perf-update] Once an id resolved to a cached template, later calls skip
    // the path building and the mod-override existence probe.
    static std::unordered_map<std::u16string, ::ProjectZ::InGame::GameObjects::Base::Animator*> resolved;
    std::u16string idKey = animatorId ? animatorId->s : std::u16string();
    idKey.push_back(redux ? u'1' : u'0');
    if (auto it = resolved.find(idKey); it != resolved.end()) {
        ::System::gc::PerfScope __p(::System::gc::kPerfAnimClone);
        return cloneAnimatorTemplate(it->second);
    }
    ::System::String* usedPath = nullptr;
    auto load = [&]() -> ::ProjectZ::InGame::GameObjects::Base::Animator* {
    ::System::String* customAnimator = ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::get_PathAnimationMods(), ::System::String::Concat(animatorId, __S(3522)));
    if (::ProjectZ::InGame::Things::GameFS::Exists(customAnimator))
    {
        usedPath = customAnimator; return ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimatorFile(customAnimator, redux);
    }
    ::System::String* mainAnimator = ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::PathDataFolder, __S(368), ::System::String::Concat(animatorId, __S(3522)));
    usedPath = mainAnimator; return ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimatorFile(mainAnimator, redux);
    };
    ::ProjectZ::InGame::GameObjects::Base::Animator* result = load();
    if (animatorId && usedPath) {
        std::u16string fileKey = usedPath->s;
        fileKey.push_back(redux ? u'1' : u'0');
        auto hit = animatorCache().find(fileKey);
        if (hit != animatorCache().end() && hit->second.tmpl) resolved.emplace(std::move(idKey), hit->second.tmpl);
    }
    return result;
}

auto ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::AddReduxToFilename(::System::String* spritePath) -> ::System::String* {
    int32_t dot = spritePath->LastIndexOf((char16_t)46);
    return ((dot > 0) ? ::System::String::Concat(::System::String::Concat(spritePath->Substring(0, dot), __S(63)), spritePath->Substring(dot)) : ::System::String::Concat(spritePath, __S(63)));
}


auto ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimatorFile(::System::String* filePath, bool redux) -> ::ProjectZ::InGame::GameObjects::Base::Animator* {
    std::u16string cacheKey = filePath ? filePath->s : std::u16string();
    cacheKey.push_back(redux ? u'1' : u'0');
    auto& cache = animatorCache();
    auto hit = cache.find(cacheKey);
    if (hit != cache.end()) {
        if (!hit->second.tmpl) return nullptr;
        ::System::gc::PerfScope __p(::System::gc::kPerfAnimClone);
        return cloneAnimatorTemplate(hit->second.tmpl);
    }
    ::System::gc::PerfScope __p(::System::gc::kPerfAnimParse);
    auto parse = [&]() -> ::ProjectZ::InGame::GameObjects::Base::Animator* {
        // [perf-update] The stock animation files come from cache/animations.pak
        // when it is installed (same bytes, no SD open); otherwise from the file.
        std::vector<uint8_t> aniBytes;
        bool aniFromPack = filePath != nullptr && ::anipack::read(filePath->s, aniBytes);
        if (!aniFromPack && (!::ProjectZ::InGame::Things::GameFS::Exists(::ProjectZ::InGame::Things::GameFS::ToAssetPath(filePath))))
        {
            return static_cast<::ProjectZ::InGame::GameObjects::Base::Animator*>(nullptr);
        }
        ::System::IO::Stream* stream = aniFromPack ? static_cast<::System::IO::Stream*>(::System::gc_new<::System::IO::MemoryStream>(std::move(aniBytes))) : ::ProjectZ::InGame::Things::GameFS::OpenRead(::ProjectZ::InGame::Things::GameFS::ToAssetPath(filePath));
        ::System::Finally __dispose_stream([&]{ if (stream) stream->Dispose(); });
        ::System::IO::StreamReader* reader = ::System::gc_new<::System::IO::StreamReader>(stream);
        ::System::Finally __dispose_reader([&]{ if (reader) reader->Dispose(); });
        ::ProjectZ::InGame::GameObjects::Base::Animator* animator = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Animator>())->__ctor();
        ::System::String* version = reader->ReadLine();
        ::System::String* spritePath = reader->ReadLine();
        if (::System::String::IsNullOrWhiteSpace(spritePath))
        {
            return static_cast<::ProjectZ::InGame::GameObjects::Base::Animator*>(nullptr);
        }
        if (redux)
        {
            (spritePath = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::AddReduxToFilename(spritePath));
        }
        (animator->SpritePath = spritePath);
        (animator->SprTexture = ::ProjectZ::InGame::Graphics::Resources::GetTexture(animator->SpritePath));
        if ((static_cast<::System::Object*>(animator->SprTexture) == static_cast<::System::Object*>(nullptr)))
        {
            return static_cast<::ProjectZ::InGame::GameObjects::Base::Animator*>(nullptr);
        }
        while ((!reader->get_EndOfStream()))
        {
            ::System::String* line = reader->ReadLine();
            if (::System::String::IsNullOrWhiteSpace(line))
            {
                continue;
            }
            ::System::Array<::System::String*>* s = line->Split((char16_t)59, static_cast<::System::StringSplitOptions>(0));
            if ((s->get_Length() < 16))
            {
                continue;
            }
            int32_t pos = 0;
            ::System::String* animationId = ([&]() -> ::System::String* { auto __t1 = s->at(pos); return __t1 != nullptr ? (::System::String*)__t1 : __S(0); }())->ToLowerInvariant();
            if (::System::String::IsNullOrEmpty(animationId))
            {
                continue;
            }
            ::ProjectZ::InGame::GameObjects::Base::Animation* animation = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Animation* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Animation>())->__ctor(animationId); (__t2->NextAnimation = ([&]() -> ::System::String* { auto __t3 = s->at((++pos)); return __t3 != nullptr ? (::System::String*)__t3 : __S(0); }())->ToLowerInvariant()); (__t2->LoopCount = ::System::Convert::ToInt32(s->at((++pos)))); return __t2; }());
            ((animation->Offset).X = ::System::Convert::ToInt32(s->at((++pos))));
            ((animation->Offset).Y = ::System::Convert::ToInt32(s->at((++pos))));
            int32_t frames = ::System::Convert::ToInt32(s->at((++pos)));
            if ((frames < 0))
            {
                (frames = 0);
            }
            (animation->Frames = ::System::Array<::ProjectZ::InGame::GameObjects::Base::Frame*>::New(frames));
            animator->AddAnimation(animation);
            {
                int32_t i = 0;
                for (; (i < frames); (i++))
                {
                    ::ProjectZ::InGame::GameObjects::Base::Frame* frame = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Frame* { auto __t4 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Frame>())->__ctor(); __t4->set_FrameTime(::System::Convert::ToInt32(s->at((++pos)))); (__t4->SourceRectangle = ([&]() { auto __t5 = ::System::Convert::ToInt32(s->at((++pos))); auto __t6 = ::System::Convert::ToInt32(s->at((++pos))); auto __t7 = ::System::Convert::ToInt32(s->at((++pos))); auto __t8 = ::System::Convert::ToInt32(s->at((++pos))); return ::Microsoft::Xna::Framework::Rectangle(__t5, __t6, __t7, __t8); }())); (__t4->Offset = ([&]() { auto __t9 = ::System::Convert::ToInt32(s->at((++pos))); auto __t10 = ::System::Convert::ToInt32(s->at((++pos))); return ::Microsoft::Xna::Framework::Point(__t9, __t10); }())); (__t4->CollisionRectangle = ([&]() { auto __t11 = ::System::Convert::ToInt32(s->at((++pos))); auto __t12 = ::System::Convert::ToInt32(s->at((++pos))); auto __t13 = ::System::Convert::ToInt32(s->at((++pos))); auto __t14 = ::System::Convert::ToInt32(s->at((++pos))); return ::Microsoft::Xna::Framework::Rectangle(__t11, __t12, __t13, __t14); }())); (__t4->MirroredV = ::System::Convert::ToBoolean(s->at((++pos)))); (__t4->MirroredH = ::System::Convert::ToBoolean(s->at((++pos)))); return __t4; }());
                    animator->SetFrameAt_s_i_Frame(animationId, i, frame);
                }
            }
        }
        return animator;
    };
    ::ProjectZ::InGame::GameObjects::Base::Animator* parsed = parse();
    if (!parsed) {
        // Missing file: remember the miss. An empty sprite path or a missing
        // texture is not cached (the texture may be loaded later).
        if (!filePath || !::ProjectZ::InGame::Things::GameFS::Exists(::ProjectZ::InGame::Things::GameFS::ToAssetPath(filePath))) cache.emplace(cacheKey, AnimatorCacheEntry{});
        return nullptr;
    }
    ::System::gc::pin(static_cast<::System::Object*>(parsed));
    cache.emplace(cacheKey, AnimatorCacheEntry{parsed});
    return cloneAnimatorTemplate(parsed);
}

// ---- SaveGameSaveLoad.cs
auto ::ProjectZ::InGame::SaveLoad::SaveGameSaveLoad::SaveExists(int32_t slot) -> bool {
    return (::ProjectZ::InGame::SaveLoad::SaveManager::FileExists(::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::get_PathSaveFolder(), ::System::String::Concat(::ProjectZ::InGame::SaveLoad::SaveGameSaveLoad::SaveFileName, ::System::ToStr(slot)))) && ::ProjectZ::InGame::SaveLoad::SaveManager::FileExists(::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::get_PathSaveFolder(), ::System::String::Concat(::ProjectZ::InGame::SaveLoad::SaveGameSaveLoad::SaveFileNameGame, ::System::ToStr(slot)))));
}

auto ::ProjectZ::InGame::SaveLoad::SaveGameSaveLoad::CopySaveFile_i_i(int32_t from, int32_t to) -> bool {
    bool success = (::ProjectZ::InGame::SaveLoad::SaveGameSaveLoad::CopySaveFile_s_s(::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::get_PathSaveFolder(), ::System::String::Concat(::ProjectZ::InGame::SaveLoad::SaveGameSaveLoad::SaveFileName, ::System::ToStr(from))), ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::get_PathSaveFolder(), ::System::String::Concat(::ProjectZ::InGame::SaveLoad::SaveGameSaveLoad::SaveFileName, ::System::ToStr(to)))) && ::ProjectZ::InGame::SaveLoad::SaveGameSaveLoad::CopySaveFile_s_s(::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::get_PathSaveFolder(), ::System::String::Concat(::ProjectZ::InGame::SaveLoad::SaveGameSaveLoad::SaveFileNameGame, ::System::ToStr(from))), ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::get_PathSaveFolder(), ::System::String::Concat(::ProjectZ::InGame::SaveLoad::SaveGameSaveLoad::SaveFileNameGame, ::System::ToStr(to)))));
    if (success)
    {
        ::ProjectZ::InGame::SaveLoad::SaveGameSaveLoad::MirrorPairToShared(to);
    }
    return success;
}

auto ::ProjectZ::InGame::SaveLoad::SaveGameSaveLoad::CopySaveFile_s_s(::System::String* fromFile, ::System::String* toFile) -> bool {
    if ((!::System::IO::File::Exists(fromFile)))
    {
        return false;
    }
    ::System::String* fromFull = ::System::IO::Path::GetFullPath(fromFile);
    ::System::String* toFull = ::System::IO::Path::GetFullPath(toFile);
    if (::System::String::Equals(fromFull, toFull, static_cast<::System::StringComparison>(5)))
    {
        return false;
    }
    ::System::String* dir = ::System::IO::Path::GetDirectoryName(toFull);
    if ((!::System::String::IsNullOrEmpty(dir)))
    {
        ::System::IO::Directory::CreateDirectory(dir);
    }
    ::System::String* temp = ::System::String::Concat(toFull, __S(3517));
    ::System::IO::File::Copy(fromFull, temp, true);
    if (::System::IO::File::Exists(toFull))
    {
        ::System::IO::File::Delete(toFull);
    }
    ::System::IO::File::Move(temp, toFull);
    return true;
}

auto ::ProjectZ::InGame::SaveLoad::SaveGameSaveLoad::DeleteSaveFile_i(int32_t slot) -> bool {
    bool success = (::ProjectZ::InGame::SaveLoad::SaveGameSaveLoad::DeleteSaveFile_s(::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::get_PathSaveFolder(), ::System::String::Concat(::ProjectZ::InGame::SaveLoad::SaveGameSaveLoad::SaveFileName, ::System::ToStr(slot)))) && ::ProjectZ::InGame::SaveLoad::SaveGameSaveLoad::DeleteSaveFile_s(::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::get_PathSaveFolder(), ::System::String::Concat(::ProjectZ::InGame::SaveLoad::SaveGameSaveLoad::SaveFileNameGame, ::System::ToStr(slot)))));
    if (success)
    {
        ::ProjectZ::InGame::SaveLoad::SaveGameSaveLoad::MirrorDeleteToShared(slot);
    }
    return success;
}

auto ::ProjectZ::InGame::SaveLoad::SaveGameSaveLoad::DeleteSaveFile_s(::System::String* filePath) -> bool {
    {
        try
        {
            if (::System::IO::File::Exists(filePath))
            {
                ::System::IO::File::Delete(filePath);
            }
            return true;
        }
        catch (...)
        {
            {
                return false;
            }
        }
    }
}

auto ::ProjectZ::InGame::SaveLoad::SaveGameSaveLoad::SaveGame(::ProjectZ::InGame::Things::GameManager* gameManager, bool showIcon) -> void {
    ::System::IO::Directory::CreateDirectory(::ProjectZ::InGame::Things::Values::get_PathSaveFolder());
    ::System::String* saveFilePath = ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::get_PathSaveFolder(), ::System::String::Concat(::ProjectZ::InGame::SaveLoad::SaveGameSaveLoad::SaveFileNameGame, ::System::ToStr(gameManager->SaveSlot)));
    gameManager->SaveManager->Save_s_i(saveFilePath, ::ProjectZ::InGame::Things::Values::SaveRetries);
    if ((static_cast<::System::Object*>(::ProjectZ::InGame::SaveLoad::SaveGameSaveLoad::playerSaveState) == static_cast<::System::Object*>(nullptr)))
    {
        ::ProjectZ::InGame::SaveLoad::SaveGameSaveLoad::FillSaveState_SaveManagerR_GameManager(::ProjectZ::InGame::SaveLoad::SaveGameSaveLoad::playerSaveState, gameManager);
    }
    { auto __t1 = ::ProjectZ::InGame::SaveLoad::SaveGameSaveLoad::playerSaveState; if (__t1 != nullptr) { __t1->Save_s_i(::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::get_PathSaveFolder(), ::System::String::Concat(::ProjectZ::InGame::SaveLoad::SaveGameSaveLoad::SaveFileName, ::System::ToStr(gameManager->SaveSlot))), ::ProjectZ::InGame::Things::Values::SaveRetries); } };
    (::ProjectZ::InGame::SaveLoad::SaveGameSaveLoad::playerSaveState = static_cast<::ProjectZ::InGame::SaveLoad::SaveManager*>(nullptr));
    ::ProjectZ::InGame::SaveLoad::SaveGameSaveLoad::MirrorPairToShared(gameManager->SaveSlot);
    if (showIcon)
    {
        ::ProjectZ::Game1::GameManager->InGameOverlay->InGameHud->ShowSaveIcon();
    }
}

auto ::ProjectZ::InGame::SaveLoad::SaveGameSaveLoad::FillSaveState_GameManager(::ProjectZ::InGame::Things::GameManager* gameManager) -> void {
    ::ProjectZ::InGame::SaveLoad::SaveGameSaveLoad::FillSaveState_SaveManagerR_GameManager(::ProjectZ::InGame::SaveLoad::SaveGameSaveLoad::playerSaveState, gameManager);
}

auto ::ProjectZ::InGame::SaveLoad::SaveGameSaveLoad::ClearSaveState() -> void {
    (::ProjectZ::InGame::SaveLoad::SaveGameSaveLoad::playerSaveState = static_cast<::ProjectZ::InGame::SaveLoad::SaveManager*>(nullptr));
}

auto ::ProjectZ::InGame::SaveLoad::SaveGameSaveLoad::FillSaveState_SaveManagerR_GameManager(::ProjectZ::InGame::SaveLoad::SaveManager*& sm, ::ProjectZ::InGame::Things::GameManager* gm) -> void {
    std::function<::System::Array<::System::String*>*(::System::String*)> TierGroup;
    ::System::Array<::System::String*>* equipTypes = ::System::Array<::System::String*>::Of({__S(406), __S(407), __S(80), __S(81), __S(408), __S(409), __S(410), __S(411), __S(412), __S(413), __S(414), __S(415), __S(111), __S(79), __S(85), __S(83), __S(114)});
    TierGroup = [&](::System::String* name) -> ::System::Array<::System::String*>*
    {
        return ([&]() -> ::System::Array<::System::String*>* {  auto __t1 = name; { ::System::String* n{}; if ((((n = __t1), true)) && (n->StartsWith(__S(3158)))) return ::System::Array<::System::String*>::Of({__S(406), __S(407)}); } { ::System::String* n{}; if ((((n = __t1), true)) && (n->EndsWith(__S(3573)))) return ::System::Array<::System::String*>::Of({__S(80), __S(81)}); } { ::System::String* n{}; if ((((n = __t1), true)) && (n->StartsWith(__S(3574)))) return ::System::Array<::System::String*>::Of({__S(409), __S(410)}); } {  if (true) return static_cast<::System::Array<::System::String*>*>(nullptr); } return ::System::switch_fail<::System::Array<::System::String*>*>(); }());
    };
    (sm = (::System::gc_alloc<::ProjectZ::InGame::SaveLoad::SaveManager>())->__ctor());
    sm->SetString(__S(72), gm->RealSaveName);
    sm->SetBool(__S(3575), gm->ThiefState);
    sm->SetInt(__S(3576), gm->MaxHearts);
    sm->SetInt(__S(3577), gm->DeathCount);
    sm->SetInt(__S(3578), gm->KillCount);
    sm->SetInt(__S(3579), gm->CurrentHealth);
    sm->SetInt(__S(554), gm->CloakType);
    sm->SetInt(__S(467), gm->SelectedOcarinaSong);
    sm->SetInt(__S(3580), gm->GuardianAcornCount);
    sm->SetInt(__S(3581), gm->PieceOfPowerCount);
    sm->SetFloat(__S(3582), (gm->TotalPlaytime + gm->CurrentSessionPlaytime));
    sm->SetBool(__S(3583), gm->GameCleared);
    sm->SetBool(__S(3584), gm->DebugMode);
    sm->SetString(__S(463), ::ProjectZ::InGame::Map::MapManager::ObjLink->SaveMap);
    sm->SetInt(__S(91), static_cast<int32_t>((::ProjectZ::InGame::Map::MapManager::ObjLink->SavePosition).X));
    sm->SetInt(__S(92), static_cast<int32_t>((::ProjectZ::InGame::Map::MapManager::ObjLink->SavePosition).Y));
    sm->SetInt(__S(3585), ::ProjectZ::InGame::Map::MapManager::ObjLink->SaveDirection);
    ::ProjectZ::InGame::Things::GameItemCollected* rubyObject = gm->GetItem(__S(77));
    if ((static_cast<::System::Object*>(rubyObject) != static_cast<::System::Object*>(nullptr)))
    {
        sm->SetInt(__S(3586), rubyObject->Count);
    }
    if (!::System::nullable_eq(gm->PlayerMapPosition, ::System::Nullable<::Microsoft::Xna::Framework::Point>{}))
    {
        sm->SetInt(__S(3587), ((gm->PlayerMapPosition).get_Value()).X);
        sm->SetInt(__S(3588), ((gm->PlayerMapPosition).get_Value()).Y);
    }
    ::System::String* dsKeys = __S(0);
    for (::System::String* strKey : ::System::iter(*(gm->DungeonMaps->get_Keys())))
    {
        (dsKeys = ::System::String::Concat(dsKeys, ::System::String::Concat(strKey, __S(2706))));
    }
    sm->SetString(__S(3589), dsKeys);
    for (::System::Collections::Generic::KeyValuePair<::System::String*, ::ProjectZ::InGame::Things::GameManager_MiniMap*> miniMap : ::System::iter(*(gm->DungeonMaps)))
    {
        {
            int32_t y = 0;
            for (; (y < (miniMap).get_Value()->Tiles->GetLength(1)); (y++))
            {
                ::System::String* strLine = __S(0);
                {
                    int32_t x = 0;
                    for (; (x < (miniMap).get_Value()->Tiles->GetLength(0)); (x++))
                    {
                        (strLine = ::System::String::Concat(strLine, ::System::String::Concat((((miniMap).get_Value()->Tiles->at(x, y)).DiscoveryState ? __S(73) : __S(7)), __S(2706))));
                    }
                }
                sm->SetString(::System::String::Concat(::System::String::Concat((miniMap).get_Key(), __S(3590)), ::System::ToStr(y)), strLine);
            }
        }
    }
    {
        int32_t i = 0;
        for (; (i < gm->Equipment->get_Length()); (i++))
        {
            ::System::String* strItem = __S(0);
            if ((static_cast<::System::Object*>(gm->Equipment->at(i)) != static_cast<::System::Object*>(nullptr)))
            {
                (strItem = ::System::String::Concat(strItem, ::System::String::Concat(::System::String::Concat(gm->Equipment->at(i)->Name, __S(3167)), ::System::ToStr(gm->Equipment->at(i)->Count))));
            }
            ::System::String* name = ([&]() -> ::System::String* { auto __t2 = ([&]() -> ::System::String* { auto __t3 = gm->Equipment->at(i); return __t3 != nullptr ? (::System::String*)__t3->Name : static_cast<::System::String*>(nullptr); }()); return __t2 != nullptr ? (::System::String*)__t2 : __S(0); }());
            if ((::ProjectZ::InGame::Things::GameSettings::ChGiveAllItems && ::System::Linq::Enumerable::Contains<::System::String*>(static_cast<::System::Collections::Generic::IEnumerable<::System::String*>*>(equipTypes), name)))
            {
                ::System::Array<::System::String*>* tiers = TierGroup(name);
                if ((static_cast<::System::Object*>(tiers) != static_cast<::System::Object*>(nullptr)))
                {
                    ::System::String* owned = static_cast<::System::String*>(nullptr);
                    for (::System::String* tier : ::System::iter(*(tiers)))
                    {
                        if (::System::String::op_Equality(gm->SaveManager->GetString_s(::System::String::Concat(__S(430), tier)), __S(73)))
                        {
                            (owned = tier);
                        }
                    }
                    sm->SetString(::System::String::Concat(__S(470), ::System::ToStr(i)), (!::System::String::op_Equality(owned, static_cast<::System::String*>(nullptr)) ? ::System::String::Concat(owned, __S(3591)) : __S(0)));
                }
                else
                {
                    bool skip = !::System::String::op_Equality(gm->SaveManager->GetString_s(::System::String::Concat(__S(430), name)), __S(73));
                    sm->SetString(::System::String::Concat(__S(470), ::System::ToStr(i)), (skip ? __S(0) : strItem));
                }
            }
            else
            {
                sm->SetString(::System::String::Concat(__S(470), ::System::ToStr(i)), strItem);
            }
        }
    }
    int32_t objIndex = 0;
    {
        int32_t i = 0;
        for (; (i < gm->CollectedItems->get_Count()); (i++))
        {
            ::System::String* name = gm->CollectedItems->get_Item(i)->Name;
            if (((::ProjectZ::InGame::Things::GameSettings::ChGiveAllItems && ::System::Linq::Enumerable::Contains<::System::String*>(static_cast<::System::Collections::Generic::IEnumerable<::System::String*>*>(equipTypes), name)) && !::System::String::op_Equality(gm->SaveManager->GetString_s(::System::String::Concat(__S(430), name)), __S(73))))
            {
                continue;
            }
            ::System::String* strItem = ::System::String::Concat(::System::String::Concat(name, __S(3167)), ::System::ToStr(gm->CollectedItems->get_Item(i)->Count));
            if (!::System::String::op_Equality(gm->CollectedItems->get_Item(i)->LocationBounding, static_cast<::System::String*>(nullptr)))
            {
                (strItem = ::System::String::Concat(strItem, ::System::String::Concat(__S(3167), gm->CollectedItems->get_Item(i)->LocationBounding)));
            }
            sm->SetString(::System::String::Concat(__S(471), ::System::ToStr(objIndex)), strItem);
            (objIndex++);
        }
    }
    ::System::Array<int32_t>* values = ::System::Array<int32_t>::New(8);
    if ((static_cast<::System::Object*>(gm->MapVisibility) != static_cast<::System::Object*>(nullptr)))
    {
        {
            int32_t y = 0;
            for (; (y < 16); (y++))
            {
                int32_t index_ = (y / 2);
                {
                    int32_t x = 0;
                    for (; (x < 16); (x++))
                    {
                        (values->at(index_) = ((values->at(index_) << 1) | (gm->MapVisibility->at(x, y) ? 1 : 0)));
                    }
                }
            }
        }
    }
    {
        int32_t i = 0;
        for (; (i < values->get_Length()); (i++))
        {
            sm->SetInt(::System::String::Concat(__S(201), ::System::ToStr(i)), values->at(i));
        }
    }
}

auto ::ProjectZ::InGame::SaveLoad::SaveGameSaveLoad::LoadSaveFile(::ProjectZ::InGame::Things::GameManager* gm, int32_t slot) -> void {
    if ((!gm->SaveManager->LoadFile(::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::get_PathSaveFolder(), ::System::String::Concat(::ProjectZ::InGame::SaveLoad::SaveGameSaveLoad::SaveFileNameGame, ::System::ToStr(slot))))))
    {
        return;
    }
    ::ProjectZ::InGame::SaveLoad::SaveManager* sm = (::System::gc_alloc<::ProjectZ::InGame::SaveLoad::SaveManager>())->__ctor();
    (gm->SaveSlot = slot);
    (gm->Equipment = ::System::Array<::ProjectZ::InGame::Things::GameItemCollected*>::New(12));
    gm->CollectedItems->Clear();
    (gm->DungeonMaps = ::System::gc_new<::System::Collections::Generic::Dictionary<::System::String*, ::ProjectZ::InGame::Things::GameManager_MiniMap*>>());
    if ((!sm->LoadFile(::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::get_PathSaveFolder(), ::System::String::Concat(::ProjectZ::InGame::SaveLoad::SaveGameSaveLoad::SaveFileName, ::System::ToStr(slot))))))
    {
        return;
    }
    gm->set_SaveName(sm->GetString_s(__S(72)));
    (gm->ThiefState = sm->GetBool(__S(3575), false));
    (gm->MaxHearts = sm->GetInt_s(__S(3576)));
    (gm->CurrentHealth = sm->GetInt_s(__S(3579)));
    (gm->CloakType = sm->GetInt_s_i(__S(554), 0));
    (gm->SelectedOcarinaSong = sm->GetInt_s_i(__S(467), -1));
    (gm->GuardianAcornCount = sm->GetInt_s_i(__S(3580), 0));
    (gm->PieceOfPowerCount = sm->GetInt_s_i(__S(3581), 0));
    (gm->DeathCount = sm->GetInt_s_i(__S(3577), 0));
    (gm->KillCount = sm->GetInt_s_i(__S(3578), 0));
    (gm->TotalPlaytime = sm->GetFloat_s_f(__S(3582), 0.0f));
    (gm->GameCleared = sm->GetBool(__S(3583), false));
    (gm->CurrentSessionPlaytime = 0.0f);
    (gm->DebugMode = sm->GetBool(__S(3584), false));
    if (sm->ContainsValue(__S(3587)))
    {
        (gm->PlayerMapPosition = ::System::Nullable<::Microsoft::Xna::Framework::Point>((::Microsoft::Xna::Framework::Point)(::Microsoft::Xna::Framework::Point(sm->GetInt_s(__S(3587)), sm->GetInt_s(__S(3588))))));
    }
    else
    {
        (gm->PlayerMapPosition = ::System::Nullable<::Microsoft::Xna::Framework::Point>{});
    }
    ::System::String* strDungeonKeys = sm->GetString_s(__S(3589));
    if ((!::System::String::IsNullOrEmpty(strDungeonKeys)))
    {
        ::System::Array<::System::String*>* keys = strDungeonKeys->Split((char16_t)44, static_cast<::System::StringSplitOptions>(0));
        {
            int32_t i = 0;
            for (; (i < (keys->get_Length() - 1)); (i++))
            {
                gm->LoadMiniMap(keys->at(i));
                ::ProjectZ::InGame::Things::GameManager_MiniMap* map{};
                if ((!gm->DungeonMaps->TryGetValue(keys->at(i), map)))
                {
                    continue;
                }
                int32_t width = map->Tiles->GetLength(0);
                int32_t height = map->Tiles->GetLength(1);
                {
                    int32_t y = 0;
                    for (; (y < height); (y++))
                    {
                        ::System::String* line = sm->GetString_s(::System::String::Concat(::System::String::Concat(keys->at(i), __S(3590)), ::System::ToStr(y)));
                        if (::System::String::op_Equality(line, static_cast<::System::String*>(nullptr)))
                        {
                            continue;
                        }
                        ::System::Array<::System::String*>* splitLine = line->Split((char16_t)44, static_cast<::System::StringSplitOptions>(0));
                        if (((splitLine->get_Length() - 1) != width))
                        {
                            continue;
                        }
                        {
                            int32_t x = 0;
                            for (; (x < width); (x++))
                            {
                                ((map->Tiles->at(x, y)).DiscoveryState = ::System::String::op_Equality(splitLine->at(x), __S(73)));
                            }
                        }
                    }
                }
            }
        }
    }
    {
        int32_t i = 0;
        for (; (i < gm->Equipment->get_Length()); (i++))
        {
            ::System::String* strItem = sm->GetString_s(::System::String::Concat(__S(470), ::System::ToStr(i)));
            if ((!::System::String::IsNullOrEmpty(strItem)))
            {
                gm->CollectItem(::ProjectZ::InGame::SaveLoad::SaveGameSaveLoad::GetGameItem(strItem), i, true, true);
            }
            else
            {
                (gm->Equipment->at(i) = static_cast<::ProjectZ::InGame::Things::GameItemCollected*>(nullptr));
            }
        }
    }
    ::System::String* strObject = static_cast<::System::String*>(nullptr);
    int32_t counter = 0;
    while (!::System::String::op_Equality((strObject = sm->GetString_s(::System::String::Concat(__S(471), ::System::ToStr(counter)))), static_cast<::System::String*>(nullptr)))
    {
        gm->CollectItem(::ProjectZ::InGame::SaveLoad::SaveGameSaveLoad::GetGameItem(strObject), -1, true, true);
        (counter++);
    }
    (gm->MapVisibility = ::System::Array2<bool>::New(16, 16));
    ::System::Array<int32_t>* values = ::System::Array<int32_t>::New(8);
    {
        int32_t i = 0;
        for (; (i < values->get_Length()); (i++))
        {
            (values->at(i) = sm->GetInt_s(::System::String::Concat(__S(201), ::System::ToStr(i))));
        }
    }
    {
        int32_t y = 0;
        for (; (y < 16); (y++))
        {
            int32_t index_ = (y / 2);
            {
                int32_t x = 0;
                for (; (x < 16); (x++))
                {
                    (gm->MapVisibility->at(x, y) = ((static_cast<int64_t>(values->at(index_)) & ((int64_t)2147483648LL)) != ((int64_t)0LL)));
                    (values->at(index_) = (values->at(index_) << 1));
                }
            }
        }
    }
    (gm->LoadedMap = sm->GetString_s(__S(463)));
    (gm->SavePositionX = sm->GetInt_s(__S(91)));
    (gm->SavePositionY = sm->GetInt_s(__S(92)));
    (gm->SaveDirection = sm->GetInt_s(__S(3585)));
    if (::System::String::IsNullOrEmpty(gm->LoadedMap))
    {
        (gm->LoadedMap = __S(2663));
        (gm->SavePositionX = 424);
        (gm->SavePositionY = 1370);
        (gm->SaveDirection = 3);
    }
}

auto ::ProjectZ::InGame::SaveLoad::SaveGameSaveLoad::GetGameItem(::System::String* strItem) -> ::ProjectZ::InGame::Things::GameItemCollected* {
    ::System::Array<::System::String*>* strSplit = strItem->Split((char16_t)58, static_cast<::System::StringSplitOptions>(0));
    if ((strSplit->get_Length() < 2))
    {
        return (::System::gc_alloc<::ProjectZ::InGame::Things::GameItemCollected>())->__ctor(((strSplit->get_Length() > 0) ? strSplit->at(0) : __S(0)));
    }
    ::ProjectZ::InGame::Things::GameItemCollected* item = (::System::gc_alloc<::ProjectZ::InGame::Things::GameItemCollected>())->__ctor(strSplit->at(0));
    int16_t count{};
    if (::System::Prim<int16_t>::TryParse(strSplit->at(1), count))
    {
        (item->Count = static_cast<int32_t>(count));
    }
    if ((strSplit->get_Length() > 2))
    {
        (item->LocationBounding = strSplit->at(2));
    }
    return item;
}

auto ::ProjectZ::InGame::SaveLoad::SaveGameSaveLoad::MirrorPairToShared(int32_t slot) -> void {
    ::ProjectZ::ISharedSaveService* sharedSaves = ::ProjectZ::Game1::get_SharedSaveService();
    if ((((!::ProjectZ::InGame::Things::GameSettings::SharedStorage) || (!sharedSaves->get_IsSupported())) || (!sharedSaves->get_HasAccess())))
    {
        return;
    }
    {
        try
        {
            ::System::String* sharedDir = sharedSaves->get_SharedSaveDirectory();
            sharedSaves->EnsureDirectory(sharedDir);
            ::System::String* scopedSave = ::System::IO::Path::Combine(::ProjectZ::Game1::get_UserDataPaths()->get_SaveDirectory(), ::System::String::Concat(::ProjectZ::InGame::SaveLoad::SaveGameSaveLoad::SaveFileName, ::System::ToStr(slot)));
            ::System::String* scopedSaveGame = ::System::IO::Path::Combine(::ProjectZ::Game1::get_UserDataPaths()->get_SaveDirectory(), ::System::String::Concat(::ProjectZ::InGame::SaveLoad::SaveGameSaveLoad::SaveFileNameGame, ::System::ToStr(slot)));
            ::System::String* sharedSave = ::System::IO::Path::Combine(sharedDir, ::System::String::Concat(::ProjectZ::InGame::SaveLoad::SaveGameSaveLoad::SaveFileName, ::System::ToStr(slot)));
            ::System::String* sharedSaveGame = ::System::IO::Path::Combine(sharedDir, ::System::String::Concat(::ProjectZ::InGame::SaveLoad::SaveGameSaveLoad::SaveFileNameGame, ::System::ToStr(slot)));
            if (sharedSaves->FileExists(scopedSave))
            {
                sharedSaves->CopyFile(scopedSave, sharedSave);
            }
            if (sharedSaves->FileExists(scopedSaveGame))
            {
                sharedSaves->CopyFile(scopedSaveGame, sharedSaveGame);
            }
        }
        catch (...)
        {
            {
            }
        }
    }
}

auto ::ProjectZ::InGame::SaveLoad::SaveGameSaveLoad::MirrorDeleteToShared(int32_t slot) -> void {
    ::ProjectZ::ISharedSaveService* sharedSaves = ::ProjectZ::Game1::get_SharedSaveService();
    if ((((!::ProjectZ::InGame::Things::GameSettings::SharedStorage) || (!sharedSaves->get_IsSupported())) || (!sharedSaves->get_HasAccess())))
    {
        return;
    }
    {
        try
        {
            ::System::String* sharedDir = sharedSaves->get_SharedSaveDirectory();
            ::System::String* sharedSave = ::System::IO::Path::Combine(sharedDir, ::System::String::Concat(::ProjectZ::InGame::SaveLoad::SaveGameSaveLoad::SaveFileName, ::System::ToStr(slot)));
            ::System::String* sharedSaveGame = ::System::IO::Path::Combine(sharedDir, ::System::String::Concat(::ProjectZ::InGame::SaveLoad::SaveGameSaveLoad::SaveFileNameGame, ::System::ToStr(slot)));
            if (sharedSaves->FileExists(sharedSave))
            {
                sharedSaves->DeleteFile(sharedSave);
            }
            if (sharedSaves->FileExists(sharedSaveGame))
            {
                sharedSaves->DeleteFile(sharedSaveGame);
            }
        }
        catch (...)
        {
            {
            }
        }
    }
}


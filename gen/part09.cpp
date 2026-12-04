// Generated. Do not edit.
#include "types_impl.h"
// ---- UiButton.cs
auto ::ProjectZ::Base::UI::UiButton::__ctor(::Microsoft::Xna::Framework::Rectangle rectangle, ::Microsoft::Xna::Framework::Graphics::SpriteFont* font, ::System::String* text, ::System::String* elementId, ::System::String* screen, ::System::Delegate<void(::ProjectZ::Base::UI::UiElement*)>* update, ::System::Delegate<void(::ProjectZ::Base::UI::UiElement*)>* click) -> ::ProjectZ::Base::UI::UiButton* {
    this->::ProjectZ::Base::UI::UiElement::__ctor(elementId, screen);
    (this->Rectangle = rectangle);
    this->set_Label(text);
    (this->UpdateFunction = update);
    (this->ClickFunction = click);
    (this->Font = font);
    return this;
}

auto ::ProjectZ::Base::UI::UiButton::Update() -> void {
    this->::ProjectZ::Base::UI::UiElement::Update();
    if ((((!this->Selected) || (this->ClickFunction == static_cast<::System::Delegate<void(::ProjectZ::Base::UI::UiElement*)>*>(nullptr))) || (!::ProjectZ::Base::InputHandler::MouseLeftPressed_0())))
    {
        return;
    }
    this->ClickFunction->Invoke(static_cast<::ProjectZ::Base::UI::UiElement*>(this));
    ::ProjectZ::Base::InputHandler::ResetInputState();
}

auto ::ProjectZ::Base::UI::UiButton::UpdateIconRectangle() -> void {
    float widthScale = (static_cast<float>((this->Rectangle).Width) / static_cast<float>(this->get_ButtonIcon()->get_Width()));
    float heightScale = (static_cast<float>((this->Rectangle).Height) / static_cast<float>(this->get_ButtonIcon()->get_Height()));
    float imageScale = ::Microsoft::Xna::Framework::MathHelper::Min(widthScale, heightScale);
    (this->_iconRectangle = ::Microsoft::Xna::Framework::Rectangle((this->Rectangle).X, (this->Rectangle).Y, static_cast<int32_t>((static_cast<float>(this->get_ButtonIcon()->get_Width()) * imageScale)), static_cast<int32_t>((static_cast<float>(this->get_ButtonIcon()->get_Height()) * imageScale))));
}

auto ::ProjectZ::Base::UI::UiButton::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprWhite, this->Rectangle, ((this->Selected || this->Marked) ? this->FontColor : this->BackgroundColor));
    ::Microsoft::Xna::Framework::Vector2 labelSize = this->Font->MeasureString(this->get_Label());
    int32_t textLeft = ((static_cast<::System::Object*>(this->get_ButtonIcon()) != static_cast<::System::Object*>(nullptr)) ? (this->_iconRectangle).get_Right() : (this->Rectangle).X);
    ::Microsoft::Xna::Framework::Vector2 textPosition = ::Microsoft::Xna::Framework::Vector2(static_cast<float>(static_cast<int32_t>((static_cast<float>((textLeft + (((this->Rectangle).Width - (this->_iconRectangle).Width) / 2))) - ((labelSize).X / 2.0f)))), static_cast<float>(static_cast<int32_t>((static_cast<float>(((this->Rectangle).Y + ((this->Rectangle).Height / 2))) - ((labelSize).Y / 2.0f)))));
    spriteBatch->DrawString(this->Font, this->get_Label(), textPosition, ((this->Selected || this->Marked) ? this->BackgroundColor : this->FontColor));
    if ((static_cast<::System::Object*>(this->get_ButtonIcon()) != static_cast<::System::Object*>(nullptr)))
    {
        spriteBatch->Draw(this->get_ButtonIcon(), this->_iconRectangle, ((this->Selected || this->Marked) ? this->BackgroundColor : this->FontColor));
    }
}

auto ::ProjectZ::Base::UI::UiButton::get_ButtonIcon() -> ::Microsoft::Xna::Framework::Graphics::Texture2D* {
    return this->_buttonIcon;
}

void ::ProjectZ::Base::UI::UiButton::set_ButtonIcon(::Microsoft::Xna::Framework::Graphics::Texture2D* value) {
    (this->_buttonIcon = value);
    this->UpdateIconRectangle();
}

// ---- Animator.cs
auto ::ProjectZ::InGame::GameObjects::Base::Animator::Update() -> void {
    bool stoppedPlaying = false;
    if (this->IsPlaying)
    {
        (this->_frameCounter += static_cast<double>((::ProjectZ::Game1::DeltaTime * this->SpeedMultiplier)));
        while ((this->_frameCounter > static_cast<double>(this->Animations->get_Item(this->_currentAnimation)->Frames->at(this->get_CurrentFrameIndex())->get_FrameTime())))
        {
            (this->_frameCounter -= static_cast<double>(this->Animations->get_Item(this->_currentAnimation)->Frames->at(this->get_CurrentFrameIndex())->get_FrameTime()));
            if (((this->get_CurrentFrameIndex() + 1) >= this->Animations->get_Item(this->_currentAnimation)->Frames->get_Length()))
            {
                if (((this->Animations->get_Item(this->_currentAnimation)->LoopCount >= 0) && (this->Animations->get_Item(this->_currentAnimation)->LoopCount <= this->_currentLoop)))
                {
                    (this->IsPlaying = false);
                    (stoppedPlaying = true);
                    { auto __t1 = this->OnAnimationFinished; if (__t1 != nullptr) { __t1->Invoke(); } };
                }
                else
                {
                    this->set_CurrentFrameIndex(0);
                    (this->_currentLoop++);
                }
            }
            else
            {
                this->set_CurrentFrameIndex(this->get_CurrentFrameIndex() + 1);
            }
            if ((this->get_CurrentFrameIndex() == this->_finishFrameIndex))
            {
                this->Stop();
            }
        }
    }
    if ((stoppedPlaying && (!::System::String::IsNullOrEmpty(this->Animations->get_Item(this->_currentAnimation)->NextAnimation))))
    {
        this->Play_s(this->Animations->get_Item(this->_currentAnimation)->NextAnimation);
    }
    (this->CollisionRectangle = this->GetCollisionBox(this->get_CurrentFrame()));
}

auto ::ProjectZ::InGame::GameObjects::Base::Animator::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch, ::Microsoft::Xna::Framework::Vector2 position, ::Microsoft::Xna::Framework::Color color) -> void {
    float normX = (::ProjectZ::InGame::Things::GameSettings::PixelSnapping ? ::System::MathF::Round((position).X) : (static_cast<float>(static_cast<int32_t>(::System::Math::Round(static_cast<double>(((position).X * ::ProjectZ::InGame::Map::MapManager::Camera->Scale))))) / ::ProjectZ::InGame::Map::MapManager::Camera->Scale));
    float normY = (::ProjectZ::InGame::Things::GameSettings::PixelSnapping ? ::System::MathF::Round((position).Y) : (static_cast<float>(static_cast<int32_t>(::System::Math::Round(static_cast<double>(((position).Y * ::ProjectZ::InGame::Map::MapManager::Camera->Scale))))) / ::ProjectZ::InGame::Map::MapManager::Camera->Scale));
    spriteBatch->Draw(this->SprTexture, ::Microsoft::Xna::Framework::Vector2((normX + static_cast<float>(((this->get_CurrentAnimation()->Offset).X + (this->get_CurrentFrame()->Offset).X))), (normY + static_cast<float>(((this->get_CurrentAnimation()->Offset).Y + (this->get_CurrentFrame()->Offset).Y)))), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(this->get_CurrentFrame()->SourceRectangle)), color, 0.0f, ::Microsoft::Xna::Framework::Vector2::get_Zero(), ::Microsoft::Xna::Framework::Vector2::get_One(), ((this->get_CurrentFrame()->MirroredV ? static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(2) : static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0)) | (this->get_CurrentFrame()->MirroredH ? static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(1) : static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0))), 0.0f);
    if (::ProjectZ::Game1::DebugMode)
    {
        spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprWhite, ::Microsoft::Xna::Framework::Vector2(((position).X + static_cast<float>((((this->get_CurrentAnimation()->Offset).X + (this->get_CurrentFrame()->Offset).X) + (this->get_CurrentFrame()->CollisionRectangle).X))), ((position).Y + static_cast<float>((((this->get_CurrentAnimation()->Offset).Y + (this->get_CurrentFrame()->Offset).Y) + (this->get_CurrentFrame()->CollisionRectangle).Y)))), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(::Microsoft::Xna::Framework::Rectangle(0, 0, (this->get_CurrentFrame()->CollisionRectangle).Width, (this->get_CurrentFrame()->CollisionRectangle).Height))), (::Microsoft::Xna::Framework::Color::get_Green() * 0.5f));
    }
}

auto ::ProjectZ::InGame::GameObjects::Base::Animator::DrawBasic(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch, ::Microsoft::Xna::Framework::Vector2 position, ::Microsoft::Xna::Framework::Color color, float scale) -> void {
    spriteBatch->Draw(this->SprTexture, ::Microsoft::Xna::Framework::Vector2(((position).X + (static_cast<float>(((this->get_CurrentAnimation()->Offset).X + (this->get_CurrentFrame()->Offset).X)) * scale)), ((position).Y + (static_cast<float>(((this->get_CurrentAnimation()->Offset).Y + (this->get_CurrentFrame()->Offset).Y)) * scale))), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(this->get_CurrentFrame()->SourceRectangle)), color, 0.0f, ::Microsoft::Xna::Framework::Vector2::get_Zero(), ::Microsoft::Xna::Framework::Vector2(scale), ((this->get_CurrentFrame()->MirroredV ? static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(2) : static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0)) | (this->get_CurrentFrame()->MirroredH ? static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(1) : static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0))), 0.0f);
}

auto ::ProjectZ::InGame::GameObjects::Base::Animator::ResetFrameCounter() -> void {
    (this->_frameCounter = 0.0);
}

auto ::ProjectZ::InGame::GameObjects::Base::Animator::SetFrame(int32_t frame) -> void {
    if ((frame < this->Animations->get_Item(this->_currentAnimation)->Frames->get_Length()))
    {
        this->set_CurrentFrameIndex(frame);
    }
}

auto ::ProjectZ::InGame::GameObjects::Base::Animator::GetAnimationTime_i_i(int32_t from, int32_t to) -> int32_t {
    int32_t time_ = 0;
    {
        int32_t i = from;
        for (; (i < to); (i++))
        {
            (time_ += this->Animations->get_Item(this->_currentAnimation)->Frames->at(i)->get_FrameTime());
        }
    }
    return time_;
}

auto ::ProjectZ::InGame::GameObjects::Base::Animator::GetAnimationTime_0() -> int32_t {
    return this->GetAnimationTime_i_i(0, this->get_CurrentAnimation()->Frames->get_Length());
}

auto ::ProjectZ::InGame::GameObjects::Base::Animator::SetTime(double time_) -> void {
    (this->_frameCounter = time_);
}

auto ::ProjectZ::InGame::GameObjects::Base::Animator::HasAnimation(::System::String* animationId) -> bool {
    return (this->GetAnimationIndex(animationId) != -1);
}

auto ::ProjectZ::InGame::GameObjects::Base::Animator::GetAnimationIndex(::System::String* animationId) -> int32_t {
    int32_t index_ = -1;
    {
        int32_t i = 0;
        for (; (i < this->Animations->get_Count()); (i++))
        {
            if (::System::String::op_Equality(this->Animations->get_Item(i)->Id, animationId))
            {
                (index_ = i);
                break;
            }
        }
    }
    return index_;
}

auto ::ProjectZ::InGame::GameObjects::Base::Animator::Play_i(int32_t animationId) -> void {
    if ((((this->_currentAnimation == animationId) && this->IsPlaying) || (animationId < 0)))
    {
        return;
    }
    (this->IsPlaying = true);
    (this->_finishFrameIndex = -1);
    (this->_currentAnimation = animationId);
    this->set_CurrentFrameIndex(0);
    (this->_currentLoop = 0);
    (this->_frameCounter = 0.0);
    (this->CollisionRectangle = this->GetCollisionBox(this->get_CurrentFrame()));
}

auto ::ProjectZ::InGame::GameObjects::Base::Animator::Play_s(::System::String* animationId) -> void {
    (this->AnimationID = animationId);
    this->Play_i(this->GetAnimationIndex(animationId));
}

auto ::ProjectZ::InGame::GameObjects::Base::Animator::Play_s_i_d(::System::String* animationId, int32_t frame, double time_) -> void {
    (this->AnimationID = animationId);
    this->Play_i(this->GetAnimationIndex(animationId));
    this->SetFrame(frame);
    this->SetTime(time_);
}

auto ::ProjectZ::InGame::GameObjects::Base::Animator::FinishAnimation(int32_t finishFrameIndex) -> void {
    if ((this->_currentFrameIndex == finishFrameIndex))
    {
        this->Stop();
    }
    else
    {
        (this->_finishFrameIndex = finishFrameIndex);
    }
}

auto ::ProjectZ::InGame::GameObjects::Base::Animator::Stop() -> void {
    (this->IsPlaying = false);
    this->set_CurrentFrameIndex(0);
    (this->_currentLoop = 0);
}

auto ::ProjectZ::InGame::GameObjects::Base::Animator::Pause() -> void {
    (this->IsPlaying = false);
}

auto ::ProjectZ::InGame::GameObjects::Base::Animator::Continue() -> void {
    (this->IsPlaying = true);
}

auto ::ProjectZ::InGame::GameObjects::Base::Animator::AddAnimation(::ProjectZ::InGame::GameObjects::Base::Animation* addAnimation) -> void {
    this->Animations->Add(addAnimation);
}

auto ::ProjectZ::InGame::GameObjects::Base::Animator::AddFrame(int32_t animationIndex, int32_t frameIndex, ::ProjectZ::InGame::GameObjects::Base::Frame* newFrame) -> void {
    ::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::Frame*>* newFrames = ::System::Linq::Enumerable::ToList<::ProjectZ::InGame::GameObjects::Base::Frame*>(static_cast<::System::Collections::Generic::IEnumerable<::ProjectZ::InGame::GameObjects::Base::Frame*>*>(this->Animations->get_Item(animationIndex)->Frames));
    newFrames->Insert(frameIndex, newFrame);
    (this->Animations->get_Item(animationIndex)->Frames = newFrames->ToArray());
    this->UpdateAnimationSize(animationIndex, newFrame);
}

auto ::ProjectZ::InGame::GameObjects::Base::Animator::SetFrameAt_s_i_Frame(::System::String* animationId, int32_t frameIndex, ::ProjectZ::InGame::GameObjects::Base::Frame* newFrame) -> void {
    this->SetFrameAt_i_i_Frame(this->GetAnimationIndex(animationId), frameIndex, newFrame);
}

auto ::ProjectZ::InGame::GameObjects::Base::Animator::SetFrameAt_i_i_Frame(int32_t animationIndex, int32_t frameIndex, ::ProjectZ::InGame::GameObjects::Base::Frame* newFrame) -> void {
    (this->Animations->get_Item(animationIndex)->Frames->at(frameIndex) = newFrame);
    this->UpdateAnimationSize(animationIndex, newFrame);
}

auto ::ProjectZ::InGame::GameObjects::Base::Animator::UpdateAnimationSize(int32_t animationIndex, ::ProjectZ::InGame::GameObjects::Base::Frame* newFrame) -> void {
    if ((this->Animations->get_Item(animationIndex)->AnimationLeft > (newFrame->Offset).X))
    {
        (this->Animations->get_Item(animationIndex)->AnimationLeft = (newFrame->Offset).X);
    }
    if ((this->Animations->get_Item(animationIndex)->AnimationTop > (newFrame->Offset).Y))
    {
        (this->Animations->get_Item(animationIndex)->AnimationTop = (newFrame->Offset).Y);
    }
    if ((this->Animations->get_Item(animationIndex)->AnimationRight < ((newFrame->Offset).X + (newFrame->SourceRectangle).Width)))
    {
        (this->Animations->get_Item(animationIndex)->AnimationRight = ((newFrame->Offset).X + (newFrame->SourceRectangle).Width));
    }
    if ((this->Animations->get_Item(animationIndex)->AnimationBottom < ((newFrame->Offset).Y + (newFrame->SourceRectangle).Height)))
    {
        (this->Animations->get_Item(animationIndex)->AnimationBottom = ((newFrame->Offset).Y + (newFrame->SourceRectangle).Height));
    }
    (this->Animations->get_Item(animationIndex)->AnimationWidth = (this->Animations->get_Item(animationIndex)->AnimationRight - this->Animations->get_Item(animationIndex)->AnimationLeft));
    (this->Animations->get_Item(animationIndex)->AnimationHeight = (this->Animations->get_Item(animationIndex)->AnimationBottom - this->Animations->get_Item(animationIndex)->AnimationTop));
}

auto ::ProjectZ::InGame::GameObjects::Base::Animator::RecalculateAnimationSize(int32_t animationIndex) -> void {
    (this->Animations->get_Item(animationIndex)->AnimationLeft = 0);
    (this->Animations->get_Item(animationIndex)->AnimationRight = 0);
    (this->Animations->get_Item(animationIndex)->AnimationTop = 0);
    (this->Animations->get_Item(animationIndex)->AnimationBottom = 0);
    for (::ProjectZ::InGame::GameObjects::Base::Frame* frame : ::System::iter(*(this->Animations->get_Item(animationIndex)->Frames)))
    {
        this->UpdateAnimationSize(animationIndex, frame);
    }
}

auto ::ProjectZ::InGame::GameObjects::Base::Animator::SetAnimationFps(int32_t animationId, int32_t fps) -> void {
    {
        int32_t j = 0;
        for (; (j < this->Animations->get_Item(animationId)->Frames->get_Length()); (j++))
        {
            this->Animations->get_Item(animationId)->Frames->at(j)->set_FrameTimeFps(fps);
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Base::Animator::SetFrameFps(int32_t animationId, int32_t frame, int32_t fps) -> void {
    if (((0 <= frame) && (frame < this->Animations->get_Item(animationId)->Frames->get_Length())))
    {
        this->Animations->get_Item(animationId)->Frames->at(frame)->set_FrameTimeFps(fps);
    }
}

auto ::ProjectZ::InGame::GameObjects::Base::Animator::GetCollisionBox(::ProjectZ::InGame::GameObjects::Base::Frame* frame) -> ::Microsoft::Xna::Framework::Rectangle {
    if ((((frame->CollisionRectangle).Width > 0) && ((frame->CollisionRectangle).Height > 0)))
    {
        ::Microsoft::Xna::Framework::Rectangle collisionRectangle = ::Microsoft::Xna::Framework::Rectangle(((this->get_CurrentAnimation()->Offset).X + (frame->Offset).X), ((this->get_CurrentAnimation()->Offset).Y + (frame->Offset).Y), (frame->CollisionRectangle).Width, (frame->CollisionRectangle).Height);
        if ((!frame->MirroredH))
        {
            ((collisionRectangle).X += (frame->CollisionRectangle).X);
        }
        else
        {
            ((collisionRectangle).X += (((frame->SourceRectangle).Width - (frame->CollisionRectangle).Width) - (frame->CollisionRectangle).X));
        }
        if ((!frame->MirroredV))
        {
            ((collisionRectangle).Y += (frame->CollisionRectangle).Y);
        }
        else
        {
            ((collisionRectangle).Y += (((frame->SourceRectangle).Height - (frame->CollisionRectangle).Height) - (frame->CollisionRectangle).Y));
        }
        return collisionRectangle;
    }
    return ::Microsoft::Xna::Framework::Rectangle::get_Empty();
}

auto ::ProjectZ::InGame::GameObjects::Base::Animator::get_CurrentAnimation() -> ::ProjectZ::InGame::GameObjects::Base::Animation* {
    return this->Animations->get_Item(this->_currentAnimation);
}

auto ::ProjectZ::InGame::GameObjects::Base::Animator::get_CurrentFrame() -> ::ProjectZ::InGame::GameObjects::Base::Frame* {
    return this->Animations->get_Item(this->_currentAnimation)->Frames->at(this->get_CurrentFrameIndex());
}

auto ::ProjectZ::InGame::GameObjects::Base::Animator::get_CurrentFrameIndex() -> int32_t {
    return this->_currentFrameIndex;
}

void ::ProjectZ::InGame::GameObjects::Base::Animator::set_CurrentFrameIndex(int32_t value) {
    (this->_currentFrameIndex = value);
    { auto __t1 = this->OnFrameChange; if (__t1 != nullptr) { __t1->Invoke(); } };
}

auto ::ProjectZ::InGame::GameObjects::Base::Animator::get_FrameCounter() -> double {
    return this->_frameCounter;
}

auto ::ProjectZ::InGame::GameObjects::Base::Animator::get_FrameWidth() -> int32_t {
    return (this->Animations->get_Item(this->_currentAnimation)->Frames->at(this->get_CurrentFrameIndex())->SourceRectangle).Width;
}

auto ::ProjectZ::InGame::GameObjects::Base::Animator::get_FrameHeight() -> int32_t {
    return (this->Animations->get_Item(this->_currentAnimation)->Frames->at(this->get_CurrentFrameIndex())->SourceRectangle).Height;
}

// ---- BossFinalBossFireball.cs
auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBossFireball::__ctor(::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss* owner, ::Microsoft::Xna::Framework::Vector2 position) -> ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBossFireball* {
    this->_moveTime = 0.0;
    this->light_source = true;
    this->light_red = 255;
    this->light_grn = 240;
    this->light_blu = 235;
    this->light_bright = 0.85f;
    this->light_size = 50;
    this->_lightFade = 1.0f;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(owner->Map);
    ::System::String* modFile = ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::get_PathLAHDMods(), __S(888));
    ::ProjectZ::InGame::Things::ModFile::Parse(modFile, static_cast<::System::Object*>(this));
    (this->_owner = owner);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f((position).X, (position).Y, 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -8, 16, 16));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(889), false));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -3, -3, 6, 6, 8); (__t1->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(this->Map->GetField_f_f((position).X, (position).Y))); (__t1->FieldLocked = false); (__t1->IgnoresZ = true); (__t1->IgnoreHoles = true); return __t1; }()));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* state0 = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t2->Init = ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_animator->Play_s(__S(890));
            return;
        })); return __t2; }());
    state0->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(1100, ::System::Delegate<void(double)>::New({static_cast<::System::Object*>(this)}, [=, this](double c) -> void
        {
            this->TickCharge(0, c);
            return;
        }), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(891), false);
            return;
        }), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* state1 = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t3 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t3->Init = ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_animator->Play_s(__S(240));
            return;
        })); return __t3; }());
    state1->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(1100, ::System::Delegate<void(double)>::New({static_cast<::System::Object*>(this)}, [=, this](double c) -> void
        {
            this->TickCharge(1, c);
            return;
        }), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(892), false);
            return;
        }), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* state2 = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t4 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t4->Init = ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_animator->Play_s(__S(893));
            return;
        })); return __t4; }());
    state2->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>(([&]() { auto __t5 = 1100; auto __t6 = ::System::Delegate<void(double)>::New({static_cast<::System::Object*>(this)}, [=, this](double c) -> void
        {
            this->TickCharge(2, c);
            return;
        }); auto __t7 = ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            (this->_lightIntensity = static_cast<float>(this->light_size));
            (this->_isReady = true);
            return;
        }); auto __t8 = true; return (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(__t5, __t6, __t7, __t8); }())));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateMoving = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    this->_aiComponent->States->Add(__S(894), state0);
    this->_aiComponent->States->Add(__S(891), state1);
    this->_aiComponent->States->Add(__S(892), state2);
    this->_aiComponent->States->Add(__S(709), stateMoving);
    this->_aiComponent->ChangeState(__S(894), false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageCollider = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -3.0f, -3.0f, 0.0f, 6.0f, 6.0f, 8.0f, false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -4.0f, -4.0f, 0.0f, 8.0f, 8.0f, 8.0f, false);
    (this->_damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -4.0f, -4.0f, 0.0f, 8.0f, 8.0f, 8.0f, false));
    ([&]() { auto __t9 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t10 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent* { auto __t11 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageCollider, ::ProjectZ::InGame::Things::HitType::Enemy, 2); (__t11->OnDamagedPlayer = ([&]() { auto __t12 = this; return ::System::Delegate<void()>::Method((intptr_t)223, __t12, [__t12]() -> void { __t12->OnDamagedPlayer(); }); }())); return __t11; }())); this->AddComponent(__t9, __t10); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(this->_body->BodyBox, ([&]() { auto __t13 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)224, __t13, [__t13](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t13->OnPush(__a0, __a1); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableBox, ([&]() { auto __t14 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)225, __t14, [__t14](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t14->OnHit(__a0, __a1, __a2, __a3, __a4); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t15 = this; return ::System::Delegate<void()>::Method((intptr_t)226, __t15, [__t15]() -> void { __t15->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent>())->__ctor(this->_sprite, ::ProjectZ::InGame::Things::Values::LayerTop)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::LightDrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::LightDrawComponent>())->__ctor_DrawTemplate(([&]() { auto __t16 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)227, __t16, [__t16](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t16->DrawLight(__a0); }); }()))));
    this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBossFireball::OnDamagedPlayer() -> void {
    (this->_owner->DealtPlayerDamage = true);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBossFireball::Fire() -> void {
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(895), true, 1.0f, 0.0f, false, 0.0f);
    (this->_isMoving = true);
    this->_aiComponent->ChangeState(__S(709), false);
    if ((::ProjectZ::Game1::RandomNumber->Next(0, 4) == 0))
    {
        (this->_damageState = true);
        (this->_body->MoveCollision = ([&]() { auto __t1 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)228, __t1, [__t1](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t1->OnMoveCollision(__a0); }); }()));
        this->_animator->Play_s(__S(896));
    }
    else
    {
        this->EntityPosition->AddPositionListener(::System::TypeOf<::ProjectZ::InGame::GameObjects::Bosses::BossFinalBossFireball>(), ([&]() { auto __t2 = this; return ::System::Delegate<void(::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition*)>::Method((intptr_t)229, __t2, [__t2](::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition* __a0) -> void { __t2->UpdateTrail(__a0); }); }()));
        (this->_body->CollisionTypes = ::ProjectZ::InGame::Things::Values_CollisionTypes::None);
        this->_animator->Play_s(__S(893));
        this->SpawnTrail();
    }
    ::Microsoft::Xna::Framework::Vector2 playerDirection = (::Microsoft::Xna::Framework::Vector2(::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->get_X(), (::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->get_Y() - 4.0f)) - this->EntityPosition->get_Position());
    if ((playerDirection != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
    {
        (playerDirection).Normalize();
        (this->_body->VelocityTarget = (playerDirection * 1.5f));
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBossFireball::Update() -> void {
    if (this->_isMoving)
    {
        (this->_moveTime += static_cast<double>(::ProjectZ::Game1::DeltaTime));
        if ((this->_isRepelled && this->_owner->HitBoss(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), (this->_body->VelocityTarget * 0.75f), this->_damageBox)))
        {
            (this->_moveTime = 1300.0);
        }
        if ((this->_moveTime > 1300.0))
        {
            (this->_sprite->Color = (::Microsoft::Xna::Framework::Color::get_White() * ::Microsoft::Xna::Framework::MathHelper::Clamp((1.0f - ((static_cast<float>(this->_moveTime) - 1300.0f) / 100.0f)), 0.0f, 1.0f)));
            if ((static_cast<::System::Object*>(this->_objTrail0) != static_cast<::System::Object*>(nullptr)))
            {
                (this->_objTrail0->Sprite->Color = (::Microsoft::Xna::Framework::Color::get_White() * ::Microsoft::Xna::Framework::MathHelper::Clamp((1.0f - ((static_cast<float>(this->_moveTime) - 1350.0f) / 100.0f)), 0.0f, 1.0f)));
            }
            if ((static_cast<::System::Object*>(this->_objTrail1) != static_cast<::System::Object*>(nullptr)))
            {
                (this->_objTrail1->Sprite->Color = (::Microsoft::Xna::Framework::Color::get_White() * ::Microsoft::Xna::Framework::MathHelper::Clamp((1.0f - ((static_cast<float>(this->_moveTime) - 1400.0f) / 100.0f)), 0.0f, 1.0f)));
            }
            (this->_lightFade = ::Microsoft::Xna::Framework::MathHelper::Clamp((1.0f - ((static_cast<float>(this->_moveTime) - 1300.0f) / 100.0f)), 0.0f, 1.0f));
        }
        if ((this->_moveTime > 1500.0))
        {
            this->DeleteObject();
            return;
        }
    }
    ::ProjectZ::InGame::Graphics::SpriteShader* shader = ((::System::fmod_(::ProjectZ::Game1::TotalGameTime, 66.66666666666667) < 33.333333333333336) ? ::ProjectZ::InGame::Graphics::Resources::DamageSpriteShader0 : static_cast<::ProjectZ::InGame::Graphics::SpriteShader*>(nullptr));
    (this->_sprite->SpriteShader = shader);
    if ((static_cast<::System::Object*>(this->_objTrail0) != static_cast<::System::Object*>(nullptr)))
    {
        (this->_objTrail0->Sprite->SpriteShader = shader);
    }
    if ((static_cast<::System::Object*>(this->_objTrail1) != static_cast<::System::Object*>(nullptr)))
    {
        (this->_objTrail1->Sprite->SpriteShader = shader);
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBossFireball::SpawnTrail() -> void {
    (this->_objTrail0 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_s_s_b(this->Map, static_cast<int32_t>(this->EntityPosition->get_X()), static_cast<int32_t>(this->EntityPosition->get_Y()), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(889), __S(240), false));
    (this->_objTrail1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_s_s_b(this->Map, static_cast<int32_t>(this->EntityPosition->get_X()), static_cast<int32_t>(this->EntityPosition->get_Y()), ::ProjectZ::InGame::Things::Values::LayerBottom, __S(889), __S(890), false));
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_objTrail0));
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_objTrail1));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBossFireball::UpdateTrail(::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition* position) -> void {
    ::Microsoft::Xna::Framework::Vector2 dist0 = (this->_objTrail0->EntityPosition->get_Position() - position->get_Position());
    if (((dist0).Length() > 7.0f))
    {
        (dist0).Normalize();
        (dist0 *= 7.0f);
    }
    this->_objTrail0->EntityPosition->Set_Vector2((this->EntityPosition->get_Position() + dist0));
    ::Microsoft::Xna::Framework::Vector2 dist1 = (this->_objTrail1->EntityPosition->get_Position() - this->_objTrail0->EntityPosition->get_Position());
    if (((dist1).Length() > 8.0f))
    {
        (dist1).Normalize();
        (dist1 *= 8.0f);
    }
    this->_objTrail1->EntityPosition->Set_Vector2((this->_objTrail0->EntityPosition->get_Position() + dist1));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBossFireball::Repell() -> void {
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(895), true, 1.0f, 0.0f, false, 0.0f);
    (this->_isRepelled = true);
    (this->_moveTime = 0.0);
    (this->_lightFade = 1.0f);
    (this->_sprite->Color = ::Microsoft::Xna::Framework::Color::get_White());
    if ((static_cast<::System::Object*>(this->_objTrail0) != static_cast<::System::Object*>(nullptr)))
    {
        (this->_objTrail0->Sprite->Color = ::Microsoft::Xna::Framework::Color::get_White());
    }
    if ((static_cast<::System::Object*>(this->_objTrail1) != static_cast<::System::Object*>(nullptr)))
    {
        (this->_objTrail1->Sprite->Color = ::Microsoft::Xna::Framework::Color::get_White());
    }
    ::Microsoft::Xna::Framework::Vector2 playerDirection = (this->EntityPosition->get_Position() - ::Microsoft::Xna::Framework::Vector2(::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->get_X(), (::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->get_Y() - 4.0f)));
    if ((playerDirection != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
    {
        (playerDirection).Normalize();
    }
    (this->_body->VelocityTarget = (playerDirection * 1.5f));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBossFireball::OnMoveCollision(::ProjectZ::InGame::Things::Values_BodyCollision collision) -> void {
    this->OnDeath(false);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBossFireball::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    if ((this->_damageState && (type == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact)))
    {
        this->OnDeath(false);
    }
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBossFireball::OnDeath(bool PlaySound) -> void {
    if (PlaySound)
    {
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(897), true, 1.0f, 0.0f, false, 0.0f);
    }
    int32_t posX = static_cast<int32_t>(this->EntityPosition->get_X());
    int32_t posY = static_cast<int32_t>(this->EntityPosition->get_Y());
    float speed = 1.9642857f;
    ::ProjectZ::InGame::GameObjects::Enemies::EnemyFireball* objFireball0 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Enemies::EnemyFireball>())->__ctor(this->Map, (posX - 2), (posY - 2), 1.0f, true, 75.0);
    ::ProjectZ::InGame::GameObjects::Enemies::EnemyFireball* objFireball1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Enemies::EnemyFireball>())->__ctor(this->Map, (posX + 2), (posY - 2), 1.0f, true, 75.0);
    ::ProjectZ::InGame::GameObjects::Enemies::EnemyFireball* objFireball2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Enemies::EnemyFireball>())->__ctor(this->Map, (posX - 2), (posY + 2), 1.0f, true, 75.0);
    ::ProjectZ::InGame::GameObjects::Enemies::EnemyFireball* objFireball3 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Enemies::EnemyFireball>())->__ctor(this->Map, (posX + 2), (posY + 2), 1.0f, true, 75.0);
    objFireball0->SetVelocity((::Microsoft::Xna::Framework::Vector2(-1.0f, -1.0f) * speed));
    objFireball1->SetVelocity((::Microsoft::Xna::Framework::Vector2(1.0f, -1.0f) * speed));
    objFireball2->SetVelocity((::Microsoft::Xna::Framework::Vector2(-1.0f, 1.0f) * speed));
    objFireball3->SetVelocity((::Microsoft::Xna::Framework::Vector2(1.0f, 1.0f) * speed));
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(objFireball0));
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(objFireball1));
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(objFireball2));
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(objFireball3));
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBossFireball::DeleteObject() -> void {
    if ((static_cast<::System::Object*>(this->_objTrail0) != static_cast<::System::Object*>(nullptr)))
    {
        this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_objTrail0));
    }
    if ((static_cast<::System::Object*>(this->_objTrail1) != static_cast<::System::Object*>(nullptr)))
    {
        this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_objTrail1));
    }
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBossFireball::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* originObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if ((((hitType & ::ProjectZ::InGame::Things::HitType::Sword) == static_cast<::ProjectZ::InGame::Things::HitType>(0)) || ((hitType & ::ProjectZ::InGame::Things::HitType::SwordHold) != static_cast<::ProjectZ::InGame::Things::HitType>(0))))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    if ((this->_moveTime < 125.0))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    if (this->_damageState)
    {
        this->OnDeath(true);
    }
    else
    {
        this->Repell();
    }
    return ::ProjectZ::InGame::Things::Values_HitCollision::Enemy;
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBossFireball::TickCharge(int32_t stateIndex, double counter) -> void {
    double elapsed = (static_cast<double>((stateIndex * 1100)) + (1100.0 - counter));
    float progress = ::Microsoft::Xna::Framework::MathHelper::Clamp(static_cast<float>((elapsed / 3300.0)), 0.0f, 1.0f);
    (this->_lightIntensity = (static_cast<float>(this->light_size) * progress));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBossFireball::DrawLight(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    if ((((!::ProjectZ::InGame::Things::GameSettings::ObjectLights) || (!this->light_source)) || (this->_lightIntensity <= 0.0f)))
    {
        return;
    }
    ::Microsoft::Xna::Framework::Color lightColor = ((::Microsoft::Xna::Framework::Color(this->light_red, this->light_grn, this->light_blu) * this->light_bright) * this->_lightFade);
    this->DrawLightAt(spriteBatch, lightColor, this->_body->Position->get_X(), (this->_body->Position->get_Y() - this->_body->Position->Z), this->_lightIntensity);
    if ((static_cast<::System::Object*>(this->_objTrail0) != static_cast<::System::Object*>(nullptr)))
    {
        this->DrawLightAt(spriteBatch, lightColor, this->_objTrail0->EntityPosition->get_X(), this->_objTrail0->EntityPosition->get_Y(), (this->_lightIntensity * 0.85f));
    }
    if ((static_cast<::System::Object*>(this->_objTrail1) != static_cast<::System::Object*>(nullptr)))
    {
        this->DrawLightAt(spriteBatch, lightColor, this->_objTrail1->EntityPosition->get_X(), this->_objTrail1->EntityPosition->get_Y(), (this->_lightIntensity * 0.7f));
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBossFireball::DrawLightAt(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch, ::Microsoft::Xna::Framework::Color lightColor, float centerX, float centerY, float size) -> void {
    if ((size < 1.0f))
    {
        return;
    }
    ::Microsoft::Xna::Framework::Rectangle lightRectangle = ::Microsoft::Xna::Framework::Rectangle(static_cast<int32_t>((centerX - (size / 2.0f))), static_cast<int32_t>((centerY - (size / 2.0f))), static_cast<int32_t>(size), static_cast<int32_t>(size));
    spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprLight, lightRectangle, lightColor);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBossFireball::get_IsReady() -> bool {
    return this->_isReady;
}

// ---- ObjDungeonBlacker.cs
auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonBlacker::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonBlacker* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1346));
    (this->EditorColor = (::Microsoft::Xna::Framework::Color::get_DarkRed() * 0.75f));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonBlacker::__ctor_Map_i_i_i_i_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, int32_t colorR, int32_t colorG, int32_t colorB, int32_t colorA) -> ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonBlacker* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    ::System::String* modFile = ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::get_PathLAHDMods(), __S(1347));
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Utility);
    if (::ProjectZ::InGame::Things::GameFS::Exists(modFile))
    {
        ::System::Array<::System::String*>* values = this->ParseModFile(modFile, map->MapName);
        if ((static_cast<::System::Object*>(values) != static_cast<::System::Object*>(nullptr)))
        {
            (colorR = ::System::Convert::ToInt32(values->at(1)));
            (colorG = ::System::Convert::ToInt32(values->at(2)));
            (colorB = ::System::Convert::ToInt32(values->at(3)));
            (colorA = ::System::Convert::ToInt32(values->at(4)));
        }
    }
    (map->UseLight = true);
    (map->LightColor = (::Microsoft::Xna::Framework::Color(colorR, colorG, colorB) * (static_cast<float>(colorA) / 255.0f)));
    (this->_baseColor = map->LightColor);
    (this->IsDead = true);
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonBlacker::SetBrightness(float bright) -> void {
    (this->Map->LightColor = (this->_baseColor * bright));
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonBlacker::ParseModFile(::System::String* modFile, ::System::String* mapName) -> ::System::Array<::System::String*>* {
    for (::System::String* line : ::System::iter(*(::ProjectZ::InGame::Things::GameFS::ReadAllLines(modFile))))
    {
        if ((::System::String::IsNullOrEmpty(line) || ::System::String::op_Equality(line->Substring(0, 2), __S(365))))
        {
            continue;
        }
        ::System::Array<::System::String*>* splitLine = line->Split(::System::Array<char16_t>::Of({(char16_t)59, (char16_t)47}));
        if (::System::String::op_Equality(splitLine->at(0), mapName))
        {
            ::System::Array<::System::String*>* values = ::System::Array<::System::String*>::New(5);
            {
                int32_t i = 0;
                for (; (i < 5); (i++))
                {
                    (values->at(i) = splitLine->at(i)->Trim());
                }
            }
            return values;
        }
    }
    return static_cast<::System::Array<::System::String*>*>(nullptr);
}

// ---- ObjDungeonDoor.cs
auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonDoor::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonDoor* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1352));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonDoor::__ctor_Map_i_i_i_s_i_s(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, int32_t mode, ::System::String* strKey, int32_t direction, ::System::String* strPushKey) -> ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonDoor* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->FreezePersist = true);
    (this->_sourceRectangle = ::ProjectZ::InGame::Graphics::Resources::SourceRectangle(__S(1352)));
    (this->_strKey = strKey);
    (this->_strPushKey = strPushKey);
    (this->_mode = mode);
    if (::System::String::IsNullOrEmpty(this->_strKey))
    {
        (this->IsDead = true);
        return this;
    }
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(0, 0, 16, 16));
    (this->_collisionComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BoxCollisionComponent>())->__ctor((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_f_f_f_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f, 16.0f, 16.0f, 16.0f), ::ProjectZ::InGame::Things::Values_CollisionTypes::Normal));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_Texture2D_CPosition_Rectangle_Vector2(::ProjectZ::InGame::Graphics::Resources::get_SprObjects(), this->EntityPosition, ::Microsoft::Xna::Framework::Rectangle::get_Empty(), ::Microsoft::Xna::Framework::Vector2(8.0f, 8.0f)));
    (this->_sprite->Center = ::Microsoft::Xna::Framework::Vector2(8.0f, 8.0f));
    (this->_sprite->Rotation = static_cast<float>((1.5707963267948966 * static_cast<double>((direction + 1)))));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CRectangle* grabBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CRectangle>())->__ctor_CPosition_Rectangle_b(this->EntityPosition, ::Microsoft::Xna::Framework::Rectangle(1, 1, 14, 14), false);
    if ((!::System::String::IsNullOrEmpty(this->_strKey)))
    {
        this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent>())->__ctor_KeyChangeTemplate(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1362, __t1, [__t1]() -> void { __t1->KeyChanged(); }); }()))));
    }
    ([&]() { auto __t2 = ::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent::Index; auto __t3 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_carriableComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent* { auto __t4 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent>())->__ctor(grabBox, static_cast<::System::Delegate<::Microsoft::Xna::Framework::Vector3()>*>(nullptr), static_cast<::System::Delegate<bool(::Microsoft::Xna::Framework::Vector3)>*>(nullptr), static_cast<::System::Delegate<void(::Microsoft::Xna::Framework::Vector2)>*>(nullptr)); (__t4->IsCollision = true); return __t4; }()))); this->AddComponent(__t2, __t3); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_collisionComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)1363, __t5, [__t5]() -> void { __t5->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent>())->__ctor(this->_sprite, ::ProjectZ::InGame::Things::Values::LayerBottom)));
    ((this->_sourceRectangle).X += (mode * 16));
    if ((mode == 1))
    {
        (this->_pushItem = __S(102));
    }
    else
    {
        if ((mode == 3))
        {
            (this->_pushItem = __S(101));
        }
    }
    if (((mode == 1) || (mode == 3)))
    {
        ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* pushBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, 0.0f, 0.0f, 16.0f, 16.0f, 8.0f);
        ([&]() { auto __t6 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t7 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent* { auto __t9 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(pushBox, ([&]() { auto __t8 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)1364, __t8, [__t8](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t8->OnPush(__a0, __a1); }); }())); (__t9->InertiaTime = 100); return __t9; }())); this->AddComponent(__t6, __t7); }());
    }
    (this->_sprite->SourceRectangle = this->_sourceRectangle);
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonDoor::Update() -> void {
    (this->_wasUpdated = true);
    if (this->_closePending)
    {
        this->Close();
    }
    if ((this->_currentState == ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonDoor_DoorStates::Opening))
    {
        (this->_doorState -= (::ProjectZ::Game1::TimeMultiplier * 0.05f));
        if ((this->_doorState <= 0.5f))
        {
            (this->_collisionComponent->IsActive = false);
            (this->_carriableComponent->IsActive = false);
        }
        if ((this->_doorState <= 0.0f))
        {
            (this->_doorState = 0.0f);
            (this->_currentState = ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonDoor_DoorStates::Open);
        }
    }
    else
    {
        if ((this->_currentState == ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonDoor_DoorStates::Closing))
        {
            (this->_doorState += (::ProjectZ::Game1::TimeMultiplier * 0.1f));
            if ((this->_doorState >= 1.0f))
            {
                (this->_doorState = 1.0f);
                (this->_currentState = ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonDoor_DoorStates::Closed);
            }
        }
    }
    ((this->_sprite->SourceRectangle).Height = static_cast<int32_t>(::System::Math::Round(static_cast<double>((16.0f * this->_doorState)))));
    ((this->_sprite->SourceRectangle).Y = (((this->_sourceRectangle).Y + 16) - (this->_sprite->SourceRectangle).Height));
    (this->_sprite->SpriteEffect = static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(1));
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonDoor::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    if (((type == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact) || (this->_currentState != ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonDoor_DoorStates::Closed)))
    {
        return false;
    }
    if (::System::String::op_Equality(this->_pushItem, __S(101)))
    {
        if (::System::nullable_eq(([&]() -> ::System::Nullable<int32_t> { auto __t1 = ::ProjectZ::Game1::GameManager->GetItem(this->_pushItem); return __t1 != nullptr ? (::System::Nullable<int32_t>)::System::Nullable<int32_t>(__t1->Count) : ::System::Nullable<int32_t>{}; }()), nullptr))
        {
            if (::ProjectZ::InGame::Things::GameSettings::NoHelperText)
            {
                return false;
            }
            ::ProjectZ::Game1::GameManager->StartDialogPath(::System::String::Concat(__S(1353), this->_pushItem));
            return false;
        }
    }
    else
    {
        if ((!::ProjectZ::Game1::GameManager->RemoveItem(this->_pushItem, 1)))
        {
            return false;
        }
    }
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1197), false, 1.0f, 0.0f, false, 0.0f);
    if ((!::System::String::IsNullOrEmpty(this->_strPushKey)))
    {
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_strPushKey, __S(73));
    }
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonDoor::Open() -> void {
    (this->_currentState = ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonDoor_DoorStates::Opening);
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonDoor::Close() -> void {
    if (this->DoorBlockedByPlayerBody())
    {
        (this->_closePending = true);
        return;
    }
    (this->_closePending = false);
    (this->_currentState = ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonDoor_DoorStates::Closing);
    (this->_collisionComponent->IsActive = true);
    (this->_carriableComponent->IsActive = true);
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1354), false, 1.0f, 0.0f, false, 0.0f);
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonDoor::DoorBlockedByPlayerBody() -> bool {
    ::ProjectZ::Base::Box tile = ::ProjectZ::Base::Box(this->EntityPosition->get_X(), this->EntityPosition->get_Y(), 0.0f, 16.0f, 16.0f, 16.0f);
    return (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Body()->BodyBox->Box).Intersects(tile);
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonDoor::KeyChanged() -> void {
    ::System::String* value = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(this->_strKey);
    bool openDoor = (!::System::String::op_Equality(value, static_cast<::System::String*>(nullptr)) && !::System::String::op_Equality(value, __S(7)));
    if (this->_wasUpdated)
    {
        if (((this->_currentState != ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonDoor_DoorStates::Open) && openDoor))
        {
            this->Open();
        }
        else
        {
            if ((((this->_currentState != ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonDoor_DoorStates::Closed) && (this->_currentState != ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonDoor_DoorStates::Closing)) && (!openDoor)))
            {
                this->Close();
            }
        }
    }
    else
    {
        if (openDoor)
        {
            (this->_currentState = ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonDoor_DoorStates::Open);
            (this->_collisionComponent->IsActive = false);
            (this->_carriableComponent->IsActive = false);
            (this->_doorState = 0.0f);
        }
        else
        {
            (this->_currentState = ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonDoor_DoorStates::Closed);
            (this->_collisionComponent->IsActive = true);
            (this->_carriableComponent->IsActive = true);
            (this->_doorState = 1.0f);
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonDoor::GetMode() -> int32_t {
    return this->_mode;
}

// ---- ObjFireballDeath.cs
auto ::ProjectZ::InGame::GameObjects::Effects::ObjFireballDeath::__ctor(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, int32_t offsetX, int32_t offsetY, bool blink) -> ::ProjectZ::InGame::GameObjects::Effects::ObjFireballDeath* {
    this->light_source = true;
    this->light_red = 255;
    this->light_grn = 240;
    this->light_blu = 235;
    this->light_bright = 0.75f;
    this->light_size = 32;
    this->light_fade = 0.33f;
    this->::ProjectZ::InGame::GameObjects::Effects::ObjAnimator::__ctor_Map_i_i_i_i_i_s_s_b(map, posX, posY, offsetX, offsetY, ::ProjectZ::InGame::Things::Values::LayerTop, __S(1409), __S(196), true);
    (this->_blink = blink);
    ::System::String* modFile = ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::get_PathLAHDMods(), __S(1410));
    ::ProjectZ::InGame::Things::ModFile::Parse(modFile, static_cast<::System::Object*>(this));
    this->ConfigureLight(this->light_source, this->light_red, this->light_grn, this->light_blu, this->light_bright, this->light_size, this->light_fade);
    (this->_blink = blink);
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Effects::ObjFireballDeath::Update() -> void {
    this->::ProjectZ::InGame::GameObjects::Effects::ObjAnimator::Update();
    if ((this->_blink && (!::ProjectZ::InGame::Things::GameSettings::EpilepsySafe)))
    {
        (this->Sprite->SpriteShader = ((::System::fmod_(::ProjectZ::Game1::TotalGameTime, 132.0) < 66.0) ? ::ProjectZ::InGame::Graphics::Resources::DamageSpriteShader0 : static_cast<::ProjectZ::InGame::Graphics::SpriteShader*>(nullptr)));
    }
}

// ---- EnemyBeetle.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBeetle::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyBeetle* {
    this->_walkSpeed = 0.5f;
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::Beetle;
    this->_dropIndex = 2;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1057));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBeetle::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyBeetle* {
    this->_walkSpeed = 0.5f;
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::Beetle;
    this->_dropIndex = 2;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 14)), 0.0f));
    (this->ResetPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 14)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -16, 16, 16));
    (this->CanReset = true);
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)493, __t1, [__t1]() -> void { __t1->Reset(); }); }()));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1058), false));
    this->_animator->Play_s(__S(96));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2(-8.0f, -11.0f));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -5, -8, 10, 8, 8); (__t2->AbsorbPercentage = 0.9f); (__t2->CollisionTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(1048601)); (__t2->AvoidTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(130)); (__t2->HoleOnPull = ([&]() { auto __t3 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Vector2, float)>::Method((intptr_t)494, __t3, [__t3](::Microsoft::Xna::Framework::Vector2 __a0, float __a1) -> void { __t3->OnHolePull(__a0, __a1); }); }())); (__t2->AbsorbStop = 0.0f); (__t2->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_i_i(posX, posY))); (__t2->Bounciness = 0.25f); (__t2->Drag = 0.85f); (__t2->MoveCollision = ([&]() { auto __t4 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)495, __t4, [__t4](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t4->OnMoveCollision(__a0); }); }())); return __t2; }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateMoving = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateMoving->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((this->_directionChangeCounter = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)496, __t5, [__t5]() -> void { __t5->ChangeDirection(); }); }()), 500, 750))));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->States->Add(__S(709), stateMoving);
    (this->_aiFallState = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiFallState>())->__ctor(this->_aiComponent, this->_body, ([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)497, __t6, [__t6]() -> void { __t6->OnHoleAbsorb(); }); }()), static_cast<::System::Delegate<void()>*>(nullptr), 600));
    (this->_body->HoleAbsorb = ([&]() { auto __t7 = this; return ::System::Delegate<void()>::Method((intptr_t)497, __t7, [__t7]() -> void { __t7->OnHoleAbsorb(); }); }()));
    (this->_damageState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState* { auto __t8 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, this->_aiComponent, this->_sprite, this->_lives, this->_dropIndex, true, true, 396); (__t8->OnBurn = ([&]() { auto __t9 = this; return ::System::Delegate<void()>::Method((intptr_t)498, __t9, [__t9]() -> void { __t9->OnBurn(); }); }())); return __t8; }()));
    ::Microsoft::Xna::Framework::Vector2 playerDirection = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - this->EntityPosition->get_Position());
    (playerDirection).Normalize();
    (this->_body->VelocityTarget = (playerDirection * this->_walkSpeed));
    this->_aiComponent->ChangeState(__S(709), false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -2.0f, -6.0f, 0.0f, 4.0f, 4.0f, 4.0f, false);
    ([&]() { auto __t10 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t11 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageBox, ::ProjectZ::InGame::Things::HitType::Enemy, 2))); this->AddComponent(__t10, __t11); }());
    ([&]() { auto __t12 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t13 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* { auto __t15 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(this->_body->BodyBox, ([&]() { auto __t14 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)499, __t14, [__t14](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t14->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())); (__t15->BoomerangMultiplier = true); return __t15; }()))); this->AddComponent(__t12, __t13); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    ([&]() { auto __t16 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t17 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_pushComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(this->_body->BodyBox, ([&]() { auto __t18 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)500, __t18, [__t18](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t18->OnPush(__a0, __a1); }); }())))); this->AddComponent(__t16, __t17); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, this->_sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    ([&]() { auto __t19 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index; auto __t20 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowCSpriteComponent* { auto __t21 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowCSpriteComponent>())->__ctor(this->_sprite); (__t21->Height = ::System::Nullable<float>((float)(1.0f))); (__t21->Rotation = ::System::Nullable<float>((float)(0.1f))); return __t21; }())); this->AddComponent(__t19, __t20); }());
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBeetle::Reset() -> void {
    (this->_sprite->IsVisible = false);
    (this->_damageField->IsActive = false);
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBeetle::OnBurn() -> void {
    this->_animator->Pause();
    (this->_damageField->IsActive = false);
    (this->_hitComponent->IsActive = false);
    (this->_pushComponent->IsActive = false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBeetle::OnMoveCollision(::ProjectZ::InGame::Things::Values_BodyCollision collision) -> void {
    (this->_directionChangeCounter->CurrentTime *= 0.5);
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBeetle::OnHolePull(::Microsoft::Xna::Framework::Vector2 direction, float percentage) -> void {
    if ((!this->_finishedSpawning))
    {
        (this->_body->HoleAbsorption *= 0.25f);
        (this->_body->SpeedMultiply = 1.0f);
        if ((percentage == 0.0f))
        {
            (this->_finishedSpawning = true);
            this->ChangeDirection();
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBeetle::OnHoleAbsorb() -> void {
    if (this->_finishedSpawning)
    {
        (this->_animator->SpeedMultiplier = 2.0f);
        this->_aiFallState->OnHoleAbsorb();
    }
    else
    {
        (this->_body->HoleAbsorption *= 0.25f);
        (this->_body->SpeedMultiply = 1.0f);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBeetle::ChangeDirection() -> void {
    (this->_direction = ::ProjectZ::Game1::RandomNumber->Next(0, 4));
    (this->_body->VelocityTarget = (::ProjectZ::InGame::GameObjects::Base::AnimationHelper::DirectionOffset->at(this->_direction) * this->_walkSpeed));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBeetle::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    if ((type == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact))
    {
        (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3(((direction).X * 2.5f), ((direction).Y * 2.5f), (this->_body->Velocity).Z));
    }
    (this->_finishedSpawning = true);
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBeetle::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    (this->_finishedSpawning = true);
    ::ProjectZ::InGame::Things::Values_HitCollision hit = this->_damageState->OnHit(gameObject, direction, hitType, damage, pieceOfPower);
    if ((this->_damageState->CurrentLives <= 0))
    {
        (this->_damageField->IsActive = false);
        (this->_hitComponent->IsActive = false);
        (this->_pushComponent->IsActive = false);
    }
    return hit;
}

// ---- EnemyDarknutSword.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyDarknutSword::__ctor(::ProjectZ::InGame::Map::Map* map, ::ProjectZ::InGame::GameObjects::Enemies::EnemyDarknut* owner) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyDarknutSword* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->_owner = owner);
    this->_owner->EntityPosition->AddPositionListener(::System::TypeOf<::ProjectZ::InGame::GameObjects::Enemies::EnemyDarknutSword>(), ([&]() { auto __t1 = this; return ::System::Delegate<void(::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition*)>::Method((intptr_t)667, __t1, [__t1](::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition* __a0) -> void { __t1->PositionChange(__a0); }); }()));
    (this->_direction = this->_owner->get_Direction());
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(owner->EntityPosition->get_X(), (owner->EntityPosition->get_Y() - 1.0f), owner->EntityPosition->Z));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-22, -32, 44, 48));
    (this->CanReset = false);
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1136), false));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->get_Animator(), this->get_Sprite(), ::Microsoft::Xna::Framework::Vector2(-8.0f, -15.0f));
    (this->_damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_f_f_f_f_f_f(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 4.0f));
    (this->_collisionBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_f_f_f_f_f_f(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 4.0f));
    this->UpdateBoxes();
    ([&]() { auto __t2 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t3 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(this->_damageBox, ::ProjectZ::InGame::Things::HitType::Enemy, 2))); this->AddComponent(__t2, __t3); }());
    ([&]() { auto __t4 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t5 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(this->_collisionBox, ([&]() { auto __t6 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)668, __t6, [__t6](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t6->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())))); this->AddComponent(__t4, __t5); }());
    ([&]() { auto __t7 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t8 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_pushComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent* { auto __t10 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(this->_damageBox, ([&]() { auto __t9 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)669, __t9, [__t9](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t9->OnPush(__a0, __a1); }); }())); (__t10->RepelParticle = true); return __t10; }()))); this->AddComponent(__t7, __t8); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t11 = this; return ::System::Delegate<void()>::Method((intptr_t)670, __t11, [__t11]() -> void { __t11->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent>())->__ctor(this->get_Sprite(), ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyDarknutSword::PositionChange(::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition* position) -> void {
    this->EntityPosition->Set_Vector2(::Microsoft::Xna::Framework::Vector2(position->get_X(), ((position->get_Y() - position->Z) - 1.0f)));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyDarknutSword::Update() -> void {
    (this->_direction = this->_owner->get_Direction());
    this->UpdateBoxes();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyDarknutSword::UpdateBoxes() -> void {
    ((this->_damageBox->Box).X = ((this->EntityPosition->get_X() - 8.0f) + static_cast<float>((this->get_Animator()->CollisionRectangle).X)));
    ((this->_damageBox->Box).Y = ((this->EntityPosition->get_Y() - 15.0f) + static_cast<float>((this->get_Animator()->CollisionRectangle).Y)));
    ((this->_damageBox->Box).Width = static_cast<float>((this->get_Animator()->CollisionRectangle).Width));
    ((this->_damageBox->Box).Height = static_cast<float>((this->get_Animator()->CollisionRectangle).Height));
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

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyDarknutSword::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    if ((type == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact))
    {
        ((this->_owner->get_Body()->Velocity).X = ((direction).X * 2.5f));
        ((this->_owner->get_Body()->Velocity).Y = ((direction).Y * 2.5f));
    }
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyDarknutSword::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if (((((((hitType == ::ProjectZ::InGame::Things::HitType::MagicRod) || (hitType == ::ProjectZ::InGame::Things::HitType::MagicPowder)) || (hitType == ::ProjectZ::InGame::Things::HitType::Bow)) || (hitType == ::ProjectZ::InGame::Things::HitType::Hookshot)) || (hitType == ::ProjectZ::InGame::Things::HitType::Boomerang)) || ((this->_lastHitTime != 0.0) && ((::ProjectZ::Game1::TotalGameTime - this->_lastHitTime) < 250.0))))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    (this->_lastHitTime = ::ProjectZ::Game1::TotalGameTime);
    ((this->_owner->get_Body()->Velocity).X = ((direction).X * 1.5f));
    ((this->_owner->get_Body()->Velocity).Y = ((direction).Y * 1.5f));
    return static_cast<::ProjectZ::InGame::Things::Values_HitCollision>(152);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyDarknutSword::get_Animator() -> ::ProjectZ::InGame::GameObjects::Base::Animator* {
    return this->_animator;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyDarknutSword::get_Sprite() -> ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* {
    return this->_sprite;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyDarknutSword::get_DamageField() -> ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent* {
    return this->_damageField;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyDarknutSword::get_HitComponent() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* {
    return this->_hitComponent;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyDarknutSword::get_PushComponent() -> ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent* {
    return this->_pushComponent;
}

// ---- EnemyGhini.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGhini::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyGhini* {
    this->_flyHeight = 14.0f;
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::Ghini;
    this->_dropIndex = 9;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1163));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGhini::__ctor_Map_i_i_b_b_s(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, bool mainGhini, bool spawnAnimation, ::System::String* spawnKey) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyGhini* {
    this->_flyHeight = 14.0f;
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::Ghini;
    this->_dropIndex = 9;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->BowWowImmune = true);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), (spawnAnimation ? 0.0f : this->_flyHeight)));
    (this->ResetPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), (spawnAnimation ? 0.0f : this->_flyHeight)));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -32, 16, 32));
    (this->CanReset = true);
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)724, __t1, [__t1]() -> void { __t1->Reset(); }); }()));
    (this->_spawnKey = spawnKey);
    (this->_mainGhini = mainGhini);
    (this->_spawnAnimation = spawnAnimation);
    this->set_IsVisible(mainGhini);
    (this->_triggerField = map->GetField_i_i(posX, posY));
    (this->_centerPosition = ::Microsoft::Xna::Framework::Vector2(static_cast<float>(((this->_triggerField).get_Center()).X), static_cast<float>((((this->_triggerField).get_Center()).Y + 16))));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1164), false));
    this->_animator->Play_s(__S(257));
    (this->_sprite = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition); (__t2->Color = (spawnAnimation ? ::Microsoft::Xna::Framework::Color::get_Transparent() : ::Microsoft::Xna::Framework::Color::get_White())); return __t2; }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t3 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -6, -12, 12, 12, 8); (__t3->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_i_i(posX, posY))); (__t3->FieldLocked = false); (__t3->CollisionTypes = ::ProjectZ::InGame::Things::Values_CollisionTypes::Field); (__t3->AvoidTypes = ::ProjectZ::InGame::Things::Values_CollisionTypes::NPCWall); (__t3->IgnoreHoles = true); (__t3->IgnoresZ = true); return __t3; }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateInit = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateInit->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(64, static_cast<::System::Delegate<void(double)>*>(nullptr), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(723), false);
            return;
        }), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateSpawning = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)725, __t4, [__t4]() -> void { __t4->UpdateSpawning(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateFlying = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)726, __t5, [__t5]() -> void { __t5->UpdateFlying(); }); }()));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->States->Add(__S(755), stateInit);
    this->_aiComponent->States->Add(__S(723), stateSpawning);
    this->_aiComponent->States->Add(__S(885), stateFlying);
    (this->_damageState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState* { auto __t6 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, this->_aiComponent, this->_sprite, this->_lives, this->_dropIndex, true, false, 396); (__t6->IsActive = (!spawnAnimation)); return __t6; }()));
    (this->_damageState->OnDeath = ([&]() { auto __t7 = this; return ::System::Delegate<void(bool)>::Method((intptr_t)727, __t7, [__t7](bool __a0) -> void { __t7->OnDeath(__a0); }); }()));
    this->_aiComponent->ChangeState((spawnAnimation ? __S(755) : __S(885)), false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -3.0f, -10.0f, 0.0f, 6.0f, 6.0f, 4.0f, true);
    ([&]() { auto __t8 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t9 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent* { auto __t10 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageBox, ::ProjectZ::InGame::Things::HitType::Enemy, 4); (__t10->IsActive = (!spawnAnimation)); return __t10; }()))); this->AddComponent(__t8, __t9); }());
    ([&]() { auto __t11 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t12 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* { auto __t14 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(damageBox, ([&]() { auto __t13 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)728, __t13, [__t13](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t13->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())); (__t14->ArrowMultiplier = true); (__t14->BombMultiplier = true); (__t14->BoomerangMultiplier = true); (__t14->MagicRodMultiplier = true); return __t14; }()))); this->AddComponent(__t11, __t12); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, this->_sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::ShadowBodyDrawComponent>())->__ctor(this->EntityPosition)));
    ([&]() { auto __t15 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t16 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_pushComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(damageBox, ([&]() { auto __t17 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)729, __t17, [__t17](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t17->OnPush(__a0, __a1); }); }())))); this->AddComponent(__t15, __t16); }());
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow>())->__ctor_Map_GameObject_i_s(map, static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(924));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGhini::Reset() -> void {
    (this->_damageState->CurrentLives = ::ProjectZ::InGame::GameObjects::EnemyLives::Ghini);
    if (this->_mainGhini)
    {
        this->_aiComponent->ChangeState(__S(885), false);
    }
    else
    {
        if ((this->_spawnAnimation && (!::System::String::IsNullOrEmpty(this->_spawnKey))))
        {
            ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_spawnKey, __S(7));
            this->_aiComponent->ChangeState(__S(755), false);
            this->set_IsVisible(false);
            (this->EntityPosition->Z = 0.0f);
            (this->_sprite->Color = ::Microsoft::Xna::Framework::Color::get_Transparent());
            (this->_damageField->IsActive = false);
            (this->_damageState->IsActive = false);
            (this->_transparency = 0.0f);
            (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGhini::UpdateSpawning() -> void {
    (this->_transparency = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::MoveToTarget_f_f_f(this->_transparency, 1.0f, (::ProjectZ::Game1::TimeMultiplier * 0.15f)));
    (this->_sprite->Color = (::Microsoft::Xna::Framework::Color::get_White() * this->_transparency));
    if (this->_isBeingPushed)
    {
        return;
    }
    (this->EntityPosition->Z += (::ProjectZ::Game1::TimeMultiplier * 0.25f));
    if ((this->EntityPosition->Z >= this->_flyHeight))
    {
        (this->EntityPosition->Z = this->_flyHeight);
        this->_aiComponent->ChangeState(__S(885), false);
        (this->_damageState->IsActive = true);
        (this->_damageField->IsActive = true);
    }
    if ((this->_transparency > 0.5f))
    {
        this->set_IsVisible(true);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGhini::UpdateFlying() -> void {
    (this->_dirChangeCount -= ::ProjectZ::Game1::DeltaTime);
    if ((this->_dirChangeCount <= 0.0f))
    {
        ::Microsoft::Xna::Framework::Vector2 directionToStart = (this->_centerPosition - this->EntityPosition->get_Position());
        double radiusToCenter = ::System::Math::Atan2(static_cast<double>((directionToStart).Y), static_cast<double>((directionToStart).X));
        float maxDistanceX = 85.0f;
        float maxDistanceY = 55.0f;
        float distanceMultiplier = ::System::Math::Clamp(::System::Math::Min(((maxDistanceX - ::System::Math::Abs((directionToStart).X)) / maxDistanceX), ((maxDistanceY - ::System::Math::Abs((directionToStart).Y)) / maxDistanceY)), 0.0f, 1.0f);
        (this->_direction = (radiusToCenter + ((3.141592653589793 - static_cast<double>((static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(0, 628)) / 100.0f))) * static_cast<double>(distanceMultiplier))));
        (this->_dirChangeCount = (static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(750, 1500)) * ((distanceMultiplier * 0.5f) + 0.5f)));
        (this->_rotationDirection = ((static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(-100, 100)) / 1000.0f) * distanceMultiplier));
    }
    (this->_velocity *= static_cast<float>(::System::Math::Pow(0.949999988079071, static_cast<double>(::ProjectZ::Game1::TimeMultiplier))));
    (this->_velocity += ((::Microsoft::Xna::Framework::Vector2(static_cast<float>(::System::Math::Cos(this->_direction)), static_cast<float>(::System::Math::Sin(this->_direction))) * 0.035f) * ::ProjectZ::Game1::TimeMultiplier));
    (this->_direction += static_cast<double>((this->_rotationDirection * ::ProjectZ::Game1::TimeMultiplier)));
    if (((this->_velocity).Length() > 1.75f))
    {
        (this->_velocity).Normalize();
        (this->_velocity *= 1.75f);
    }
    (this->_body->VelocityTarget = this->_velocity);
    this->_animator->Play_s(::System::String::Concat(__S(1128), ::System::ToStr((((this->_body->VelocityTarget).X < 0.0f) ? -1 : 1))));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGhini::OnDeath(bool pieceOfPower) -> void {
    if (this->_mainGhini)
    {
        this->KillOtherGhinies();
    }
    this->_damageState->BaseOnDeath(pieceOfPower);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGhini::KillOtherGhinies() -> void {
    ::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>* findGhiniList = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->Map->Objects->GetGameObjectsWithTag(findGhiniList, ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy, (this->_triggerField).X, (this->_triggerField).Y, (this->_triggerField).Width, (this->_triggerField).Height);
    ::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>* realGhiniList = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    for (::ProjectZ::InGame::GameObjects::Base::GameObject* ghini : ::System::iter(*(findGhiniList)))
    {
        if (((static_cast<::System::Object*>(ghini) != static_cast<::System::Object*>(this)) && ghini->get_IsActive()))
        {
            realGhiniList->Add(ghini);
        }
    }
    if ((realGhiniList->get_Count() == 0))
    {
        return;
    }
    (this->_damageState->DropTableIndex = 15);
    for (::ProjectZ::InGame::GameObjects::Base::GameObject* ghini : ::System::iter(*(realGhiniList)))
    {
        if (((static_cast<::System::Object*>(ghini) != static_cast<::System::Object*>(this)) && ghini->get_IsActive()))
        {
            ::ProjectZ::InGame::GameObjects::Enemies::EnemyGhini* ghiniSmall{};
            if ((((ghiniSmall = dynamic_cast<::ProjectZ::InGame::GameObjects::Enemies::EnemyGhini*>(ghini)) != nullptr)))
            {
                (ghiniSmall->get_AIDamageState()->DropTableIndex = 15);
                ghiniSmall->get_AIComponent()->ChangeState(__S(680), false);
            }
            else
            {
                ::ProjectZ::InGame::GameObjects::Enemies::EnemyGhiniGiant* ghiniGiant{};
                if ((((ghiniGiant = dynamic_cast<::ProjectZ::InGame::GameObjects::Enemies::EnemyGhiniGiant*>(ghini)) != nullptr)))
                {
                    (ghiniGiant->get_AIDamageState()->DropTableIndex = 15);
                    ghiniGiant->get_AIComponent()->ChangeState(__S(680), false);
                }
            }
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGhini::PushedByGrave(bool isPushed) -> void {
    (this->_isBeingPushed = isPushed);
    if (isPushed)
    {
        (this->_velocity = ::Microsoft::Xna::Framework::Vector2::get_Zero());
        (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGhini::MoveWithGrave(::Microsoft::Xna::Framework::Vector2 offset) -> void {
    this->EntityPosition->Set_Vector2((this->EntityPosition->get_Position() + offset));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGhini::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    if ((type == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact))
    {
        (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3(((direction).X * 2.5f), ((direction).Y * 2.5f), (this->_body->Velocity).Z));
    }
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGhini::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* originObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if ((hitType == ::ProjectZ::InGame::Things::HitType::MagicPowder))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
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

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGhini::get_IsSpawning() -> bool {
    return ::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(723));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGhini::get_AIComponent() -> ::ProjectZ::InGame::GameObjects::Base::Components::AiComponent* {
    return this->_aiComponent;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGhini::get_AIDamageState() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState* {
    return this->_damageState;
}

// ---- EnemyNut.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyNut::__ctor(::ProjectZ::InGame::Map::Map* map, ::Microsoft::Xna::Framework::Vector3 position, ::Microsoft::Xna::Framework::Vector3 direction) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyNut* {
    this->_lives = 1;
    this->_dropIndex = 2;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f((position).X, (position).Y, (position).Z));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-6, -48, 12, 48));
    (this->CanReset = true);
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)963, __t1, [__t1]() -> void { __t1->Reset(); }); }()));
    ::Microsoft::Xna::Framework::Vector2 throwDirection = ::Microsoft::Xna::Framework::Vector2((direction).X, (direction).Y);
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_Texture2D_CPosition_Rectangle_Vector2(::ProjectZ::InGame::Graphics::Resources::SprEnemies, this->EntityPosition, ::Microsoft::Xna::Framework::Rectangle(306, 2, 12, 12), ::Microsoft::Xna::Framework::Vector2(-6.0f, -12.0f)));
    (this->_moveSpeed = (throwDirection).Length());
    if ((this->_moveSpeed > 0.0f))
    {
        (this->_moveDirection = (throwDirection / this->_moveSpeed));
    }
    else
    {
        (this->_moveSpeed = 1.0f);
    }
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -6, -12, 12, 12, 8); (__t2->MoveCollision = ([&]() { auto __t3 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)964, __t3, [__t3](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t3->MoveCollision(__a0); }); }())); (__t2->CollisionTypes = ::ProjectZ::InGame::Things::Values_CollisionTypes::Field); (__t2->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_f_f((position).X, (position).Y))); (__t2->Gravity = -0.1f); (__t2->Bounciness = 0.75f); return __t2; }()));
    (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3(0.0f, 0.0f, (direction).Z));
    (this->_body->VelocityTarget = (this->_moveDirection * this->_moveSpeed));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    (this->_damageState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState* { auto __t4 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, this->_aiComponent, this->_sprite, this->_lives, this->_dropIndex, true, true, 396); (__t4->OnBurn = ([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)965, __t5, [__t5]() -> void { __t5->OnBurn(); }); }())); (__t4->OnLiveZeroed = ([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)966, __t6, [__t6]() -> void { __t6->OnLivesZeroed(); }); }())); return __t4; }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* movingState = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t7 = this; return ::System::Delegate<void()>::Method((intptr_t)967, __t7, [__t7]() -> void { __t7->UpdateMoving(); }); }()));
    this->_aiComponent->States->Add(__S(709), movingState);
    this->_aiComponent->ChangeState(__S(709), false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -3.0f, -8.0f, 0.0f, 6.0f, 6.0f, 4.0f, true);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -5.0f, -11.0f, 0.0f, 10.0f, 10.0f, 10.0f, true);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    ([&]() { auto __t8 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t9 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_pushComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(hittableBox, ([&]() { auto __t10 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)968, __t10, [__t10](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t10->OnPush(__a0, __a1); }); }())))); this->AddComponent(__t8, __t9); }());
    ([&]() { auto __t11 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t12 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageBox, ::ProjectZ::InGame::Things::HitType::Enemy, 2))); this->AddComponent(__t11, __t12); }());
    ([&]() { auto __t13 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t14 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* { auto __t16 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableBox, ([&]() { auto __t15 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)969, __t15, [__t15](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t15->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())); (__t16->BoomerangMultiplier = true); return __t16; }()))); this->AddComponent(__t13, __t14); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent>())->__ctor(this->_sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowSpriteComponent* shadow = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowSpriteComponent>())->__ctor_CSprite_Texture2D_CPosition_Rectangle_Vector2_i_i(this->_sprite, ::ProjectZ::InGame::Graphics::Resources::SprShadow, this->EntityPosition, ::Microsoft::Xna::Framework::Rectangle(0, 0, 65, 66), ::Microsoft::Xna::Framework::Vector2(-6.0f, -6.0f), 12, 6);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(shadow));
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow>())->__ctor_Map_GameObject_i_s(map, static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(924));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyNut::Reset() -> void {
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyNut::UpdateMoving() -> void {
    if (this->_isDead)
    {
        return;
    }
    (this->_body->VelocityTarget = (this->_moveDirection * this->_moveSpeed));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyNut::StopMovement() -> void {
    (this->_isDead = true);
    ((this->_body->Velocity).Z = 0.0f);
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_body->Bounciness = 0.0f);
    (this->_body->CollisionTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(1048577));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyNut::OnBurn() -> void {
    (this->_damageField->IsActive = false);
    (this->_hitComponent->IsActive = false);
    (this->_pushComponent->IsActive = false);
    this->StopMovement();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyNut::OnLivesZeroed() -> void {
    this->StopMovement();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyNut::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    if ((type == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact))
    {
        (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3(((direction).X * 2.5f), ((direction).Y * 2.5f), (this->_body->Velocity).Z));
    }
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyNut::MoveCollision(::ProjectZ::InGame::Things::Values_BodyCollision collisionType) -> void {
    if (this->_isDead)
    {
        return;
    }
    (this->_collisionCount++);
    if ((this->_collisionCount > 3))
    {
        this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
        return;
    }
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(194), true, 1.0f, 0.0f, false, 0.0f);
    float angle = (((static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(0, 100)) / 100.0f) * 3.1415927f) * 2.0f);
    (this->_moveDirection = ::Microsoft::Xna::Framework::Vector2(static_cast<float>(::System::Math::Sin(static_cast<double>(angle))), static_cast<float>(::System::Math::Cos(static_cast<double>(angle)))));
    (this->_body->VelocityTarget = (this->_moveDirection * this->_moveSpeed));
    (this->_sprite->SpriteEffect ^= static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(1));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyNut::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    ::ProjectZ::InGame::Things::Values_HitCollision hit = this->_damageState->OnHit(gameObject, direction, hitType, damage, pieceOfPower);
    if ((this->_damageState->CurrentLives <= 0))
    {
        (this->_damageField->IsActive = false);
        (this->_hitComponent->IsActive = false);
        (this->_pushComponent->IsActive = false);
    }
    return hit;
}

// ---- EnemySeaUrchin.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemySeaUrchin::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Enemies::EnemySeaUrchin* {
    this->_moveSpeed = 0.25f;
    this->_collisionDamage = 2;
    this->_dealsDamage = true;
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::SeaUrchin;
    this->_dropIndex = 2;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1278));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemySeaUrchin::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemySeaUrchin* {
    this->_moveSpeed = 0.25f;
    this->_collisionDamage = 2;
    this->_dealsDamage = true;
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::SeaUrchin;
    this->_dropIndex = 2;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->BowWowImmune = true);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->ResetPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -16, 16, 16));
    (this->CanReset = true);
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1139, __t1, [__t1]() -> void { __t1->Reset(); }); }()));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -8, -16, 16, 16, 8); (__t2->Bounciness = 0.25f); (__t2->Drag = 0.85f); (__t2->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_i_i(posX, posY))); (__t2->CollisionTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(1048585)); (__t2->AbsorbPercentage = 0.75f); return __t2; }()));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition);
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1279), false));
    this->_animator->Play_s(__S(96));
    this->_animator->SetFrame(::ProjectZ::Game1::RandomNumber->Next(0, this->_animator->get_CurrentAnimation()->Frames->get_Length()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animatorComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, sprite, ::Microsoft::Xna::Framework::Vector2(-8.0f, -16.0f));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->States->Add(__S(96), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0());
    (this->_damageState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState* { auto __t3 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, this->_aiComponent, sprite, this->_lives, this->_dropIndex, true, true, 396); (__t3->OnBurn = ([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)1140, __t4, [__t4]() -> void { __t4->OnBurn(); }); }())); return __t3; }()));
    this->_aiComponent->ChangeState(__S(96), false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -8.0f, -16.0f, 0.0f, 16.0f, 16.0f, 8.0f, true);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animatorComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    ([&]() { auto __t5 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t6 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* { auto __t8 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableBox, ([&]() { auto __t7 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)1141, __t7, [__t7](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t7->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())); (__t8->BoomerangMultiplier = true); return __t8; }()))); this->AddComponent(__t5, __t6); }());
    ([&]() { auto __t9 = ::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index; auto __t10 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_collisionComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyCollisionComponent>())->__ctor(this->_body, ::ProjectZ::InGame::Things::Values_CollisionTypes::Enemy))); this->AddComponent(__t9, __t10); }());
    ([&]() { auto __t11 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t12 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_pushComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent* { auto __t14 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(this->_body->BodyBox, ([&]() { auto __t13 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)1142, __t13, [__t13](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t13->OnPush(__a0, __a1); }); }())); (__t14->CooldownTime = 0); return __t14; }()))); this->AddComponent(__t11, __t12); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    ([&]() { auto __t15 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index; auto __t16 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowCSpriteComponent* { auto __t17 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowCSpriteComponent>())->__ctor(sprite); (__t17->Height = ::System::Nullable<float>((float)(1.0f))); (__t17->Rotation = ::System::Nullable<float>((float)(0.1f))); return __t17; }())); this->AddComponent(__t15, __t16); }());
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemySeaUrchin::Reset() -> void {
    this->_animator->Continue();
    (this->_hitComponent->IsActive = true);
    (this->_pushComponent->IsActive = true);
    (this->_dealsDamage = true);
    (this->_lastPosition = this->ResetPosition->get_Position());
    this->_aiComponent->ChangeState(__S(96), false);
    this->_aiComponent->ChangeState(__S(96), false);
    if ((static_cast<::System::Object*>(this->_collisionComponent) == static_cast<::System::Object*>(nullptr)))
    {
        ([&]() { auto __t1 = ::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index; auto __t2 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_collisionComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyCollisionComponent>())->__ctor(this->_body, ::ProjectZ::InGame::Things::Values_CollisionTypes::Enemy))); this->AddComponent(__t1, __t2); }());
    }
    else
    {
        (this->_collisionComponent->IsActive = true);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemySeaUrchin::OnBurn() -> void {
    this->_animator->Pause();
    (this->_hitComponent->IsActive = false);
    (this->_pushComponent->IsActive = false);
    (this->_dealsDamage = false);
    this->RemoveComponent(::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index);
    (this->_collisionComponent = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::BodyCollisionComponent*>(nullptr));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemySeaUrchin::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    if ((type != ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Continues))
    {
        return false;
    }
    if ((::ProjectZ::InGame::Map::MapManager::ObjLink->IsBlockingState() && (::ProjectZ::InGame::GameObjects::Base::AnimationHelper::GetDirection(direction, 3.926991f) == ::ProjectZ::InGame::Map::MapManager::ObjLink->Direction)))
    {
        (this->_body->Velocity = (::Microsoft::Xna::Framework::Vector3((direction).X, (direction).Y, 0.0f) * this->_moveSpeed));
        if ((this->_lastPosition != this->EntityPosition->get_Position()))
        {
            (this->_soundCounter -= ::ProjectZ::Game1::DeltaTime);
            if ((this->_soundCounter < 0.0f))
            {
                ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1150), false, 1.0f, 0.0f, false, 0.0f);
                (this->_soundCounter += 75.0f);
            }
        }
        (this->_lastPosition = this->EntityPosition->get_Position());
        return true;
    }
    if (this->_dealsDamage)
    {
        ::ProjectZ::InGame::Map::MapManager::ObjLink->HitPlayer_Vector2_HitType_i_b_d(((-direction) * 2.0f), ::ProjectZ::InGame::Things::HitType::Enemy, this->_collisionDamage, false, 0.0);
    }
    return false;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemySeaUrchin::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    ::ProjectZ::InGame::Things::Values_HitCollision hit = this->_damageState->OnHit(gameObject, direction, hitType, damage, pieceOfPower);
    if ((this->_damageState->CurrentLives <= 0))
    {
        if ((static_cast<::System::Object*>(this->_collisionComponent) != static_cast<::System::Object*>(nullptr)))
        {
            (this->_collisionComponent->IsActive = false);
        }
        (this->_hitComponent->IsActive = false);
        (this->_pushComponent->IsActive = false);
    }
    return hit;
}

// ---- EnemyTorchTrap.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyTorchTrap::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyTorchTrap* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1310));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyTorchTrap::__ctor_Map_i_i_s(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* key) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyTorchTrap* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 8)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -8, 16, 16));
    (this->CanReset = false);
    (this->_fieldRectangle = map->GetField_i_i_i(posX, posY, 16));
    (this->_key = key);
    if ((!::System::String::IsNullOrEmpty(this->_key)))
    {
        this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent>())->__ctor_KeyChangeTemplate(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1246, __t1, [__t1]() -> void { __t1->OnKeyChanged(); }); }()))));
    }
    else
    {
        (this->_isActive = true);
    }
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t2 = this; return ::System::Delegate<void()>::Method((intptr_t)1247, __t2, [__t2]() -> void { __t2->Update(); }); }()))));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyTorchTrap::OnKeyChanged() -> void {
    (this->_isActive = !::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(this->_key), __S(73)));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyTorchTrap::Update() -> void {
    if (((!this->_isActive) || (!(this->_fieldRectangle).Contains(::ProjectZ::InGame::Map::MapManager::ObjLink->get_CenterPosition()))))
    {
        return;
    }
    (this->_fireballCounter += ::ProjectZ::Game1::DeltaTime);
    if ((this->_fireballCounter < 3000.0f))
    {
        return;
    }
    (this->_fireballCounter -= 3000.0f);
    ::Microsoft::Xna::Framework::Vector2 distance = (this->EntityPosition->get_Position() - ::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position());
    if (((distance).Length() < 106.0f))
    {
        this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Enemies::EnemyFireball>())->__ctor(this->Map, static_cast<int32_t>(this->EntityPosition->get_X()), static_cast<int32_t>(this->EntityPosition->get_Y()), 1.25f, false, 0.0)));
    }
}

// ---- EnemyWaterTektite.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyWaterTektite::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyWaterTektite* {
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::WaterTektite;
    this->_dropIndex = 2;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1323));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyWaterTektite::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyWaterTektite* {
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::WaterTektite;
    this->_dropIndex = 2;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->ResetPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -16, 16, 16));
    (this->CanReset = true);
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1285, __t1, [__t1]() -> void { __t1->Reset(); }); }()));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1324), false));
    this->_animator->Play_s(__S(96));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition);
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, sprite, ::Microsoft::Xna::Framework::Vector2(-8.0f, -16.0f));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -7, -14, 14, 12, 8); (__t2->MoveCollision = ([&]() { auto __t3 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)1286, __t3, [__t3](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t3->OnCollision(__a0); }); }())); (__t2->CollisionTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(1048601)); (__t2->AvoidTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(524418)); (__t2->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_i_i(posX, posY))); (__t2->Bounciness = 0.25f); (__t2->AbsorbPercentage = 0.75f); (__t2->Drag = 0.85f); (__t2->IgnoreHeight = true); return __t2; }()));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -3.0f, -10.0f, 0.0f, 6.0f, 6.0f, 4.0f, false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -7.0f, -15.0f, 0.0f, 14.0f, 14.0f, 8.0f, false);
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateMoving = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)1287, __t4, [__t4]() -> void { __t4->UpdateMoving(); }); }()));
    stateMoving->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((this->_movementTimer = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)1288, __t5, [__t5]() -> void { __t5->ToStop(); }); }()), 400, 750))));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateWaiting = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateWaiting->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)1289, __t6, [__t6]() -> void { __t6->ToMoving(); }); }()), 300, 500)));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->States->Add(__S(709), stateMoving);
    this->_aiComponent->States->Add(__S(708), stateWaiting);
    (this->_damageState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState* { auto __t7 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, this->_aiComponent, sprite, this->_lives, this->_dropIndex, true, true, 396); (__t7->OnBurn = ([&]() { auto __t8 = this; return ::System::Delegate<void()>::Method((intptr_t)1290, __t8, [__t8]() -> void { __t8->OnBurn(); }); }())); return __t7; }()));
    ([&]() { auto __t9 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t10 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_pushComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(this->_body->BodyBox, ([&]() { auto __t11 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)1291, __t11, [__t11](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t11->OnPush(__a0, __a1); }); }())))); this->AddComponent(__t9, __t10); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    ([&]() { auto __t12 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t13 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageBox, ::ProjectZ::InGame::Things::HitType::Enemy, 2))); this->AddComponent(__t12, __t13); }());
    ([&]() { auto __t14 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t15 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* { auto __t17 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableBox, ([&]() { auto __t16 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)1292, __t16, [__t16](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t16->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())); (__t17->BoomerangMultiplier = true); return __t17; }()))); this->AddComponent(__t14, __t15); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    ([&]() { auto __t18 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index; auto __t19 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent* { auto __t20 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer); (__t20->WaterOutline = false); return __t20; }())); this->AddComponent(__t18, __t19); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowCSpriteComponent>())->__ctor(sprite)));
    this->ToMoving();
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyWaterTektite::Reset() -> void {
    this->_animator->Continue();
    (this->_damageField->IsActive = true);
    (this->_hitComponent->IsActive = true);
    (this->_pushComponent->IsActive = true);
    this->ToMoving();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyWaterTektite::OnBurn() -> void {
    this->_animator->Pause();
    (this->_damageField->IsActive = false);
    (this->_hitComponent->IsActive = false);
    (this->_pushComponent->IsActive = false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyWaterTektite::OnCollision(::ProjectZ::InGame::Things::Values_BodyCollision collision) -> void {
    this->ToStop();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyWaterTektite::ToMoving() -> void {
    this->_aiComponent->ChangeState(__S(709), false);
    (this->_currentDir = ::ProjectZ::Game1::RandomNumber->Next(0, 4));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyWaterTektite::UpdateMoving() -> void {
    if ((this->_movementTimer->CurrentTime > 100.0))
    {
        (this->_currentSpeed += (0.05f * ::ProjectZ::Game1::TimeMultiplier));
        if ((this->_currentSpeed > 0.75f))
        {
            (this->_currentSpeed = 0.75f);
        }
    }
    else
    {
        (this->_currentSpeed -= (0.05f * ::ProjectZ::Game1::TimeMultiplier));
        if ((this->_currentSpeed < 0.0f))
        {
            (this->_currentSpeed = 0.0f);
        }
    }
    (this->_body->VelocityTarget = (::ProjectZ::InGame::GameObjects::Enemies::EnemyWaterTektite::Directions->at(this->_currentDir) * this->_currentSpeed));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyWaterTektite::ToStop() -> void {
    (this->_currentSpeed = 0.0f);
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    if (::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(709)))
    {
        this->_aiComponent->ChangeState(__S(708), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyWaterTektite::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    if ((type == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact))
    {
        (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3(((direction).X * 2.5f), ((direction).Y * 2.5f), (this->_body->Velocity).Z));
    }
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyWaterTektite::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    ::ProjectZ::InGame::Things::Values_HitCollision hit = this->_damageState->OnHit(gameObject, direction, hitType, damage, pieceOfPower);
    if ((this->_damageState->CurrentLives <= 0))
    {
        (this->_damageField->IsActive = false);
        (this->_hitComponent->IsActive = false);
        (this->_pushComponent->IsActive = false);
    }
    return hit;
}

// ---- MBossKingMoblin.cs
auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossKingMoblin::__ctor_0() -> ::ProjectZ::InGame::GameObjects::MidBoss::MBossKingMoblin* {
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::KingMoblin;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(2451));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossKingMoblin::__ctor_Map_i_i_s_s(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* triggerKey, ::System::String* saveKey) -> ::ProjectZ::InGame::GameObjects::MidBoss::MBossKingMoblin* {
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::KingMoblin;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    if (((!::System::String::IsNullOrEmpty(saveKey)) && ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(saveKey), __S(73))))
    {
        (this->IsDead = true);
        return this;
    }
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-12, -24, 24, 24));
    (this->_triggerKey = triggerKey);
    (this->_saveKey = saveKey);
    (this->_spawnPosition = this->EntityPosition->get_Position());
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(2452), false));
    this->_animator->Play_s(__S(1018));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2(-8.0f, -16.0f));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -10, -16, 20, 16, 8); (__t1->MoveCollision = ([&]() { auto __t2 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)1871, __t2, [__t2](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t2->OnCollision(__a0); }); }())); (__t1->Drag = 0.65f); (__t1->DragAir = 0.95f); (__t1->Gravity = -0.15f); (__t1->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_i_i(posX, posY))); return __t1; }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateWaiting = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t3 = this; return ::System::Delegate<void()>::Method((intptr_t)1872, __t3, [__t3]() -> void { __t3->UpdateWaiting(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateWalk = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)1873, __t4, [__t4]() -> void { __t4->UpdateWalk(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateSpear = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)1874, __t5, [__t5]() -> void { __t5->UpdateSpear(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* statePostSpear = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    statePostSpear->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(500, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)1875, __t6, [__t6]() -> void { __t6->ToWalking(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* statePreAttack = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t7 = this; return ::System::Delegate<void()>::Method((intptr_t)1876, __t7, [__t7]() -> void { __t7->UpdatePreAttack(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateAttack = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateAttack->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(550, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t8 = this; return ::System::Delegate<void()>::Method((intptr_t)1875, __t8, [__t8]() -> void { __t8->ToWalking(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateBounce = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t9 = this; return ::System::Delegate<void()>::Method((intptr_t)1877, __t9, [__t9]() -> void { __t9->UpdateBound(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateLook = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t10 = this; return ::System::Delegate<void()>::Method((intptr_t)1878, __t10, [__t10]() -> void { __t10->UpdateLook(); }); }()));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->States->Add(__S(708), stateWaiting);
    this->_aiComponent->States->Add(__S(232), stateWalk);
    this->_aiComponent->States->Add(__S(2453), stateSpear);
    this->_aiComponent->States->Add(__S(2454), statePostSpear);
    this->_aiComponent->States->Add(__S(710), statePreAttack);
    this->_aiComponent->States->Add(__S(236), stateAttack);
    this->_aiComponent->States->Add(__S(2455), stateBounce);
    this->_aiComponent->States->Add(__S(299), stateLook);
    (this->_damageState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState* { auto __t11 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, this->_aiComponent, this->_sprite, this->_lives, 0, true, false, 396); (__t11->BossHitSound = true); (__t11->ExplosionWidth = 22); (__t11->ExplosionHeight = 18); return __t11; }()));
    this->_damageState->AddBossDamageState(([&]() { auto __t12 = this; return ::System::Delegate<void()>::Method((intptr_t)1879, __t12, [__t12]() -> void { __t12->OnDeath(); }); }()));
    this->_aiComponent->ChangeState(__S(708), false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -10.0f, -14.0f, 0.0f, 20.0f, 14.0f, 8.0f, true);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageCollider = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -7.0f, -11.0f, 0.0f, 14.0f, 11.0f, 8.0f, true);
    (this->_bodyDrawComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, this->_sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer));
    if ((!::System::String::IsNullOrEmpty(this->_triggerKey)))
    {
        this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent>())->__ctor_KeyChangeTemplate(([&]() { auto __t13 = this; return ::System::Delegate<void()>::Method((intptr_t)1880, __t13, [__t13]() -> void { __t13->KeyChanged(); }); }()))));
    }
    ([&]() { auto __t14 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t15 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_pushComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent* { auto __t17 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(this->_body->BodyBox, ([&]() { auto __t16 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)1881, __t16, [__t16](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t16->OnPush(__a0, __a1); }); }())); (__t17->RepelMultiplier = 2.1f); return __t17; }()))); this->AddComponent(__t14, __t15); }());
    ([&]() { auto __t18 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t19 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent* { auto __t20 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageCollider, ::ProjectZ::InGame::Things::HitType::Enemy, 4); (__t20->OnDamagedPlayer = ([&]() { auto __t21 = this; return ::System::Delegate<void()>::Method((intptr_t)1882, __t21, [__t21]() -> void { __t21->OnDamagedPlayer(); }); }())); return __t20; }()))); this->AddComponent(__t18, __t19); }());
    ([&]() { auto __t22 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t23 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* { auto __t25 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableBox, ([&]() { auto __t24 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)1883, __t24, [__t24](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t24->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())); (__t25->ArrowMultiplier = true); (__t25->BombMultiplier = true); (__t25->BoomerangMultiplier = true); (__t25->MagicRodMultiplier = true); return __t25; }()))); this->AddComponent(__t22, __t23); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent>())->__ctor_DrawTemplate_i_CPosition(([&]() { auto __t26 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)1884, __t26, [__t26](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t26->Draw(__a0); }); }()), ::ProjectZ::InGame::Things::Values::LayerPlayer, this->EntityPosition)));
    ([&]() { auto __t27 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index; auto __t28 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent* { auto __t29 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent>())->__ctor(this->_body, this->_sprite); (__t29->ShadowWidth = 16); (__t29->ShadowHeight = 6); return __t29; }())); this->AddComponent(__t27, __t28); }());
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow>())->__ctor_Map_GameObject_i_s(map, static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(839));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossKingMoblin::KeyChanged() -> void {
    if (((this->get_IsActive() && ::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(708))) && ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(this->_triggerKey), __S(73))))
    {
        (this->_endWaiting = true);
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossKingMoblin::OnDamagedPlayer() -> void {
    if (::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(236)))
    {
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1006), true, 1.0f, 0.0f, false, 0.0f);
        this->ToWalking();
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossKingMoblin::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    if ((type != ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact))
    {
        return false;
    }
    float mult = (this->_body->IsGrounded ? 3.5f : 1.5f);
    (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3(((direction).X * mult), ((direction).Y * mult), 0.0f));
    return true;
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossKingMoblin::UpdateWaiting() -> void {
    if (this->_body->IsGrounded)
    {
        if (this->_endWaiting)
        {
            this->ToWalking();
            ::ProjectZ::Game1::GameManager->StartDialogPath(__S(2456));
            return;
        }
        {
            ::Microsoft::Xna::Framework::Vector2 directionToStart = (this->_spawnPosition - this->EntityPosition->get_Position());
            float radiusToCenter = ::System::MathF::Atan2((directionToStart).Y, (directionToStart).X);
            float maxDistanceX = 15.0f;
            float maxDistanceY = 15.0f;
            float distanceMultiplier = ::System::Math::Clamp(::System::Math::Min(((maxDistanceX - ::System::Math::Abs((directionToStart).X)) / maxDistanceX), ((maxDistanceY - ::System::Math::Abs((directionToStart).Y)) / maxDistanceY)), 0.0f, 1.0f);
            double dir = (static_cast<double>(radiusToCenter) + ((3.141592653589793 - static_cast<double>((static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(0, 628)) / 100.0f))) * static_cast<double>(distanceMultiplier)));
            (this->_body->VelocityTarget = ((::Microsoft::Xna::Framework::Vector2(static_cast<float>(::System::Math::Cos(dir)), static_cast<float>(::System::Math::Sin(dir))) * 0.125f) * ::ProjectZ::Game1::TimeMultiplier));
        }
        (this->_direction = ((this->EntityPosition->get_X() < ::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->get_X()) ? 2 : 0));
        this->_animator->Play_s(::System::String::Concat(__S(1041), ::System::ToStr(this->_direction)));
        (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3(0.0f, 0.0f, 1.25f));
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossKingMoblin::ToWalking() -> void {
    this->_aiComponent->ChangeState(__S(232), false);
    (this->_damageField->PushMultiplier = 1.75f);
    (this->_direction = ((this->EntityPosition->get_X() < ::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->get_X()) ? 2 : 0));
    this->_animator->Play_s(::System::String::Concat(__S(1041), ::System::ToStr(this->_direction)));
    (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3(0.0f, 0.0f, 1.25f));
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossKingMoblin::UpdateWalk() -> void {
    if (this->_body->IsGrounded)
    {
        float distance = (::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->get_Y() - this->EntityPosition->get_Y());
        if ((::System::Math::Abs(distance) < 16.0f))
        {
            (this->_direction = ((this->EntityPosition->get_X() < ::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->get_X()) ? 2 : 0));
            if ((((this->_throws >= 2) && (::ProjectZ::Game1::RandomNumber->Next(0, 3) == 0)) || (this->_throws == 4)))
            {
                (this->_throws = 0);
                this->ToPreAttack();
                return;
            }
            if ((::ProjectZ::Game1::RandomNumber->Next(0, 3) == 0))
            {
                (this->_throws++);
                this->ToThrowSpear();
                return;
            }
        }
        this->_animator->Play_s(::System::String::Concat(__S(1041), ::System::ToStr(this->_direction)));
        ::Microsoft::Xna::Framework::Vector2 targetPosition = ::Microsoft::Xna::Framework::Vector2((::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->get_X() + static_cast<float>(((this->_direction == 0) ? 50 : -50))), ::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->get_Y());
        (this->_moveDirection = (targetPosition - this->EntityPosition->get_Position()));
        if ((this->_moveDirection != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
        {
            (this->_moveDirection).Normalize();
        }
        (this->_moveDirection *= 0.5f);
        (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3(0.0f, 0.0f, 1.25f));
    }
    (this->_body->VelocityTarget = this->_moveDirection);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossKingMoblin::ToThrowSpear() -> void {
    this->_aiComponent->ChangeState(__S(2453), false);
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    this->_animator->Play_s(::System::String::Concat(__S(899), ::System::ToStr(this->_direction)));
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossKingMoblin::UpdateSpear() -> void {
    if ((!this->_animator->IsPlaying))
    {
        this->_animator->Play_s(::System::String::Concat(__S(1041), ::System::ToStr(this->_direction)));
        this->_aiComponent->ChangeState(__S(2454), false);
        ::ProjectZ::InGame::GameObjects::Enemies::EnemySpear* spear = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Enemies::EnemySpear>())->__ctor(this->Map, ::Microsoft::Xna::Framework::Vector3(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() - 9.0f), 3.0f), (::ProjectZ::InGame::GameObjects::Base::AnimationHelper::DirectionOffset->at(this->_direction) * 2.0f), this->_direction);
        this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(spear));
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossKingMoblin::ToPreAttack() -> void {
    this->_aiComponent->ChangeState(__S(710), false);
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    this->_animator->Play_s(::System::String::Concat(__S(2457), ::System::ToStr(this->_direction)));
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossKingMoblin::UpdatePreAttack() -> void {
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(194), false, 1.0f, 0.0f, false, 0.0f);
    if ((!this->_animator->IsPlaying))
    {
        this->ToAttack();
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossKingMoblin::ToAttack() -> void {
    this->_aiComponent->ChangeState(__S(236), false);
    (this->_damageField->SingleAxisPush = true);
    (this->_damageField->PushMultiplier = 4.0f);
    (this->_body->VelocityTarget = (::Microsoft::Xna::Framework::Vector2(static_cast<float>(((this->_direction == 0) ? -1 : 1)), 0.0f) * 2.5f));
    this->_animator->Play_s(::System::String::Concat(__S(2458), ::System::ToStr(this->_direction)));
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossKingMoblin::ToBounce() -> void {
    this->_aiComponent->ChangeState(__S(2455), false);
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1006), true, 1.0f, 0.0f, false, 0.0f);
    this->_animator->Play_s(__S(2459));
    (this->_damageField->SingleAxisPush = false);
    (this->_damageField->PushMultiplier = 1.75f);
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3(((this->_direction == 0) ? 1.0f : -1.0f), 0.0f, 1.75f));
    (this->_bounceTime = ::ProjectZ::Game1::TotalGameTime);
    if (::ProjectZ::InGame::Things::GameSettings::ScreenShake)
    {
        ::ProjectZ::Game1::GameManager->ShakeScreen(800, 1.25f, 0.75f, 8.0f, 5.0f, 1, 1);
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossKingMoblin::UpdateBound() -> void {
    if (((this->_bounceTime + 1500.0) < ::ProjectZ::Game1::TotalGameTime))
    {
        this->ToLook();
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossKingMoblin::ToLook() -> void {
    this->_aiComponent->ChangeState(__S(299), false);
    this->_animator->Play_s(::System::String::Concat(__S(2460), ::System::ToStr(this->_direction)));
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossKingMoblin::UpdateLook() -> void {
    if ((!this->_animator->IsPlaying))
    {
        this->ToWalking();
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossKingMoblin::OnDeath() -> void {
    if ((!::System::String::IsNullOrEmpty(this->_saveKey)))
    {
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_saveKey, __S(73));
    }
    ::ProjectZ::Game1::GameManager->StartDialogPath(__S(2461));
    ::ProjectZ::Game1::AudioManager->SetMusicFadeTransition(37, 0, 350.0f);
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1343), true, 1.0f, 0.0f, false, 0.0f);
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonFairy>())->__ctor_Map_i_i_i_s(this->Map, static_cast<int32_t>(this->EntityPosition->get_X()), static_cast<int32_t>(this->EntityPosition->get_Y()), 8, static_cast<::System::String*>(nullptr))));
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossKingMoblin::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    this->_bodyDrawComponent->Draw->Invoke(spriteBatch);
    if ((::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(2455)) || ::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(677))))
    {
        ::Microsoft::Xna::Framework::Rectangle sourceRectangle = ::Microsoft::Xna::Framework::Rectangle(188, 11, 4, 4);
        ::Microsoft::Xna::Framework::Vector2 distance = ::Microsoft::Xna::Framework::Vector2((static_cast<float>(::System::Math::Sin((::ProjectZ::Game1::TotalGameTime / 100.0))) * 8.0f), (static_cast<float>(::System::Math::Cos((::ProjectZ::Game1::TotalGameTime / 100.0))) * 3.0f));
        spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprMidBoss, ::Microsoft::Xna::Framework::Vector2(((this->EntityPosition->get_X() + (distance).X) - 2.0f), ((((this->EntityPosition->get_Y() - this->EntityPosition->Z) - 18.0f) + (distance).Y) - 2.0f)), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(sourceRectangle)), ::Microsoft::Xna::Framework::Color::get_White());
        spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprMidBoss, ::Microsoft::Xna::Framework::Vector2(((this->EntityPosition->get_X() - (distance).X) - 2.0f), ((((this->EntityPosition->get_Y() - this->EntityPosition->Z) - 18.0f) - (distance).Y) - 2.0f)), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(sourceRectangle)), ::Microsoft::Xna::Framework::Color::get_White());
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossKingMoblin::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if ((::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(677)) || ::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(391))))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::Enemy;
    }
    if (!::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(2455)))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::RepellingParticle;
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

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossKingMoblin::OnCollision(::ProjectZ::InGame::Things::Values_BodyCollision direction) -> void {
    if ((((direction & ::ProjectZ::InGame::Things::Values_BodyCollision::Horizontal) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)) && ::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(236))))
    {
        this->ToBounce();
    }
}

// ---- ObjGrandmother.cs
auto ::ProjectZ::InGame::GameObjects::NPCs::ObjGrandmother::__ctor_0() -> ::ProjectZ::InGame::GameObjects::NPCs::ObjGrandmother* {
    this->_direction = -1;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(2177));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjGrandmother::__ctor_Map_i_i_s_s(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* spawnCondition, ::System::String* dialogId) -> ::ProjectZ::InGame::GameObjects::NPCs::ObjGrandmother* {
    this->_direction = -1;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    ::ProjectZ::InGame::SaveLoad::ConditionNode* condition = ::ProjectZ::InGame::SaveLoad::SaveCondition::GetConditionNode(spawnCondition);
    if ((!condition->Check()))
    {
        (this->IsDead = true);
        return this;
    }
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -16, 16, 16));
    (this->_dialogId = dialogId);
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(2628), false));
    this->_animator->Play_s(__S(2629));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition);
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, sprite, ::Microsoft::Xna::Framework::Vector2::get_Zero());
    ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* body = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -7, -12, 14, 12, 8);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyCollisionComponent>())->__ctor(body, static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(278529))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::InteractComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::InteractComponent>())->__ctor((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, -7.0f, -12.0f, 14.0f, 12.0f, 8.0f), ([&]() { auto __t1 = this; return ::System::Delegate<bool()>::Method((intptr_t)2122, __t1, [__t1]() -> bool { return __t1->Interact(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t2 = this; return ::System::Delegate<void()>::Method((intptr_t)2123, __t2, [__t2]() -> void { __t2->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(body, sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent>())->__ctor(body, sprite)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent>())->__ctor_KeyChangeTemplate(([&]() { auto __t3 = this; return ::System::Delegate<void()>::Method((intptr_t)2124, __t3, [__t3]() -> void { __t3->OnKeyChange(); }); }()))));
    if (::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s_s(__S(2630), __S(7)), __S(73)))
    {
        (this->_missingBroomState = true);
        this->_animator->Play_s(__S(2630));
        (this->_objBroom = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_s_s_b(map, (posX + 8), (posY + 16), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(2631), __S(2632), false));
    }
    return this;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjGrandmother::OnKeyChange() -> void {
    ::System::String* showBroomValue = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s_s(__S(2633), __S(7));
    if (((!this->_showBroom) && ::System::String::op_Equality(showBroomValue, __S(73))))
    {
        (this->_showBroom = true);
        this->_animator->Play_s(__S(2632));
        this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_objBroom));
    }
    if ((this->_showBroom && ::System::String::op_Equality(showBroomValue, __S(7))))
    {
        (this->_missingBroomState = false);
        (this->_showBroom = false);
        this->_animator->Play_s(::System::String::Concat(__S(1132), ::System::ToStr(this->_direction)));
        this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_objBroom));
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjGrandmother::Update() -> void {
    if (this->_missingBroomState)
    {
        return;
    }
    ::ProjectZ::Base::RectangleF box = ::ProjectZ::Base::RectangleF(((this->EntityPosition->get_X() - static_cast<float>((16 * this->_direction))) - 8.0f), (this->EntityPosition->get_Y() - 32.0f), 16.0f, 48.0f);
    if ((::ProjectZ::InGame::Map::MapManager::ObjLink->get_BodyRectangle()).Intersects(box))
    {
        (this->_direction = ((this->EntityPosition->get_X() < ::ProjectZ::InGame::Map::MapManager::ObjLink->get_PosX()) ? 1 : -1));
        this->_animator->Play_s(::System::String::Concat(__S(1132), ::System::ToStr(this->_direction)));
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjGrandmother::Interact() -> bool {
    ::ProjectZ::Game1::GameManager->StartDialogPath(this->_dialogId);
    return true;
}

// ---- ObjMermaid.cs
auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMermaid::__ctor_0() -> ::ProjectZ::InGame::GameObjects::NPCs::ObjMermaid* {
    this->_jumpCounter = 4;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(2188));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMermaid::__ctor_Map_i_i_s(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* spawnCondition) -> ::ProjectZ::InGame::GameObjects::NPCs::ObjMermaid* {
    this->_jumpCounter = 4;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    if (((!::System::String::IsNullOrEmpty(spawnCondition)) && (!::ProjectZ::InGame::SaveLoad::SaveCondition::CheckCondition(spawnCondition))))
    {
        (this->IsDead = true);
        return this;
    }
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -16, 16, 16));
    (this->_spawnPosition = this->EntityPosition->get_Position());
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(2716), false));
    this->_animator->Play_s(__S(96));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    (this->_animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2::get_Zero()));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -7, -10, 14, 10, 8); (__t1->Gravity = -0.075f); return __t1; }()));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateIdle = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t2 = this; return ::System::Delegate<void()>::Method((intptr_t)2157, __t2, [__t2]() -> void { __t2->UpdateIdle(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateDive = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t4 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t3 = this; return ::System::Delegate<void()>::Method((intptr_t)2158, __t3, [__t3]() -> void { __t3->UpdateLeave(); }); }())); (__t4->Init = ([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)2159, __t5, [__t5]() -> void { __t5->InitLeave(); }); }())); return __t4; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateHidden = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateHidden->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(1000, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)2160, __t6, [__t6]() -> void { __t6->EndHidden(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateJump = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t8 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t7 = this; return ::System::Delegate<void()>::Method((intptr_t)2161, __t7, [__t7]() -> void { __t7->UpdateJump(); }); }())); (__t8->Init = ([&]() { auto __t9 = this; return ::System::Delegate<void()>::Method((intptr_t)2162, __t9, [__t9]() -> void { __t9->InitJump(); }); }())); return __t8; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateJumpHidden = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateJumpHidden->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(1000, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t10 = this; return ::System::Delegate<void()>::Method((intptr_t)2163, __t10, [__t10]() -> void { __t10->EndJumpHidden(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateSitHidden = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t12 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t11 = this; return ::System::Delegate<void()>::Method((intptr_t)2164, __t11, [__t11]() -> void { __t11->UpdateSitHidden(); }); }())); (__t12->Init = ([&]() { auto __t13 = this; return ::System::Delegate<void()>::Method((intptr_t)2165, __t13, [__t13]() -> void { __t13->InitSitHidden(); }); }())); return __t12; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateSitJump = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t15 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t14 = this; return ::System::Delegate<void()>::Method((intptr_t)2166, __t14, [__t14]() -> void { __t14->UpdateSitJump(); }); }())); (__t15->Init = ([&]() { auto __t16 = this; return ::System::Delegate<void()>::Method((intptr_t)2167, __t16, [__t16]() -> void { __t16->InitSitJump(); }); }())); return __t15; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateSit = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t17 = this; return ::System::Delegate<void()>::Method((intptr_t)2168, __t17, [__t17]() -> void { __t17->UpdateSit(); }); }()));
    this->_aiComponent->States->Add(__S(96), stateIdle);
    this->_aiComponent->States->Add(__S(2717), stateDive);
    this->_aiComponent->States->Add(__S(759), stateHidden);
    this->_aiComponent->States->Add(__S(1087), stateJump);
    this->_aiComponent->States->Add(__S(2718), stateJumpHidden);
    this->_aiComponent->States->Add(__S(2719), stateSitHidden);
    this->_aiComponent->States->Add(__S(2720), stateSitJump);
    this->_aiComponent->States->Add(__S(273), stateSit);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent>())->__ctor_KeyChangeTemplate(([&]() { auto __t18 = this; return ::System::Delegate<void()>::Method((intptr_t)2169, __t18, [__t18]() -> void { __t18->OnKeyChange(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    ([&]() { auto __t19 = ::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index; auto __t20 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_collisionComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BoxCollisionComponent>())->__ctor(this->_body->BodyBox, ::ProjectZ::InGame::Things::Values_CollisionTypes::Enemy))); this->AddComponent(__t19, __t20); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::InteractComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::InteractComponent>())->__ctor(this->_body->BodyBox, ([&]() { auto __t21 = this; return ::System::Delegate<bool()>::Method((intptr_t)2170, __t21, [__t21]() -> bool { return __t21->Interact(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    ([&]() { auto __t22 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index; auto __t23 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_drawComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, this->_sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer))); this->AddComponent(__t22, __t23); }());
    if (::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s_s(__S(2721), __S(7)), __S(7)))
    {
        this->_aiComponent->ChangeState(__S(96), false);
    }
    else
    {
        this->_aiComponent->ChangeState(__S(2719), false);
    }
    return this;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMermaid::InitSitHidden() -> void {
    (this->_drawComponent->IsActive = false);
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMermaid::UpdateSitHidden() -> void {
    ::Microsoft::Xna::Framework::Vector2 playerDistance = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - this->EntityPosition->get_Position());
    if (((playerDistance).Length() < 64.0f))
    {
        this->_aiComponent->ChangeState(__S(2720), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMermaid::InitSitJump() -> void {
    (this->_sitPosition = ::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() - 16.0f)));
    (this->_drawComponent->IsActive = true);
    ((this->_body->Velocity).Z = 1.5f);
    (this->_body->Gravity = -0.05f);
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(692), true, 1.0f, 0.0f, false, 0.0f);
    this->Splash();
    this->_animator->Play_s(__S(2722));
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMermaid::UpdateSitJump() -> void {
    ::Microsoft::Xna::Framework::Vector2 newPosition = ::Microsoft::Xna::Framework::Vector2::Lerp(this->EntityPosition->get_Position(), this->_sitPosition, (0.075f * ::ProjectZ::Game1::TimeMultiplier));
    this->EntityPosition->Set_Vector2(newPosition);
    if (this->_body->IsGrounded)
    {
        (this->_sitDirection = ((::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->get_X() < this->EntityPosition->get_X()) ? -1 : 1));
        this->_animator->Play_s(::System::String::Concat(__S(2616), ::System::ToStr(this->_sitDirection)));
        this->_aiComponent->ChangeState(__S(273), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMermaid::UpdateSit() -> void {
    ::Microsoft::Xna::Framework::Vector2 playerDistance = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - this->EntityPosition->get_Position());
    if (((playerDistance).Length() < 64.0f))
    {
        if ((::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->get_X() < (this->EntityPosition->get_X() - static_cast<float>((this->_sitDirection * 4)))))
        {
            (this->_sitDirection = -1);
            this->_animator->Play_s(::System::String::Concat(__S(2616), ::System::ToStr(this->_sitDirection)));
        }
        if ((::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->get_X() > (this->EntityPosition->get_X() - static_cast<float>((this->_sitDirection * 4)))))
        {
            (this->_sitDirection = 1);
            this->_animator->Play_s(::System::String::Concat(__S(2616), ::System::ToStr(this->_sitDirection)));
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMermaid::InitJump() -> void {
    (this->_leave = true);
    this->Splash();
    (this->_drawComponent->IsActive = true);
    (this->_collisionComponent->IsActive = true);
    (this->_body->IsGrounded = false);
    ((this->_body->Velocity).Z = 1.25f);
    int32_t tries = 10;
    ::Microsoft::Xna::Framework::Vector2 velocity = ::Microsoft::Xna::Framework::Vector2::get_Zero();
    float dirRadiant = (((static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(0, 100)) / 100.0f) * 3.1415927f) * 2.0f);
    while ((tries > 0))
    {
        (tries--);
        (velocity = ::Microsoft::Xna::Framework::Vector2(::System::MathF::Sin(dirRadiant), ::System::MathF::Cos(dirRadiant)));
        if ((((((this->Map->GetFieldState_Vector2(((this->EntityPosition->get_Position() + ::Microsoft::Xna::Framework::Vector2(-3.0f, -6.0f)) + (velocity * 14.0f))) & ::ProjectZ::InGame::Map::MapStates_FieldStates::DeepWater) != static_cast<::ProjectZ::InGame::Map::MapStates_FieldStates>(0)) && ((this->Map->GetFieldState_Vector2(((this->EntityPosition->get_Position() + ::Microsoft::Xna::Framework::Vector2(3.0f, -6.0f)) + (velocity * 14.0f))) & ::ProjectZ::InGame::Map::MapStates_FieldStates::DeepWater) != static_cast<::ProjectZ::InGame::Map::MapStates_FieldStates>(0))) && ((this->Map->GetFieldState_Vector2(((this->EntityPosition->get_Position() + ::Microsoft::Xna::Framework::Vector2(-3.0f, 0.0f)) + (velocity * 14.0f))) & ::ProjectZ::InGame::Map::MapStates_FieldStates::DeepWater) != static_cast<::ProjectZ::InGame::Map::MapStates_FieldStates>(0))) && ((this->Map->GetFieldState_Vector2(((this->EntityPosition->get_Position() + ::Microsoft::Xna::Framework::Vector2(3.0f, 0.0f)) + (velocity * 14.0f))) & ::ProjectZ::InGame::Map::MapStates_FieldStates::DeepWater) != static_cast<::ProjectZ::InGame::Map::MapStates_FieldStates>(0))))
        {
            break;
        }
        (dirRadiant += 0.62831855f);
    }
    (this->_body->VelocityTarget = (velocity * 0.45f));
    this->_animationComponent->set_MirroredH(((velocity).X < 0.0f));
    this->_animator->Play_s(__S(1087));
    (this->_jumpCounter--);
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1115), true, 1.0f, 0.0f, false, 0.0f);
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMermaid::UpdateJump() -> void {
    if (this->_body->IsGrounded)
    {
        (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
        this->_aiComponent->ChangeState(__S(2717), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMermaid::EndJumpHidden() -> void {
    this->_aiComponent->ChangeState(__S(1087), false);
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMermaid::UpdateIdle() -> void {
    ::Microsoft::Xna::Framework::Vector2 playerDistance = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - this->EntityPosition->get_Position());
    float distance = (playerDistance).Length();
    if ((distance < 128.0f))
    {
        if ((::System::MathF::Abs((playerDistance).X) > 8.0f))
        {
            this->_animationComponent->set_MirroredH(((playerDistance).X > 0.0f));
        }
    }
    if ((distance < 18.0f))
    {
        if ((::ProjectZ::InGame::Map::MapManager::ObjLink->IsDiving() && (!::ProjectZ::Game1::GameManager->DialogIsRunning())))
        {
            ::ProjectZ::Game1::GameManager->StartDialogPath(__S(2723));
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMermaid::InitLeave() -> void {
    this->_animator->Play_s(__S(733));
    if (::ProjectZ::InGame::Map::MapManager::ObjLink->IsDiving())
    {
        ::ProjectZ::InGame::Map::MapManager::ObjLink->ShortenDive();
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMermaid::UpdateLeave() -> void {
    if ((!this->_animator->IsPlaying))
    {
        this->Splash();
        (this->_drawComponent->IsActive = false);
        (this->_collisionComponent->IsActive = false);
        if ((!this->_leave))
        {
            this->_aiComponent->ChangeState(__S(759), false);
            float posX = (((this->_spawnPosition).X - this->EntityPosition->get_X()) / 48.0f);
            float offsetX = (::System::fmod_((posX + static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(1, 3))), 3.0f) * 48.0f);
            this->EntityPosition->Set_Vector2(::Microsoft::Xna::Framework::Vector2(((this->_spawnPosition).X - offsetX), (this->_spawnPosition).Y));
        }
        else
        {
            if ((0 < this->_jumpCounter))
            {
                this->_aiComponent->ChangeState(__S(2718), false);
            }
            else
            {
                this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
            }
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMermaid::EndHidden() -> void {
    this->Splash();
    this->_animator->Play_s(__S(96));
    (this->_drawComponent->IsActive = true);
    (this->_collisionComponent->IsActive = true);
    this->_aiComponent->ChangeState(__S(96), false);
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMermaid::OnKeyChange() -> void {
    ::System::String* diveKey = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(__S(2723));
    if (((!::System::String::IsNullOrEmpty(diveKey)) && ::System::String::op_Equality(diveKey, __S(73))))
    {
        ::ProjectZ::Game1::GameManager->SaveManager->RemoveString(__S(2723));
        this->_aiComponent->ChangeState(__S(2717), false);
    }
    ::System::String* jumpKey = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(__S(2724));
    if (((!::System::String::IsNullOrEmpty(jumpKey)) && ::System::String::op_Equality(jumpKey, __S(73))))
    {
        ::ProjectZ::Game1::GameManager->SaveManager->RemoveString(__S(2724));
        this->_aiComponent->ChangeState(__S(1087), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMermaid::Interact() -> bool {
    ::ProjectZ::Game1::GameManager->StartDialogPath(__S(2725));
    return true;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMermaid::Splash() -> void {
    ::ProjectZ::InGame::GameObjects::Effects::ObjAnimator* objSplash = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_i_i_s_s_b(this->Map, static_cast<int32_t>(this->EntityPosition->get_X()), static_cast<int32_t>(this->EntityPosition->get_Y()), 0, 0, ::ProjectZ::InGame::Things::Values::LayerBottom, __S(693), __S(96), true);
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(objSplash));
}

// ---- ObjBridge.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjBridge::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Things::ObjBridge* {
    this->_workers = ::System::Array<::ProjectZ::InGame::GameObjects::NPCs::ObjMonkeyWorker*>::New(7);
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1439));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjBridge::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Things::ObjBridge* {
    this->_workers = ::System::Array<::ProjectZ::InGame::GameObjects::NPCs::ObjMonkeyWorker*>::New(7);
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->_sourceRectangle = ::ProjectZ::InGame::Graphics::Resources::SourceRectangle(__S(1439)));
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>((posY + 48)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(0, -48, 16, 48));
    ::System::String* value = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(__S(1440));
    bool finished = ::System::String::op_Equality(value, __S(464));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent>())->__ctor_DrawTemplate_i_CPosition(([&]() { auto __t1 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)1455, __t1, [__t1](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t1->Draw(__a0); }); }()), ::ProjectZ::InGame::Things::Values::LayerBottom, this->EntityPosition)));
    (value = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s_s(__S(1441), __S(7)));
    (this->_stickCollected = ::System::String::op_Equality(value, __S(73)));
    if ((!this->_stickCollected))
    {
        this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent>())->__ctor_KeyChangeTemplate(([&]() { auto __t2 = this; return ::System::Delegate<void()>::Method((intptr_t)1456, __t2, [__t2]() -> void { __t2->KeyChanged(); }); }()))));
    }
    if (finished)
    {
        this->SpawnStick();
        (this->_counter = 7500.0f);
        return this;
    }
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t3 = this; return ::System::Delegate<void()>::Method((intptr_t)1457, __t3, [__t3]() -> void { __t3->Update(); }); }()))));
    ::Microsoft::Xna::Framework::Rectangle field = map->GetField_i_i(posX, posY);
    {
        int32_t i = 0;
        for (; (i < this->_workers->get_Length()); (i++))
        {
            float randomDir = (((static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(0, 50)) / 50.0f) * 3.1415927f) * 2.0f);
            ::Microsoft::Xna::Framework::Vector2 startPosition = (::Microsoft::Xna::Framework::Vector2((this->EntityPosition->get_X() + 8.0f), (this->EntityPosition->get_Y() - 24.0f)) + (::Microsoft::Xna::Framework::Vector2(::System::MathF::Sin(randomDir), ::System::MathF::Cos(randomDir)) * 150.0f));
            ::Microsoft::Xna::Framework::Vector2 workPosition = ::Microsoft::Xna::Framework::Vector2((this->EntityPosition->get_X() + 8.0f), (this->EntityPosition->get_Y() - (36.0f * (static_cast<float>(i) / 6.0f))));
            (this->_workers->at(i) = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::NPCs::ObjMonkeyWorker>())->__ctor(map, field, startPosition, workPosition, startPosition));
        }
    }
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjBridge::KeyChanged() -> void {
    ::System::String* value = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(__S(1440));
    if (((!this->_spawnedMonkeys) && ::System::String::op_Equality(value, __S(88))))
    {
        (this->_isRunning = true);
        (this->_spawnedMonkeys = true);
        {
            int32_t i = 0;
            for (; (i < this->_workers->get_Length()); (i++))
            {
                this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_workers->at(i)));
                this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_workers->at(i)));
            }
        }
    }
    (value = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(__S(1441)));
    if ((::System::String::op_Equality(value, __S(73)) && (!this->_removeCollider)))
    {
        (this->_removeCollider = true);
        this->RemoveCollider();
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjBridge::SpawnStick() -> void {
    ::ProjectZ::InGame::GameObjects::Things::ObjItem* objStick = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjItem>())->__ctor_Map_i_i_s_s_s_s_b(this->Map, static_cast<int32_t>(this->EntityPosition->get_X()), (static_cast<int32_t>(this->EntityPosition->get_Y()) - 32), __S(0), __S(1441), __S(499), static_cast<::System::String*>(nullptr), false);
    (this->_collider = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjCollider>())->__ctor_Map_i_i_b_Color_CollisionTypes_RectangleA(this->Map, static_cast<int32_t>(this->EntityPosition->get_X()), (static_cast<int32_t>(this->EntityPosition->get_Y()) - 48), false, ::Microsoft::Xna::Framework::Color::get_Red(), ::ProjectZ::InGame::Things::Values_CollisionTypes::Normal, ::System::Array<::Microsoft::Xna::Framework::Rectangle>::Of({::Microsoft::Xna::Framework::Rectangle(0, 0, 16, 16)})));
    if ((!objStick->IsDead))
    {
        this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(objStick));
        this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_collider));
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjBridge::RemoveCollider() -> void {
    if ((static_cast<::System::Object*>(this->_collider) != static_cast<::System::Object*>(nullptr)))
    {
        this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_collider));
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjBridge::Update() -> void {
    if ((!this->_isRunning))
    {
        return;
    }
    (this->_counter += ::ProjectZ::Game1::DeltaTime);
    if ((this->_counter > 7500.0f))
    {
        (this->_isRunning = false);
        ::ProjectZ::Game1::GameManager->StartDialogPath(__S(1442));
        this->SpawnStick();
        {
            int32_t i = 0;
            for (; (i < this->_workers->get_Length()); (i++))
            {
                this->_workers->at(i)->ToLeave();
            }
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjBridge::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    if ((this->_counter > 5000.0f))
    {
        spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::get_SprObjects(), ::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() - 48.0f)), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(this->_sourceRectangle)), ::Microsoft::Xna::Framework::Color::get_White());
    }
    if ((this->_counter > 7000.0f))
    {
        spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::get_SprObjects(), ::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() - 32.0f)), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(this->_sourceRectangle)), ::Microsoft::Xna::Framework::Color::get_White());
    }
    if ((this->_counter > 6000.0f))
    {
        spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::get_SprObjects(), ::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() - 16.0f)), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(this->_sourceRectangle)), ::Microsoft::Xna::Framework::Color::get_White());
    }
}

// ---- ObjCollider.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjCollider::__ctor_Map_i_i_b_Color_CollisionTypes_RectangleA(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, bool grabComponent, ::Microsoft::Xna::Framework::Color editorColor, ::ProjectZ::InGame::Things::Values_CollisionTypes type, ::System::Array<::Microsoft::Xna::Framework::Rectangle>* rectangles) -> ::ProjectZ::InGame::GameObjects::Things::ObjCollider* {
    this->_editorColor = (::Microsoft::Xna::Framework::Color::get_DarkRed() * 0.65f);
    this->_level = -1;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EditorIconSource = ::Microsoft::Xna::Framework::Rectangle(0, 0, 16, 16));
    (this->_editorColor = editorColor);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(0, 0, 16, 16));
    this->set_CollisionBoxes(::System::Array<::ProjectZ::Base::Box>::New(rectangles->get_Length()));
    {
        int32_t i = 0;
        for (; (i < rectangles->get_Length()); (i++))
        {
            (this->get_CollisionBoxes()->at(i) = ::ProjectZ::Base::Box(static_cast<float>((posX + (rectangles->at(i)).X)), static_cast<float>((posY + (rectangles->at(i)).Y)), 0.0f, static_cast<float>((rectangles->at(i)).Width), static_cast<float>((rectangles->at(i)).Height), 16.0f));
            if (grabComponent)
            {
                ([&]() { auto __t1 = ::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent::Index; auto __t2 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent* { auto __t3 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent>())->__ctor((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CRectangle>())->__ctor_CPosition_Rectangle_b(this->EntityPosition, ::Microsoft::Xna::Framework::Rectangle(((rectangles->at(i)).X + 1), ((rectangles->at(i)).Y + 1), ((rectangles->at(i)).Width - 2), ((rectangles->at(i)).Height - 2)), false), static_cast<::System::Delegate<::Microsoft::Xna::Framework::Vector3()>*>(nullptr), static_cast<::System::Delegate<bool(::Microsoft::Xna::Framework::Vector3)>*>(nullptr), static_cast<::System::Delegate<void(::Microsoft::Xna::Framework::Vector2)>*>(nullptr)); (__t3->IsCollision = true); return __t3; }())); this->AddComponent(__t1, __t2); }());
            }
        }
    }
    ([&]() { auto __t4 = ::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index; auto __t5 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent* { auto __t7 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent>())->__ctor_CollisionTemplate(([&]() { auto __t6 = this; return ::System::Delegate<bool(::ProjectZ::Base::Box, int32_t, int32_t, ::ProjectZ::Base::Box&)>::Method((intptr_t)1497, __t6, [__t6](::ProjectZ::Base::Box __a0, int32_t __a1, int32_t __a2, ::ProjectZ::Base::Box& __a3) -> bool { return __t6->MultiBoxCollision(__a0, __a1, __a2, __a3); }); }())); (__t7->CollisionType = type); return __t7; }())); this->AddComponent(__t4, __t5); }());
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjCollider::__ctor_Map_i_i_b_i_Rectangle_CollisionTypes_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, bool grabComponent, int32_t height, ::Microsoft::Xna::Framework::Rectangle rectangle, ::ProjectZ::InGame::Things::Values_CollisionTypes type, int32_t level) -> ::ProjectZ::InGame::GameObjects::Things::ObjCollider* {
    this->_editorColor = (::Microsoft::Xna::Framework::Color::get_DarkRed() * 0.65f);
    this->_level = -1;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    if ((type == ::ProjectZ::InGame::Things::Values_CollisionTypes::NonWater))
    {
        (this->_editorColor = (::Microsoft::Xna::Framework::Color::get_DarkBlue() * 0.65f));
    }
    (this->EditorIconSource = ::Microsoft::Xna::Framework::Rectangle(0, 0, 16, 16));
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(0, 0, 16, 16));
    (this->_level = level);
    (this->_singleCollisionBox = ::ProjectZ::Base::Box(static_cast<float>((posX + (rectangle).X)), static_cast<float>((posY + (rectangle).Y)), 0.0f, static_cast<float>((rectangle).Width), static_cast<float>((rectangle).Height), static_cast<float>(height)));
    ([&]() { auto __t1 = ::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index; auto __t2 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent* { auto __t4 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent>())->__ctor_CollisionTemplate(([&]() { auto __t3 = this; return ::System::Delegate<bool(::ProjectZ::Base::Box, int32_t, int32_t, ::ProjectZ::Base::Box&)>::Method((intptr_t)1498, __t3, [__t3](::ProjectZ::Base::Box __a0, int32_t __a1, int32_t __a2, ::ProjectZ::Base::Box& __a3) -> bool { return __t3->SingleBoxCollision(__a0, __a1, __a2, __a3); }); }())); (__t4->CollisionType = type); return __t4; }())); this->AddComponent(__t1, __t2); }());
    if (grabComponent)
    {
        ([&]() { auto __t5 = ::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent::Index; auto __t6 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent* { auto __t7 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent>())->__ctor((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CRectangle>())->__ctor_CPosition_Rectangle_b(this->EntityPosition, ::Microsoft::Xna::Framework::Rectangle(1, 1, 14, 14), false), static_cast<::System::Delegate<::Microsoft::Xna::Framework::Vector3()>*>(nullptr), static_cast<::System::Delegate<bool(::Microsoft::Xna::Framework::Vector3)>*>(nullptr), static_cast<::System::Delegate<void(::Microsoft::Xna::Framework::Vector2)>*>(nullptr)); (__t7->IsCollision = true); return __t7; }())); this->AddComponent(__t5, __t6); }());
    }
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjCollider::MultiBoxCollision(::ProjectZ::Base::Box box, int32_t dir, int32_t level, ::ProjectZ::Base::Box& collidingBox) -> bool {
    for (::ProjectZ::Base::Box singleBox : ::System::iter(*(this->get_CollisionBoxes())))
    {
        if ((singleBox).Intersects(box))
        {
            (collidingBox = singleBox);
            return true;
        }
    }
    return false;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjCollider::SingleBoxCollision(::ProjectZ::Base::Box box, int32_t dir, int32_t level, ::ProjectZ::Base::Box& collidingBox) -> bool {
    if ((((this->_level != -1) && (this->_level < level)) || (!(this->_singleCollisionBox).Intersects(box))))
    {
        return false;
    }
    (collidingBox = this->_singleCollisionBox);
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjCollider::DrawEditor(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch, ::Microsoft::Xna::Framework::Vector2 drawPosition) -> void {
    if ((static_cast<::System::Object*>(this->get_CollisionBoxes()) != static_cast<::System::Object*>(nullptr)))
    {
        {
            int32_t i = 0;
            for (; (i < this->get_CollisionBoxes()->get_Length()); (i++))
            {
                spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprWhite, ::Microsoft::Xna::Framework::Rectangle(static_cast<int32_t>(((drawPosition).X + (this->get_CollisionBoxes()->at(i)).X)), static_cast<int32_t>(((drawPosition).Y + (this->get_CollisionBoxes()->at(i)).Y)), static_cast<int32_t>((this->get_CollisionBoxes()->at(i)).Width), static_cast<int32_t>((this->get_CollisionBoxes()->at(i)).Height)), this->_editorColor);
            }
        }
    }
    else
    {
        spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprWhite, ::Microsoft::Xna::Framework::Rectangle(static_cast<int32_t>(((drawPosition).X + (this->_singleCollisionBox).X)), static_cast<int32_t>(((drawPosition).Y + (this->_singleCollisionBox).Y)), static_cast<int32_t>((this->_singleCollisionBox).Width), static_cast<int32_t>((this->_singleCollisionBox).Height)), this->_editorColor);
    }
}

// ---- ObjHole.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjHole::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Things::ObjHole* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1538));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjHole::__ctor_Map_i_i_i_i_Rectangle_i_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, int32_t width, int32_t height, ::Microsoft::Xna::Framework::Rectangle sourceRectangle, int32_t offsetX, int32_t offsetY, int32_t color) -> ::ProjectZ::InGame::GameObjects::Things::ObjHole* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Hole);
    (this->Center = ::Microsoft::Xna::Framework::Vector2(static_cast<float>(((posX + offsetX) + (width / 2))), static_cast<float>(((posY + offsetY) + (height / 2)))));
    (this->Color = color);
    if ((sourceRectangle == ::Microsoft::Xna::Framework::Rectangle::get_Empty()))
    {
        (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + offsetX)), static_cast<float>((posY + offsetY)), 0.0f));
        (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(0, 0, width, height));
    }
    else
    {
        (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
        (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(0, 0, (sourceRectangle).Width, (sourceRectangle).Height));
    }
    float holePosX = static_cast<float>((posX + offsetX));
    float holePosY = static_cast<float>((posY + offsetY));
    float holeWidth = static_cast<float>(width);
    float holeHeight = static_cast<float>(height);
    (this->CollisionBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_f_f_f_f_f_f(holePosX, holePosY, 0.0f, holeWidth, holeHeight, 16.0f));
    ([&]() { auto __t1 = ::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index; auto __t2 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_collisionComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BoxCollisionComponent>())->__ctor(this->CollisionBox, ::ProjectZ::InGame::Things::Values_CollisionTypes::Hole))); this->AddComponent(__t1, __t2); }());
    ([&]() { auto __t3 = ::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index; auto __t4 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_updateComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent* { auto __t6 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)1533, __t5, [__t5]() -> void { __t5->Update(); }); }())); (__t6->IsActive = false); return __t6; }()))); this->AddComponent(__t3, __t4); }());
    if ((sourceRectangle != ::Microsoft::Xna::Framework::Rectangle::get_Empty()))
    {
        (this->_drawComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawSpriteComponent>())->__ctor_Texture2D_CPosition_Rectangle_Vector2_i(::ProjectZ::InGame::Graphics::Resources::get_SprObjects(), this->EntityPosition, sourceRectangle, ::Microsoft::Xna::Framework::Vector2(0.0f, 0.0f), ::ProjectZ::InGame::Things::Values::LayerBottom));
        this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_drawComponent));
    }
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjHole::BushSpawn() -> void {
    (this->_spawnField = this->Map->GetField_Vector2(this->Center));
    this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    (this->_updateComponent->IsActive = true);
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjHole::Update() -> void {
    if (::ProjectZ::InGame::Map::Camera::get_ClassicMode())
    {
        if (::ProjectZ::InGame::Map::MapManager::ObjLink->FieldTransition(this->_spawnField))
        {
            this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjHole::SetActive(bool state) -> void {
    if ((static_cast<::System::Object*>(this->_drawComponent) != static_cast<::System::Object*>(nullptr)))
    {
        (this->_drawComponent->IsActive = state);
    }
    (this->_collisionComponent->IsActive = state);
}

// ---- ObjKeyholeBlock.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjKeyholeBlock::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Things::ObjKeyholeBlock* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1567));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjKeyholeBlock::__ctor_Map_i_i_s(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* saveKey) -> ::ProjectZ::InGame::GameObjects::Things::ObjKeyholeBlock* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->_saveKey = saveKey);
    if (((!::System::String::IsNullOrEmpty(this->_saveKey)) && ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s_s(this->_saveKey, __S(7)), __S(73))))
    {
        (this->IsDead = true);
        return this;
    }
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* box = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, 0.0f, 0.0f, 16.0f, 16.0f, 8.0f);
    ([&]() { auto __t1 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t2 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent* { auto __t4 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(box, ([&]() { auto __t3 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)1564, __t3, [__t3](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t3->OnPush(__a0, __a1); }); }())); (__t4->InertiaTime = 175); return __t4; }())); this->AddComponent(__t1, __t2); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BoxCollisionComponent>())->__ctor(box, ::ProjectZ::InGame::Things::Values_CollisionTypes::Normal)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawSpriteComponent>())->__ctor_s_CPosition_Vector2_i(__S(1567), this->EntityPosition, ::Microsoft::Xna::Framework::Vector2::get_Zero(), ::ProjectZ::InGame::Things::Values::LayerBottom)));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjKeyholeBlock::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    if ((type == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact))
    {
        return false;
    }
    ::ProjectZ::InGame::Things::GameItemCollected* keyItems = ::ProjectZ::Game1::GameManager->GetItem(__S(102));
    if (((static_cast<::System::Object*>(keyItems) == static_cast<::System::Object*>(nullptr)) || (::ProjectZ::Game1::GameManager->GetItem(__S(102))->Count <= 0)))
    {
        if ((!::ProjectZ::InGame::Things::GameSettings::NoHelperText))
        {
            ::ProjectZ::Game1::GameManager->StartDialogPath(__S(1569));
        }
        return true;
    }
    ::ProjectZ::Game1::GameManager->RemoveItem(__S(102), 1);
    if ((!::System::String::IsNullOrEmpty(this->_saveKey)))
    {
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_saveKey, __S(73));
    }
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_s_s_b(this->Map, static_cast<int32_t>(this->EntityPosition->get_X()), static_cast<int32_t>(this->EntityPosition->get_Y()), ::ProjectZ::InGame::Things::Values::LayerBottom, __S(688), __S(196), true)));
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1197), true, 1.0f, 0.0f, false, 0.0f);
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    return true;
}

// ---- ObjMagicRodShot.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjMagicRodShot::__ctor(::ProjectZ::InGame::Map::Map* map, ::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition* linkPos, ::Microsoft::Xna::Framework::Vector2 offsetpos, int32_t direction) -> ::ProjectZ::InGame::GameObjects::Things::ObjMagicRodShot* {
    this->magicrod_damage = 1;
    this->magicrod_duration = 600;
    this->magicrod_speed = 3.0f;
    this->magicrod_cast2d = false;
    this->light_source = true;
    this->light_red = 255;
    this->light_grn = 240;
    this->light_blu = 220;
    this->light_bright = 0.7f;
    this->light_size = 42;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    ::System::String* modFile = ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::get_PathLAHDMods(), __S(1584));
    ::ProjectZ::InGame::Things::ModFile::Parse(modFile, static_cast<::System::Object*>(this));
    (this->CanReset = true);
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1581, __t1, [__t1]() -> void { __t1->Reset(); }); }()));
    ::Microsoft::Xna::Framework::Vector3 spawnPosition = ::Microsoft::Xna::Framework::Vector3((linkPos->get_X() + (offsetpos).X), (linkPos->get_Y() + (offsetpos).Y), linkPos->Z);
    if (this->magicrod_cast2d)
    {
        (spawnPosition = ::Microsoft::Xna::Framework::Vector3((linkPos->get_X() + (offsetpos).X), ((linkPos->get_Y() + (offsetpos).Y) - linkPos->Z), 0.0f));
    }
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f((spawnPosition).X, (spawnPosition).Y, (spawnPosition).Z));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -8, 16, 16));
    (this->_damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -3.0f, -3.0f, 0.0f, 6.0f, 6.0f, 8.0f, true));
    (this->_sprite = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_s_CPosition(__S(1585), this->EntityPosition); (__t2->Color = ::Microsoft::Xna::Framework::Color::get_Transparent()); return __t2; }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t3 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, (-2 + ((direction == 1) ? 2 : ((direction == 3) ? -2 : 0))), -2, 4, 4, 8); (__t3->VelocityTarget = (::ProjectZ::InGame::GameObjects::Base::AnimationHelper::DirectionOffset->at(direction) * (::ProjectZ::Game1::GameManager->PieceOfPowerIsActive ? (this->magicrod_speed + 1.0f) : this->magicrod_speed))); (__t3->CollisionTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(5242881)); (__t3->CollisionTypesIgnore = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(25296896)); (__t3->MoveCollision = ([&]() { auto __t4 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)1582, __t4, [__t4](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t4->OnCollision(__a0); }); }())); (__t3->IgnoreHoles = true); (__t3->IgnoresZ = true); (__t3->IgnoreInsideCollision = false); (__t3->Level = ::ProjectZ::InGame::Map::MapStates::GetLevel(::ProjectZ::InGame::Map::MapManager::ObjLink->get_Body()->CurrentFieldState)); return __t3; }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)1583, __t5, [__t5]() -> void { __t5->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent>())->__ctor(this->_sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::LightDrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::LightDrawComponent>())->__ctor_DrawTemplate(([&]() { auto __t6 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)1584, __t6, [__t6](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t6->DrawLight(__a0); }); }()))));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjMagicRodShot::Reset() -> void {
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjMagicRodShot::Update() -> void {
    (this->_spawnCounter += ::ProjectZ::Game1::DeltaTime);
    if ((this->_spawnCounter > 25.0f))
    {
        if ((this->_spawnCounter > static_cast<float>(this->magicrod_duration)))
        {
            (this->_sprite->Color = (::Microsoft::Xna::Framework::Color::get_White() * (1.0f - ::System::Math::Clamp(((this->_spawnCounter - static_cast<float>(this->magicrod_duration)) / 50.0f), 0.0f, 1.0f))));
        }
        else
        {
            (this->_sprite->Color = (::Microsoft::Xna::Framework::Color::get_White() * ::System::Math::Clamp(((this->_spawnCounter - 25.0f) / 25.0f), 0.0f, 1.0f)));
        }
        if ((this->_spawnCounter > static_cast<float>((this->magicrod_duration + 50))))
        {
            (this->_dead = true);
            this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
            return;
        }
    }
    if (((!::ProjectZ::InGame::Map::Camera::get_ClassicMode()) && (!(::ProjectZ::InGame::Map::MapManager::Camera->GetGameView()).Contains(this->EntityPosition->get_Position()))))
    {
        this->OnCollision(::ProjectZ::InGame::Things::Values_BodyCollision::None);
        return;
    }
    else
    {
        if ((::ProjectZ::InGame::Map::Camera::get_ClassicMode() && (!(::ProjectZ::InGame::Map::MapManager::ObjLink->CurrentField).Contains(this->EntityPosition->get_Position()))))
        {
            this->OnCollision(::ProjectZ::InGame::Things::Values_BodyCollision::None);
            return;
        }
    }
    ::ProjectZ::InGame::Things::Values_HitCollision collision = this->Map->Objects->Hit_GameObject_Vector2_Box_HitType_i_b_b(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->EntityPosition->get_Position(), this->_damageBox->Box, ::ProjectZ::InGame::Things::HitType::MagicRod, this->magicrod_damage, false, true);
    if (((collision & ::ProjectZ::InGame::Things::Values_HitCollision::SpawnFire) != static_cast<::ProjectZ::InGame::Things::Values_HitCollision>(0)))
    {
        this->OnCollision(::ProjectZ::InGame::Things::Values_BodyCollision::None);
    }
    if (((collision & static_cast<::ProjectZ::InGame::Things::Values_HitCollision>(19)) != static_cast<::ProjectZ::InGame::Things::Values_HitCollision>(0)))
    {
        (this->_dead = true);
        this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjMagicRodShot::OnCollision(::ProjectZ::InGame::Things::Values_BodyCollision collision) -> void {
    if (this->_dead)
    {
        return;
    }
    ::ProjectZ::InGame::GameObjects::Effects::ObjBurningEffect* animation = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjBurningEffect>())->__ctor(this->Map, static_cast<int32_t>(this->EntityPosition->get_X()), (static_cast<int32_t>(this->EntityPosition->get_Y()) - static_cast<int32_t>(this->EntityPosition->Z)), 0, 0, true);
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(animation));
    this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(animation));
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjMagicRodShot::DrawLight(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    if ((this->light_source && ::ProjectZ::InGame::Things::GameSettings::ObjectLights))
    {
        ::Microsoft::Xna::Framework::Rectangle _lightRectangle = ::Microsoft::Xna::Framework::Rectangle((static_cast<int32_t>(this->EntityPosition->get_X()) - (this->light_size / 2)), ((static_cast<int32_t>(this->EntityPosition->get_Y()) - (this->light_size / 2)) - static_cast<int32_t>(this->EntityPosition->Z)), this->light_size, this->light_size);
        ::ProjectZ::InGame::Graphics::DrawHelper::DrawLight(spriteBatch, _lightRectangle, (::Microsoft::Xna::Framework::Color(this->light_red, this->light_grn, this->light_blu) * this->light_bright));
    }
}

// ---- ObjShoreSound.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjShoreSound::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Things::ObjShoreSound* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1631));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjShoreSound::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Things::ObjShoreSound* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->_positionY = posY);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1649, __t1, [__t1]() -> void { __t1->Update(); }); }()))));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjShoreSound::Update() -> void {
    if ((::ProjectZ::InGame::Map::MapManager::ObjLink->get_PosY() < static_cast<float>(this->_positionY)))
    {
        return;
    }
    (this->_shoreTimer += ::ProjectZ::Game1::DeltaTime);
    if ((this->_shoreTimer > 2000.0f))
    {
        (this->_shoreTimer -= 2000.0f);
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_Vector2_f(__S(285), true, ::Microsoft::Xna::Framework::Vector2(::System::MathF::Min(880.0f, ::ProjectZ::InGame::Map::MapManager::ObjLink->get_PosX()), static_cast<float>((this->_positionY + 200))), 256.0f);
    }
}

// ---- ObjSprite.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjSprite::__ctor_Map_i_i_s_Vector2_i_s(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* spriteId, ::Microsoft::Xna::Framework::Vector2 positionOffset, int32_t layer, ::System::String* shadowSpriteId) -> ::ProjectZ::InGame::GameObjects::Things::ObjSprite* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map_s(map, spriteId);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f((static_cast<float>(posX) + (positionOffset).X), (static_cast<float>(posY) + (positionOffset).Y), 0.0f));
    ::ProjectZ::InGame::Graphics::DictAtlasEntry* sprite = ::ProjectZ::InGame::Graphics::Resources::GetSprite(spriteId);
    (this->Sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_DictAtlasEntry_CPosition(sprite, this->EntityPosition));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle((-static_cast<int32_t>((sprite->Origin).X)), (-static_cast<int32_t>((sprite->Origin).Y)), (this->Sprite->SourceRectangle).Width, (this->Sprite->SourceRectangle).Height));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent>())->__ctor(this->Sprite, layer)));
    if ((!::System::String::IsNullOrEmpty(shadowSpriteId)))
    {
        ::ProjectZ::InGame::Graphics::DictAtlasEntry* shadowSprite = ::ProjectZ::InGame::Graphics::Resources::GetSprite(shadowSpriteId);
        this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowSpriteComponent>())->__ctor_CSprite_Texture2D_CPosition_Rectangle_Vector2_Nullablef_Nullablef(this->Sprite, shadowSprite->Texture, this->EntityPosition, shadowSprite->ScaledRectangle, (-shadowSprite->Origin), ::System::Nullable<float>(), ::System::Nullable<float>())));
    }
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjSprite::__ctor_Map_i_i_s_Vector2_i_s_Rectangle_CollisionTypes(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* spriteId, ::Microsoft::Xna::Framework::Vector2 positionOffset, int32_t layer, ::System::String* shadowSpriteId, ::Microsoft::Xna::Framework::Rectangle collisionRectangle, ::ProjectZ::InGame::Things::Values_CollisionTypes collisionType) -> ::ProjectZ::InGame::GameObjects::Things::ObjSprite* {
    this->::ProjectZ::InGame::GameObjects::Things::ObjSprite::__ctor_Map_i_i_s_Vector2_i_s(map, posX, posY, spriteId, positionOffset, layer, shadowSpriteId);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BoxCollisionComponent>())->__ctor((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, static_cast<float>((collisionRectangle).X), static_cast<float>((collisionRectangle).Y), 0.0f, static_cast<float>((collisionRectangle).Width), static_cast<float>((collisionRectangle).Height), 16.0f, false), collisionType)));
    ([&]() { auto __t1 = ::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent::Index; auto __t2 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent* { auto __t3 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent>())->__ctor((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CRectangle>())->__ctor_CPosition_Rectangle_b(this->EntityPosition, ::Microsoft::Xna::Framework::Rectangle(((collisionRectangle).X + 1), ((collisionRectangle).Y + 1), ((collisionRectangle).Width - 2), ((collisionRectangle).Height - 2)), false), static_cast<::System::Delegate<::Microsoft::Xna::Framework::Vector3()>*>(nullptr), static_cast<::System::Delegate<bool(::Microsoft::Xna::Framework::Vector3)>*>(nullptr), static_cast<::System::Delegate<void(::Microsoft::Xna::Framework::Vector2)>*>(nullptr)); (__t3->IsCollision = true); return __t3; }())); this->AddComponent(__t1, __t2); }());
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjSprite::__ctor_Map_i_i_Texture2D_Rectangle_Vector2_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::Microsoft::Xna::Framework::Graphics::Texture2D* sprTexture, ::Microsoft::Xna::Framework::Rectangle sourceRectangle, ::Microsoft::Xna::Framework::Vector2 drawOffset, int32_t layer) -> ::ProjectZ::InGame::GameObjects::Things::ObjSprite* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->SprEditorImage = sprTexture);
    (this->EditorIconSource = sourceRectangle);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(static_cast<int32_t>((drawOffset).X), static_cast<int32_t>((drawOffset).Y), (sourceRectangle).Width, (sourceRectangle).Height));
    (this->Sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_Texture2D_CPosition_Rectangle_Vector2(sprTexture, this->EntityPosition, sourceRectangle, drawOffset));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent>())->__ctor(this->Sprite, layer)));
    return this;
}

// ---- GameOverSystem.cs
auto ::ProjectZ::InGame::GameSystems::GameOverSystem::StartDeath() -> void {
    (this->_dyingCount = -850.0);
    (this->_isRunning = true);
    (this->_percentage = 0.0f);
}

auto ::ProjectZ::InGame::GameSystems::GameOverSystem::EndSystem() -> void {
    (this->_isRunning = false);
    (::ProjectZ::Game1::GameManager->InGameOverlay->HudTransparency = 1.0f);
    (::ProjectZ::Game1::GameManager->DrawPlayerOnTopPercentage = 0.0f);
}

auto ::ProjectZ::InGame::GameSystems::GameOverSystem::Update() -> void {
    if ((!this->_isRunning))
    {
        return;
    }
    (::ProjectZ::Game1::GameManager->InGameOverlay->DisableOverlayToggle = true);
    (dynamic_cast<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent*>(::ProjectZ::InGame::Map::MapManager::ObjLink->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index))->Layer = ::ProjectZ::InGame::Things::Values::LayerTop);
    if ((this->_dyingCount < 500.0))
    {
        (this->_dyingCount += static_cast<double>(::ProjectZ::Game1::DeltaTime));
    }
    (this->_percentage = ::Microsoft::Xna::Framework::MathHelper::Clamp((static_cast<float>(this->_dyingCount) / 500.0f), 0.0f, 1.0f));
    (::ProjectZ::Game1::GameManager->InGameOverlay->HudTransparency = (1.0f - this->_percentage));
    (::ProjectZ::Game1::GameManager->DrawPlayerOnTopPercentage = this->_percentage);
    if (((this->_dyingCount >= 500.0) && (!::ProjectZ::InGame::Map::MapManager::ObjLink->Animation->IsPlaying)))
    {
        (::ProjectZ::Game1::UpdateGame = false);
        (this->_dyingCount = 500.0);
        if (((static_cast<::System::Object*>(::ProjectZ::Game1::UiPageManager->GetCurrentPage()) == static_cast<::System::Object*>(nullptr)) || (::ProjectZ::Game1::UiPageManager->GetCurrentPage()->GetType() != ::System::TypeOf<::ProjectZ::InGame::Pages::GameOverPage>())))
        {
            ::ProjectZ::Game1::UiPageManager->ClearStack();
            ::ProjectZ::Game1::UiPageManager->ChangePage_Type_Dictionaryso_TransitionAnimation_TransitionAnimation(::System::TypeOf<::ProjectZ::InGame::Pages::GameOverPage>(), static_cast<::System::Collections::Generic::Dictionary<::System::String*, ::System::Object*>*>(nullptr), ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::Fade, ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::Fade);
        }
    }
}

auto ::ProjectZ::InGame::GameSystems::GameOverSystem::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    if (((!this->_isRunning) && (this->_percentage > 0.0f)))
    {
        return;
    }
    spriteBatch->Begin(static_cast<::Microsoft::Xna::Framework::Graphics::SpriteSortMode>(0), static_cast<::Microsoft::Xna::Framework::Graphics::BlendState*>(nullptr), ::Microsoft::Xna::Framework::Graphics::SamplerState::PointWrap, static_cast<::Microsoft::Xna::Framework::Graphics::DepthStencilState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::RasterizerState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::Effect*>(nullptr), ::System::Nullable<::Microsoft::Xna::Framework::Matrix>());
    spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprWhite, ::Microsoft::Xna::Framework::Rectangle(0, 0, ::ProjectZ::Game1::RenderWidth, ::ProjectZ::Game1::RenderHeight), (::Microsoft::Xna::Framework::Color::get_White() * this->_percentage));
    spriteBatch->End();
}

// ---- SpriteAtlasSerialization.cs
auto ::ProjectZ::InGame::Graphics::SpriteAtlasSerialization::ClearAtlasCache() -> void {
    ::ProjectZ::InGame::Graphics::SpriteAtlasSerialization::_atlasCache->Clear();
}

auto ::ProjectZ::InGame::Graphics::SpriteAtlasSerialization::CloneAtlas(::ProjectZ::InGame::Graphics::SpriteAtlasSerialization_SpriteAtlas* source) -> ::ProjectZ::InGame::Graphics::SpriteAtlasSerialization_SpriteAtlas* {
    ::ProjectZ::InGame::Graphics::SpriteAtlasSerialization_SpriteAtlas* clone = ([&]() -> ::ProjectZ::InGame::Graphics::SpriteAtlasSerialization_SpriteAtlas* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::Graphics::SpriteAtlasSerialization_SpriteAtlas>())->__ctor(); (__t1->Scale = source->Scale); return __t1; }());
    {
        int32_t i = 0;
        for (; (i < source->get_Data()->get_Count()); (i++))
        {
            ::ProjectZ::InGame::Graphics::SpriteAtlasSerialization_AtlasEntry* e = source->get_Data()->get_Item(i);
            clone->get_Data()->Add(([&]() -> ::ProjectZ::InGame::Graphics::SpriteAtlasSerialization_AtlasEntry* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::Graphics::SpriteAtlasSerialization_AtlasEntry>())->__ctor(); (__t2->EntryId = e->EntryId); (__t2->SourceRectangle = e->SourceRectangle); (__t2->Origin = e->Origin); return __t2; }()));
        }
    }
    return clone;
}

auto ::ProjectZ::InGame::Graphics::SpriteAtlasSerialization::LoadSpriteAtlas(::System::String* filePath, ::ProjectZ::InGame::Graphics::SpriteAtlasSerialization_SpriteAtlas* spriteAtlas, bool clearExisting) -> bool {
    if ((static_cast<::System::Object*>(spriteAtlas) == static_cast<::System::Object*>(nullptr)))
    {
        throw static_cast<::System::Exception*>(::System::gc_new<::System::ArgumentNullException>(__S(3100)));
    }
    if (::System::String::IsNullOrWhiteSpace(filePath))
    {
        return false;
    }
    (filePath = ::ProjectZ::InGame::Things::GameFS::NormalizePath(filePath));
    if ((!::ProjectZ::InGame::Things::GameFS::Exists(filePath)))
    {
        return false;
    }
    ::ProjectZ::InGame::Graphics::SpriteAtlasSerialization_SpriteAtlas* cachedAtlas{};
    if (::ProjectZ::InGame::Graphics::SpriteAtlasSerialization::_atlasCache->TryGetValue(filePath, cachedAtlas))
    {
        if (clearExisting)
        {
            spriteAtlas->get_Data()->Clear();
        }
        ::ProjectZ::InGame::Graphics::SpriteAtlasSerialization_SpriteAtlas* clone = ::ProjectZ::InGame::Graphics::SpriteAtlasSerialization::CloneAtlas(cachedAtlas);
        (spriteAtlas->Scale = clone->Scale);
        spriteAtlas->get_Data()->AddRange(static_cast<::System::Collections::Generic::IEnumerable<::ProjectZ::InGame::Graphics::SpriteAtlasSerialization_AtlasEntry*>*>(clone->get_Data()));
        return true;
    }
    if (clearExisting)
    {
        spriteAtlas->get_Data()->Clear();
    }
    ::System::IO::Stream* stream = ::ProjectZ::InGame::Things::GameFS::OpenRead(filePath);
    ::System::Finally __dispose_stream([&]{ if (stream) stream->Dispose(); });
    ::System::IO::StreamReader* reader = ::System::gc_new<::System::IO::StreamReader>(stream);
    ::System::Finally __dispose_reader([&]{ if (reader) reader->Dispose(); });
    ::System::String* __t1{};
    (__t1 = reader->ReadLine());
    ::System::String* scaleLine = reader->ReadLine();
    int32_t scale{};
    if (((!::System::Prim<int32_t>::TryParse(scaleLine, static_cast<::System::Globalization::NumberStyles>(7), static_cast<::System::IFormatProvider*>(::System::Globalization::CultureInfo::get_InvariantCulture()), scale)) || (scale <= 0)))
    {
        (scale = 1);
    }
    (spriteAtlas->Scale = scale);
    while ((!reader->get_EndOfStream()))
    {
        ::System::String* line = reader->ReadLine();
        if (::System::String::IsNullOrWhiteSpace(line))
        {
            continue;
        }
        int32_t colon = line->IndexOf((char16_t)58);
        if (((colon <= 0) || (colon >= (line->get_Length() - 1))))
        {
            continue;
        }
        ::System::String* id = line->Substring(0, colon);
        ::System::String* data = line->Substring((colon + 1));
        ::System::Array<::System::String*>* parts = data->Split((char16_t)44, static_cast<::System::StringSplitOptions>(0));
        if ((parts->get_Length() < 4))
        {
            continue;
        }
        int32_t x{};
        int32_t y{};
        int32_t w{};
        int32_t h{};
        if (((((!::ProjectZ::InGame::Graphics::SpriteAtlasSerialization::TryInt(parts, 0, x)) || (!::ProjectZ::InGame::Graphics::SpriteAtlasSerialization::TryInt(parts, 1, y))) || (!::ProjectZ::InGame::Graphics::SpriteAtlasSerialization::TryInt(parts, 2, w))) || (!::ProjectZ::InGame::Graphics::SpriteAtlasSerialization::TryInt(parts, 3, h))))
        {
            continue;
        }
        float ox = 0.0f;
        float oy = 0.0f;
        if ((parts->get_Length() >= 6))
        {
            ::ProjectZ::InGame::Graphics::SpriteAtlasSerialization::TryFloat(parts, 4, ox);
            ::ProjectZ::InGame::Graphics::SpriteAtlasSerialization::TryFloat(parts, 5, oy);
        }
        spriteAtlas->get_Data()->Add(([&]() -> ::ProjectZ::InGame::Graphics::SpriteAtlasSerialization_AtlasEntry* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::Graphics::SpriteAtlasSerialization_AtlasEntry>())->__ctor(); (__t2->EntryId = id); (__t2->SourceRectangle = ::Microsoft::Xna::Framework::Rectangle(x, y, w, h)); (__t2->Origin = ::Microsoft::Xna::Framework::Vector2(ox, oy)); return __t2; }()));
    }
    ::ProjectZ::InGame::Graphics::SpriteAtlasSerialization::_atlasCache->set_Item(filePath, ::ProjectZ::InGame::Graphics::SpriteAtlasSerialization::CloneAtlas(spriteAtlas));
    return true;
}

auto ::ProjectZ::InGame::Graphics::SpriteAtlasSerialization::LoadSourceDictionary(::Microsoft::Xna::Framework::Graphics::Texture2D* texture, ::System::String* fileName, ::System::Collections::Generic::Dictionary<::System::String*, ::ProjectZ::InGame::Graphics::DictAtlasEntry*>* dictionary) -> int32_t {
    if ((static_cast<::System::Object*>(texture) == static_cast<::System::Object*>(nullptr)))
    {
        throw static_cast<::System::Exception*>(::System::gc_new<::System::ArgumentNullException>(__S(3101)));
    }
    if ((static_cast<::System::Object*>(dictionary) == static_cast<::System::Object*>(nullptr)))
    {
        throw static_cast<::System::Exception*>(::System::gc_new<::System::ArgumentNullException>(__S(3102)));
    }
    ::ProjectZ::InGame::Graphics::SpriteAtlasSerialization_SpriteAtlas* spriteAtlas = (::System::gc_alloc<::ProjectZ::InGame::Graphics::SpriteAtlasSerialization_SpriteAtlas>())->__ctor();
    if ((!::ProjectZ::InGame::Graphics::SpriteAtlasSerialization::LoadSpriteAtlas(fileName, spriteAtlas, true)))
    {
        return 0;
    }
    ::ProjectZ::InGame::Graphics::HdTexture::SetScale(texture, spriteAtlas->Scale, fileName);
    int32_t scale = ::ProjectZ::InGame::Graphics::HdTexture::GetScale(texture);
    {
        int32_t i = 0;
        for (; (i < spriteAtlas->get_Data()->get_Count()); (i++))
        {
            ::ProjectZ::InGame::Graphics::SpriteAtlasSerialization_AtlasEntry* e = spriteAtlas->get_Data()->get_Item(i);
            ::ProjectZ::InGame::Graphics::DictAtlasEntry* dictEntry = (::System::gc_alloc<::ProjectZ::InGame::Graphics::DictAtlasEntry>())->__ctor(texture, e->SourceRectangle, e->Origin, scale);
            dictionary->set_Item(e->EntryId, dictEntry);
        }
    }
    return scale;
}

auto ::ProjectZ::InGame::Graphics::SpriteAtlasSerialization::TryInt(::System::Array<::System::String*>* parts, int32_t index_, int32_t& value) -> bool {
    (value = 0);
    if ((index_ >= parts->get_Length()))
    {
        return false;
    }
    return ::System::Prim<int32_t>::TryParse(parts->at(index_), static_cast<::System::Globalization::NumberStyles>(7), static_cast<::System::IFormatProvider*>(::System::Globalization::CultureInfo::get_InvariantCulture()), value);
}

auto ::ProjectZ::InGame::Graphics::SpriteAtlasSerialization::TryFloat(::System::Array<::System::String*>* parts, int32_t index_, float& value) -> bool {
    (value = 0.0f);
    if ((index_ >= parts->get_Length()))
    {
        return false;
    }
    if (::System::Prim<float>::TryParse(parts->at(index_), static_cast<::System::Globalization::NumberStyles>(167), static_cast<::System::IFormatProvider*>(::System::Globalization::CultureInfo::get_InvariantCulture()), value))
    {
        return true;
    }
    return ::System::Prim<float>::TryParse(parts->at(index_)->Trim(), static_cast<::System::Globalization::NumberStyles>(167), static_cast<::System::IFormatProvider*>(::System::Globalization::CultureInfo::get_InvariantCulture()), value);
}

auto ::ProjectZ::InGame::Graphics::SpriteAtlasSerialization_AtlasEntry::ToString() -> ::System::String* {
    return this->EntryId;
}

// ---- DialogPath.cs
auto ::ProjectZ::InGame::Overlay::DialogHelper::GetResolvedKey(::System::String* originalKey) -> ::System::String* {
    ::System::String* suffix = __S(0);
    if (::ProjectZ::InGame::Things::GameSettings::Uncensored)
    {
        (suffix = __S(63));
    }
    else
    {
        (suffix = ([&]() -> ::System::String* {  auto __t1 = ::ProjectZ::Game1::LanguageManager->CurrentSubLanguageIndex; {  if ((__t1 == 1)) return __S(64); } {  if ((__t1 == 2)) return __S(65); } {  if (true) return __S(0); } return ::System::switch_fail<::System::String*>(); }()));
    }
    if (::System::String::IsNullOrEmpty(suffix))
    {
        return originalKey;
    }
    ::System::String* setKey = ::System::String::Concat(originalKey, suffix);
    if (::System::String::op_Equality(::ProjectZ::Game1::LanguageManager->GetString(setKey, __S(66), false, false), __S(66)))
    {
        return originalKey;
    }
    return setKey;
}

auto ::ProjectZ::InGame::Overlay::DialogAction::Init() -> void {
}

auto ::ProjectZ::InGame::Overlay::DialogAction::Execute() -> bool {
    return true;
}

auto ::ProjectZ::InGame::Overlay::DialogActionStartDialog::__ctor(::System::String* key) -> ::ProjectZ::InGame::Overlay::DialogActionStartDialog* {
    this->::ProjectZ::InGame::Overlay::DialogAction::__ctor();
    (this->_key = key);
    return this;
}

auto ::ProjectZ::InGame::Overlay::DialogActionStartDialog::Execute() -> bool {
    if (::ProjectZ::Game1::GameManager->InGameOverlay->TextboxOverlay->IsOpen)
    {
        return false;
    }
    ::System::String* resolvedKey = ::ProjectZ::InGame::Overlay::DialogHelper::GetResolvedKey(this->_key);
    ::ProjectZ::Game1::GameManager->StartDialog(resolvedKey);
    return true;
}

auto ::ProjectZ::InGame::Overlay::DialogActionStartPath::__ctor(::System::String* key) -> ::ProjectZ::InGame::Overlay::DialogActionStartPath* {
    this->::ProjectZ::InGame::Overlay::DialogAction::__ctor();
    (this->_key = key);
    return this;
}

auto ::ProjectZ::InGame::Overlay::DialogActionStartPath::Execute() -> bool {
    if (::ProjectZ::Game1::GameManager->InGameOverlay->TextboxOverlay->IsOpen)
    {
        return false;
    }
    ::ProjectZ::Game1::GameManager->AddFirstDialogPath(this->_key);
    return true;
}

auto ::ProjectZ::InGame::Overlay::DialogActionDialog::__ctor(::System::String* key, ::System::String* choiceKey, ::System::Array<::System::String*>* choices) -> ::ProjectZ::InGame::Overlay::DialogActionDialog* {
    this->::ProjectZ::InGame::Overlay::DialogAction::__ctor();
    (this->_key = key);
    (this->_choiceKey = choiceKey);
    (this->_choicesKeys = choices);
    return this;
}

auto ::ProjectZ::InGame::Overlay::DialogActionDialog::Execute() -> bool {
    if (::ProjectZ::Game1::GameManager->InGameOverlay->TextboxOverlay->IsOpen)
    {
        return false;
    }
    ::System::String* mainKey = ::ProjectZ::InGame::Overlay::DialogHelper::GetResolvedKey(this->_key);
    ::System::String* headerKey = ::ProjectZ::InGame::Overlay::DialogHelper::GetResolvedKey(this->_choiceKey);
    ::System::String* choiceHeader = ::ProjectZ::Game1::LanguageManager->GetString(headerKey, __S(38), false, false);
    ::System::Array<::System::String*>* choices = ::System::Array<::System::String*>::New(this->_choicesKeys->get_Length());
    {
        int32_t i = 0;
        for (; (i < this->_choicesKeys->get_Length()); (i++))
        {
            ::System::String* resolvedChoiceKey = ::ProjectZ::InGame::Overlay::DialogHelper::GetResolvedKey(this->_choicesKeys->at(i));
            (choices->at(i) = ::ProjectZ::Game1::LanguageManager->GetString(resolvedChoiceKey, __S(38), false, false));
        }
    }
    ::ProjectZ::Game1::GameManager->InGameOverlay->TextboxOverlay->StartChoice(mainKey, choiceHeader, choices);
    return true;
}

auto ::ProjectZ::InGame::Overlay::DialogActionClose::__ctor() -> ::ProjectZ::InGame::Overlay::DialogActionClose* {
    this->::ProjectZ::InGame::Overlay::DialogAction::__ctor();
    return this;
}

auto ::ProjectZ::InGame::Overlay::DialogActionClose::Execute() -> bool {
    (::ProjectZ::Game1::GameManager->InGameOverlay->TextboxOverlay->IsOpen = false);
    return true;
}

auto ::ProjectZ::InGame::Overlay::DialogActionSetVariable::__ctor(::System::String* key, ::System::String* value) -> ::ProjectZ::InGame::Overlay::DialogActionSetVariable* {
    this->::ProjectZ::InGame::Overlay::DialogAction::__ctor();
    (this->_key = key);
    (this->_value = value);
    return this;
}

auto ::ProjectZ::InGame::Overlay::DialogActionSetVariable::Execute() -> bool {
    if (::System::String::op_Equality(this->_value, __S(67)))
    {
        (::ProjectZ::Game1::GameManager->ThiefState = false);
    }
    else
    {
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_key, this->_value);
    }
    return true;
}

auto ::ProjectZ::InGame::Overlay::DialogActionAddValue::__ctor(::System::String* key, int32_t value, ::System::String* type) -> ::ProjectZ::InGame::Overlay::DialogActionAddValue* {
    this->::ProjectZ::InGame::Overlay::DialogAction::__ctor();
    (this->_key = key);
    (this->_value = value);
    (this->_type = type);
    return this;
}

auto ::ProjectZ::InGame::Overlay::DialogActionAddValue::Execute() -> bool {
    if (::System::String::op_Equality(this->_type, __S(68)))
    {
        ::System::String* valueStr = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s_s(this->_key, __S(7));
        int32_t valueStrNew = (::System::Prim<int32_t>::Parse(valueStr) + this->_value);
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_key, ::System::Prim<int32_t>::ToString(valueStrNew));
    }
    else
    {
        if (::System::String::op_Equality(this->_type, __S(69)))
        {
            int32_t valueInt = ::ProjectZ::Game1::GameManager->SaveManager->GetInt_s_i(this->_key, 0);
            int32_t valueIntNew = (valueInt + this->_value);
            ::ProjectZ::Game1::GameManager->SaveManager->SetInt(this->_key, valueIntNew);
        }
    }
    return true;
}

auto ::ProjectZ::InGame::Overlay::DialogActionEarnAchievement::__ctor(::System::String* value) -> ::ProjectZ::InGame::Overlay::DialogActionEarnAchievement* {
    this->::ProjectZ::InGame::Overlay::DialogAction::__ctor();
    (this->_value = value);
    return this;
}

auto ::ProjectZ::InGame::Overlay::DialogActionEarnAchievement::Execute() -> bool {
    int32_t value{};
    ::System::Prim<int32_t>::TryParse(this->_value, value);
    ::ProjectZ::InGame::SaveLoad::AchievementManager::Earn(value, true);
    return true;
}

auto ::ProjectZ::InGame::Overlay::DialogActionGetRandom::__ctor(::System::String* min_, ::System::String* max_, ::System::String* key) -> ::ProjectZ::InGame::Overlay::DialogActionGetRandom* {
    this->::ProjectZ::InGame::Overlay::DialogAction::__ctor();
    (this->_min = min_);
    (this->_max = max_);
    (this->_key = key);
    return this;
}

auto ::ProjectZ::InGame::Overlay::DialogActionGetRandom::Execute() -> bool {
    int32_t min_{};
    if ((!::System::Prim<int32_t>::TryParse(this->_min, min_)))
    {
        return false;
    }
    int32_t max_{};
    if ((!::System::Prim<int32_t>::TryParse(this->_max, max_)))
    {
        return false;
    }
    int32_t random = ::ProjectZ::Game1::RandomNumber->Next(min_, (max_ + 1));
    ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_key, ::System::Prim<int32_t>::ToString(random));
    return true;
}

auto ::ProjectZ::InGame::Overlay::DialogActionGetVariable::__ctor(::System::String* key, ::System::String* compare, ::System::String* resultKey) -> ::ProjectZ::InGame::Overlay::DialogActionGetVariable* {
    this->::ProjectZ::InGame::Overlay::DialogAction::__ctor();
    (this->_key = key);
    (this->_compare = compare);
    (this->_resultKey = resultKey);
    return this;
}

auto ::ProjectZ::InGame::Overlay::DialogActionGetVariable::Execute() -> bool {
    bool checkState = false;
    if ((::System::String::op_Equality(this->_compare, __S(70)) || ::System::String::op_Equality(this->_compare, __S(71))))
    {
        bool saveState = ::System::unbox<bool>(::System::TypeOf<::ProjectZ::InGame::Things::GameSettings>()->GetField(this->_key, static_cast<::System::Reflection::BindingFlags>(24))->GetValue(static_cast<::System::Object*>(nullptr)));
        (checkState = (::System::Convert::ToBoolean(this->_compare) == ::ProjectZ::Game1::GameManager->SaveManager->GetBool(this->_key, saveState)));
    }
    else
    {
        (checkState = (::System::String::op_Equality(this->_key, __S(72)) ? ::ProjectZ::Game1::GameManager->ThiefState : ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s_s(this->_key, __S(0)), this->_compare)));
    }
    ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_resultKey, (checkState ? __S(73) : __S(7)));
    return true;
}

auto ::ProjectZ::InGame::Overlay::DialogActionRemoveString::__ctor(::System::String* key) -> ::ProjectZ::InGame::Overlay::DialogActionRemoveString* {
    this->::ProjectZ::InGame::Overlay::DialogAction::__ctor();
    (this->_key = key);
    return this;
}

auto ::ProjectZ::InGame::Overlay::DialogActionRemoveString::Execute() -> bool {
    ::ProjectZ::Game1::GameManager->SaveManager->RemoveString(this->_key);
    return true;
}

auto ::ProjectZ::InGame::Overlay::DialogActionRemoveInt::__ctor(::System::String* key) -> ::ProjectZ::InGame::Overlay::DialogActionRemoveInt* {
    this->::ProjectZ::InGame::Overlay::DialogAction::__ctor();
    (this->_key = key);
    return this;
}

auto ::ProjectZ::InGame::Overlay::DialogActionRemoveInt::Execute() -> bool {
    ::ProjectZ::Game1::GameManager->SaveManager->RemoveInt(this->_key);
    return true;
}

auto ::ProjectZ::InGame::Overlay::DialogActionGetCloak::__ctor(::System::String* compare) -> ::ProjectZ::InGame::Overlay::DialogActionGetCloak* {
    this->::ProjectZ::InGame::Overlay::DialogAction::__ctor();
    (this->_compare = compare);
    return this;
}

auto ::ProjectZ::InGame::Overlay::DialogActionGetCloak::Execute() -> bool {
    ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_compare, ::System::Prim<int32_t>::ToString(::ProjectZ::Game1::GameManager->CloakType));
    return true;
}

auto ::ProjectZ::InGame::Overlay::DialogActionUpdateObjects::Execute() -> bool {
    (::ProjectZ::Game1::GameManager->InGameOverlay->TextboxOverlay->UpdateObjects = true);
    return true;
}

auto ::ProjectZ::InGame::Overlay::DialogActionWait::__ctor(::System::String* key, ::System::String* value) -> ::ProjectZ::InGame::Overlay::DialogActionWait* {
    this->::ProjectZ::InGame::Overlay::DialogAction::__ctor();
    (this->_key = key);
    (this->_value = value);
    return this;
}

auto ::ProjectZ::InGame::Overlay::DialogActionWait::Execute() -> bool {
    return ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(this->_key), this->_value);
}

auto ::ProjectZ::InGame::Overlay::DialogActionCountdown::__ctor(float time_) -> ::ProjectZ::InGame::Overlay::DialogActionCountdown* {
    this->::ProjectZ::InGame::Overlay::DialogAction::__ctor();
    (this->Time = time_);
    return this;
}

auto ::ProjectZ::InGame::Overlay::DialogActionCountdown::Init() -> void {
    (this->_counter = this->Time);
}

auto ::ProjectZ::InGame::Overlay::DialogActionCountdown::Execute() -> bool {
    (this->_counter -= ::ProjectZ::Game1::DeltaTime);
    return (this->_counter <= 0.0f);
}

auto ::ProjectZ::InGame::Overlay::DialogActionFreezePlayer::__ctor(::System::String* key, ::System::String* value) -> ::ProjectZ::InGame::Overlay::DialogActionFreezePlayer* {
    this->::ProjectZ::InGame::Overlay::DialogAction::__ctor();
    (this->_key = key);
    (this->_value = value);
    return this;
}

auto ::ProjectZ::InGame::Overlay::DialogActionFreezePlayer::Execute() -> bool {
    ::ProjectZ::InGame::Map::MapManager::ObjLink->FreezePlayer();
    return ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(this->_key), this->_value);
}

auto ::ProjectZ::InGame::Overlay::DialogActionFreezePlayerTime::__ctor(int32_t time_) -> ::ProjectZ::InGame::Overlay::DialogActionFreezePlayerTime* {
    this->::ProjectZ::InGame::Overlay::DialogAction::__ctor();
    (this->_time = static_cast<float>(time_));
    return this;
}

auto ::ProjectZ::InGame::Overlay::DialogActionFreezePlayerTime::Init() -> void {
    (this->_counter = this->_time);
}

auto ::ProjectZ::InGame::Overlay::DialogActionFreezePlayerTime::Execute() -> bool {
    bool finished = (this->_counter <= 0.0f);
    (this->_counter -= ::ProjectZ::Game1::DeltaTime);
    ::ProjectZ::InGame::Map::MapManager::ObjLink->FreezePlayer();
    return finished;
}

auto ::ProjectZ::InGame::Overlay::DialogActionLockPlayerTime::__ctor(int32_t time_) -> ::ProjectZ::InGame::Overlay::DialogActionLockPlayerTime* {
    this->::ProjectZ::InGame::Overlay::DialogAction::__ctor();
    (this->_time = static_cast<float>(time_));
    return this;
}

auto ::ProjectZ::InGame::Overlay::DialogActionLockPlayerTime::Init() -> void {
    (this->_counter = this->_time);
}

auto ::ProjectZ::InGame::Overlay::DialogActionLockPlayerTime::Execute() -> bool {
    bool finished = (this->_counter <= 0.0f);
    (this->_counter -= ::ProjectZ::Game1::DeltaTime);
    ::ProjectZ::InGame::Map::MapManager::ObjLink->SeqLockPlayer();
    return finished;
}

auto ::ProjectZ::InGame::Overlay::DialogActionFreezePlayerSkippable::__ctor(int32_t time_) -> ::ProjectZ::InGame::Overlay::DialogActionFreezePlayerSkippable* {
    this->::ProjectZ::InGame::Overlay::DialogAction::__ctor();
    (this->_time = static_cast<float>(time_));
    return this;
}

auto ::ProjectZ::InGame::Overlay::DialogActionFreezePlayerSkippable::Init() -> void {
    (this->_counter = this->_time);
}

auto ::ProjectZ::InGame::Overlay::DialogActionFreezePlayerSkippable::Execute() -> bool {
    bool finished = (this->_counter <= 0.0f);
    (this->_counter -= ::ProjectZ::Game1::DeltaTime);
    if (::ProjectZ::InGame::Controls::ControlHandler::ButtonPressed(::ProjectZ::InGame::Controls::CButtons::Start, false))
    {
        return true;
    }
    ::ProjectZ::InGame::Map::MapManager::ObjLink->FreezePlayer();
    return finished;
}

auto ::ProjectZ::InGame::Overlay::DialogActionLockPlayer::__ctor(::System::String* key, ::System::String* value) -> ::ProjectZ::InGame::Overlay::DialogActionLockPlayer* {
    this->::ProjectZ::InGame::Overlay::DialogAction::__ctor();
    (this->_key = key);
    (this->_value = value);
    return this;
}

auto ::ProjectZ::InGame::Overlay::DialogActionLockPlayer::Execute() -> bool {
    ::ProjectZ::InGame::Map::MapManager::ObjLink->SeqLockPlayer();
    return ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(this->_key), this->_value);
}

auto ::ProjectZ::InGame::Overlay::DialogActionShake::__ctor(int32_t time_, int32_t maxX, int32_t maxY, float shakeSpeedX, float shakeSpeedY) -> ::ProjectZ::InGame::Overlay::DialogActionShake* {
    this->::ProjectZ::InGame::Overlay::DialogAction::__ctor();
    (this->_time = time_);
    (this->_maxX = maxX);
    (this->_maxY = maxY);
    (this->_shakeSpeedX = shakeSpeedX);
    (this->_shakeSpeedY = shakeSpeedY);
    return this;
}

auto ::ProjectZ::InGame::Overlay::DialogActionShake::Execute() -> bool {
    if (::ProjectZ::InGame::Things::GameSettings::ScreenShake)
    {
        ::ProjectZ::Game1::GameManager->ShakeScreen(this->_time, static_cast<float>(this->_maxX), static_cast<float>(this->_maxY), this->_shakeSpeedX, this->_shakeSpeedY, 1, 1);
    }
    return true;
}

auto ::ProjectZ::InGame::Overlay::DialogActionStopMusic::Execute() -> bool {
    ::ProjectZ::Game1::AudioManager->StopMusic_b(false);
    return true;
}

auto ::ProjectZ::InGame::Overlay::DialogActionStopMusicTime::__ctor(int32_t time_, int32_t priority) -> ::ProjectZ::InGame::Overlay::DialogActionStopMusicTime* {
    this->::ProjectZ::InGame::Overlay::DialogAction::__ctor();
    (this->_time = time_);
    (this->_priority = priority);
    return this;
}

auto ::ProjectZ::InGame::Overlay::DialogActionStopMusicTime::Execute() -> bool {
    ::ProjectZ::Game1::AudioManager->StopMusic_i_i(this->_time, this->_priority);
    return true;
}

auto ::ProjectZ::InGame::Overlay::DialogActionPlayMusic::__ctor(int32_t songNr, int32_t priority) -> ::ProjectZ::InGame::Overlay::DialogActionPlayMusic* {
    this->::ProjectZ::InGame::Overlay::DialogAction::__ctor();
    (this->_songNr = songNr);
    (this->_priority = priority);
    return this;
}

auto ::ProjectZ::InGame::Overlay::DialogActionPlayMusic::Execute() -> bool {
    if ((this->_priority < 0))
    {
        ::ProjectZ::Game1::AudioManager->StopMusic_b(false);
        return true;
    }
    ::ProjectZ::Game1::AudioManager->SetMusic(this->_songNr, this->_priority, true);
    if ((this->_songNr >= 0))
    {
        ::ProjectZ::Game1::AudioManager->PlayMusic(true);
    }
    return true;
}

auto ::ProjectZ::InGame::Overlay::DialogActionMusicSpeed::__ctor(float playbackSpeed) -> ::ProjectZ::InGame::Overlay::DialogActionMusicSpeed* {
    this->::ProjectZ::InGame::Overlay::DialogAction::__ctor();
    (this->_playbackSpeed = playbackSpeed);
    return this;
}

auto ::ProjectZ::InGame::Overlay::DialogActionMusicSpeed::Execute() -> bool {
    ::ProjectZ::Game1::AudioManager->SetMusicPlaybackSpeed(this->_playbackSpeed);
    return true;
}

auto ::ProjectZ::InGame::Overlay::DialogActionSoundEffect::__ctor(::System::String* soundEffect) -> ::ProjectZ::InGame::Overlay::DialogActionSoundEffect* {
    this->::ProjectZ::InGame::Overlay::DialogAction::__ctor();
    (this->_soundEffect = soundEffect);
    return this;
}

auto ::ProjectZ::InGame::Overlay::DialogActionSoundEffect::Execute() -> bool {
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(this->_soundEffect, true, 1.0f, 0.0f, false, 0.0f);
    return true;
}

auto ::ProjectZ::InGame::Overlay::DialogActionCheckItem::__ctor(::System::String* itemName, int32_t count, ::System::String* resultKey) -> ::ProjectZ::InGame::Overlay::DialogActionCheckItem* {
    this->::ProjectZ::InGame::Overlay::DialogAction::__ctor();
    (this->_itemName = itemName);
    (this->_count = count);
    (this->_resultKey = resultKey);
    return this;
}

auto ::ProjectZ::InGame::Overlay::DialogActionCheckItem::Execute() -> bool {
    ::ProjectZ::InGame::Things::GameItemCollected* item = ::ProjectZ::Game1::GameManager->GetItem(this->_itemName);
    bool checkState = ((static_cast<::System::Object*>(item) != static_cast<::System::Object*>(nullptr)) && (item->Count >= this->_count));
    ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_resultKey, (checkState ? __S(73) : __S(7)));
    return true;
}

auto ::ProjectZ::InGame::Overlay::DialogActionCooldown::__ctor(int32_t cooldownTime, ::System::String* resultKey) -> ::ProjectZ::InGame::Overlay::DialogActionCooldown* {
    this->::ProjectZ::InGame::Overlay::DialogAction::__ctor();
    (this->_cooldownTime = cooldownTime);
    (this->_resultKey = resultKey);
    (this->_lastExecutionTime = static_cast<double>((-this->_cooldownTime)));
    return this;
}

auto ::ProjectZ::InGame::Overlay::DialogActionCooldown::Execute() -> bool {
    if (((this->_lastExecutionTime <= ::ProjectZ::Game1::TotalGameTime) && (::ProjectZ::Game1::TotalGameTime < (this->_lastExecutionTime + static_cast<double>(this->_cooldownTime)))))
    {
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_resultKey, __S(7));
        return true;
    }
    (this->_lastExecutionTime = ::ProjectZ::Game1::TotalGameTime);
    ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_resultKey, __S(73));
    return true;
}

auto ::ProjectZ::InGame::Overlay::DialogActionAddItem::__ctor(::System::String* itemName, int32_t amount) -> ::ProjectZ::InGame::Overlay::DialogActionAddItem* {
    this->::ProjectZ::InGame::Overlay::DialogAction::__ctor();
    (this->_itemName = itemName);
    (this->_amount = amount);
    return this;
}

auto ::ProjectZ::InGame::Overlay::DialogActionAddItem::Execute() -> bool {
    if (::ProjectZ::Game1::GameManager->InGameOverlay->TextboxOverlay->IsOpen)
    {
        return false;
    }
    ::ProjectZ::InGame::Things::GameItemCollected* item = (::System::gc_alloc<::ProjectZ::InGame::Things::GameItemCollected>())->__ctor(this->_itemName);
    if ((this->_amount > 0))
    {
        (item->Count = this->_amount);
    }
    else
    {
        (item->Count = ::ProjectZ::Game1::GameManager->ItemManager->get_Item(this->_itemName)->Count);
    }
    ::ProjectZ::InGame::Map::MapManager::ObjLink->PickUpItem(item, true, true, true);
    return true;
}

auto ::ProjectZ::InGame::Overlay::DialogActionSeqSetPosition::__ctor(::System::String* animatorId, ::Microsoft::Xna::Framework::Vector2 newPosition) -> ::ProjectZ::InGame::Overlay::DialogActionSeqSetPosition* {
    this->::ProjectZ::InGame::Overlay::DialogAction::__ctor();
    (this->_animatorId = animatorId);
    (this->_newPosition = newPosition);
    return this;
}

auto ::ProjectZ::InGame::Overlay::DialogActionSeqSetPosition::Execute() -> bool {
    ::ProjectZ::InGame::Overlay::Sequences::GameSequence* gameSequence = ::ProjectZ::Game1::GameManager->InGameOverlay->GetCurrentGameSequence();
    if ((static_cast<::System::Object*>(gameSequence) == static_cast<::System::Object*>(nullptr)))
    {
        return false;
    }
    gameSequence->SetPosition(this->_animatorId, this->_newPosition);
    return true;
}

auto ::ProjectZ::InGame::Overlay::DialogActionSeqLerp::__ctor(::System::String* animatorId, ::Microsoft::Xna::Framework::Vector2 newPosition, float moveSpeed) -> ::ProjectZ::InGame::Overlay::DialogActionSeqLerp* {
    this->::ProjectZ::InGame::Overlay::DialogAction::__ctor();
    (this->_drawableId = animatorId);
    (this->_targetPosition = newPosition);
    (this->_moveSpeed = moveSpeed);
    return this;
}

auto ::ProjectZ::InGame::Overlay::DialogActionSeqLerp::Execute() -> bool {
    ::ProjectZ::InGame::Overlay::Sequences::GameSequence* gameSequence = ::ProjectZ::Game1::GameManager->InGameOverlay->GetCurrentGameSequence();
    if ((static_cast<::System::Object*>(gameSequence) == static_cast<::System::Object*>(nullptr)))
    {
        return false;
    }
    gameSequence->StartPositionTransition(this->_drawableId, this->_targetPosition, this->_moveSpeed);
    return true;
}

auto ::ProjectZ::InGame::Overlay::DialogActionSeqColorLerp::__ctor(::System::String* animatorId, ::Microsoft::Xna::Framework::Color targetColor, int32_t transitionTime) -> ::ProjectZ::InGame::Overlay::DialogActionSeqColorLerp* {
    this->::ProjectZ::InGame::Overlay::DialogAction::__ctor();
    (this->_drawableId = animatorId);
    (this->_targetColor = targetColor);
    (this->_transitionTime = transitionTime);
    return this;
}

auto ::ProjectZ::InGame::Overlay::DialogActionSeqColorLerp::Execute() -> bool {
    ::ProjectZ::InGame::Overlay::Sequences::GameSequence* gameSequence = ::ProjectZ::Game1::GameManager->InGameOverlay->GetCurrentGameSequence();
    if ((static_cast<::System::Object*>(gameSequence) == static_cast<::System::Object*>(nullptr)))
    {
        return false;
    }
    gameSequence->StartColorTransition(this->_drawableId, this->_targetColor, this->_transitionTime);
    return true;
}

auto ::ProjectZ::InGame::Overlay::DialogActionSeqPlay::__ctor(::System::String* animatorId, ::System::String* animationId) -> ::ProjectZ::InGame::Overlay::DialogActionSeqPlay* {
    this->::ProjectZ::InGame::Overlay::DialogAction::__ctor();
    (this->_animatorId = animatorId);
    (this->_animationId = animationId);
    return this;
}

auto ::ProjectZ::InGame::Overlay::DialogActionSeqPlay::Execute() -> bool {
    ::ProjectZ::InGame::Overlay::Sequences::GameSequence* gameSequence = ::ProjectZ::Game1::GameManager->InGameOverlay->GetCurrentGameSequence();
    if ((static_cast<::System::Object*>(gameSequence) == static_cast<::System::Object*>(nullptr)))
    {
        return false;
    }
    gameSequence->PlayAnimation(this->_animatorId, this->_animationId);
    return true;
}

auto ::ProjectZ::InGame::Overlay::DialogActionFinishAnimation::__ctor(::System::String* animatorId, int32_t stopFrameIndex) -> ::ProjectZ::InGame::Overlay::DialogActionFinishAnimation* {
    this->::ProjectZ::InGame::Overlay::DialogAction::__ctor();
    (this->_animatorId = animatorId);
    (this->_stopFrameIndex = stopFrameIndex);
    return this;
}

auto ::ProjectZ::InGame::Overlay::DialogActionFinishAnimation::Execute() -> bool {
    ::ProjectZ::InGame::Overlay::Sequences::GameSequence* gameSequence = ::ProjectZ::Game1::GameManager->InGameOverlay->GetCurrentGameSequence();
    if ((static_cast<::System::Object*>(gameSequence) == static_cast<::System::Object*>(nullptr)))
    {
        return false;
    }
    gameSequence->FinishAnimation(this->_animatorId, this->_stopFrameIndex);
    return true;
}

auto ::ProjectZ::InGame::Overlay::DialogActionAddItemAmount::__ctor(::System::String* itemName, int32_t amount) -> ::ProjectZ::InGame::Overlay::DialogActionAddItemAmount* {
    this->::ProjectZ::InGame::Overlay::DialogAction::__ctor();
    (this->_itemName = itemName);
    (this->_amount = amount);
    return this;
}

auto ::ProjectZ::InGame::Overlay::DialogActionAddItemAmount::Execute() -> bool {
    if (::ProjectZ::Game1::GameManager->InGameOverlay->TextboxOverlay->IsOpen)
    {
        return false;
    }
    if ((static_cast<::System::Object*>(::ProjectZ::Game1::GameManager->GetItem(this->_itemName)) == static_cast<::System::Object*>(nullptr)))
    {
        return true;
    }
    ::ProjectZ::InGame::Things::GameItemCollected* item = (::System::gc_alloc<::ProjectZ::InGame::Things::GameItemCollected>())->__ctor(this->_itemName);
    if ((this->_amount > 0))
    {
        (item->Count = this->_amount);
    }
    ::ProjectZ::InGame::Map::MapManager::ObjLink->PickUpItem(item, false, false, false);
    return true;
}

auto ::ProjectZ::InGame::Overlay::DialogActionRemoveItem::__ctor(::System::String* itemName, int32_t count, ::System::String* resultKey) -> ::ProjectZ::InGame::Overlay::DialogActionRemoveItem* {
    this->::ProjectZ::InGame::Overlay::DialogAction::__ctor();
    (this->_itemName = itemName);
    (this->_count = count);
    (this->_resultKey = resultKey);
    return this;
}

auto ::ProjectZ::InGame::Overlay::DialogActionRemoveItem::Execute() -> bool {
    if (::ProjectZ::Game1::GameManager->RemoveItem(this->_itemName, this->_count))
    {
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_resultKey, __S(73));
    }
    else
    {
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_resultKey, __S(7));
    }
    return true;
}

auto ::ProjectZ::InGame::Overlay::DialogActionRemoveEquipment::__ctor(::System::String* itemName, ::System::String* resultKey) -> ::ProjectZ::InGame::Overlay::DialogActionRemoveEquipment* {
    this->::ProjectZ::InGame::Overlay::DialogAction::__ctor();
    (this->_itemName = itemName);
    (this->_resultKey = resultKey);
    return this;
}

auto ::ProjectZ::InGame::Overlay::DialogActionRemoveEquipment::Execute() -> bool {
    bool removed = ::ProjectZ::Game1::GameManager->RemoveEquipment(this->_itemName);
    ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_resultKey, (removed ? __S(73) : __S(7)));
    return true;
}

auto ::ProjectZ::InGame::Overlay::DialogActionBuyItem::__ctor(::System::String* key) -> ::ProjectZ::InGame::Overlay::DialogActionBuyItem* {
    this->::ProjectZ::InGame::Overlay::DialogAction::__ctor();
    (this->_key = key);
    return this;
}

auto ::ProjectZ::InGame::Overlay::DialogActionBuyItem::Execute() -> bool {
    ::System::String* itemName = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(__S(74));
    ::System::String* itemPriceString = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(__S(75));
    int32_t itemPrice = ::System::Prim<int32_t>::Parse(itemPriceString);
    ::System::String* itemCountString = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(__S(76));
    int32_t itemCount = ::System::Prim<int32_t>::Parse(itemCountString);
    ::ProjectZ::InGame::Things::GameItem* baseItem = ::ProjectZ::Game1::GameManager->ItemManager->get_Item(itemName);
    ::ProjectZ::InGame::Things::GameItemCollected* buyItem = ::ProjectZ::Game1::GameManager->GetItem(baseItem->Name);
    ::ProjectZ::InGame::Things::GameItemCollected* rubyItem = ::ProjectZ::Game1::GameManager->GetItem(__S(77));
    int32_t ownedCount = 0;
    int32_t maxCount = 99;
    if (::System::String::op_Equality(itemName, __S(78)))
    {
        (buyItem = ::ProjectZ::Game1::GameManager->GetItem(__S(79)));
    }
    if ((::System::String::op_Equality(itemName, __S(80)) && (static_cast<::System::Object*>(buyItem) == static_cast<::System::Object*>(nullptr))))
    {
        (buyItem = ::ProjectZ::Game1::GameManager->GetItem(__S(81)));
    }
    if (::System::String::op_Equality(itemName, __S(82)))
    {
        (ownedCount = ::ProjectZ::Game1::GameManager->CurrentHealth);
        (maxCount = (::ProjectZ::Game1::GameManager->MaxHearts * 4));
    }
    else
    {
        if ((static_cast<::System::Object*>(buyItem) != static_cast<::System::Object*>(nullptr)))
        {
            (ownedCount = buyItem->Count);
            (maxCount = ::ProjectZ::Game1::GameManager->ItemManager->get_Item(buyItem->Name)->MaxCount);
        }
    }
    if ((((static_cast<::System::Object*>(buyItem) != static_cast<::System::Object*>(nullptr)) && ::System::String::op_Equality(buyItem->Name, __S(83))) && ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(__S(84)), __S(73))))
    {
        (maxCount += 20);
    }
    if ((((static_cast<::System::Object*>(buyItem) != static_cast<::System::Object*>(nullptr)) && ::System::String::op_Equality(buyItem->Name, __S(85))) && ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(__S(86)), __S(73))))
    {
        (maxCount += 30);
    }
    if ((((static_cast<::System::Object*>(buyItem) != static_cast<::System::Object*>(nullptr)) && ::System::String::op_Equality(buyItem->Name, __S(79))) && ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(__S(87)), __S(73))))
    {
        (maxCount += 30);
    }
    if ((ownedCount >= maxCount))
    {
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_key, __S(88));
    }
    else
    {
        if (((static_cast<::System::Object*>(rubyItem) != static_cast<::System::Object*>(nullptr)) && (rubyItem->Count >= itemPrice)))
        {
            ::ProjectZ::InGame::Things::GameItemCollected* item = (::System::gc_alloc<::ProjectZ::InGame::Things::GameItemCollected>())->__ctor(itemName);
            (item->Count = itemCount);
            ::ProjectZ::InGame::Map::MapManager::ObjLink->PickUpItem(item, false, true, true);
            (rubyItem->Count -= itemPrice);
            ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_key, __S(7));
        }
        else
        {
            ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_key, __S(73));
        }
    }
    return true;
}

auto ::ProjectZ::InGame::Overlay::DialogActionOpenBook::Execute() -> bool {
    ::ProjectZ::Game1::GameManager->InGameOverlay->OpenPhotoOverlay();
    return true;
}

auto ::ProjectZ::InGame::Overlay::DialogActionStartSequence::__ctor(::System::String* sequenceName) -> ::ProjectZ::InGame::Overlay::DialogActionStartSequence* {
    this->::ProjectZ::InGame::Overlay::DialogAction::__ctor();
    (this->_sequenceName = sequenceName);
    return this;
}

auto ::ProjectZ::InGame::Overlay::DialogActionStartSequence::Execute() -> bool {
    ::ProjectZ::Game1::GameManager->InGameOverlay->StartSequence(this->_sequenceName);
    return true;
}

auto ::ProjectZ::InGame::Overlay::DialogActionCloseOverlay::__ctor() -> ::ProjectZ::InGame::Overlay::DialogActionCloseOverlay* {
    this->::ProjectZ::InGame::Overlay::DialogAction::__ctor();
    return this;
}

auto ::ProjectZ::InGame::Overlay::DialogActionCloseOverlay::Execute() -> bool {
    ::ProjectZ::Game1::GameManager->InGameOverlay->CloseOverlay();
    return true;
}

auto ::ProjectZ::InGame::Overlay::DialogActionFillHearts::__ctor() -> ::ProjectZ::InGame::Overlay::DialogActionFillHearts* {
    this->::ProjectZ::InGame::Overlay::DialogAction::__ctor();
    return this;
}

auto ::ProjectZ::InGame::Overlay::DialogActionFillHearts::Execute() -> bool {
    bool fullHearts = (::ProjectZ::Game1::GameManager->CurrentHealth >= (::ProjectZ::Game1::GameManager->MaxHearts * 4));
    ::ProjectZ::Game1::GameManager->SaveManager->SetString(__S(89), (fullHearts ? __S(73) : __S(7)));
    ::ProjectZ::Game1::GameManager->HealPlayer(99);
    ::ProjectZ::InGame::Graphics::ItemDrawHelper::EnableHeartAnimationSound();
    return true;
}

auto ::ProjectZ::InGame::Overlay::DialogActionSpawnObject::__ctor(::System::String* positionKey, ::System::String* objectId, ::System::String* strParameter) -> ::ProjectZ::InGame::Overlay::DialogActionSpawnObject* {
    this->::ProjectZ::InGame::Overlay::DialogAction::__ctor();
    (this->_positionKey = positionKey);
    (this->_objectId = objectId);
    (this->_strParameter = strParameter);
    return this;
}

auto ::ProjectZ::InGame::Overlay::DialogActionSpawnObject::Execute() -> bool {
    ::System::Array<::System::String*>* parameters = this->_strParameter->Split((char16_t)46, static_cast<::System::StringSplitOptions>(0));
    {
        int32_t i = 0;
        for (; (i < parameters->get_Length()); (i++))
        {
            (parameters->at(i) = parameters->at(i)->Replace(__S(90), __S(8)));
        }
    }
    ::System::Array<::System::Object*>* objectParameter = ::ProjectZ::InGame::SaveLoad::MapData::GetParameter(this->_objectId, parameters);
    (objectParameter->at(0) = static_cast<::System::Object*>(::ProjectZ::InGame::GameObjects::Things::ObjPositionDialog::CurrentMap));
    (objectParameter->at(1) = ::System::box<int32_t>(::ProjectZ::Game1::GameManager->SaveManager->GetInt_s(::System::String::Concat(this->_positionKey, __S(91)))));
    (objectParameter->at(2) = ::System::box<int32_t>(::ProjectZ::Game1::GameManager->SaveManager->GetInt_s(::System::String::Concat(this->_positionKey, __S(92)))));
    ::ProjectZ::InGame::GameObjects::Things::ObjPositionDialog::CurrentMap->Objects->SpawnObject_s_oA(this->_objectId, objectParameter);
    return true;
}

auto ::ProjectZ::InGame::Overlay::DialogActionChangeMap::__ctor(::System::String* mapName, ::System::String* entryName) -> ::ProjectZ::InGame::Overlay::DialogActionChangeMap* {
    this->::ProjectZ::InGame::Overlay::DialogAction::__ctor();
    (this->_mapName = mapName);
    (this->_entryName = entryName);
    return this;
}

auto ::ProjectZ::InGame::Overlay::DialogActionChangeMap::Execute() -> bool {
    ::ProjectZ::InGame::GameSystems::MapTransitionSystem* transitionSystem = ::System::cast<::ProjectZ::InGame::GameSystems::MapTransitionSystem>(::ProjectZ::Game1::GameManager->GameSystems->get_Item(::System::TypeOf<::ProjectZ::InGame::GameSystems::MapTransitionSystem>()));
    transitionSystem->AppendMapChange_s_s_b_b_Color_b(this->_mapName, this->_entryName, false, false, ::Microsoft::Xna::Framework::Color::get_White(), true);
    transitionSystem->SetColorMode(::Microsoft::Xna::Framework::Color::get_White(), 1.0f, true);
    (::ProjectZ::InGame::Map::MapManager::ObjLink->MapTransitionStart = ::System::Nullable<::Microsoft::Xna::Framework::Vector2>((::Microsoft::Xna::Framework::Vector2)(::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position())));
    (::ProjectZ::InGame::Map::MapManager::ObjLink->MapTransitionEnd = ::System::Nullable<::Microsoft::Xna::Framework::Vector2>((::Microsoft::Xna::Framework::Vector2)(::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position())));
    (::ProjectZ::InGame::Map::MapManager::ObjLink->TransitionOutWalking = false);
    return true;
}

auto ::ProjectZ::InGame::Overlay::DialogActionSaveHistory::__ctor(bool enable) -> ::ProjectZ::InGame::Overlay::DialogActionSaveHistory* {
    this->::ProjectZ::InGame::Overlay::DialogAction::__ctor();
    (this->_enable = enable);
    return this;
}

auto ::ProjectZ::InGame::Overlay::DialogActionSaveHistory::Execute() -> bool {
    if ((this->_enable && (!::ProjectZ::Game1::GameManager->SaveManager->get_HistoryEnabled())))
    {
        ::ProjectZ::InGame::SaveLoad::SaveGameSaveLoad::FillSaveState_GameManager(::ProjectZ::Game1::GameManager);
        ::ProjectZ::Game1::GameManager->SaveManager->EnableHistory();
    }
    else
    {
        if (((!this->_enable) && (!::ProjectZ::InGame::Map::MapManager::ObjLink->get_SavePreItemPickup())))
        {
            ::ProjectZ::InGame::SaveLoad::SaveGameSaveLoad::ClearSaveState();
            ::ProjectZ::Game1::GameManager->SaveManager->DisableHistory();
        }
    }
    return true;
}

auto ::ProjectZ::InGame::Overlay::DialogDisableOptions::__ctor(bool enable) -> ::ProjectZ::InGame::Overlay::DialogDisableOptions* {
    this->::ProjectZ::InGame::Overlay::DialogAction::__ctor();
    (this->_enable = enable);
    return this;
}

auto ::ProjectZ::InGame::Overlay::DialogDisableOptions::Execute() -> bool {
    ::System::String* enable = ::System::Prim<int32_t>::ToString(::System::Convert::ToInt32(this->_enable));
    ::ProjectZ::Game1::GameManager->SaveManager->SetString(__S(93), enable);
    return true;
}

auto ::ProjectZ::InGame::Overlay::DialogDisableInventory::__ctor(bool enable) -> ::ProjectZ::InGame::Overlay::DialogDisableInventory* {
    this->::ProjectZ::InGame::Overlay::DialogAction::__ctor();
    (this->_enable = enable);
    return this;
}

auto ::ProjectZ::InGame::Overlay::DialogDisableInventory::Execute() -> bool {
    ::System::String* enable = ::System::Prim<int32_t>::ToString(::System::Convert::ToInt32(this->_enable));
    ::ProjectZ::Game1::GameManager->SaveManager->SetString(__S(94), enable);
    return true;
}

auto ::ProjectZ::InGame::Overlay::DialogPath::__ctor_s_s(::System::String* variableKey, ::System::String* condition) -> ::ProjectZ::InGame::Overlay::DialogPath* {
    this->Action = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::Overlay::DialogAction*>>();
    (this->VariableKey = variableKey);
    (this->Condition = condition);
    return this;
}

auto ::ProjectZ::InGame::Overlay::DialogPath::__ctor_s(::System::String* variableKey) -> ::ProjectZ::InGame::Overlay::DialogPath* {
    this->Action = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::Overlay::DialogAction*>>();
    (this->VariableKey = variableKey);
    return this;
}

// ---- PresetSettingsPage.cs
auto ::ProjectZ::InGame::Pages::PresetOptionsPage::__ctor(int32_t width, int32_t height) -> ::ProjectZ::InGame::Pages::PresetOptionsPage* {
    this->_tooltips = ::System::gc_new<::System::Collections::Generic::List<::System::String*>>();
    this->::ProjectZ::InGame::Interface::InterfacePage::__ctor();
    (this->EnableTooltips = true);
    (this->_presetSettingsLayout = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t1->Size = ::Microsoft::Xna::Framework::Point(width, (height - 12))); (__t1->Selectable = true); return __t1; }()));
    int32_t buttonWidth = 320;
    ::Microsoft::Xna::Framework::Point buttonSize = ::Microsoft::Xna::Framework::Point(150, 14);
    this->_presetSettingsLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>((::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceLabel>())->__ctor_SpriteFont_s_Point_Point(::ProjectZ::InGame::Graphics::Resources::GameHeaderFont, __S(3416), ::Microsoft::Xna::Framework::Point(buttonWidth, static_cast<int32_t>((static_cast<double>(height) * ::ProjectZ::InGame::Things::Values::MenuHeaderSize))), ::Microsoft::Xna::Framework::Point(0, 0))));
    (this->_contentLayout = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t2->Size = ::Microsoft::Xna::Framework::Point(width, static_cast<int32_t>(((static_cast<double>(height) * ::ProjectZ::InGame::Things::Values::MenuContentSize) - 12.0)))); (__t2->Selectable = true); (__t2->ContentAlignment = ::ProjectZ::InGame::Interface::InterfaceElement_Gravities::Top); return __t2; }()));
    this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>((::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceButton>())->__ctor_Point_Point_s_BFunction(buttonSize, ::Microsoft::Xna::Framework::Point(1, 2), __S(3417), ::System::Delegate<void(::ProjectZ::InGame::Interface::InterfaceElement*)>::New({static_cast<::System::Object*>(this)}, [=, this](::ProjectZ::InGame::Interface::InterfaceElement* element) -> void
        {
            this->RestoreDefaults();
            return;
        }))));
    this->_tooltips->Add(__S(3418));
    this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>((::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceButton>())->__ctor_Point_Point_s_BFunction(buttonSize, ::Microsoft::Xna::Framework::Point(1, 2), __S(3419), ::System::Delegate<void(::ProjectZ::InGame::Interface::InterfaceElement*)>::New({static_cast<::System::Object*>(this)}, [=, this](::ProjectZ::InGame::Interface::InterfaceElement* element) -> void
        {
            this->SetModernValues();
            return;
        }))));
    this->_tooltips->Add(__S(3420));
    this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>((::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceButton>())->__ctor_Point_Point_s_BFunction(buttonSize, ::Microsoft::Xna::Framework::Point(1, 2), __S(3421), ::System::Delegate<void(::ProjectZ::InGame::Interface::InterfaceElement*)>::New({static_cast<::System::Object*>(this)}, [=, this](::ProjectZ::InGame::Interface::InterfaceElement* element) -> void
        {
            this->SetClassicValues();
            return;
        }))));
    this->_tooltips->Add(__S(3422));
    this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>((::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceButton>())->__ctor_Point_Point_s_BFunction(buttonSize, ::Microsoft::Xna::Framework::Point(1, 2), __S(3423), ::System::Delegate<void(::ProjectZ::InGame::Interface::InterfaceElement*)>::New({static_cast<::System::Object*>(this)}, [=, this](::ProjectZ::InGame::Interface::InterfaceElement* element) -> void
        {
            this->SetHybridValues();
            return;
        }))));
    this->_tooltips->Add(__S(3424));
    this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>((::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceButton>())->__ctor_Point_Point_s_BFunction(buttonSize, ::Microsoft::Xna::Framework::Point(1, 2), __S(3425), ::System::Delegate<void(::ProjectZ::InGame::Interface::InterfaceElement*)>::New({static_cast<::System::Object*>(this)}, [=, this](::ProjectZ::InGame::Interface::InterfaceElement* element) -> void
        {
            this->SetPuristValues();
            return;
        }))));
    this->_tooltips->Add(__S(3426));
    (this->_bottomBar = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t3 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t3->Size = ::Microsoft::Xna::Framework::Point(width, static_cast<int32_t>((static_cast<double>(height) * ::ProjectZ::InGame::Things::Values::MenuFooterSize)))); (__t3->Selectable = true); (__t3->HorizontalMode = true); return __t3; }()));
    this->_bottomBar->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>((::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceButton>())->__ctor_Point_Point_s_BFunction(::Microsoft::Xna::Framework::Point(100, 18), ::Microsoft::Xna::Framework::Point(2, 4), __S(3197), ::System::Delegate<void(::ProjectZ::InGame::Interface::InterfaceElement*)>::New({}, [=](::ProjectZ::InGame::Interface::InterfaceElement* element) -> void
        {
            ::ProjectZ::Game1::UiPageManager->PopPage(static_cast<::System::Collections::Generic::Dictionary<::System::String*, ::System::Object*>*>(nullptr), ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::RightToLeft, ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::RightToLeft, false);
            return;
        }))));
    this->_presetSettingsLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_contentLayout));
    this->_presetSettingsLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_bottomBar));
    (this->PageLayout = static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_presetSettingsLayout));
    return this;
}

auto ::ProjectZ::InGame::Pages::PresetOptionsPage::Update(::ProjectZ::InGame::Controls::CButtons pressedButtons, ::Microsoft::Xna::Framework::GameTime* gameTime) -> void {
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

auto ::ProjectZ::InGame::Pages::PresetOptionsPage::OnLoad(::System::Collections::Generic::Dictionary<::System::String*, ::System::Object*>* intent) -> void {
    this->_bottomBar->Deselect(false);
    this->_bottomBar->Select(::ProjectZ::InGame::Interface::InterfaceElement_Directions::Left, false);
    this->_bottomBar->Deselect(false);
    this->PageLayout->Deselect(false);
    this->PageLayout->Select(::ProjectZ::InGame::Interface::InterfaceElement_Directions::Top, false);
}

auto ::ProjectZ::InGame::Pages::PresetOptionsPage::RestoreDefaults() -> void {
    ::ProjectZ::InGame::Things::GameSettings::RestoreDefaults();
    this->UpdateSettingsGUI();
}

auto ::ProjectZ::InGame::Pages::PresetOptionsPage::SetModernValues() -> void {
    (::ProjectZ::InGame::Things::GameSettings::ClassicSword = false);
    (::ProjectZ::InGame::Things::GameSettings::VarWidthFont = true);
    (::ProjectZ::InGame::Things::GameSettings::Unmissables = true);
    (::ProjectZ::InGame::Things::GameSettings::PhotosColor = true);
    (::ProjectZ::InGame::Things::GameSettings::MapTeleport = 1);
    (::ProjectZ::InGame::Things::GameSettings::CameraMode = 0);
    (::ProjectZ::InGame::Things::GameSettings::ModernFogEnabled = true);
    (::ProjectZ::InGame::Things::GameSettings::ModernFogDungeon = true);
    (::ProjectZ::InGame::Things::GameSettings::ModernFogSharp = 0.25f);
    (::ProjectZ::InGame::Things::GameSettings::ModernFogOpacity = 0.95f);
    (::ProjectZ::InGame::Things::GameSettings::ModernFogFade = 250);
    (::ProjectZ::InGame::Things::GameSettings::ClassicOverworld = false);
    (::ProjectZ::InGame::Things::GameSettings::ClassicHouses = false);
    (::ProjectZ::InGame::Things::GameSettings::ClassicCaves = false);
    (::ProjectZ::InGame::Things::GameSettings::ClassicDungeons = false);
    (::ProjectZ::InGame::Things::GameSettings::ClassicCastle = false);
    (::ProjectZ::InGame::Things::GameSettings::ClassicEgg = false);
    (::ProjectZ::InGame::Things::GameSettings::Classic2DMaps = false);
    (::ProjectZ::InGame::Things::GameSettings::ClassicBosses = false);
    (::ProjectZ::InGame::Things::GameSettings::ClassicBorder = 0);
    (::ProjectZ::InGame::Things::GameSettings::CameraLock = false);
    (::ProjectZ::InGame::Things::GameSettings::GlobalLights = true);
    (::ProjectZ::InGame::Things::GameSettings::ObjectLights = true);
    (::ProjectZ::InGame::Things::GameSettings::ScreenShake = true);
    (::ProjectZ::InGame::Things::GameSettings::ExScreenShake = true);
    (::ProjectZ::InGame::Things::GameSettings::ClassicSprites = false);
    (::ProjectZ::InGame::Things::GameSettings::FogEffects = true);
    (::ProjectZ::InGame::Things::GameSettings::PixelSnapping = false);
    (::ProjectZ::InGame::Things::GameSettings::EnableShadows = true);
    (::ProjectZ::InGame::Things::GameSettings::ClassicMusic = false);
    (::ProjectZ::InGame::Things::GameSettings::OldMovement = false);
    (::ProjectZ::InGame::Things::GameSettings::DigitalAnalog = false);
    (::ProjectZ::InGame::Things::GameSettings::EnemyBonusHP = 0);
    (::ProjectZ::InGame::Things::GameSettings::DamageFactor = 4);
    (::ProjectZ::InGame::Things::GameSettings::DmgCooldown = 16);
    (::ProjectZ::InGame::Things::GameSettings::MoveSpeedAdded = 0.0f);
    (::ProjectZ::InGame::Things::GameSettings::NoHeartDrops = false);
    (::ProjectZ::InGame::Things::GameSettings::NoDamageLaunch = false);
    (::ProjectZ::InGame::Things::GameSettings::MirrorReflects = true);
    (::ProjectZ::InGame::Things::GameSettings::SwGrabNormal = true);
    (::ProjectZ::InGame::Things::GameSettings::SwGrabWorldItem = false);
    (::ProjectZ::InGame::Things::GameSettings::SwGrabFairy = true);
    (::ProjectZ::InGame::Things::GameSettings::SwGrabSmallKey = false);
    (::ProjectZ::InGame::Things::GameSettings::SwBoomerang = true);
    (::ProjectZ::InGame::Things::GameSettings::SwSmackBombs = true);
    (::ProjectZ::InGame::Things::GameSettings::SwMissileBlock = false);
    (::ProjectZ::InGame::Things::GameSettings::SwBreakPots = true);
    (::ProjectZ::InGame::Things::GameSettings::SwBeamShrubs = false);
    this->UpdateSettingsGUI();
}

auto ::ProjectZ::InGame::Pages::PresetOptionsPage::SetClassicValues() -> void {
    (::ProjectZ::InGame::Things::GameSettings::ClassicSword = false);
    (::ProjectZ::InGame::Things::GameSettings::Unmissables = true);
    (::ProjectZ::InGame::Things::GameSettings::PhotosColor = false);
    (::ProjectZ::InGame::Things::GameSettings::MapTeleport = 0);
    (::ProjectZ::InGame::Things::GameSettings::CameraMode = 1);
    (::ProjectZ::InGame::Things::GameSettings::ClassicScrolling = true);
    (::ProjectZ::InGame::Things::GameSettings::ClassicOverworld = false);
    (::ProjectZ::InGame::Things::GameSettings::ClassicHouses = false);
    (::ProjectZ::InGame::Things::GameSettings::ClassicCaves = false);
    (::ProjectZ::InGame::Things::GameSettings::ClassicDungeons = false);
    (::ProjectZ::InGame::Things::GameSettings::ClassicCastle = false);
    (::ProjectZ::InGame::Things::GameSettings::ClassicEgg = false);
    (::ProjectZ::InGame::Things::GameSettings::Classic2DMaps = false);
    (::ProjectZ::InGame::Things::GameSettings::ClassicBosses = false);
    (::ProjectZ::InGame::Things::GameSettings::ClassicBorder = 1);
    (::ProjectZ::InGame::Things::GameSettings::ClassicAlpha = 1.0f);
    (::ProjectZ::InGame::Things::GameSettings::CameraLock = true);
    (::ProjectZ::InGame::Things::GameSettings::GlobalLights = true);
    (::ProjectZ::InGame::Things::GameSettings::ObjectLights = false);
    (::ProjectZ::InGame::Things::GameSettings::ScreenShake = true);
    (::ProjectZ::InGame::Things::GameSettings::ExScreenShake = true);
    (::ProjectZ::InGame::Things::GameSettings::ClassicSprites = true);
    (::ProjectZ::InGame::Things::GameSettings::FogEffects = false);
    (::ProjectZ::InGame::Things::GameSettings::PixelSnapping = false);
    (::ProjectZ::InGame::Things::GameSettings::EnableShadows = true);
    (::ProjectZ::InGame::Things::GameSettings::ClassicMusic = true);
    (::ProjectZ::InGame::Things::GameSettings::OldMovement = false);
    (::ProjectZ::InGame::Things::GameSettings::DigitalAnalog = false);
    (::ProjectZ::InGame::Things::GameSettings::EnemyBonusHP = 0);
    (::ProjectZ::InGame::Things::GameSettings::DamageFactor = 4);
    (::ProjectZ::InGame::Things::GameSettings::DmgCooldown = 16);
    (::ProjectZ::InGame::Things::GameSettings::MoveSpeedAdded = 0.0f);
    (::ProjectZ::InGame::Things::GameSettings::NoHeartDrops = false);
    (::ProjectZ::InGame::Things::GameSettings::NoDamageLaunch = false);
    (::ProjectZ::InGame::Things::GameSettings::MirrorReflects = false);
    (::ProjectZ::InGame::Things::GameSettings::SwGrabNormal = true);
    (::ProjectZ::InGame::Things::GameSettings::SwGrabWorldItem = false);
    (::ProjectZ::InGame::Things::GameSettings::SwGrabFairy = false);
    (::ProjectZ::InGame::Things::GameSettings::SwGrabSmallKey = false);
    (::ProjectZ::InGame::Things::GameSettings::SwBoomerang = false);
    (::ProjectZ::InGame::Things::GameSettings::SwSmackBombs = false);
    (::ProjectZ::InGame::Things::GameSettings::SwMissileBlock = false);
    (::ProjectZ::InGame::Things::GameSettings::SwBreakPots = false);
    (::ProjectZ::InGame::Things::GameSettings::SwBeamShrubs = false);
    this->UpdateSettingsGUI();
}

auto ::ProjectZ::InGame::Pages::PresetOptionsPage::SetHybridValues() -> void {
    (::ProjectZ::InGame::Things::GameSettings::ClassicSword = false);
    (::ProjectZ::InGame::Things::GameSettings::Unmissables = true);
    (::ProjectZ::InGame::Things::GameSettings::PhotosColor = true);
    (::ProjectZ::InGame::Things::GameSettings::MapTeleport = 1);
    (::ProjectZ::InGame::Things::GameSettings::CameraMode = 2);
    (::ProjectZ::InGame::Things::GameSettings::ModernFogEnabled = true);
    (::ProjectZ::InGame::Things::GameSettings::ModernFogDungeon = true);
    (::ProjectZ::InGame::Things::GameSettings::ModernFogSharp = 0.25f);
    (::ProjectZ::InGame::Things::GameSettings::ModernFogOpacity = 0.95f);
    (::ProjectZ::InGame::Things::GameSettings::ModernFogFade = 250);
    (::ProjectZ::InGame::Things::GameSettings::ClassicScrolling = true);
    (::ProjectZ::InGame::Things::GameSettings::ClassicOverworld = false);
    (::ProjectZ::InGame::Things::GameSettings::ClassicHouses = false);
    (::ProjectZ::InGame::Things::GameSettings::ClassicCaves = false);
    (::ProjectZ::InGame::Things::GameSettings::ClassicDungeons = true);
    (::ProjectZ::InGame::Things::GameSettings::ClassicCastle = true);
    (::ProjectZ::InGame::Things::GameSettings::ClassicEgg = true);
    (::ProjectZ::InGame::Things::GameSettings::Classic2DMaps = false);
    (::ProjectZ::InGame::Things::GameSettings::ClassicBosses = false);
    (::ProjectZ::InGame::Things::GameSettings::ClassicBorder = 1);
    (::ProjectZ::InGame::Things::GameSettings::ClassicAlpha = 1.0f);
    (::ProjectZ::InGame::Things::GameSettings::CameraLock = false);
    (::ProjectZ::InGame::Things::GameSettings::GlobalLights = true);
    (::ProjectZ::InGame::Things::GameSettings::ObjectLights = true);
    (::ProjectZ::InGame::Things::GameSettings::ScreenShake = true);
    (::ProjectZ::InGame::Things::GameSettings::ExScreenShake = true);
    (::ProjectZ::InGame::Things::GameSettings::ClassicSprites = false);
    (::ProjectZ::InGame::Things::GameSettings::FogEffects = true);
    (::ProjectZ::InGame::Things::GameSettings::PixelSnapping = false);
    (::ProjectZ::InGame::Things::GameSettings::EnableShadows = true);
    (::ProjectZ::InGame::Things::GameSettings::ClassicMusic = false);
    (::ProjectZ::InGame::Things::GameSettings::HeartBeep = true);
    (::ProjectZ::InGame::Things::GameSettings::OldMovement = false);
    (::ProjectZ::InGame::Things::GameSettings::DigitalAnalog = false);
    (::ProjectZ::InGame::Things::GameSettings::EnemyBonusHP = 0);
    (::ProjectZ::InGame::Things::GameSettings::DamageFactor = 4);
    (::ProjectZ::InGame::Things::GameSettings::DmgCooldown = 16);
    (::ProjectZ::InGame::Things::GameSettings::MoveSpeedAdded = 0.0f);
    (::ProjectZ::InGame::Things::GameSettings::NoHeartDrops = false);
    (::ProjectZ::InGame::Things::GameSettings::NoDamageLaunch = false);
    (::ProjectZ::InGame::Things::GameSettings::MirrorReflects = true);
    (::ProjectZ::InGame::Things::GameSettings::SwGrabNormal = true);
    (::ProjectZ::InGame::Things::GameSettings::SwGrabWorldItem = false);
    (::ProjectZ::InGame::Things::GameSettings::SwGrabFairy = true);
    (::ProjectZ::InGame::Things::GameSettings::SwGrabSmallKey = false);
    (::ProjectZ::InGame::Things::GameSettings::SwBoomerang = false);
    (::ProjectZ::InGame::Things::GameSettings::SwSmackBombs = false);
    (::ProjectZ::InGame::Things::GameSettings::SwMissileBlock = false);
    (::ProjectZ::InGame::Things::GameSettings::SwBreakPots = false);
    (::ProjectZ::InGame::Things::GameSettings::SwBeamShrubs = false);
    this->UpdateSettingsGUI();
}

auto ::ProjectZ::InGame::Pages::PresetOptionsPage::SetPuristValues() -> void {
    (::ProjectZ::InGame::Things::GameSettings::ClassicSword = true);
    (::ProjectZ::InGame::Things::GameSettings::VarWidthFont = false);
    (::ProjectZ::InGame::Things::GameSettings::NoHelperText = false);
    (::ProjectZ::InGame::Things::GameSettings::DialogSkip = false);
    (::ProjectZ::InGame::Things::GameSettings::Unmissables = false);
    (::ProjectZ::InGame::Things::GameSettings::PhotosColor = false);
    (::ProjectZ::InGame::Things::GameSettings::MapTeleport = 0);
    (::ProjectZ::InGame::Things::GameSettings::CameraMode = 1);
    (::ProjectZ::InGame::Things::GameSettings::ClassicScrolling = true);
    (::ProjectZ::InGame::Things::GameSettings::ClassicOverworld = false);
    (::ProjectZ::InGame::Things::GameSettings::ClassicHouses = false);
    (::ProjectZ::InGame::Things::GameSettings::ClassicCaves = false);
    (::ProjectZ::InGame::Things::GameSettings::ClassicDungeons = false);
    (::ProjectZ::InGame::Things::GameSettings::ClassicCastle = false);
    (::ProjectZ::InGame::Things::GameSettings::ClassicEgg = false);
    (::ProjectZ::InGame::Things::GameSettings::Classic2DMaps = false);
    (::ProjectZ::InGame::Things::GameSettings::ClassicBosses = false);
    (::ProjectZ::InGame::Things::GameSettings::ClassicBorder = 1);
    (::ProjectZ::InGame::Things::GameSettings::ClassicAlpha = 1.0f);
    (::ProjectZ::InGame::Things::GameSettings::CameraLock = true);
    (::ProjectZ::InGame::Things::GameSettings::GlobalLights = false);
    (::ProjectZ::InGame::Things::GameSettings::ObjectLights = false);
    (::ProjectZ::InGame::Things::GameSettings::ScreenShake = true);
    (::ProjectZ::InGame::Things::GameSettings::ExScreenShake = false);
    (::ProjectZ::InGame::Things::GameSettings::ClassicSprites = true);
    (::ProjectZ::InGame::Things::GameSettings::FogEffects = false);
    (::ProjectZ::InGame::Things::GameSettings::PixelSnapping = true);
    (::ProjectZ::InGame::Things::GameSettings::EnableShadows = false);
    (::ProjectZ::InGame::Things::GameSettings::ClassicMusic = true);
    (::ProjectZ::InGame::Things::GameSettings::HeartBeep = true);
    (::ProjectZ::InGame::Things::GameSettings::OldMovement = true);
    (::ProjectZ::InGame::Things::GameSettings::DigitalAnalog = true);
    (::ProjectZ::InGame::Things::GameSettings::EnemyBonusHP = 0);
    (::ProjectZ::InGame::Things::GameSettings::DamageFactor = 4);
    (::ProjectZ::InGame::Things::GameSettings::DmgCooldown = 16);
    (::ProjectZ::InGame::Things::GameSettings::MoveSpeedAdded = 0.0f);
    (::ProjectZ::InGame::Things::GameSettings::NoHeartDrops = false);
    (::ProjectZ::InGame::Things::GameSettings::NoDamageLaunch = false);
    (::ProjectZ::InGame::Things::GameSettings::MirrorReflects = false);
    (::ProjectZ::InGame::Things::GameSettings::SwGrabNormal = true);
    (::ProjectZ::InGame::Things::GameSettings::SwGrabWorldItem = false);
    (::ProjectZ::InGame::Things::GameSettings::SwGrabFairy = false);
    (::ProjectZ::InGame::Things::GameSettings::SwGrabSmallKey = false);
    (::ProjectZ::InGame::Things::GameSettings::SwBoomerang = false);
    (::ProjectZ::InGame::Things::GameSettings::SwSmackBombs = false);
    (::ProjectZ::InGame::Things::GameSettings::SwMissileBlock = false);
    (::ProjectZ::InGame::Things::GameSettings::SwBreakPots = false);
    (::ProjectZ::InGame::Things::GameSettings::SwBeamShrubs = false);
    this->UpdateSettingsGUI();
}

auto ::ProjectZ::InGame::Pages::PresetOptionsPage::UpdateSettingsGUI() -> void {
    ::ProjectZ::InGame::Interface::InterfacePage* gamePage{};
    if (::ProjectZ::Game1::UiPageManager->InsideElement->TryGetValue(::System::TypeOf<::ProjectZ::InGame::Pages::GameSettingsPage>(), gamePage))
    {
        ::ProjectZ::InGame::Pages::GameSettingsPage* GameSettingsPage = ::System::cast<::ProjectZ::InGame::Pages::GameSettingsPage>(gamePage);
        GameSettingsPage->SetClassicSword(::ProjectZ::InGame::Things::GameSettings::ClassicSword);
        GameSettingsPage->SetItemSlotsRight(::ProjectZ::InGame::Things::GameSettings::ItemsOnRight);
        GameSettingsPage->SetMenuBrickTex(::ProjectZ::InGame::Things::GameSettings::MenuBorder);
        GameSettingsPage->SetSavePosition(::ProjectZ::InGame::Things::GameSettings::StoreSavePos);
        GameSettingsPage->SetAutomaticSave(::ProjectZ::InGame::Things::GameSettings::Autosave);
        GameSettingsPage->SetAchieveNotify(::ProjectZ::InGame::Things::GameSettings::HideAchievement);
        GameSettingsPage->SetIntroThreading(::ProjectZ::InGame::Things::GameSettings::StreamAssets);
        GameSettingsPage->SetLoadMapThread(::ProjectZ::InGame::Things::GameSettings::ThreadMapLoad);
    }
    ::ProjectZ::InGame::Interface::InterfacePage* reduxPage{};
    if (::ProjectZ::Game1::UiPageManager->InsideElement->TryGetValue(::System::TypeOf<::ProjectZ::InGame::Pages::ReduxSettingsPage>(), reduxPage))
    {
        ::ProjectZ::InGame::Pages::ReduxSettingsPage* ReduxSettingsPage = ::System::cast<::ProjectZ::InGame::Pages::ReduxSettingsPage>(reduxPage);
        ReduxSettingsPage->SetMapTeleportValue(::ProjectZ::InGame::Things::GameSettings::MapTeleport);
        ReduxSettingsPage->SetVariableWidthFont(::ProjectZ::InGame::Things::GameSettings::VarWidthFont);
        ReduxSettingsPage->SetDisableHelperText(::ProjectZ::InGame::Things::GameSettings::NoHelperText);
        ReduxSettingsPage->SetEnableDialogSkip(::ProjectZ::InGame::Things::GameSettings::DialogSkip);
        ReduxSettingsPage->SetDisableCensorship(::ProjectZ::InGame::Things::GameSettings::Uncensored);
        ReduxSettingsPage->SetEnableUnmissables(::ProjectZ::InGame::Things::GameSettings::Unmissables);
        ReduxSettingsPage->SetColoredPhotographs(::ProjectZ::InGame::Things::GameSettings::PhotosColor);
        ReduxSettingsPage->SetNoAnimalDamage(::ProjectZ::InGame::Things::GameSettings::NoAnimalDamage);
    }
    ::ProjectZ::InGame::Interface::InterfacePage* camPage{};
    if (::ProjectZ::Game1::UiPageManager->InsideElement->TryGetValue(::System::TypeOf<::ProjectZ::InGame::Pages::CameraSettingsPage>(), camPage))
    {
        ::ProjectZ::InGame::Pages::CameraSettingsPage* CameraSettingsPage = ::System::cast<::ProjectZ::InGame::Pages::CameraSettingsPage>(camPage);
        CameraSettingsPage->SetCameraActiveType(::ProjectZ::InGame::Things::GameSettings::CameraMode);
        CameraSettingsPage->SetModernFogEnabled(::ProjectZ::InGame::Things::GameSettings::ModernFogEnabled);
        CameraSettingsPage->SetModernFogDungeons(::ProjectZ::InGame::Things::GameSettings::ModernFogDungeon);
        CameraSettingsPage->SetModernFogSharpness(static_cast<int32_t>(::System::MathF::Round((::ProjectZ::InGame::Things::GameSettings::ModernFogSharp * 100.0f))));
        CameraSettingsPage->SetModernFogOpacity(static_cast<int32_t>(::System::MathF::Round((::ProjectZ::InGame::Things::GameSettings::ModernFogOpacity * 100.0f))));
        CameraSettingsPage->SetModernFogFadeTime(::ProjectZ::InGame::Things::GameSettings::ModernFogFade);
        CameraSettingsPage->SetClassicCamBorder(::ProjectZ::InGame::Things::GameSettings::ClassicBorder);
        CameraSettingsPage->SetClassicBorderAlpha(static_cast<int32_t>(::System::MathF::Round((::ProjectZ::InGame::Things::GameSettings::ClassicAlpha * 100.0f))));
        CameraSettingsPage->SetClassicBorderBias(::ProjectZ::InGame::Things::GameSettings::ClassicBias);
        CameraSettingsPage->SetClassicScrolling(::ProjectZ::InGame::Things::GameSettings::ClassicScrolling);
        CameraSettingsPage->SetClassicScaleLock(::ProjectZ::InGame::Things::GameSettings::ClassicScaling);
        CameraSettingsPage->SetClassicItemDrops(::ProjectZ::InGame::Things::GameSettings::ClassicItemDrop);
        CameraSettingsPage->SetCameraLock(::ProjectZ::InGame::Things::GameSettings::CameraLock);
        CameraSettingsPage->SetCameraSmoothCam(::ProjectZ::InGame::Things::GameSettings::SmoothCamera);
    }
    ::ProjectZ::InGame::Interface::InterfacePage* customCamPage{};
    if (::ProjectZ::Game1::UiPageManager->InsideElement->TryGetValue(::System::TypeOf<::ProjectZ::InGame::Pages::CameraCustomPage>(), customCamPage))
    {
        ::ProjectZ::InGame::Pages::CameraCustomPage* CameraCustomPage = ::System::cast<::ProjectZ::InGame::Pages::CameraCustomPage>(customCamPage);
        CameraCustomPage->UpdateAllButtons();
    }
    ::ProjectZ::InGame::Interface::InterfacePage* videoPage{};
    if (::ProjectZ::Game1::UiPageManager->InsideElement->TryGetValue(::System::TypeOf<::ProjectZ::InGame::Pages::VideoSettingsPage>(), videoPage))
    {
        ::ProjectZ::InGame::Pages::VideoSettingsPage* VideoSettingsPage = ::System::cast<::ProjectZ::InGame::Pages::VideoSettingsPage>(videoPage);
        VideoSettingsPage->SetGameScaleValue(::ProjectZ::InGame::Things::GameSettings::GameScale);
        VideoSettingsPage->SetInterfaceScale(::ProjectZ::InGame::Things::GameSettings::UiScale);
        VideoSettingsPage->SetVerticalSync(::ProjectZ::InGame::Things::GameSettings::VerticalSync);
        VideoSettingsPage->SetNoBlurEffects(::ProjectZ::InGame::Things::GameSettings::DisableUiBlur);
        VideoSettingsPage->SetPixelSnapping(::ProjectZ::InGame::Things::GameSettings::PixelSnapping);
        VideoSettingsPage->SetShowPixelGrid(::ProjectZ::InGame::Things::GameSettings::PixelGrid);
        VideoSettingsPage->SetEpilepsySafe(::ProjectZ::InGame::Things::GameSettings::EpilepsySafe);
    }
    ::ProjectZ::InGame::Interface::InterfacePage* graphicsPage{};
    if (::ProjectZ::Game1::UiPageManager->InsideElement->TryGetValue(::System::TypeOf<::ProjectZ::InGame::Pages::GraphicsSettingsPage>(), graphicsPage))
    {
        ::ProjectZ::InGame::Pages::GraphicsSettingsPage* GraphicsSettingsPage = ::System::cast<::ProjectZ::InGame::Pages::GraphicsSettingsPage>(graphicsPage);
        GraphicsSettingsPage->SetSeqScaleAmplifier(::ProjectZ::InGame::Things::GameSettings::SeqScaleAmplify);
        GraphicsSettingsPage->SetColorCorrection(::ProjectZ::InGame::Things::GameSettings::ColorCorrection);
        GraphicsSettingsPage->SetDynamicShadows(::ProjectZ::InGame::Things::GameSettings::EnableShadows);
        GraphicsSettingsPage->SetForestFogEffects(::ProjectZ::InGame::Things::GameSettings::FogEffects);
        GraphicsSettingsPage->SetGlobalLighting(::ProjectZ::InGame::Things::GameSettings::GlobalLights);
        GraphicsSettingsPage->SetObjectLighting(::ProjectZ::InGame::Things::GameSettings::ObjectLights);
        GraphicsSettingsPage->SetCamScreenShake(::ProjectZ::InGame::Things::GameSettings::ScreenShake);
        GraphicsSettingsPage->SetCamExScreenShake(::ProjectZ::InGame::Things::GameSettings::ExScreenShake);
        GraphicsSettingsPage->SetClassicSprites(::ProjectZ::InGame::Things::GameSettings::ClassicSprites);
    }
    ::ProjectZ::InGame::Interface::InterfacePage* audioPage{};
    if (::ProjectZ::Game1::UiPageManager->InsideElement->TryGetValue(::System::TypeOf<::ProjectZ::InGame::Pages::AudioSettingsPage>(), audioPage))
    {
        ::ProjectZ::InGame::Pages::AudioSettingsPage* AudioSettingsPage = ::System::cast<::ProjectZ::InGame::Pages::AudioSettingsPage>(audioPage);
        AudioSettingsPage->SetMusicVolume(::ProjectZ::InGame::Things::GameSettings::get_MusicVolume());
        AudioSettingsPage->SetSoundVolume(::ProjectZ::InGame::Things::GameSettings::get_EffectVolume());
        AudioSettingsPage->SetClassicAudio(::ProjectZ::InGame::Things::GameSettings::ClassicMusic);
        if (::ProjectZ::Game1::get_PlatformWindow()->get_SupportsInactiveWindowInput())
        {
            AudioSettingsPage->SetMuteInactive(::ProjectZ::InGame::Things::GameSettings::MuteInactive);
        }
        AudioSettingsPage->SetHealthAlarm(::ProjectZ::InGame::Things::GameSettings::HeartBeep);
        AudioSettingsPage->SetPowerupMusic(::ProjectZ::InGame::Things::GameSettings::MutePowerups);
        AudioSettingsPage->SetMuteAchieves(::ProjectZ::InGame::Things::GameSettings::MuteAchievement);
    }
    ::ProjectZ::InGame::Interface::InterfacePage* controlPage{};
    if (::ProjectZ::Game1::UiPageManager->InsideElement->TryGetValue(::System::TypeOf<::ProjectZ::InGame::Pages::ControlSettingsPage>(), controlPage))
    {
        ::ProjectZ::InGame::Pages::ControlSettingsPage* ControlSettingsPage = ::System::cast<::ProjectZ::InGame::Pages::ControlSettingsPage>(controlPage);
        ControlSettingsPage->SetDeadZoneValue(static_cast<int32_t>(::System::MathF::Round((::ProjectZ::InGame::Things::GameSettings::DeadZone * 100.0f))));
        ControlSettingsPage->SetTriggerScale(::ProjectZ::InGame::Things::GameSettings::TriggersScale);
        ControlSettingsPage->SetSixButtons(::ProjectZ::InGame::Things::GameSettings::SixButtons);
        ControlSettingsPage->SetSwapButtons(::ProjectZ::InGame::Things::GameSettings::SwapButtons);
        ControlSettingsPage->SetClassicMove(::ProjectZ::InGame::Things::GameSettings::OldMovement);
        ControlSettingsPage->SetDigitalAnalog(::ProjectZ::InGame::Things::GameSettings::DigitalAnalog);
    }
    ::ProjectZ::InGame::Interface::InterfacePage* modPage{};
    if (::ProjectZ::Game1::UiPageManager->InsideElement->TryGetValue(::System::TypeOf<::ProjectZ::InGame::Pages::ModifierSettingsPage>(), modPage))
    {
        ::ProjectZ::InGame::Pages::ModifierSettingsPage* ModifiersPage = ::System::cast<::ProjectZ::InGame::Pages::ModifierSettingsPage>(modPage);
        ModifiersPage->SetEnemyHitPoints(::ProjectZ::InGame::Things::GameSettings::EnemyBonusHP);
        ModifiersPage->SetDamageTaken(::ProjectZ::InGame::Things::GameSettings::DamageFactor);
        ModifiersPage->SetDamageCooldown(::ProjectZ::InGame::Things::GameSettings::DmgCooldown);
        ModifiersPage->SetMovementSpeed(static_cast<int32_t>(::System::MathF::Round((::ProjectZ::InGame::Things::GameSettings::MoveSpeedAdded * 10.0f))));
        ModifiersPage->SetNoHeartDrops(::ProjectZ::InGame::Things::GameSettings::NoHeartDrops);
        ModifiersPage->SetNoDamageLaunch(::ProjectZ::InGame::Things::GameSettings::NoDamageLaunch);
        ModifiersPage->SetMirrorReflects(::ProjectZ::InGame::Things::GameSettings::MirrorReflects);
    }
    ::ProjectZ::InGame::Interface::InterfacePage* swordPage{};
    if (::ProjectZ::Game1::UiPageManager->InsideElement->TryGetValue(::System::TypeOf<::ProjectZ::InGame::Pages::SwordInteractPage>(), swordPage))
    {
        ::ProjectZ::InGame::Pages::SwordInteractPage* SwordInteractPage = ::System::cast<::ProjectZ::InGame::Pages::SwordInteractPage>(swordPage);
        SwordInteractPage->SetSwordCollectNormal(::ProjectZ::InGame::Things::GameSettings::SwGrabNormal);
        SwordInteractPage->SetSwordCollectStatic(::ProjectZ::InGame::Things::GameSettings::SwGrabWorldItem);
        SwordInteractPage->SetSwordCollectFairy(::ProjectZ::InGame::Things::GameSettings::SwGrabFairy);
        SwordInteractPage->SetSwordCollectKeys(::ProjectZ::InGame::Things::GameSettings::SwGrabSmallKey);
        SwordInteractPage->SetSwordBounceBoomerang(::ProjectZ::InGame::Things::GameSettings::SwBoomerang);
        SwordInteractPage->SetSwordBounceBombs(::ProjectZ::InGame::Things::GameSettings::SwSmackBombs);
        SwordInteractPage->SetSwordBlockProjectile(::ProjectZ::InGame::Things::GameSettings::SwMissileBlock);
        SwordInteractPage->SetSwordSmashesPots(::ProjectZ::InGame::Things::GameSettings::SwBreakPots);
        SwordInteractPage->SetSwordBeamCutsShrubs(::ProjectZ::InGame::Things::GameSettings::SwBeamShrubs);
    }
    ::ProjectZ::InGame::Interface::InterfacePage* cheatPage{};
    if (::ProjectZ::Game1::UiPageManager->InsideElement->TryGetValue(::System::TypeOf<::ProjectZ::InGame::Pages::CheatsSettingsPage>(), cheatPage))
    {
        ::ProjectZ::InGame::Pages::CheatsSettingsPage* CheatSettingsPage = ::System::cast<::ProjectZ::InGame::Pages::CheatsSettingsPage>(cheatPage);
        CheatSettingsPage->SetCheatInvincibility(::ProjectZ::InGame::Things::GameSettings::ChInvincibility);
        CheatSettingsPage->SetCheatInfiniteRupees(::ProjectZ::InGame::Things::GameSettings::ChInfinRupees);
        CheatSettingsPage->SetCheatInfinitePowder(::ProjectZ::InGame::Things::GameSettings::ChInfinPowder);
        CheatSettingsPage->SetCheatInfiniteBombs(::ProjectZ::InGame::Things::GameSettings::ChInfinBombs);
        CheatSettingsPage->SetCheatInfiniteArrows(::ProjectZ::InGame::Things::GameSettings::ChInfinArrows);
        CheatSettingsPage->SetCheatDisableClipping(::ProjectZ::InGame::Things::GameSettings::ChNoClipping);
        CheatSettingsPage->SetCheatOneHitKills(::ProjectZ::InGame::Things::GameSettings::ChOneHitKills);
        CheatSettingsPage->SetCheatGiveAllItems(::ProjectZ::InGame::Things::GameSettings::ChGiveAllItems);
    }
    (::ProjectZ::Game1::ScaleChanged = true);
}

auto ::ProjectZ::InGame::Pages::PresetOptionsPage::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch, ::Microsoft::Xna::Framework::Vector2 position, float height, float alpha) -> void {
    this->::ProjectZ::InGame::Interface::InterfacePage::Draw(spriteBatch, position, height, alpha);
    if (this->_showTooltip)
    {
        ::System::String* tooltipText = ::ProjectZ::InGame::Interface::PageTooltip::GetTooltipIndex(this->_presetSettingsLayout, this->_contentLayout, this->_tooltips);
        ::ProjectZ::InGame::Interface::PageTooltip::Draw(spriteBatch, tooltipText);
    }
}


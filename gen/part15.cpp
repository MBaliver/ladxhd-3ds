// Generated. Do not edit.
#include "types_impl.h"
// ---- UiNumberInput.cs
auto ::ProjectZ::Base::UI::UiNumberInput::__ctor(::Microsoft::Xna::Framework::Rectangle rectangle, ::Microsoft::Xna::Framework::Graphics::SpriteFont* font, float value, float minValue, float maxValue, float stepSize, ::System::String* elementId, ::System::String* screen, ::System::Delegate<void(::ProjectZ::Base::UI::UiElement*)>* update, ::System::Delegate<void(::ProjectZ::Base::UI::UiElement*)>* onNumberUpdate) -> ::ProjectZ::Base::UI::UiNumberInput* {
    this->::ProjectZ::Base::UI::UiElement::__ctor(elementId, screen);
    (this->Rectangle = rectangle);
    (this->UpdateFunction = update);
    (this->_onNumberUpdate = onNumberUpdate);
    (this->Value = value);
    (this->_strValue = ::System::Prim<float>::ToString(value, static_cast<::System::IFormatProvider*>(::System::Globalization::CultureInfo::get_InvariantCulture())));
    (this->MinValue = minValue);
    (this->MaxValue = maxValue);
    (this->_stepSize = stepSize);
    (this->Font = font);
    return this;
}

auto ::ProjectZ::Base::UI::UiNumberInput::Update() -> void {
    this->::ProjectZ::Base::UI::UiElement::Update();
    (this->OldValue = this->Value);
    (this->_strValue = ::System::Prim<float>::ToString(this->Value, static_cast<::System::IFormatProvider*>(::System::Globalization::CultureInfo::get_InvariantCulture())));
    if (this->Selected)
    {
        (this->_strNewValue = (::System::String::op_Equality(this->_strValue, __S(7)) ? __S(0) : this->_strValue));
        int32_t returnNumber = ::ProjectZ::Base::InputHandler::ReturnNumber();
        if ((returnNumber >= 0))
        {
            (this->_strNewValue = ::System::String::Concat(this->_strNewValue, ::System::Prim<int32_t>::ToString(returnNumber)));
        }
        if ((::ProjectZ::Base::InputHandler::KeyPressed(static_cast<::Microsoft::Xna::Framework::Input::Keys>(8)) || ::ProjectZ::Base::InputHandler::MouseRightPressed_Rectangle(this->Rectangle)))
        {
            (this->_strNewValue = this->_strValue->Substring(0, (this->_strValue->get_Length() - 1)));
        }
        if (::System::String::op_Equality(this->_strNewValue, __S(0)))
        {
            (this->_strNewValue = __S(7));
        }
        if ((((::System::fmod_(this->_stepSize, 1.0f) > 0.0f) && (::ProjectZ::Base::InputHandler::KeyPressed(static_cast<::Microsoft::Xna::Framework::Input::Keys>(190)) || ::ProjectZ::Base::InputHandler::KeyPressed(static_cast<::Microsoft::Xna::Framework::Input::Keys>(188)))) && (!this->_strValue->Contains(__S(8)))))
        {
            (this->_strNewValue = ::System::String::Concat(this->_strNewValue, __S(8)));
        }
        if ((((::ProjectZ::Base::InputHandler::get_MouseState()).get_ScrollWheelValue() > this->_mouseWheel) && ((::System::Prim<float>::Parse(this->_strNewValue, static_cast<::System::IFormatProvider*>(::System::Globalization::CultureInfo::get_InvariantCulture())) + this->_stepSize) <= this->MaxValue)))
        {
            (this->_strNewValue = ::System::Prim<float>::ToString((::System::Prim<float>::Parse(this->_strNewValue, static_cast<::System::IFormatProvider*>(::System::Globalization::CultureInfo::get_InvariantCulture())) + this->_stepSize), static_cast<::System::IFormatProvider*>(::System::Globalization::CultureInfo::get_InvariantCulture())));
        }
        if ((((::ProjectZ::Base::InputHandler::get_MouseState()).get_ScrollWheelValue() < this->_mouseWheel) && ((::System::Prim<float>::Parse(this->_strNewValue, static_cast<::System::IFormatProvider*>(::System::Globalization::CultureInfo::get_InvariantCulture())) - this->_stepSize) >= this->MinValue)))
        {
            (this->_strNewValue = ::System::Prim<float>::ToString((::System::Prim<float>::Parse(this->_strNewValue, static_cast<::System::IFormatProvider*>(::System::Globalization::CultureInfo::get_InvariantCulture())) - this->_stepSize), static_cast<::System::IFormatProvider*>(::System::Globalization::CultureInfo::get_InvariantCulture())));
        }
        ::ProjectZ::Base::InputHandler::ResetInputState();
        float newValue{};
        ::System::Prim<float>::TryParse(this->_strNewValue, static_cast<::System::Globalization::NumberStyles>(167), static_cast<::System::IFormatProvider*>(::System::Globalization::CultureInfo::get_InvariantCulture()), newValue);
        if (((newValue <= this->MaxValue) && ((!this->_strNewValue->Contains(__S(8))) || (this->_strNewValue->Split((char16_t)46, static_cast<::System::StringSplitOptions>(0))->at(1)->get_Length() <= (::System::Prim<float>::ToString(::System::fmod_(this->_stepSize, 1.0f), static_cast<::System::IFormatProvider*>(::System::Globalization::CultureInfo::get_InvariantCulture()))->get_Length() - 2)))))
        {
            (this->_strValue = this->_strNewValue);
        }
        ::System::Prim<float>::TryParse(this->_strValue, static_cast<::System::Globalization::NumberStyles>(167), static_cast<::System::IFormatProvider*>(::System::Globalization::CultureInfo::get_InvariantCulture()), this->Value);
        if (((this->OldValue != this->Value) && (this->Value >= this->MinValue)))
        {
            { auto __t1 = this->_onNumberUpdate; if (__t1 != nullptr) { __t1->Invoke(static_cast<::ProjectZ::Base::UI::UiElement*>(this)); } };
        }
    }
    else
    {
        if ((this->Value != (static_cast<float>(static_cast<int32_t>((this->Value / this->_stepSize))) * this->_stepSize)))
        {
            (this->Value = (static_cast<float>(static_cast<int32_t>((this->Value / this->_stepSize))) * this->_stepSize));
            (this->_strValue = ::System::Prim<float>::ToString(this->Value, static_cast<::System::IFormatProvider*>(::System::Globalization::CultureInfo::get_InvariantCulture())));
            this->_onNumberUpdate->Invoke(static_cast<::ProjectZ::Base::UI::UiElement*>(this));
        }
    }
    (this->_mouseWheel = (::ProjectZ::Base::InputHandler::get_MouseState()).get_ScrollWheelValue());
}

auto ::ProjectZ::Base::UI::UiNumberInput::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprWhite, this->Rectangle, this->BackgroundColor);
    this->set_Label(::System::String::Concat(this->_strValue, (this->Selected ? __S(9) : __S(0))));
    ::Microsoft::Xna::Framework::Vector2 textPosition = ::Microsoft::Xna::Framework::Vector2(static_cast<float>(((this->Rectangle).X + 5)), static_cast<float>(static_cast<int32_t>((static_cast<float>(((this->Rectangle).Y + ((this->Rectangle).Height / 2))) - ((this->Font->MeasureString(this->get_Label())).Y / 2.0f)))));
    spriteBatch->DrawString(this->Font, this->get_Label(), textPosition, this->FontColor);
}

// ---- AiState.cs
auto ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* {
    this->Trigger = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>>();
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState::__ctor_UpdateFunction(::System::Delegate<void()>* update) -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* {
    this->Trigger = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>>();
    (this->Update = update);
    return this;
}

// ---- AiTrigger.cs
auto ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger::OnInit() -> void {
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger::Update() -> void {
}

// ---- AiTriggerCountdown.cs
auto ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown::__ctor(int32_t startTime, ::System::Delegate<void(double)>* tickFunction, ::System::Delegate<void()>* countdownEnd, bool initRunningState) -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown* {
    this->::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger::__ctor();
    (this->StartTime = startTime);
    (this->TickFunction = tickFunction);
    (this->CountdownEnd = countdownEnd);
    (this->_initRunningState = initRunningState);
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown::OnInit() -> void {
    (this->CurrentTime = static_cast<double>(this->StartTime));
    (this->_isRunning = this->_initRunningState);
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown::Update() -> void {
    if ((!this->_isRunning))
    {
        return;
    }
    (this->CurrentTime -= static_cast<double>(::ProjectZ::Game1::DeltaTime));
    if ((this->CurrentTime <= 0.0))
    {
        (this->_isRunning = false);
        { auto __t1 = this->CountdownEnd; if (__t1 != nullptr) { __t1->Invoke(); } };
        if (this->ResetAfterEnd)
        {
            this->OnInit();
        }
    }
    else
    {
        { auto __t2 = this->TickFunction; if (__t2 != nullptr) { __t2->Invoke(this->CurrentTime); } };
    }
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown::IsRunning() -> bool {
    return this->_isRunning;
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown::Restart() -> void {
    (this->CurrentTime = static_cast<double>(this->StartTime));
    (this->_isRunning = true);
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown::Start() -> void {
    (this->_isRunning = true);
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown::Stop() -> void {
    (this->_isRunning = false);
}

// ---- CarriableComponent.cs
auto ::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent::__ctor(::ProjectZ::InGame::GameObjects::Base::CObjects::CRectangle* rectangle, ::System::Delegate<::Microsoft::Xna::Framework::Vector3()>* init, ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector3)>* updatePosition, ::System::Delegate<void(::Microsoft::Xna::Framework::Vector2)>* throw_) -> ::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent* {
    this->CarryHeight = 13;
    this->IsActive = true;
    this->Thrown = false;
    this->::ProjectZ::InGame::GameObjects::Base::Components::Component::__ctor();
    (this->Rectangle = rectangle);
    (this->Init = init);
    (this->UpdatePosition = updatePosition);
    (this->Throw = throw_);
    return this;
}

// ---- DrawComponent.cs
auto ::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent* {
    this->IsActive = true;
    this->::ProjectZ::InGame::GameObjects::Base::Components::Component::__ctor();
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::__ctor_i_CPosition(int32_t layer, ::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition* position) -> ::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent* {
    this->IsActive = true;
    this->::ProjectZ::InGame::GameObjects::Base::Components::Component::__ctor();
    (this->Layer = layer);
    (this->Position = position);
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::__ctor_DrawTemplate_i_CPosition(::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>* draw, int32_t layer, ::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition* position) -> ::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent* {
    this->IsActive = true;
    this->::ProjectZ::InGame::GameObjects::Base::Components::Component::__ctor();
    (this->Draw = draw);
    (this->Layer = layer);
    (this->Position = position);
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::CompareTo(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent* other) -> int32_t {
    int32_t compare = ::System::Prim<int32_t>::CompareTo(this->Layer, other->Layer);
    if ((compare != 0))
    {
        return compare;
    }
    return ::System::Prim<float>::CompareTo(this->Position->get_Y(), other->Position->get_Y());
}

// ---- LightDrawComponent.cs
auto ::ProjectZ::InGame::GameObjects::Base::Components::LightDrawComponent::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Base::Components::LightDrawComponent* {
    this->Layer = ::ProjectZ::InGame::Things::Values::LightLayer0;
    this->::ProjectZ::InGame::GameObjects::Base::Components::Component::__ctor();
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::LightDrawComponent::__ctor_DrawTemplate(::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>* draw) -> ::ProjectZ::InGame::GameObjects::Base::Components::LightDrawComponent* {
    this->Layer = ::ProjectZ::InGame::Things::Values::LightLayer0;
    this->::ProjectZ::InGame::GameObjects::Base::Components::Component::__ctor();
    (this->Draw = draw);
    return this;
}

// ---- GameObject.cs
auto ::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Base::GameObject* {
    this->EditorColor = (::Microsoft::Xna::Framework::Color(255, 255, 255) * 0.65f);
    this->EditorIconScale = 1.0f;
    this->Components = ::System::Array<::ProjectZ::InGame::GameObjects::Base::Components::Component*>::New(32);
    this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-16, -16, 48, 48);
    this->__p_IsActive = true;
    this->HomeFogNode = ::Microsoft::Xna::Framework::Point((-2147483647-1), (-2147483647-1));
    this->CanReset = false;
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(::System::String* spriteId) -> ::ProjectZ::InGame::GameObjects::Base::GameObject* {
    this->EditorColor = (::Microsoft::Xna::Framework::Color(255, 255, 255) * 0.65f);
    this->EditorIconScale = 1.0f;
    this->Components = ::System::Array<::ProjectZ::InGame::GameObjects::Base::Components::Component*>::New(32);
    this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-16, -16, 48, 48);
    this->__p_IsActive = true;
    this->HomeFogNode = ::Microsoft::Xna::Framework::Point((-2147483647-1), (-2147483647-1));
    this->CanReset = false;
    ::ProjectZ::InGame::Graphics::DictAtlasEntry* sprite = ::ProjectZ::InGame::Graphics::Resources::GetSprite(spriteId);
    (this->SprEditorImage = sprite->Texture);
    (this->EditorIconSource = sprite->ScaledRectangle);
    (this->EditorIconScale = sprite->Scale);
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map_s(::ProjectZ::InGame::Map::Map* map, ::System::String* spriteId) -> ::ProjectZ::InGame::GameObjects::Base::GameObject* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(spriteId);
    (this->Map = map);
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(::ProjectZ::InGame::Map::Map* map) -> ::ProjectZ::InGame::GameObjects::Base::GameObject* {
    this->EditorColor = (::Microsoft::Xna::Framework::Color(255, 255, 255) * 0.65f);
    this->EditorIconScale = 1.0f;
    this->Components = ::System::Array<::ProjectZ::InGame::GameObjects::Base::Components::Component*>::New(32);
    this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-16, -16, 48, 48);
    this->__p_IsActive = true;
    this->HomeFogNode = ::Microsoft::Xna::Framework::Point((-2147483647-1), (-2147483647-1));
    this->CanReset = false;
    (this->Map = map);
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Base::GameObject::Init() -> void {
}

auto ::ProjectZ::InGame::GameObjects::Base::GameObject::DrawEditor(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch, ::Microsoft::Xna::Framework::Vector2 position) -> void {
    if ((static_cast<::System::Object*>(this->SprEditorImage) != static_cast<::System::Object*>(nullptr)))
    {
        spriteBatch->Draw(this->SprEditorImage, position, ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(this->EditorIconSource)), this->EditorColor, 0.0f, ::Microsoft::Xna::Framework::Vector2::get_Zero(), ::Microsoft::Xna::Framework::Vector2(this->EditorIconScale), static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0), 0.0f);
    }
}

auto ::ProjectZ::InGame::GameObjects::Base::GameObject::Reset() -> void {
    if (this->CanReset)
    {
        { auto __t1 = this->OnReset; if (__t1 != nullptr) { __t1->Invoke(); } };
    }
}

auto ::ProjectZ::InGame::GameObjects::Base::GameObject::ResetToSpawn() -> void {
    if (((static_cast<::System::Object*>(this->ResetPosition) == static_cast<::System::Object*>(nullptr)) || (static_cast<::System::Object*>(this->EntityPosition) == static_cast<::System::Object*>(nullptr))))
    {
        return;
    }
    this->EntityPosition->Set_CPosition(this->ResetPosition);
}

auto ::ProjectZ::InGame::GameObjects::Base::GameObject::AddComponent(int32_t index_, ::ProjectZ::InGame::GameObjects::Base::Components::Component* newComponent) -> void {
    (this->ComponentsMask |= (1 << index_));
    (this->Components->at(index_) = newComponent);
    (newComponent->Owner = this);
}

auto ::ProjectZ::InGame::GameObjects::Base::GameObject::RemoveComponent(int32_t index_) -> void {
    (this->ComponentsMask &= (this->ComponentsMask ^ (1 << index_)));
    (this->Components->at(index_)->Owner = static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(nullptr));
    (this->Components->at(index_) = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(nullptr));
}

// ---- BossFacadeHole.cs
auto ::ProjectZ::InGame::GameObjects::Bosses::BossFacadeHole::__ctor(::ProjectZ::InGame::Map::Map* map, ::Microsoft::Xna::Framework::Vector2 position) -> ::ProjectZ::InGame::GameObjects::Bosses::BossFacadeHole* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Hole);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f((position).X, ((position).Y - 8.0f), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, 0, 16, 16));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition);
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(776), false));
    this->_animator->Play_s(__S(96));
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, sprite, ::Microsoft::Xna::Framework::Vector2(0.0f, 8.0f));
    (this->_collisionComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BoxCollisionComponent>())->__ctor((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -7.0f, 1.0f, 0.0f, 14.0f, 14.0f, 16.0f, false), ::ProjectZ::InGame::Things::Values_CollisionTypes::Hole));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_collisionComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)112, __t1, [__t1]() -> void { __t1->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent>())->__ctor(sprite, ::ProjectZ::InGame::Things::Values::LayerBottom)));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFacadeHole::Update() -> void {
    if (((!this->_playedSoundEffect) && (this->_animator->get_CurrentFrameIndex() == 1)))
    {
        (this->_playedSoundEffect = true);
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(777), true, 1.0f, 0.0f, false, 0.0f);
    }
    if (((this->_animator->get_CurrentFrameIndex() == 2) || (this->_animator->get_CurrentFrameIndex() == 3)))
    {
        (this->_collisionComponent->IsActive = true);
    }
    else
    {
        (this->_collisionComponent->IsActive = false);
    }
    if ((!this->_animator->IsPlaying))
    {
        this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    }
}

// ---- BossFinalBossMoldormTail.cs
auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBossMoldormTail::__ctor(::ProjectZ::InGame::Map::Map* map, ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss* nightmare, ::System::String* animationId, bool hittable) -> ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBossMoldormTail* {
    this->light_source = true;
    this->light_red = 255;
    this->light_grn = 255;
    this->light_blu = 150;
    this->light_bright = 0.85f;
    this->light_size = 35;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    ::System::String* modFile = ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::get_PathLAHDMods(), __S(898));
    ::ProjectZ::InGame::Things::ModFile::Parse(modFile, static_cast<::System::Object*>(this));
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(nightmare->EntityPosition->get_X(), nightmare->EntityPosition->get_Y(), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -8, 16, 16));
    (this->_animationId = animationId);
    ::ProjectZ::InGame::GameObjects::Base::Animator* animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(783), false);
    animator->Play_s(animationId);
    (this->Sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    if (hittable)
    {
        ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, -6.0f, -6.0f, 12.0f, 12.0f, 8.0f);
        this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableBox, ([&]() { auto __t1 = nightmare; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)230, __t1, [__t1](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t1->HitTail(__a0, __a1, __a2, __a3, __a4); }); }()))));
    }
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(animator, this->Sprite, ::Microsoft::Xna::Framework::Vector2::get_Zero())));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::LightDrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::LightDrawComponent>())->__ctor_DrawTemplate(([&]() { auto __t2 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)231, __t2, [__t2](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t2->DrawLight(__a0); }); }()))));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBossMoldormTail::DrawLight(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    if (((::System::String::op_Equality(this->_animationId, __S(857)) && this->light_source) && ::ProjectZ::InGame::Things::GameSettings::ObjectLights))
    {
        ::Microsoft::Xna::Framework::Color _lightColor = ::Microsoft::Xna::Framework::Color(this->light_red, this->light_grn, this->light_blu);
        ::Microsoft::Xna::Framework::Rectangle _lightRectangle = ::Microsoft::Xna::Framework::Rectangle((static_cast<int32_t>(this->EntityPosition->get_X()) - (this->light_size / 2)), (static_cast<int32_t>(this->EntityPosition->get_Y()) - (this->light_size / 2)), this->light_size, this->light_size);
        spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprLight, _lightRectangle, (_lightColor * this->light_bright));
    }
}

// ---- BossHardhitBeetle.cs
auto ::ProjectZ::InGame::GameObjects::Bosses::BossHardhitBeetle::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Bosses::BossHardhitBeetle* {
    this->_stalfos = ::System::Array<::ProjectZ::InGame::GameObjects::Enemies::EnemyStalfosGreen*>::New(2);
    this->_colors = ::System::Array<::Microsoft::Xna::Framework::Color>::Of({::Microsoft::Xna::Framework::Color(42, 41, 254), ::Microsoft::Xna::Framework::Color(0, 149, 114), ::Microsoft::Xna::Framework::Color(34, 212, 16), ::Microsoft::Xna::Framework::Color(141, 206, 9), ::Microsoft::Xna::Framework::Color(254, 198, 1), ::Microsoft::Xna::Framework::Color(253, 131, 0), ::Microsoft::Xna::Framework::Color(255, 66, 1), ::Microsoft::Xna::Framework::Color(253, 0, 0)});
    this->_idleDelayCounter = 250.0f;
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::HardHitBeetle;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(929));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossHardhitBeetle::__ctor_Map_i_i_s(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* saveKey) -> ::ProjectZ::InGame::GameObjects::Bosses::BossHardhitBeetle* {
    this->_stalfos = ::System::Array<::ProjectZ::InGame::GameObjects::Enemies::EnemyStalfosGreen*>::New(2);
    this->_colors = ::System::Array<::Microsoft::Xna::Framework::Color>::Of({::Microsoft::Xna::Framework::Color(42, 41, 254), ::Microsoft::Xna::Framework::Color(0, 149, 114), ::Microsoft::Xna::Framework::Color(34, 212, 16), ::Microsoft::Xna::Framework::Color(141, 206, 9), ::Microsoft::Xna::Framework::Color(254, 198, 1), ::Microsoft::Xna::Framework::Color(253, 131, 0), ::Microsoft::Xna::Framework::Color(255, 66, 1), ::Microsoft::Xna::Framework::Color(253, 0, 0)});
    this->_idleDelayCounter = 250.0f;
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::HardHitBeetle;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 16)), static_cast<float>((posY + 32)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-16, -40, 32, 40));
    (this->_saveKey = saveKey);
    if (((!::System::String::IsNullOrEmpty(this->_saveKey)) && ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(this->_saveKey), __S(73))))
    {
        (this->IsDead = true);
        return this;
    }
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(930), false));
    this->_animator->Play_s(__S(96));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -14, -26, 28, 26, 8); (__t1->Gravity = -0.1f); (__t1->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(this->Map->GetField_i_i_i(posX, posY, 16))); return __t1; }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateIdle = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t2 = this; return ::System::Delegate<void()>::Method((intptr_t)286, __t2, [__t2]() -> void { __t2->UpdateIdle(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateIdleDelay = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t3 = this; return ::System::Delegate<void()>::Method((intptr_t)287, __t3, [__t3]() -> void { __t3->UpdateIdleDelay(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateWalk = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t5 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)288, __t4, [__t4]() -> void { __t4->UpdateWalk(); }); }())); (__t5->Init = ([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)289, __t6, [__t6]() -> void { __t6->InitWalk(); }); }())); return __t5; }());
    stateWalk->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(([&]() { auto __t7 = this; return ::System::Delegate<void()>::Method((intptr_t)290, __t7, [__t7]() -> void { __t7->EndWalk(); }); }()), 500, 1000)));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(([&]() { auto __t8 = this; return ::System::Delegate<void()>::Method((intptr_t)291, __t8, [__t8]() -> void { __t8->Shoot(); }); }()), 500, 2500)));
    this->_aiComponent->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((this->_colorCountdown = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(2000, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t9 = this; return ::System::Delegate<void()>::Method((intptr_t)292, __t9, [__t9]() -> void { __t9->OnColorReset(); }); }()), true))));
    this->_aiComponent->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((this->_hitCooldown = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(250, ([&]() { auto __t10 = this; return ::System::Delegate<void(double)>::Method((intptr_t)293, __t10, [__t10](double __a0) -> void { __t10->TickCooldown(__a0); }); }()), static_cast<::System::Delegate<void()>*>(nullptr), true))));
    this->_aiComponent->States->Add(__S(96), stateIdle);
    this->_aiComponent->States->Add(__S(931), stateIdleDelay);
    this->_aiComponent->States->Add(__S(232), stateWalk);
    (this->_aiDamageState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState* { auto __t11 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, this->_aiComponent, this->_sprite, this->_lives, 0, true, false, 396); (__t11->HitMultiplierX = 0.0f); (__t11->HitMultiplierY = 0.0f); (__t11->BossHitSound = true); return __t11; }()));
    (this->_aiDamageState->DamageSpriteShader = ::ProjectZ::InGame::Graphics::Resources::DamageSpriteShader1);
    this->_aiDamageState->AddBossDamageState(([&]() { auto __t12 = this; return ::System::Delegate<void()>::Method((intptr_t)294, __t12, [__t12]() -> void { __t12->OnDeathAnimationEnd(); }); }()));
    this->_aiComponent->ChangeState(__S(96), false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -14.0f, -24.0f, 0.0f, 28.0f, 24.0f, 8.0f, false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -13.0f, -34.0f, 0.0f, 26.0f, 30.0f, 8.0f, false);
    ([&]() { auto __t13 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t14 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent* { auto __t15 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageBox, ::ProjectZ::InGame::Things::HitType::Enemy, 4); (__t15->OnDamagedPlayer = ([&]() { auto __t16 = this; return ::System::Delegate<void()>::Method((intptr_t)295, __t16, [__t16]() -> void { __t16->OnDamagedPlayer(); }); }())); return __t15; }()))); this->AddComponent(__t13, __t14); }());
    ([&]() { auto __t17 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t18 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_pushComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(this->_body->BodyBox, ([&]() { auto __t19 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)296, __t19, [__t19](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t19->OnPush(__a0, __a1); }); }())))); this->AddComponent(__t17, __t18); }());
    ([&]() { auto __t20 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t21 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableBox, ([&]() { auto __t22 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)297, __t22, [__t22](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t22->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())))); this->AddComponent(__t20, __t21); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent>())->__ctor_DrawTemplate_i_CPosition(([&]() { auto __t23 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)298, __t23, [__t23](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t23->Draw(__a0); }); }()), ::ProjectZ::InGame::Things::Values::LayerPlayer, this->EntityPosition)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent>())->__ctor(this->_body, this->_sprite)));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossHardhitBeetle::OnDamagedPlayer() -> void {
    (this->DealtPlayerDamage = true);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossHardhitBeetle::UpdateIdle() -> void {
    if ((this->_body->FieldRectangle).Contains_Vector2(::ProjectZ::InGame::Map::MapManager::ObjLink->get_CenterPosition()))
    {
        ::ProjectZ::Game1::GameManager->StartDialogPath(__S(932));
        this->_aiComponent->ChangeState(__S(931), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossHardhitBeetle::UpdateIdleDelay() -> void {
    if (::ProjectZ::Game1::GameManager->DialogIsRunning())
    {
        return;
    }
    (this->_idleDelayCounter -= ::ProjectZ::Game1::DeltaTime);
    if ((0.0f < this->_idleDelayCounter))
    {
        return;
    }
    this->_aiComponent->ChangeState(__S(232), false);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossHardhitBeetle::TickCooldown(double counter) -> void {
    (this->_sprite->SpriteShader = (((250.0 - counter) <= 70.0) ? ::ProjectZ::InGame::Graphics::Resources::DamageSpriteShader0 : static_cast<::ProjectZ::InGame::Graphics::SpriteShader*>(nullptr)));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossHardhitBeetle::OffsetColor(int32_t offset) -> void {
    (this->_colorIndex = ::Microsoft::Xna::Framework::MathHelper::Clamp((this->_colorIndex + offset), 0, (this->_colors->get_Length() - 1)));
    if ((offset < 0))
    {
        (this->_negativeColorChange = true);
    }
    if (((this->_colorIndex == 0) && (this->_colorIndex != this->_lastcolorIndex)))
    {
        (this->_spawnedStalfos = false);
        (this->_swordHitValue = 0.0);
        ::ProjectZ::Game1::GameManager->StartDialogPath(__S(933));
    }
    if ((((!this->_spawnedStalfos) && (offset > 0)) && (this->_colorIndex >= 6)))
    {
        (this->_spawnedStalfos = true);
        (this->_stalfosCounter = 250.0f);
        ::ProjectZ::Game1::GameManager->StartDialogPath(__S(934));
    }
    (this->_lastcolorIndex = this->_colorIndex);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossHardhitBeetle::OnColorReset() -> void {
    this->OffsetColor(-1);
    this->_colorCountdown->OnInit();
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossHardhitBeetle::InitWalk() -> void {
    float direction = ((static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(0, 8)) / 4.0f) * 3.1415927f);
    (this->_body->VelocityTarget = (::Microsoft::Xna::Framework::Vector2(::System::MathF::Sin(direction), ::System::MathF::Cos(direction)) * 0.375f));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossHardhitBeetle::UpdateWalk() -> void {
    if (((!this->_spawnedStalfos) || (this->_stalfosCounter <= 0.0f)))
    {
        return;
    }
    (this->_stalfosCounter -= ::ProjectZ::Game1::DeltaTime);
    if ((this->_stalfosCounter <= 0.0f))
    {
        {
            int32_t i = 0;
            for (; (i < this->_stalfos->get_Length()); (i++))
            {
                if (((static_cast<::System::Object*>(this->_stalfos->at(i)) != static_cast<::System::Object*>(nullptr)) && (static_cast<::System::Object*>(this->_stalfos->at(i)->Map) != static_cast<::System::Object*>(nullptr))))
                {
                    continue;
                }
                int32_t randomOffsetX = ((static_cast<int32_t>(::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->get_X()) - 8) + (::ProjectZ::Game1::RandomNumber->Next(0, 13) - 6));
                int32_t randomOffsetY = ((static_cast<int32_t>(::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->get_Y()) - 15) + (::ProjectZ::Game1::RandomNumber->Next(0, 8) - 4));
                (this->_stalfos->at(i) = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Enemies::EnemyStalfosGreen>())->__ctor_Map_i_i_GameObject(this->Map, randomOffsetX, randomOffsetY, static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this)));
                this->_stalfos->at(i)->SetAirPosition(32);
                this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_stalfos->at(i)));
            }
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossHardhitBeetle::RemoveStalfos() -> void {
    {
        int32_t i = 0;
        for (; (i < this->_stalfos->get_Length()); (i++))
        {
            if (((static_cast<::System::Object*>(this->_stalfos->at(i)) != static_cast<::System::Object*>(nullptr)) && (static_cast<::System::Object*>(this->_stalfos->at(i)->Map) != static_cast<::System::Object*>(nullptr))))
            {
                this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_stalfos->at(i)));
                ::ProjectZ::InGame::GameObjects::Effects::ObjAnimator* explosionAnimation = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_s_s_b(this->Map, (static_cast<int32_t>(this->_stalfos->at(i)->EntityPosition->get_X()) - 8), (static_cast<int32_t>(this->_stalfos->at(i)->EntityPosition->get_Y()) - 16), ::ProjectZ::InGame::Things::Values::LayerTop, __S(688), __S(196), true);
                this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(explosionAnimation));
            }
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossHardhitBeetle::Shoot() -> void {
    if (!::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(232)))
    {
        return;
    }
    ::ProjectZ::InGame::GameObjects::Bosses::BossHardhitBeetleShot* objShot = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Bosses::BossHardhitBeetleShot>())->__ctor(this->Map, this, ::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() - 16.0f)), 1.0f, this->_body->FieldRectangle);
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(objShot));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossHardhitBeetle::EndWalk() -> void {
    this->_aiComponent->ChangeState(__S(232), false);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossHardhitBeetle::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    this->_sprite->Draw(spriteBatch);
    ::Microsoft::Xna::Framework::Rectangle sourceRectangle = this->_sprite->SourceRectangle;
    ((this->_sprite->SourceRectangle).X += ((sourceRectangle).Width + static_cast<int32_t>((this->_sprite->Scale * 2.0f))));
    (this->_sprite->Color = this->_colors->at(this->_colorIndex));
    this->_sprite->Draw(spriteBatch);
    (this->_sprite->SourceRectangle = sourceRectangle);
    (this->_sprite->Color = ::Microsoft::Xna::Framework::Color::get_White());
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossHardhitBeetle::OnDeathAnimationEnd() -> void {
    if ((!::System::String::IsNullOrEmpty(this->_saveKey)))
    {
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_saveKey, __S(73));
    }
    ::ProjectZ::Game1::AudioManager->SetMusicFadeTransition(-1, 2, 350.0f);
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(717), true, 1.0f, 0.0f, false, 0.0f);
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(197), true, 1.0f, 0.0f, false, 0.0f);
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonFairy>())->__ctor_Map_i_i_i_s(this->Map, static_cast<int32_t>(this->EntityPosition->get_X()), static_cast<int32_t>(this->EntityPosition->get_Y()), 8, static_cast<::System::String*>(nullptr))));
    if ((!this->DealtPlayerDamage))
    {
        ::ProjectZ::InGame::SaveLoad::AchievementManager::Earn(42, true);
    }
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossHardhitBeetle::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossHardhitBeetle::GetSwordLevel1Hit() -> int32_t {
    int32_t returnValue = 0;
    (this->_swordHitValue += 0.5);
    if ((((this->_colorIndex == 0) || this->_negativeColorChange) || (this->_swordHitValue >= 1.0)))
    {
        (this->_swordHitValue = 0.0);
        (returnValue = 1);
    }
    (this->_negativeColorChange = false);
    return returnValue;
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossHardhitBeetle::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if (((((hitType == ::ProjectZ::InGame::Things::HitType::MagicPowder) || (this->_hitCooldown->CurrentTime > 0.0)) || this->_isDead) || ::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(96))))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    this->_hitCooldown->OnInit();
    if ((this->_colorIndex == 0))
    {
        this->_colorCountdown->OnInit();
    }
    int32_t colorOffset = 0;
    ::ProjectZ::InGame::Things::Values_HitCollision collisionType = static_cast<::ProjectZ::InGame::Things::Values_HitCollision>(48);
    if ((((hitType & ::ProjectZ::InGame::Things::HitType::SwordSpin) != static_cast<::ProjectZ::InGame::Things::HitType>(0)) || ((hitType & ::ProjectZ::InGame::Things::HitType::PegasusBootsSword) != static_cast<::ProjectZ::InGame::Things::HitType>(0))))
    {
        (colorOffset = ::ProjectZ::Game1::GameManager->SwordLevel);
    }
    else
    {
        if (((hitType & ::ProjectZ::InGame::Things::HitType::Sword1) != static_cast<::ProjectZ::InGame::Things::HitType>(0)))
        {
            (colorOffset = this->GetSwordLevel1Hit());
        }
        else
        {
            if ((((((hitType & ::ProjectZ::InGame::Things::HitType::Sword2) != static_cast<::ProjectZ::InGame::Things::HitType>(0)) || (hitType == ::ProjectZ::InGame::Things::HitType::Boomerang)) || (hitType == ::ProjectZ::InGame::Things::HitType::Hookshot)) || (hitType == ::ProjectZ::InGame::Things::HitType::SwordShot)))
            {
                (colorOffset = 1);
            }
            else
            {
                if (((((hitType == ::ProjectZ::InGame::Things::HitType::Bow) || (hitType == ::ProjectZ::InGame::Things::HitType::Bomb)) || (hitType == ::ProjectZ::InGame::Things::HitType::BombArrow)) || (hitType == ::ProjectZ::InGame::Things::HitType::MagicRod)))
                {
                    (colorOffset = 2);
                }
            }
        }
    }
    if (((((((hitType & ::ProjectZ::InGame::Things::HitType::SwordHold) != static_cast<::ProjectZ::InGame::Things::HitType>(0)) || (hitType == ::ProjectZ::InGame::Things::HitType::Hookshot)) || (hitType == ::ProjectZ::InGame::Things::HitType::SwordShot)) || (hitType == ::ProjectZ::InGame::Things::HitType::Boomerang)) || (hitType == ::ProjectZ::InGame::Things::HitType::Bow)))
    {
        (collisionType = ::ProjectZ::InGame::Things::Values_HitCollision::Enemy);
    }
    if (((colorOffset > 0) && (((this->_colorIndex == 6) && (colorOffset >= 2)) || (this->_colorIndex == 7))))
    {
        this->_aiDamageState->OnHit(gameObject, direction, hitType, damage, false);
    }
    else
    {
        ((this->_body->Velocity).X = (direction).X);
        ((this->_body->Velocity).Y = (direction).Y);
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(686), true, 1.0f, 0.0f, false, 0.0f);
    }
    if ((this->_aiDamageState->CurrentLives <= 0))
    {
        (this->_isDead = true);
        this->_animator->Pause();
        (this->_damageField->IsActive = false);
        (this->_pushComponent->IsActive = false);
        (this->_hitComponent->IsActive = false);
        (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
        this->RemoveStalfos();
    }
    if (((hitType & ::ProjectZ::InGame::Things::HitType::Sword1) == static_cast<::ProjectZ::InGame::Things::HitType>(0)))
    {
        (this->_swordHitValue = 0.0);
    }
    this->OffsetColor(colorOffset);
    return collisionType;
}

// ---- ObjDungeonFairy.cs
auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonFairy::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonFairy* {
    this->_lifeSpan = 12000.0f;
    this->_collectionCooldown = 500.0f;
    this->_collectionCounter = 100.0f;
    this->_targetHeight = 16.0f;
    this->sword_collect = false;
    this->hearts_healed = 6;
    this->light_source = true;
    this->light_red = 220;
    this->light_grn = 220;
    this->light_blu = 255;
    this->light_bright = 0.6f;
    this->light_size = 32;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(473));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonFairy::__ctor_Map_i_i_i_s(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, int32_t posZ, ::System::String* carriedItem) -> ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonFairy* {
    this->_lifeSpan = 12000.0f;
    this->_collectionCooldown = 500.0f;
    this->_collectionCounter = 100.0f;
    this->_targetHeight = 16.0f;
    this->sword_collect = false;
    this->hearts_healed = 6;
    this->light_source = true;
    this->light_red = 220;
    this->light_grn = 220;
    this->light_blu = 255;
    this->light_bright = 0.6f;
    this->light_size = 32;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    ::System::String* modFile = ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::get_PathLAHDMods(), __S(1356));
    ::ProjectZ::InGame::Things::ModFile::Parse(modFile, static_cast<::System::Object*>(this));
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), static_cast<float>(posZ)));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-4, -30, 8, 30));
    (this->_positionZ = static_cast<float>(posZ));
    ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -4, -8, 8, 8, 8); (__t1->IgnoresZ = true); return __t1; }());
    if ((!::System::String::IsNullOrEmpty(carriedItem)))
    {
        (this->_carriedItem = ::ProjectZ::Game1::GameManager->ItemManager->get_Item(carriedItem));
        if ((this->_carriedItem->SourceRectangle).HasValue)
        {
            (this->_carriedItemSourceRectangle = (this->_carriedItem->SourceRectangle).get_Value());
        }
        else
        {
            ::ProjectZ::InGame::Things::GameItem* baseItem = ::ProjectZ::Game1::GameManager->ItemManager->get_Item(this->_carriedItem->Name);
            (this->_carriedItemSourceRectangle = (baseItem->SourceRectangle).get_Value());
        }
        (this->_targetHeight += 12.0f);
        (this->_itemMode = true);
        (this->_collectionCounter = 2000.0f);
    }
    (this->_startDistance = ::ProjectZ::Game1::RandomNumber->Next(25, 50));
    ::Microsoft::Xna::Framework::Vector2 playerDirection = (this->EntityPosition->get_Position() - ::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position());
    (this->_currentRotation = ::System::MathF::Atan2((playerDirection).Y, (playerDirection).X));
    (this->_flyTime = 500);
    (this->_flyCounter = static_cast<float>(this->_flyTime));
    (this->_currentSpeed = (static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(37, 75)) / 100.0f));
    (this->_lastSpeed = this->_currentSpeed);
    (this->_speedGoal = (static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(37, 75)) / 100.0f));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_s_CPosition_Vector2(__S(473), this->EntityPosition, ::Microsoft::Xna::Framework::Vector2(-4.0f, -13.0f)));
    (this->_collectionBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -4.0f, -10.0f, static_cast<float>((this->_itemMode ? -16 : 0)), 8.0f, 10.0f, 8.0f, (!this->_itemMode)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BoxCollisionComponent>())->__ctor(this->_collectionBox, ::ProjectZ::InGame::Things::Values_CollisionTypes::Item)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t2 = this; return ::System::Delegate<void()>::Method((intptr_t)1367, __t2, [__t2]() -> void { __t2->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent>())->__ctor_DrawTemplate_i_CPosition(([&]() { auto __t3 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)1368, __t3, [__t3](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t3->Draw(__a0); }); }()), ::ProjectZ::InGame::Things::Values::LayerPlayer, this->EntityPosition)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent>())->__ctor(body, this->_sprite)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::LightDrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::LightDrawComponent>())->__ctor_DrawTemplate(([&]() { auto __t4 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)1369, __t4, [__t4](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t4->DrawLight(__a0); }); }()))));
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow>())->__ctor_Map_GameObject_i_s(map, static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(924));
    this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonFairy::Update() -> void {
    if ((!this->_collected))
    {
        this->UpdateFlying();
    }
    else
    {
        this->UpdateCollected();
    }
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonFairy::UpdateFlying() -> void {
    if ((this->_collectionCooldown > 0.0f))
    {
        (this->_collectionCooldown -= ::ProjectZ::Game1::DeltaTime);
    }
    (this->_lifeSpan -= ::ProjectZ::Game1::DeltaTime);
    (this->_flyCounter -= ::ProjectZ::Game1::DeltaTime);
    if ((this->_positionZ < this->_targetHeight))
    {
        (this->_positionZ += (::ProjectZ::Game1::TimeMultiplier * 0.25f));
    }
    else
    {
        (this->_positionZ = this->_targetHeight);
    }
    if ((this->_flyCounter < 0.0f))
    {
        (this->_flyTime = ::ProjectZ::Game1::RandomNumber->Next(500, 1000));
        (this->_flyCounter += static_cast<float>(this->_flyTime));
        (this->_lastSpeed = this->_speedGoal);
        (this->_speedGoal = (static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(10, 75)) / 100.0f));
        float randomDirection = ((static_cast<float>((::ProjectZ::Game1::RandomNumber->Next(0, 20) - 10)) / 6.0f) * (3.1415927f / (60.0f * (this->_flyCounter / 1000.0f))));
        ::Microsoft::Xna::Framework::Vector2 startDifference = (this->EntityPosition->get_Position() - ::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position());
        double targetRotation = ::System::Math::Atan2(static_cast<double>((startDifference).Y), static_cast<double>((startDifference).X));
        float rotationDifference = (static_cast<float>(targetRotation) - this->_currentRotation);
        while ((rotationDifference < 0.0f))
        {
            (rotationDifference += 6.2831855f);
        }
        (rotationDifference = ::System::fmod_(rotationDifference, 6.2831855f));
        (rotationDifference -= 3.1415927f);
        float newRotation = (rotationDifference / (60.0f * (this->_flyCounter / 1000.0f)));
        (this->_directionChange = ::Microsoft::Xna::Framework::MathHelper::Lerp(randomDirection, newRotation, ::Microsoft::Xna::Framework::MathHelper::Clamp(((startDifference).Length() / static_cast<float>(this->_startDistance)), 0.0f, 1.0f)));
    }
    (this->_currentSpeed = ::Microsoft::Xna::Framework::MathHelper::Lerp(this->_speedGoal, this->_lastSpeed, (this->_flyCounter / static_cast<float>(this->_flyTime))));
    (this->_currentRotation += (this->_directionChange * ::ProjectZ::Game1::TimeMultiplier));
    (this->_currentRotation = ::System::fmod_(this->_currentRotation, 6.2831855f));
    (this->_direction = (::Microsoft::Xna::Framework::Vector2(static_cast<float>(::System::Math::Cos(static_cast<double>(this->_currentRotation))), static_cast<float>(::System::Math::Sin(static_cast<double>(this->_currentRotation)))) * this->_currentSpeed));
    this->EntityPosition->Move(this->_direction);
    (this->EntityPosition->Z = (this->_positionZ + (static_cast<float>(::System::Math::Sin((::ProjectZ::Game1::TotalGameTime / 200.0))) * 1.5f)));
    (this->_sprite->SpriteEffect = (((this->_direction).X < 0.0f) ? static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(1) : static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0)));
    if (((this->_collectionCooldown <= 0.0f) && ((::ProjectZ::InGame::Map::MapManager::ObjLink->get_PlayerRectangle()).Intersects((this->_collectionBox->Box).Rectangle()) || ((::ProjectZ::InGame::Map::MapManager::ObjLink->SwordDamageBox).Intersects(this->_collectionBox->Box) && (this->sword_collect || ::ProjectZ::InGame::Things::GameSettings::SwGrabFairy)))))
    {
        this->CollectFairy();
    }
    if ((this->_lifeSpan <= 0.0f))
    {
        this->UpdateCollected();
    }
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonFairy::CollectFairy() -> void {
    if ((!this->_itemMode))
    {
        ::ProjectZ::Game1::GameManager->HealPlayer((4 * this->hearts_healed));
        ::ProjectZ::InGame::Graphics::ItemDrawHelper::EnableHeartAnimationSound();
    }
    else
    {
        ::ProjectZ::InGame::Things::GameItemCollected* cItem = ([&]() -> ::ProjectZ::InGame::Things::GameItemCollected* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::Things::GameItemCollected>())->__ctor(this->_carriedItem->Name); (__t1->Count = this->_carriedItem->Count); return __t1; }());
        ::ProjectZ::InGame::Map::MapManager::ObjLink->PickUpItem(cItem, true, true, true);
    }
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(478), true, 1.0f, 0.0f, false, 0.0f);
    (this->_collected = true);
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonFairy::UpdateCollected() -> void {
    (this->_collectionCounter -= ::ProjectZ::Game1::DeltaTime);
    if ((this->_collectionCounter < 0.0f))
    {
        this->set_IsActive(false);
        this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    }
    else
    {
        (this->_sprite->Color = (::Microsoft::Xna::Framework::Color::get_White() * ::Microsoft::Xna::Framework::MathHelper::Clamp((this->_collectionCounter / 100.0f), 0.0f, 1.0f)));
        this->EntityPosition->Move(this->_direction);
        if (this->_itemMode)
        {
            (this->EntityPosition->Z += (::ProjectZ::Game1::TimeMultiplier * 0.25f));
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonFairy::RemoveCooldown() -> void {
    (this->_collectionCooldown = 0.0f);
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonFairy::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    this->_sprite->Draw(spriteBatch);
    if (((static_cast<::System::Object*>(this->_carriedItem) != static_cast<::System::Object*>(nullptr)) && (!this->_collected)))
    {
        ::ProjectZ::InGame::Graphics::ItemDrawHelper::DrawItem(spriteBatch, this->_carriedItem, ::Microsoft::Xna::Framework::Vector2((this->EntityPosition->get_X() - static_cast<float>(((this->_carriedItemSourceRectangle).Width / 2))), ((this->EntityPosition->get_Y() - this->EntityPosition->Z) - 1.0f)), ::Microsoft::Xna::Framework::Color::get_White(), 1, true);
    }
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonFairy::DrawLight(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    if ((this->light_source && ::ProjectZ::InGame::Things::GameSettings::ObjectLights))
    {
        ::Microsoft::Xna::Framework::Rectangle _lightRectangle = ::Microsoft::Xna::Framework::Rectangle((static_cast<int32_t>(this->EntityPosition->get_X()) - (this->light_size / 2)), (((static_cast<int32_t>(this->EntityPosition->get_Y()) - (this->light_size / 2)) - static_cast<int32_t>(this->EntityPosition->Z)) - 5), this->light_size, this->light_size);
        ::ProjectZ::InGame::Graphics::DrawHelper::DrawLight(spriteBatch, _lightRectangle, (::Microsoft::Xna::Framework::Color(this->light_red, this->light_grn, this->light_blu) * this->light_bright));
    }
}

// ---- EnemyBomber.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBomber::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyBomber* {
    this->_flyHeight = 14.0f;
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::Bomber;
    this->_dropIndex = 7;
    this->_dodgeRange = 32.0f;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1071));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBomber::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyBomber* {
    this->_flyHeight = 14.0f;
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::Bomber;
    this->_dropIndex = 7;
    this->_dodgeRange = 32.0f;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), this->_flyHeight));
    (this->ResetPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), this->_flyHeight));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-12, -32, 24, 32));
    (this->CanReset = true);
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)515, __t1, [__t1]() -> void { __t1->Reset(); }); }()));
    (this->_startPosition = this->EntityPosition->get_Position());
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1072), false));
    this->_animator->Play_s(__S(96));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition);
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, sprite, ::Microsoft::Xna::Framework::Vector2(-12.0f, -16.0f));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -8, -12, 16, 12, 8); (__t2->CollisionTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(1048704)); (__t2->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_i_i(posX, posY))); (__t2->DragAir = 0.975f); (__t2->Gravity = -0.175f); (__t2->IgnoreHoles = true); (__t2->IgnoresZ = true); return __t2; }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateWaiting = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t3 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t3->Init = ([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)516, __t4, [__t4]() -> void { __t4->InitWaiting(); }); }())); return __t3; }());
    stateWaiting->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(709), false);
            return;
        }), 500, 1000)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateMoving = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t5 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t5->Init = ([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)517, __t6, [__t6]() -> void { __t6->InitMoving(); }); }())); return __t5; }());
    stateMoving->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(708), false);
            return;
        }), 500, 1000)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateFleeing = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t7 = this; return ::System::Delegate<void()>::Method((intptr_t)518, __t7, [__t7]() -> void { __t7->UpdateFleeing(); }); }()));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->States->Add(__S(708), stateWaiting);
    this->_aiComponent->States->Add(__S(709), stateMoving);
    this->_aiComponent->States->Add(__S(1073), stateFleeing);
    this->_aiComponent->ChangeState(__S(708), false);
    (this->_damageState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState* { auto __t8 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, this->_aiComponent, sprite, this->_lives, this->_dropIndex, true, true, 396); (__t8->OnBurn = ([&]() { auto __t9 = this; return ::System::Delegate<void()>::Method((intptr_t)519, __t9, [__t9]() -> void { __t9->OnBurn(); }); }())); (__t8->OnDeath = ([&]() { auto __t10 = this; return ::System::Delegate<void(bool)>::Method((intptr_t)520, __t10, [__t10](bool __a0) -> void { __t10->OnDeath(__a0); }); }())); return __t8; }()));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -3.0f, -8.0f, 0.0f, 6.0f, 6.0f, 4.0f, true);
    ([&]() { auto __t11 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t12 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageBox, ::ProjectZ::InGame::Things::HitType::Enemy, 4))); this->AddComponent(__t11, __t12); }());
    ([&]() { auto __t13 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t14 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* { auto __t16 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(damageBox, ([&]() { auto __t15 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)521, __t15, [__t15](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t15->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())); (__t16->ArrowMultiplier = true); (__t16->BoomerangMultiplier = true); return __t16; }()))); this->AddComponent(__t13, __t14); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    ([&]() { auto __t17 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index; auto __t18 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent* { auto __t19 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent>())->__ctor(this->_body, sprite); (__t19->ShadowWidth = 12); (__t19->ShadowHeight = 4); return __t19; }())); this->AddComponent(__t17, __t18); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t20 = this; return ::System::Delegate<void()>::Method((intptr_t)522, __t20, [__t20]() -> void { __t20->UpdateDodgeCheck(); }); }()))));
    ::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow* spriteShadow = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow>())->__ctor_Map_GameObject_i_s(map, static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(924));
    this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(spriteShadow));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBomber::Reset() -> void {
    this->_animator->Continue();
    (this->_damageField->IsActive = true);
    (this->_hitComponent->IsActive = true);
    this->_aiComponent->ChangeState(__S(708), false);
    this->_aiComponent->ChangeState(__S(708), false);
    (this->_body->Bounciness = 0.0f);
    (this->_body->DragAir = 0.975f);
    (this->_damageState->CurrentLives = ::ProjectZ::InGame::GameObjects::EnemyLives::Bomber);
    if ((static_cast<::System::Object*>(this->_objBomb) != static_cast<::System::Object*>(nullptr)))
    {
        this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_objBomb));
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBomber::OnBurn() -> void {
    this->_animator->Pause();
    (this->_body->IgnoresZ = false);
    (this->_body->DragAir = 0.9f);
    (this->_body->Bounciness = 0.5f);
    (this->_damageField->IsActive = false);
    (this->_hitComponent->IsActive = false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBomber::InitWaiting() -> void {
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    if ((::ProjectZ::InGame::Map::Camera::get_ClassicMode() && (!(this->_body->FieldRectangle).Contains_Vector2(::ProjectZ::InGame::Map::MapManager::ObjLink->get_CenterPosition()))))
    {
        return;
    }
    ::Microsoft::Xna::Framework::Vector2 positionLink = ::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position();
    ::Microsoft::Xna::Framework::Vector2 playerDistance = (positionLink - this->EntityPosition->get_Position());
    float distance = (playerDistance).Length();
    if ((((distance < 80.0f) && (::ProjectZ::Game1::RandomNumber->Next(0, 4) != 4)) && (this->_body->FieldRectangle).Contains_Vector2(positionLink)))
    {
        ::Microsoft::Xna::Framework::Vector2 throwDirection = ::Microsoft::Xna::Framework::Vector2{};
        if ((distance < 64.0f))
        {
            if ((playerDistance != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
            {
                (playerDistance).Normalize();
            }
            (throwDirection = ((playerDistance * (distance / 64.0f)) * 1.0f));
        }
        else
        {
            int32_t randomRadius = (::ProjectZ::Game1::RandomNumber->Next(0, 620) / 100);
            (throwDirection = (::Microsoft::Xna::Framework::Vector2(static_cast<float>(::System::Math::Sin(static_cast<double>(randomRadius))), static_cast<float>(::System::Math::Cos(static_cast<double>(randomRadius)))) * 0.75f));
        }
        (this->_objBomb = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjBomb>())->__ctor(this->Map, 0.0f, 0.0f, false, true, 1500, 1.75f));
        this->_objBomb->EntityPosition->Set_Vector3(::Microsoft::Xna::Framework::Vector3(this->EntityPosition->get_X(), this->EntityPosition->get_Y(), 20.0f));
        (this->_objBomb->Body->Velocity = ::Microsoft::Xna::Framework::Vector3(throwDirection, 0.0f));
        (this->_objBomb->Body->CollisionTypes = ::ProjectZ::InGame::Things::Values_CollisionTypes::None);
        (this->_objBomb->Body->Gravity = -0.1f);
        (this->_objBomb->Body->DragAir = 1.0f);
        (this->_objBomb->Body->Bounciness = 0.5f);
        this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_objBomb));
        this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_objBomb));
        (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow>())->__ctor_Map_GameObject_i_s(this->Map, static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_objBomb), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(924));
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBomber::InitMoving() -> void {
    if ((::ProjectZ::InGame::Map::Camera::get_ClassicMode() && (!(this->_body->FieldRectangle).Contains_Vector2(::ProjectZ::InGame::Map::MapManager::ObjLink->get_CenterPosition()))))
    {
        this->_aiComponent->ChangeState(__S(708), false);
        return;
    }
    ::Microsoft::Xna::Framework::Vector2 directionToStart = (this->_startPosition - this->EntityPosition->get_Position());
    double radiusToStart = ::System::Math::Atan2(static_cast<double>((directionToStart).Y), static_cast<double>((directionToStart).X));
    float maxDistance = 80.0f;
    double randomDir = (radiusToStart + ((3.141592653589793 - static_cast<double>((static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(0, 628)) / 100.0f))) * static_cast<double>(::System::Math::Clamp(((maxDistance - (directionToStart).Length()) / maxDistance), 0.0f, 1.0f))));
    (this->_body->VelocityTarget = (::Microsoft::Xna::Framework::Vector2(static_cast<float>(::System::Math::Cos(randomDir)), static_cast<float>(::System::Math::Sin(randomDir))) * 0.5f));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBomber::UpdateDodgeCheck() -> void {
    this->TryDodge();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBomber::OnDeath(bool pieceOfPower) -> void {
    this->_damageState->BaseOnDeath(pieceOfPower);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBomber::CheckDodgeConditions() -> bool {
    if (::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(679)))
    {
        return false;
    }
    ::ProjectZ::InGame::GameObjects::ObjLink* link = ::ProjectZ::InGame::Map::MapManager::ObjLink;
    ::Microsoft::Xna::Framework::Vector2 distance = (link->get_Position() - this->EntityPosition->get_Position());
    if (((::System::Math::Abs((distance).X) >= this->_dodgeRange) || (::System::Math::Abs((distance).Y) >= this->_dodgeRange)))
    {
        return false;
    }
    ::Microsoft::Xna::Framework::Vector2 linkToBomber = (-distance);
    int32_t facingDir = ((::System::Math::Abs((linkToBomber).X) > ::System::Math::Abs((linkToBomber).Y)) ? (((linkToBomber).X < 0.0f) ? 0 : 2) : (((linkToBomber).Y < 0.0f) ? 1 : 3));
    if ((link->Direction != facingDir))
    {
        return false;
    }
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBomber::StartFlee() -> void {
    ::Microsoft::Xna::Framework::Vector2 fleeDirection = (this->EntityPosition->get_Position() - ::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position());
    if ((fleeDirection != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
    {
        (fleeDirection).Normalize();
    }
    (this->_body->VelocityTarget = (fleeDirection * 2.0f));
    (this->_fleeCounter = 300.0f);
    this->_aiComponent->ChangeState(__S(1073), false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBomber::TryDodge() -> void {
    if ((this->CheckDodgeConditions() && ::ProjectZ::InGame::Map::MapManager::ObjLink->IsSwordThreatActive()))
    {
        this->StartFlee();
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBomber::UpdateFleeing() -> void {
    (this->_fleeCounter -= ::ProjectZ::Game1::DeltaTime);
    if ((this->_fleeCounter <= 0.0f))
    {
        this->_aiComponent->ChangeState(__S(709), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBomber::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if (::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(1073)))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    if ((((((hitType & ::ProjectZ::InGame::Things::HitType::Sword) != static_cast<::ProjectZ::InGame::Things::HitType>(0)) || ((hitType & ::ProjectZ::InGame::Things::HitType::SwordHold) != static_cast<::ProjectZ::InGame::Things::HitType>(0))) || ((hitType & ::ProjectZ::InGame::Things::HitType::PegasusBootsSword) != static_cast<::ProjectZ::InGame::Things::HitType>(0))) && this->CheckDodgeConditions()))
    {
        this->StartFlee();
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    if ((((hitType == ::ProjectZ::InGame::Things::HitType::Bomb) || (hitType == ::ProjectZ::InGame::Things::HitType::BombArrow)) || (hitType == ::ProjectZ::InGame::Things::HitType::Hookshot)))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::Blocking;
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
    ::ProjectZ::InGame::Things::Values_HitCollision hit = this->_damageState->OnHit(gameObject, direction, hitType, damage, pieceOfPower);
    if ((this->_damageState->CurrentLives <= 0))
    {
        (this->_damageField->IsActive = false);
        (this->_hitComponent->IsActive = false);
    }
    return hit;
}

// ---- EnemyFlyingTile.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyFlyingTile::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyFlyingTile* {
    this->_strFly = __S(1086);
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::FlyingTile;
    this->_dropIndex = 2;
    this->_activationCounter = 1500.0f;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1152));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyFlyingTile::__ctor_Map_i_i_s_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* strKey, int32_t index_, int32_t mode) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyFlyingTile* {
    this->_strFly = __S(1086);
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::FlyingTile;
    this->_dropIndex = 2;
    this->_activationCounter = 1500.0f;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 8)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -24, 16, 32));
    (this->CanReset = true);
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)698, __t1, [__t1]() -> void { __t1->Reset(); }); }()));
    (this->_spawnPosition = ::Microsoft::Xna::Framework::Point(posX, posY));
    (this->_mode = mode);
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1153), false));
    this->_animator->Play_s(::System::String::Concat(__S(1041), ::System::ToStr(mode)));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition);
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, sprite, ::Microsoft::Xna::Framework::Vector2(0.0f, 0.0f));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -5, -5, 10, 5, 8); (__t2->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_i_i(posX, posY))); (__t2->Gravity = -0.15f); (__t2->IgnoresZ = true); (__t2->CollisionTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(1048577)); (__t2->MoveCollision = ([&]() { auto __t3 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)699, __t3, [__t3](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t3->OnCollision(__a0); }); }())); return __t2; }()));
    (this->_triggerField = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_i_i_i(posX, posY, ((mode == 0) ? 16 : 0))));
    if ((mode == 2))
    {
        (this->_strFly = __S(257));
    }
    (this->_strKey = strKey);
    (this->_index = index_);
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateIdle = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)700, __t4, [__t4]() -> void { __t4->UpdateIdle(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateAscent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t6 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)701, __t5, [__t5]() -> void { __t5->UpdateAscent(); }); }())); (__t6->Init = ([&]() { auto __t7 = this; return ::System::Delegate<void()>::Method((intptr_t)702, __t7, [__t7]() -> void { __t7->InitAscent(); }); }())); return __t6; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateWait = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateWait->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(700, static_cast<::System::Delegate<void(double)>*>(nullptr), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(885), false);
            return;
        }), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateFlying = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t9 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t8 = this; return ::System::Delegate<void()>::Method((intptr_t)703, __t8, [__t8]() -> void { __t8->UpdateFlying(); }); }())); (__t9->Init = ([&]() { auto __t10 = this; return ::System::Delegate<void()>::Method((intptr_t)704, __t10, [__t10]() -> void { __t10->InitFlying(); }); }())); return __t9; }());
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->States->Add(__S(96), stateIdle);
    this->_aiComponent->States->Add(__S(1154), stateAscent);
    this->_aiComponent->States->Add(__S(1018), stateWait);
    this->_aiComponent->States->Add(__S(885), stateFlying);
    (this->_damageState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState* { auto __t11 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, this->_aiComponent, sprite, this->_lives, this->_dropIndex, true, true, 396); (__t11->OnBurn = ([&]() { auto __t12 = this; return ::System::Delegate<void()>::Method((intptr_t)705, __t12, [__t12]() -> void { __t12->OnBurn(); }); }())); (__t11->FlameOffset = ::Microsoft::Xna::Framework::Point(0, 7)); (__t11->ExplosionOffsetY = 7); return __t11; }()));
    this->_aiComponent->ChangeState(__S(96), false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -3.0f, -3.0f, 0.0f, 6.0f, 6.0f, 4.0f, true);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -5.0f, -5.0f, 0.0f, 10.0f, 10.0f, 8.0f, true);
    ([&]() { auto __t13 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t14 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent* { auto __t15 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageBox, ::ProjectZ::InGame::Things::HitType::Enemy, 2); (__t15->OnDamagedPlayer = ([&]() { auto __t16 = this; return ::System::Delegate<void()>::Method((intptr_t)706, __t16, [__t16]() -> void { __t16->OnDamagePlayer(); }); }())); (__t15->IsActive = false); return __t15; }()))); this->AddComponent(__t13, __t14); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    ([&]() { auto __t17 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t18 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_pushComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(hittableBox, ([&]() { auto __t19 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)707, __t19, [__t19](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t19->OnPush(__a0, __a1); }); }())))); this->AddComponent(__t17, __t18); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    ([&]() { auto __t20 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index; auto __t21 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_drawComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent>())->__ctor(sprite, ::ProjectZ::InGame::Things::Values::LayerBottom))); this->AddComponent(__t20, __t21); }());
    ([&]() { auto __t22 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index; auto __t23 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_shadowComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent* { auto __t24 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent>())->__ctor(this->_body, sprite); (__t24->IsActive = false); (__t24->OffsetY = 5); return __t24; }()))); this->AddComponent(__t22, __t23); }());
    ([&]() { auto __t25 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t26 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* { auto __t28 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableBox, ([&]() { auto __t27 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)708, __t27, [__t27](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t27->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())); (__t28->BoomerangMultiplier = true); return __t28; }()))); this->AddComponent(__t25, __t26); }());
    if ((!::System::String::IsNullOrEmpty(this->_strKey)))
    {
        if ((this->_index != 0))
        {
            this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent>())->__ctor_KeyChangeTemplate(([&]() { auto __t29 = this; return ::System::Delegate<void()>::Method((intptr_t)709, __t29, [__t29]() -> void { __t29->OnKeyChange(); }); }()))));
        }
        else
        {
            ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_strKey, __S(7));
        }
    }
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow>())->__ctor_Map_GameObject_f_f_i_s(map, static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), -8.0f, -10.0f, ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(924));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyFlyingTile::Reset() -> void {
    this->SpawnRespawner();
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyFlyingTile::OnBurn() -> void {
    this->SetSaveString();
    this->SpawnRespawner();
    this->_animator->Pause();
    (this->_body->IgnoresZ = false);
    (this->_damageField->IsActive = false);
    (this->_hitComponent->IsActive = false);
    (this->_pushComponent->IsActive = false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyFlyingTile::Init() -> void {
    ::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>* holeList = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->Map->Objects->GetGameObjectsWithTag(holeList, ::ProjectZ::InGame::Things::Values_GameObjectTag::Hole, (static_cast<int32_t>(this->EntityPosition->get_X()) - 8), (static_cast<int32_t>(this->EntityPosition->get_Y()) - 8), 16, 16);
    if ((holeList->get_Count() > 0))
    {
        (this->_objHole = ::System::cast<::ProjectZ::InGame::GameObjects::Things::ObjHole>(holeList->get_Item(0)));
        this->_objHole->SetActive(false);
    }
    if (((!::System::String::IsNullOrEmpty(this->_strKey)) && (this->_index != 0)))
    {
        ::System::String* stateValue = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s_s(this->_strKey, __S(1155));
        if (::System::String::op_Equality(stateValue, ::System::Prim<int32_t>::ToString(this->_index)))
        {
            (this->_wasActivated = true);
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyFlyingTile::SpawnRespawner() -> void {
    if ((this->_respawnerSpawned || (this->_mode == 1)))
    {
        return;
    }
    (this->_respawnerSpawned = true);
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::EnemyFlyingTileRespawner>())->__ctor(this->Map, (this->_spawnPosition).X, (this->_spawnPosition).Y, this->_strKey, this->_index, this->_mode)));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyFlyingTile::OnDamagePlayer() -> void {
    { auto __t1 = this->OnHitPlayer; if (__t1 != nullptr) { __t1->Invoke(); } };
    this->OnDeath(::Microsoft::Xna::Framework::Vector3(0.0f, 0.0f, 0.25f));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyFlyingTile::OnKeyChange() -> void {
    ::System::String* stateValue = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s_s(this->_strKey, __S(1155));
    if (::System::String::op_Equality(stateValue, ::System::Prim<int32_t>::ToString(this->_index)))
    {
        (this->_wasActivated = true);
    }
    if (::System::String::op_Equality(stateValue, __S(468)))
    {
        (this->_wasActivated = false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyFlyingTile::SetSaveString() -> void {
    if ((this->_stringSet || (!this->_wasActivated)))
    {
        return;
    }
    (this->_stringSet = true);
    if ((!::System::String::IsNullOrEmpty(this->_strKey)))
    {
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_strKey, ::System::Prim<int32_t>::ToString((this->_index + 1)));
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyFlyingTile::UpdateIdle() -> void {
    if ((((this->_index == 0) || this->_wasActivated) && (this->_triggerField).Contains_Vector2(::ProjectZ::InGame::Map::MapManager::ObjLink->get_CenterPosition())))
    {
        (this->_activationCounter -= ::ProjectZ::Game1::DeltaTime);
        if (((this->_activationCounter < 0.0f) || this->_wasActivated))
        {
            (this->_wasActivated = true);
            this->_aiComponent->ChangeState(__S(1154), false);
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyFlyingTile::InitAscent() -> void {
    (this->_drawComponent->Layer = ::ProjectZ::InGame::Things::Values::LayerPlayer);
    (this->_shadowComponent->IsActive = true);
    (this->_damageField->IsActive = true);
    this->_animator->Play_s(this->_strFly);
    { auto __t1 = this->_objHole; if (__t1 != nullptr) { __t1->SetActive(true); } };
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyFlyingTile::UpdateAscent() -> void {
    this->PlaySound();
    (this->EntityPosition->Z += (0.25f * ::ProjectZ::Game1::TimeMultiplier));
    if ((this->EntityPosition->Z > 12.0f))
    {
        (this->EntityPosition->Z = 12.0f);
        this->SetSaveString();
        this->_aiComponent->ChangeState(__S(1018), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyFlyingTile::InitFlying() -> void {
    ::Microsoft::Xna::Framework::Vector2 velocity = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - ::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() - 4.0f)));
    if ((velocity != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
    {
        (velocity).Normalize();
    }
    (this->_body->VelocityTarget = (velocity * 1.5f));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyFlyingTile::UpdateFlying() -> void {
    this->PlaySound();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyFlyingTile::PlaySound() -> void {
    (this->_soundCounter -= ::ProjectZ::Game1::DeltaTime);
    if ((this->_soundCounter < 0.0f))
    {
        (this->_soundCounter += 135.0f);
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1156), true, 1.0f, 0.0f, false, 0.0f);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyFlyingTile::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    if (::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(96)))
    {
        return false;
    }
    if (!::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(885)))
    {
        return true;
    }
    if ((type == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact))
    {
        this->OnDeath(::Microsoft::Xna::Framework::Vector3((direction * 0.35f), 0.1f));
    }
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyFlyingTile::OnCollision(::ProjectZ::InGame::Things::Values_BodyCollision collision) -> void {
    if (!::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(885)))
    {
        return;
    }
    this->OnDeath(::Microsoft::Xna::Framework::Vector3(0.0f, 0.0f, 0.25f));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyFlyingTile::OnDeath(::Microsoft::Xna::Framework::Vector3 bodyVelocity) -> void {
    this->SetSaveString();
    this->SpawnRespawner();
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1157), true, 1.0f, 0.0f, false, 0.0f);
    int32_t rndMin = 50;
    int32_t rndMax = 75;
    float diff = 200.0f;
    ::Microsoft::Xna::Framework::Vector3 vector0 = (((::Microsoft::Xna::Framework::Vector3(-1.0f, -1.0f, 0.0f) * static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(rndMin, rndMax))) / diff) + bodyVelocity);
    ::Microsoft::Xna::Framework::Vector3 vector1 = (((::Microsoft::Xna::Framework::Vector3(-1.0f, 0.0f, 0.0f) * static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(rndMin, rndMax))) / diff) + bodyVelocity);
    ::Microsoft::Xna::Framework::Vector3 vector2 = (((::Microsoft::Xna::Framework::Vector3(1.0f, -1.0f, 0.0f) * static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(rndMin, rndMax))) / diff) + bodyVelocity);
    ::Microsoft::Xna::Framework::Vector3 vector3 = (((::Microsoft::Xna::Framework::Vector3(1.0f, 0.0f, 0.0f) * static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(rndMin, rndMax))) / diff) + bodyVelocity);
    ::ProjectZ::InGame::GameObjects::Things::ObjSmallStone* stone0 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSmallStone>())->__ctor(this->Map, (static_cast<int32_t>(this->EntityPosition->get_X()) - 2), (static_cast<int32_t>(this->EntityPosition->get_Y()) - 7), static_cast<int32_t>(this->EntityPosition->Z), vector0, true, 0);
    ::ProjectZ::InGame::GameObjects::Things::ObjSmallStone* stone1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSmallStone>())->__ctor(this->Map, (static_cast<int32_t>(this->EntityPosition->get_X()) - 2), (static_cast<int32_t>(this->EntityPosition->get_Y()) - 2), static_cast<int32_t>(this->EntityPosition->Z), vector1, true, 0);
    ::ProjectZ::InGame::GameObjects::Things::ObjSmallStone* stone2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSmallStone>())->__ctor(this->Map, (static_cast<int32_t>(this->EntityPosition->get_X()) + 3), (static_cast<int32_t>(this->EntityPosition->get_Y()) - 7), static_cast<int32_t>(this->EntityPosition->Z), vector2, false, 0);
    ::ProjectZ::InGame::GameObjects::Things::ObjSmallStone* stone3 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSmallStone>())->__ctor(this->Map, (static_cast<int32_t>(this->EntityPosition->get_X()) + 3), (static_cast<int32_t>(this->EntityPosition->get_Y()) - 2), static_cast<int32_t>(this->EntityPosition->Z), vector3, false, 0);
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(stone0));
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(stone1));
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(stone2));
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(stone3));
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyFlyingTile::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* originObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if (::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(96)))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    if (((hitType == ::ProjectZ::InGame::Things::HitType::MagicRod) || (hitType == ::ProjectZ::InGame::Things::HitType::MagicPowder)))
    {
        return this->_damageState->OnHit(originObject, direction, hitType, damage, pieceOfPower);
    }
    if ((this->_damageState->CurrentLives <= 0))
    {
        (this->_damageField->IsActive = false);
        (this->_hitComponent->IsActive = false);
        (this->_pushComponent->IsActive = false);
    }
    this->OnDeath(::Microsoft::Xna::Framework::Vector3((direction * 1.0f), 0.1f));
    return ::ProjectZ::InGame::Things::Values_HitCollision::Enemy;
}

// ---- EnemyPairoddProjectile.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPairoddProjectile::__ctor(::ProjectZ::InGame::Map::Map* map, ::Microsoft::Xna::Framework::Vector2 position, float speed) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyPairoddProjectile* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Damage);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f((position).X, (position).Y, 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-7, -7, 14, 14));
    (this->CanReset = true);
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1018, __t1, [__t1]() -> void { __t1->Reset(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Animator* animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1246), false);
    animator->Play_s(__S(96));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2::get_Zero());
    ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -2, -2, 4, 4, 8); (__t2->IgnoresZ = true); (__t2->IgnoreHoles = true); (__t2->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_f_f((position).X, (position).Y))); (__t2->CollisionTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(1048577)); (__t2->MoveCollision = ([&]() { auto __t3 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)1019, __t3, [__t3](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t3->OnCollision(__a0); }); }())); return __t2; }());
    ::Microsoft::Xna::Framework::Vector2 velocity = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - this->EntityPosition->get_Position());
    if ((velocity != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
    {
        (velocity).Normalize();
    }
    (body->VelocityTarget = (velocity * speed));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageCollider = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -3.0f, -3.0f, 0.0f, 6.0f, 6.0f, 4.0f, false);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(body->BodyBox, ([&]() { auto __t4 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)1020, __t4, [__t4](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t4->OnPush(__a0, __a1); }); }()))));
    ([&]() { auto __t5 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t6 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent* { auto __t7 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageCollider, ::ProjectZ::InGame::Things::HitType::Enemy, 4); (__t7->OnDamagedPlayer = ([&]() { auto __t8 = this; return ::System::Delegate<void()>::Method((intptr_t)1021, __t8, [__t8]() -> void { __t8->DamagedPlayer(); }); }())); return __t7; }()))); this->AddComponent(__t5, __t6); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent>())->__ctor(this->_sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPairoddProjectile::Reset() -> void {
    (this->_sprite->IsVisible = false);
    (this->_damageField->IsActive = false);
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPairoddProjectile::DamagedPlayer() -> void {
    this->Despawn();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPairoddProjectile::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType pushType) -> bool {
    this->Despawn();
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPairoddProjectile::OnCollision(::ProjectZ::InGame::Things::Values_BodyCollision collision) -> void {
    this->Despawn();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPairoddProjectile::Despawn() -> void {
    ::ProjectZ::InGame::GameObjects::Effects::ObjSparkingEffect* animation = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjSparkingEffect>())->__ctor(this->Map, static_cast<int32_t>(this->EntityPosition->get_X()), static_cast<int32_t>(this->EntityPosition->get_Y()), 0, 0);
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(animation));
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
}

// ---- EnemyRock.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyRock::__ctor(::ProjectZ::InGame::Map::Map* map, ::Microsoft::Xna::Framework::Vector2 position, ::Microsoft::Xna::Framework::Rectangle field) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyRock* {
    this->_liveTime = 125.0;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f((position).X, (position).Y, static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(8, 24))));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -40, 16, 48));
    (this->CanReset = true);
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1124, __t1, [__t1]() -> void { __t1->Reset(); }); }()));
    (this->_spawnPosition = this->EntityPosition->get_Position());
    ::ProjectZ::InGame::GameObjects::Base::Animator* animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1274), false);
    animator->Play_s(__S(96));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -5, -5, 10, 10, 8); (__t2->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(field)); (__t2->FieldLocked = false); (__t2->Gravity = -0.125f); (__t2->CollisionTypes = ::ProjectZ::InGame::Things::Values_CollisionTypes::None); return __t2; }()));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -3.0f, -3.0f, 0.0f, 6.0f, 6.0f, 8.0f, true);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -7.0f, -7.0f, 0.0f, 14.0f, 14.0f, 8.0f, true);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageBox, ::ProjectZ::InGame::Things::HitType::Enemy, 2)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(damageBox, ([&]() { auto __t3 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)1125, __t3, [__t3](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t3->OnPush(__a0, __a1); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableBox, ([&]() { auto __t4 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)1126, __t4, [__t4](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t4->OnHit(__a0, __a1, __a2, __a3, __a4); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)1127, __t5, [__t5]() -> void { __t5->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent>())->__ctor(this->_sprite, ::ProjectZ::InGame::Things::Values::LayerTop)));
    ([&]() { auto __t6 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index; auto __t7 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent* { auto __t8 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent>())->__ctor(this->_body, this->_sprite); (__t8->ShadowWidth = 10); (__t8->ShadowHeight = 6); return __t8; }())); this->AddComponent(__t6, __t7); }());
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow>())->__ctor_Map_GameObject_i_s(map, static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(924));
    this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyRock::Reset() -> void {
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyRock::Update() -> void {
    if (::ProjectZ::InGame::Map::MapManager::Camera->get_FieldScrolling())
    {
        return;
    }
    if ((this->EntityPosition->get_Y() > ((this->_spawnPosition).Y + 128.0f)))
    {
        (this->_liveTime -= static_cast<double>(::ProjectZ::Game1::DeltaTime));
        (this->_sprite->Color = (::Microsoft::Xna::Framework::Color::get_White() * (static_cast<float>(this->_liveTime) / 125.0f)));
        if ((this->_liveTime < 0.0))
        {
            this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
        }
    }
    if (this->_body->IsGrounded)
    {
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_Vector2_f(__S(841), true, this->EntityPosition->get_Position(), 256.0f);
        ((this->_body->Velocity).Z = (static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(150, 250)) / 100.0f));
        float length = (static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(75, 150)) / 150.0f);
        float direction = (static_cast<float>((-100 + ::ProjectZ::Game1::RandomNumber->Next(0, 200))) / 100.0f);
        (this->_body->VelocityTarget = (::Microsoft::Xna::Framework::Vector2(::System::MathF::Sin(direction), ::System::MathF::Cos(direction)) * length));
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyRock::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* originObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    return static_cast<::ProjectZ::InGame::Things::Values_HitCollision>(25);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyRock::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType hitType) -> bool {
    return true;
}

// ---- EnemyStalfosKnight.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyStalfosKnight::__ctor(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyStalfosKnight* {
    this->_attackRange = 50;
    this->_followRange = 65;
    this->_isActive = true;
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::StalfosKnight;
    this->_dropIndex = 4;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->SprEditorImage = ::ProjectZ::InGame::Graphics::Resources::SprEnemies);
    (this->EditorIconSource = ::Microsoft::Xna::Framework::Rectangle(168, 272, 18, 23));
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->ResetPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -16, 16, 16));
    (this->CanReset = true);
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1201, __t1, [__t1]() -> void { __t1->Reset(); }); }()));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1298), false));
    this->_animator->Play_s(__S(1131));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2(-8.0f, -16.0f));
    (this->_fieldRectangle = map->GetField_i_i(posX, posY));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -8, -16, 16, 16, 8); (__t2->MoveCollision = ([&]() { auto __t3 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)1202, __t3, [__t3](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t3->OnCollision(__a0); }); }())); (__t2->CollisionTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(1048593)); (__t2->AvoidTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(130)); (__t2->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(this->_fieldRectangle)); (__t2->Bounciness = 0.25f); (__t2->AbsorbPercentage = 0.75f); (__t2->Drag = 0.85f); return __t2; }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateIdle = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t4 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t4->Init = ([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)1203, __t5, [__t5]() -> void { __t5->InitIdle(); }); }())); return __t4; }());
    stateIdle->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)1204, __t6, [__t6]() -> void { __t6->EndIdle(); }); }()), 300, 500)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateWalk = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t7 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t7->Init = ([&]() { auto __t8 = this; return ::System::Delegate<void()>::Method((intptr_t)1205, __t8, [__t8]() -> void { __t8->InitWalking(); }); }())); return __t7; }());
    stateWalk->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(96), false);
            return;
        }), 550, 850)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateAttack = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t9 = this; return ::System::Delegate<void()>::Method((intptr_t)1206, __t9, [__t9]() -> void { __t9->StateAttack(); }); }()));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerUpdate>())->__ctor(([&]() { auto __t10 = this; return ::System::Delegate<void()>::Method((intptr_t)1207, __t10, [__t10]() -> void { __t10->UpdateDamageTick(); }); }()))));
    this->_aiComponent->States->Add(__S(96), stateIdle);
    this->_aiComponent->States->Add(__S(1049), stateWalk);
    this->_aiComponent->States->Add(__S(236), stateAttack);
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiFallState>())->__ctor(this->_aiComponent, this->_body, ([&]() { auto __t11 = this; return ::System::Delegate<void()>::Method((intptr_t)1208, __t11, [__t11]() -> void { __t11->OnHoleAbsorb(); }); }()), ([&]() { auto __t12 = this; return ::System::Delegate<void()>::Method((intptr_t)1209, __t12, [__t12]() -> void { __t12->OnAbsorbDeath(); }); }()), 600);
    (this->_damageState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState* { auto __t13 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, this->_aiComponent, this->_sprite, this->_lives, this->_dropIndex, true, true, 396); (__t13->OnDeath = ([&]() { auto __t14 = this; return ::System::Delegate<void(bool)>::Method((intptr_t)1210, __t14, [__t14](bool __a0) -> void { __t14->OnDeath(__a0); }); }())); (__t13->OnBurn = ([&]() { auto __t15 = this; return ::System::Delegate<void()>::Method((intptr_t)1211, __t15, [__t15]() -> void { __t15->OnBurn(); }); }())); return __t13; }()));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -3.0f, -8.0f, 0.0f, 6.0f, 6.0f, 4.0f, false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -3.0f, -12.0f, 0.0f, 6.0f, 8.0f, 8.0f, false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* pushableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -7.0f, -11.0f, 0.0f, 14.0f, 11.0f, 4.0f, false);
    ([&]() { auto __t16 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t17 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageBox, ::ProjectZ::InGame::Things::HitType::Enemy, 2))); this->AddComponent(__t16, __t17); }());
    ([&]() { auto __t18 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t19 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* { auto __t21 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableBox, ([&]() { auto __t20 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)1212, __t20, [__t20](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t20->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())); (__t21->ArrowMultiplier = true); (__t21->BombMultiplier = true); (__t21->BoomerangMultiplier = true); return __t21; }()))); this->AddComponent(__t18, __t19); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    ([&]() { auto __t22 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t23 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_pushComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(pushableBox, ([&]() { auto __t24 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)1213, __t24, [__t24](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t24->OnPush(__a0, __a1); }); }())))); this->AddComponent(__t22, __t23); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, this->_sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowCSpriteComponent>())->__ctor(this->_sprite)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t25 = this; return ::System::Delegate<void()>::Method((intptr_t)1214, __t25, [__t25]() -> void { __t25->Update(); }); }()))));
    (this->_sword = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Enemies::EnemyStalfosKnightSword>())->__ctor(this->Map, this));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyStalfosKnight::Reset() -> void {
    this->_sword->get_Animator()->Continue();
    (this->_sword->get_DamageField()->IsActive = true);
    (this->_sword->get_HitComponent()->IsActive = true);
    (this->_sword->get_PushComponent()->IsActive = true);
    (this->_attackRange = 50);
    (this->_followRange = 65);
    this->InitIdle();
    this->_animator->Continue();
    (this->_damageField->IsActive = true);
    (this->_hitComponent->IsActive = true);
    (this->_pushComponent->IsActive = true);
    this->_aiComponent->ChangeState(__S(96), false);
    this->_aiComponent->ChangeState(__S(96), false);
    (this->_damageState->CurrentLives = this->_lives);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyStalfosKnight::Update() -> void {
    if (::ProjectZ::InGame::Map::MapManager::ObjLink->IsPoking)
    {
        (this->_attackRange = 200);
        (this->_followRange = 200);
        this->_aiComponent->ChangeState(__S(236), false);
        (this->_statsResetTimer = 2000.0f);
    }
    if ((this->_statsResetTimer > 0.0f))
    {
        (this->_statsResetTimer -= ::ProjectZ::Game1::DeltaTime);
        if ((this->_statsResetTimer <= 0.0f))
        {
            (this->_statsResetTimer = 0.0f);
            (this->_attackRange = 50);
            (this->_followRange = 65);
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyStalfosKnight::OnBurn() -> void {
    this->_animator->Pause();
    this->_sword->get_Animator()->Pause();
    (this->_sword->get_DamageField()->IsActive = false);
    (this->_sword->get_HitComponent()->IsActive = false);
    (this->_sword->get_PushComponent()->IsActive = false);
    (this->_damageField->IsActive = false);
    (this->_hitComponent->IsActive = false);
    (this->_pushComponent->IsActive = false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyStalfosKnight::Init() -> void {
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_sword));
    (this->_direction = ::ProjectZ::Game1::RandomNumber->Next(0, 4));
    this->_aiComponent->ChangeState(((::ProjectZ::Game1::RandomNumber->Next(0, 2) == 0) ? __S(1049) : __S(96)), false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyStalfosKnight::UpdateDamageTick() -> void {
    (this->_sword->get_Sprite()->SpriteShader = this->_sprite->SpriteShader);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyStalfosKnight::InitIdle() -> void {
    this->_animator->Play_s(::System::String::Concat(__S(1132), ::System::ToStr(this->_direction)));
    this->_sword->get_Animator()->Play_s(::System::String::Concat(__S(1132), ::System::ToStr(this->_direction)));
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyStalfosKnight::EndIdle() -> void {
    ::Microsoft::Xna::Framework::Vector2 distance = (this->EntityPosition->get_Position() - ::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position());
    if (((this->_fieldRectangle).Contains(::ProjectZ::InGame::Map::MapManager::ObjLink->get_CenterPosition()) && ((distance).Length() < static_cast<float>(this->_attackRange))))
    {
        this->_aiComponent->ChangeState(__S(236), false);
    }
    else
    {
        this->_aiComponent->ChangeState(__S(1049), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyStalfosKnight::InitWalking() -> void {
    this->ChangeDirection();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyStalfosKnight::StateAttack() -> void {
    ::Microsoft::Xna::Framework::Vector2 direction = ((::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() + (::ProjectZ::InGame::GameObjects::Base::AnimationHelper::DirectionOffset->at(this->_direction) * 3.0f)) - this->EntityPosition->get_Position());
    if (((!(this->_fieldRectangle).Contains(::ProjectZ::InGame::Map::MapManager::ObjLink->get_CenterPosition())) || ((direction).Length() > static_cast<float>(this->_followRange))))
    {
        (this->_attackRange = 50);
        (this->_followRange = 65);
        this->_aiComponent->ChangeState(__S(96), false);
        return;
    }
    if ((direction != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
    {
        (direction).Normalize();
    }
    (this->_body->VelocityTarget = (direction * 0.55f));
    (this->_direction = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::GetDirection(direction, 3.926991f));
    this->_animator->Play_s(::System::String::Concat(__S(1044), ::System::ToStr(this->_direction)));
    this->_sword->get_Animator()->Play_s(::System::String::Concat(__S(1044), ::System::ToStr(this->_direction)));
    (this->_animator->SpeedMultiplier = 2.0f);
    (this->_sword->get_Animator()->SpeedMultiplier = 2.0f);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyStalfosKnight::ChangeDirection() -> void {
    (this->_direction = ::ProjectZ::Game1::RandomNumber->Next(0, 4));
    this->_animator->Play_s(::System::String::Concat(__S(1044), ::System::ToStr(this->_direction)));
    this->_sword->get_Animator()->Play_s(::System::String::Concat(__S(1044), ::System::ToStr(this->_direction)));
    (this->_body->VelocityTarget = (::ProjectZ::InGame::GameObjects::Base::AnimationHelper::DirectionOffset->at(this->_direction) * 0.5f));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyStalfosKnight::OnDeath(bool pieceOfPower) -> void {
    this->_damageState->BaseOnDeath(pieceOfPower);
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_sword));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyStalfosKnight::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    if ((type == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact))
    {
        (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3(((direction).X * 2.5f), ((direction).Y * 2.5f), (this->_body->Velocity).Z));
    }
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyStalfosKnight::OnCollision(::ProjectZ::InGame::Things::Values_BodyCollision direction) -> void {
    if (!::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(1049)))
    {
        return;
    }
    this->_aiComponent->ChangeState(__S(96), false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyStalfosKnight::OnHoleAbsorb() -> void {
    (this->_animator->SpeedMultiplier = 3.0f);
    this->_animator->Play_s(::System::String::Concat(__S(1044), ::System::ToStr(this->_direction)));
    (this->_sword->get_Animator()->SpeedMultiplier = 3.0f);
    this->_sword->get_Animator()->Play_s(::System::String::Concat(__S(1044), ::System::ToStr(this->_direction)));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyStalfosKnight::OnAbsorbDeath() -> void {
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_sword));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyStalfosKnight::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    ::ProjectZ::InGame::Things::Values_HitCollision hit = this->_damageState->OnHit(gameObject, direction, hitType, damage, pieceOfPower);
    if ((this->_damageState->CurrentLives <= 0))
    {
        (this->_damageField->IsActive = false);
        (this->_hitComponent->IsActive = false);
        (this->_pushComponent->IsActive = false);
    }
    return hit;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyStalfosKnight::get_Body() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* {
    return this->_body;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyStalfosKnight::get_Direction() -> int32_t {
    return this->_direction;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyStalfosKnight::get_AiState() -> ::System::String* {
    return this->_aiComponent->CurrentStateId;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyStalfosKnight::get_HittableBox() -> ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* {
    return this->_hitComponent->HittableBox;
}

void ::ProjectZ::InGame::GameObjects::Enemies::EnemyStalfosKnight::set_HittableBox(::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* value) {
    (this->_hitComponent->HittableBox = value);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyStalfosKnight::get_IsActive() -> bool {
    return this->_isActive;
}

void ::ProjectZ::InGame::GameObjects::Enemies::EnemyStalfosKnight::set_IsActive(bool value) {
    (this->_isActive = value);
    this->_sword->set_IsActive(value);
}

// ---- MBossGrimCreeperFly.cs
auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossGrimCreeperFly::__ctor(::ProjectZ::InGame::Map::Map* map, ::ProjectZ::InGame::GameObjects::MidBoss::MBossGrimCreeper* owner, ::Microsoft::Xna::Framework::Vector2 position, ::Microsoft::Xna::Framework::Vector2 targetPosition) -> ::ProjectZ::InGame::GameObjects::MidBoss::MBossGrimCreeperFly* {
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::GrimCreeperFly;
    this->_dropIndex = 0;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f((position).X, (position).Y, 28.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -42, 16, 42));
    (this->_owner = owner);
    (this->_roomCenter = this->Map->GetRoomCenter((targetPosition).X, ((targetPosition).Y - 43.0f)));
    (this->_targetPosition = targetPosition);
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(2439), false));
    this->_animator->Play_s(__S(96));
    for (::ProjectZ::InGame::GameObjects::Base::Frame* frame : ::System::iter(*(this->_animator->get_CurrentAnimation()->Frames)))
    {
        (this->_animationLength += frame->get_FrameTime());
    }
    (this->_sprite = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition); (__t1->Color = ::Microsoft::Xna::Framework::Color::get_Transparent()); return __t1; }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animatorComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -6, -12, 12, 12, 8); (__t2->FieldRectangle = this->_owner->get_Body()->FieldRectangle); (__t2->FieldLocked = false); (__t2->IgnoresZ = true); (__t2->IgnoreHoles = true); (__t2->Bounciness = 0.25f); (__t2->Gravity = -0.175f); (__t2->CollisionTypes = ::ProjectZ::InGame::Things::Values_CollisionTypes::None); return __t2; }()));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateSpawn = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t3 = this; return ::System::Delegate<void()>::Method((intptr_t)1842, __t3, [__t3]() -> void { __t3->UpdateSpawn(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateIdle = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateAttack = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t5 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)1843, __t4, [__t4]() -> void { __t4->UpdateAttacking(); }); }())); (__t5->Init = ([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)1844, __t6, [__t6]() -> void { __t6->InitAttack(); }); }())); return __t5; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateFadeout = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t8 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t7 = this; return ::System::Delegate<void()>::Method((intptr_t)1845, __t7, [__t7]() -> void { __t7->UpdateFadeout(); }); }())); (__t8->Init = ([&]() { auto __t9 = this; return ::System::Delegate<void()>::Method((intptr_t)1846, __t9, [__t9]() -> void { __t9->InitFadeout(); }); }())); return __t8; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateCircling = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t10 = this; return ::System::Delegate<void()>::Method((intptr_t)1847, __t10, [__t10]() -> void { __t10->UpdateCircling(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateLeave = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t11 = this; return ::System::Delegate<void()>::Method((intptr_t)1848, __t11, [__t11]() -> void { __t11->UpdateLeave(); }); }()));
    this->_aiComponent->States->Add(__S(752), stateSpawn);
    this->_aiComponent->States->Add(__S(96), stateIdle);
    this->_aiComponent->States->Add(__S(236), stateAttack);
    this->_aiComponent->States->Add(__S(2440), stateFadeout);
    this->_aiComponent->States->Add(__S(1318), stateCircling);
    this->_aiComponent->States->Add(__S(733), stateLeave);
    this->_aiComponent->ChangeState(__S(752), false);
    (this->_damageState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState* { auto __t12 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, this->_aiComponent, this->_sprite, this->_lives, this->_dropIndex, true, true, 396); (__t12->OnBurn = ([&]() { auto __t13 = this; return ::System::Delegate<void()>::Method((intptr_t)1849, __t13, [__t13]() -> void { __t13->OnBurn(); }); }())); (__t12->SpawnPowerups = false); return __t12; }()));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -5.0f, -12.0f, 0.0f, 10.0f, 10.0f, 8.0f, true);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -7.0f, -14.0f, 0.0f, 14.0f, 14.0f, 8.0f, true);
    ([&]() { auto __t14 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t15 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent* { auto __t16 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageBox, ::ProjectZ::InGame::Things::HitType::Enemy, 2); (__t16->IsActive = false); (__t16->OnDamagedPlayer = ([&]() { auto __t17 = this; return ::System::Delegate<void()>::Method((intptr_t)1850, __t17, [__t17]() -> void { __t17->OnDamagedPlayer(); }); }())); return __t16; }()))); this->AddComponent(__t14, __t15); }());
    ([&]() { auto __t18 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t19 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hittableComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* { auto __t21 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableBox, ([&]() { auto __t20 = this->_damageState; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)514, __t20, [__t20](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t20->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())); (__t21->IsActive = false); return __t21; }()))); this->AddComponent(__t18, __t19); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animatorComponent));
    ([&]() { auto __t22 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index; auto __t23 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent* { auto __t24 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, this->_sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer); (__t24->WaterOutline = false); return __t24; }())); this->AddComponent(__t22, __t23); }());
    ([&]() { auto __t25 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index; auto __t26 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_shadowComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent* { auto __t27 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent>())->__ctor(this->_body, this->_sprite); (__t27->Transparency = 0.0f); return __t27; }()))); this->AddComponent(__t25, __t26); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t28 = this; return ::System::Delegate<void()>::Method((intptr_t)1851, __t28, [__t28]() -> void { __t28->Update(); }); }()))));
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow>())->__ctor_Map_GameObject_i_s(map, static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(924));
    this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossGrimCreeperFly::Update() -> void {
    this->_animator->SetFrame(0);
    this->_animator->SetTime(::System::fmod_(::ProjectZ::Game1::TotalGameTime, static_cast<double>(this->_animationLength)));
    this->_animator->Update();
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossGrimCreeperFly::OnDamagedPlayer() -> void {
    if ((static_cast<::System::Object*>(this->_owner) != static_cast<::System::Object*>(nullptr)))
    {
        (this->_owner->DealtDamage = true);
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossGrimCreeperFly::StartSequenceMode() -> void {
    (this->EntityPosition->Z = 0.0f);
    (this->_centerPosition = this->EntityPosition->get_Position());
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_sprite->Color = ::Microsoft::Xna::Framework::Color::get_White());
    this->_aiComponent->ChangeState(__S(1318), false);
    (this->_circlingOffset = (static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(0, 20)) / 5.0f));
    (this->_circleSpeed = static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(100, 125)));
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossGrimCreeperFly::ToLeave() -> void {
    this->_aiComponent->ChangeState(__S(733), false);
    (this->_leaveStart = this->EntityPosition->get_Position());
    (this->_leaveEnd = this->_targetPosition);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossGrimCreeperFly::FightInit() -> void {
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(2441), true, 1.0f, 0.0f, false, 0.0f);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossGrimCreeperFly::OnBurn() -> void {
    (this->_body->IgnoresZ = false);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossGrimCreeperFly::UpdateSpawn() -> void {
    this->UpdateFading(false);
    ::Microsoft::Xna::Framework::Vector2 direction = (this->_targetPosition - this->EntityPosition->get_Position());
    if (((direction).Length() > (1.0f * ::ProjectZ::Game1::TimeMultiplier)))
    {
        (direction).Normalize();
        (this->_body->VelocityTarget = (direction * 1.0f));
    }
    else
    {
        (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
        this->EntityPosition->Set_Vector2(this->_targetPosition);
        this->_aiComponent->ChangeState(__S(96), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossGrimCreeperFly::UpdateLeave() -> void {
    (this->_leaveCounter += ::ProjectZ::Game1::DeltaTime);
    float percentage = (1.0f - ::System::MathF::Cos((((this->_leaveCounter / 1000.0f) * 3.1415927f) / 2.0f)));
    ::Microsoft::Xna::Framework::Vector2 newPosition = ::Microsoft::Xna::Framework::Vector2::Lerp(this->_leaveStart, this->_leaveEnd, percentage);
    this->EntityPosition->Set_Vector2(newPosition);
    float transparency = ::System::Math::Clamp(((1000.0f - this->_leaveCounter) / 100.0f), 0.0f, 1.0f);
    (this->_sprite->Color = (::Microsoft::Xna::Framework::Color::get_White() * transparency));
    if ((percentage > 1.0f))
    {
        this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossGrimCreeperFly::UpdateCircling() -> void {
    ::Microsoft::Xna::Framework::Vector2 newPosition = (this->_centerPosition + ::Microsoft::Xna::Framework::Vector2((::System::MathF::Sin(((static_cast<float>(::ProjectZ::Game1::TotalGameTime) / this->_circleSpeed) + this->_circlingOffset)) * 1.0f), (::System::MathF::Sin((((static_cast<float>(::ProjectZ::Game1::TotalGameTime) / this->_circleSpeed) + 1.0f) + this->_circlingOffset)) * 2.0f)));
    this->EntityPosition->Set_Vector2(newPosition);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossGrimCreeperFly::StartAttack() -> void {
    this->_aiComponent->ChangeState(__S(236), false);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossGrimCreeperFly::IsAlive() -> bool {
    return (this->_damageState->CurrentLives > 0);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossGrimCreeperFly::InitAttack() -> void {
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(2441), true, 1.0f, 0.0f, false, 0.0f);
    (this->_damageField->IsActive = true);
    (this->_hittableComponent->IsActive = true);
    ::Microsoft::Xna::Framework::Vector2 direction = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - ::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() - 12.0f)));
    if ((direction != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
    {
        (direction).Normalize();
        (this->_body->VelocityTarget = (direction * 2.0f));
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossGrimCreeperFly::UpdateAttacking() -> void {
    if ((this->EntityPosition->Z > 12.0f))
    {
        (this->EntityPosition->Z -= (0.5f * ::ProjectZ::Game1::TimeMultiplier));
    }
    ::Microsoft::Xna::Framework::Vector2 direction = (this->_roomCenter - ::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() - this->EntityPosition->Z)));
    if (((direction).Length() > 120.0f))
    {
        this->_aiComponent->ChangeState(__S(2440), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossGrimCreeperFly::InitFadeout() -> void {
    (this->_fadeCounter = 0.0f);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossGrimCreeperFly::UpdateFadeout() -> void {
    if (this->UpdateFading(true))
    {
        this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossGrimCreeperFly::UpdateFading(bool fadeOut) -> bool {
    (this->_fadeCounter += ::ProjectZ::Game1::DeltaTime);
    if ((this->_fadeCounter > 100.0f))
    {
        (this->_fadeCounter = 100.0f);
    }
    float transparency = (this->_fadeCounter / 100.0f);
    if (fadeOut)
    {
        (transparency = (1.0f - transparency));
    }
    (this->_sprite->Color = (::Microsoft::Xna::Framework::Color::get_White() * transparency));
    (this->_shadowComponent->Transparency = transparency);
    return (this->_fadeCounter == 100.0f);
}

// ---- ObjBowWowSmall.cs
auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBowWowSmall::__ctor_0() -> ::ProjectZ::InGame::GameObjects::NPCs::ObjBowWowSmall* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(2554));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBowWowSmall::__ctor_Map_i_i_s(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* name) -> ::ProjectZ::InGame::GameObjects::NPCs::ObjBowWowSmall* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -16, 16, 16));
    (this->_name = name);
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -5, -8, 10, 8, 8); (__t1->MoveCollision = ([&]() { auto __t2 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)2038, __t2, [__t2](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t2->OnCollision(__a0); }); }())); (__t1->CollisionTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(129)); (__t1->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_i_i(posX, posY))); (__t1->Gravity = -0.15f); return __t1; }()));
    this->OnKeyChange();
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(2555), false));
    this->_animator->Play_s(::System::String::Concat(::System::String::Concat(__S(1044), this->_traded), __S(7)));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition);
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, sprite, ::Microsoft::Xna::Framework::Vector2::get_Zero());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateIdle = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateIdle->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(1049), false);
            return;
        }), 500, 1500)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateWalking = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t4 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t3 = this; return ::System::Delegate<void()>::Method((intptr_t)2039, __t3, [__t3]() -> void { __t3->UpdateWalking(); }); }())); (__t4->Init = ([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)2040, __t5, [__t5]() -> void { __t5->InitWalk(); }); }())); return __t4; }());
    stateWalking->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)2041, __t6, [__t6]() -> void { __t6->ToIdle(); }); }()), 750, 1500)));
    stateWalking->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((this->_changeDirectionSwitch = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerSwitch>())->__ctor(250))));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->States->Add(__S(96), stateIdle);
    this->_aiComponent->States->Add(__S(1049), stateWalking);
    this->_aiComponent->ChangeState(((::ProjectZ::Game1::RandomNumber->Next(0, 10) < 5) ? __S(96) : __S(1049)), false);
    if ((!::System::String::IsNullOrEmpty(this->_name)))
    {
        ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* interactionBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, -8.0f, -16.0f, 16.0f, 16.0f, 8.0f);
        this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::InteractComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::InteractComponent>())->__ctor(interactionBox, ([&]() { auto __t7 = this; return ::System::Delegate<bool()>::Method((intptr_t)2042, __t7, [__t7]() -> bool { return __t7->Interact(); }); }()))));
    }
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BoxCollisionComponent>())->__ctor(this->_body->BodyBox, static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(262145))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowCSpriteComponent>())->__ctor(sprite)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(this->_body->BodyBox, ([&]() { auto __t8 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)2043, __t8, [__t8](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t8->OnPush(__a0, __a1); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(this->_body->BodyBox, ([&]() { auto __t9 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)2044, __t9, [__t9](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t9->OnHit(__a0, __a1, __a2, __a3, __a4); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent>())->__ctor_KeyChangeTemplate(([&]() { auto __t10 = this; return ::System::Delegate<void()>::Method((intptr_t)2045, __t10, [__t10]() -> void { __t10->OnKeyChange(); }); }()))));
    ::System::String* endingstate = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s_s(__S(2556), __S(7));
    if (((!map->IsOverworld) && !::System::String::op_Equality(endingstate, __S(73))))
    {
        (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow>())->__ctor_Map_GameObject_i_s(map, static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(924));
    }
    return this;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBowWowSmall::OnKeyChange() -> void {
    (this->_traded = ((::System::String::op_Equality(this->_name, __S(2557)) && ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(__S(496)), __S(73))) ? __S(2558) : __S(0)));
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBowWowSmall::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    ((this->_body->Velocity).X += (direction).X);
    ((this->_body->Velocity).Y += (direction).Y);
    return ::ProjectZ::InGame::Things::Values_HitCollision::Blocking;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBowWowSmall::ToIdle() -> void {
    this->_aiComponent->ChangeState(__S(96), false);
    ((this->_body->VelocityTarget).X = 0.0f);
    ((this->_body->VelocityTarget).Y = 0.0f);
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBowWowSmall::InitWalk() -> void {
    float rotation = (static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(0, 628)) / 100.0f);
    (this->_body->VelocityTarget = ((::Microsoft::Xna::Framework::Vector2(static_cast<float>(::System::Math::Sin(static_cast<double>(rotation))), static_cast<float>(::System::Math::Cos(static_cast<double>(rotation)))) * static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(25, 40))) / 50.0f));
    (this->_direction = (((this->_body->VelocityTarget).X < 0.0f) ? 0 : 1));
    this->_animator->Play_s(::System::String::Concat(::System::String::Concat(__S(1044), this->_traded), ::System::ToStr(this->_direction)));
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBowWowSmall::UpdateWalking() -> void {
    if (this->_body->IsGrounded)
    {
        ((this->_body->Velocity).Z = 0.85f);
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBowWowSmall::OnCollision(::ProjectZ::InGame::Things::Values_BodyCollision moveCollision) -> void {
    if (::System::Obj_HasFlag(moveCollision, ::ProjectZ::InGame::Things::Values_BodyCollision::Horizontal))
    {
        if ((!this->_changeDirectionSwitch->State))
        {
            return;
        }
        this->_changeDirectionSwitch->Reset();
        ((this->_body->VelocityTarget).X = ((-(this->_body->VelocityTarget).X) * 0.5f));
        (this->_direction = ((this->_direction + 1) % 2));
        this->_animator->Play_s(::System::String::Concat(::System::String::Concat(__S(1044), this->_traded), ::System::ToStr(this->_direction)));
    }
    else
    {
        if (::System::Obj_HasFlag(moveCollision, ::ProjectZ::InGame::Things::Values_BodyCollision::Vertical))
        {
            ((this->_body->VelocityTarget).Y = ((-(this->_body->VelocityTarget).Y) * 0.5f));
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBowWowSmall::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    (this->_body->Velocity = (::Microsoft::Xna::Framework::Vector3((direction).X, (direction).Y, 0.0f) * 0.65f));
    if (::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(1049)))
    {
        return false;
    }
    this->_aiComponent->ChangeState(__S(1049), false);
    float offsetAngle = ::Microsoft::Xna::Framework::MathHelper::ToRadians(static_cast<float>((::ProjectZ::Game1::RandomNumber->Next(45, 85) * ((this->_direction * 2) - 1))));
    ::Microsoft::Xna::Framework::Vector2 newDirection = (::Microsoft::Xna::Framework::Vector2((((direction).X * static_cast<float>(::System::Math::Cos(static_cast<double>(offsetAngle)))) - ((direction).Y * static_cast<float>(::System::Math::Sin(static_cast<double>(offsetAngle))))), (((direction).X * static_cast<float>(::System::Math::Sin(static_cast<double>(offsetAngle)))) + ((direction).Y * static_cast<float>(::System::Math::Cos(static_cast<double>(offsetAngle)))))) * 0.5f);
    (this->_body->VelocityTarget = newDirection);
    (this->_direction = (((this->_body->VelocityTarget).X < 0.0f) ? 0 : 1));
    this->_animator->Play_s(::System::String::Concat(::System::String::Concat(__S(1044), this->_traded), ::System::ToStr(this->_direction)));
    return true;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBowWowSmall::Interact() -> bool {
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(2559), true, 1.0f, 0.0f, false, 0.0f);
    ::ProjectZ::Game1::GameManager->StartDialogPath(this->_name);
    return true;
}

// ---- ObjLinkFishing.cs
auto ::ProjectZ::InGame::GameObjects::NPCs::ObjLinkFishing::__ctor(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::NPCs::ObjLinkFishing* {
    this->_hookSource = ::Microsoft::Xna::Framework::Rectangle(384, 210, 16, 13);
    this->_hookSourceHooked = ::Microsoft::Xna::Framework::Rectangle(389, 211, 8, 8);
    this->_hookStartPosition = ::Microsoft::Xna::Framework::Vector2(117.0f, 40.0f);
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->SprEditorImage = ::ProjectZ::InGame::Graphics::Resources::SprLink);
    (this->EditorIconSource = ::Microsoft::Xna::Framework::Rectangle(313, 133, 25, 16));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(2653), false));
    this->_animator->Play_s(__S(96));
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -16, 16, 16));
    (::ProjectZ::InGame::GameObjects::NPCs::ObjLinkFishing::HookedFish = static_cast<::ProjectZ::InGame::GameObjects::NPCs::ObjFish*>(nullptr));
    (::ProjectZ::InGame::GameObjects::NPCs::ObjLinkFishing::HookPosition = this->_hookStartPosition);
    (::ProjectZ::InGame::GameObjects::NPCs::ObjLinkFishing::HasFish = false);
    ::ProjectZ::Game1::GameManager->SaveManager->SetString(__S(2654), __S(2598));
    ::ProjectZ::Game1::GameManager->SaveManager->SetString(__S(2655), __S(7));
    (map->CameraTarget = ::System::Nullable<::Microsoft::Xna::Framework::Vector2>((::Microsoft::Xna::Framework::Vector2)(::Microsoft::Xna::Framework::Vector2(80.0f, 64.0f))));
    (::ProjectZ::InGame::Map::MapManager::ObjLink->NextMapPositionStart = map->CameraTarget);
    (::ProjectZ::InGame::Map::MapManager::ObjLink->NextMapPositionEnd = map->CameraTarget);
    (::ProjectZ::InGame::Map::MapManager::ObjLink->TransitionInWalking = false);
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2(-18.0f, -16.0f));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)2141, __t1, [__t1]() -> void { __t1->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent>())->__ctor_DrawTemplate_i_CPosition(([&]() { auto __t2 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)2142, __t2, [__t2](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t2->Draw(__a0); }); }()), ::ProjectZ::InGame::Things::Values::LayerPlayer, this->EntityPosition)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent>())->__ctor_KeyChangeTemplate(([&]() { auto __t3 = this; return ::System::Delegate<void()>::Method((intptr_t)2143, __t3, [__t3]() -> void { __t3->KeyChanged(); }); }()))));
    ::ProjectZ::InGame::GameObjects::NPCs::ObjMarin* marin = ::ProjectZ::InGame::Map::MapManager::ObjLink->GetMarin();
    if ((static_cast<::System::Object*>(marin) != static_cast<::System::Object*>(nullptr)))
    {
        marin->set_IsVisible(false);
    }
    return this;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjLinkFishing::Update() -> void {
    (::ProjectZ::InGame::Map::MapManager::ObjLink->UpdatePlayer = false);
    ::ProjectZ::InGame::Map::MapManager::ObjLink->set_IsVisible(false);
    ::Microsoft::Xna::Framework::Vector2 direction = (::Microsoft::Xna::Framework::Vector2(122.0f, 38.0f) - ::ProjectZ::InGame::GameObjects::NPCs::ObjLinkFishing::HookPosition);
    if ((!this->_isFishing))
    {
        if (::ProjectZ::InGame::Controls::ControlHandler::ButtonPressed(::ProjectZ::InGame::Controls::ControlHandler::ConfirmButton, false))
        {
            this->_animator->Play_s(__S(1235));
        }
        if (((this->_animator->IsPlaying && ::System::String::op_Equality(this->_animator->get_CurrentAnimation()->Id, __S(1235))) && (this->_animator->get_CurrentFrameIndex() <= 5)))
        {
            (::ProjectZ::InGame::GameObjects::NPCs::ObjLinkFishing::HookPosition = ((this->EntityPosition->get_Position() + ::Microsoft::Xna::Framework::Vector2(-18.0f, -16.0f)) + ::Microsoft::Xna::Framework::Vector2(static_cast<float>((this->_animator->CollisionRectangle).X), static_cast<float>((this->_animator->CollisionRectangle).Y))));
        }
        if ((this->_animator->get_CurrentFrameIndex() == 5))
        {
            ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1040), true, 1.0f, 0.0f, false, 0.0f);
            (this->_hookVelocity = ::Microsoft::Xna::Framework::Vector2(-2.0f, -1.0f));
            (this->_isFishing = true);
            (::ProjectZ::InGame::GameObjects::NPCs::ObjLinkFishing::HasFish = false);
        }
    }
    if (this->_isFishing)
    {
        if ((!this->_pulledOut))
        {
            if ((!this->_animator->IsPlaying))
            {
                this->_animator->Play_s(((static_cast<::System::Object*>(::ProjectZ::InGame::GameObjects::NPCs::ObjLinkFishing::HookedFish) == static_cast<::System::Object*>(nullptr)) ? __S(96) : __S(2656)));
            }
            if ((::ProjectZ::InGame::Controls::ControlHandler::ButtonPressed(::ProjectZ::InGame::Controls::ControlHandler::ConfirmButton, false) && this->_wasInWater))
            {
                this->_animator->Play_s(((static_cast<::System::Object*>(::ProjectZ::InGame::GameObjects::NPCs::ObjLinkFishing::HookedFish) == static_cast<::System::Object*>(nullptr)) ? __S(2657) : __S(2658)));
                if (((!(::ProjectZ::InGame::GameObjects::NPCs::ObjLinkFishing::HasFish && (static_cast<::System::Object*>(::ProjectZ::InGame::GameObjects::NPCs::ObjLinkFishing::HookedFish) == static_cast<::System::Object*>(nullptr)))) && ((direction).Length() <= 4.0f)))
                {
                    this->PulledInHook();
                    return;
                }
                if ((direction != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
                {
                    (direction).Normalize();
                }
                (this->_hookVelocity = (direction * 2.0f));
            }
        }
        if (this->_pulledOut)
        {
            if ((!this->_animator->IsPlaying))
            {
                ::ProjectZ::Game1::GameManager->StartDialogPath(::ProjectZ::InGame::GameObjects::NPCs::ObjLinkFishing::HookedFish->DialogName);
                this->ResetFishing();
                this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(::ProjectZ::InGame::GameObjects::NPCs::ObjLinkFishing::HookedFish));
                (::ProjectZ::InGame::GameObjects::NPCs::ObjLinkFishing::HookedFish = static_cast<::ProjectZ::InGame::GameObjects::NPCs::ObjFish*>(nullptr));
            }
        }
        else
        {
            if ((static_cast<::System::Object*>(::ProjectZ::InGame::GameObjects::NPCs::ObjLinkFishing::HookedFish) == static_cast<::System::Object*>(nullptr)))
            {
                ::Microsoft::Xna::Framework::Vector2 moveVec = ::ProjectZ::InGame::Controls::ControlHandler::GetMoveVector2();
                int32_t moveDir = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::GetDirection(moveVec, 3.926991f);
                if ((((::ProjectZ::InGame::GameObjects::NPCs::ObjLinkFishing::HookPosition).Y >= 40.0f) && ::ProjectZ::InGame::Controls::ControlHandler::ButtonPressed(::ProjectZ::InGame::Controls::CButtons::Right, false)))
                {
                    this->_animator->Play_s(__S(2659));
                    (this->_hookVelocity = ::Microsoft::Xna::Framework::Vector2(0.0f, -2.0f));
                }
                if (((::ProjectZ::InGame::GameObjects::NPCs::ObjLinkFishing::HookPosition).Y < 32.0f))
                {
                    (this->_hookVelocity *= static_cast<float>(::System::Math::Pow(0.99, static_cast<double>(::ProjectZ::Game1::TimeMultiplier))));
                    ((this->_hookVelocity).Y += (0.035f * ::ProjectZ::Game1::TimeMultiplier));
                    if (((moveDir == 2) && ((this->_hookVelocity).X < 0.0f)))
                    {
                        ((this->_hookVelocity).X += (0.05f * ::ProjectZ::Game1::TimeMultiplier));
                    }
                }
                else
                {
                    (this->_hookVelocity *= static_cast<float>(::System::Math::Pow(0.75, static_cast<double>(::ProjectZ::Game1::TimeMultiplier))));
                    ((this->_hookVelocity).Y += (0.05f * ::ProjectZ::Game1::TimeMultiplier));
                    if ((!this->_wasInWater))
                    {
                        (this->_wasInWater = true);
                        ::ProjectZ::InGame::GameObjects::Effects::ObjAnimator* splashAnimator = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_i_i_s_s_b(this->Map, 0, 0, 0, 36, 0, __S(693), __S(96), true);
                        splashAnimator->EntityPosition->Set_Vector2(::Microsoft::Xna::Framework::Vector2(((::ProjectZ::InGame::GameObjects::NPCs::ObjLinkFishing::HookPosition).X + 2.0f), 0.0f));
                        this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(splashAnimator));
                    }
                }
                (::ProjectZ::InGame::GameObjects::NPCs::ObjLinkFishing::HookPosition += (this->_hookVelocity * ::ProjectZ::Game1::TimeMultiplier));
                if (((::ProjectZ::InGame::GameObjects::NPCs::ObjLinkFishing::HookPosition).Y > 110.0f))
                {
                    ((::ProjectZ::InGame::GameObjects::NPCs::ObjLinkFishing::HookPosition).Y = 110.0f);
                    ((this->_hookVelocity).Y = 0.0f);
                }
                ::ProjectZ::Base::Box interactBox = ::ProjectZ::Base::Box(((::ProjectZ::InGame::GameObjects::NPCs::ObjLinkFishing::HookPosition).X - 8.0f), ((::ProjectZ::InGame::GameObjects::NPCs::ObjLinkFishing::HookPosition).Y - 1.0f), 0.0f, 22.0f, 6.0f, 8.0f);
                this->Map->Objects->InteractWithObject(interactBox);
            }
            else
            {
                float pullStrength = ((::ProjectZ::InGame::GameObjects::NPCs::ObjLinkFishing::HookedFish->Type == 0) ? ::ProjectZ::InGame::Things::GameMath::GetRandomFloat(0.1f, 0.2f) : ::ProjectZ::InGame::Things::GameMath::GetRandomFloat(0.06f, 0.2f));
                (pullStrength = static_cast<float>(::System::Math::Round(static_cast<double>(pullStrength), 3)));
                ((::ProjectZ::InGame::GameObjects::NPCs::ObjLinkFishing::HookedFish->get_Body()->Velocity).X += ((this->_hookVelocity).X * pullStrength));
                ((::ProjectZ::InGame::GameObjects::NPCs::ObjLinkFishing::HookedFish->get_Body()->Velocity).Y += ((this->_hookVelocity).Y * pullStrength));
                (this->_hookVelocity = ::Microsoft::Xna::Framework::Vector2::get_Zero());
                if ((::ProjectZ::InGame::GameObjects::NPCs::ObjLinkFishing::HookedFish->EntityPosition->get_X() <= -8.0f))
                {
                    (::ProjectZ::InGame::GameObjects::NPCs::ObjLinkFishing::HasFish = false);
                    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(::ProjectZ::InGame::GameObjects::NPCs::ObjLinkFishing::HookedFish));
                    (::ProjectZ::InGame::GameObjects::NPCs::ObjLinkFishing::HookedFish = static_cast<::ProjectZ::InGame::GameObjects::NPCs::ObjFish*>(nullptr));
                    this->LoosedFish();
                }
            }
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjLinkFishing::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    this->_sprite->Draw(spriteBatch);
    ::Microsoft::Xna::Framework::Graphics::Texture2D* texture = this->_sprite->SprTexture;
    ::Microsoft::Xna::Framework::Color cloakColor = ::ProjectZ::Game1::GameManager->get_CloakColor();
    (this->_sprite->Color = (cloakColor * ::ProjectZ::InGame::Map::MapManager::ObjLink->SpriteTransparency));
    (this->_sprite->SprTexture = ::ProjectZ::InGame::Graphics::Resources::SprLinkCloak);
    this->_sprite->Draw(spriteBatch);
    (this->_sprite->Color = (::Microsoft::Xna::Framework::Color::get_White() * ::ProjectZ::InGame::Map::MapManager::ObjLink->SpriteTransparency));
    (this->_sprite->SprTexture = texture);
    if (this->_pulledOut)
    {
        return;
    }
    ::Microsoft::Xna::Framework::Rectangle source = this->_hookSource;
    if (((this->_hookVelocity).Y >= 0.0f))
    {
        ((source).Y += 16);
    }
    else
    {
        if ((this->_isFishing && ((::ProjectZ::InGame::GameObjects::NPCs::ObjLinkFishing::HookPosition).Y >= 28.0f)))
        {
            ((source).X += (16 * ((::System::fmod_(::ProjectZ::Game1::TotalGameTime, 200.0) < 100.0) ? 1 : 0)));
        }
    }
    if ((static_cast<::System::Object*>(::ProjectZ::InGame::GameObjects::NPCs::ObjLinkFishing::HookedFish) == static_cast<::System::Object*>(nullptr)))
    {
        spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprLink, (::ProjectZ::InGame::GameObjects::NPCs::ObjLinkFishing::HookPosition - ::Microsoft::Xna::Framework::Vector2(9.0f, 6.0f)), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(source)), ::Microsoft::Xna::Framework::Color::get_White());
    }
    else
    {
        spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprLink, (::ProjectZ::InGame::GameObjects::NPCs::ObjLinkFishing::HookPosition - ::Microsoft::Xna::Framework::Vector2(4.0f, 6.0f)), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(this->_hookSourceHooked)), ::Microsoft::Xna::Framework::Color::get_White());
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjLinkFishing::PulledInHook() -> void {
    if ((static_cast<::System::Object*>(::ProjectZ::InGame::GameObjects::NPCs::ObjLinkFishing::HookedFish) != static_cast<::System::Object*>(nullptr)))
    {
        this->_animator->Play_s(__S(2660));
        (this->_pulledOut = true);
        this->IncrementFishCount();
        ::ProjectZ::InGame::GameObjects::NPCs::ObjLinkFishing::HookedFish->ToJump();
    }
    else
    {
        this->ResetFishing();
        ::ProjectZ::Game1::GameManager->StartDialogPath(__S(2661));
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjLinkFishing::LoosedFish() -> void {
    this->ResetFishing();
    this->IncrementFishCount();
    ::ProjectZ::Game1::GameManager->StartDialogPath(__S(2662));
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjLinkFishing::ResetFishing() -> void {
    (this->_pulledOut = false);
    (this->_wasInWater = false);
    (this->_isFishing = false);
    (::ProjectZ::InGame::GameObjects::NPCs::ObjLinkFishing::HookPosition = this->_hookStartPosition);
    this->_animator->Play_s(__S(96));
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjLinkFishing::IncrementFishCount() -> void {
    (this->_fishCount++);
    if ((this->_fishCount >= 5))
    {
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(__S(2655), __S(73));
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjLinkFishing::KeyChanged() -> void {
    if ((this->_isTransitioning || !::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(__S(2654)), __S(2600))))
    {
        return;
    }
    (this->_isTransitioning = true);
    (::ProjectZ::InGame::Map::MapManager::ObjLink->MapTransitionStart = ::System::Nullable<::Microsoft::Xna::Framework::Vector2>((::Microsoft::Xna::Framework::Vector2)(::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position())));
    (::ProjectZ::InGame::Map::MapManager::ObjLink->MapTransitionEnd = ::System::Nullable<::Microsoft::Xna::Framework::Vector2>((::Microsoft::Xna::Framework::Vector2)(::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position())));
    ::System::cast<::ProjectZ::InGame::GameSystems::MapTransitionSystem>(::ProjectZ::Game1::GameManager->GameSystems->get_Item(::System::TypeOf<::ProjectZ::InGame::GameSystems::MapTransitionSystem>()))->AppendMapChange_s_s(__S(2663), __S(2664));
}

// ---- ObjBackgroundColor.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjBackgroundColor::__ctor() -> ::ProjectZ::InGame::GameObjects::Things::ObjBackgroundColor* {
    this->BackgroundColor = ::Microsoft::Xna::Framework::Color::get_White();
    this->Percentage = 0.0f;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(static_cast<::ProjectZ::InGame::Map::Map*>(nullptr));
    (this->SprEditorImage = ::ProjectZ::InGame::Graphics::Resources::get_SprObjects());
    (this->EditorIconSource = ::Microsoft::Xna::Framework::Rectangle(240, 16, 16, 16));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent>())->__ctor_DrawTemplate_i_CPosition(([&]() { auto __t1 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)1429, __t1, [__t1](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t1->Draw(__a0); }); }()), ::ProjectZ::InGame::Things::Values::LayerTop, (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(0.0f, 0.0f, 0.0f))));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjBackgroundColor::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    spriteBatch->End();
    spriteBatch->Begin(static_cast<::Microsoft::Xna::Framework::Graphics::SpriteSortMode>(0), static_cast<::Microsoft::Xna::Framework::Graphics::BlendState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::SamplerState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::DepthStencilState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::RasterizerState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::Effect*>(nullptr), ::System::Nullable<::Microsoft::Xna::Framework::Matrix>());
    spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprWhite, ::Microsoft::Xna::Framework::Rectangle(0, 0, ::ProjectZ::Game1::RenderWidth, ::ProjectZ::Game1::RenderHeight), (this->BackgroundColor * this->Percentage));
    spriteBatch->End();
    spriteBatch->Begin(static_cast<::Microsoft::Xna::Framework::Graphics::SpriteSortMode>(0), static_cast<::Microsoft::Xna::Framework::Graphics::BlendState*>(nullptr), ::Microsoft::Xna::Framework::Graphics::SamplerState::PointWrap, static_cast<::Microsoft::Xna::Framework::Graphics::DepthStencilState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::RasterizerState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::Effect*>(nullptr), ::System::Nullable<::Microsoft::Xna::Framework::Matrix>((::Microsoft::Xna::Framework::Matrix)(::ProjectZ::InGame::Map::MapManager::Camera->get_TransformMatrix())));
}

// ---- ObjBomb.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjBomb::__ctor(::ProjectZ::InGame::Map::Map* map, float posX, float posY, bool playerBomb, bool floorExplode, int32_t explosionTime, float knockback) -> ::ProjectZ::InGame::GameObjects::Things::ObjBomb* {
    this->_sprite = static_cast<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite*>(nullptr);
    this->_deathState = ::ProjectZ::InGame::GameObjects::Things::ObjBomb_DeathState::Alive;
    this->_fadeTimer = 0.0f;
    this->fuse_timer = 1500;
    this->item_interact = false;
    this->enemy_interact = false;
    this->fire_detonates = false;
    this->arrow_pickup = false;
    this->auto_pickup = false;
    this->self_damage = false;
    this->remote_bombs = false;
    this->light_source = true;
    this->light_red = 255;
    this->light_grn = 255;
    this->light_blu = 255;
    this->light_bright = 1.0f;
    this->light_size = 160;
    this->light_fade = 0.6f;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    ::System::String* modFile = ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::get_PathLAHDMods(), __S(1431));
    ::ProjectZ::InGame::Things::ModFile::Parse(modFile, static_cast<::System::Object*>(this));
    (this->CanReset = true);
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1434, __t1, [__t1]() -> void { __t1->Reset(); }); }()));
    (this->_map = map);
    if ((!this->_map->Is2dMap))
    {
        (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(posX, posY, 5.0f));
    }
    else
    {
        (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(posX, (posY - 5.0f), 0.0f));
    }
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -16, 16, 20));
    (this->Body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -4, -8, 8, 8, 4); (__t2->Bounciness = 0.5f); (__t2->Bounciness2D = 0.5f); (__t2->Drag = 0.85f); (__t2->DragAir = 1.0f); (__t2->DragWater = 0.985f); (__t2->Gravity = -0.15f); (__t2->HoleAbsorb = ([&]() { auto __t3 = this; return ::System::Delegate<void()>::Method((intptr_t)1435, __t3, [__t3]() -> void { __t3->FallDeath(); }); }())); (__t2->MoveCollision = ([&]() { auto __t4 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)1436, __t4, [__t4](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t4->OnCollision(__a0); }); }())); (__t2->IgnoreInsideCollision = false); (__t2->CollisionTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(1048577)); return __t2; }()));
    if (this->_map->Is2dMap)
    {
        this->Body->set_OffsetY(-1.0f);
        this->Body->set_Height(1.0f);
    }
    (this->_playerBomb = playerBomb);
    (this->_floorExplode = floorExplode);
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1432), false));
    (this->_animator->OnAnimationFinished = ([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)1437, __t5, [__t5]() -> void { __t5->FinishedAnimation(); }); }()));
    this->_animator->Play_s(__S(96));
    if ((this->fuse_timer != 1500))
    {
        (this->_explosionTime = static_cast<double>(this->fuse_timer));
    }
    else
    {
        (this->_explosionTime = static_cast<double>(explosionTime));
    }
    (this->_bombCounter = this->_explosionTime);
    (this->_knockback = knockback);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition);
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, sprite, ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_drawComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->Body, sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)1438, __t6, [__t6]() -> void { __t6->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, -4.0f, -10.0f, 8.0f, 10.0f, 8.0f), ([&]() { auto __t7 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)1439, __t7, [__t7](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t7->OnHit(__a0, __a1, __a2, __a3, __a4); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->Body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    if (playerBomb)
    {
        ([&]() { auto __t8 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t9 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent* { auto __t11 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(this->Body->BodyBox, ([&]() { auto __t10 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)1440, __t10, [__t10](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t10->OnPush(__a0, __a1); }); }())); (__t11->RepelMultiplier = 0.5f); return __t11; }())); this->AddComponent(__t8, __t9); }());
        ([&]() { auto __t12 = ::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent::Index; auto __t13 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_carriableComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent* { auto __t17 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent>())->__ctor((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CRectangle>())->__ctor_CPosition_Rectangle_b(this->EntityPosition, ::Microsoft::Xna::Framework::Rectangle(-4, -8, 8, 8), false), ([&]() { auto __t14 = this; return ::System::Delegate<::Microsoft::Xna::Framework::Vector3()>::Method((intptr_t)1441, __t14, [__t14]() -> ::Microsoft::Xna::Framework::Vector3 { return __t14->CarryInit(); }); }()), ([&]() { auto __t15 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector3)>::Method((intptr_t)1442, __t15, [__t15](::Microsoft::Xna::Framework::Vector3 __a0) -> bool { return __t15->CarryUpdate(__a0); }); }()), ([&]() { auto __t16 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Vector2)>::Method((intptr_t)1443, __t16, [__t16](::Microsoft::Xna::Framework::Vector2 __a0) -> void { __t16->CarryThrow(__a0); }); }())); (__t17->IsInstant = true); (__t17->StartGrabbing = ([&]() { auto __t18 = this; return ::System::Delegate<void()>::Method((intptr_t)1444, __t18, [__t18]() -> void { __t18->StartGrabbing(); }); }())); return __t17; }()))); this->AddComponent(__t12, __t13); }());
    }
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent>())->__ctor_DrawTemplate_i_CPosition(([&]() { auto __t19 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)1445, __t19, [__t19](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t19->Draw(__a0); }); }()), ::ProjectZ::InGame::Things::Values::LayerPlayer, this->EntityPosition)));
    ([&]() { auto __t20 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index; auto __t21 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_bodyShadow = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent>())->__ctor(this->Body, sprite))); this->AddComponent(__t20, __t21); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::LightDrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::LightDrawComponent>())->__ctor_DrawTemplate(([&]() { auto __t22 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)1446, __t22, [__t22](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t22->DrawLight(__a0); }); }()))));
    if (this->_playerBomb)
    {
        this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
        ::ProjectZ::InGame::Map::MapManager::ObjLink->BombList->Add(this);
    }
    (this->_spriteShadow = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow>())->__ctor_Map_GameObject_i_s(this->Map, static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(924)));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjBomb::Reset() -> void {
    if ((!this->_carried))
    {
        this->RemoveBomb();
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjBomb::SetCarriableActive(bool active) -> void {
    if ((static_cast<::System::Object*>(this->_carriableComponent) != static_cast<::System::Object*>(nullptr)))
    {
        (this->_carriableComponent->IsActive = active);
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjBomb::Update() -> void {
    if (this->_exploded)
    {
        if ((this->self_damage || (!this->_playerBomb)))
        {
            ::Microsoft::Xna::Framework::Rectangle collisionRect = this->_animator->CollisionRectangle;
            if ((collisionRect != ::Microsoft::Xna::Framework::Rectangle::get_Empty()))
            {
                ::ProjectZ::Base::Box collisionBox = ::ProjectZ::Base::Box((this->EntityPosition->get_X() + static_cast<float>((collisionRect).X)), (this->EntityPosition->get_Y() + static_cast<float>((collisionRect).Y)), 0.0f, static_cast<float>((collisionRect).Width), static_cast<float>((collisionRect).Height), 16.0f);
                if (((collisionBox).Intersects(::ProjectZ::InGame::Map::MapManager::ObjLink->get_Body()->BodyBox->Box) && (!this->_playerHit)))
                {
                    ::Microsoft::Xna::Framework::Vector2 bombCenter = ::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), this->EntityPosition->get_Y());
                    ::Microsoft::Xna::Framework::Vector2 dir = ((::ProjectZ::InGame::Map::MapManager::ObjLink->get_BodyRectangle()).get_Center() - bombCenter);
                    if (((dir).LengthSquared() > 1E-06f))
                    {
                        (dir).Normalize();
                    }
                    else
                    {
                        (dir = (-::ProjectZ::InGame::Map::MapManager::ObjLink->get_ForwardVector()));
                    }
                    ::ProjectZ::InGame::Map::MapManager::ObjLink->HitPlayer_Vector2_HitType_i_b_d((dir * this->_knockback), ::ProjectZ::InGame::Things::HitType::Bomb, 4, false, 0.0);
                    (this->_playerHit = true);
                }
            }
        }
        if (((!this->_animator->IsPlaying) && (this->_deathState == ::ProjectZ::InGame::GameObjects::Things::ObjBomb_DeathState::Alive)))
        {
            this->StartLightFade();
        }
    }
    else
    {
        if ((this->_bombCounter < 500.0))
        {
            if ((::System::fmod_(this->_bombCounter, 128.0) < 64.0))
            {
                this->_animator->Play_s(__S(713));
            }
            else
            {
                this->_animator->Play_s(__S(96));
            }
        }
        (this->_bombCounter -= static_cast<double>(::ProjectZ::Game1::DeltaTime));
        if ((this->_bombCounter <= 0.0))
        {
            this->Explode();
        }
    }
    if ((((!this->_map->Is2dMap) && this->Body->IsGrounded) && ::System::Obj_HasFlag(this->Body->CurrentFieldState, ::ProjectZ::InGame::Map::MapStates_FieldStates::DeepWater)))
    {
        (this->_deepWaterCounter -= static_cast<double>(::ProjectZ::Game1::DeltaTime));
        if ((this->_deepWaterCounter <= 0.0))
        {
            ::ProjectZ::InGame::GameObjects::Effects::ObjAnimator* fallAnimation = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_s_s_b(this->_map, static_cast<int32_t>(((this->Body->Position->get_X() + this->Body->get_OffsetX()) + (this->Body->get_Width() / 2.0f))), static_cast<int32_t>(((this->Body->Position->get_Y() + this->Body->get_OffsetY()) + (this->Body->get_Height() / 2.0f))), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(693), __S(96), true);
            this->_map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(fallAnimation));
            this->RemoveBomb();
        }
    }
    else
    {
        if (this->Body->IsGrounded)
        {
            if (::System::Obj_HasFlag(this->Body->CurrentFieldState, ::ProjectZ::InGame::Map::MapStates_FieldStates::Water))
            {
                (this->Body->Velocity = ::Microsoft::Xna::Framework::Vector3::get_Zero());
            }
            (this->_deepWaterCounter = 75.0);
        }
    }
    if ((this->_deathState == ::ProjectZ::InGame::GameObjects::Things::ObjBomb_DeathState::FadingLight))
    {
        (this->_fadeTimer += (::ProjectZ::Game1::DeltaTime / 1000.0f));
        float t = (this->_fadeTimer / this->light_fade);
        (t = ::Microsoft::Xna::Framework::MathHelper::Clamp(t, 0.0f, 1.0f));
        (this->light_bright = ::Microsoft::Xna::Framework::MathHelper::Lerp(this->_startBrightness, 0.0f, t));
        if ((t >= 1.0f))
        {
            (this->_deathState = ::ProjectZ::InGame::GameObjects::Things::ObjBomb_DeathState::Dead);
        }
    }
    if ((this->_deathState == ::ProjectZ::InGame::GameObjects::Things::ObjBomb_DeathState::Dead))
    {
        this->RemoveBomb();
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjBomb::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    this->_drawComponent->Draw->Invoke(spriteBatch);
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjBomb::FallDeath() -> void {
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(695), true, 1.0f, 0.0f, false, 0.0f);
    ::ProjectZ::InGame::GameObjects::Effects::ObjAnimator* fallAnimation = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_s_s_b(this->Map, 0, 0, ::ProjectZ::InGame::Things::Values::LayerBottom, __S(696), __S(96), true);
    fallAnimation->EntityPosition->Set_Vector2(::Microsoft::Xna::Framework::Vector2((((this->Body->Position->get_X() + this->Body->get_OffsetX()) + (this->Body->get_Width() / 2.0f)) - 5.0f), (((this->Body->Position->get_Y() + this->Body->get_OffsetY()) + (this->Body->get_Height() / 2.0f)) - 5.0f)));
    this->_map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(fallAnimation));
    this->RemoveBomb();
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjBomb::StartGrabbing() -> void {
    if (this->_isThrown)
    {
        (::ProjectZ::InGame::Map::MapManager::ObjLink->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle);
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjBomb::CarryInit() -> ::Microsoft::Xna::Framework::Vector3 {
    this->_animator->Play_s(__S(96));
    (this->_carried = true);
    (this->Body->IsActive = false);
    return this->EntityPosition->ToVector3();
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjBomb::CarryUpdate(::Microsoft::Xna::Framework::Vector3 newPosition) -> bool {
    (this->_bombCounter = static_cast<double>(this->fuse_timer));
    this->EntityPosition->set_X((newPosition).X);
    if ((!this->_map->Is2dMap))
    {
        this->EntityPosition->set_Y((newPosition).Y);
        (this->EntityPosition->Z = (newPosition).Z);
    }
    else
    {
        this->EntityPosition->set_Y(((newPosition).Y - (newPosition).Z));
        (this->EntityPosition->Z = 0.0f);
    }
    this->EntityPosition->NotifyListeners();
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjBomb::CarryThrow(::Microsoft::Xna::Framework::Vector2 velocity) -> void {
    (this->Body->Drag = 0.75f);
    (this->Body->DragAir = 1.0f);
    (this->Body->IsGrounded = false);
    (this->Body->IsActive = true);
    if (this->_playerBomb)
    {
        (this->Body->Level = ::ProjectZ::InGame::Map::MapStates::GetLevel(::ProjectZ::InGame::Map::MapManager::ObjLink->get_Body()->CurrentFieldState));
    }
    if ((velocity == ::Microsoft::Xna::Framework::Vector2::get_Zero()))
    {
        (this->Body->Velocity = ::Microsoft::Xna::Framework::Vector3::get_Zero());
    }
    else
    {
        (this->Body->Velocity = ::Microsoft::Xna::Framework::Vector3(((velocity).X * 0.45f), ((velocity).Y * 0.45f), 1.25f));
    }
    if (this->_map->Is2dMap)
    {
        ((this->Body->Velocity).Y = -0.75f);
    }
    (this->Body->CollisionTypesIgnore = ::ProjectZ::InGame::Things::Values_CollisionTypes::ThrowWeaponIgnore);
    (this->_isThrown = true);
    (this->_carried = false);
    if ((static_cast<::System::Object*>(this->_carriableComponent) != static_cast<::System::Object*>(nullptr)))
    {
        (this->_carriableComponent->Thrown = true);
    }
    this->SetCarriableActive(false);
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjBomb::Explode() -> void {
    (this->_exploded = true);
    (this->Body->Velocity = ::Microsoft::Xna::Framework::Vector3::get_Zero());
    (this->Body->IsActive = false);
    (this->_bodyShadow->IsActive = false);
    this->SetCarriableActive(false);
    int32_t damage = 1;
    if ((this->_playerBomb || this->DamageEnemies))
    {
        this->_map->Objects->Hit_GameObject_Vector2_Box_HitType_i_b_b(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), ::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), this->EntityPosition->get_Y()), ::ProjectZ::Base::Box((this->EntityPosition->get_X() - 20.0f), ((this->EntityPosition->get_Y() - 20.0f) - 5.0f), 0.0f, 40.0f, 40.0f, 16.0f), ::ProjectZ::InGame::Things::HitType::Bomb, damage, false, true);
    }
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(333), true, 1.0f, 0.0f, false, 0.0f);
    this->_animator->Play_s(__S(832));
    this->_animator->SetFrame(1);
    if (::ProjectZ::InGame::Things::GameSettings::ExScreenShake)
    {
        ::ProjectZ::Game1::GameManager->ShakeScreen(200, 2.0f, 1.0f, 50.0f, 25.5f, 1, 1);
    }
    ::ProjectZ::InGame::Map::MapManager::ObjLink->BombList->Remove(this);
    this->_map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_spriteShadow));
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjBomb::FinishedAnimation() -> void {
    if (::System::String::op_Equality(this->_animator->get_CurrentAnimation()->Id, __S(96)))
    {
        this->Explode();
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjBomb::RemoveBomb() -> void {
    if (this->_playerBomb)
    {
        ::ProjectZ::InGame::Map::MapManager::ObjLink->BombList->Remove(this);
    }
    this->_map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjBomb::OnCollision(::ProjectZ::InGame::Things::Values_BodyCollision collision) -> void {
    if (this->_map->Is2dMap)
    {
        if (((collision & ::ProjectZ::InGame::Things::Values_BodyCollision::Horizontal) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)))
        {
            ((this->Body->Velocity).X = ((-(this->Body->Velocity).X) * 0.25f));
            ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(194), true, 1.0f, 0.0f, false, 0.0f);
        }
        if ((((collision & ::ProjectZ::InGame::Things::Values_BodyCollision::Bottom) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)) && ((this->Body->Velocity).Y < -0.075f)))
        {
            (this->Body->DragAir *= 0.975f);
            this->SetCarriableActive(true);
            ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(194), true, 1.0f, 0.0f, false, 0.0f);
        }
    }
    if (((collision & ::ProjectZ::InGame::Things::Values_BodyCollision::Floor) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)))
    {
        if (((this->Body->Velocity).Z > 0.5f))
        {
            ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(194), true, 1.0f, 0.0f, false, 0.0f);
        }
        (this->Body->Drag *= 0.8f);
        (this->_isThrown = false);
        if ((static_cast<::System::Object*>(this->_carriableComponent) != static_cast<::System::Object*>(nullptr)))
        {
            (this->_carriableComponent->Thrown = false);
        }
        this->SetCarriableActive(true);
        if ((this->_floorExplode && ((this->Body->Velocity).Z <= 0.0f)))
        {
            this->Explode();
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjBomb::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    if (this->_exploded)
    {
        return false;
    }
    if ((((type == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact) && ::ProjectZ::InGame::Things::GameSettings::SwSmackBombs) && this->_playerBomb))
    {
        (this->Body->Drag = 0.85f);
        (this->Body->Velocity = ::Microsoft::Xna::Framework::Vector3(((direction).X * 1.5f), ((direction).Y * 1.5f), (this->Body->Velocity).Z));
        return true;
    }
    return false;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjBomb::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if ((this->fire_detonates && ((hitType == ::ProjectZ::InGame::Things::HitType::MagicPowder) || (hitType == ::ProjectZ::InGame::Things::HitType::MagicRod))))
    {
        (this->_bombCounter = 0.0);
        return ::ProjectZ::InGame::Things::Values_HitCollision::Blocking;
    }
    if (((((((hitType & ::ProjectZ::InGame::Things::HitType::Sword) != static_cast<::ProjectZ::InGame::Things::HitType>(0)) || ((hitType & ::ProjectZ::InGame::Things::HitType::SwordSpin) != static_cast<::ProjectZ::InGame::Things::HitType>(0))) || ((hitType & ::ProjectZ::InGame::Things::HitType::SwordHold) != static_cast<::ProjectZ::InGame::Things::HitType>(0))) || ((hitType & ::ProjectZ::InGame::Things::HitType::SwordShot) != static_cast<::ProjectZ::InGame::Things::HitType>(0))) || ((hitType & ::ProjectZ::InGame::Things::HitType::PegasusBootsSword) != static_cast<::ProjectZ::InGame::Things::HitType>(0))))
    {
        if ((((!this->enemy_interact) && (!this->_playerBomb)) || (!::ProjectZ::InGame::Things::GameSettings::SwSmackBombs)))
        {
            return ::ProjectZ::InGame::Things::Values_HitCollision::None;
        }
    }
    if (((((((hitType == ::ProjectZ::InGame::Things::HitType::Boomerang) || (hitType == ::ProjectZ::InGame::Things::HitType::Bomb)) || (hitType == ::ProjectZ::InGame::Things::HitType::MagicRod)) || (hitType == ::ProjectZ::InGame::Things::HitType::Hookshot)) || (hitType == ::ProjectZ::InGame::Things::HitType::MagicPowder)) || (hitType == ::ProjectZ::InGame::Things::HitType::ThrownObject)))
    {
        if ((((!this->enemy_interact) && (!this->_playerBomb)) || (!this->item_interact)))
        {
            return ::ProjectZ::InGame::Things::Values_HitCollision::None;
        }
    }
    ::ProjectZ::InGame::GameObjects::Things::ObjArrow* objArrow{};
    if ((((this->_playerBomb && (!this->_exploded)) && (((this->_bombCounter + 175.0) > this->_explosionTime) || this->arrow_pickup)) && (((objArrow = dynamic_cast<::ProjectZ::InGame::GameObjects::Things::ObjArrow*>(gameObject)) != nullptr))))
    {
        (this->_arrowMode = true);
        (this->_bombCounter = static_cast<double>(this->fuse_timer));
        (this->Body->IgnoresZ = true);
        (this->Body->IgnoreHoles = true);
        (this->Body->Velocity = ::Microsoft::Xna::Framework::Vector3::get_Zero());
        (this->EntityPosition->Z = 0.0f);
        objArrow->InitBombMode(this);
    }
    if (this->_arrowMode)
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    if (((this->_exploded || ((this->_lastHitTime != 0.0) && ((::ProjectZ::Game1::TotalGameTime - this->_lastHitTime) < 250.0))) || (hitType == ::ProjectZ::InGame::Things::HitType::Bow)))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    (this->_lastHitTime = ::ProjectZ::Game1::TotalGameTime);
    (this->Body->Drag = 0.85f);
    (this->Body->DragAir = 0.85f);
    ((this->Body->Velocity).X += ((direction).X * 4.0f));
    ((this->Body->Velocity).Y += ((direction).Y * 4.0f));
    if (this->_map->Is2dMap)
    {
        (this->Body->DragAir = 0.925f);
        ((this->Body->Velocity).Y = ((direction).Y * 2.0f));
    }
    return ::ProjectZ::InGame::Things::Values_HitCollision::Blocking;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjBomb::StartLightFade() -> void {
    (this->_deathState = ::ProjectZ::InGame::GameObjects::Things::ObjBomb_DeathState::FadingLight);
    (this->_fadeTimer = 0.0f);
    (this->_startBrightness = this->light_bright);
    (this->_drawComponent->IsActive = false);
    (this->_bodyShadow->IsActive = false);
    (this->Body->IsActive = false);
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjBomb::DrawLight(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    if ((((((!::ProjectZ::InGame::Things::GameSettings::ObjectLights) || (!this->light_source)) || (!this->_exploded)) || (this->_deathState == ::ProjectZ::InGame::GameObjects::Things::ObjBomb_DeathState::Dead)) || (this->light_bright <= 0.0f)))
    {
        return;
    }
    ::Microsoft::Xna::Framework::Rectangle rect = ::Microsoft::Xna::Framework::Rectangle((static_cast<int32_t>(this->EntityPosition->get_X()) - (this->light_size / 2)), ((static_cast<int32_t>(this->EntityPosition->get_Y()) - (this->light_size / 2)) - static_cast<int32_t>(this->EntityPosition->Z)), this->light_size, this->light_size);
    ::ProjectZ::InGame::Graphics::DrawHelper::DrawLight(spriteBatch, rect, (::Microsoft::Xna::Framework::Color(this->light_red, this->light_grn, this->light_blu) * this->light_bright));
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjBomb::get_AutoPickup() -> bool {
    return this->auto_pickup;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjBomb::get_RemoteBombs() -> bool {
    return this->remote_bombs;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjBomb::get_Sprite() -> ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* {
    return this->_sprite;
}

// ---- ObjMoveStone.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjMoveStone::__ctor(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, int32_t moveDirections, ::System::String* strKey, ::System::String* spriteId, ::Microsoft::Xna::Framework::Rectangle collisionRectangle, int32_t layer, int32_t type, bool freezePlayer, ::System::String* resetKey) -> ::ProjectZ::InGame::GameObjects::Things::ObjMoveStone* {
    this->_collidingObjects = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->_groupOfMoveStone = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->_attachedGhinis = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Enemies::EnemyGhini*>>();
    this->_moveTime = 450;
    this->_groupOfBarrier = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->_barrierFound = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonBarrier*>>();
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map_s(map, spriteId);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>((posY + 16)), 0.0f));
    (this->ResetPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(0, -16, 16, 16));
    (this->CanReset = true);
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1591, __t1, [__t1]() -> void { __t1->Reset(); }); }()));
    (this->_posX = posX);
    (this->_posY = posY);
    (this->_spriteId = spriteId);
    (this->_collisionRect = collisionRectangle);
    (this->_layer = layer);
    (this->_allowedDirections = moveDirections);
    (this->_strKey = strKey);
    (this->_strKeyDir = ::System::String::Concat(strKey, __S(1380)));
    (this->_type = type);
    (this->_freezePlayer = freezePlayer);
    (this->_strResetKey = resetKey);
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, 3, -13, 10, 10, 8); (__t2->IgnoreHoles = true); (__t2->IgnoreHeight = true); return __t2; }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown* movingTrigger = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(this->_moveTime, ([&]() { auto __t3 = this; return ::System::Delegate<void(double)>::Method((intptr_t)1592, __t3, [__t3](double __a0) -> void { __t3->MoveTick(__a0); }); }()), ([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)1593, __t4, [__t4]() -> void { __t4->MoveEnd(); }); }()), true);
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* movedState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t5 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t5->Init = ([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)1594, __t6, [__t6]() -> void { __t6->InitMoved(); }); }())); return __t5; }());
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->States->Add(__S(96), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0());
    this->_aiComponent->States->Add(__S(709), ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t7 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); auto __t8 = __t7->Trigger; __t8->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>(movingTrigger)); return __t7; }()));
    this->_aiComponent->States->Add(__S(1476), movedState);
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiFallState>())->__ctor(this->_aiComponent, this->_body, ([&]() { auto __t9 = this; return ::System::Delegate<void()>::Method((intptr_t)1595, __t9, [__t9]() -> void { __t9->OnHoleAbsorb(); }); }()), static_cast<::System::Delegate<void()>*>(nullptr), 200);
    this->_aiComponent->ChangeState(__S(96), false);
    (this->_box = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, static_cast<float>((collisionRectangle).X), static_cast<float>((collisionRectangle).Y), static_cast<float>((collisionRectangle).Width), static_cast<float>((collisionRectangle).Height), 16.0f));
    ::ProjectZ::InGame::Graphics::DictAtlasEntry* sprite = ::ProjectZ::InGame::Graphics::Resources::GetSprite(spriteId);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    ([&]() { auto __t10 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t11 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent* { auto __t13 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(this->_box, ([&]() { auto __t12 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)1596, __t12, [__t12](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t12->OnPush(__a0, __a1); }); }())); (__t13->InertiaTime = 500); return __t13; }())); this->AddComponent(__t10, __t11); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BoxCollisionComponent>())->__ctor(this->_box, static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(1025))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawSpriteComponent>())->__ctor_s_CPosition_Vector2_i(spriteId, this->EntityPosition, ::Microsoft::Xna::Framework::Vector2(0.0f, static_cast<float>((-(sprite->SourceRectangle).Height))), layer)));
    if ((!::System::String::IsNullOrEmpty(this->_strResetKey)))
    {
        this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent>())->__ctor_KeyChangeTemplate(([&]() { auto __t14 = this; return ::System::Delegate<void()>::Method((intptr_t)1597, __t14, [__t14]() -> void { __t14->OnKeyChange(); }); }()))));
    }
    if (((this->_type == 1) && !::System::String::op_Equality(this->_strKey, static_cast<::System::String*>(nullptr))))
    {
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_strKey, __S(7));
    }
    if ((!::System::String::IsNullOrEmpty(this->_strKeyDir)))
    {
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_strKeyDir, __S(468));
    }
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjMoveStone::Reset() -> void {
    (::ProjectZ::InGame::GameObjects::Things::ObjMoveStone::_activePushStone = static_cast<::ProjectZ::InGame::GameObjects::Things::ObjMoveStone*>(nullptr));
    (this->_aiComponent->CurrentStateId = __S(96));
    for (::ProjectZ::InGame::GameObjects::Enemies::EnemyGhini* ghini : ::System::iter(*(this->_attachedGhinis)))
    {
        ghini->PushedByGrave(false);
    }
    this->_attachedGhinis->Clear();
    if (((this->_type == 1) && !::System::String::op_Equality(this->_strKey, static_cast<::System::String*>(nullptr))))
    {
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_strKey, __S(7));
    }
    if ((!::System::String::IsNullOrEmpty(this->_strKeyDir)))
    {
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_strKeyDir, __S(468));
    }
    if ((!::System::String::IsNullOrEmpty(this->_strResetKey)))
    {
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_strResetKey, __S(7));
    }
    this->RestoreLevel7DungeonBarrier();
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjMoveStone::OnHoleAbsorb() -> void {
    if ((!this->NoRespawn))
    {
        this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjMoveStoneRespawner>())->__ctor(this->Map, this->_posX, this->_posY, this->_allowedDirections, this->_strKey, this->_spriteId, this->_collisionRect, this->_layer, this->_type, this->_freezePlayer, this->_strResetKey, false)));
    }
    (::ProjectZ::InGame::GameObjects::Things::ObjMoveStone::_activePushStone = static_cast<::ProjectZ::InGame::GameObjects::Things::ObjMoveStone*>(nullptr));
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjMoveStone::OnKeyChange() -> void {
    ::System::String* keyState = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(this->_strResetKey);
    if ((::System::String::op_Equality(keyState, __S(73)) && ::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(1476))))
    {
        this->ResetToStart();
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjMoveStone::ResetToStart() -> void {
    if (::ProjectZ::InGame::Map::Camera::get_ClassicMode())
    {
        return;
    }
    (this->_isResetting = true);
    (this->_goalPosition = this->_startPosition);
    (this->_startPosition = this->EntityPosition->get_Position());
    (this->_moveDirection = ((this->_moveDirection + 2) % 4));
    if ((!::System::String::IsNullOrEmpty(this->_strKeyDir)))
    {
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_strKeyDir, __S(468));
    }
    this->ToMoving();
    this->RestoreLevel7DungeonBarrier();
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjMoveStone::IsClosestStone(::Microsoft::Xna::Framework::Vector2 pushDirection) -> bool {
    float biasStrength = 48.0f;
    ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* bodyComLink = dynamic_cast<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent*>(::ProjectZ::InGame::Map::MapManager::ObjLink->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index));
    ::ProjectZ::Base::Box bodyBoxLink = bodyComLink->BodyBox->Box;
    ::Microsoft::Xna::Framework::Vector2 boxCenterLink = ::Microsoft::Xna::Framework::Vector2(((bodyBoxLink).get_Center()).X, ((bodyBoxLink).get_Center()).Y);
    ::Microsoft::Xna::Framework::Vector2 boxCenterRock = ::Microsoft::Xna::Framework::Vector2(((this->_box->Box).get_Center()).X, ((this->_box->Box).get_Center()).Y);
    ::Microsoft::Xna::Framework::Vector2 distBoxCenter = ::Microsoft::Xna::Framework::Vector2::Normalize((boxCenterRock - boxCenterLink));
    float dotLinkRock = ::Microsoft::Xna::Framework::Vector2::Dot(distBoxCenter, pushDirection);
    float distSquared = ::Microsoft::Xna::Framework::Vector2::DistanceSquared(boxCenterLink, boxCenterRock);
    float stoneScoreA = (distSquared - (dotLinkRock * 48.0f));
    this->_groupOfMoveStone->Clear();
    this->Map->Objects->GetComponentList(this->_groupOfMoveStone, (static_cast<int32_t>((boxCenterLink).X) - 32), (static_cast<int32_t>((boxCenterLink).Y) - 32), 64, 64, ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Mask);
    for (::ProjectZ::InGame::GameObjects::Base::GameObject* obj : ::System::iter(*(this->_groupOfMoveStone)))
    {
        ::ProjectZ::InGame::GameObjects::Things::ObjMoveStone* otherStone{};
        if ((!(((otherStone = dynamic_cast<::ProjectZ::InGame::GameObjects::Things::ObjMoveStone*>(obj)) != nullptr))))
        {
            continue;
        }
        if ((static_cast<::System::Object*>(otherStone) == static_cast<::System::Object*>(this)))
        {
            continue;
        }
        ::Microsoft::Xna::Framework::Vector2 boxCentOther = ::Microsoft::Xna::Framework::Vector2(((otherStone->_box->Box).get_Center()).X, ((otherStone->_box->Box).get_Center()).Y);
        ::Microsoft::Xna::Framework::Vector2 distBoxOther = ::Microsoft::Xna::Framework::Vector2::Normalize((boxCentOther - boxCenterLink));
        float dotRockOther = ::Microsoft::Xna::Framework::Vector2::Dot(distBoxOther, pushDirection);
        float distSquOther = ::Microsoft::Xna::Framework::Vector2::DistanceSquared(boxCenterLink, boxCentOther);
        float stoneScoreB = (distSquOther - (dotRockOther * 48.0f));
        if ((stoneScoreB < stoneScoreA))
        {
            return false;
        }
        if ((stoneScoreB == stoneScoreA))
        {
            if ((otherStone->GetHashCode() < this->GetHashCode()))
            {
                return false;
            }
        }
    }
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjMoveStone::BlockColorDungeonEntry() -> bool {
    if (((this->_type == 1) && ::System::String::op_Equality(this->_strKey, __S(1591))))
    {
        ::ProjectZ::InGame::Things::GameItemCollected* theInstrument = ::ProjectZ::Game1::GameManager->GetItem(__S(489));
        bool hasInstrument = ((static_cast<::System::Object*>(theInstrument) != static_cast<::System::Object*>(nullptr)) && (theInstrument->Count > 0));
        bool hasBowWow = ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s_s(__S(1381), __S(7)), __S(73));
        bool hasMarin = ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s_s(__S(1382), __S(7)), __S(73));
        bool hasGhost = ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s_s(__S(1383), __S(7)), __S(73));
        bool hasRooster = ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s_s(__S(1384), __S(7)), __S(73));
        if ((((((!hasInstrument) || hasBowWow) || hasMarin) || hasGhost) || hasRooster))
        {
            ::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>* graveTriggerList = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
            ::Microsoft::Xna::Framework::Rectangle field = ::ProjectZ::InGame::Map::MapManager::ObjLink->CurrentField;
            this->Map->Objects->GetGameObjectsWithTag(graveTriggerList, ::ProjectZ::InGame::Things::Values_GameObjectTag::Utility, (field).X, (field).Y, (field).Width, (field).Height);
            ::ProjectZ::InGame::GameObjects::Dungeon::ObjGraveTrigger* graveTrigger = dynamic_cast<::ProjectZ::InGame::GameObjects::Dungeon::ObjGraveTrigger*>(graveTriggerList->get_Item(0));
            if ((graveTrigger->CurrentState == 4))
            {
                ::ProjectZ::Game1::GameManager->StartDialogPath(__S(1592));
                return true;
            }
        }
    }
    return false;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjMoveStone::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    ::ProjectZ::InGame::GameObjects::ObjLink* Link = ::ProjectZ::InGame::Map::MapManager::ObjLink;
    (this->_moveDirection = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::GetDirection(direction, 3.926991f));
    bool linkNotPushing = ((!Link->WasPushing) && (!Link->IsCarrying()));
    bool dirNotMatching = (this->_moveDirection != Link->Direction);
    bool stateIsNotIdle = !::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(96));
    bool pushTypeImpact = (type == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact);
    bool singlePushOnly = ((static_cast<::System::Object*>(::ProjectZ::InGame::GameObjects::Things::ObjMoveStone::_activePushStone) != static_cast<::System::Object*>(nullptr)) && (static_cast<::System::Object*>(::ProjectZ::InGame::GameObjects::Things::ObjMoveStone::_activePushStone) != static_cast<::System::Object*>(this)));
    bool noColorDungeon = this->BlockColorDungeonEntry();
    bool directionExist = (this->_allowedDirections != -1);
    bool directionFails = ((this->_allowedDirections & (1 << this->_moveDirection)) == 0);
    bool blockDirection = (directionExist && directionFails);
    if (((((((linkNotPushing || dirNotMatching) || stateIsNotIdle) || pushTypeImpact) || singlePushOnly) || noColorDungeon) || blockDirection))
    {
        return false;
    }
    if ((!this->IsClosestStone(direction)))
    {
        return false;
    }
    ::Microsoft::Xna::Framework::Vector2 pushVector = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::DirectionOffset->at(this->_moveDirection);
    ::ProjectZ::Base::Box collidingRectangle = ::ProjectZ::Base::Box::Empty;
    ::ProjectZ::Base::Box collisionBox = ::ProjectZ::Base::Box((this->EntityPosition->get_X() + ((pushVector).X * 16.0f)), ((this->EntityPosition->get_Y() + ((pushVector).Y * 16.0f)) - 16.0f), 0.0f, 16.0f, 16.0f, 16.0f);
    if (this->Map->Objects->Collision_Box_Box_CollisionTypes_i_i_BoxR(collisionBox, ::ProjectZ::Base::Box::Empty, static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(2097153), 0, 0, collidingRectangle))
    {
        return true;
    }
    (this->_startPosition = this->EntityPosition->get_Position());
    (this->_goalPosition = (this->_startPosition + (pushVector * 16.0f)));
    (::ProjectZ::InGame::GameObjects::Things::ObjMoveStone::_activePushStone = this);
    this->ToMoving();
    if ((!::System::String::IsNullOrEmpty(this->_strResetKey)))
    {
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_strResetKey, __S(7));
    }
    if (((this->_type == 1) && (!::System::String::IsNullOrEmpty(this->_strKey))))
    {
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_strKey, __S(73));
    }
    if (((this->_type == 1) && (!::System::String::IsNullOrEmpty(this->_strKeyDir))))
    {
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_strKeyDir, ::System::Prim<int32_t>::ToString(this->_moveDirection));
    }
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjMoveStone::ToMoving() -> void {
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1590), true, 1.0f, 0.0f, false, 0.0f);
    this->_attachedGhinis->Clear();
    ::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>* nearbyObjects = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->Map->Objects->GetGameObjectsWithTag(nearbyObjects, ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy, (static_cast<int32_t>((this->_box->Box).X) - 16), (static_cast<int32_t>((this->_box->Box).Y) - 16), (static_cast<int32_t>((this->_box->Box).Width) + 32), (static_cast<int32_t>((this->_box->Box).Height) + 32));
    for (::ProjectZ::InGame::GameObjects::Base::GameObject* obj : ::System::iter(*(nearbyObjects)))
    {
        ::ProjectZ::InGame::GameObjects::Enemies::EnemyGhini* ghini{};
        if (((((ghini = dynamic_cast<::ProjectZ::InGame::GameObjects::Enemies::EnemyGhini*>(obj)) != nullptr)) && ghini->get_IsSpawning()))
        {
            this->_attachedGhinis->Add(ghini);
            ghini->PushedByGrave(true);
        }
    }
    this->_aiComponent->ChangeState(__S(709), false);
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjMoveStone::MoveTick(double time_) -> void {
    float amount = static_cast<float>(::System::Math::Sin((((static_cast<double>(this->_moveTime) - time_) / static_cast<double>(this->_moveTime)) * 1.5707963267948966)));
    ::ProjectZ::InGame::GameObjects::ObjLink* Link = ::ProjectZ::InGame::Map::MapManager::ObjLink;
    this->Move(amount);
    if ((!this->_isResetting))
    {
        Link->NotifyPushing(this->_box->Box);
        if (this->_freezePlayer)
        {
            Link->FreezePlayer();
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjMoveStone::MoveEnd() -> void {
    this->Move(1.0f);
    for (::ProjectZ::InGame::GameObjects::Enemies::EnemyGhini* ghini : ::System::iter(*(this->_attachedGhinis)))
    {
        ghini->PushedByGrave(false);
    }
    this->_attachedGhinis->Clear();
    if (((this->_type == 0) && (!::System::String::IsNullOrEmpty(this->_strKey))))
    {
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_strKey, __S(73));
    }
    if (this->_isResetting)
    {
        (this->_isResetting = false);
        this->_aiComponent->ChangeState(__S(96), false);
        if (((this->_type == 0) && (!::System::String::IsNullOrEmpty(this->_strKeyDir))))
        {
            ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_strKeyDir, __S(468));
        }
    }
    else
    {
        this->_aiComponent->ChangeState(__S(1476), false);
        if (((this->_type == 0) && (!::System::String::IsNullOrEmpty(this->_strKeyDir))))
        {
            ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_strKeyDir, ::System::Prim<int32_t>::ToString(this->_moveDirection));
        }
    }
    this->HideLevel7DungeonBarrier();
    (::ProjectZ::InGame::GameObjects::Things::ObjMoveStone::_activePushStone = static_cast<::ProjectZ::InGame::GameObjects::Things::ObjMoveStone*>(nullptr));
    (this->_body->IgnoreHoles = false);
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjMoveStone::HideLevel7DungeonBarrier() -> void {
    this->Map->Objects->GetComponentList(this->_groupOfBarrier, static_cast<int32_t>((this->_body->BodyBox->Box).X), static_cast<int32_t>((this->_body->BodyBox->Box).Y), 4, 4, ::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Mask);
    for (::ProjectZ::InGame::GameObjects::Base::GameObject* obj : ::System::iter(*(this->_groupOfBarrier)))
    {
        ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonBarrier* barrier{};
        if ((!(((barrier = dynamic_cast<::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonBarrier*>(obj)) != nullptr))))
        {
            continue;
        }
        ::Microsoft::Xna::Framework::Vector2 barPosition = barrier->EntityPosition->get_Position();
        ::Microsoft::Xna::Framework::Vector2 newPosition = ::Microsoft::Xna::Framework::Vector2(354.5f, 229.0f);
        if (((this->_moveDirection == 1) && (barPosition == newPosition)))
        {
            if ((!this->_barrierFound->Contains(barrier)))
            {
                this->_barrierFound->Add(barrier);
            }
            barrier->set_IsActive(false);
            break;
        }
    }
    this->_groupOfBarrier->Clear();
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjMoveStone::RestoreLevel7DungeonBarrier() -> void {
    if ((this->_barrierFound->get_Count() > 0))
    {
        for (::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonBarrier* barrier : ::System::iter(*(::System::Linq::Enumerable::ToList<::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonBarrier*>(static_cast<::System::Collections::Generic::IEnumerable<::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonBarrier*>*>(this->_barrierFound)))))
        {
            barrier->set_IsActive(true);
            this->_barrierFound->Remove(barrier);
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjMoveStone::InitMoved() -> void {
    if (::System::Obj_HasFlag(this->_body->CurrentFieldState, ::ProjectZ::InGame::Map::MapStates_FieldStates::DeepWater))
    {
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(692), true, 1.0f, 0.0f, false, 0.0f);
        ::ProjectZ::InGame::GameObjects::Effects::ObjAnimator* fallAnimation = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_s_s_b(this->Map, static_cast<int32_t>(((this->_body->Position->get_X() + this->_body->get_OffsetX()) + (this->_body->get_Width() / 2.0f))), static_cast<int32_t>((((this->_body->Position->get_Y() + this->_body->get_OffsetY()) + this->_body->get_Height()) - 2.0f)), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(693), __S(96), true);
        this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(fallAnimation));
        this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjMoveStoneRespawner>())->__ctor(this->Map, this->_posX, this->_posY, this->_allowedDirections, this->_strKey, this->_spriteId, this->_collisionRect, this->_layer, this->_type, this->_freezePlayer, this->_strResetKey, false)));
        this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjMoveStone::Move(float amount) -> void {
    ::ProjectZ::Base::Box lastBox = this->_box->Box;
    ::Microsoft::Xna::Framework::Vector2 lastPosition = this->EntityPosition->get_Position();
    this->EntityPosition->Set_Vector2(::Microsoft::Xna::Framework::Vector2::Lerp(this->_startPosition, this->_goalPosition, amount));
    ::Microsoft::Xna::Framework::Vector2 moveDelta = (this->EntityPosition->get_Position() - lastPosition);
    for (::ProjectZ::InGame::GameObjects::Enemies::EnemyGhini* ghini : ::System::iter(*(this->_attachedGhinis)))
    {
        ghini->MoveWithGrave(moveDelta);
    }
    this->_collidingObjects->Clear();
    this->Map->Objects->GetComponentList(this->_collidingObjects, static_cast<int32_t>((this->EntityPosition->get_Position()).X), (static_cast<int32_t>((this->EntityPosition->get_Position()).Y) - 16), 17, 17, ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Mask);
    for (::ProjectZ::InGame::GameObjects::Base::GameObject* collidingObject : ::System::iter(*(this->_collidingObjects)))
    {
        if ((dynamic_cast<::ProjectZ::InGame::GameObjects::Things::ObjMoveStone*>(collidingObject) != nullptr))
        {
            continue;
        }
        ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* body = ::System::cast<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>(collidingObject->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index));
        if (((body->BodyBox->Box).Intersects(this->_box->Box) && (!(body->BodyBox->Box).Intersects(lastBox))))
        {
            ::Microsoft::Xna::Framework::Vector2 offset = ::Microsoft::Xna::Framework::Vector2::get_Zero();
            if ((this->_moveDirection == 0))
            {
                ((offset).X = (((this->_box->Box).get_Left() - (body->BodyBox->Box).get_Right()) - 0.05f));
            }
            else
            {
                if ((this->_moveDirection == 2))
                {
                    ((offset).X = (((this->_box->Box).get_Right() - (body->BodyBox->Box).get_Left()) + 0.05f));
                }
                else
                {
                    if ((this->_moveDirection == 1))
                    {
                        ((offset).Y = (((this->_box->Box).get_Back() - (body->BodyBox->Box).get_Front()) - 0.05f));
                    }
                    else
                    {
                        if ((this->_moveDirection == 3))
                        {
                            ((offset).Y = (((this->_box->Box).get_Front() - (body->BodyBox->Box).get_Back()) + 0.05f));
                        }
                    }
                }
            }
            ::ProjectZ::InGame::GameObjects::Base::Systems::SystemBody::MoveBody(body, offset, body->CollisionTypes, false, false, false);
            body->Position->NotifyListeners();
        }
    }
}

// ---- DungeonOverlay.cs
auto ::ProjectZ::InGame::Overlay::DungeonOverlay::__ctor(int32_t width, int32_t height) -> ::ProjectZ::InGame::Overlay::DungeonOverlay* {
    this->_animationPlayer = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Animator>())->__ctor();
    this->_mapRectangle = ::Microsoft::Xna::Framework::Rectangle((::ProjectZ::InGame::Overlay::DungeonOverlay::DungeonPoint).X, (::ProjectZ::InGame::Overlay::DungeonOverlay::DungeonPoint).Y, 12, 20);
    this->_compassRectangle = ::Microsoft::Xna::Framework::Rectangle(((::ProjectZ::InGame::Overlay::DungeonOverlay::DungeonPoint).X + 12), (::ProjectZ::InGame::Overlay::DungeonOverlay::DungeonPoint).Y, 12, 20);
    this->_stonebreakRectangle = ::Microsoft::Xna::Framework::Rectangle(((::ProjectZ::InGame::Overlay::DungeonOverlay::DungeonPoint).X + 24), (::ProjectZ::InGame::Overlay::DungeonOverlay::DungeonPoint).Y, 12, 20);
    this->_nightmareKeyPosition = ::Microsoft::Xna::Framework::Rectangle(((::ProjectZ::InGame::Overlay::DungeonOverlay::DungeonPoint).X + 36), (::ProjectZ::InGame::Overlay::DungeonOverlay::DungeonPoint).Y, 12, 20);
    this->_smallKeyPosition = ::Microsoft::Xna::Framework::Rectangle(((::ProjectZ::InGame::Overlay::DungeonOverlay::DungeonPoint).X + 48), (::ProjectZ::InGame::Overlay::DungeonOverlay::DungeonPoint).Y, 24, 20);
    this->_recMap = ::Microsoft::Xna::Framework::Point(2, 160);
    this->_hintMap = ::Microsoft::Xna::Framework::Point(2, 170);
    this->_mapPosition = ::Microsoft::Xna::Framework::Point(6, 24);
    this->_tileWidth = 8;
    this->_tileHeight = 8;
    this->_mapTile = 3;
    this->_undiscoveredTile = 4;
    (this->_width = static_cast<int32_t>((static_cast<float>(width) * this->get__scale())));
    (this->_height = static_cast<int32_t>((static_cast<float>(height) * this->get__scale())));
    (this->_backgroundTop = ::Microsoft::Xna::Framework::Rectangle(0, 0, width, 20));
    (this->_backgroundBottom = ::Microsoft::Xna::Framework::Rectangle(0, 22, width, ((height - 20) - 2)));
    return this;
}

auto ::ProjectZ::InGame::Overlay::DungeonOverlay::ResolutionChanged() -> void {
    (this->_width = ::ProjectZ::Game1::WindowWidth);
    (this->_height = ::ProjectZ::Game1::WindowHeight);
    this->UpdateRenderTarget();
}

auto ::ProjectZ::InGame::Overlay::DungeonOverlay::UpdateRenderTarget() -> void {
    if ((((static_cast<::System::Object*>(this->_renderTarget) == static_cast<::System::Object*>(nullptr)) || (this->_renderTarget->get_Width() != this->_width)) || (this->_renderTarget->get_Height() != this->_height)))
    {
        { auto __t1 = this->_renderTarget; if (__t1 != nullptr) { __t1->Dispose(); } };
        (this->_renderTarget = ::System::gc_new<::Microsoft::Xna::Framework::Graphics::RenderTarget2D>(::ProjectZ::Game1::Graphics->get_GraphicsDevice(), this->_width, this->_height));
    }
}

auto ::ProjectZ::InGame::Overlay::DungeonOverlay::DisposeRenderTargets() -> void {
    {
        try
        {
            { auto __t1 = this->_renderTarget; if (__t1 != nullptr) { __t1->Dispose(); } };
            (this->_renderTarget = static_cast<::Microsoft::Xna::Framework::Graphics::RenderTarget2D*>(nullptr));
        }
        catch (...)
        {
            {
            }
        }
    }
}

auto ::ProjectZ::InGame::Overlay::DungeonOverlay::Load() -> void {
    (this->_animationPlayer = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(95), false));
    this->_animationPlayer->Play_s(__S(96));
}

auto ::ProjectZ::InGame::Overlay::DungeonOverlay::OnFocus() -> void {
    int32_t level = 0;
    while (true)
    {
        ::System::String* name = ::System::String::Concat(::System::String::Concat(::ProjectZ::Game1::GameManager->MapManager->CurrentMap->LocationName, __S(97)), ::System::ToStr(level));
        ::ProjectZ::InGame::Things::GameManager_MiniMap* normalMap{};
        if (((!::ProjectZ::Game1::GameManager->DungeonMaps->TryGetValue(name, normalMap)) || (static_cast<::System::Object*>(normalMap) == static_cast<::System::Object*>(nullptr))))
        {
            break;
        }
        (level++);
        if ((static_cast<::System::Object*>(normalMap->Overrides) == static_cast<::System::Object*>(nullptr)))
        {
            continue;
        }
        ::ProjectZ::InGame::Things::GameManager_MiniMap* dungeonMap = ([&]() -> ::ProjectZ::InGame::Things::GameManager_MiniMap* { auto __t1 = this->GetAlternativeMap(name); return __t1 != nullptr ? (::ProjectZ::InGame::Things::GameManager_MiniMap*)__t1 : normalMap; }());
        for (::ProjectZ::InGame::Things::GameManager_MiniMapOverrides map : ::System::iter(*(normalMap->Overrides)))
        {
            if (::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s_s((map).SaveKey, __S(7)), __S(73)))
            {
                ((dungeonMap->Tiles->at((map).PosX, (map).PosY)).TileIndex = (map).TileIndex);
            }
        }
    }
}

auto ::ProjectZ::InGame::Overlay::DungeonOverlay::Update() -> void {
    if ((!::ProjectZ::Game1::GameManager->MapManager->CurrentMap->IsDungeon))
    {
        return;
    }
    this->_animationPlayer->Update();
}

auto ::ProjectZ::InGame::Overlay::DungeonOverlay::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch, ::Microsoft::Xna::Framework::Rectangle drawPosition, ::Microsoft::Xna::Framework::Color color) -> void {
    if (((static_cast<::System::Object*>(this->_renderTarget) == static_cast<::System::Object*>(nullptr)) || (!::ProjectZ::Game1::GameManager->MapManager->CurrentMap->IsDungeon)))
    {
        return;
    }
    ::Microsoft::Xna::Framework::Rectangle destRect = ::Microsoft::Xna::Framework::Rectangle((drawPosition).X, (drawPosition).Y, this->_renderTarget->get_Width(), this->_renderTarget->get_Height());
    spriteBatch->Draw(static_cast<::Microsoft::Xna::Framework::Graphics::Texture2D*>(this->_renderTarget), destRect, color);
}

auto ::ProjectZ::InGame::Overlay::DungeonOverlay::DrawOnRenderTarget(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    if (((static_cast<::System::Object*>(this->_renderTarget) == static_cast<::System::Object*>(nullptr)) || (!::ProjectZ::Game1::GameManager->MapManager->CurrentMap->IsDungeon)))
    {
        return;
    }
    ::ProjectZ::Game1::Graphics->get_GraphicsDevice()->SetRenderTarget(this->_renderTarget);
    ::ProjectZ::Game1::Graphics->get_GraphicsDevice()->Clear(::Microsoft::Xna::Framework::Color::get_Transparent());
    spriteBatch->Begin(static_cast<::Microsoft::Xna::Framework::Graphics::SpriteSortMode>(1), static_cast<::Microsoft::Xna::Framework::Graphics::BlendState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::SamplerState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::DepthStencilState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::RasterizerState*>(nullptr), ::ProjectZ::InGame::Graphics::Resources::RoundedCornerEffect, ::System::Nullable<::Microsoft::Xna::Framework::Matrix>((::Microsoft::Xna::Framework::Matrix)(::Microsoft::Xna::Framework::Matrix::CreateScale(this->get__scale()))));
    ::ProjectZ::InGame::Graphics::Resources::RoundedCornerEffect->get_Parameters()->get_Item(__S(13))->SetValue(this->get__scale());
    ::ProjectZ::InGame::Graphics::Resources::RoundedCornerEffect->get_Parameters()->get_Item(__S(14))->SetValue(3.0f);
    bool userCustomAlpha = ::ProjectZ::Game1::GameManager->InGameOverlay->get_UserCustomAlpha();
    ::Microsoft::Xna::Framework::Color backColor = (((!userCustomAlpha) && ::ProjectZ::InGame::Things::GameSettings::DisableUiBlur) ? ::Microsoft::Xna::Framework::Color(::ProjectZ::Game1::GameManager->InGameOverlay->InventoryBackgroundColorBot, 1.0f) : ::ProjectZ::Game1::GameManager->InGameOverlay->InventoryBackgroundColorBot);
    ::ProjectZ::InGame::Graphics::Resources::RoundedCornerEffect->get_Parameters()->get_Item(__S(11))->SetValue((this->_backgroundTop).Width);
    ::ProjectZ::InGame::Graphics::Resources::RoundedCornerEffect->get_Parameters()->get_Item(__S(12))->SetValue((this->_backgroundTop).Height);
    spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprWhite, this->_backgroundTop, backColor);
    ::ProjectZ::InGame::Graphics::Resources::RoundedCornerEffect->get_Parameters()->get_Item(__S(11))->SetValue((this->_backgroundBottom).Width);
    ::ProjectZ::InGame::Graphics::Resources::RoundedCornerEffect->get_Parameters()->get_Item(__S(12))->SetValue((this->_backgroundBottom).Height);
    spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprWhite, this->_backgroundBottom, backColor);
    if ((static_cast<::System::Object*>(::ProjectZ::Game1::GameManager->GetItem(__S(98))) == static_cast<::System::Object*>(nullptr)))
    {
        this->DrawBackground(spriteBatch, ::Microsoft::Xna::Framework::Point::get_Zero(), ::Microsoft::Xna::Framework::Rectangle(((this->_mapRectangle).X + ((this->_mapRectangle).Width / 2)), ((this->_mapRectangle).get_Bottom() - 5), 4, 2), 1.0f);
    }
    if ((static_cast<::System::Object*>(::ProjectZ::Game1::GameManager->GetItem(__S(99))) == static_cast<::System::Object*>(nullptr)))
    {
        this->DrawBackground(spriteBatch, ::Microsoft::Xna::Framework::Point::get_Zero(), ::Microsoft::Xna::Framework::Rectangle(((this->_compassRectangle).X + ((this->_compassRectangle).Width / 2)), ((this->_compassRectangle).get_Bottom() - 5), 4, 2), 1.0f);
    }
    if ((static_cast<::System::Object*>(::ProjectZ::Game1::GameManager->GetItem(__S(100))) == static_cast<::System::Object*>(nullptr)))
    {
        this->DrawBackground(spriteBatch, ::Microsoft::Xna::Framework::Point::get_Zero(), ::Microsoft::Xna::Framework::Rectangle(((this->_stonebreakRectangle).X + ((this->_stonebreakRectangle).Width / 2)), ((this->_stonebreakRectangle).get_Bottom() - 5), 4, 2), 1.0f);
    }
    if ((static_cast<::System::Object*>(::ProjectZ::Game1::GameManager->GetItem(__S(101))) == static_cast<::System::Object*>(nullptr)))
    {
        this->DrawBackground(spriteBatch, ::Microsoft::Xna::Framework::Point::get_Zero(), ::Microsoft::Xna::Framework::Rectangle(((this->_nightmareKeyPosition).X + ((this->_nightmareKeyPosition).Width / 2)), ((this->_nightmareKeyPosition).get_Bottom() - 5), 4, 2), 1.0f);
    }
    if ((static_cast<::System::Object*>(::ProjectZ::Game1::GameManager->GetItem(__S(102))) == static_cast<::System::Object*>(nullptr)))
    {
        this->DrawBackground(spriteBatch, ::Microsoft::Xna::Framework::Point::get_Zero(), ::Microsoft::Xna::Framework::Rectangle(((this->_smallKeyPosition).X + ((this->_smallKeyPosition).Width / 2)), ((this->_smallKeyPosition).get_Bottom() - 5), 4, 2), 1.0f);
    }
    spriteBatch->End();
    spriteBatch->Begin(static_cast<::Microsoft::Xna::Framework::Graphics::SpriteSortMode>(0), static_cast<::Microsoft::Xna::Framework::Graphics::BlendState*>(nullptr), ::Microsoft::Xna::Framework::Graphics::SamplerState::PointClamp, static_cast<::Microsoft::Xna::Framework::Graphics::DepthStencilState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::RasterizerState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::Effect*>(nullptr), ::System::Nullable<::Microsoft::Xna::Framework::Matrix>((::Microsoft::Xna::Framework::Matrix)(::Microsoft::Xna::Framework::Matrix::CreateScale(this->get__scale()))));
    ::Microsoft::Xna::Framework::Point offset = ::Microsoft::Xna::Framework::Point(0, 0);
    ::ProjectZ::InGame::Graphics::ItemDrawHelper::DrawItemWithInfo(spriteBatch, ::ProjectZ::Game1::GameManager->GetItem(__S(98)), offset, this->_mapRectangle, 1, ::Microsoft::Xna::Framework::Color::get_White(), false);
    ::ProjectZ::InGame::Graphics::ItemDrawHelper::DrawItemWithInfo(spriteBatch, ::ProjectZ::Game1::GameManager->GetItem(__S(99)), offset, this->_compassRectangle, 1, ::Microsoft::Xna::Framework::Color::get_White(), false);
    ::ProjectZ::InGame::Graphics::ItemDrawHelper::DrawItemWithInfo(spriteBatch, ::ProjectZ::Game1::GameManager->GetItem(__S(100)), offset, this->_stonebreakRectangle, 1, ::Microsoft::Xna::Framework::Color::get_White(), false);
    ::ProjectZ::InGame::Graphics::ItemDrawHelper::DrawItemWithInfo(spriteBatch, ::ProjectZ::Game1::GameManager->GetItem(__S(101)), offset, this->_nightmareKeyPosition, 1, ::Microsoft::Xna::Framework::Color::get_White(), false);
    ::ProjectZ::InGame::Graphics::ItemDrawHelper::DrawItemWithInfo(spriteBatch, ::ProjectZ::Game1::GameManager->GetItem(__S(102)), offset, this->_smallKeyPosition, 1, ::Microsoft::Xna::Framework::Color::get_White(), false);
    int32_t level = 0;
    bool hasMap = (static_cast<::System::Object*>(::ProjectZ::Game1::GameManager->GetItem(__S(98))) != static_cast<::System::Object*>(nullptr));
    bool hasCompass = (static_cast<::System::Object*>(::ProjectZ::Game1::GameManager->GetItem(__S(99))) != static_cast<::System::Object*>(nullptr));
    while (true)
    {
        ::System::String* name = ::System::String::Concat(::System::String::Concat(::ProjectZ::Game1::GameManager->MapManager->CurrentMap->LocationName, __S(97)), ::System::ToStr(level));
        ::ProjectZ::InGame::Things::GameManager_MiniMap* normalMap{};
        if ((!::ProjectZ::Game1::GameManager->DungeonMaps->TryGetValue(name, normalMap)))
        {
            break;
        }
        ::ProjectZ::InGame::Things::GameManager_MiniMap* dungeonMap = ([&]() -> ::ProjectZ::InGame::Things::GameManager_MiniMap* { auto __t1 = this->GetAlternativeMap(name); return __t1 != nullptr ? (::ProjectZ::InGame::Things::GameManager_MiniMap*)__t1 : normalMap; }());
        int32_t posX = ((this->_mapPosition).X + dungeonMap->OffsetX);
        int32_t posY = ((this->_mapPosition).Y + dungeonMap->OffsetY);
        {
            int32_t y = 0;
            for (; (y < dungeonMap->Tiles->GetLength(1)); (y++))
            {
                {
                    int32_t x = 0;
                    for (; (x < dungeonMap->Tiles->GetLength(0)); (x++))
                    {
                        int32_t tileIndex = int32_t{};
                        if (((!(normalMap->Tiles->at(x, y)).DiscoveryState) && ((dungeonMap->Tiles->at(x, y)).TileIndex > 4)))
                        {
                            (tileIndex = (hasMap ? this->_mapTile : this->_undiscoveredTile));
                        }
                        else
                        {
                            (tileIndex = (dungeonMap->Tiles->at(x, y)).TileIndex);
                        }
                        spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::get_SprMiniMap(), ::Microsoft::Xna::Framework::Rectangle((posX + (x * this->_tileWidth)), (posY + (y * this->_tileHeight)), this->_tileWidth, this->_tileHeight), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(::Microsoft::Xna::Framework::Rectangle(((this->_recMap).X + ((tileIndex - 1) * (this->_tileWidth + 2))), (this->_recMap).Y, this->_tileWidth, this->_tileHeight))), ::Microsoft::Xna::Framework::Color::get_White());
                        if (hasCompass)
                        {
                            (tileIndex = (dungeonMap->Tiles->at(x, y)).HintTileIndex);
                            if ((tileIndex > 0))
                            {
                                if (::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s((dungeonMap->Tiles->at(x, y)).HintKey), __S(73)))
                                {
                                    continue;
                                }
                                spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::get_SprMiniMap(), ::Microsoft::Xna::Framework::Rectangle((posX + (x * this->_tileWidth)), (posY + (y * this->_tileHeight)), this->_tileWidth, this->_tileHeight), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(::Microsoft::Xna::Framework::Rectangle(((this->_hintMap).X + ((tileIndex - 1) * (this->_tileWidth + 2))), (this->_hintMap).Y, this->_tileWidth, this->_tileHeight))), ::Microsoft::Xna::Framework::Color::get_White());
                            }
                        }
                    }
                }
            }
        }
        if (::System::String::op_Equality(::ProjectZ::Game1::GameManager->MapManager->CurrentMap->LocationFullName, name))
        {
            ::Microsoft::Xna::Framework::Vector2 position = ::Microsoft::Xna::Framework::Vector2(static_cast<float>(((posX + ((::ProjectZ::Game1::GameManager->PlayerDungeonPosition).X * 8)) + 1)), static_cast<float>(((posY + ((::ProjectZ::Game1::GameManager->PlayerDungeonPosition).Y * 8)) + 1)));
            this->_animationPlayer->Draw(spriteBatch, position, ::Microsoft::Xna::Framework::Color::get_White());
        }
        (level++);
    }
    spriteBatch->End();
}

auto ::ProjectZ::InGame::Overlay::DungeonOverlay::GetAlternativeMap(::System::String* name) -> ::ProjectZ::InGame::Things::GameManager_MiniMap* {
    ::System::String* mapName = ::System::String::Concat(name, ::ProjectZ::Game1::GameManager->SaveManager->GetString_s_s(::System::String::Concat(name, __S(103)), __S(0)));
    ::ProjectZ::InGame::Things::GameManager_MiniMap* altMap{};
    ::ProjectZ::Game1::GameManager->DungeonMaps->TryGetValue(mapName, altMap);
    return altMap;
}

auto ::ProjectZ::InGame::Overlay::DungeonOverlay::DrawBackground(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch, ::Microsoft::Xna::Framework::Point offset, ::Microsoft::Xna::Framework::Rectangle rectangle, float radius) -> void {
    ::ProjectZ::InGame::Graphics::Resources::RoundedCornerEffect->get_Parameters()->get_Item(__S(14))->SetValue(radius);
    ::ProjectZ::InGame::Graphics::Resources::RoundedCornerEffect->get_Parameters()->get_Item(__S(11))->SetValue((rectangle).Width);
    ::ProjectZ::InGame::Graphics::Resources::RoundedCornerEffect->get_Parameters()->get_Item(__S(12))->SetValue((rectangle).Height);
    spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprWhite, ::Microsoft::Xna::Framework::Rectangle(((offset).X + (rectangle).X), ((offset).Y + (rectangle).Y), (rectangle).Width, (rectangle).Height), (::Microsoft::Xna::Framework::Color::get_Black() * 0.25f));
}

auto ::ProjectZ::InGame::Overlay::DungeonOverlay::get__scale() -> float {
    return ::ProjectZ::Game1::GameManager->InGameOverlay->get_Scale();
}

// ---- DeleteSaveSlotPage.cs
auto ::ProjectZ::InGame::Pages::DeleteSaveSlotPage::__ctor(int32_t width, int32_t height) -> ::ProjectZ::InGame::Pages::DeleteSaveSlotPage* {
    this->::ProjectZ::InGame::Interface::InterfacePage::__ctor();
    {
        (this->_confirmLayout = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t1->Size = ::Microsoft::Xna::Framework::Point(width, height)); (__t1->Selectable = true); return __t1; }()));
        this->_confirmLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(([&]() -> ::ProjectZ::InGame::Interface::InterfaceButton* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceButton>())->__ctor_Point_Point_s_BFunction(::Microsoft::Xna::Framework::Point(170, 36), ::Microsoft::Xna::Framework::Point(5, 5), __S(3135), static_cast<::System::Delegate<void(::ProjectZ::InGame::Interface::InterfaceElement*)>*>(nullptr)); (__t2->Selectable = false); return __t2; }())));
        ::ProjectZ::InGame::Interface::InterfaceListLayout* yesNoLayout = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t3 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t3->Size = ::Microsoft::Xna::Framework::Point(200, 30)); (__t3->HorizontalMode = true); (__t3->Selectable = true); return __t3; }());
        yesNoLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>((::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceButton>())->__ctor_Point_Point_s_BFunction(::Microsoft::Xna::Framework::Point(82, 26), ::Microsoft::Xna::Framework::Point(3, 0), __S(3136), ::System::Delegate<void(::ProjectZ::InGame::Interface::InterfaceElement*)>::New({static_cast<::System::Object*>(this)}, [=, this](::ProjectZ::InGame::Interface::InterfaceElement* element) -> void
            {
                this->OnClickDeleteYes();
                return;
            }))));
        yesNoLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>((::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceButton>())->__ctor_Point_Point_s_BFunction(::Microsoft::Xna::Framework::Point(82, 26), ::Microsoft::Xna::Framework::Point(3, 0), __S(3137), ::System::Delegate<void(::ProjectZ::InGame::Interface::InterfaceElement*)>::New({static_cast<::System::Object*>(this)}, [=, this](::ProjectZ::InGame::Interface::InterfaceElement* element) -> void
            {
                this->OnClickDeleteNo();
                return;
            }))));
        this->_confirmLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(yesNoLayout));
    }
    (this->PageLayout = static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_confirmLayout));
    return this;
}

auto ::ProjectZ::InGame::Pages::DeleteSaveSlotPage::OnLoad(::System::Collections::Generic::Dictionary<::System::String*, ::System::Object*>* intent) -> void {
    this->::ProjectZ::InGame::Interface::InterfacePage::OnLoad(intent);
    this->_confirmLayout->Deselect(false);
    this->_confirmLayout->Select(::ProjectZ::InGame::Interface::InterfaceElement_Directions::Right, false);
}

auto ::ProjectZ::InGame::Pages::DeleteSaveSlotPage::Update(::ProjectZ::InGame::Controls::CButtons pressedButtons, ::Microsoft::Xna::Framework::GameTime* gameTime) -> void {
    this->::ProjectZ::InGame::Interface::InterfacePage::Update(pressedButtons, gameTime);
    if (::ProjectZ::InGame::Controls::ControlHandler::ButtonPressed(::ProjectZ::InGame::Controls::ControlHandler::CancelButton, false))
    {
        this->Abort();
    }
}

auto ::ProjectZ::InGame::Pages::DeleteSaveSlotPage::OnClickDeleteYes() -> void {
    ::System::Collections::Generic::Dictionary<::System::String*, ::System::Object*>* intent = ::System::gc_new<::System::Collections::Generic::Dictionary<::System::String*, ::System::Object*>>();
    intent->Add(__S(3138), ::System::box<bool>(true));
    intent->Add(__S(3139), ::System::box<bool>(true));
    ::ProjectZ::Game1::UiPageManager->PopPage(intent, ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::Fade, ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::Fade, false);
}

auto ::ProjectZ::InGame::Pages::DeleteSaveSlotPage::OnClickDeleteNo() -> void {
    this->Abort();
}

auto ::ProjectZ::InGame::Pages::DeleteSaveSlotPage::Abort() -> void {
    ::System::Collections::Generic::Dictionary<::System::String*, ::System::Object*>* intent = ::System::gc_new<::System::Collections::Generic::Dictionary<::System::String*, ::System::Object*>>();
    intent->Add(__S(3138), ::System::box<bool>(true));
    ::ProjectZ::Game1::UiPageManager->PopPage(intent, ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::Fade, ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::Fade, false);
}

// ---- PageTooltip.cs
auto ::ProjectZ::InGame::Interface::PageTooltip::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch, ::System::String* text) -> void {
    (::ProjectZ::InGame::Interface::PageTooltip::paddingX = (10.0f * ::ProjectZ::InGame::Interface::PageTooltip::get_tooltip_scale()));
    (::ProjectZ::InGame::Interface::PageTooltip::paddingY = (10.0f * ::ProjectZ::InGame::Interface::PageTooltip::get_tooltip_scale()));
    (::ProjectZ::InGame::Interface::PageTooltip::widthScale = 0.85f);
    (::ProjectZ::InGame::Interface::PageTooltip::borderThickness = ((::ProjectZ::InGame::Interface::PageTooltip::get_tooltip_scale() == 1.0f) ? 1 : static_cast<int32_t>((2.0f * ::ProjectZ::InGame::Interface::PageTooltip::get_tooltip_scale()))));
    float menuWidth = (static_cast<float>((::ProjectZ::InGame::Things::Values::MinWidth - 32)) * ::ProjectZ::InGame::Interface::PageTooltip::get_tooltip_scale());
    float menuHeight = (static_cast<float>((::ProjectZ::InGame::Things::Values::get_MinHeight() - (::ProjectZ::Game1::get_PlatformPresentation()->get_UseCompactMenus() ? 16 : 32))) * ::ProjectZ::InGame::Interface::PageTooltip::get_tooltip_scale());
    float menuX = ((static_cast<float>(::ProjectZ::Game1::WindowWidth) - menuWidth) / 2.0f);
    float menuY = ((static_cast<float>(::ProjectZ::Game1::WindowHeight) - menuHeight) / 2.0f);
    float boxWidth = (menuWidth * ::ProjectZ::InGame::Interface::PageTooltip::widthScale);
    ::System::Collections::Generic::List<::System::String*>* wrappedLines = ::ProjectZ::InGame::Interface::PageTooltip::WrapText(text, (boxWidth - (::ProjectZ::InGame::Interface::PageTooltip::paddingX * 2.0f)));
    float lineHeight = (static_cast<float>(::ProjectZ::InGame::Graphics::DrawHelper::get_LineSpacing()) * ::ProjectZ::InGame::Interface::PageTooltip::get_tooltip_scale());
    float extraPadding = ((::ProjectZ::InGame::Interface::PageTooltip::get_tooltip_scale() == 1.0f) ? ::ProjectZ::InGame::Interface::PageTooltip::paddingY : (::ProjectZ::InGame::Interface::PageTooltip::paddingY * 2.0f));
    float reduceYPadding = 0.0f;
    if (::System::String::op_Equality(::ProjectZ::Game1::LanguageManager->CurrentLanguageCode, __S(56)))
    {
        (lineHeight *= 1.25f);
        (reduceYPadding = (-(4.0f * ::ProjectZ::InGame::Interface::PageTooltip::get_tooltip_scale())));
    }
    float textBlockHeight = (static_cast<float>(wrappedLines->get_Count()) * lineHeight);
    float boxHeight = ((textBlockHeight + ::ProjectZ::InGame::Interface::PageTooltip::paddingY) + static_cast<float>((::ProjectZ::InGame::Interface::PageTooltip::borderThickness * 2)));
    float maxBoxHeight = (menuHeight * 0.75f);
    (boxHeight = ::Microsoft::Xna::Framework::MathHelper::Min(boxHeight, maxBoxHeight));
    float boxX = (menuX + ((menuWidth - boxWidth) / 2.0f));
    float boxY = (menuY + ((menuHeight - boxHeight) / 2.0f));
    ::Microsoft::Xna::Framework::Rectangle boxRect = ::Microsoft::Xna::Framework::Rectangle(static_cast<int32_t>(boxX), static_cast<int32_t>(boxY), static_cast<int32_t>(boxWidth), static_cast<int32_t>(boxHeight));
    spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprWhite, ::Microsoft::Xna::Framework::Rectangle(((boxRect).X - ::ProjectZ::InGame::Interface::PageTooltip::borderThickness), ((boxRect).Y - ::ProjectZ::InGame::Interface::PageTooltip::borderThickness), ((boxRect).Width + (::ProjectZ::InGame::Interface::PageTooltip::borderThickness * 2)), ::ProjectZ::InGame::Interface::PageTooltip::borderThickness), (::ProjectZ::InGame::Interface::PageTooltip::borderColor * ::ProjectZ::InGame::Interface::PageTooltip::borderAlpha));
    spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprWhite, ::Microsoft::Xna::Framework::Rectangle(((boxRect).X - ::ProjectZ::InGame::Interface::PageTooltip::borderThickness), (boxRect).get_Bottom(), ((boxRect).Width + (::ProjectZ::InGame::Interface::PageTooltip::borderThickness * 2)), ::ProjectZ::InGame::Interface::PageTooltip::borderThickness), (::ProjectZ::InGame::Interface::PageTooltip::borderColor * ::ProjectZ::InGame::Interface::PageTooltip::borderAlpha));
    spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprWhite, ::Microsoft::Xna::Framework::Rectangle(((boxRect).X - ::ProjectZ::InGame::Interface::PageTooltip::borderThickness), (boxRect).Y, ::ProjectZ::InGame::Interface::PageTooltip::borderThickness, (boxRect).Height), (::ProjectZ::InGame::Interface::PageTooltip::borderColor * ::ProjectZ::InGame::Interface::PageTooltip::borderAlpha));
    spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprWhite, ::Microsoft::Xna::Framework::Rectangle((boxRect).get_Right(), (boxRect).Y, ::ProjectZ::InGame::Interface::PageTooltip::borderThickness, (boxRect).Height), (::ProjectZ::InGame::Interface::PageTooltip::borderColor * ::ProjectZ::InGame::Interface::PageTooltip::borderAlpha));
    spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprWhite, boxRect, (::ProjectZ::InGame::Interface::PageTooltip::backgroundColor * ::ProjectZ::InGame::Interface::PageTooltip::backgroundAlpha));
    float startY = ((static_cast<float>((boxRect).Y) + ::ProjectZ::InGame::Interface::PageTooltip::paddingY) + ((((static_cast<float>((boxRect).Height) - (::ProjectZ::InGame::Interface::PageTooltip::paddingY * 2.0f)) - reduceYPadding) - textBlockHeight) / 2.0f));
    for (::System::String* line : ::System::iter(*(wrappedLines)))
    {
        ::Microsoft::Xna::Framework::Vector2 lineSize = (::ProjectZ::InGame::Graphics::DrawHelper::MeasureString(line) * ::ProjectZ::InGame::Interface::PageTooltip::get_tooltip_scale());
        float lineX = ((static_cast<float>((boxRect).X) + ::ProjectZ::InGame::Interface::PageTooltip::paddingX) + (((static_cast<float>((boxRect).Width) - (::ProjectZ::InGame::Interface::PageTooltip::paddingX * 2.0f)) - (lineSize).X) / 2.0f));
        ::ProjectZ::InGame::Graphics::DrawHelper::DrawString_SpriteBatch_s_Vector2_Color_f_Vector2_f_SpriteEffects_f(spriteBatch, line, ::Microsoft::Xna::Framework::Vector2(lineX, startY), ::ProjectZ::InGame::Interface::InterfaceElement::MainTextColor, 0.0f, ::Microsoft::Xna::Framework::Vector2::get_Zero(), ::ProjectZ::InGame::Interface::PageTooltip::get_tooltip_scale(), static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0), 0.0f);
        (startY += lineHeight);
    }
}

auto ::ProjectZ::InGame::Interface::PageTooltip::WrapText(::System::String* text, float maxLineWidth) -> ::System::Collections::Generic::List<::System::String*>* {
    ::System::Collections::Generic::List<::System::String*>* lines = ::System::gc_new<::System::Collections::Generic::List<::System::String*>>();
    ::System::String* currentLine = __S(0);
    if (::System::String::op_Equality(::ProjectZ::Game1::LanguageManager->CurrentLanguageCode, __S(56)))
    {
        for (char16_t c : ::System::iter(*(text)))
        {
            ::System::String* testLine = ::System::String::Concat(currentLine, ::System::ToStr(c));
            float lineWidth = ((::ProjectZ::InGame::Graphics::DrawHelper::MeasureString(testLine)).X * ::ProjectZ::InGame::Interface::PageTooltip::get_tooltip_scale());
            if ((lineWidth > maxLineWidth))
            {
                if ((!::System::String::IsNullOrEmpty(currentLine)))
                {
                    lines->Add(currentLine);
                }
                (currentLine = ::System::Prim<char16_t>::ToString(c));
            }
            else
            {
                (currentLine = testLine);
            }
        }
    }
    else
    {
        ::System::Array<::System::String*>* words = text->Split((char16_t)32, static_cast<::System::StringSplitOptions>(0));
        for (::System::String* word : ::System::iter(*(words)))
        {
            ::System::String* testLine = (::System::String::IsNullOrEmpty(currentLine) ? word : ::System::String::Concat(::System::String::Concat(currentLine, __S(363)), word));
            float lineWidth = ((::ProjectZ::InGame::Graphics::DrawHelper::MeasureString(testLine)).X * ::ProjectZ::InGame::Interface::PageTooltip::get_tooltip_scale());
            if ((lineWidth > maxLineWidth))
            {
                if ((!::System::String::IsNullOrEmpty(currentLine)))
                {
                    lines->Add(currentLine);
                }
                (currentLine = word);
            }
            else
            {
                (currentLine = testLine);
            }
        }
    }
    if ((!::System::String::IsNullOrEmpty(currentLine)))
    {
        lines->Add(currentLine);
    }
    return lines;
}

auto ::ProjectZ::InGame::Interface::PageTooltip::GetTooltipIndex(::ProjectZ::InGame::Interface::InterfaceListLayout* interfaceList, ::ProjectZ::InGame::Interface::InterfaceListLayout* contentLayout, ::System::Collections::Generic::List<::System::String*>* tooltipList) -> ::System::String* {
    if ((interfaceList->get_SelectionIndex() == 2))
    {
        return ::ProjectZ::Game1::LanguageManager->GetString(__S(3112), __S(38), false, false);
    }
    int32_t index_ = contentLayout->get_SelectionIndex();
    ::System::String* tooltip = __S(3113);
    {
        int32_t i = 0;
        for (; (i < tooltipList->get_Count()); (i++))
        {
            if ((i == index_))
            {
                (tooltip = ::ProjectZ::Game1::LanguageManager->GetString(tooltipList->get_Item(i), __S(38), false, false));
            }
        }
    }
    return tooltip;
}

auto ::ProjectZ::InGame::Interface::PageTooltip::get_tooltip_scale() -> float {
    return ::ProjectZ::Game1::UiPageManager->get_MenuScale();
}

auto ::ProjectZ::InGame::Interface::PageTooltip::get_Font() -> ::Microsoft::Xna::Framework::Graphics::SpriteFont* {
    return ::ProjectZ::InGame::Graphics::Resources::get_GameFont();
}

// ---- GraphicsSettingsPage.cs
auto ::ProjectZ::InGame::Pages::GraphicsSettingsPage::__ctor(int32_t width, int32_t height) -> ::ProjectZ::InGame::Pages::GraphicsSettingsPage* {
    this->_tooltips = ::System::gc_new<::System::Collections::Generic::List<::System::String*>>();
    this->::ProjectZ::InGame::Interface::InterfacePage::__ctor();
    (this->EnableTooltips = true);
    int32_t buttonWidth = 320;
    int32_t buttonHeight = 14;
    int32_t sliderHeight = 12;
    (this->_graphicsSettingsLayout = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t1->Size = ::Microsoft::Xna::Framework::Point(width, (height - 12))); (__t1->Selectable = true); return __t1; }()));
    this->_graphicsSettingsLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>((::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceLabel>())->__ctor_SpriteFont_s_Point_Point(::ProjectZ::InGame::Graphics::Resources::GameHeaderFont, __S(3377), ::Microsoft::Xna::Framework::Point(buttonWidth, static_cast<int32_t>((static_cast<double>(height) * ::ProjectZ::InGame::Things::Values::MenuHeaderSize))), ::Microsoft::Xna::Framework::Point(0, 0))));
    (this->_contentLayout = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t2->Size = ::Microsoft::Xna::Framework::Point(width, (static_cast<int32_t>((static_cast<double>(height) * ::ProjectZ::InGame::Things::Values::MenuContentSize)) - 12))); (__t2->Selectable = true); (__t2->ContentAlignment = ::ProjectZ::InGame::Interface::InterfaceElement_Gravities::Top); (__t2->Scrollable = true); return __t2; }()));
    (this->_sliderSeqAmplifier = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceSlider* { auto __t12 = ([&]() { auto __t3 = __S(3378); auto __t4 = buttonWidth; auto __t5 = sliderHeight; auto __t6 = ::Microsoft::Xna::Framework::Point(1, 2); auto __t7 = 0; auto __t8 = 3; auto __t9 = 1; auto __t10 = ::ProjectZ::InGame::Things::GameSettings::SeqScaleAmplify; auto __t11 = ::System::Delegate<void(int32_t)>::New({}, [=](int32_t number) -> void
        {
            (::ProjectZ::InGame::Things::GameSettings::SeqScaleAmplify = number);
            return;
        }); return (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceSlider>())->__ctor_s_i_i_Point_i_i_i_i_BFunction(__t3, __t4, __t5, __t6, __t7, __t8, __t9, __t10, __t11); }()); (__t12->SetString = ::System::Delegate<::System::String*(int32_t)>::New({static_cast<::System::Object*>(this)}, [=, this](int32_t number) -> ::System::String*
        {
            return this->SequenceScaleSliderAdjustmentString(number);
        })); return __t12; }()));
    this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_sliderSeqAmplifier));
    this->_tooltips->Add(__S(3379));
    (this->_toggleColorCorrection = ([&]() { auto __t13 = ::Microsoft::Xna::Framework::Point(buttonWidth, buttonHeight); auto __t14 = ::Microsoft::Xna::Framework::Point(5, 2); auto __t15 = __S(3380); auto __t16 = ::ProjectZ::InGame::Things::GameSettings::ColorCorrection; auto __t17 = ::System::Delegate<void(bool)>::New({}, [=](bool newState) -> void
        {
            (::ProjectZ::InGame::Things::GameSettings::ColorCorrection = newState);
            return;
        }); auto __t18 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); auto __t19 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); return ::ProjectZ::InGame::Interface::InterfaceToggle::GetToggleButton(__t13, __t14, __t15, __t16, __t17, __t18, __t19); }()));
#ifndef __3DS__   // 3DS port (hand edit) [menus]: option without effect or PC-only on the 3DS
    this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_toggleColorCorrection));
    this->_tooltips->Add(__S(3381));
#endif
    (this->_toggleDynamicShadows = ([&]() { auto __t20 = ::Microsoft::Xna::Framework::Point(buttonWidth, buttonHeight); auto __t21 = ::Microsoft::Xna::Framework::Point(5, 2); auto __t22 = __S(3382); auto __t23 = ::ProjectZ::InGame::Things::GameSettings::EnableShadows; auto __t24 = ::System::Delegate<void(bool)>::New({}, [=](bool newState) -> void
        {
            (::ProjectZ::InGame::Things::GameSettings::EnableShadows = newState);
            return;
        }); auto __t25 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); auto __t26 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); return ::ProjectZ::InGame::Interface::InterfaceToggle::GetToggleButton(__t20, __t21, __t22, __t23, __t24, __t25, __t26); }()));
#ifndef __3DS__   // 3DS port (hand edit) [menus]: option without effect or PC-only on the 3DS
    this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_toggleDynamicShadows));
    this->_tooltips->Add(__S(3383));
#endif
    (this->_toggleFogEffects = ([&]() { auto __t27 = ::Microsoft::Xna::Framework::Point(buttonWidth, buttonHeight); auto __t28 = ::Microsoft::Xna::Framework::Point(5, 2); auto __t29 = __S(3384); auto __t30 = ::ProjectZ::InGame::Things::GameSettings::FogEffects; auto __t31 = ::System::Delegate<void(bool)>::New({}, [=](bool newState) -> void
        {
            (::ProjectZ::InGame::Things::GameSettings::FogEffects = newState);
            return;
        }); auto __t32 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); auto __t33 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); return ::ProjectZ::InGame::Interface::InterfaceToggle::GetToggleButton(__t27, __t28, __t29, __t30, __t31, __t32, __t33); }()));
    this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_toggleFogEffects));
    this->_tooltips->Add(__S(3385));
    (this->_toggleGlobalLighting = ([&]() { auto __t34 = ::Microsoft::Xna::Framework::Point(buttonWidth, buttonHeight); auto __t35 = ::Microsoft::Xna::Framework::Point(5, 2); auto __t36 = __S(3386); auto __t37 = ::ProjectZ::InGame::Things::GameSettings::GlobalLights; auto __t38 = ::System::Delegate<void(bool)>::New({}, [=](bool newState) -> void
        {
            (::ProjectZ::InGame::Things::GameSettings::GlobalLights = newState);
            return;
        }); auto __t39 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); auto __t40 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); return ::ProjectZ::InGame::Interface::InterfaceToggle::GetToggleButton(__t34, __t35, __t36, __t37, __t38, __t39, __t40); }()));
    this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_toggleGlobalLighting));
    this->_tooltips->Add(__S(3387));
    (this->_toggleObjectLighting = ([&]() { auto __t41 = ::Microsoft::Xna::Framework::Point(buttonWidth, buttonHeight); auto __t42 = ::Microsoft::Xna::Framework::Point(5, 2); auto __t43 = __S(3388); auto __t44 = ::ProjectZ::InGame::Things::GameSettings::ObjectLights; auto __t45 = ::System::Delegate<void(bool)>::New({}, [=](bool newState) -> void
        {
            (::ProjectZ::InGame::Things::GameSettings::ObjectLights = newState);
            return;
        }); auto __t46 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); auto __t47 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); return ::ProjectZ::InGame::Interface::InterfaceToggle::GetToggleButton(__t41, __t42, __t43, __t44, __t45, __t46, __t47); }()));
#ifndef __3DS__   // 3DS port (hand edit) [menus]: option without effect or PC-only on the 3DS
    this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_toggleObjectLighting));
    this->_tooltips->Add(__S(3389));
#endif
    (this->_toggleScreenShake = ([&]() { auto __t48 = ::Microsoft::Xna::Framework::Point(buttonWidth, buttonHeight); auto __t49 = ::Microsoft::Xna::Framework::Point(5, 2); auto __t50 = __S(3390); auto __t51 = ::ProjectZ::InGame::Things::GameSettings::ScreenShake; auto __t52 = ::System::Delegate<void(bool)>::New({}, [=](bool newState) -> void
        {
            (::ProjectZ::InGame::Things::GameSettings::ScreenShake = newState);
            return;
        }); auto __t53 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); auto __t54 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); return ::ProjectZ::InGame::Interface::InterfaceToggle::GetToggleButton(__t48, __t49, __t50, __t51, __t52, __t53, __t54); }()));
    this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_toggleScreenShake));
    this->_tooltips->Add(__S(3391));
    (this->_toggleExScreenShake = ([&]() { auto __t55 = ::Microsoft::Xna::Framework::Point(buttonWidth, buttonHeight); auto __t56 = ::Microsoft::Xna::Framework::Point(5, 2); auto __t57 = __S(3392); auto __t58 = ::ProjectZ::InGame::Things::GameSettings::ExScreenShake; auto __t59 = ::System::Delegate<void(bool)>::New({}, [=](bool newState) -> void
        {
            (::ProjectZ::InGame::Things::GameSettings::ExScreenShake = newState);
            return;
        }); auto __t60 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); auto __t61 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); return ::ProjectZ::InGame::Interface::InterfaceToggle::GetToggleButton(__t55, __t56, __t57, __t58, __t59, __t60, __t61); }()));
    this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_toggleExScreenShake));
    this->_tooltips->Add(__S(3393));
    (this->_toggleClassicSprites = ::ProjectZ::InGame::Interface::InterfaceToggle::GetToggleButton(::Microsoft::Xna::Framework::Point(buttonWidth, buttonHeight), ::Microsoft::Xna::Framework::Point(5, 2), __S(3394), ::ProjectZ::InGame::Things::GameSettings::ClassicSprites, ::System::Delegate<void(bool)>::New({static_cast<::System::Object*>(this)}, [=, this](bool newState) -> void
        {
            this->PressButtonToggleClassicItemSprites(newState);
            return;
        }), ::System::Nullable<::Microsoft::Xna::Framework::Color>(), ::System::Nullable<::Microsoft::Xna::Framework::Color>()));
    this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_toggleClassicSprites));
    this->_tooltips->Add(__S(3395));
    (this->_bottomBar = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t62 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t62->Size = ::Microsoft::Xna::Framework::Point(width, static_cast<int32_t>((static_cast<double>(height) * ::ProjectZ::InGame::Things::Values::MenuFooterSize)))); (__t62->Selectable = true); (__t62->HorizontalMode = true); return __t62; }()));
    this->_bottomBar->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>((::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceButton>())->__ctor_Point_Point_s_BFunction(::Microsoft::Xna::Framework::Point(100, 18), ::Microsoft::Xna::Framework::Point(2, 4), __S(3197), ::System::Delegate<void(::ProjectZ::InGame::Interface::InterfaceElement*)>::New({}, [=](::ProjectZ::InGame::Interface::InterfaceElement* element) -> void
        {
            ::ProjectZ::Game1::UiPageManager->PopPage(static_cast<::System::Collections::Generic::Dictionary<::System::String*, ::System::Object*>*>(nullptr), ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::RightToLeft, ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::RightToLeft, false);
            return;
        }))));
    this->_graphicsSettingsLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_contentLayout));
    this->_graphicsSettingsLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_bottomBar));
    (this->PageLayout = static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_graphicsSettingsLayout));
    return this;
}

auto ::ProjectZ::InGame::Pages::GraphicsSettingsPage::SetSeqScaleAmplifier(int32_t value) -> void {
    this->_sliderSeqAmplifier->SetValue(value);
}

auto ::ProjectZ::InGame::Pages::GraphicsSettingsPage::SetColorCorrection(bool state) -> void {
    this->_toggleColorCorrection->get_Toggle()->SetValue(state);
}

auto ::ProjectZ::InGame::Pages::GraphicsSettingsPage::SetDynamicShadows(bool state) -> void {
    this->_toggleDynamicShadows->get_Toggle()->SetValue(state);
}

auto ::ProjectZ::InGame::Pages::GraphicsSettingsPage::SetForestFogEffects(bool state) -> void {
    this->_toggleFogEffects->get_Toggle()->SetValue(state);
}

auto ::ProjectZ::InGame::Pages::GraphicsSettingsPage::SetGlobalLighting(bool state) -> void {
    this->_toggleGlobalLighting->get_Toggle()->SetValue(state);
}

auto ::ProjectZ::InGame::Pages::GraphicsSettingsPage::SetObjectLighting(bool state) -> void {
    this->_toggleObjectLighting->get_Toggle()->SetValue(state);
}

auto ::ProjectZ::InGame::Pages::GraphicsSettingsPage::SetCamScreenShake(bool state) -> void {
    this->_toggleScreenShake->get_Toggle()->SetValue(state);
}

auto ::ProjectZ::InGame::Pages::GraphicsSettingsPage::SetCamExScreenShake(bool state) -> void {
    this->_toggleExScreenShake->get_Toggle()->SetValue(state);
}

auto ::ProjectZ::InGame::Pages::GraphicsSettingsPage::SetClassicSprites(bool state) -> void {
    this->_toggleClassicSprites->get_Toggle()->SetValue(state);
}

auto ::ProjectZ::InGame::Pages::GraphicsSettingsPage::OnLoad(::System::Collections::Generic::Dictionary<::System::String*, ::System::Object*>* intent) -> void {
    this->_bottomBar->Deselect(false);
    this->_bottomBar->Select(::ProjectZ::InGame::Interface::InterfaceElement_Directions::Left, false);
    this->_bottomBar->Deselect(false);
    this->PageLayout->Deselect(false);
    this->PageLayout->Select(::ProjectZ::InGame::Interface::InterfaceElement_Directions::Top, false);
}

auto ::ProjectZ::InGame::Pages::GraphicsSettingsPage::Update(::ProjectZ::InGame::Controls::CButtons pressedButtons, ::Microsoft::Xna::Framework::GameTime* gameTime) -> void {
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

auto ::ProjectZ::InGame::Pages::GraphicsSettingsPage::SequenceScaleSliderAdjustmentString(int32_t number) -> ::System::String* {
    return ::System::String::Concat(__S(3396), ::System::ToStr(number));
}

auto ::ProjectZ::InGame::Pages::GraphicsSettingsPage::PressButtonToggleClassicItemSprites(bool newState) -> void {
    (::ProjectZ::InGame::Things::GameSettings::ClassicSprites = newState);
    ::ProjectZ::InGame::GameObjects::ObjLink* Link = ::ProjectZ::InGame::Map::MapManager::ObjLink;
    ::ProjectZ::InGame::GameObjects::Things::ObjBoomerang* Boomerang = ::ProjectZ::InGame::Map::MapManager::ObjLink->Boomerang;
    if (((static_cast<::System::Object*>(Link) != static_cast<::System::Object*>(nullptr)) && (static_cast<::System::Object*>(Boomerang) != static_cast<::System::Object*>(nullptr))))
    {
        Boomerang->ToggleAnimator(newState);
    }
    ::ProjectZ::Game1::GameManager->ItemManager->Load();
}

auto ::ProjectZ::InGame::Pages::GraphicsSettingsPage::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch, ::Microsoft::Xna::Framework::Vector2 position, float height, float alpha) -> void {
    this->::ProjectZ::InGame::Interface::InterfacePage::Draw(spriteBatch, position, height, alpha);
    if (this->_showTooltip)
    {
        ::System::String* tooltipText = ::ProjectZ::InGame::Interface::PageTooltip::GetTooltipIndex(this->_graphicsSettingsLayout, this->_contentLayout, this->_tooltips);
        ::ProjectZ::InGame::Interface::PageTooltip::Draw(spriteBatch, tooltipText);
    }
}

// ---- MapData.cs
auto ::ProjectZ::InGame::SaveLoad::MapData::AddObject(::ProjectZ::InGame::Map::Map* map, ::ProjectZ::InGame::GameObjects::GameObjectItem* gameObject, bool altList) -> void {
    if (::System::String::op_Equality(gameObject->Index, __S(2040)))
    {
        (map->Is2dMap = true);
    }
    if (altList)
    {
        map->Objects->ObjectListB->Add(gameObject);
    }
    else
    {
        map->Objects->ObjectList->Add(gameObject);
    }
}

auto ::ProjectZ::InGame::SaveLoad::MapData::GetParameterArray(::System::String* objectId) -> ::System::Array<::System::Object*>* {
    ::System::Array<::System::Object*>* objParameter = ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->get_Item(objectId)->Parameter;
    if ((static_cast<::System::Object*>(objParameter) == static_cast<::System::Object*>(nullptr)))
    {
        return ::System::Array<::System::Object*>::New(3);
    }
    ::System::Array<::System::Object*>* outParameter = ::System::Array<::System::Object*>::New((objParameter->get_Length() + 3));
    {
        int32_t i = 0;
        for (; (i < objParameter->get_Length()); (i++))
        {
            ::System::Object* parameter = objParameter->at(i);
            ::System::ArrayBase* recArray{};
            if ((((recArray = dynamic_cast<::System::ArrayBase*>(parameter)) != nullptr)))
            {
                (outParameter->at((i + 3)) = recArray->Clone());
            }
            else
            {
                (outParameter->at((i + 3)) = parameter);
            }
        }
    }
    return outParameter;
}

auto ::ProjectZ::InGame::SaveLoad::MapData::StringToParameter(::System::String* objectIndex, ::System::Array<::System::String*>* parameters) -> ::System::Array<::System::Object*>* {
    if ((::System::String::op_Equality(objectIndex, static_cast<::System::String*>(nullptr)) || (!::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->ContainsKey(objectIndex))))
    {
        return static_cast<::System::Array<::System::Object*>*>(nullptr);
    }
    ::System::Array<::System::Object*>* parameterArray = ::ProjectZ::InGame::SaveLoad::MapData::GetParameterArray(objectIndex);
    (parameterArray->at(1) = ::System::box<int32_t>(::System::Convert::ToInt32(parameters->at(1))));
    (parameterArray->at(2) = ::System::box<int32_t>(::System::Convert::ToInt32(parameters->at(2))));
    if ((parameters->get_Length() <= 3))
    {
        return parameterArray;
    }
    int32_t parCount = ::System::Math::Min(parameters->get_Length(), parameterArray->get_Length());
    {
        int32_t i = 3;
        for (; (i < parCount); (i++))
        {
            if ((parameters->at(i)->get_Length() > 0))
            {
                (parameterArray->at(i) = ::ProjectZ::InGame::SaveLoad::MapData::ConvertToObject(parameters->at(i), ::ProjectZ::InGame::GameObjects::GameObjectTemplates::GameObjectParameter->get_Item(objectIndex)->at(i)->get_ParameterType()));
            }
        }
    }
    return parameterArray;
}

auto ::ProjectZ::InGame::SaveLoad::MapData::GetParameter(::System::String* objectIndex, ::System::Array<::System::String*>* parameters) -> ::System::Array<::System::Object*>* {
    if ((::System::String::op_Equality(objectIndex, static_cast<::System::String*>(nullptr)) || (!::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->ContainsKey(objectIndex))))
    {
        return static_cast<::System::Array<::System::Object*>*>(nullptr);
    }
    ::System::Array<::System::Object*>* parameterArray = ::ProjectZ::InGame::SaveLoad::MapData::GetParameterArray(objectIndex);
    if ((static_cast<::System::Object*>(parameters) == static_cast<::System::Object*>(nullptr)))
    {
        return parameterArray;
    }
    int32_t length = ::Microsoft::Xna::Framework::MathHelper::Min(parameters->get_Length(), (parameterArray->get_Length() - 3));
    {
        int32_t i = 0;
        for (; (i < length); (i++))
        {
            if ((parameters->at(i)->get_Length() > 0))
            {
                (parameterArray->at((i + 3)) = ::ProjectZ::InGame::SaveLoad::MapData::ConvertToObject(parameters->at(i), ::ProjectZ::InGame::GameObjects::GameObjectTemplates::GameObjectParameter->get_Item(objectIndex)->at((i + 3))->get_ParameterType()));
            }
        }
    }
    return parameterArray;
}

auto ::ProjectZ::InGame::SaveLoad::MapData::ConvertToObject(::System::String* strInput, ::System::Type* outputType) -> ::System::Object* {
    ::System::Object* output = static_cast<::System::Object*>(nullptr);
    if ((outputType == ::System::TypeOf<bool>()))
    {
        bool boolOutput{};
        ::System::Prim<bool>::TryParse(strInput, boolOutput);
        (output = ::System::box<bool>(boolOutput));
    }
    else
    {
        if ((outputType == ::System::TypeOf<int32_t>()))
        {
            int32_t intOutput{};
            ::System::Prim<int32_t>::TryParse(strInput, intOutput);
            (output = ::System::box<int32_t>(intOutput));
        }
        else
        {
            if ((outputType == ::System::TypeOf<float>()))
            {
                float floatOutput{};
                ::System::Prim<float>::TryParse(strInput, static_cast<::System::Globalization::NumberStyles>(167), static_cast<::System::IFormatProvider*>(::System::Globalization::CultureInfo::get_InvariantCulture()), floatOutput);
                (output = ::System::box<float>(floatOutput));
            }
            else
            {
                if ((outputType == ::System::TypeOf<::System::String>()))
                {
                    (output = static_cast<::System::Object*>(strInput));
                }
                else
                {
                    if ((outputType == ::System::TypeOf<::Microsoft::Xna::Framework::Rectangle>()))
                    {
                        ::System::Array<::System::String*>* split = strInput->Split((char16_t)46, static_cast<::System::StringSplitOptions>(0));
                        ::Microsoft::Xna::Framework::Rectangle outRectangle = ::Microsoft::Xna::Framework::Rectangle(0, 0, 0, 0);
                        if ((split->get_Length() == 4))
                        {
                            if ((split->at(0)->get_Length() > 0))
                            {
                                ::System::Prim<int32_t>::TryParse(split->at(0), (outRectangle).X);
                            }
                            if ((split->at(1)->get_Length() > 0))
                            {
                                ::System::Prim<int32_t>::TryParse(split->at(1), (outRectangle).Y);
                            }
                            if ((split->at(2)->get_Length() > 0))
                            {
                                ::System::Prim<int32_t>::TryParse(split->at(2), (outRectangle).Width);
                            }
                            if ((split->at(3)->get_Length() > 0))
                            {
                                ::System::Prim<int32_t>::TryParse(split->at(3), (outRectangle).Height);
                            }
                        }
                        (output = ::System::box<::Microsoft::Xna::Framework::Rectangle>(outRectangle));
                    }
                    else
                    {
                        (output = static_cast<::System::Object*>(nullptr));
                    }
                }
            }
        }
    }
    return output;
}

auto ::ProjectZ::InGame::SaveLoad::MapData::GetObjectString(int32_t index_, ::System::String* objectIndex, ::System::Array<::System::Object*>* parameter) -> ::System::String* {
    ::System::String* strOutput = __S(0);
    ::System::Array<::System::Object*>* originalParameter = ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->get_Item(objectIndex)->Parameter;
    {
        int32_t i = 1;
        for (; (i < parameter->get_Length()); (i++))
        {
            if (((i < 3) || (!::ProjectZ::InGame::SaveLoad::MapData::ParameterEqual(parameter->at(i), originalParameter->at((i - 3))))))
            {
                if (((::System::is_boxed<bool>(parameter->at(i)) || ::System::is_boxed<int32_t>(parameter->at(i))) || (dynamic_cast<::System::String*>(parameter->at(i)) != nullptr)))
                {
                    (strOutput = ::System::String::Concat(strOutput, ::System::ToStr(parameter->at(i))));
                }
                else
                {
                    if (::System::is_boxed<float>(parameter->at(i)))
                    {
                        (strOutput = ::System::String::Concat(strOutput, ::System::Prim<float>::ToString(::System::unbox<float>(parameter->at(i)), static_cast<::System::IFormatProvider*>(::System::Globalization::CultureInfo::get_InvariantCulture()))));
                    }
                    else
                    {
                        ::System::Object* __t1{};
                        ::Microsoft::Xna::Framework::Rectangle rectangle{};
                        if ((::System::try_unbox<::Microsoft::Xna::Framework::Rectangle>((__t1 = parameter->at(i)), rectangle)))
                        {
                            (strOutput = ::System::String::Concat(strOutput, ::System::String::Concat(::System::String::Concat(::System::String::Concat(::System::String::Concat(::System::String::Concat(::System::String::Concat(::System::ToStr((rectangle).X), __S(8)), ::System::ToStr((rectangle).Y)), __S(8)), ::System::ToStr((rectangle).Width)), __S(8)), ::System::ToStr((rectangle).Height))));
                        }
                    }
                }
            }
            if ((i < (parameter->get_Length() - 1)))
            {
                (strOutput = ::System::String::Concat(strOutput, __S(3524)));
            }
        }
    }
    return ::System::String::Concat(::System::String::Concat(::System::ToStr(index_), __S(3524)), strOutput);
}

auto ::ProjectZ::InGame::SaveLoad::MapData::ParameterEqual(::System::Object* parameterOne, ::System::Object* parameterTwo) -> bool {
    if (((parameterOne == static_cast<::System::Object*>(nullptr)) && (parameterTwo == static_cast<::System::Object*>(nullptr))))
    {
        return true;
    }
    if (((parameterOne == static_cast<::System::Object*>(nullptr)) || (parameterTwo == static_cast<::System::Object*>(nullptr))))
    {
        return false;
    }
    if ((parameterOne->GetType() != parameterTwo->GetType()))
    {
        return false;
    }
    if (((((((((::System::is_boxed<bool>(parameterOne) || ::System::is_boxed<int32_t>(parameterOne)) || ::System::is_boxed<float>(parameterOne)) || (dynamic_cast<::System::String*>(parameterOne) != nullptr)) || ::System::is_boxed<::Microsoft::Xna::Framework::Vector2>(parameterOne)) || ::System::is_boxed<::Microsoft::Xna::Framework::Rectangle>(parameterOne)) || ::System::is_boxed<::Microsoft::Xna::Framework::Color>(parameterOne)) || (dynamic_cast<::Microsoft::Xna::Framework::Graphics::Texture2D*>(parameterOne) != nullptr)) || ::System::is_boxed<::ProjectZ::InGame::Things::Values_CollisionTypes>(parameterOne)))
    {
        return parameterOne->Equals(parameterTwo);
    }
    else
    {
        if ((dynamic_cast<::System::Array<::Microsoft::Xna::Framework::Rectangle>*>(parameterOne) != nullptr))
        {
            if ((::System::cast<::System::Array<::Microsoft::Xna::Framework::Rectangle>>(parameterOne)->get_Length() != ::System::cast<::System::Array<::Microsoft::Xna::Framework::Rectangle>>(parameterTwo)->get_Length()))
            {
                return false;
            }
            {
                int32_t i = 0;
                for (; (i < ::System::cast<::System::Array<::Microsoft::Xna::Framework::Rectangle>>(parameterOne)->get_Length()); (i++))
                {
                    if ((::System::cast<::System::Array<::Microsoft::Xna::Framework::Rectangle>>(parameterOne)->at(i) != ::System::cast<::System::Array<::Microsoft::Xna::Framework::Rectangle>>(parameterTwo)->at(i)))
                    {
                        return false;
                    }
                }
            }
        }
    }
    return true;
}


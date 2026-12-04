// Generated. Do not edit.
#include "types_impl.h"
// ---- UiCheckBox.cs
auto ::ProjectZ::Base::UI::UiCheckBox::__ctor(::Microsoft::Xna::Framework::Rectangle rectangle, ::Microsoft::Xna::Framework::Graphics::SpriteFont* font, ::System::String* text, ::System::String* elementId, ::System::String* screen, bool currentState, ::System::Delegate<void(::ProjectZ::Base::UI::UiElement*)>* update, ::System::Delegate<void(::ProjectZ::Base::UI::UiElement*)>* click) -> ::ProjectZ::Base::UI::UiCheckBox* {
    this->_border = 4;
    this->::ProjectZ::Base::UI::UiElement::__ctor(elementId, screen);
    (this->Rectangle = ::Microsoft::Xna::Framework::Rectangle((((rectangle).X + (rectangle).Height) + 5), (rectangle).Y, (((rectangle).Width - (rectangle).Height) - 5), (rectangle).Height));
    (this->_checkBox = ::Microsoft::Xna::Framework::Rectangle((rectangle).X, (rectangle).Y, (rectangle).Height, (rectangle).Height));
    (this->_checkBoxFill = ::Microsoft::Xna::Framework::Rectangle(((this->_checkBox).X + this->_border), ((this->_checkBox).Y + this->_border), ((this->_checkBox).Width - (this->_border * 2)), ((this->_checkBox).Height - (this->_border * 2))));
    this->set_Label(text);
    (this->CurrentState = currentState);
    (this->UpdateFunction = update);
    (this->ClickFunction = click);
    (this->Font = font);
    ::Microsoft::Xna::Framework::Vector2 labelSize = this->Font->MeasureString(this->get_Label());
    (this->_textBoxPosition = ::Microsoft::Xna::Framework::Vector2(static_cast<float>(static_cast<int32_t>((static_cast<float>(((this->Rectangle).X + ((this->Rectangle).Width / 2))) - ((labelSize).X / 2.0f)))), static_cast<float>(static_cast<int32_t>((static_cast<float>(((this->Rectangle).Y + ((this->Rectangle).Height / 2))) - ((labelSize).Y / 2.0f))))));
    return this;
}

auto ::ProjectZ::Base::UI::UiCheckBox::Update() -> void {
    this->::ProjectZ::Base::UI::UiElement::Update();
    if ((((this->ClickFunction != static_cast<::System::Delegate<void(::ProjectZ::Base::UI::UiElement*)>*>(nullptr)) && ::ProjectZ::Base::InputHandler::MouseLeftPressed_0()) && this->Selected))
    {
        (this->CurrentState = (!this->CurrentState));
        this->ClickFunction->Invoke(static_cast<::ProjectZ::Base::UI::UiElement*>(this));
    }
}

auto ::ProjectZ::Base::UI::UiCheckBox::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprWhite, this->Rectangle, (this->Selected ? this->FontColor : this->BackgroundColor));
    spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprWhite, this->_checkBox, this->BackgroundColor);
    if (this->CurrentState)
    {
        spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprWhite, this->_checkBoxFill, this->FontColor);
    }
    spriteBatch->DrawString(this->Font, this->get_Label(), this->_textBoxPosition, (this->Selected ? this->BackgroundColor : this->FontColor));
}

// ---- AnimationHelper.cs
auto ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::OffsetDirection(int32_t direction, int32_t offset) -> int32_t {
    (direction += offset);
    if ((direction >= 4))
    {
        (direction %= 4);
    }
    if ((direction < 0))
    {
        (direction += 4);
    }
    return direction;
}

auto ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::GetDirection(::Microsoft::Xna::Framework::Vector2 direction, float rotationOffset) -> int32_t {
    if ((direction == ::Microsoft::Xna::Framework::Vector2::get_Zero()))
    {
        return 0;
    }
    float degree = ::Microsoft::Xna::Framework::MathHelper::ToDegrees(static_cast<float>((::System::Math::Atan2(static_cast<double>((direction).Y), static_cast<double>((direction).X)) + static_cast<double>(rotationOffset))));
    while ((degree >= 360.0f))
    {
        (degree -= 360.0f);
    }
    return static_cast<int32_t>((degree / 90.0f));
}

auto ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::RotateVector(::Microsoft::Xna::Framework::Vector2 input, float angle) -> ::Microsoft::Xna::Framework::Vector2 {
    return ::Microsoft::Xna::Framework::Vector2(static_cast<float>(((::System::Math::Cos(static_cast<double>(angle)) * static_cast<double>((input).X)) - (::System::Math::Sin(static_cast<double>(angle)) * static_cast<double>((input).Y)))), static_cast<float>(((::System::Math::Sin(static_cast<double>(angle)) * static_cast<double>((input).X)) + (::System::Math::Cos(static_cast<double>(angle)) * static_cast<double>((input).Y)))));
}

auto ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::MoveToTarget_f_f_f(float currentValue, float targetValue, float maxAmount) -> float {
    if ((::System::Math::Abs((currentValue - targetValue)) < maxAmount))
    {
        return targetValue;
    }
    if ((currentValue < targetValue))
    {
        (currentValue += maxAmount);
    }
    if ((currentValue > targetValue))
    {
        (currentValue -= maxAmount);
    }
    return currentValue;
}

auto ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::MoveToTarget_Vector2_Vector2_f(::Microsoft::Xna::Framework::Vector2 currentVelocity, ::Microsoft::Xna::Framework::Vector2 targetVelocity, float maxAmount) -> ::Microsoft::Xna::Framework::Vector2 {
    ::Microsoft::Xna::Framework::Vector2 direction = (targetVelocity - currentVelocity);
    if (((direction).Length() <= maxAmount))
    {
        return targetVelocity;
    }
    (direction).Normalize();
    ::Microsoft::Xna::Framework::Vector2 newVelocity = (currentVelocity + (direction * maxAmount));
    return newVelocity;
}

// ---- AiDamageState.cs
auto ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState::__ctor(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* body, ::ProjectZ::InGame::GameObjects::Base::Components::AiComponent* aiComponent, ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite, int32_t lives, int32_t dropIndex, bool hasDamageState, bool hasBurnState, int32_t cooldownTime) -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState* {
    this->HitMultiplierX = 5.0f;
    this->HitMultiplierY = 5.0f;
    this->IsActive = true;
    this->MoveBody = true;
    this->DeathAnimation = true;
    this->PlayHitSound = true;
    this->PlayDeathSound = true;
    this->PlayDeathExplosions = true;
    this->DropTableIndex = 0;
    this->SpawnPowerups = true;
    this->ExplosionWidth = 32;
    this->ExplosionHeight = 32;
    this->_deathCount = -1000.0f;
    (this->_gameObject = gameObject);
    (this->_body = body);
    (this->_aiComponent = aiComponent);
    (this->_sprite = sprite);
    (this->_normalShader = sprite->SpriteShader);
    (this->CurrentLives = lives);
    (this->DropTableIndex = dropIndex);
    (this->HasDamageState = hasDamageState);
    (this->_hasBurnState = hasBurnState);
    (this->_cooldownTime = cooldownTime);
    (this->OnDeath = ([&]() { auto __t1 = this; return ::System::Delegate<void(bool)>::Method((intptr_t)7, __t1, [__t1](bool __a0) -> void { __t1->BaseOnDeath(__a0); }); }()));
    (this->DamageSpriteShader = ::ProjectZ::InGame::Graphics::Resources::DamageSpriteShader0);
    this->_aiComponent->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((this->DamageTrigger = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(cooldownTime, ([&]() { auto __t2 = this; return ::System::Delegate<void(double)>::Method((intptr_t)8, __t2, [__t2](double __a0) -> void { __t2->DamageTick(__a0); }); }()), ([&]() { auto __t3 = this; return ::System::Delegate<void()>::Method((intptr_t)9, __t3, [__t3]() -> void { __t3->FinishDamage(); }); }()), true))));
    if (hasDamageState)
    {
        this->_aiComponent->States->Add(__S(677), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0());
    }
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateKnockBack = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateKnockBack->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((this->_knockbackCountdown = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(cooldownTime, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)10, __t4, [__t4]() -> void { __t4->FinishKnockback(); }); }()), true))));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* statePieceOfPower = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t6 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)11, __t5, [__t5]() -> void { __t5->UpdatePieceOfPower(); }); }())); (__t6->Init = ([&]() { auto __t7 = this; return ::System::Delegate<void()>::Method((intptr_t)12, __t7, [__t7]() -> void { __t7->InitPieceOfPower(); }); }())); return __t6; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateBurning = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t9 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t8 = this; return ::System::Delegate<void()>::Method((intptr_t)13, __t8, [__t8]() -> void { __t8->UpdateBurning(); }); }())); (__t9->Init = ([&]() { auto __t10 = this; return ::System::Delegate<void()>::Method((intptr_t)14, __t10, [__t10]() -> void { __t10->InitBurning(); }); }())); return __t9; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateDamageDeath = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t11 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t11->Init = ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->OnDeath->Invoke(false);
            return;
        })); return __t11; }());
    this->_aiComponent->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((this->_deathCountdown = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(cooldownTime, ([&]() { auto __t12 = this; return ::System::Delegate<void(double)>::Method((intptr_t)15, __t12, [__t12](double __a0) -> void { __t12->DeathTick(__a0); }); }()), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->DeathTick(0.0);
            return;
        }), true))));
    this->_aiComponent->States->Add(__S(678), stateKnockBack);
    this->_aiComponent->States->Add(__S(391), statePieceOfPower);
    if (hasBurnState)
    {
        this->_aiComponent->States->Add(__S(679), stateBurning);
    }
    this->_aiComponent->States->Add(__S(680), stateDamageDeath);
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState::AddBossDamageState(::System::Delegate<void()>* deathAnimationEnd) -> void {
    (this->OnDeath = ([&]() { auto __t1 = this; return ::System::Delegate<void(bool)>::Method((intptr_t)16, __t1, [__t1](bool __a0) -> void { __t1->OnDeathBoss(__a0); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateDeath = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t2 = this; return ::System::Delegate<void()>::Method((intptr_t)17, __t2, [__t2]() -> void { __t2->UpdateDeath(); }); }()));
    stateDeath->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(2970, ([&]() { auto __t3 = this; return ::System::Delegate<void(double)>::Method((intptr_t)18, __t3, [__t3](double __a0) -> void { __t3->UpdateBlink(__a0); }); }()), deathAnimationEnd, true)));
    this->_aiComponent->States->Add(__S(681), stateDeath);
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState::IsInDamageState() -> bool {
    return ((((this->DamageTrigger->CurrentTime > 0.0) || ::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(678))) || ::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(679))) || ::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(391)));
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState::HitKnockBack(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, bool pieceOfPower, bool blink) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if (((!this->IsActive) || this->IsInDamageState()))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    if ((static_cast<::System::Object*>(this->_body) == static_cast<::System::Object*>(nullptr)))
    {
        (pieceOfPower = false);
    }
    this->_aiComponent->ChangeState((pieceOfPower ? __S(391) : __S(678)), false);
    (this->_damageBlink = blink);
    this->DamageTrigger->OnInit();
    if ((static_cast<::System::Object*>(this->_body) != static_cast<::System::Object*>(nullptr)))
    {
        if ((pieceOfPower && (!::ProjectZ::InGame::Things::GameSettings::NoDamageLaunch)))
        {
            ((this->_body->Velocity).X = ((direction).X * 3.0f));
            ((this->_body->Velocity).Y = ((direction).Y * 3.0f));
        }
        else
        {
            ((this->_body->Velocity).X = ((direction).X * this->HitMultiplierX));
            ((this->_body->Velocity).Y = ((direction).Y * this->HitMultiplierY));
        }
    }
    (this->_returnState = true);
    return ::ProjectZ::InGame::Things::Values_HitCollision::Enemy;
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState::IsStunHit(::ProjectZ::InGame::Things::HitType hitType) -> bool {
    ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* hittable = dynamic_cast<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent*>(this->_gameObject->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index));
    if ((static_cast<::System::Object*>(hittable) == static_cast<::System::Object*>(nullptr)))
    {
        return false;
    }
    return (((((hitType == ::ProjectZ::InGame::Things::HitType::Hookshot) && hittable->StunHookshot) || ((hitType == ::ProjectZ::InGame::Things::HitType::Boomerang) && hittable->StunBoomerang)) || ((hitType == ::ProjectZ::InGame::Things::HitType::ThrownObject) && hittable->StunThrown)) || ((hitType == ::ProjectZ::InGame::Things::HitType::MagicPowder) && hittable->StunPowder));
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if (::ProjectZ::InGame::Things::GameSettings::ChOneHitKills)
    {
        (damage = 1000);
    }
    if (((!this->IsActive) || this->IsInDamageState()))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    if ((static_cast<::System::Object*>(this->_body) == static_cast<::System::Object*>(nullptr)))
    {
        (pieceOfPower = false);
    }
    if ((hitType == ::ProjectZ::InGame::Things::HitType::BowWow))
    {
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(682), true, 1.0f, 0.0f, false, 0.0f);
        (this->PlayDeathSound = false);
        (this->PlayDeathExplosions = false);
        (this->DeathAnimation = false);
        this->OnDeath->Invoke(false);
        return ::ProjectZ::InGame::Things::Values_HitCollision::Enemy;
    }
    if ((((damage <= 0) && this->IgnoreZeroDamage) || (this->DamageTrigger->CurrentTime > 0.0)))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::Enemy;
    }
    if (((static_cast<::System::Object*>(this->_aiComponent->StunnedState) != static_cast<::System::Object*>(nullptr)) && this->IsStunHit(hitType)))
    {
        ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent* damageField = dynamic_cast<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent*>(this->_gameObject->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index));
        this->SetDamageState(false);
        return this->_aiComponent->StunnedState->HitStun(this->_body, damageField, direction);
    }
    (this->CurrentLives -= damage);
    if ((this->_hasBurnState && ((hitType == ::ProjectZ::InGame::Things::HitType::MagicPowder) || (hitType == ::ProjectZ::InGame::Things::HitType::MagicRod))))
    {
        if (!::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(679)))
        {
            this->_aiComponent->ChangeState(__S(679), false);
            float speedMultiply = ((hitType == ::ProjectZ::InGame::Things::HitType::MagicPowder) ? 0.125f : 0.5f);
            if ((this->MoveBody && (static_cast<::System::Object*>(this->_body) != static_cast<::System::Object*>(nullptr))))
            {
                ((this->_body->Velocity).X = (((direction).X * this->HitMultiplierX) * speedMultiply));
                ((this->_body->Velocity).Y = (((direction).Y * this->HitMultiplierY) * speedMultiply));
            }
            ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(682), true, 1.0f, 0.0f, false, 0.0f);
            ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(683), true, 1.0f, 0.0f, false, 0.0f);
            return ::ProjectZ::InGame::Things::Values_HitCollision::Enemy;
        }
    }
    if (::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(679)))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    if ((this->PlayHitSound && (!this->BossHitSound)))
    {
        if (pieceOfPower)
        {
            ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(684), true, 1.0f, 0.0f, false, 0.0f);
        }
        else
        {
            if ((damage > 0))
            {
                ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(682), true, 1.0f, 0.0f, false, 0.0f);
            }
            else
            {
                ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(194), true, 1.0f, 0.0f, false, 0.0f);
            }
        }
    }
    else
    {
        if (this->BossHitSound)
        {
            if ((this->CurrentLives <= 0))
            {
                ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(685), true, 1.0f, 0.0f, false, 0.0f);
            }
            else
            {
                if ((damage > 0))
                {
                    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(686), true, 1.0f, 0.0f, false, 0.0f);
                }
                else
                {
                    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(194), true, 1.0f, 0.0f, false, 0.0f);
                }
            }
        }
    }
    if ((pieceOfPower && (!::ProjectZ::InGame::Things::GameSettings::NoDamageLaunch)))
    {
        this->_aiComponent->ChangeState(__S(391), false);
    }
    else
    {
        if (this->HasDamageState)
        {
            (this->_returnState = true);
            this->_aiComponent->ChangeState(__S(677), false);
        }
    }
    this->DamageTrigger->OnInit();
    (this->_damageBlink = (damage > 0));
    if ((this->MoveBody && (static_cast<::System::Object*>(this->_body) != static_cast<::System::Object*>(nullptr))))
    {
        if ((pieceOfPower && (!::ProjectZ::InGame::Things::GameSettings::NoDamageLaunch)))
        {
            ((this->_body->Velocity).X = ((direction).X * 3.0f));
            ((this->_body->Velocity).Y = ((direction).Y * 3.0f));
        }
        else
        {
            ((this->_body->Velocity).X = ((direction).X * this->HitMultiplierX));
            ((this->_body->Velocity).Y = ((direction).Y * this->HitMultiplierY));
        }
    }
    if ((this->CurrentLives <= 0))
    {
        { auto __t1 = this->OnLiveZeroed; if (__t1 != nullptr) { __t1->Invoke(); } };
        this->_deathCountdown->OnInit();
        gameObject->Map->Objects->RegisterAlwaysAnimateObject(gameObject);
    }
    return ::ProjectZ::InGame::Things::Values_HitCollision::Enemy;
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState::SetDamageState(bool blink) -> void {
    (this->_damageBlink = blink);
    this->DamageTrigger->OnInit();
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState::InitPieceOfPower() -> void {
    (this->_pieceOfPower = true);
    if ((static_cast<::System::Object*>(this->_body) != static_cast<::System::Object*>(nullptr)))
    {
        (this->_bodyDrag = this->_body->Drag);
        (this->_bodyDragAir = this->_body->DragAir);
        (this->_body->Drag = 1.0f);
        (this->_body->DragAir = 1.0f);
    }
    (this->_pieceOfPowerDeathCount = 0);
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState::UpdatePieceOfPower() -> void {
    if ((!this->HasDamageState))
    {
        { auto __t1 = this->_aiComponent->States->get_Item(this->_aiComponent->LastStateId)->Update; if (__t1 != nullptr) { __t1->Invoke(); } };
    }
    if ((this->_pieceOfPowerCounter <= 0.0))
    {
        (this->_pieceOfPowerCounter = 80.0);
        ::ProjectZ::InGame::GameObjects::Effects::ObjAnimator* animation = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_i_i_s_s_b(this->_gameObject->Map, 0, 0, 0, 0, ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(687), __S(196), true);
        if ((static_cast<::System::Object*>(this->_body) != static_cast<::System::Object*>(nullptr)))
        {
            ::Microsoft::Xna::Framework::Vector3 aniOffset = ::Microsoft::Xna::Framework::Vector3((this->_body->get_OffsetX() + (this->_body->get_Width() / 2.0f)), (this->_body->get_OffsetY() + (this->_body->get_Height() / 2.0f)), 0.0f);
            animation->EntityPosition->Set_Vector3((this->_body->Position->ToVector3() + aniOffset));
        }
        else
        {
            animation->EntityPosition->Set_Vector3(this->_gameObject->EntityPosition->ToVector3());
        }
        ::ProjectZ::Game1::GameManager->MapManager->CurrentMap->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(animation));
        (this->_pieceOfPowerDeathCount++);
    }
    (this->_pieceOfPowerCounter -= static_cast<double>(::ProjectZ::Game1::DeltaTime));
    bool blockedX = false;
    bool blockedY = false;
    bool collision = false;
    if ((static_cast<::System::Object*>(this->_body) != static_cast<::System::Object*>(nullptr)))
    {
        float epsilon = 0.001f;
        float bodyVelX = (this->_body->Velocity).X;
        float bodyVelY = (this->_body->Velocity).Y;
        ::ProjectZ::InGame::Things::Values_BodyCollision lastCollision = this->_body->LastVelocityCollision;
        bool collideL = ((bodyVelX < (-epsilon)) && ((lastCollision & ::ProjectZ::InGame::Things::Values_BodyCollision::Left) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)));
        bool collideR = ((bodyVelX > epsilon) && ((lastCollision & ::ProjectZ::InGame::Things::Values_BodyCollision::Right) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)));
        (blockedX = (collideL || collideR));
        bool collideT = ((bodyVelY < (-epsilon)) && ((lastCollision & ::ProjectZ::InGame::Things::Values_BodyCollision::Top) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)));
        bool collideB = ((bodyVelY > epsilon) && ((lastCollision & ::ProjectZ::InGame::Things::Values_BodyCollision::Bottom) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)));
        (blockedY = (collideT || collideB));
        if (blockedX)
        {
            ((this->_body->Velocity).X = 0.0f);
        }
        if (blockedY)
        {
            ((this->_body->Velocity).Y = 0.0f);
        }
        bool collisionX = (blockedX && (::System::MathF::Abs(bodyVelX) > ::System::MathF::Abs(bodyVelY)));
        bool collisionY = (blockedY && (::System::MathF::Abs(bodyVelY) > ::System::MathF::Abs(bodyVelX)));
        (collision = (collisionX || collisionY));
    }
    if (((collision && (this->_pieceOfPowerDeathCount > 1)) || (this->_pieceOfPowerDeathCount > 5)))
    {
        if ((this->CurrentLives <= 0))
        {
            if ((static_cast<::System::Object*>(this->_body) != static_cast<::System::Object*>(nullptr)))
            {
                ((this->_body->Velocity).X = 0.0f);
                ((this->_body->Velocity).Y = 0.0f);
            }
            this->_deathCountdown->Stop();
            this->OnDeath->Invoke(true);
            return;
        }
        (this->_pieceOfPower = false);
        if ((static_cast<::System::Object*>(this->_body) != static_cast<::System::Object*>(nullptr)))
        {
            (this->_body->Drag = this->_bodyDrag);
            (this->_body->DragAir = this->_bodyDragAir);
        }
        this->_aiComponent->ChangeState(this->_aiComponent->LastStateId, true);
    }
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState::InitBurning() -> void {
    { auto __t1 = this->OnBurn; if (__t1 != nullptr) { __t1->Invoke(); } };
    if ((static_cast<::System::Object*>(this->_body) != static_cast<::System::Object*>(nullptr)))
    {
        (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    }
    auto burnAnimator = ::System::gc_new<::System::Cell<::ProjectZ::InGame::GameObjects::Effects::ObjBurningEffect*>>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjBurningEffect>())->__ctor(this->_gameObject->Map, 0, 0, 0, 0, false));
    burnAnimator->v->EntityPosition->Set_Vector2(this->_gameObject->EntityPosition->get_Position());
    ::Microsoft::Xna::Framework::Vector2 flameAnchor = ((static_cast<::System::Object*>(this->_body) != static_cast<::System::Object*>(nullptr)) ? ::Microsoft::Xna::Framework::Vector2(static_cast<float>((static_cast<int32_t>((this->_body->get_OffsetX() + (this->_body->get_Width() / 2.0f))) + (this->FlameOffset).X)), static_cast<float>(((static_cast<int32_t>((this->_body->get_OffsetY() + this->_body->get_Height())) - 8) + (this->FlameOffset).Y))) : ::Microsoft::Xna::Framework::Vector2(static_cast<float>((this->FlameOffset).X), static_cast<float>((-8 + (this->FlameOffset).Y))));
    burnAnimator->v->EntityPosition->SetParent(this->_gameObject->EntityPosition, flameAnchor, false);
    auto prevFrameChange = ::System::gc_new<::System::Cell<::System::Delegate<void()>*>>(burnAnimator->v->Animator->OnFrameChange);
    (burnAnimator->v->Animator->OnFrameChange = ::System::Delegate<void()>::New({prevFrameChange, burnAnimator, static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            { auto __t1002 = prevFrameChange->v; if (__t1002 != nullptr) { __t1002->Invoke(); } };
            burnAnimator->v->AnimationComponent->UpdateSprite();
            if (((static_cast<::System::Object*>(this->_aiComponent->Owner->Map) == static_cast<::System::Object*>(nullptr)) || !::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(679))))
            {
                burnAnimator->v->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(burnAnimator->v));
            }
            return;
        }));
    auto previousOnFinished = ::System::gc_new<::System::Cell<::System::Delegate<void()>*>>(burnAnimator->v->Animator->OnAnimationFinished);
    (burnAnimator->v->Animator->OnAnimationFinished = ::System::Delegate<void()>::New({previousOnFinished, static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            { auto __t1002 = previousOnFinished->v; if (__t1002 != nullptr) { __t1002->Invoke(); } };
            this->FinishBurning();
            return;
        }));
    ::ProjectZ::Game1::GameManager->MapManager->CurrentMap->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(burnAnimator->v));
    ::ProjectZ::Game1::GameManager->MapManager->CurrentMap->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(burnAnimator->v));
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState::UpdateBurning() -> void {
    if (this->UpdateLastStateFire)
    {
        { auto __t1 = this->_aiComponent->States->get_Item(this->_aiComponent->LastStateId)->Update; if (__t1 != nullptr) { __t1->Invoke(); } };
    }
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState::FinishBurning() -> void {
    this->OnDeath->Invoke(false);
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState::DamageTick(double time_) -> void {
    if (this->_damageBlink)
    {
        (this->_sprite->SpriteShader = ((::System::fmod_((static_cast<double>(this->_cooldownTime) - time_), 132.0) < 66.0) ? this->DamageSpriteShader : this->_normalShader));
    }
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState::FinishDamage() -> void {
    (this->_sprite->SpriteShader = this->_normalShader);
    if (((((this->CurrentLives > 0) && !::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(391))) && !::System::String::op_Equality(this->_aiComponent->LastStateId, __S(391))) && !::System::String::op_Equality(this->_aiComponent->LastStateId, __S(678))))
    {
        if ((this->HasDamageState && this->_returnState))
        {
            (this->_returnState = false);
            this->_aiComponent->ChangeState(this->_aiComponent->LastStateId, true);
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState::FinishKnockback() -> void {
    (this->_sprite->SpriteShader = this->_normalShader);
    this->_aiComponent->ChangeState(this->_aiComponent->LastStateId, true);
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState::DeathTick(double time_) -> void {
    if (((time_ <= 0.0) || (((((static_cast<::System::Object*>(this->_body) != static_cast<::System::Object*>(nullptr)) && (time_ < static_cast<double>((this->_cooldownTime - 175)))) && ((this->_body->Velocity).Length() < 0.5f)) && (this->HitMultiplierX > 0.0f)) && (this->HitMultiplierY > 0.0f))))
    {
        if ((this->_pieceOfPower && (static_cast<::System::Object*>(this->_body) != static_cast<::System::Object*>(nullptr))))
        {
            (this->_body->Drag = this->_bodyDrag);
            (this->_body->DragAir = this->_bodyDragAir);
        }
        this->_deathCountdown->Stop();
        this->OnDeath->Invoke(false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState::UpdateBlink(double time_) -> void {
    int32_t blinkTime = 66;
    (this->_sprite->SpriteShader = ((::System::fmod_(time_, static_cast<double>((blinkTime * 2))) >= static_cast<double>(blinkTime)) ? this->DamageSpriteShader : this->_normalShader));
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState::UpdateDeath() -> void {
    (this->_deathCount += ::ProjectZ::Game1::DeltaTime);
    if ((this->_deathCount < 100.0f))
    {
        return;
    }
    (this->_deathCount -= 100.0f);
    if (this->PlayDeathExplosions)
    {
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(685), true, 1.0f, 0.0f, false, 0.0f);
    }
    int32_t posX = (((static_cast<int32_t>(this->_gameObject->EntityPosition->get_X()) - (this->ExplosionWidth / 2)) + ::ProjectZ::Game1::RandomNumber->Next(0, this->ExplosionWidth)) - 8);
    int32_t posY = (((((static_cast<int32_t>(this->_gameObject->EntityPosition->get_Y()) - static_cast<int32_t>(this->_gameObject->EntityPosition->Z)) + this->ExplosionOffsetY) - this->ExplosionHeight) + ::ProjectZ::Game1::RandomNumber->Next(0, this->ExplosionHeight)) - 8);
    ::ProjectZ::InGame::GameObjects::Effects::ObjAnimator* explosionAnimation = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_s_s_b(this->_gameObject->Map, posX, posY, ::ProjectZ::InGame::Things::Values::LayerTop, __S(688), __S(196), true);
    this->_gameObject->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(explosionAnimation));
    this->_gameObject->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(explosionAnimation));
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState::OnDeathBoss(bool pieceOfPower) -> void {
    if (this->PlayDeathSound)
    {
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(689), true, 1.0f, 0.0f, false, 0.0f);
    }
    (this->IsActive = false);
    this->_aiComponent->ChangeState(__S(681), false);
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState::GetBodyCenter() -> ::Microsoft::Xna::Framework::Vector2 {
    if ((static_cast<::System::Object*>(this->_body) != static_cast<::System::Object*>(nullptr)))
    {
        return (this->_body->BodyBox->Box).get_Center();
    }
    return this->_gameObject->EntityPosition->get_Position();
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState::GetBodyZ() -> float {
    float posZ = ((static_cast<::System::Object*>(this->_body) != static_cast<::System::Object*>(nullptr)) ? this->_body->Position->Z : this->_gameObject->EntityPosition->Z);
    return ::System::Math::Max(posZ, 0.0f);
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState::NullifyDeathEffects(bool noItemDrops) -> void {
    if (noItemDrops)
    {
        (this->DropTableIndex = 0);
    }
    (this->SpawnPowerups = false);
    (this->PlayDeathSound = false);
    (this->DeathAnimation = false);
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState::BaseOnDeath(bool pieceOfPower) -> void {
    if ((this->_isDead || (static_cast<::System::Object*>(this->_gameObject->Map) == static_cast<::System::Object*>(nullptr))))
    {
        return;
    }
    (this->_isDead = true);
    this->_gameObject->Map->Objects->DeleteObjects->Add(this->_gameObject);
    if (this->PlayDeathSound)
    {
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(685), true, 1.0f, 0.0f, false, 0.0f);
        if (this->_pieceOfPower)
        {
            ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(690), true, 1.0f, 0.0f, false, 0.0f);
        }
    }
    ::Microsoft::Xna::Framework::Vector2 bodyCenter = this->GetBodyCenter();
    ((bodyCenter).Y += static_cast<float>(this->ExplosionOffsetY));
    if (this->DeathAnimation)
    {
        if ((!this->_pieceOfPower))
        {
            int32_t posX = static_cast<int32_t>((bodyCenter).X);
            int32_t posY = static_cast<int32_t>((bodyCenter).Y);
            ::ProjectZ::InGame::GameObjects::Effects::ObjDeathExplodeEffect* explosionAnimation = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjDeathExplodeEffect>())->__ctor(this->_gameObject->Map, posX, posY, -12, -12, false);
            ::ProjectZ::Game1::GameManager->MapManager->CurrentMap->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(explosionAnimation));
            ::ProjectZ::Game1::GameManager->MapManager->CurrentMap->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(explosionAnimation));
        }
        else
        {
            int32_t posX = static_cast<int32_t>((bodyCenter).X);
            int32_t posY = static_cast<int32_t>((bodyCenter).Y);
            ::ProjectZ::InGame::GameObjects::Effects::ObjDeathExplodeEffect* explosionAnimation = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjDeathExplodeEffect>())->__ctor(this->_gameObject->Map, posX, posY, 0, 0, true);
            ::ProjectZ::Game1::GameManager->MapManager->CurrentMap->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(explosionAnimation));
            ::ProjectZ::Game1::GameManager->MapManager->CurrentMap->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(explosionAnimation));
        }
    }
    (::ProjectZ::Game1::GameManager->KillCount++);
    (::ProjectZ::Game1::GameManager->GuardianAcornCount++);
    (::ProjectZ::Game1::GameManager->PieceOfPowerCount++);
    ::System::String* itemDrop = ::ProjectZ::InGame::Things::ItemDropTable::GetItemDrop(this->DropTableIndex, this->SpawnPowerups);
    if ((!::System::String::IsNullOrEmpty(itemDrop)))
    {
        ::ProjectZ::InGame::GameObjects::Base::GameObject* itemObject = (::System::String::op_Equality(itemDrop, __S(473)) ? static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonFairy>())->__ctor_Map_i_i_i_s(this->_gameObject->Map, static_cast<int32_t>((bodyCenter).X), static_cast<int32_t>((bodyCenter).Y), static_cast<int32_t>(this->GetBodyZ()), static_cast<::System::String*>(nullptr))) : static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjItem>())->__ctor_Map_i_i_s_s_s_s_b(this->_gameObject->Map, static_cast<int32_t>((bodyCenter).X), static_cast<int32_t>((bodyCenter).Y), __S(691), static_cast<::System::String*>(nullptr), itemDrop, static_cast<::System::String*>(nullptr), true)));
        if ((static_cast<::System::Object*>(itemObject) != static_cast<::System::Object*>(nullptr)))
        {
            { auto __t1 = this->_gameObject; if (__t1 != nullptr) { { auto __t2 = __t1->Map; if (__t2 != nullptr) { { auto __t3 = __t2->Objects; if (__t3 != nullptr) { __t3->SpawnObject_GameObject(itemObject); } }; } }; } };
            { auto __t4 = itemObject; if (__t4 != nullptr) { { auto __t5 = __t4->EntityPosition; if (__t5 != nullptr) { __t5->Set_Vector3(::Microsoft::Xna::Framework::Vector3((bodyCenter).X, (bodyCenter).Y, this->GetBodyZ())); } }; } };
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState::get_CooldownTime() -> int32_t {
    return this->_cooldownTime;
}

void ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState::set_CooldownTime(int32_t value) {
    (this->_cooldownTime = value);
    (this->DamageTrigger->StartTime = value);
    (this->_deathCountdown->StartTime = value);
    (this->_knockbackCountdown->StartTime = value);
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState::get__disableGuardianAcorn() -> bool {
    return ::ProjectZ::InGame::Map::MapManager::ObjLink->get_DisableGuardianAcorn();
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState::get__disablePieceofPower() -> bool {
    return ::ProjectZ::InGame::Map::MapManager::ObjLink->get_DisablePieceOfPower();
}

// ---- ObjButtonOrder.cs
auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjButtonOrder::__ctor(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, int32_t index_, ::System::String* strStateKey, ::System::String* strKey, bool drawSprite) -> ::ProjectZ::InGame::GameObjects::Dungeon::ObjButtonOrder* {
    this->_effectSourceRectangle = ::Microsoft::Xna::Framework::Rectangle(66, 258, 12, 12);
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map_s(map, __S(653));
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(0, 0, 16, 16));
    (this->_index = index_);
    (this->_strStateKey = strStateKey);
    (this->_strKey = strKey);
    ::ProjectZ::InGame::GameObjects::Base::Animator* animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1338), false);
    animator->Play_s(__S(96));
    if (drawSprite)
    {
        (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
        ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2(8.0f, 8.0f));
        this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    }
    (this->_collisionBox = ::ProjectZ::Base::Box(static_cast<float>((posX + 4)), static_cast<float>((posY + 4)), 0.0f, 8.0f, 8.0f, 1.0f));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1343, __t1, [__t1]() -> void { __t1->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent>())->__ctor_KeyChangeTemplate(([&]() { auto __t2 = this; return ::System::Delegate<void()>::Method((intptr_t)1344, __t2, [__t2]() -> void { __t2->KeyChanged(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent>())->__ctor_DrawTemplate_i_CPosition(([&]() { auto __t3 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)1345, __t3, [__t3](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t3->Draw(__a0); }); }()), ::ProjectZ::InGame::Things::Values::LayerBottom, this->EntityPosition)));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjButtonOrder::Update() -> void {
    if ((this->_effectCounter > 0.0f))
    {
        (this->_effectCounter -= ::ProjectZ::Game1::DeltaTime);
    }
    else
    {
        (this->_effectCounter = 0.0f);
    }
    bool isColliding = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Body()->BodyBox->Box).Intersects(this->_collisionBox);
    if ((isColliding && (!this->_wasColliding)))
    {
        if (this->_isActive)
        {
            (this->_effectCounter = 375.0f);
            ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_strStateKey, ::System::Prim<int32_t>::ToString((this->_index + 1)));
            if ((!::System::String::IsNullOrEmpty(this->_strKey)))
            {
                ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_strKey, __S(73));
            }
            ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(39), true, 1.0f, 0.0f, false, 0.0f);
        }
        else
        {
            if ((!::System::String::IsNullOrEmpty(this->_strStateKey)))
            {
                ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_strStateKey, __S(7));
            }
        }
    }
    (this->_wasColliding = isColliding);
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjButtonOrder::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    if ((this->_isActive && (static_cast<::System::Object*>(this->_sprite) != static_cast<::System::Object*>(nullptr))))
    {
        this->_sprite->Draw(spriteBatch);
    }
    if ((this->_effectCounter > 0.0f))
    {
        float radian = ((this->_effectCounter / 300.0f) * 3.1415927f);
        ::Microsoft::Xna::Framework::Vector2 offset = ::Microsoft::Xna::Framework::Vector2((-::System::MathF::Sin(radian)), ::System::MathF::Cos(radian));
        ::Microsoft::Xna::Framework::Vector2 pos0 = (::Microsoft::Xna::Framework::Vector2(((this->EntityPosition->get_X() + 8.0f) - 6.0f), ((this->EntityPosition->get_Y() + 8.0f) - 6.0f)) + (offset * 14.0f));
        spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::get_SprItem(), pos0, ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(this->_effectSourceRectangle)), ::Microsoft::Xna::Framework::Color::get_White());
        ::Microsoft::Xna::Framework::Vector2 pos1 = (::Microsoft::Xna::Framework::Vector2(((this->EntityPosition->get_X() + 8.0f) - 6.0f), ((this->EntityPosition->get_Y() + 8.0f) - 6.0f)) - (offset * 14.0f));
        spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::get_SprItem(), pos1, ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(this->_effectSourceRectangle)), ::Microsoft::Xna::Framework::Color::get_White());
    }
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjButtonOrder::KeyChanged() -> void {
    if ((!::System::String::IsNullOrEmpty(this->_strStateKey)))
    {
        ::System::String* state = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(this->_strStateKey);
        (this->_isActive = ::System::String::op_Equality(state, ::System::Prim<int32_t>::ToString(this->_index)));
    }
}

// ---- ObjDungeonBlackRoom.cs
auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonBlackRoom::__ctor(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* saveId, int32_t width, int32_t height) -> ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonBlackRoom* {
    this->_changeTime = 66;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->SprEditorImage = ::ProjectZ::InGame::Graphics::Resources::SprWhite);
    (this->EditorIconSource = ::Microsoft::Xna::Framework::Rectangle(0, 0, 16, 16));
    (this->EditorColor = (::Microsoft::Xna::Framework::Color::get_Red() * 0.75f));
    (this->_saveId = saveId);
    if (((!::System::String::IsNullOrEmpty(this->_saveId)) && ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(saveId), __S(73))))
    {
        (this->IsDead = true);
        return this;
    }
    (this->_roomRectangle = ::Microsoft::Xna::Framework::Rectangle(posX, posY, width, height));
    (this->_roomRectangleSmall = ::Microsoft::Xna::Framework::Rectangle((posX + 14), (posY + 14), (width - 28), (height - 28)));
    (this->_collisionRectangle = ::ProjectZ::Base::RectangleF(static_cast<float>((posX - 16)), static_cast<float>((posY - 16)), static_cast<float>((width + 32)), static_cast<float>((height + 32))));
    (this->_changeCount = static_cast<float>(this->_changeTime));
    if ((!::System::String::IsNullOrEmpty(this->_saveId)))
    {
        this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent>())->__ctor_KeyChangeTemplate(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1354, __t1, [__t1]() -> void { __t1->OnKeyChange(); }); }()))));
    }
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t2 = this; return ::System::Delegate<void()>::Method((intptr_t)1355, __t2, [__t2]() -> void { __t2->Update(); }); }()))));
    ([&]() { auto __t3 = ::ProjectZ::InGame::GameObjects::Base::Components::LightDrawComponent::Index; auto __t4 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::LightDrawComponent* { auto __t6 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::LightDrawComponent>())->__ctor_DrawTemplate(([&]() { auto __t5 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)1356, __t5, [__t5](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t5->DrawLight(__a0); }); }())); (__t6->Layer = ::ProjectZ::InGame::Things::Values::LightLayer2); return __t6; }())); this->AddComponent(__t3, __t4); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BlurDrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BlurDrawComponent>())->__ctor_DrawTemplate(([&]() { auto __t7 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)1357, __t7, [__t7](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t7->DrawBlur(__a0); }); }()))));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonBlackRoom::OnKeyChange() -> void {
    ::System::String* keyState = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(this->_saveId);
    if (::System::String::op_Equality(keyState, __S(73)))
    {
        (this->_isTransitioning = true);
    }
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonBlackRoom::Update() -> void {
    if (((!this->_isTransitioning) && (this->_collisionRectangle).Intersects(::ProjectZ::InGame::Map::MapManager::ObjLink->get_BodyRectangle())))
    {
        (this->_isTransitioning = true);
    }
    if (this->_isTransitioning)
    {
        (this->_changeCount -= ::ProjectZ::Game1::DeltaTime);
        if ((this->_changeCount < 0.0f))
        {
            this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
            if ((!::System::String::IsNullOrEmpty(this->_saveId)))
            {
                ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_saveId, __S(73));
            }
        }
    }
    (this->_percentage = (this->_changeCount / static_cast<float>(this->_changeTime)));
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonBlackRoom::DrawLight(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprWhite, this->_roomRectangleSmall, (::Microsoft::Xna::Framework::Color::get_Black() * this->_percentage));
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonBlackRoom::DrawBlur(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprWhite, this->_roomRectangle, (::Microsoft::Xna::Framework::Color::get_Black() * this->_percentage));
}

// ---- ObjDungeonHorseHead.cs
auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonHorseHead::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonHorseHead* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1357));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonHorseHead::__ctor_Map_i_i_s_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* strKey, int32_t direction) -> ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonHorseHead* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 13)), 0.0f));
    (this->ResetPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 13)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -16, 16, 16));
    (this->CanReset = true);
    (this->_strKey = strKey);
    (this->_direction = direction);
    (this->_upperBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -4.0f, -5.0f, 0.0f, 8.0f, 8.0f, 4.0f, true));
    (this->_lowerBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -4.0f, -5.0f, 0.0f, 8.0f, 8.0f, 4.0f, false));
    (this->_fieldRectangle = map->GetField_i_i_i(posX, posY, 15));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -4, -8, 8, 8, 14); (__t1->CollisionTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(33554561)); (__t1->MoveCollision = ([&]() { auto __t2 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)1370, __t2, [__t2](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t2->Collision(__a0); }); }())); (__t1->IgnoreInsideCollision = false); (__t1->DragAir = 0.95f); (__t1->Gravity = -0.125f); (__t1->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_i_i_i(posX, posY, 16))); return __t1; }()));
    (this->_spriteHeadUp = ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(1357)));
    (this->_spriteHeadDown = ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(1358)));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_DictAtlasEntry_CPosition_Vector2(this->_spriteHeadDown, this->EntityPosition, ::Microsoft::Xna::Framework::Vector2(-8.0f, -13.0f)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    ([&]() { auto __t3 = ::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent::Index; auto __t4 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_carriableComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent* { auto __t8 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent>())->__ctor((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CRectangle>())->__ctor_CPosition_Rectangle_b(this->EntityPosition, ::Microsoft::Xna::Framework::Rectangle(-7, -14, 14, 14), false), ([&]() { auto __t5 = this; return ::System::Delegate<::Microsoft::Xna::Framework::Vector3()>::Method((intptr_t)1371, __t5, [__t5]() -> ::Microsoft::Xna::Framework::Vector3 { return __t5->CarryInit(); }); }()), ([&]() { auto __t6 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector3)>::Method((intptr_t)1372, __t6, [__t6](::Microsoft::Xna::Framework::Vector3 __a0) -> bool { return __t6->CarryUpdate(__a0); }); }()), ([&]() { auto __t7 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Vector2)>::Method((intptr_t)1373, __t7, [__t7](::Microsoft::Xna::Framework::Vector2 __a0) -> void { __t7->CarryThrow(__a0); }); }())); (__t8->IsInstant = true); (__t8->StartGrabbing = ([&]() { auto __t9 = this; return ::System::Delegate<void()>::Method((intptr_t)1374, __t9, [__t9]() -> void { __t9->StartGrabbing(); }); }())); return __t8; }()))); this->AddComponent(__t3, __t4); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(this->_body->BodyBox, ([&]() { auto __t10 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)1375, __t10, [__t10](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t10->OnPush(__a0, __a1); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(this->_body->BodyBox, ([&]() { auto __t11 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)1376, __t11, [__t11](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t11->OnHit(__a0, __a1, __a2, __a3, __a4); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t12 = this; return ::System::Delegate<void()>::Method((intptr_t)1377, __t12, [__t12]() -> void { __t12->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent>())->__ctor(this->_sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent>())->__ctor(this->_body, this->_sprite)));
    this->DecrementUpState();
    this->UpdateSprite();
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow>())->__ctor_Map_GameObject_i_s(map, static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(924));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonHorseHead::IncrementUpState() -> void {
    if (::System::String::IsNullOrEmpty(this->_strKey))
    {
        return;
    }
    ::System::String* currentState = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(this->_strKey);
    if (!::System::String::op_Equality(currentState, __S(1359)))
    {
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_strKey, __S(1359));
    }
    else
    {
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_strKey, __S(73));
    }
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonHorseHead::DecrementUpState() -> void {
    if (::System::String::IsNullOrEmpty(this->_strKey))
    {
        return;
    }
    ::System::String* currentState = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(this->_strKey);
    if (::System::String::op_Equality(currentState, __S(1359)))
    {
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_strKey, __S(7));
    }
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonHorseHead::UpdateSprite() -> void {
    ::ProjectZ::InGame::Graphics::DictAtlasEntry* newSprite = ((this->_wasThrown || this->_isUp) ? this->_spriteHeadUp : this->_spriteHeadDown);
    this->_sprite->SetSprite(newSprite);
    ((this->_sprite->DrawOffset).X = static_cast<float>(((-(newSprite->SourceRectangle).Width) / 2)));
    (this->_sprite->SpriteEffect = static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0));
    if (((this->_direction == 1) || (this->_direction == 2)))
    {
        (this->_sprite->SpriteEffect = static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(2));
    }
    if ((this->_direction >= 2))
    {
        (this->_sprite->SpriteEffect |= static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(1));
    }
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonHorseHead::Update() -> void {
    this->UpdateSprite();
    if (this->_dropFix)
    {
        (this->_dropFix = false);
        (this->_body->IgnoreInsideCollision = true);
        (this->_body->IsActive = true);
        (this->_body->Velocity = (::Microsoft::Xna::Framework::Vector3(0.0f, -1.5f, 0.0f) * 1.0f));
        (this->_isThrown = false);
        (this->_carriableComponent->Thrown = false);
    }
    if (((!this->_wasThrown) || this->_reversal))
    {
        return;
    }
    ::ProjectZ::Base::Box outBox = ::ProjectZ::Base::Box::Empty;
    if ((((!this->Map->Is2dMap) && this->Map->Objects->Collision_Box_Box_CollisionTypes_i_i_BoxR(this->_upperBox->Box, ::ProjectZ::Base::Box::Empty, ::ProjectZ::InGame::Things::Values_CollisionTypes::Normal, 0, this->_body->Level, outBox)) && this->Map->Objects->Collision_Box_Box_CollisionTypes_i_i_BoxR(this->_lowerBox->Box, ::ProjectZ::Base::Box::Empty, ::ProjectZ::InGame::Things::Values_CollisionTypes::Normal, 0, this->_body->Level, outBox)))
    {
        switch (this->_throwDirection)
        {
        case 0:
        case 2:
        {
            ((this->_body->Velocity).X = (-(this->_body->Velocity).X));
            break;
        }
        case 1:
        case 3:
        {
            ((this->_body->Velocity).Y = (-(this->_body->Velocity).Y));
            break;
        }
        }
        (this->_reversal = true);
        (this->_throwDirection = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::OffsetDirection(this->_throwDirection, 2));
    }
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonHorseHead::StartGrabbing() -> void {
    if (this->_isThrown)
    {
        (::ProjectZ::InGame::Map::MapManager::ObjLink->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle);
    }
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonHorseHead::CarryInit() -> ::Microsoft::Xna::Framework::Vector3 {
    (this->_body->IsActive = false);
    (this->_body->IgnoreInsideCollision = false);
    return ::Microsoft::Xna::Framework::Vector3(this->EntityPosition->get_X(), this->EntityPosition->get_Y(), this->EntityPosition->Z);
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonHorseHead::CarryUpdate(::Microsoft::Xna::Framework::Vector3 newPosition) -> bool {
    if ((!(this->_fieldRectangle).Contains(::Microsoft::Xna::Framework::Vector2((newPosition).X, (newPosition).Y))))
    {
        (this->_dropFix = true);
        return false;
    }
    this->EntityPosition->Set_Vector3(::Microsoft::Xna::Framework::Vector3((newPosition).X, (newPosition).Y, ((newPosition).Z + 3.0f)));
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonHorseHead::CarryThrow(::Microsoft::Xna::Framework::Vector2 velocity) -> void {
    (this->_isThrown = true);
    (this->_carriableComponent->Thrown = true);
    (this->_throwDirection = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::GetDirection(velocity, 3.926991f));
    if (((velocity).Length() > 0.0f))
    {
        (this->_wasThrown = true);
        (this->_chessBounces = true);
        (this->_direction = ::ProjectZ::Game1::RandomNumber->Next(1, 3));
        (this->_isUp = false);
    }
    (this->_body->Velocity = (::Microsoft::Xna::Framework::Vector3((velocity).X, (velocity).Y, 0.0f) * 1.0f));
    this->Release();
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonHorseHead::Release() -> void {
    (this->_bounceCount = 0);
    (this->_body->JumpStartHeight = 0.0f);
    (this->_body->IsGrounded = false);
    (this->_body->IsActive = true);
    (this->_body->Bounciness = (this->_chessBounces ? 0.725f : 0.0f));
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonHorseHead::Collision(::ProjectZ::InGame::Things::Values_BodyCollision direction) -> void {
    if ((((direction & ::ProjectZ::InGame::Things::Values_BodyCollision::Floor) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)) && this->_chessBounces))
    {
        (this->_reversal = false);
        (this->_wasThrown = false);
        (this->_bounceCount++);
        (this->_direction = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::OffsetDirection(this->_direction, ((this->_throwDirection > 2) ? 1 : -1)));
        int32_t velocityDirection = this->_throwDirection;
        if ((this->_bounceCount == 3))
        {
            (this->_chessBounces = false);
            (this->_body->Bounciness = 0.0f);
            (velocityDirection = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::OffsetDirection(velocityDirection, ((::ProjectZ::Game1::RandomNumber->Next(0, 2) * 2) - 1)));
            if (((::ProjectZ::Game1::RandomNumber->Next(0, 4) <= 1) || this->_wasUp))
            {
                (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3::get_Zero());
                ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1116), true, 1.0f, 0.0f, false, 0.0f);
                if ((!this->_wasUp))
                {
                    this->IncrementUpState();
                }
                (this->_wasUp = true);
                (this->_isUp = true);
                if ((this->_direction == 1))
                {
                    (this->_direction = 0);
                }
                if ((this->_direction == 2))
                {
                    (this->_direction = 3);
                }
            }
            else
            {
                ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(35), true, 1.0f, 0.0f, false, 0.0f);
            }
            (this->_isThrown = false);
            (this->_carriableComponent->Thrown = false);
        }
        if ((this->_bounceCount <= 3))
        {
            ::Microsoft::Xna::Framework::Vector2 velocity = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::DirectionOffset->at(velocityDirection);
            ((this->_body->Velocity).X = ((velocity).X * 1.25f));
            ((this->_body->Velocity).Y = ((velocity).Y * 1.25f));
        }
    }
    if (((direction & static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(96)) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)))
    {
        (this->_throwDirection = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::OffsetDirection(this->_throwDirection, 2));
    }
    if (((direction & ::ProjectZ::InGame::Things::Values_BodyCollision::Horizontal) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)))
    {
        ((this->_body->Velocity).X = ((-(this->_body->Velocity).X) * 0.65f));
    }
    if (((direction & ::ProjectZ::InGame::Things::Values_BodyCollision::Vertical) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)))
    {
        ((this->_body->Velocity).Y = ((-(this->_body->Velocity).Y) * 0.65f));
    }
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonHorseHead::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* originObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if (((this->_body->Velocity).Length() < 0.1f))
    {
        ((this->_body->Velocity).X = ((direction).X * 0.25f));
        ((this->_body->Velocity).Y = ((direction).Y * 0.25f));
    }
    return ::ProjectZ::InGame::Things::Values_HitCollision::RepellingParticle;
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonHorseHead::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType pushType) -> bool {
    if ((pushType == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact))
    {
        ((this->_body->Velocity).X = ((direction).X * 0.25f));
        ((this->_body->Velocity).Y = ((direction).Y * 0.25f));
        return true;
    }
    return false;
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonHorseHead::get_Sprite() -> ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* {
    return this->_sprite;
}

// ---- EnemyCamoGoblin.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyCamoGoblin::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyCamoGoblin* {
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::CamoGoblin;
    this->_dropIndex = 2;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1101));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyCamoGoblin::__ctor_Map_i_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, int32_t color) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyCamoGoblin* {
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::CamoGoblin;
    this->_dropIndex = 2;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->ResetPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -24, 16, 24));
    (this->CanReset = true);
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)592, __t1, [__t1]() -> void { __t1->Reset(); }); }()));
    if ((color == 0))
    {
        (this->_strColor = __S(950));
        (this->_movementSpeed = 1.0f);
    }
    else
    {
        if ((color == 1))
        {
            (this->_strColor = __S(939));
            (this->_movementSpeed = 0.75f);
        }
        else
        {
            (this->_strColor = __S(1102));
            (this->_movementSpeed = 1.0f);
        }
    }
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1103), false));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition);
    (this->_animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, sprite, ::Microsoft::Xna::Framework::Vector2::get_Zero()));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -7, -14, 14, 14, 8); (__t2->HoleOnPull = ([&]() { auto __t3 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Vector2, float)>::Method((intptr_t)593, __t3, [__t3](::Microsoft::Xna::Framework::Vector2 __a0, float __a1) -> void { __t3->OnHolePull(__a0, __a1); }); }())); (__t2->CollisionTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(1048577)); (__t2->AvoidTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(130)); (__t2->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_i_i(posX, posY))); (__t2->Bounciness = 0.25f); (__t2->AbsorbPercentage = 0.75f); (__t2->Drag = 0.85f); return __t2; }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateIdle = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t5 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)594, __t4, [__t4]() -> void { __t4->UpdateIdle(); }); }())); (__t5->Init = ([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)595, __t6, [__t6]() -> void { __t6->InitIdle(); }); }())); return __t5; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateMove = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t7 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t7->Init = ([&]() { auto __t8 = this; return ::System::Delegate<void()>::Method((intptr_t)596, __t8, [__t8]() -> void { __t8->InitMove(); }); }())); return __t7; }());
    stateMove->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(([&]() { auto __t9 = this; return ::System::Delegate<void()>::Method((intptr_t)597, __t9, [__t9]() -> void { __t9->EndMove(); }); }()), 500, 800)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateSpawn = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t11 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t10 = this; return ::System::Delegate<void()>::Method((intptr_t)598, __t10, [__t10]() -> void { __t10->UpdateSpawn(); }); }())); (__t11->Init = ([&]() { auto __t12 = this; return ::System::Delegate<void()>::Method((intptr_t)599, __t12, [__t12]() -> void { __t12->InitSpawn(); }); }())); return __t11; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateWobble = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t14 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t13 = this; return ::System::Delegate<void()>::Method((intptr_t)600, __t13, [__t13]() -> void { __t13->UpdateWobble(); }); }())); (__t14->Init = ([&]() { auto __t15 = this; return ::System::Delegate<void()>::Method((intptr_t)601, __t15, [__t15]() -> void { __t15->InitWobble(); }); }())); return __t14; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateDespawn = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t17 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t16 = this; return ::System::Delegate<void()>::Method((intptr_t)602, __t16, [__t16]() -> void { __t16->UpdateDespawn(); }); }())); (__t17->Init = ([&]() { auto __t18 = this; return ::System::Delegate<void()>::Method((intptr_t)603, __t18, [__t18]() -> void { __t18->InitDespawn(); }); }())); return __t17; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateHolePull = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateHolePull->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(1000, static_cast<::System::Delegate<void(double)>*>(nullptr), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(96), false);
            return;
        }), true)));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->States->Add(__S(96), stateIdle);
    this->_aiComponent->States->Add(__S(833), stateMove);
    this->_aiComponent->States->Add(__S(752), stateSpawn);
    this->_aiComponent->States->Add(__S(803), stateWobble);
    this->_aiComponent->States->Add(__S(758), stateDespawn);
    this->_aiComponent->States->Add(__S(1085), stateHolePull);
    (this->_damageState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState* { auto __t19 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, this->_aiComponent, sprite, this->_lives, this->_dropIndex, true, true, 396); (__t19->OnBurn = ([&]() { auto __t20 = this; return ::System::Delegate<void()>::Method((intptr_t)604, __t20, [__t20]() -> void { __t20->OnBurn(); }); }())); return __t19; }()));
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiFallState>())->__ctor(this->_aiComponent, this->_body, static_cast<::System::Delegate<void()>*>(nullptr), static_cast<::System::Delegate<void()>*>(nullptr), 0);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -3.0f, -16.0f, 0.0f, 6.0f, 14.0f, 4.0f, false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -6.0f, -20.0f, 0.0f, 12.0f, 20.0f, 8.0f, false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* pushableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -6.0f, -20.0f, 0.0f, 12.0f, 20.0f, 8.0f, false);
    ([&]() { auto __t21 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t22 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent* { auto __t23 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageBox, ::ProjectZ::InGame::Things::HitType::Enemy, 2); (__t23->IsActive = false); return __t23; }()))); this->AddComponent(__t21, __t22); }());
    ([&]() { auto __t24 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t25 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* { auto __t27 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableBox, ([&]() { auto __t26 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)605, __t26, [__t26](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t26->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())); (__t27->BoomerangMultiplier = true); return __t27; }()))); this->AddComponent(__t24, __t25); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_animationComponent));
    ([&]() { auto __t28 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t29 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_pushComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(pushableBox, ([&]() { auto __t30 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)606, __t30, [__t30](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t30->OnPush(__a0, __a1); }); }())))); this->AddComponent(__t28, __t29); }());
    ([&]() { auto __t31 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index; auto __t32 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_bodyDrawComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer))); this->AddComponent(__t31, __t32); }());
    ([&]() { auto __t33 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index; auto __t34 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_shadowComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowCSpriteComponent>())->__ctor(sprite))); this->AddComponent(__t33, __t34); }());
    this->_aiComponent->ChangeState(__S(96), false);
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyCamoGoblin::Reset() -> void {
    this->_animator->Continue();
    (this->_damageField->IsActive = true);
    (this->_hitComponent->IsActive = true);
    (this->_pushComponent->IsActive = true);
    this->_aiComponent->ChangeState(__S(96), false);
    this->_aiComponent->ChangeState(__S(96), false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyCamoGoblin::OnBurn() -> void {
    this->_animator->Pause();
    (this->_damageField->IsActive = false);
    (this->_hitComponent->IsActive = false);
    (this->_pushComponent->IsActive = false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyCamoGoblin::InitIdle() -> void {
    (this->_shadowComponent->IsActive = false);
    (this->_bodyDrawComponent->Layer = ::ProjectZ::InGame::Things::Values::LayerBottom);
    this->_animator->Play_s(::System::String::Concat(__S(1104), this->_strColor));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyCamoGoblin::UpdateIdle() -> void {
    ::Microsoft::Xna::Framework::Vector2 distance = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - this->EntityPosition->get_Position());
    if ((((distance).Length() < 36.0f) && (this->_body->FieldRectangle).Contains_Vector2(::ProjectZ::InGame::Map::MapManager::ObjLink->get_CenterPosition())))
    {
        this->_aiComponent->ChangeState(__S(833), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyCamoGoblin::InitMove() -> void {
    ::Microsoft::Xna::Framework::Vector2 playerDirection = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - this->EntityPosition->get_Position());
    if ((playerDirection != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
    {
        (playerDirection).Normalize();
        (this->_body->VelocityTarget = (playerDirection * this->_movementSpeed));
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyCamoGoblin::EndMove() -> void {
    this->_aiComponent->ChangeState(__S(752), false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyCamoGoblin::InitSpawn() -> void {
    (this->_shadowComponent->IsActive = true);
    (this->_bodyDrawComponent->Layer = ::ProjectZ::InGame::Things::Values::LayerPlayer);
    this->_animator->Play_s(::System::String::Concat(__S(1105), this->_strColor));
    this->_animationComponent->set_MirroredH((this->EntityPosition->get_X() > ::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->get_X()));
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyCamoGoblin::UpdateSpawn() -> void {
    if ((!this->_animator->IsPlaying))
    {
        this->_aiComponent->ChangeState(__S(803), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyCamoGoblin::InitWobble() -> void {
    (this->_damageField->IsActive = true);
    this->_animator->Play_s(::System::String::Concat(__S(1106), this->_strColor));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyCamoGoblin::UpdateWobble() -> void {
    if ((!this->_animator->IsPlaying))
    {
        (this->_damageField->IsActive = false);
        this->_aiComponent->ChangeState(__S(758), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyCamoGoblin::InitDespawn() -> void {
    this->_animator->Play_s(::System::String::Concat(__S(1107), this->_strColor));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyCamoGoblin::UpdateDespawn() -> void {
    if ((!this->_animator->IsPlaying))
    {
        this->_aiComponent->ChangeState(__S(96), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyCamoGoblin::OnHolePull(::Microsoft::Xna::Framework::Vector2 direction, float percentage) -> void {
    this->_aiComponent->ChangeState(__S(1085), false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyCamoGoblin::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    if ((!::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(752)) && !::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(803))))
    {
        return false;
    }
    if ((type == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact))
    {
        (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3(((direction).X * 2.5f), ((direction).Y * 2.5f), (this->_body->Velocity).Z));
    }
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyCamoGoblin::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* originObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if ((this->_damageState->CurrentLives <= 0))
    {
        (this->_damageField->IsActive = false);
        (this->_hitComponent->IsActive = false);
        (this->_pushComponent->IsActive = false);
    }
    if ((!::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(752)) && !::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(803))))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    return this->_damageState->OnHit(originObject, direction, hitType, damage, pieceOfPower);
}

// ---- EnemyHardhatBeetle.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyHardhatBeetle::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyHardhatBeetle* {
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::HardhatBeetle;
    this->_dropIndex = 10;
    this->_offsetY = 1;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1184));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyHardhatBeetle::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyHardhatBeetle* {
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::HardhatBeetle;
    this->_dropIndex = 10;
    this->_offsetY = 1;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->ResetPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -16, 16, 16));
    (this->CanReset = true);
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)791, __t1, [__t1]() -> void { __t1->Reset(); }); }()));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1185), false));
    this->_animator->Play_s(__S(232));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition);
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, sprite, ::Microsoft::Xna::Framework::Vector2::get_Zero());
    ::Microsoft::Xna::Framework::Rectangle fieldRectangle = map->GetField_i_i(posX, posY);
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -6, -10, 12, 9, 8); (__t2->MoveCollision = ([&]() { auto __t3 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)792, __t3, [__t3](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t3->OnMoveCollision(__a0); }); }())); (__t2->Drag = 0.875f); (__t2->CollisionTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(1179777)); (__t2->AvoidTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(2178)); (__t2->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(fieldRectangle)); (__t2->IgnoreInsideCollision = false); (__t2->InsideCollisionEscape = 0.5f); return __t2; }()));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateWaiting = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t4 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t4->Init = ([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)793, __t5, [__t5]() -> void { __t5->InitWaiting(); }); }())); return __t4; }());
    stateWaiting->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)794, __t6, [__t6]() -> void { __t6->UpdateWaiting(); }); }()), 75, 100)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateMoving = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t7 = this; return ::System::Delegate<void()>::Method((intptr_t)795, __t7, [__t7]() -> void { __t7->UpdateMoving(); }); }()));
    this->_aiComponent->States->Add(__S(708), stateWaiting);
    this->_aiComponent->States->Add(__S(709), stateMoving);
    (this->_aiStunnedState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiStunnedState* { auto __t8 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiStunnedState>())->__ctor(this->_body, this->_aiComponent, animationComponent, 3300, 900); (__t8->SilentStateChange = false); (__t8->ReturnState = __S(708)); (__t8->OnStun = ([&]() { auto __t9 = this; return ::System::Delegate<void()>::Method((intptr_t)796, __t9, [__t9]() -> void { __t9->OnStun(); }); }())); (__t8->OnStunRelease = ([&]() { auto __t10 = this; return ::System::Delegate<void()>::Method((intptr_t)797, __t10, [__t10]() -> void { __t10->OnStunRelease(); }); }())); return __t8; }()));
    (this->_damageState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState* { auto __t11 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, this->_aiComponent, sprite, this->_lives, this->_dropIndex, true, true, 396); (__t11->SpawnPowerups = false); return __t11; }()));
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiFallState>())->__ctor(this->_aiComponent, this->_body, ([&]() { auto __t12 = this; return ::System::Delegate<void()>::Method((intptr_t)798, __t12, [__t12]() -> void { __t12->OnHoleAbsorb(); }); }()), ([&]() { auto __t13 = this; return ::System::Delegate<void()>::Method((intptr_t)799, __t13, [__t13]() -> void { __t13->OnHoleDeath(); }); }()), 600);
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDeepWaterState>())->__ctor(this->_body);
    this->_aiComponent->ChangeState(__S(708), false);
    (this->_maxSpeed = ::ProjectZ::InGame::Things::GameMath::GetRandomFloat(0.25f, 0.55f));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -4.0f, -8.0f, 0.0f, 8.0f, 6.0f, 4.0f, false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, -8.0f, -14.0f, 16.0f, 14.0f, 8.0f);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    ([&]() { auto __t14 = ::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent::Index; auto __t15 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_carriableComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent* { auto __t19 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent>())->__ctor((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CRectangle>())->__ctor_CPosition_Rectangle_b(this->EntityPosition, ::Microsoft::Xna::Framework::Rectangle(-6, -12, 12, 12), false), ([&]() { auto __t16 = this; return ::System::Delegate<::Microsoft::Xna::Framework::Vector3()>::Method((intptr_t)800, __t16, [__t16]() -> ::Microsoft::Xna::Framework::Vector3 { return __t16->CarryInit(); }); }()), ([&]() { auto __t17 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector3)>::Method((intptr_t)801, __t17, [__t17](::Microsoft::Xna::Framework::Vector3 __a0) -> bool { return __t17->CarryUpdate(__a0); }); }()), ([&]() { auto __t18 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Vector2)>::Method((intptr_t)802, __t18, [__t18](::Microsoft::Xna::Framework::Vector2 __a0) -> void { __t18->CarryThrow(__a0); }); }())); (__t19->IsInstant = true); (__t19->StartGrabbing = ([&]() { auto __t20 = this; return ::System::Delegate<void()>::Method((intptr_t)803, __t20, [__t20]() -> void { __t20->StartGrabbing(); }); }())); (__t19->IsActive = false); return __t19; }()))); this->AddComponent(__t14, __t15); }());
    ([&]() { auto __t21 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t22 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent* { auto __t23 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageBox, ::ProjectZ::InGame::Things::HitType::Enemy, 4); (__t23->PushMultiplier = 2.0f); return __t23; }()))); this->AddComponent(__t21, __t22); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowCSpriteComponent>())->__ctor(sprite)));
    ([&]() { auto __t24 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t25 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* { auto __t27 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableBox, ([&]() { auto __t26 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)804, __t26, [__t26](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t26->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())); (__t27->StunHookshot = true); (__t27->StunBoomerang = true); (__t27->BombMultiplier = true); return __t27; }())); this->AddComponent(__t24, __t25); }());
    ([&]() { auto __t28 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t29 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent* { auto __t31 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(this->_body->BodyBox, ([&]() { auto __t30 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)805, __t30, [__t30](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t30->OnPush(__a0, __a1); }); }())); (__t31->RepelMultiplier = 2.05f); return __t31; }())); this->AddComponent(__t28, __t29); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t32 = this; return ::System::Delegate<void()>::Method((intptr_t)806, __t32, [__t32]() -> void { __t32->Update(); }); }()))));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyHardhatBeetle::Reset() -> void {
    if (this->_carriableComponent->IsPickedUp)
    {
        return;
    }
    (this->_isFollowing = false);
    (this->_wasFollowing = false);
    this->_aiComponent->ChangeState(__S(708), false);
    this->_aiComponent->ChangeState(__S(708), false);
    (this->_animator->SpeedMultiplier = 1.0f);
    (this->_carriableComponent->IsActive = false);
    (this->_damageField->IsActive = true);
    (this->_isThrown = false);
    this->_aiStunnedState->EndStun();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyHardhatBeetle::OnStun() -> void {
    (this->_carriableComponent->IsActive = true);
    (this->_damageField->IsActive = false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyHardhatBeetle::OnStunRelease() -> void {
    (this->_carriableComponent->IsActive = false);
    (this->_damageField->IsActive = true);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyHardhatBeetle::Update() -> void {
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
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyHardhatBeetle::StartGrabbing() -> void {
    if (this->_isThrown)
    {
        (::ProjectZ::InGame::Map::MapManager::ObjLink->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyHardhatBeetle::CarryInit() -> ::Microsoft::Xna::Framework::Vector3 {
    (this->_body->IsActive = false);
    (this->_body->BodyBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, -4.0f, static_cast<float>((-8 + this->_offsetY)), 8.0f, 8.0f, 12.0f));
    return ::Microsoft::Xna::Framework::Vector3(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() - static_cast<float>(this->_offsetY)), this->EntityPosition->Z);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyHardhatBeetle::CarryUpdate(::Microsoft::Xna::Framework::Vector3 newPosition) -> bool {
    this->_aiStunnedState->ResetStun();
    this->EntityPosition->set_X((newPosition).X);
    this->EntityPosition->set_Y(((newPosition).Y - static_cast<float>(this->_offsetY)));
    (this->EntityPosition->Z = (newPosition).Z);
    this->EntityPosition->NotifyListeners();
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyHardhatBeetle::CarryThrow(::Microsoft::Xna::Framework::Vector2 velocity) -> void {
    (this->_isThrown = true);
    (this->_carriableComponent->Thrown = true);
    (this->_body->IsGrounded = false);
    (this->_body->IsActive = true);
    (this->_body->Velocity = (::Microsoft::Xna::Framework::Vector3((velocity).X, (velocity).Y, 0.0f) * 2.0f));
    (this->_body->Level = ::ProjectZ::InGame::Map::MapStates::GetLevel(::ProjectZ::InGame::Map::MapManager::ObjLink->get_Body()->CurrentFieldState));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyHardhatBeetle::InitWaiting() -> void {
    this->_animator->Play_s(__S(232));
    (this->_animator->SpeedMultiplier = 1.0f);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyHardhatBeetle::UpdateWaiting() -> void {
    if ((this->_body->FieldRectangle).Intersects(::ProjectZ::InGame::Map::MapManager::ObjLink->get_BodyRectangle()))
    {
        this->_aiComponent->ChangeState(__S(709), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyHardhatBeetle::UpdateMoving() -> void {
    if (([&]() { auto __t1 = (this->speedChange += ::ProjectZ::Game1::DeltaTime); auto __t2 = 750.0f; return (__t1 > __t2); }()))
    {
        (this->_maxSpeed = ::ProjectZ::InGame::Things::GameMath::GetRandomFloat(0.25f, 0.55f));
        (this->speedChange = 0.0f);
    }
    if ((this->_vecDirection != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
    {
        float oldPercentage = static_cast<float>(::System::Math::Pow(0.8999999761581421, static_cast<double>(::ProjectZ::Game1::TimeMultiplier)));
        ::Microsoft::Xna::Framework::Vector2 newDirection = ((this->_body->VelocityTarget * oldPercentage) + (this->_vecDirection * (1.0f - oldPercentage)));
        (newDirection).Normalize();
        (this->_body->VelocityTarget = (newDirection * this->_maxSpeed));
    }
    else
    {
        (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    }
    (this->_isFollowing = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_BodyRectangle()).Intersects(this->_body->FieldRectangle));
    if (this->_isFollowing)
    {
        (this->_vecDirection = ::Microsoft::Xna::Framework::Vector2((::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->get_X() - this->EntityPosition->get_X()), (::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->get_Y() - this->EntityPosition->get_Y())));
    }
    else
    {
        (this->_vecDirection = ::Microsoft::Xna::Framework::Vector2((this->ResetPosition->get_X() - this->EntityPosition->get_X()), (this->ResetPosition->get_Y() - this->EntityPosition->get_Y())));
    }
    if ((((!this->_isFollowing) && (static_cast<int32_t>(this->EntityPosition->get_X()) == static_cast<int32_t>(this->ResetPosition->get_X()))) && (static_cast<int32_t>(this->EntityPosition->get_Y()) == static_cast<int32_t>(this->ResetPosition->get_Y()))))
    {
        (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
        this->_aiComponent->ChangeState(__S(708), false);
    }
    if ((this->_vecDirection != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
    {
        (this->_vecDirection).Normalize();
    }
    (this->_damageField->IsActive = true);
    (this->_wasFollowing = (bool)(this->_isFollowing | (!::ProjectZ::InGame::Map::Camera::get_ClassicMode())));
    (this->_isFollowing = false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyHardhatBeetle::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    if ((type == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact))
    {
        (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3(((direction).X * 2.5f), ((direction).Y * 2.5f), (this->_body->Velocity).Z));
    }
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyHardhatBeetle::OnHoleAbsorb() -> void {
    (this->_animator->SpeedMultiplier = 2.0f);
    this->_animator->Play_s(__S(232));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyHardhatBeetle::OnHoleDeath() -> void {
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::EnemyHardhatBeetleRespawner>())->__ctor(this->Map, (static_cast<int32_t>(this->ResetPosition->get_X()) - 8), (static_cast<int32_t>(this->ResetPosition->get_Y()) - 16), this->_body->FieldRectangle)));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyHardhatBeetle::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if (this->_damageState->IsInDamageState())
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    if ((hitType == ::ProjectZ::InGame::Things::HitType::ThrownObject))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::Blocking;
    }
    if (((((hitType == ::ProjectZ::InGame::Things::HitType::SwordShot) || (hitType == ::ProjectZ::InGame::Things::HitType::Bow)) || (hitType == ::ProjectZ::InGame::Things::HitType::MagicRod)) || (hitType == ::ProjectZ::InGame::Things::HitType::MagicPowder)))
    {
        (this->_damageState->PlayHitSound = false);
        (this->_damageState->HitMultiplierX = 0.0f);
        (this->_damageState->HitMultiplierY = 0.0f);
        (damage = 0);
        return ::ProjectZ::InGame::Things::Values_HitCollision::Blocking;
    }
    else
    {
        (this->_damageState->PlayHitSound = true);
        (this->_damageState->HitMultiplierX = 5.0f);
        (this->_damageState->HitMultiplierY = 5.0f);
    }
    if ((((hitType & ::ProjectZ::InGame::Things::HitType::Bomb) != static_cast<::ProjectZ::InGame::Things::HitType>(0)) || (hitType == ::ProjectZ::InGame::Things::HitType::BowWow)))
    {
        return this->_damageState->OnHit(gameObject, direction, hitType, damage, pieceOfPower);
    }
    if (((hitType == ::ProjectZ::InGame::Things::HitType::Boomerang) || (hitType == ::ProjectZ::InGame::Things::HitType::Hookshot)))
    {
        (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
        this->_animator->Play_s(__S(698));
        this->_aiStunnedState->StartStun();
        (this->_damageField->IsActive = false);
    }
    if (pieceOfPower)
    {
        return this->_damageState->OnHit(gameObject, direction, hitType, 0, pieceOfPower);
    }
    this->_damageState->SetDamageState(false);
    ((this->_body->Velocity).X = ((direction).X * 3.65f));
    ((this->_body->Velocity).Y = ((direction).Y * 3.65f));
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(194), true, 1.0f, 0.0f, false, 0.0f);
    return ::ProjectZ::InGame::Things::Values_HitCollision::Enemy;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyHardhatBeetle::OnMoveCollision(::ProjectZ::InGame::Things::Values_BodyCollision direction) -> void {
    if ((this->_isThrown && ((direction & ::ProjectZ::InGame::Things::Values_BodyCollision::Floor) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0))))
    {
        (this->_isThrown = false);
        (this->_carriableComponent->Thrown = false);
        this->_aiStunnedState->ResetBodyState();
    }
    if (this->_wasFollowing)
    {
        if (((direction & ::ProjectZ::InGame::Things::Values_BodyCollision::Horizontal) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)))
        {
            float ratio = (::System::Math::Abs((this->_vecDirection).X) / ::System::Math::Abs((this->_vecDirection).Y));
            if (((1.0f < ratio) && (ratio < 25.0f)))
            {
                ((this->_vecDirection).X = 0.0f);
                ((this->_vecDirection).Y *= ratio);
            }
        }
        else
        {
            if (((direction & ::ProjectZ::InGame::Things::Values_BodyCollision::Vertical) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)))
            {
                float ratio = (::System::Math::Abs((this->_vecDirection).Y) / ::System::Math::Abs((this->_vecDirection).X));
                if (((1.0f < ratio) && (ratio < 25.0f)))
                {
                    ((this->_vecDirection).X *= ratio);
                    ((this->_vecDirection).Y = 0.0f);
                }
            }
        }
        return;
    }
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    if (((direction & ::ProjectZ::InGame::Things::Values_BodyCollision::Horizontal) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)))
    {
        ((this->_vecDirection).X = (-(this->_vecDirection).X));
    }
    else
    {
        if (((direction & ::ProjectZ::InGame::Things::Values_BodyCollision::Vertical) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)))
        {
            ((this->_vecDirection).Y = (-(this->_vecDirection).Y));
        }
    }
}

// ---- EnemyPolsVoice.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPolsVoice::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyPolsVoice* {
    this->_jumpVelocity = 1.0f;
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::PolsVoice;
    this->_dropIndex = 0;
    this->_offsetY = 1;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1263));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPolsVoice::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyPolsVoice* {
    this->_jumpVelocity = 1.0f;
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::PolsVoice;
    this->_dropIndex = 0;
    this->_offsetY = 1;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->ResetPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -16, 16, 16));
    (this->CanReset = true);
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1077, __t1, [__t1]() -> void { __t1->Reset(); }); }()));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1264), false));
    this->_animator->Play_s(__S(1087));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition);
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, sprite, ::Microsoft::Xna::Framework::Vector2(-8.0f, -16.0f));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -6, -10, 12, 10, 8); (__t2->MoveCollision = ([&]() { auto __t3 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)1078, __t3, [__t3](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t3->OnMoveCollision(__a0); }); }())); (__t2->CollisionTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(1048577)); (__t2->AvoidTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(130)); (__t2->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_i_i(posX, posY))); (__t2->IgnoreInsideCollision = false); (__t2->InsideCollisionEscape = 0.5f); (__t2->MaxJumpHeight = 8.0f); (__t2->Gravity = -0.05f); (__t2->Drag = 0.75f); (__t2->DragAir = 0.8f); return __t2; }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateWaiting = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t4 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t4->Init = ([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)1079, __t5, [__t5]() -> void { __t5->InitWaiting(); }); }())); return __t4; }());
    stateWaiting->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)1080, __t6, [__t6]() -> void { __t6->EndWaiting(); }); }()), 500, 750)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateJumping = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t8 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t7 = this; return ::System::Delegate<void()>::Method((intptr_t)1081, __t7, [__t7]() -> void { __t7->UpdateJumping(); }); }())); (__t8->Init = ([&]() { auto __t9 = this; return ::System::Delegate<void()>::Method((intptr_t)1082, __t9, [__t9]() -> void { __t9->InitJump(); }); }())); return __t8; }());
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->States->Add(__S(708), stateWaiting);
    this->_aiComponent->States->Add(__S(940), stateJumping);
    this->_aiComponent->ChangeState(__S(940), false);
    (this->_damageState = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, this->_aiComponent, sprite, this->_lives, this->_dropIndex, true, false, 396));
    (this->_aiStunnedState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiStunnedState* { auto __t10 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiStunnedState>())->__ctor(this->_body, this->_aiComponent, animationComponent, 3300, 900); (__t10->ShakeOffset = 1.0f); (__t10->SilentStateChange = false); (__t10->ReturnState = __S(708)); (__t10->OnStun = ([&]() { auto __t11 = this; return ::System::Delegate<void()>::Method((intptr_t)1083, __t11, [__t11]() -> void { __t11->OnStun(); }); }())); (__t10->OnStunRelease = ([&]() { auto __t12 = this; return ::System::Delegate<void()>::Method((intptr_t)1084, __t12, [__t12]() -> void { __t12->OnStunRelease(); }); }())); return __t10; }()));
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiFallState>())->__ctor(this->_aiComponent, this->_body, static_cast<::System::Delegate<void()>*>(nullptr), static_cast<::System::Delegate<void()>*>(nullptr), 100);
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDeepWaterState>())->__ctor(this->_body);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -3.0f, -8.0f, 0.0f, 6.0f, 6.0f, 16.0f, false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -6.0f, -12.0f, 0.0f, 12.0f, 12.0f, 8.0f, true);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    ([&]() { auto __t13 = ::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent::Index; auto __t14 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_carriableComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent* { auto __t18 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent>())->__ctor((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CRectangle>())->__ctor_CPosition_Rectangle_b(this->EntityPosition, ::Microsoft::Xna::Framework::Rectangle(-6, -12, 12, 12), false), ([&]() { auto __t15 = this; return ::System::Delegate<::Microsoft::Xna::Framework::Vector3()>::Method((intptr_t)1085, __t15, [__t15]() -> ::Microsoft::Xna::Framework::Vector3 { return __t15->CarryInit(); }); }()), ([&]() { auto __t16 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector3)>::Method((intptr_t)1086, __t16, [__t16](::Microsoft::Xna::Framework::Vector3 __a0) -> bool { return __t16->CarryUpdate(__a0); }); }()), ([&]() { auto __t17 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Vector2)>::Method((intptr_t)1087, __t17, [__t17](::Microsoft::Xna::Framework::Vector2 __a0) -> void { __t17->CarryThrow(__a0); }); }())); (__t18->IsInstant = true); (__t18->StartGrabbing = ([&]() { auto __t19 = this; return ::System::Delegate<void()>::Method((intptr_t)1088, __t19, [__t19]() -> void { __t19->StartGrabbing(); }); }())); (__t18->IsActive = false); return __t18; }()))); this->AddComponent(__t13, __t14); }());
    ([&]() { auto __t20 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t21 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageBox, ::ProjectZ::InGame::Things::HitType::Enemy, 4))); this->AddComponent(__t20, __t21); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    ([&]() { auto __t22 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index; auto __t23 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent* { auto __t24 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent>())->__ctor(this->_body, sprite); (__t24->ShadowWidth = 10); return __t24; }())); this->AddComponent(__t22, __t23); }());
    ([&]() { auto __t25 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t26 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* { auto __t28 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableBox, ([&]() { auto __t27 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)1089, __t27, [__t27](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t27->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())); (__t28->StunHookshot = true); (__t28->StunPowder = true); (__t28->StunBoomerang = true); (__t28->BombMultiplier = true); (__t28->ThrownMultiplier = true); return __t28; }())); this->AddComponent(__t25, __t26); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::OcarinaListenerComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::OcarinaListenerComponent>())->__ctor_OcarinaPlayedTemplate(([&]() { auto __t29 = this; return ::System::Delegate<void(int32_t)>::Method((intptr_t)1090, __t29, [__t29](int32_t __a0) -> void { __t29->OnSongPlayed(__a0); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(this->_body->BodyBox, ([&]() { auto __t30 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)1091, __t30, [__t30](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t30->OnPush(__a0, __a1); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t31 = this; return ::System::Delegate<void()>::Method((intptr_t)1092, __t31, [__t31]() -> void { __t31->Update(); }); }()))));
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow>())->__ctor_Map_GameObject_i_s(map, static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(924));
    if (::ProjectZ::Game1::GameManager->SaveManager->ContainsValue(__S(1265)))
    {
        ::ProjectZ::Game1::GameManager->SaveManager->RemoveInt(__S(1265));
    }
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPolsVoice::Reset() -> void {
    if (this->_carriableComponent->IsPickedUp)
    {
        return;
    }
    this->_aiComponent->ChangeState(__S(708), false);
    this->_aiComponent->ChangeState(__S(708), false);
    (this->_carriableComponent->IsActive = false);
    (this->_damageState->CurrentLives = ::ProjectZ::InGame::GameObjects::EnemyLives::PolsVoice);
    (this->_isThrown = false);
    (this->_body->Gravity = -0.05f);
    (this->_body->Drag = 0.75f);
    (this->_body->DragAir = 0.8f);
    (this->_body->Bounciness = 0.65f);
    this->_aiStunnedState->EndStun();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPolsVoice::OnSongPlayed(int32_t songIndex) -> void {
    if ((songIndex == 0))
    {
        this->_damageState->BaseOnDeath(false);
    }
    if (((songIndex == 0) && ::System::String::op_Equality(this->Map->MapName, __S(1266))))
    {
        int32_t deathCount = (::ProjectZ::Game1::GameManager->SaveManager->GetInt_s_i(__S(1265), 0) + 1);
        ::ProjectZ::Game1::GameManager->SaveManager->SetInt(__S(1265), deathCount);
        if ((deathCount >= 3))
        {
            ::ProjectZ::InGame::SaveLoad::AchievementManager::Earn(78, true);
            ::ProjectZ::Game1::GameManager->SaveManager->RemoveInt(__S(1265));
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPolsVoice::OnStun() -> void {
    (this->_carriableComponent->IsActive = true);
    (this->_damageField->IsActive = false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPolsVoice::OnStunRelease() -> void {
    (this->_carriableComponent->IsActive = false);
    (this->_damageField->IsActive = true);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPolsVoice::Update() -> void {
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
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPolsVoice::StartGrabbing() -> void {
    if (this->_isThrown)
    {
        (::ProjectZ::InGame::Map::MapManager::ObjLink->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPolsVoice::CarryInit() -> ::Microsoft::Xna::Framework::Vector3 {
    (this->_body->IsActive = false);
    (this->_body->BodyBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, -4.0f, static_cast<float>((-8 + this->_offsetY)), 8.0f, 8.0f, 12.0f));
    return ::Microsoft::Xna::Framework::Vector3(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() - static_cast<float>(this->_offsetY)), this->EntityPosition->Z);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPolsVoice::CarryUpdate(::Microsoft::Xna::Framework::Vector3 newPosition) -> bool {
    this->_aiStunnedState->ResetStun();
    this->EntityPosition->set_X((newPosition).X);
    this->EntityPosition->set_Y(((newPosition).Y - static_cast<float>(this->_offsetY)));
    (this->EntityPosition->Z = (newPosition).Z);
    this->EntityPosition->NotifyListeners();
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPolsVoice::CarryThrow(::Microsoft::Xna::Framework::Vector2 velocity) -> void {
    (this->_isThrown = true);
    (this->_carriableComponent->Thrown = true);
    (this->_body->IsGrounded = false);
    (this->_body->IsActive = true);
    (this->_body->Velocity = (::Microsoft::Xna::Framework::Vector3((velocity).X, (velocity).Y, 0.0f) * 2.0f));
    (this->_body->Level = ::ProjectZ::InGame::Map::MapStates::GetLevel(::ProjectZ::InGame::Map::MapManager::ObjLink->get_Body()->CurrentFieldState));
    (this->_body->Gravity = -0.25f);
    (this->_body->Drag = 0.8f);
    (this->_body->DragAir = 0.9f);
    (this->_body->Bounciness = 0.0f);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPolsVoice::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    if ((type == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact))
    {
        (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
        (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3(((direction).X * 2.5f), ((direction).Y * 2.5f), (this->_body->Velocity).Z));
    }
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPolsVoice::TryReleaseStun() -> void {
    if ((!this->_aiStunnedState->Active))
    {
        (this->_damageField->IsActive = true);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPolsVoice::InitWaiting() -> void {
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    this->_animator->Play_s(__S(226));
    (this->_damageField->IsActive = true);
    this->TryReleaseStun();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPolsVoice::EndWaiting() -> void {
    if ((this->_body->FieldRectangle).Intersects(::ProjectZ::InGame::Map::MapManager::ObjLink->get_BodyRectangle()))
    {
        this->_aiComponent->ChangeState(__S(940), false);
    }
    this->TryReleaseStun();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPolsVoice::InitJump() -> void {
    this->_animator->Play_s(__S(1087));
    ((this->_body->Velocity).Z = this->_jumpVelocity);
    (this->_body->Bounciness = 0.0f);
    ::Microsoft::Xna::Framework::Vector2 jumpDirection = ::Microsoft::Xna::Framework::Vector2::get_Zero();
    if ((::ProjectZ::Game1::RandomNumber->Next(0, 3) == 0))
    {
        ::Microsoft::Xna::Framework::Vector2 direction = ::Microsoft::Xna::Framework::Vector2((::ProjectZ::InGame::Map::MapManager::ObjLink->get_PosX() - this->EntityPosition->get_X()), (::ProjectZ::InGame::Map::MapManager::ObjLink->get_PosY() - this->EntityPosition->get_Y()));
        if ((direction != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
        {
            (direction).Normalize();
            (jumpDirection = direction);
        }
    }
    else
    {
        double randomDirection = ((static_cast<double>((static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(0, 100)) / 100.0f)) * 3.141592653589793) * 2.0);
        (jumpDirection = ::Microsoft::Xna::Framework::Vector2(static_cast<float>(::System::Math::Sin(randomDirection)), static_cast<float>(::System::Math::Cos(randomDirection))));
    }
    (this->_body->VelocityTarget = (jumpDirection * 0.75f));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPolsVoice::UpdateJumping() -> void {
    if (this->_body->IsGrounded)
    {
        this->_animator->Play_s(__S(226));
        this->_aiComponent->ChangeState(__S(708), false);
    }
    this->TryReleaseStun();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPolsVoice::StartStun() -> void {
    if (((this->_body->Velocity).Z > 0.0f))
    {
        ((this->_body->Velocity).Z = 0.0f);
    }
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_body->Bounciness = 0.65f);
    this->_aiStunnedState->StartStun();
    this->_animator->Play_s(__S(1087));
    (this->_damageField->IsActive = false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPolsVoice::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if (this->_damageState->IsInDamageState())
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    (this->_damageState->HitMultiplierX = 5.0f);
    (this->_damageState->HitMultiplierY = 5.0f);
    (this->_aiStunnedState->StunKnockbackSpeed = 4.0f);
    if ((((((hitType == ::ProjectZ::InGame::Things::HitType::MagicRod) || (hitType == ::ProjectZ::InGame::Things::HitType::ThrownObject)) || (hitType == ::ProjectZ::InGame::Things::HitType::Bow)) || (hitType == ::ProjectZ::InGame::Things::HitType::Bomb)) || (hitType == ::ProjectZ::InGame::Things::HitType::BombArrow)))
    {
        return this->_damageState->OnHit(gameObject, direction, hitType, damage, pieceOfPower);
    }
    if ((((hitType == ::ProjectZ::InGame::Things::HitType::MagicPowder) || (hitType == ::ProjectZ::InGame::Things::HitType::Hookshot)) || (hitType == ::ProjectZ::InGame::Things::HitType::Boomerang)))
    {
        if ((hitType == ::ProjectZ::InGame::Things::HitType::MagicPowder))
        {
            (this->_damageState->HitMultiplierX = 0.0f);
            (this->_damageState->HitMultiplierY = 0.0f);
            (this->_aiStunnedState->StunKnockbackSpeed = 0.0f);
        }
        (direction *= 0.25f);
        this->StartStun();
        ::ProjectZ::InGame::Things::Values_HitCollision hitState = this->_damageState->HitKnockBack(gameObject, direction, hitType, pieceOfPower, false);
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(682), true, 1.0f, 0.0f, false, 0.0f);
        return hitState;
    }
    this->_damageState->HitKnockBack(gameObject, direction, hitType, pieceOfPower, false);
    if (pieceOfPower)
    {
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(684), true, 1.0f, 0.0f, false, 0.0f);
    }
    else
    {
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(194), true, 1.0f, 0.0f, false, 0.0f);
    }
    return ::ProjectZ::InGame::Things::Values_HitCollision::Blocking;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPolsVoice::OnMoveCollision(::ProjectZ::InGame::Things::Values_BodyCollision direction) -> void {
    if ((this->_isThrown && ((direction & ::ProjectZ::InGame::Things::Values_BodyCollision::Floor) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0))))
    {
        (this->_isThrown = false);
        (this->_carriableComponent->Thrown = false);
        (this->_body->Gravity = -0.05f);
        (this->_body->Drag = 0.75f);
        (this->_body->DragAir = 0.8f);
        (this->_body->Bounciness = 0.65f);
        this->_aiStunnedState->ResetBodyState();
    }
}

// ---- MBossBallAndChainSoldier.cs
auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossBallAndChainSoldier::__ctor_0() -> ::ProjectZ::InGame::GameObjects::MidBoss::MBossBallAndChainSoldier* {
    this->_currentBallSpeed = 300.0f;
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::BaCSoldier;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(2359));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossBallAndChainSoldier::__ctor_Map_i_i_s(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* strKey) -> ::ProjectZ::InGame::GameObjects::MidBoss::MBossBallAndChainSoldier* {
    this->_currentBallSpeed = 300.0f;
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::BaCSoldier;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -16, 16, 16));
    (this->_strKey = strKey);
    (this->_fieldRectangle = map->GetField_i_i_i(posX, posY, 16));
    ((this->_fieldRectangle).X += 16);
    if (((!::System::String::IsNullOrEmpty(this->_strKey)) && ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(this->_strKey), __S(73))))
    {
        (this->IsDead = true);
        ::ProjectZ::InGame::GameObjects::Things::ObjItem* objLeaf = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjItem>())->__ctor_Map_i_i_s_s_s_s_b(this->Map, posX, posY, static_cast<::System::String*>(nullptr), __S(2360), __S(118), static_cast<::System::String*>(nullptr), false);
        if ((!objLeaf->IsDead))
        {
            this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(objLeaf));
        }
        return this;
    }
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(2361), false));
    this->_animator->Play_s(__S(2362));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    (this->_animatorComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2(-8.0f, -16.0f)));
    (this->_body = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -7, -12, 14, 12, 8));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateWalk = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1719, __t1, [__t1]() -> void { __t1->UpdateWalk(); }); }()));
    stateWalk->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((this->_walkTimer = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerTimer>())->__ctor(500))));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateSwing = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t2 = this; return ::System::Delegate<void()>::Method((intptr_t)1720, __t2, [__t2]() -> void { __t2->UpdateSwing(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateThrow = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t3 = this; return ::System::Delegate<void()>::Method((intptr_t)1721, __t3, [__t3]() -> void { __t3->UpdateThrow(); }); }()));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerUpdate>())->__ctor(([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)1722, __t4, [__t4]() -> void { __t4->UpdateBall(); }); }()))));
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiFallState>())->__ctor(this->_aiComponent, this->_body, static_cast<::System::Delegate<void()>*>(nullptr), ([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)1723, __t5, [__t5]() -> void { __t5->KillBoss(); }); }()), 500);
    this->_aiComponent->States->Add(__S(232), stateWalk);
    this->_aiComponent->States->Add(__S(2363), stateSwing);
    this->_aiComponent->States->Add(__S(1235), stateThrow);
    this->_aiComponent->ChangeState(__S(232), false);
    (this->_damageState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState* { auto __t6 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, this->_aiComponent, this->_sprite, this->_lives, 0, false, true, 396); (__t6->OnDeath = ([&]() { auto __t7 = this; return ::System::Delegate<void(bool)>::Method((intptr_t)1724, __t7, [__t7](bool __a0) -> void { __t7->OnDeath(__a0); }); }())); return __t6; }()));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageCollider = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -8.0f, -16.0f, 0.0f, 16.0f, 16.0f, 8.0f, false);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_animatorComponent));
    ([&]() { auto __t8 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t9 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageCollider, ::ProjectZ::InGame::Things::HitType::Enemy, 4))); this->AddComponent(__t8, __t9); }());
    ([&]() { auto __t10 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t11 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* { auto __t13 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(this->_body->BodyBox, ([&]() { auto __t12 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)1725, __t12, [__t12](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t12->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())); (__t13->ArrowMultiplier = true); (__t13->BombMultiplier = true); (__t13->BoomerangMultiplier = true); (__t13->MagicRodMultiplier = true); return __t13; }()))); this->AddComponent(__t10, __t11); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, this->_sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent>())->__ctor(this->_body, this->_sprite)));
    (this->_ballAndChain = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::MidBoss::MBossBallAndChain>())->__ctor(map, this));
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_ballAndChain));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossBallAndChainSoldier::OnDeath(bool pieceOfPower) -> void {
    this->KillBoss();
    this->_damageState->BaseOnDeath(pieceOfPower);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossBallAndChainSoldier::KillBoss() -> void {
    ::Microsoft::Xna::Framework::Vector2 playerDirection = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - this->EntityPosition->get_Position());
    if ((playerDirection != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
    {
        (playerDirection).Normalize();
    }
    (playerDirection *= 1.75f);
    ::ProjectZ::InGame::GameObjects::Things::ObjItem* objLeaf = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjItem>())->__ctor_Map_i_i_s_s_s_s_b(this->Map, 0, 0, static_cast<::System::String*>(nullptr), __S(2360), __S(118), static_cast<::System::String*>(nullptr), false);
    if ((!objLeaf->IsDead))
    {
        objLeaf->EntityPosition->Set_Vector3(::Microsoft::Xna::Framework::Vector3(this->EntityPosition->get_X(), this->EntityPosition->get_Y(), this->EntityPosition->Z));
        objLeaf->SetVelocity(::Microsoft::Xna::Framework::Vector3((playerDirection).X, (playerDirection).Y, 1.0f));
        (objLeaf->Collectable = false);
        this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(objLeaf));
    }
    if ((!::System::String::IsNullOrEmpty(this->_strKey)))
    {
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_strKey, __S(73));
    }
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_ballAndChain));
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossBallAndChainSoldier::ToWalk() -> void {
    this->_aiComponent->ChangeState(__S(232), false);
    (this->_startThrowing = false);
    (this->_isThrowing = false);
    this->_ballAndChain->Deactivate();
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossBallAndChainSoldier::UpdateWalk() -> void {
    if ((!this->_walkTimer->State))
    {
        return;
    }
    ::Microsoft::Xna::Framework::Vector2 playerDirection = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - this->EntityPosition->get_Position());
    if (((playerDirection).Length() < 48.0f))
    {
        this->ToSwing();
        return;
    }
    if ((!(this->_fieldRectangle).Contains(::ProjectZ::InGame::Map::MapManager::ObjLink->get_CenterPosition())))
    {
        return;
    }
    (playerDirection).Normalize();
    (this->_body->VelocityTarget = (playerDirection / 4.0f));
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossBallAndChainSoldier::ToSwing() -> void {
    this->_aiComponent->ChangeState(__S(2363), false);
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_ballCounter = 0);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossBallAndChainSoldier::UpdateSwing() -> void {
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossBallAndChainSoldier::ToThrow() -> void {
    this->_aiComponent->ChangeState(__S(1235), false);
    (this->_isThrowing = true);
    (this->_wasBlocked = false);
    this->_ballAndChain->Activate();
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossBallAndChainSoldier::UpdateThrow() -> void {
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossBallAndChainSoldier::UpdateBall() -> void {
    ::Microsoft::Xna::Framework::Vector2 ballOffset = ::Microsoft::Xna::Framework::Vector2{};
    if (this->_isThrowing)
    {
        if (this->_wasBlocked)
        {
            (this->_ballState += ((::ProjectZ::Game1::DeltaTime / 500.0f) * 3.1415927f));
        }
        else
        {
            (this->_ballState += ((::ProjectZ::Game1::DeltaTime / 1000.0f) * 3.1415927f));
        }
        if ((this->_ballState > (this->_throwDirection + 3.1415927f)))
        {
            this->ToWalk();
        }
    }
    else
    {
        bool isSwinging = ::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(2363));
        float target = (isSwinging ? 300.0f : 500.0f);
        (this->_currentBallSpeed = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::MoveToTarget_f_f_f(this->_currentBallSpeed, target, ((target * 0.1f) * ::ProjectZ::Game1::TimeMultiplier)));
        (this->_ballState += (((::ProjectZ::Game1::DeltaTime / this->_currentBallSpeed) * 3.1415927f) * 2.0f));
        if ((this->_startThrowing && (this->_ballState >= this->_throwDirection)))
        {
            (this->_currentBallSpeed = 500.0f);
            this->ToThrow();
            (this->_ballState = (this->_throwDirection + (((this->_ballState - this->_throwDirection) / 1000.0f) * 3.1415927f)));
        }
        else
        {
            if ((this->_ballState >= 6.2831855f))
            {
                (this->_ballState -= 6.2831855f);
                if (isSwinging)
                {
                    (this->_ballCounter++);
                    if ((this->_ballCounter >= 2))
                    {
                        (this->_startThrowing = true);
                        ::Microsoft::Xna::Framework::Vector2 playerDirection = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_CenterPosition() - ::Microsoft::Xna::Framework::Vector2((this->EntityPosition->get_X() - 5.0f), (this->EntityPosition->get_Y() - 15.0f)));
                        float playerAngle = (::System::MathF::Atan2((playerDirection).Y, (playerDirection).X) + 7.853982f);
                        if ((playerAngle >= 6.2831855f))
                        {
                            (playerAngle -= 6.2831855f);
                        }
                        (this->_throwDirection = playerAngle);
                    }
                }
            }
        }
    }
    this->_animator->Play_s(::System::String::Concat(__S(2363), ((this->_ballState < 3.1415927f) ? __S(7) : __S(73))));
    if ((!this->_isThrowing))
    {
        (ballOffset = (::Microsoft::Xna::Framework::Vector2((-::System::MathF::Cos(this->_ballState)), (-::System::MathF::Sin(this->_ballState))) * 10.0f));
    }
    else
    {
        if (this->_wasBlocked)
        {
            if ((10.0f < (this->_distance - (2.5f * ::ProjectZ::Game1::TimeMultiplier))))
            {
                (this->_distance -= (2.5f * ::ProjectZ::Game1::TimeMultiplier));
            }
            else
            {
                (this->_distance = 10.0f);
            }
            (ballOffset = (::Microsoft::Xna::Framework::Vector2((-::System::MathF::Cos(this->_ballState)), (-::System::MathF::Sin(this->_ballState))) * this->_distance));
        }
        else
        {
            float throwState = ::System::MathF::Sin((this->_ballState - this->_throwDirection));
            (this->_distance = ::Microsoft::Xna::Framework::MathHelper::Lerp(10.0f, 56.0f, throwState));
            float tan = (::System::MathF::Tan((((((this->_ballState - this->_throwDirection) / 3.1415927f) * 2.0f) - 1.0f) * ::System::MathF::Atan(10.0f))) / 10.0f);
            (this->_ballRadiant = (this->_throwDirection + (((tan * 0.5f) + 0.5f) * 3.1415927f)));
            (ballOffset = (::Microsoft::Xna::Framework::Vector2((-::System::MathF::Cos(this->_ballRadiant)), (-::System::MathF::Sin(this->_ballRadiant))) * this->_distance));
        }
    }
    this->_ballAndChain->EntityPosition->Set_Vector2((::Microsoft::Xna::Framework::Vector2((this->EntityPosition->get_X() - 5.0f), (this->EntityPosition->get_Y() - 7.0f)) + ballOffset));
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossBallAndChainSoldier::BlockBall() -> void {
    (this->_wasBlocked = true);
    (this->_ballState = this->_ballRadiant);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossBallAndChainSoldier::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    ::ProjectZ::InGame::Things::Values_HitCollision hit = this->_damageState->OnHit(gameObject, direction, hitType, damage, pieceOfPower);
    if ((this->_damageState->CurrentLives <= 0))
    {
        (this->_body->IsActive = false);
        (this->_damageField->IsActive = false);
        (this->_hitComponent->IsActive = false);
    }
    return hit;
}

// ---- ObjBallGame.cs
auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBallGame::__ctor_0() -> ::ProjectZ::InGame::GameObjects::NPCs::ObjBallGame* {
    this->_shadowSourceRectangle = ::Microsoft::Xna::Framework::Rectangle(0, 0, 65, 66);
    this->_throwTime = 650;
    this->_throwHeight = 12;
    this->_throwDirection = 1;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(2517));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBallGame::__ctor_Map_i_i_s(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* spawnCondition) -> ::ProjectZ::InGame::GameObjects::NPCs::ObjBallGame* {
    this->_shadowSourceRectangle = ::Microsoft::Xna::Framework::Rectangle(0, 0, 65, 66);
    this->_throwTime = 650;
    this->_throwHeight = 12;
    this->_throwDirection = 1;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    if ((!::System::String::IsNullOrEmpty(spawnCondition)))
    {
        ::ProjectZ::InGame::SaveLoad::ConditionNode* condition = ::ProjectZ::InGame::SaveLoad::SaveCondition::GetConditionNode(spawnCondition);
        if ((!condition->Check()))
        {
            (this->IsDead = true);
            return this;
        }
    }
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -16, 16, 16));
    (this->_firstPerson = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::NPCs::ObjPersonNew>())->__ctor_Map_i_i_s_s_s_s_Rectangle_b_i(this->Map, posX, posY, static_cast<::System::String*>(nullptr), __S(2521), __S(2522), static_cast<::System::String*>(nullptr), ::Microsoft::Xna::Framework::Rectangle(0, 0, 14, 10), false, 32));
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_firstPerson));
    (this->_secondPerson = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::NPCs::ObjPersonNew>())->__ctor_Map_i_i_s_s_s_s_Rectangle_b_i(this->Map, (posX + 48), posY, static_cast<::System::String*>(nullptr), __S(2523), __S(2524), static_cast<::System::String*>(nullptr), ::Microsoft::Xna::Framework::Rectangle(0, 0, 14, 10), false, 32));
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_secondPerson));
    ::Microsoft::Xna::Framework::Rectangle sourceRectangle = ::Microsoft::Xna::Framework::Rectangle(338, 10, 6, 6);
    (this->_ballStart = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((posX + 13)), static_cast<float>((posY + 15))));
    (this->_ballEnd = ::Microsoft::Xna::Framework::Vector2(static_cast<float>(((posX + 64) - 13)), static_cast<float>((posY + 15))));
    (this->_throwCount = static_cast<float>(this->_throwTime));
    (this->_throwDirection = -1);
    this->EntityPosition->Set_Vector2(this->_ballEnd);
    (this->EntityPosition->Z = 3.0f);
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* statePreThrow = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    statePreThrow->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(940), false);
            return;
        }), 100, 200)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateJump = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1986, __t1, [__t1]() -> void { __t1->UpdateJump(); }); }()));
    stateJump->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(([&]() { auto __t2 = this; return ::System::Delegate<void()>::Method((intptr_t)1987, __t2, [__t2]() -> void { __t2->ToThrowJump(); }); }()), 500, 750)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateJumpThrow = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t3 = this; return ::System::Delegate<void()>::Method((intptr_t)1988, __t3, [__t3]() -> void { __t3->UpdateJumpingThrowing(); }); }()));
    stateJumpThrow->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)1989, __t4, [__t4]() -> void { __t4->ToThrow(); }); }()), 50, 200)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateThrow = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)1990, __t5, [__t5]() -> void { __t5->UpdateThrow(); }); }()));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->States->Add(__S(2525), statePreThrow);
    this->_aiComponent->States->Add(__S(940), stateJump);
    this->_aiComponent->States->Add(__S(2526), stateJumpThrow);
    this->_aiComponent->States->Add(__S(1235), stateThrow);
    this->_aiComponent->ChangeState(__S(2525), false);
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_Texture2D_CPosition_Rectangle_Vector2(::ProjectZ::InGame::Graphics::Resources::SprNpCs, this->EntityPosition, sourceRectangle, ::Microsoft::Xna::Framework::Vector2(static_cast<float>(((-(sourceRectangle).Width) / 2)), static_cast<float>((-(sourceRectangle).Height)))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    ([&]() { auto __t6 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index; auto __t7 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_drawComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent>())->__ctor(this->_sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer))); this->AddComponent(__t6, __t7); }());
    ([&]() { auto __t8 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index; auto __t9 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_shadowComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowSpriteComponent* { auto __t10 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowSpriteComponent>())->__ctor_CSprite_Texture2D_CPosition_Rectangle_Vector2_Nullablef_Nullablef(this->_sprite, ::ProjectZ::InGame::Graphics::Resources::SprShadow, this->EntityPosition, this->_shadowSourceRectangle, ::Microsoft::Xna::Framework::Vector2(-4.0f, -2.0f), ::System::Nullable<float>((float)(1.0f)), ::System::Nullable<float>((float)(0.0f))); (__t10->Width = 8.0f); (__t10->Height = 4.0f); return __t10; }()))); this->AddComponent(__t8, __t9); }());
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow>())->__ctor_Map_GameObject_i_s(map, static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(1162));
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow>())->__ctor_Map_GameObject_i_s(map, static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_firstPerson), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(924));
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow>())->__ctor_Map_GameObject_i_s(map, static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_secondPerson), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(924));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBallGame::UpdateJump() -> void {
    if (((this->_throwDirection < 0) && this->_firstPerson->get_Body()->IsGrounded))
    {
        ((this->_firstPerson->get_Body()->Velocity).Z = 1.0f);
    }
    if (((this->_throwDirection > 0) && this->_secondPerson->get_Body()->IsGrounded))
    {
        ((this->_secondPerson->get_Body()->Velocity).Z = 1.0f);
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBallGame::UpdateJumpingThrowing() -> void {
    this->UpdateJump();
    this->UpdateThrow();
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBallGame::UpdateThrow() -> void {
    (this->_throwCount += (::ProjectZ::Game1::DeltaTime * static_cast<float>(this->_throwDirection)));
    if ((this->_throwCount > static_cast<float>(this->_throwTime)))
    {
        (this->_throwDirection = (-this->_throwDirection));
        (this->_throwCount = static_cast<float>(this->_throwTime));
        this->_aiComponent->ChangeState(__S(2525), false);
    }
    else
    {
        if ((this->_throwCount < 0.0f))
        {
            (this->_throwDirection = (-this->_throwDirection));
            (this->_throwCount = 0.0f);
            this->_aiComponent->ChangeState(__S(2525), false);
        }
    }
    float throwState = (this->_throwCount / static_cast<float>(this->_throwTime));
    ::Microsoft::Xna::Framework::Vector2 newPosition = ::Microsoft::Xna::Framework::Vector2::Lerp(this->_ballStart, this->_ballEnd, throwState);
    this->EntityPosition->Set_Vector2(newPosition);
    (this->EntityPosition->Z = (3.0f + (static_cast<float>(::System::Math::Sin((static_cast<double>(throwState) * 3.141592653589793))) * static_cast<float>(this->_throwHeight))));
    (this->_shadowComponent->Color = (::Microsoft::Xna::Framework::Color::get_White() * (1.0f - (static_cast<float>(::System::Math::Sin((static_cast<double>(throwState) * 3.141592653589793))) * 0.5f))));
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBallGame::ToThrowJump() -> void {
    if ((this->_throwDirection < 0))
    {
        this->_secondPerson->get_Animator()->Play_s(__S(1235));
        this->StartThrow();
    }
    else
    {
        this->_firstPerson->get_Animator()->Play_s(__S(1235));
        this->StartThrow();
    }
    this->_aiComponent->ChangeState(__S(2526), false);
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBallGame::ToThrow() -> void {
    this->_aiComponent->ChangeState(__S(1235), false);
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBallGame::StartThrow() -> void {
    float random = (static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(100, 200)) / 100.0f);
    (this->_throwTime = static_cast<int32_t>((random * 300.0f)));
    (this->_throwHeight = static_cast<int32_t>((random * 6.0f)));
    (this->_throwCount = static_cast<float>(((this->_throwCount > 0.0f) ? this->_throwTime : 0)));
}

// ---- ObjDog.cs
auto ::ProjectZ::InGame::GameObjects::NPCs::ObjDog::__ctor_0() -> ::ProjectZ::InGame::GameObjects::NPCs::ObjDog* {
    this->_dropIndex = 2;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(2583));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjDog::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::NPCs::ObjDog* {
    this->_dropIndex = 2;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->ResetPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -16, 16, 16));
    (this->CanReset = true);
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)2077, __t1, [__t1]() -> void { __t1->Reset(); }); }()));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -6, -8, 12, 8, 8); (__t2->MoveCollision = ([&]() { auto __t3 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)2078, __t3, [__t3](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t3->OnCollision(__a0); }); }())); (__t2->Gravity = -0.15f); (__t2->Drag = 0.75f); (__t2->DragAir = 0.95f); (__t2->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_i_i(posX, posY))); (__t2->CollisionTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(1048713)); (__t2->AvoidTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(1048714)); return __t2; }()));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(2584), false));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition);
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, sprite, ::Microsoft::Xna::Framework::Vector2::get_Zero());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateIdle = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t4 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t4->Init = ([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)2079, __t5, [__t5]() -> void { __t5->InitIdle(); }); }())); return __t4; }());
    stateIdle->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(1049), false);
            return;
        }), 500, 1500)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateWalking = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t7 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)2080, __t6, [__t6]() -> void { __t6->UpdateWalking(); }); }())); (__t7->Init = ([&]() { auto __t8 = this; return ::System::Delegate<void()>::Method((intptr_t)2081, __t8, [__t8]() -> void { __t8->InitWalking(); }); }())); return __t7; }());
    stateWalking->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(96), false);
            return;
        }), 750, 1500)));
    stateWalking->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((this->_changeDirectionSwitch = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerSwitch>())->__ctor(250))));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateListening = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t9 = this; return ::System::Delegate<void()>::Method((intptr_t)2082, __t9, [__t9]() -> void { __t9->UpdateListening(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* statePreAttack = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    statePreAttack->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(500, static_cast<::System::Delegate<void(double)>*>(nullptr), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(236), false);
            return;
        }), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateAttack = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t11 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t10 = this; return ::System::Delegate<void()>::Method((intptr_t)2083, __t10, [__t10]() -> void { __t10->UpdateAttack(); }); }())); (__t11->Init = ([&]() { auto __t12 = this; return ::System::Delegate<void()>::Method((intptr_t)2084, __t12, [__t12]() -> void { __t12->InitAttack(); }); }())); return __t11; }());
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->States->Add(__S(96), stateIdle);
    this->_aiComponent->States->Add(__S(1049), stateWalking);
    this->_aiComponent->States->Add(__S(2585), stateListening);
    this->_aiComponent->States->Add(__S(710), statePreAttack);
    this->_aiComponent->States->Add(__S(236), stateAttack);
    (this->_damageState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState* { auto __t13 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, this->_aiComponent, sprite, 2, this->_dropIndex, true, true, 396); (__t13->OnBurn = ([&]() { auto __t14 = this; return ::System::Delegate<void()>::Method((intptr_t)2085, __t14, [__t14]() -> void { __t14->OnBurn(); }); }())); (__t13->OnDeath = ([&]() { auto __t15 = this; return ::System::Delegate<void(bool)>::Method((intptr_t)2086, __t15, [__t15](bool __a0) -> void { __t15->TrackKills(__a0); }); }())); return __t13; }()));
    this->_aiComponent->ChangeState(((::ProjectZ::Game1::RandomNumber->Next(0, 10) < 5) ? __S(96) : __S(1049)), false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* box = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, -7.0f, -14.0f, 14.0f, 14.0f, 8.0f);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent>())->__ctor_KeyChangeTemplate(([&]() { auto __t16 = this; return ::System::Delegate<void()>::Method((intptr_t)2087, __t16, [__t16]() -> void { __t16->OnKeyChange(); }); }()))));
    ([&]() { auto __t17 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t18 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent* { auto __t19 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(box, ::ProjectZ::InGame::Things::HitType::Enemy, 2); (__t19->IsActive = false); return __t19; }()))); this->AddComponent(__t17, __t18); }());
    ([&]() { auto __t20 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t21 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(box, ([&]() { auto __t22 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)2088, __t22, [__t22](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t22->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())))); this->AddComponent(__t20, __t21); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    ([&]() { auto __t23 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t24 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_pushComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent* { auto __t26 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(this->_body->BodyBox, ([&]() { auto __t25 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)2089, __t25, [__t25](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t25->OnPush(__a0, __a1); }); }())); (__t26->RepelMultiplier = 2.25f); return __t26; }()))); this->AddComponent(__t23, __t24); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    ([&]() { auto __t27 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index; auto __t28 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent* { auto __t29 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent>())->__ctor(this->_body, sprite); (__t29->ShadowWidth = 10); return __t29; }())); this->AddComponent(__t27, __t28); }());
    ([&]() { auto __t30 = ::ProjectZ::InGame::GameObjects::Base::Components::InteractComponent::Index; auto __t31 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_interactComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::InteractComponent>())->__ctor(this->_body->BodyBox, ([&]() { auto __t32 = this; return ::System::Delegate<bool()>::Method((intptr_t)2090, __t32, [__t32]() -> bool { return __t32->Interact(); }); }())))); this->AddComponent(__t30, __t31); }());
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow>())->__ctor_Map_GameObject_i_s(map, static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(924));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjDog::TrackKills(bool pieceOfPower) -> void {
    int32_t animalKills = (::ProjectZ::Game1::GameManager->SaveManager->GetInt_s_i(__S(448), 0) + 1);
    if ((animalKills >= 8))
    {
        ::ProjectZ::InGame::SaveLoad::AchievementManager::Earn(101, true);
        ::ProjectZ::Game1::GameManager->SaveManager->RemoveInt(__S(448));
    }
    else
    {
        ::ProjectZ::Game1::GameManager->SaveManager->SetInt(__S(448), animalKills);
    }
    this->_damageState->BaseOnDeath(pieceOfPower);
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjDog::Reset() -> void {
    (this->_damageField->IsActive = false);
    (this->_hitComponent->IsActive = true);
    (this->_pushComponent->IsActive = true);
    (this->_interactComponent->IsActive = true);
    this->_aiComponent->ChangeState(__S(96), false);
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjDog::OnKeyChange() -> void {
    if (::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(679)))
    {
        return;
    }
    ::System::String* marinPosition = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(__S(2586));
    if ((!::System::String::IsNullOrEmpty(marinPosition)))
    {
        ::System::Array<::System::String*>* splitString = marinPosition->Split((char16_t)44, static_cast<::System::StringSplitOptions>(0));
        if ((splitString->get_Length() == 2))
        {
            int32_t posX{};
            ::System::Prim<int32_t>::TryParse(splitString->at(0), posX);
            int32_t posY{};
            ::System::Prim<int32_t>::TryParse(splitString->at(1), posY);
            (this->_marinPosition = ::Microsoft::Xna::Framework::Vector2(static_cast<float>(posX), static_cast<float>(posY)));
        }
    }
    else
    {
        (this->_marinPosition = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjDog::InitIdle() -> void {
    ((this->_body->VelocityTarget).X = 0.0f);
    ((this->_body->VelocityTarget).Y = 0.0f);
    this->_animator->Play_s(::System::String::Concat(__S(1041), ::System::ToStr(this->_direction)));
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjDog::InitWalking() -> void {
    float rotation = (static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(0, 628)) / 100.0f);
    float speed = (static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(40, 55)) / 100.0f);
    (this->_body->VelocityTarget = (::Microsoft::Xna::Framework::Vector2(static_cast<float>(::System::Math::Sin(static_cast<double>(rotation))), static_cast<float>(::System::Math::Cos(static_cast<double>(rotation)))) * speed));
    this->UpdateAnimation();
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjDog::UpdateWalking() -> void {
    if (this->_body->IsGrounded)
    {
        ((this->_body->Velocity).Z = 0.85f);
        if ((this->_marinPosition != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
        {
            ::Microsoft::Xna::Framework::Vector2 direction = (this->_marinPosition - this->EntityPosition->get_Position());
            float distance = (direction).Length();
            if ((distance < 24.0f))
            {
                ((this->_body->Velocity).Z = 0.0f);
                (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
                (this->_direction = (((direction).X < 0.0f) ? 0 : 1));
                this->_animator->Play_s(::System::String::Concat(__S(1041), ::System::ToStr(this->_direction)));
                this->_aiComponent->ChangeState(__S(2585), false);
            }
            else
            {
                if ((distance < 64.0f))
                {
                    if ((direction != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
                    {
                        (direction).Normalize();
                    }
                    (this->_body->VelocityTarget = (direction * 0.5f));
                    this->UpdateAnimation();
                }
            }
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjDog::OnBurn() -> void {
    (this->_damageField->IsActive = false);
    (this->_hitComponent->IsActive = false);
    (this->_pushComponent->IsActive = false);
    (this->_interactComponent->IsActive = false);
    this->_animator->Pause();
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjDog::UpdateListening() -> void {
    if ((this->_marinPosition == ::Microsoft::Xna::Framework::Vector2::get_Zero()))
    {
        this->_aiComponent->ChangeState(__S(1049), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjDog::InitAttack() -> void {
    ::Microsoft::Xna::Framework::Vector2 playerDirection = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - this->EntityPosition->get_Position());
    if ((playerDirection != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
    {
        (playerDirection).Normalize();
    }
    (this->_body->VelocityTarget = (playerDirection * 3.0f));
    (this->_body->IsGrounded = false);
    ((this->_body->Velocity).Z = 1.45f);
    (this->_damageField->IsActive = true);
    this->UpdateAnimation();
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjDog::UpdateAttack() -> void {
    if (this->_body->IsGrounded)
    {
        (this->_damageField->IsActive = false);
        this->_aiComponent->ChangeState(__S(96), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjDog::UpdateAnimation() -> void {
    (this->_direction = (((this->_body->VelocityTarget).X < 0.0f) ? 0 : 1));
    this->_animator->Play_s(::System::String::Concat(__S(1041), ::System::ToStr(this->_direction)));
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjDog::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    if ((::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(710)) || ::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(236))))
    {
        return false;
    }
    if ((type == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Continues))
    {
        ::ProjectZ::InGame::GameObjects::Base::Systems::SystemBody::MoveBody(this->_body, ((::Microsoft::Xna::Framework::Vector2((direction).X, (direction).Y) * 0.33f) * ::ProjectZ::Game1::TimeMultiplier), this->_body->CollisionTypes, false, false, false);
        this->_body->Position->NotifyListeners();
        if (::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(1049)))
        {
            return true;
        }
        this->_aiComponent->ChangeState(__S(1049), false);
        float offsetAngle = ::Microsoft::Xna::Framework::MathHelper::ToRadians(static_cast<float>((::ProjectZ::Game1::RandomNumber->Next(55, 85) * ((::ProjectZ::Game1::RandomNumber->Next(0, 2) * 2) - 1))));
        ::Microsoft::Xna::Framework::Vector2 newDirection = (::Microsoft::Xna::Framework::Vector2((((direction).X * static_cast<float>(::System::Math::Cos(static_cast<double>(offsetAngle)))) - ((direction).Y * static_cast<float>(::System::Math::Sin(static_cast<double>(offsetAngle))))), (((direction).X * static_cast<float>(::System::Math::Sin(static_cast<double>(offsetAngle)))) + ((direction).Y * static_cast<float>(::System::Math::Cos(static_cast<double>(offsetAngle)))))) * 0.5f);
        (this->_body->VelocityTarget = newDirection);
        this->UpdateAnimation();
    }
    return true;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjDog::OnCollision(::ProjectZ::InGame::Things::Values_BodyCollision moveCollision) -> void {
    if (::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(236)))
    {
        return;
    }
    if (((moveCollision & ::ProjectZ::InGame::Things::Values_BodyCollision::Horizontal) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)))
    {
        if ((!this->_changeDirectionSwitch->State))
        {
            return;
        }
        this->_changeDirectionSwitch->Reset();
        ((this->_body->VelocityTarget).X = (-(this->_body->VelocityTarget).X));
        this->UpdateAnimation();
    }
    else
    {
        if (((moveCollision & ::ProjectZ::InGame::Things::Values_BodyCollision::Vertical) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)))
        {
            ((this->_body->VelocityTarget).Y = (-(this->_body->VelocityTarget).Y));
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjDog::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* originObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if (::ProjectZ::InGame::Things::GameSettings::NoAnimalDamage)
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    if (((hitType == ::ProjectZ::InGame::Things::HitType::MagicPowder) || (hitType == ::ProjectZ::InGame::Things::HitType::MagicRod)))
    {
        if (!::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(679)))
        {
            this->_aiComponent->ChangeState(__S(679), false);
            float speedMultiply = ((hitType == ::ProjectZ::InGame::Things::HitType::MagicPowder) ? 0.125f : 0.5f);
            ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(683), true, 1.0f, 0.0f, false, 0.0f);
            return ::ProjectZ::InGame::Things::Values_HitCollision::Enemy;
        }
    }
    if ((::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(96)) || ::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(1049))))
    {
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(682), true, 1.0f, 0.0f, false, 0.0f);
        this->_aiComponent->ChangeState(__S(710), false);
        this->_damageState->SetDamageState(true);
        (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3((direction * 1.5f), 0.0f));
        return ::ProjectZ::InGame::Things::Values_HitCollision::Enemy;
    }
    return ::ProjectZ::InGame::Things::Values_HitCollision::None;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjDog::Interact() -> bool {
    if (::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(2585)))
    {
        ::ProjectZ::Game1::GameManager->StartDialogPath(__S(2587));
    }
    else
    {
        ::ProjectZ::Game1::GameManager->StartDialogPath(__S(2583));
    }
    return true;
}

// ---- ObjLink.cs
auto ::ProjectZ::InGame::GameObjects::ObjLink::__ctor() -> ::ProjectZ::InGame::GameObjects::ObjLink* {
    this->_animationOffsetX = -7;
    this->_animationOffsetY = -16;
    this->WalkSpeed = 1.0f;
    this->WalkSpeedPoP = 1.25f;
    this->BootsRunningSpeed = 2.0f;
    this->SwimSpeed = 0.5f;
    this->SwimSpeedA = 1.0f;
    this->_walkDirection = ::System::Array<::Microsoft::Xna::Framework::Vector2>::Of({::Microsoft::Xna::Framework::Vector2(-1.0f, 0.0f), ::Microsoft::Xna::Framework::Vector2(0.0f, -1.0f), ::Microsoft::Xna::Framework::Vector2(1.0f, 0.0f), ::Microsoft::Xna::Framework::Vector2(0.0f, 1.0f)});
    this->CurrentField = ::Microsoft::Xna::Framework::Rectangle::get_Empty();
    this->PreviousField = ::Microsoft::Xna::Framework::Rectangle::get_Empty();
    this->ContrastField = ::Microsoft::Xna::Framework::Rectangle::get_Empty();
    this->_fieldCrossDirection = -1;
    this->_scrollDirection = 3;
    this->Followers = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObjectFollower*>>();
    this->_flyingSpeed = 0.5f;
    this->_baseRepelStrength = 2.45f;
    this->_swimRepelStrength = 2.25f;
    this->_repelCancelFactor = 0.12f;
    this->_swordChargeCounter = 100.0f;
    this->_swordPokeTime = 100.0f;
    this->_shieldNudgeScale = 1.0f;
    this->_shieldCancelFactor = 0.05f;
    this->BombList = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Things::ObjBomb*>>();
    this->_destroyableWallList = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->_bootsParticleTime = 120.0f;
    this->_bootsMaxSpeed = 2.0f;
    this->Hookshot = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjHookshot>())->__ctor();
    this->Boomerang = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjBoomerang>())->__ctor();
    this->_ocarinaList = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->_canJump = true;
    this->CloakTransitionTime = 2200;
    this->CloakTransitionOutTime = 2500;
    this->_noteInit = ::System::Array<bool>::Of({false, false});
    this->_noteSpriteIndex = ::System::Array<int32_t>::Of({0, 0});
    this->_instrumentCycleTime = 1000;
    this->_showInstrumentOffset = ::System::Array<::Microsoft::Xna::Framework::Vector2>::Of({::Microsoft::Xna::Framework::Vector2(-15.0f, -30.0f), ::Microsoft::Xna::Framework::Vector2(15.0f, -30.0f), ::Microsoft::Xna::Framework::Vector2(30.0f, 15.0f), ::Microsoft::Xna::Framework::Vector2(30.0f, -15.0f), ::Microsoft::Xna::Framework::Vector2(15.0f, 30.0f), ::Microsoft::Xna::Framework::Vector2(-15.0f, 30.0f), ::Microsoft::Xna::Framework::Vector2(-30.0f, -15.0f), ::Microsoft::Xna::Framework::Vector2(-30.0f, 15.0f)});
    this->_noteSourceRectangles = ::System::Array<::Microsoft::Xna::Framework::Rectangle>::Of({::Microsoft::Xna::Framework::Rectangle(145, 97, 10, 12), ::Microsoft::Xna::Framework::Rectangle(156, 97, 6, 12)});
    this->_instrumentMusicIndex = ::System::Array<int32_t>::Of({31, 39, 40, 41, 42, 43, 44, 45});
    this->disable_acorn_spawn = false;
    this->disable_power_spawn = false;
    this->swordbeam_level1 = false;
    this->swordbeam_always = false;
    this->swordpoke_keeps_charge = false;
    this->feather_swimming2d = false;
    this->bracelet_fast_pickup = false;
    this->sword_charge_time = 670.0f;
    this->boots_charge_time = 533.0f;
    this->feather_velocity = 2.35f;
    this->corner_sidestep = 2.5f;
    this->light_source = false;
    this->light_red = 255;
    this->light_grn = 255;
    this->light_blu = 255;
    this->light_bright = 1.0f;
    this->light_size = 120;
    this->dmg_shader_mark0 = 0.1f;
    this->dmg_shader_mark1 = 0.725f;
    this->dmg_shader_color1_red = 255.0f;
    this->dmg_shader_color1_grn = 181.0f;
    this->dmg_shader_color1_blu = 49.0f;
    this->dmg_shader_color2_red = 222.0f;
    this->dmg_shader_color2_grn = 0.0f;
    this->dmg_shader_color2_blu = 0.0f;
    this->dmg_shader_color3_red = 0.0f;
    this->dmg_shader_color3_grn = 0.0f;
    this->dmg_shader_color3_blu = 0.0f;
    this->MaxSwimSpeed2D = 0.5f;
    this->ClimbSpeed = 0.7f;
    this->LastGroundY2D = 3.4028235E+38f;
    this->_bootKnockbackPushX2D = 0.5f;
    this->_bootKnockbackPushY2D = 2.0f;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(static_cast<::ProjectZ::InGame::Map::Map*>(nullptr));
    ::System::String* modFile = ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::get_PathLAHDMods(), __S(2787));
    ::ProjectZ::InGame::Things::ModFile::Parse(modFile, static_cast<::System::Object*>(this));
    ::ProjectZ::InGame::Graphics::Resources::DamageSpriteShader0->FloatParameter->set_Item(__S(2788), this->dmg_shader_mark0);
    ::ProjectZ::InGame::Graphics::Resources::DamageSpriteShader0->FloatParameter->set_Item(__S(2789), this->dmg_shader_mark1);
    ::ProjectZ::InGame::Graphics::Resources::DamageSpriteShader0->set_Item(__S(2790), ::Microsoft::Xna::Framework::Vector4((this->dmg_shader_color1_red / 255.0f), (this->dmg_shader_color1_grn / 255.0f), (this->dmg_shader_color1_blu / 255.0f), 1.0f));
    ::ProjectZ::InGame::Graphics::Resources::DamageSpriteShader0->set_Item(__S(2791), ::Microsoft::Xna::Framework::Vector4((this->dmg_shader_color2_red / 255.0f), (this->dmg_shader_color2_grn / 255.0f), (this->dmg_shader_color2_blu / 255.0f), 1.0f));
    ::ProjectZ::InGame::Graphics::Resources::DamageSpriteShader0->set_Item(__S(2792), ::Microsoft::Xna::Framework::Vector4((this->dmg_shader_color3_red / 255.0f), (this->dmg_shader_color3_grn / 255.0f), (this->dmg_shader_color3_blu / 255.0f), 1.0f));
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(0.0f, 0.0f, 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -16, 16, 16));
    (this->Animation = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(312), false));
    (this->AnimatorWeapons = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(2793), false));
    (this->_stunnedParticleSprite = ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(2794)));
    (this->CollisionBoxSize = ::Microsoft::Xna::Framework::Point(8, 8));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -4, -10, 8, 10, 8); (__t1->IsPusher = true); (__t1->IsSlider = true); (__t1->MaxJumpHeight = 3.0f); (__t1->Drag = 0.72f); (__t1->DragAir = 0.72f); (__t1->Gravity = -0.15f); (__t1->Gravity2D = 0.1f); (__t1->AbsorbStop = 0.25f); (__t1->AbsorbPercentage = 1.0f); (__t1->HoleOnPull = ([&]() { auto __t2 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Vector2, float)>::Method((intptr_t)2267, __t2, [__t2](::Microsoft::Xna::Framework::Vector2 __a0, float __a1) -> void { __t2->OnHolePull(__a0, __a1); }); }())); (__t1->HoleAbsorb = ([&]() { auto __t3 = this; return ::System::Delegate<void()>::Method((intptr_t)2268, __t3, [__t3]() -> void { __t3->OnHoleAbsorb(); }); }())); (__t1->MoveCollision = ([&]() { auto __t4 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)2269, __t4, [__t4](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t4->OnMoveCollision(__a0); }); }())); (__t1->CornerCorrection = true); (__t1->CornerCorrectionThreshold = this->corner_sidestep); (__t1->CollisionTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(85)); return __t1; }()));
    (this->DamageCollider = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, -5.0f, -10.0f, 10.0f, 10.0f, 8.0f));
    (this->_powderOffset = ::System::Array<::Microsoft::Xna::Framework::Vector2>::Of({::Microsoft::Xna::Framework::Vector2(-12.0f, 0.0f), ::Microsoft::Xna::Framework::Vector2(-2.0f, static_cast<float>(((-(this->CollisionBoxSize).Y) - 5))), ::Microsoft::Xna::Framework::Vector2(12.0f, 0.0f), ::Microsoft::Xna::Framework::Vector2(2.0f, 10.0f)}));
    (this->_boomerangOffset = ::System::Array<::Microsoft::Xna::Framework::Vector2>::Of({::Microsoft::Xna::Framework::Vector2(-10.0f, -3.0f), ::Microsoft::Xna::Framework::Vector2(-2.0f, static_cast<float>(((-(this->CollisionBoxSize).Y) - 1))), ::Microsoft::Xna::Framework::Vector2(10.0f, -3.0f), ::Microsoft::Xna::Framework::Vector2(2.0f, 6.0f)}));
    (this->_arrowOffset = ::System::Array<::Microsoft::Xna::Framework::Vector2>::Of({::Microsoft::Xna::Framework::Vector2(-6.0f, -2.0f), ::Microsoft::Xna::Framework::Vector2(-2.0f, static_cast<float>(((-(this->CollisionBoxSize).Y) - 1))), ::Microsoft::Xna::Framework::Vector2(6.0f, -2.0f), ::Microsoft::Xna::Framework::Vector2(2.0f, 2.0f)}));
    (this->_magicRodOffset = ::System::Array<::Microsoft::Xna::Framework::Vector2>::Of({::Microsoft::Xna::Framework::Vector2(-10.0f, -4.0f), ::Microsoft::Xna::Framework::Vector2(-4.0f, static_cast<float>(((-(this->CollisionBoxSize).Y) - 4))), ::Microsoft::Xna::Framework::Vector2(10.0f, -4.0f), ::Microsoft::Xna::Framework::Vector2(3.0f, 2.0f)}));
    (this->_shootSwordOffset = ::System::Array<::Microsoft::Xna::Framework::Vector2>::Of({::Microsoft::Xna::Framework::Vector2(-6.0f, -4.0f), ::Microsoft::Xna::Framework::Vector2(-4.0f, static_cast<float>(((-(this->CollisionBoxSize).Y) - 3))), ::Microsoft::Xna::Framework::Vector2(6.0f, -4.0f), ::Microsoft::Xna::Framework::Vector2(3.0f, 2.0f)}));
    (this->_hookshotOffset = ::System::Array<::Microsoft::Xna::Framework::Vector2>::Of({::Microsoft::Xna::Framework::Vector2(-5.0f, -4.0f), ::Microsoft::Xna::Framework::Vector2(-3.0f, static_cast<float>(((-(this->CollisionBoxSize).Y) - 2))), ::Microsoft::Xna::Framework::Vector2(5.0f, -4.0f), ::Microsoft::Xna::Framework::Vector2(3.0f, 0.0f)}));
    (this->_shovelOffset = ::System::Array<::Microsoft::Xna::Framework::Vector2>::Of({::Microsoft::Xna::Framework::Vector2(-9.0f, -1.0f), ::Microsoft::Xna::Framework::Vector2(0.0f, -14.0f), ::Microsoft::Xna::Framework::Vector2(9.0f, -1.0f), ::Microsoft::Xna::Framework::Vector2(0.0f, 1.0f)}));
    (this->_bombOffset = ::System::Array<::Microsoft::Xna::Framework::Vector2>::Of({::Microsoft::Xna::Framework::Vector2(-10.0f, 0.0f), ::Microsoft::Xna::Framework::Vector2(0.0f, static_cast<float>(((-(this->CollisionBoxSize).Y) - 2))), ::Microsoft::Xna::Framework::Vector2(10.0f, 0.0f), ::Microsoft::Xna::Framework::Vector2(0.0f, 8.0f)}));
    (this->_pokeAnimationOffset = ::System::Array<::Microsoft::Xna::Framework::Point>::Of({::Microsoft::Xna::Framework::Point(-16, -4), ::Microsoft::Xna::Framework::Point(-4, ((-(this->CollisionBoxSize).Y) - 16)), ::Microsoft::Xna::Framework::Point(16, -4), ::Microsoft::Xna::Framework::Point(5, 12)}));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    (this->_drawBody = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_DrawFunc_i(this->_body, ([&]() { auto __t5 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)2270, __t5, [__t5](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t5->DrawLink(__a0); }); }()), ::ProjectZ::InGame::Things::Values::LayerPlayer));
    (this->_bodyDrawFunction = this->_drawBody->Draw);
    (this->_drawBody->Draw = ([&]() { auto __t6 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)2271, __t6, [__t6](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t6->Draw(__a0); }); }()));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent>())->__ctor_KeyChangeTemplate(([&]() { auto __t7 = this; return ::System::Delegate<void()>::Method((intptr_t)2272, __t7, [__t7]() -> void { __t7->OnKeyChange(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->Animation, this->_sprite, ::Microsoft::Xna::Framework::Vector2(static_cast<float>(this->_animationOffsetX), static_cast<float>(this->_animationOffsetY)))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyCollisionComponent>())->__ctor(this->_body, ::ProjectZ::InGame::Things::Values_CollisionTypes::Player)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t8 = this; return ::System::Delegate<void()>::Method((intptr_t)2273, __t8, [__t8]() -> void { __t8->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_drawBody));
    ([&]() { auto __t9 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index; auto __t10 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_shadowComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent>())->__ctor(this->_body, this->_sprite))); this->AddComponent(__t9, __t10); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::LightDrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::LightDrawComponent>())->__ctor_DrawTemplate(([&]() { auto __t11 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)2274, __t11, [__t11](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t11->DrawLight(__a0); }); }()))));
    this->EntityPosition->AddPositionListener(::System::TypeOf<::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent>(), ([&]() { auto __t12 = this; return ::System::Delegate<void(::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition*)>::Method((intptr_t)2275, __t12, [__t12](::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition* __a0) -> void { __t12->UpdatePositionCarriedObject(__a0); }); }()));
    this->AlterMoveSpeed(::ProjectZ::InGame::Things::GameSettings::MoveSpeedAdded);
    (this->AnimatorWeapons->OnAnimationFinished = ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            if (((!this->_body->IsGrounded) && (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::AttackJumping)))
            {
                if (this->_isHoldingSword)
                {
                    ::System::String* shieldString = (this->CarryShield ? ((::ProjectZ::Game1::GameManager->ShieldLevel == 2) ? __S(2795) : __S(2796)) : __S(97));
                    (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::ChargeJumping);
                    this->PlayWeaponAnimation(__S(226), this->Direction);
                    this->Animation->Play_s(::System::String::Concat(::System::String::Concat(__S(2797), shieldString), ::System::ToStr(this->Direction)));
                    (this->_swordPokeCounter = this->_swordPokeTime);
                }
                else
                {
                    (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Jumping);
                    this->Animation->Play_s(::System::String::Concat(__S(2492), ::System::ToStr(this->Direction)));
                }
            }
            return;
        }));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::NotifyPushing(::ProjectZ::Base::Box stoneBox) -> void {
    (this->PushingTimer = 50.0f);
    (this->_pushingBox = stoneBox);
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::UpdateScrollDirection() -> void {
    ::Microsoft::Xna::Framework::Vector2 velocity = ((this->_isFlying && (static_cast<::System::Object*>(this->_objRooster) != static_cast<::System::Object*>(nullptr))) ? this->_objRooster->get_FlyVelocity() : this->_body->VelocityTarget);
    (this->_scrollDirection = (((!::ProjectZ::InGame::Map::MapManager::Camera->get_FieldScrollActive()) && ((velocity).LengthSquared() >= 0.0001f)) ? this->ToDirection(velocity) : this->_scrollDirection));
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::Update() -> void {
    ::ProjectZ::InGame::GameSystems::CheatSystem::RefreshItemCheat(::ProjectZ::InGame::Things::GameSettings::ChInfinRupees, __S(0), 999, 999, __S(77));
    ::ProjectZ::InGame::GameSystems::CheatSystem::RefreshItemCheat(::ProjectZ::InGame::Things::GameSettings::ChInfinPowder, __S(84), 20, 40, __S(83));
    ::ProjectZ::InGame::GameSystems::CheatSystem::RefreshItemCheat(::ProjectZ::InGame::Things::GameSettings::ChInfinBombs, __S(86), 30, 60, __S(85));
    ::ProjectZ::InGame::GameSystems::CheatSystem::RefreshItemCheat(::ProjectZ::InGame::Things::GameSettings::ChInfinArrows, __S(87), 30, 60, __S(79));
    this->UpdateCurrentField();
    if ((this->PreventDamageTimer > 0.0f))
    {
        (this->PreventDamageTimer -= ::ProjectZ::Game1::DeltaTime);
        if ((this->PreventDamageTimer <= 0.0f))
        {
            (this->PreventDamageTimer = 0.0f);
        }
    }
    if ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::FallRotateEntry))
    {
        (this->_fallEntryCounter += static_cast<double>(::ProjectZ::Game1::DeltaTime));
        (this->Direction = (static_cast<int32_t>((static_cast<double>(this->DirectionEntry) + ((this->_fallEntryCounter + 96.0) / 48.0))) % 4));
        if (this->_body->IsGrounded)
        {
            (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle);
        }
        this->UpdateAnimation();
    }
    if ((this->IsTransitioning || this->_wasTransitioning))
    {
        (this->_wasTransitioning = this->IsTransitioning);
        return;
    }
    if ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Pushed))
    {
        (this->_pushCounter += ::ProjectZ::Game1::DeltaTime);
        if ((this->_pushCounter > static_cast<float>(this->_pushTime)))
        {
            this->EntityPosition->Set_Vector2(this->_pushEnd);
            (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle);
        }
        else
        {
            float percentage = ::System::MathF::Sin((((this->_pushCounter / static_cast<float>(this->_pushTime)) * 3.1415927f) * 0.5f));
            ::Microsoft::Xna::Framework::Vector2 newPosition = ::Microsoft::Xna::Framework::Vector2::Lerp(this->_pushStart, this->_pushEnd, percentage);
            this->EntityPosition->Set_Vector2(newPosition);
        }
    }
    if (((static_cast<::System::Object*>(this->_carriedComponent) != static_cast<::System::Object*>(nullptr)) && this->_carriedComponent->IsPickedUp))
    {
        this->UpdatePositionCarriedObject(this->EntityPosition);
    }
    if ((!this->UpdatePlayer))
    {
        if ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::ShowToadstool))
        {
            (::ProjectZ::Game1::GameManager->InGameOverlay->DisableInventoryToggle = true);
        }
        (this->UpdatePlayer = true);
        if ((!this->Is2DMode))
        {
            this->UpdateAnimation();
        }
        else
        {
            this->UpdateFrozen2D();
        }
        this->UpdateDive();
        this->UpdateOcarinaAnimation();
        this->UpdateDrawComponents();
        return;
    }
    this->UpdateLowHealthFlag();
    if ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::FinalInstruments))
    {
        (this->_finalSeqCounter -= static_cast<double>(::ProjectZ::Game1::DeltaTime));
        if ((this->_finalIndex == 0))
        {
            if ((this->_finalSeqCounter <= 0.0))
            {
                (this->_finalIndex = 1);
                (this->_finalSeqCounter += 2250.0);
                this->Animation->Play_s(__S(2798));
                ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(2799), true, 1.0f, 0.0f, false, 0.0f);
            }
        }
        else
        {
            if ((this->_finalIndex == 1))
            {
                if ((this->_finalSeqCounter <= 0.0))
                {
                    ::System::cast<::ProjectZ::InGame::GameSystems::MapShowSystem>(::ProjectZ::Game1::GameManager->GameSystems->get_Item(::System::TypeOf<::ProjectZ::InGame::GameSystems::MapShowSystem>()))->StartEnding();
                }
            }
        }
        return;
    }
    else
    {
        if ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::CloakShow0))
        {
            (this->_cloakTransitionCounter += ::ProjectZ::Game1::DeltaTime);
            (this->_cloakPercentage = (this->_cloakTransitionCounter / static_cast<float>(this->CloakTransitionTime)));
            if ((this->_cloakTransitionCounter > static_cast<float>(this->CloakTransitionTime)))
            {
                (this->_cloakPercentage = 1.0f);
                if ((static_cast<::System::Object*>(this->ShowItem) == static_cast<::System::Object*>(nullptr)))
                {
                    ::ProjectZ::Game1::GameManager->StartDialog(__S(2800));
                    (::ProjectZ::Game1::GameManager->CloakType = ::ProjectZ::InGame::Things::GameManager::CloakGreen);
                }
                else
                {
                    if (::System::String::op_Equality(this->ShowItem->Name, __S(431)))
                    {
                        ::ProjectZ::Game1::GameManager->StartDialog(__S(556));
                    }
                    else
                    {
                        if (::System::String::op_Equality(this->ShowItem->Name, __S(432)))
                        {
                            ::ProjectZ::Game1::GameManager->StartDialog(__S(555));
                        }
                    }
                }
                (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::CloakShow1);
                if ((static_cast<::System::Object*>(this->_collectedShowItem) != static_cast<::System::Object*>(nullptr)))
                {
                    ::ProjectZ::Game1::GameManager->CollectItem(this->_collectedShowItem, 0, true, false);
                    (this->_collectedShowItem = static_cast<::ProjectZ::InGame::Things::GameItemCollected*>(nullptr));
                }
                (this->ShowItem = static_cast<::ProjectZ::InGame::Things::GameItem*>(nullptr));
            }
        }
        else
        {
            if ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::CloakShow1))
            {
                (this->_cloakTransitionOutCounter += ::ProjectZ::Game1::DeltaTime);
                ::ProjectZ::InGame::GameSystems::MapTransitionSystem* transitionSystem = ::System::cast<::ProjectZ::InGame::GameSystems::MapTransitionSystem>(::ProjectZ::Game1::GameManager->GameSystems->get_Item(::System::TypeOf<::ProjectZ::InGame::GameSystems::MapTransitionSystem>()));
                transitionSystem->SetColorMode(::Microsoft::Xna::Framework::Color::get_White(), ::Microsoft::Xna::Framework::MathHelper::Clamp((this->_cloakTransitionOutCounter / 1000.0f), 0.0f, 1.0f), true);
                if ((this->_cloakTransitionOutCounter > static_cast<float>(this->CloakTransitionOutTime)))
                {
                    ::ProjectZ::Game1::GameManager->StartDialogPath(__S(2801));
                    (this->Direction = 3);
                    (this->MapTransitionStart = ::System::Nullable<::Microsoft::Xna::Framework::Vector2>((::Microsoft::Xna::Framework::Vector2)(this->EntityPosition->get_Position())));
                    (this->MapTransitionEnd = this->MapTransitionStart);
                    (this->TransitionOutWalking = false);
                    ::System::cast<::ProjectZ::InGame::GameSystems::MapTransitionSystem>(::ProjectZ::Game1::GameManager->GameSystems->get_Item(::System::TypeOf<::ProjectZ::InGame::GameSystems::MapTransitionSystem>()))->AppendMapChange_s_s_b_b_Color_b(__S(2663), __S(2802), false, true, ::Microsoft::Xna::Framework::Color::get_White(), true);
                }
            }
            else
            {
                if ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::ShowToadstool))
                {
                    (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle);
                }
                else
                {
                    if ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::SwordShowLv2))
                    {
                        (this->_showSwordL2ParticleCounter += ::ProjectZ::Game1::DeltaTime);
                        if (((this->_showSwordL2ParticleCounter > 4800.0f) && (!this->_shownSwordLv2Dialog)))
                        {
                            (this->_shownSwordLv2Dialog = true);
                            (this->_showSwordL2ParticleCounter = 0.0f);
                            ::ProjectZ::Game1::AudioManager->SetMusic(-1, 2, true);
                            ::ProjectZ::Game1::GameManager->StartDialogPath(__S(2803));
                        }
                        else
                        {
                            if (this->_shownSwordLv2Dialog)
                            {
                                (this->ShowItem = static_cast<::ProjectZ::InGame::Things::GameItem*>(nullptr));
                                (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle);
                            }
                        }
                    }
                    else
                    {
                        if (((((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::PickingUp) && (!this->_pickingUpInstrument)) && (!this->_pickingUpSword)) && (!this->_pickingUpAnglerKey)))
                        {
                            (::ProjectZ::Game1::GameManager->InGameOverlay->DisableInventoryToggle = true);
                            if ((this->_body->IsGrounded || this->_pickupWhileSwimming))
                            {
                                (this->FreezeWorldAroundPlayer = true);
                            }
                        }
                        else
                        {
                            if ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::TeleporterUpWait))
                            {
                                (this->_holeTeleportCounter += static_cast<double>(::ProjectZ::Game1::DeltaTime));
                                if ((this->_holeTeleportCounter > 1000.0))
                                {
                                    (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::TeleporterUp);
                                    (this->_holeTeleportCounter -= 1000.0);
                                    (this->_shadowComponent->Transparency = 0.0f);
                                    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(2804), true, 1.0f, 0.0f, false, 0.0f);
                                    for (::ProjectZ::InGame::GameObjects::Base::GameObjectFollower* follower : ::System::iter(*(this->Followers)))
                                    {
                                        ::ProjectZ::InGame::GameObjects::NPCs::ObjMarin* marin{};
                                        if ((((marin = dynamic_cast<::ProjectZ::InGame::GameObjects::NPCs::ObjMarin*>(follower)) != nullptr)))
                                        {
                                            marin->StartWorldTeleportRise(400.0f);
                                        }
                                        else
                                        {
                                            ::ProjectZ::InGame::GameObjects::NPCs::ObjCock* cock{};
                                            if ((((cock = dynamic_cast<::ProjectZ::InGame::GameObjects::NPCs::ObjCock*>(follower)) != nullptr)))
                                            {
                                                cock->StartWorldTeleportRise(400.0f);
                                            }
                                        }
                                    }
                                    if ((static_cast<::System::Object*>(this->_objBowWow) != static_cast<::System::Object*>(nullptr)))
                                    {
                                        this->_objBowWow->StartWorldTeleportRise(400.0f);
                                    }
                                }
                            }
                            else
                            {
                                if ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::TeleporterUp))
                                {
                                    (this->_holeTeleportCounter += static_cast<double>(::ProjectZ::Game1::DeltaTime));
                                    int32_t time_ = 400;
                                    (this->EntityPosition->Z = (static_cast<float>((this->_holeTeleportCounter / static_cast<double>(time_))) * 128.0f));
                                    (this->Direction = (static_cast<int32_t>((this->_holeTeleportCounter / 64.0)) % 4));
                                    float percentage = ::Microsoft::Xna::Framework::MathHelper::Clamp((1.0f - ((static_cast<float>(this->_holeTeleportCounter) - static_cast<float>((time_ - 100))) / 100.0f)), 0.0f, 1.0f);
                                    (this->SpriteTransparency = percentage);
                                    (this->_shadowComponent->Transparency = percentage);
                                    if ((this->_holeTeleportCounter > static_cast<double>(time_)))
                                    {
                                        (this->_holeTeleportCounter -= static_cast<double>(time_));
                                        ::ProjectZ::InGame::GameObjects::Things::ObjOverworldTeleporter* teleporter{};
                                        if (::ProjectZ::InGame::GameObjects::Things::ObjOverworldTeleporter::TeleporterDictionary->TryGetValue(this->HoleTeleporterId, teleporter))
                                        {
                                            teleporter->SetNextTeleporterPosition();
                                        }
                                        else
                                        {
                                            (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle);
                                        }
                                    }
                                }
                                else
                                {
                                    if ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::TeleportFallWait))
                                    {
                                        (this->_holeTeleportCounter += static_cast<double>(::ProjectZ::Game1::DeltaTime));
                                        int32_t time_ = 350;
                                        if ((this->_holeTeleportCounter > static_cast<double>(time_)))
                                        {
                                            (this->_holeTeleportCounter -= static_cast<double>((time_ - 50)));
                                            (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3(0.0f, 0.0f, 0.0f));
                                            (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::TeleportFall);
                                        }
                                    }
                                    else
                                    {
                                        if ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::TeleportFall))
                                        {
                                            (this->_holeTeleportCounter += static_cast<double>(::ProjectZ::Game1::DeltaTime));
                                            (this->Direction = (static_cast<int32_t>((this->_holeTeleportCounter / 64.0)) % 4));
                                            float percentage = ::Microsoft::Xna::Framework::MathHelper::Clamp((static_cast<float>(this->_holeTeleportCounter) / 100.0f), 0.0f, 1.0f);
                                            if (this->_body->IsGrounded)
                                            {
                                                (percentage = 1.0f);
                                                (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle);
                                                this->UpdateSaveLocation();
                                                if (::ProjectZ::InGame::Things::GameSettings::Autosave)
                                                {
                                                    ::ProjectZ::InGame::SaveLoad::SettingsSaveLoad::SaveSettings();
                                                    ::ProjectZ::InGame::SaveLoad::SaveGameSaveLoad::SaveGame(::ProjectZ::Game1::GameManager, true);
                                                }
                                                (::ProjectZ::InGame::Map::Camera::SnapCamera = false);
                                            }
                                            (this->SpriteTransparency = percentage);
                                            (this->_shadowComponent->Transparency = percentage);
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    if ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Knockout))
    {
        return;
    }
    if (((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::InitStunned) && ((this->_hitVelocity).Length() < 0.25f)))
    {
        this->Animation->Play_s(__S(698));
        (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Stunned);
    }
    if ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Stunned))
    {
        if ((this->_stunnedCounter > 0.0f))
        {
            (this->_body->DragAir = 0.95f);
            (this->_stunnedCounter -= ::ProjectZ::Game1::DeltaTime);
        }
        if ((this->_stunnedCounter <= 0.0f))
        {
            (this->_body->DragAir = 0.9f);
            (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle);
        }
    }
    this->AnimatorWeapons->Update();
    this->UpdateItem();
    if (this->Is2DMode)
    {
        this->Update2D();
    }
    else
    {
        this->Update3D();
    }
    this->UpdateOcarina();
    this->UpdateDamageShader();
    (this->_hitCount -= static_cast<double>(::ProjectZ::Game1::DeltaTime));
    if ((this->_savedPreItemPickup && ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle) || (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Swimming))))
    {
        this->EndPickup();
    }
    if (((::ProjectZ::Game1::GameManager->CurrentHealth <= 0) && (!::ProjectZ::Game1::GameManager->UseShockEffect)))
    {
        this->OnDeath();
    }
    this->UpdateDrawComponents();
    if ((this->PushingTimer > 0.0f))
    {
        (this->PushingTimer -= ::ProjectZ::Game1::DeltaTime);
    }
    if ((this->DisableItemCounter > 0.0f))
    {
        (this->DisableItemCounter -= ::ProjectZ::Game1::DeltaTime);
    }
    if ((this->DisableItemCounter <= 0.0f))
    {
        (this->DisableItems = false);
    }
    (this->HoleResetRoom = static_cast<::System::String*>(nullptr));
    (this->CanWalk = true);
    (this->_canJump = true);
    (this->_isLocked = false);
    (this->_hasStartedJumping = this->_startedJumping);
    (this->_startedJumping = false);
    (this->_currentWalkSpeed = (::ProjectZ::Game1::GameManager->PieceOfPowerIsActive ? this->WalkSpeedPoP : this->WalkSpeed));
    if ((::ProjectZ::Base::InputHandler::KeyPressed(static_cast<::Microsoft::Xna::Framework::Input::Keys>(192)) || ::ProjectZ::Base::InputHandler::KeyPressed(static_cast<::Microsoft::Xna::Framework::Input::Keys>(46))))
    {
        (::ProjectZ::Base::UI::UiManager::HideOverlay = (!::ProjectZ::Base::UI::UiManager::HideOverlay));
    }
    (this->ContrastField = this->CurrentField);
    (this->_fieldSyncPending = false);
    (this->DisableInput = false);
    if (((((!this->IsAttackingState()) && (!this->IsChargingState())) && (!this->AnimatorWeapons->IsPlaying)) && (!this->_bootsRunning)))
    {
        (this->SwordDamageBox = ::ProjectZ::Base::Box::Empty);
    }
    if (((!this->IsBlockingState()) && (!this->_bootsRunning)))
    {
        (this->ShieldBlockBox = ::ProjectZ::Base::Box::Empty);
    }
    (this->IsPoking = false);
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::Update3D() -> void {
    this->UpdateNPCAvoidance();
    this->UpdateIntro();
    this->UpdateBedTransition();
    this->UpdateRafting();
    this->UpdateFlying();
    this->UpdateTeleporting();
    this->UpdateSwordSequence();
    this->UpdateInstrumentSequence();
    this->UpdateSwimmingPartOne();
    this->UpdateIgnoresZ();
    this->UpdateIgnoreHeight();
    this->UpdateDrownResetPosition();
    this->UpdateWalking();
    this->UpdateSwimmingPartTwo();
    this->UpdateMovementPhysics();
    this->UpdateJump();
    this->UpdateSavePosition();
    this->UpdateFallingIntoHole();
    this->UpdateAnimation();
    this->UpdateGhostSpawn();
    this->UpdateSpriteShadow();
    (this->WasPushing = false);
    if (this->IsPushingState())
    {
        (this->WasPushing = true);
        if ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::BlockPushing))
        {
            (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Blocking);
        }
        else
        {
            (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle);
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::UpdateDrawComponents() -> void {
    if (this->_drawInstrumentEffect)
    {
        (this->_drawBody->Layer = ::ProjectZ::InGame::Things::Values::LayerTop);
    }
    else
    {
        (this->_drawBody->Layer = (((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Swimming) && (this->_diveCounter > 0.0f)) ? ::ProjectZ::InGame::Things::Values::LayerBottom : ::ProjectZ::InGame::Things::Values::LayerPlayer));
    }
    if (((((((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Swimming) && (this->_diveCounter > 0.0f)) || (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Drowning)) || (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Drowned)) || (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::BedTransition)) || this->_isTrapped))
    {
        (this->_shadowComponent->IsActive = false);
    }
    else
    {
        (this->_shadowComponent->IsActive = true);
    }
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    if ((!this->get_IsVisible()))
    {
        return;
    }
    if (((((this->Direction != 1) && (this->Direction != 2)) && (!this->_isTrapped)) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::ChargeSwimming)))
    {
        this->_bodyDrawFunction->Invoke(spriteBatch);
    }
    if ((((((this->IsAttackingState() || this->IsChargingState()) || (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::SwordShow1)) || (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::SwordShowPhoto)) || (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::MagicRod)) || (this->_bootsRunning && this->CarrySword)))
    {
        bool changeColor = (((this->_swordChargeCounter <= 0.0f) && (::System::fmod_(::ProjectZ::Game1::TotalGameTime, 133.33333333333334) >= 66.66666666666667)) && (static_cast<::System::Object*>(::ProjectZ::InGame::Map::ObjectManager::CurrentEffect) != static_cast<::System::Object*>(::ProjectZ::InGame::Graphics::Resources::DamageSpriteShader0->Effect)));
        if (changeColor)
        {
            spriteBatch->End();
            ::ProjectZ::InGame::Map::ObjectManager::SpriteBatchBegin(spriteBatch, ::ProjectZ::InGame::Graphics::Resources::DamageSpriteShader0);
        }
        int32_t swordXOffset = ((this->Is2DMode && (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::ChargeSwimming)) ? 6 : 7);
        int32_t swordOffsetY = 0;
        if ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::SwordShowPhoto))
        {
            (swordXOffset = 3);
            (swordOffsetY = 5);
        }
        this->AnimatorWeapons->Draw(spriteBatch, ::Microsoft::Xna::Framework::Vector2((this->EntityPosition->get_X() - static_cast<float>(swordXOffset)), (((this->EntityPosition->get_Y() - 16.0f) - this->EntityPosition->Z) - static_cast<float>(swordOffsetY))), ::Microsoft::Xna::Framework::Color::get_White());
        if (changeColor)
        {
            spriteBatch->End();
            ::ProjectZ::InGame::Map::ObjectManager::SpriteBatchBegin(spriteBatch, static_cast<::ProjectZ::InGame::Graphics::SpriteShader*>(nullptr));
        }
    }
    if ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::SwordShow2))
    {
        ::ProjectZ::InGame::Things::GameItem* itemSword = ::ProjectZ::Game1::GameManager->ItemManager->get_Item(__S(406));
        ::Microsoft::Xna::Framework::Vector2 position = ::Microsoft::Xna::Framework::Vector2(((this->get_BodyRectangle()).X - (static_cast<float>(((itemSword->SourceRectangle).get_Value()).Width) / 2.0f)), (((this->EntityPosition->get_Y() - this->EntityPosition->Z) - 15.0f) - static_cast<float>(((itemSword->SourceRectangle).get_Value()).Height)));
        ::ProjectZ::InGame::Graphics::ItemDrawHelper::DrawItem(spriteBatch, itemSword, position, ::Microsoft::Xna::Framework::Color::get_White(), 1, true);
    }
    if ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::ShowToadstool))
    {
        ::ProjectZ::InGame::Things::GameItem* itemToadstool = ::ProjectZ::Game1::GameManager->ItemManager->get_Item(__S(437));
        ::Microsoft::Xna::Framework::Vector2 position = ::Microsoft::Xna::Framework::Vector2(((this->get_BodyRectangle()).X - (static_cast<float>(((itemToadstool->SourceRectangle).get_Value()).Width) / 2.0f)), (((this->EntityPosition->get_Y() - this->EntityPosition->Z) - 15.0f) - static_cast<float>(((itemToadstool->SourceRectangle).get_Value()).Height)));
        ::ProjectZ::InGame::Graphics::ItemDrawHelper::DrawItem(spriteBatch, itemToadstool, position, ::Microsoft::Xna::Framework::Color::get_White(), 1, false);
    }
    if (((((this->Direction == 1) || (this->Direction == 2)) && (!this->_isTrapped)) || (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::ChargeSwimming)))
    {
        this->_bodyDrawFunction->Invoke(spriteBatch);
    }
    if (this->_drawInstrumentEffect)
    {
        this->DrawInstrumentEffect(spriteBatch);
    }
    if ((static_cast<::System::Object*>(this->StoreItem) != static_cast<::System::Object*>(nullptr)))
    {
        ::ProjectZ::InGame::Graphics::ItemDrawHelper::DrawItem(spriteBatch, this->StoreItem, this->_storePickupPosition, ::Microsoft::Xna::Framework::Color::get_White(), 1, true);
    }
    if ((static_cast<::System::Object*>(this->ShowItem) != static_cast<::System::Object*>(nullptr)))
    {
        ::Microsoft::Xna::Framework::Vector2 itemPosition = (this->EntityPosition->get_Position() + this->_showItemOffset);
        ((itemPosition).Y -= this->EntityPosition->Z);
        if ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::CloakShow0))
        {
            ::ProjectZ::InGame::Graphics::ItemDrawHelper::DrawItem(spriteBatch, this->ShowItem, itemPosition, (::Microsoft::Xna::Framework::Color::get_White() * (1.0f - this->_cloakPercentage)), 1, true);
        }
        else
        {
            if (::System::String::op_Equality(this->ShowItem->Name, __S(407)))
            {
                ::ProjectZ::InGame::Graphics::DictAtlasEntry* swordImage = ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(2805));
                ::ProjectZ::InGame::Graphics::DrawHelper::DrawNormalized_SpriteBatch_Texture2D_Vector2_Rectangle_Color_f(spriteBatch, swordImage->Texture, itemPosition, swordImage->ScaledRectangle, ::Microsoft::Xna::Framework::Color::get_White(), swordImage->Scale);
            }
            else
            {
                ::ProjectZ::InGame::Graphics::ItemDrawHelper::DrawItem(spriteBatch, this->ShowItem, itemPosition, ::Microsoft::Xna::Framework::Color::get_White(), 1, true);
            }
        }
    }
    if ((static_cast<::System::Object*>(this->_carriedObjDrawComp) != static_cast<::System::Object*>(nullptr)))
    {
        (this->_carriedObjDrawComp->IsActive = true);
        this->_carriedObjDrawComp->Draw->Invoke(spriteBatch);
        (this->_carriedObjDrawComp->IsActive = false);
    }
    if (((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Stunned) && this->_stunnedParticles))
    {
        float rotation = ((static_cast<float>((::ProjectZ::Game1::TotalGameTime / 1200.0)) * 3.1415927f) * 2.0f);
        ::Microsoft::Xna::Framework::Vector2 offset0 = ::Microsoft::Xna::Framework::Vector2(((::System::MathF::Cos(rotation) * 8.0f) - 2.0f), ((::System::MathF::Sin(rotation) * 3.0f) - 2.0f));
        ::ProjectZ::InGame::Graphics::DrawHelper::DrawNormalized_SpriteBatch_DictAtlasEntry_Vector2_Color(spriteBatch, this->_stunnedParticleSprite, (offset0 + ::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), ((this->EntityPosition->get_Y() - this->EntityPosition->Z) - 18.0f))), ::Microsoft::Xna::Framework::Color::get_White());
        ::Microsoft::Xna::Framework::Vector2 offset1 = ::Microsoft::Xna::Framework::Vector2(((::System::MathF::Cos((rotation + 3.1415927f)) * 8.0f) - 2.0f), ((::System::MathF::Sin((rotation + 3.1415927f)) * 3.0f) - 2.0f));
        ::ProjectZ::InGame::Graphics::DrawHelper::DrawNormalized_SpriteBatch_DictAtlasEntry_Vector2_Color(spriteBatch, this->_stunnedParticleSprite, (offset1 + ::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), ((this->EntityPosition->get_Y() - this->EntityPosition->Z) - 18.0f))), ::Microsoft::Xna::Framework::Color::get_White());
    }
    if ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::SwordShowLv2))
    {
        this->DrawSwordL2Particles(spriteBatch);
    }
    {
        ::Microsoft::Xna::Framework::Vector2 leftNotePosition = ::Microsoft::Xna::Framework::Vector2((this->EntityPosition->get_X() - 8.0f), (this->EntityPosition->get_Y() - 24.0f));
        this->DrawNote(spriteBatch, leftNotePosition, ::Microsoft::Xna::Framework::Vector2(-0.4f, -1.0f), 0);
        ::Microsoft::Xna::Framework::Vector2 rightNotePosition = ::Microsoft::Xna::Framework::Vector2((this->EntityPosition->get_X() + 8.0f), (this->EntityPosition->get_Y() - 24.0f));
        this->DrawNote(spriteBatch, rightNotePosition, ::Microsoft::Xna::Framework::Vector2(0.4f, -1.0f), 1);
    }
    if ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::FinalInstruments))
    {
        this->DrawFinalInstruments(spriteBatch);
    }
    if (::ProjectZ::Game1::DebugMode)
    {
        spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprWhite, ::Microsoft::Xna::Framework::Vector2(((this->_holeResetPosition).X - 5.0f), ((this->_holeResetPosition).Y - 5.0f)), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(::Microsoft::Xna::Framework::Rectangle(0, 0, 10, 10))), (::Microsoft::Xna::Framework::Color::get_HotPink() * 0.65f));
        ::ProjectZ::Base::RectangleF swordRectangle = (this->SwordDamageBox).Rectangle();
        spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprWhite, ::Microsoft::Xna::Framework::Vector2((swordRectangle).X, (swordRectangle).Y), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(::Microsoft::Xna::Framework::Rectangle(0, 0, static_cast<int32_t>((swordRectangle).Width), static_cast<int32_t>((swordRectangle).Height)))), (::Microsoft::Xna::Framework::Color::get_Blue() * 0.75f));
        ::ProjectZ::Base::RectangleF classicRectangle = (this->SwordClassicBox).Rectangle();
        spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprWhite, ::Microsoft::Xna::Framework::Vector2((classicRectangle).X, (classicRectangle).Y), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(::Microsoft::Xna::Framework::Rectangle(0, 0, static_cast<int32_t>((classicRectangle).Width), static_cast<int32_t>((classicRectangle).Height)))), (::Microsoft::Xna::Framework::Color::get_Orange() * 0.75f));
        ::ProjectZ::Base::RectangleF shieldRectangle = (this->ShieldBlockBox).Rectangle();
        spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprWhite, ::Microsoft::Xna::Framework::Vector2((shieldRectangle).X, (shieldRectangle).Y), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(::Microsoft::Xna::Framework::Rectangle(0, 0, static_cast<int32_t>((shieldRectangle).Width), static_cast<int32_t>((shieldRectangle).Height)))), (::Microsoft::Xna::Framework::Color::get_Green() * 0.75f));
        ::ProjectZ::Base::RectangleF dashRectangle = (this->_crystalSmashBox).Rectangle();
        spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprWhite, ::Microsoft::Xna::Framework::Vector2((dashRectangle).X, (dashRectangle).Y), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(::Microsoft::Xna::Framework::Rectangle(0, 0, static_cast<int32_t>((dashRectangle).Width), static_cast<int32_t>((dashRectangle).Height)))), (::Microsoft::Xna::Framework::Color::get_Red() * 0.75f));
        spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprWhite, ::Microsoft::Xna::Framework::Vector2((this->GrabRectangle).X, (this->GrabRectangle).Y), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(::Microsoft::Xna::Framework::Rectangle(0, 0, static_cast<int32_t>((this->GrabRectangle).Width), static_cast<int32_t>((this->GrabRectangle).Height)))), (::Microsoft::Xna::Framework::Color::get_Yellow() * 0.75f));
        if ((static_cast<::System::Object*>(this->FieldBarrier) != static_cast<::System::Object*>(nullptr)))
        {
            for (::ProjectZ::InGame::GameObjects::Things::ObjFieldBarrier* barrier : ::System::iter(*(this->FieldBarrier)))
            {
                spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprWhite, ::Microsoft::Xna::Framework::Vector2((barrier->CollisionBox).X, (barrier->CollisionBox).Y), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(::Microsoft::Xna::Framework::Rectangle(0, 0, static_cast<int32_t>((barrier->CollisionBox).Width), static_cast<int32_t>((barrier->CollisionBox).Height)))), (::Microsoft::Xna::Framework::Color::get_Blue() * 0.75f));
            }
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::DrawSwordL2Particles(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    this->DrawSwordParticle(spriteBatch, ::Microsoft::Xna::Framework::Vector2((this->EntityPosition->get_X() - 4.0f), (this->EntityPosition->get_Y() - 22.0f)), ::Microsoft::Xna::Framework::Vector2(-32.0f, -16.0f), -125, 300, 200, 0);
    this->DrawSwordParticle(spriteBatch, ::Microsoft::Xna::Framework::Vector2((this->EntityPosition->get_X() - 4.0f), (this->EntityPosition->get_Y() - 22.0f)), ::Microsoft::Xna::Framework::Vector2(-32.0f, -16.0f), -375, 300, 200, 0);
    this->DrawSwordParticle(spriteBatch, ::Microsoft::Xna::Framework::Vector2((this->EntityPosition->get_X() - 4.0f), (this->EntityPosition->get_Y() - 22.0f)), ::Microsoft::Xna::Framework::Vector2(-32.0f, -32.0f), 0, 300, 200, 1);
    this->DrawSwordParticle(spriteBatch, ::Microsoft::Xna::Framework::Vector2((this->EntityPosition->get_X() - 4.0f), (this->EntityPosition->get_Y() - 22.0f)), ::Microsoft::Xna::Framework::Vector2(-32.0f, -32.0f), -250, 300, 200, 1);
    this->DrawSwordParticle(spriteBatch, ::Microsoft::Xna::Framework::Vector2((this->EntityPosition->get_X() - 4.0f), (this->EntityPosition->get_Y() - 22.0f)), ::Microsoft::Xna::Framework::Vector2(-24.0f, -52.0f), -50, 450, 50, 2);
    this->DrawSwordParticle(spriteBatch, ::Microsoft::Xna::Framework::Vector2((this->EntityPosition->get_X() - 4.0f), (this->EntityPosition->get_Y() - 22.0f)), ::Microsoft::Xna::Framework::Vector2(-24.0f, -52.0f), -300, 450, 50, 2);
    this->DrawSwordParticle(spriteBatch, ::Microsoft::Xna::Framework::Vector2((this->EntityPosition->get_X() - 4.0f), (this->EntityPosition->get_Y() - 22.0f)), ::Microsoft::Xna::Framework::Vector2(0.0f, -64.0f), -75, 450, 50, 3);
    this->DrawSwordParticle(spriteBatch, ::Microsoft::Xna::Framework::Vector2((this->EntityPosition->get_X() - 4.0f), (this->EntityPosition->get_Y() - 22.0f)), ::Microsoft::Xna::Framework::Vector2(0.0f, -64.0f), -325, 450, 50, 3);
    this->DrawSwordParticle(spriteBatch, ::Microsoft::Xna::Framework::Vector2((this->EntityPosition->get_X() - 4.0f), (this->EntityPosition->get_Y() - 22.0f)), ::Microsoft::Xna::Framework::Vector2(24.0f, -52.0f), -50, 450, 50, 4);
    this->DrawSwordParticle(spriteBatch, ::Microsoft::Xna::Framework::Vector2((this->EntityPosition->get_X() - 4.0f), (this->EntityPosition->get_Y() - 22.0f)), ::Microsoft::Xna::Framework::Vector2(24.0f, -52.0f), -300, 450, 50, 4);
    this->DrawSwordParticle(spriteBatch, ::Microsoft::Xna::Framework::Vector2((this->EntityPosition->get_X() - 4.0f), (this->EntityPosition->get_Y() - 22.0f)), ::Microsoft::Xna::Framework::Vector2(32.0f, -32.0f), 0, 300, 200, 5);
    this->DrawSwordParticle(spriteBatch, ::Microsoft::Xna::Framework::Vector2((this->EntityPosition->get_X() - 4.0f), (this->EntityPosition->get_Y() - 22.0f)), ::Microsoft::Xna::Framework::Vector2(32.0f, -32.0f), -250, 300, 200, 5);
    this->DrawSwordParticle(spriteBatch, ::Microsoft::Xna::Framework::Vector2((this->EntityPosition->get_X() - 4.0f), (this->EntityPosition->get_Y() - 22.0f)), ::Microsoft::Xna::Framework::Vector2(32.0f, -16.0f), -125, 300, 200, 6);
    this->DrawSwordParticle(spriteBatch, ::Microsoft::Xna::Framework::Vector2((this->EntityPosition->get_X() - 4.0f), (this->EntityPosition->get_Y() - 22.0f)), ::Microsoft::Xna::Framework::Vector2(32.0f, -16.0f), -375, 300, 200, 6);
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::DrawInstrumentEffect(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    int32_t fadeTime = 100;
    int32_t speed = 500;
    ::Microsoft::Xna::Framework::Vector2 center = ::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() - 20.0f));
    {
        float time_ = static_cast<float>(::System::fmod_(::ProjectZ::Game1::TotalGameTime, static_cast<double>(speed)));
        float state = ::System::MathF::Sin((((time_ / static_cast<float>(speed)) * 3.1415927f) * 0.475f));
        float distance = (32.0f - (20.0f * state));
        float transparency = (::Microsoft::Xna::Framework::MathHelper::Clamp((time_ / static_cast<float>(fadeTime)), 0.0f, 1.0f) * ::Microsoft::Xna::Framework::MathHelper::Clamp(((static_cast<float>(speed) - time_) / static_cast<float>(fadeTime)), 0.0f, 1.0f));
        ::Microsoft::Xna::Framework::Rectangle sourceRectangle = ((time_ < (static_cast<float>(speed) / 1.65f)) ? ::Microsoft::Xna::Framework::Rectangle(194, 114, 12, 12) : ::Microsoft::Xna::Framework::Rectangle(194, 98, 12, 12));
        {
            int32_t y = 0;
            for (; (y < 2); (y++))
            {
                {
                    int32_t x = 0;
                    for (; (x < 2); (x++))
                    {
                        ::Microsoft::Xna::Framework::Vector2 rawPosition = ::Microsoft::Xna::Framework::Vector2((((center).X - 6.0f) + (static_cast<float>(((x * 2) - 1)) * distance)), (((center).Y - 6.0f) + (static_cast<float>(((y * 2) - 1)) * distance)));
                        ::Microsoft::Xna::Framework::Vector2 position = (::ProjectZ::InGame::Things::GameSettings::PixelSnapping ? ::Microsoft::Xna::Framework::Vector2(::System::MathF::Round((rawPosition).X), ::System::MathF::Round((rawPosition).Y)) : rawPosition);
                        spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::get_SprItem(), position, ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(sourceRectangle)), (::Microsoft::Xna::Framework::Color::get_White() * transparency), 0.0f, ::Microsoft::Xna::Framework::Vector2::get_Zero(), ::Microsoft::Xna::Framework::Vector2::get_One(), (((x == 0) ? static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(1) : static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0)) | ((y == 0) ? static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(2) : static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0))), 0.0f);
                    }
                }
            }
        }
    }
    {
        float time_ = static_cast<float>(::System::fmod_((::ProjectZ::Game1::TotalGameTime + static_cast<double>((speed / 2))), static_cast<double>(speed)));
        float state = ::System::MathF::Sin((((time_ / static_cast<float>(speed)) * 3.1415927f) * 0.475f));
        float distance = (40.0f - (34.0f * state));
        float transparency = (::Microsoft::Xna::Framework::MathHelper::Clamp((time_ / static_cast<float>(fadeTime)), 0.0f, 1.0f) * ::Microsoft::Xna::Framework::MathHelper::Clamp(((static_cast<float>(speed) - time_) / static_cast<float>(fadeTime)), 0.0f, 1.0f));
        ::Microsoft::Xna::Framework::Rectangle sourceRectangle = ((time_ < (static_cast<float>(speed) / 1.65f)) ? ::Microsoft::Xna::Framework::Rectangle(176, 116, 16, 8) : ::Microsoft::Xna::Framework::Rectangle(176, 100, 16, 8));
        {
            int32_t y = 0;
            for (; (y < 2); (y++))
            {
                {
                    int32_t x = 0;
                    for (; (x < 2); (x++))
                    {
                        float rotation = static_cast<float>(((static_cast<double>(((x * 2) + y)) * 3.141592653589793) / 2.0));
                        ::Microsoft::Xna::Framework::Vector2 rawPosition = ::Microsoft::Xna::Framework::Vector2(((center).X + ((y == 0) ? (static_cast<float>(((x * 2) - 1)) * distance) : 0.0f)), ((center).Y + ((y == 0) ? 0.0f : (static_cast<float>(((x * 2) - 1)) * distance))));
                        ::Microsoft::Xna::Framework::Vector2 position = (::ProjectZ::InGame::Things::GameSettings::PixelSnapping ? ::Microsoft::Xna::Framework::Vector2(::System::MathF::Round((rawPosition).X), ::System::MathF::Round((rawPosition).Y)) : rawPosition);
                        spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::get_SprItem(), position, ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(sourceRectangle)), (::Microsoft::Xna::Framework::Color::get_White() * transparency), rotation, ::Microsoft::Xna::Framework::Vector2(16.0f, 4.0f), ::Microsoft::Xna::Framework::Vector2::get_One(), static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0), 0.0f);
                    }
                }
            }
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::DrawFinalInstruments(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    if ((this->_finalIndex != 1))
    {
        return;
    }
    float percentage = (0.25f + (::System::Math::Clamp((static_cast<float>((2500.0 - this->_finalSeqCounter)) / 2000.0f), 0.0f, 1.0f) * 0.75f));
    {
        int32_t i = 0;
        for (; (i < 8); (i++))
        {
            ::ProjectZ::InGame::Things::GameItem* itemInstrument = ::ProjectZ::Game1::GameManager->ItemManager->get_Item(::System::String::Concat(__S(113), ::System::ToStr(i)));
            ::Microsoft::Xna::Framework::Vector2 position = (::Microsoft::Xna::Framework::Vector2((this->EntityPosition->get_X() - 8.0f), (this->EntityPosition->get_Y() - 60.0f)) + (this->_showInstrumentOffset->at(i) * percentage));
            ::ProjectZ::InGame::Graphics::ItemDrawHelper::DrawItem(spriteBatch, itemInstrument, position, ::Microsoft::Xna::Framework::Color::get_White(), 1, true);
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::DrawLink(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    this->_sprite->Draw(spriteBatch);
    ::Microsoft::Xna::Framework::Graphics::Texture2D* texture = this->_sprite->SprTexture;
    ::Microsoft::Xna::Framework::Color cloakColor = ::ProjectZ::Game1::GameManager->get_CloakColor();
    if (((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::CloakShow0) && (static_cast<::System::Object*>(this->ShowItem) == static_cast<::System::Object*>(nullptr))))
    {
        (cloakColor = ::Microsoft::Xna::Framework::Color::Lerp(cloakColor, ::ProjectZ::InGame::Graphics::ItemDrawHelper::CloakColors->at(0), this->_cloakPercentage));
    }
    else
    {
        if ((((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::CloakShow0) && (static_cast<::System::Object*>(this->ShowItem) != static_cast<::System::Object*>(nullptr))) && ::System::String::op_Equality(this->ShowItem->Name, __S(431))))
        {
            (cloakColor = ::Microsoft::Xna::Framework::Color::Lerp(cloakColor, ::ProjectZ::InGame::Graphics::ItemDrawHelper::CloakColors->at(1), this->_cloakPercentage));
        }
        else
        {
            if ((((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::CloakShow0) && (static_cast<::System::Object*>(this->ShowItem) != static_cast<::System::Object*>(nullptr))) && ::System::String::op_Equality(this->ShowItem->Name, __S(432))))
            {
                (cloakColor = ::Microsoft::Xna::Framework::Color::Lerp(cloakColor, ::ProjectZ::InGame::Graphics::ItemDrawHelper::CloakColors->at(2), this->_cloakPercentage));
            }
        }
    }
    (this->_sprite->Color = (cloakColor * this->SpriteTransparency));
    (this->_sprite->SprTexture = ::ProjectZ::InGame::Graphics::Resources::SprLinkCloak);
    this->_sprite->Draw(spriteBatch);
    (this->_sprite->Color = (::Microsoft::Xna::Framework::Color::get_White() * this->SpriteTransparency));
    (this->_sprite->SprTexture = texture);
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::DrawNote(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch, ::Microsoft::Xna::Framework::Vector2 position, ::Microsoft::Xna::Framework::Vector2 direction, int32_t noteIndex) -> void {
    int32_t timeOffset = ((noteIndex * this->_instrumentCycleTime) / 2);
    if (((this->_instrumentCounter < static_cast<float>(timeOffset)) || (((this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::ShowInstrumentPart1) || this->_drawInstrumentEffect) && ((((((this->_instrumentCounter - static_cast<float>(timeOffset)) / static_cast<float>(this->_instrumentCycleTime)) + 1.0f) * static_cast<float>(this->_instrumentCycleTime)) + static_cast<float>(timeOffset)) > 0.0f))))
    {
        return;
    }
    float time_ = ::System::fmod_((this->_instrumentCounter + static_cast<float>(timeOffset)), static_cast<float>(this->_instrumentCycleTime));
    float transparency = 1.0f;
    if ((time_ > static_cast<float>((this->_instrumentCycleTime - 100))))
    {
        (this->_noteInit->at(noteIndex) = false);
        (transparency = ((static_cast<float>(this->_instrumentCycleTime) - time_) / 100.0f));
    }
    else
    {
        if ((time_ < 100.0f))
        {
            if ((!this->_noteInit->at(noteIndex)))
            {
                (this->_noteInit->at(noteIndex) = true);
                (this->_noteSpriteIndex->at(noteIndex) = ::ProjectZ::Game1::RandomNumber->Next(0, 2));
            }
            (transparency = (time_ / 100.0f));
        }
    }
    (position += (((direction * time_) * 0.02f) + ((::Microsoft::Xna::Framework::Vector2((-(direction).X), (direction).Y) * static_cast<float>(::System::Math::Sin((static_cast<double>(time_) * 0.015)))) * 0.75f)));
    (position += ::Microsoft::Xna::Framework::Vector2((static_cast<float>((-(this->_noteSourceRectangles->at(this->_noteSpriteIndex->at(noteIndex))).Width)) / 2.0f), static_cast<float>((-(this->_noteSourceRectangles->at(this->_noteSpriteIndex->at(noteIndex))).Height))));
    spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::get_SprItem(), position, ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(this->_noteSourceRectangles->at(this->_noteSpriteIndex->at(noteIndex)))), (::Microsoft::Xna::Framework::Color::get_White() * transparency));
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::DrawSwordParticle(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch, ::Microsoft::Xna::Framework::Vector2 position, ::Microsoft::Xna::Framework::Vector2 direction, int32_t timeOffset, int32_t fullTime, int32_t timeDelay, int32_t index_) -> void {
    int32_t fadeTime = 50;
    float particleTime = ::System::fmod_((this->_showSwordL2ParticleCounter + static_cast<float>(timeOffset)), static_cast<float>((fullTime + timeDelay)));
    float percentage = (particleTime / static_cast<float>(fullTime));
    float colorTransparency = ::System::Math::Min(((static_cast<float>(fullTime) - particleTime) / static_cast<float>(fadeTime)), (particleTime / static_cast<float>(fadeTime)));
    ::Microsoft::Xna::Framework::Vector2 particlePosition = (position + (percentage * direction));
    ::ProjectZ::InGame::Graphics::DictAtlasEntry* spriteParticle = ::ProjectZ::InGame::Graphics::Resources::GetSprite(::System::String::Concat(__S(2806), ::System::ToStr(index_)));
    if (((0.0f < particleTime) && (particleTime < static_cast<float>(fullTime))))
    {
        ::ProjectZ::InGame::Graphics::DrawHelper::DrawNormalized_SpriteBatch_Texture2D_Vector2_Rectangle_Color_f(spriteBatch, spriteParticle->Texture, (particlePosition - spriteParticle->Origin), spriteParticle->ScaledRectangle, (::Microsoft::Xna::Framework::Color::get_White() * colorTransparency), spriteParticle->Scale);
    }
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::DrawLight(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    if ((this->light_source && ::ProjectZ::InGame::Things::GameSettings::ObjectLights))
    {
        ::Microsoft::Xna::Framework::Color _lightColor = ::Microsoft::Xna::Framework::Color(this->light_red, this->light_grn, this->light_blu);
        ::Microsoft::Xna::Framework::Rectangle _lightRectangle = ::Microsoft::Xna::Framework::Rectangle((static_cast<int32_t>(this->_body->Position->get_X()) - (this->light_size / 2)), (((static_cast<int32_t>(this->_body->Position->get_Y()) - static_cast<int32_t>(this->_body->Position->Z)) - (this->light_size / 2)) - 6), this->light_size, this->light_size);
        spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprLight, _lightRectangle, (_lightColor * this->light_bright));
    }
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::DrawTransition(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    if ((!this->get_IsVisible()))
    {
        return;
    }
    this->_bodyDrawFunction->Invoke(spriteBatch);
    if (this->_drawInstrumentEffect)
    {
        this->DrawInstrumentEffect(spriteBatch);
    }
    if ((static_cast<::System::Object*>(this->ShowItem) != static_cast<::System::Object*>(nullptr)))
    {
        ::Microsoft::Xna::Framework::Vector2 itemPosition = (this->EntityPosition->get_Position() + this->_showItemOffset);
        ::ProjectZ::InGame::Graphics::ItemDrawHelper::DrawItem(spriteBatch, this->ShowItem, itemPosition, ::Microsoft::Xna::Framework::Color::get_White(), 1, true);
    }
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::OnKeyChange() -> void {
    ::ProjectZ::InGame::Things::GameManager* gameManager = ::ProjectZ::Game1::GameManager;
    ::ProjectZ::InGame::SaveLoad::SaveManager* saveManager = gameManager->SaveManager;
    ::System::String* strFreeze = __S(2807);
    ::System::String* FreezeGame = saveManager->GetString_s_s(strFreeze, __S(7));
    if (::System::String::op_Equality(FreezeGame, __S(73)))
    {
        (this->FreezeWorldForEvents = true);
    }
    else
    {
        if (::System::String::op_Equality(FreezeGame, __S(7)))
        {
            (this->FreezeWorldForEvents = false);
        }
    }
    ::System::String* strCloak = __S(2808);
    ::System::String* cloakTransition = saveManager->GetString_s(strCloak);
    if (::System::String::op_Equality(cloakTransition, __S(73)))
    {
        (this->_cloakTransitionCounter = 0.0f);
        (this->_cloakPercentage = 0.0f);
        (this->_cloakTransitionOutCounter = 0.0f);
        saveManager->RemoveString(strCloak);
        saveManager->SetString(strCloak, __S(7));
        (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::CloakShow0);
    }
    if (::System::String::op_Equality(cloakTransition, __S(88)))
    {
        (this->_cloakTransitionCounter = 0.0f);
        (this->_cloakPercentage = 0.0f);
        (this->_cloakTransitionOutCounter = 0.0f);
        saveManager->RemoveString(strCloak);
        saveManager->SetString(strCloak, __S(7));
        (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::CloakShow1);
    }
    ::System::String* moveValue = saveManager->GetString_s(__S(2809));
    if ((!::System::String::IsNullOrEmpty(moveValue)))
    {
        (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle);
        (this->_bootsHolding = false);
        (this->_bootsRunning = false);
        (this->_bootsWasRunning = false);
        (this->Animation->SpeedMultiplier = 1.0f);
        ::System::Array<::System::String*>* split = moveValue->Split((char16_t)44, static_cast<::System::StringSplitOptions>(0));
        float directionX = ::System::Prim<float>::Parse(split->at(0), static_cast<::System::IFormatProvider*>(::System::Globalization::CultureInfo::get_InvariantCulture()));
        float directionY = ::System::Prim<float>::Parse(split->at(1), static_cast<::System::IFormatProvider*>(::System::Globalization::CultureInfo::get_InvariantCulture()));
        ::Microsoft::Xna::Framework::Vector2 velocity = ::Microsoft::Xna::Framework::Vector2(directionX, directionY);
        (this->_body->VelocityTarget = velocity);
        (this->Direction = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::GetDirection(velocity, 3.926991f));
        (this->_forceWalking = true);
        saveManager->SetString(__S(2810), __S(7));
        saveManager->RemoveString(__S(2809));
    }
    ::System::String* idleValue = saveManager->GetString_s(__S(2811));
    if ((!::System::String::IsNullOrEmpty(idleValue)))
    {
        (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle);
        saveManager->RemoveString(__S(2811));
    }
    ::System::String* strAnimation = __S(2812);
    ::System::String* newDirection = saveManager->GetString_s(strAnimation);
    if ((!::System::String::IsNullOrEmpty(newDirection)))
    {
        (this->Direction = ::System::Prim<int32_t>::Parse(newDirection));
        this->UpdateAnimation();
        saveManager->SetString(strAnimation, static_cast<::System::String*>(nullptr));
    }
    ::System::String* animationValue = saveManager->GetString_s(__S(1527));
    if ((!::System::String::IsNullOrEmpty(animationValue)))
    {
        this->Animation->Play_s(animationValue);
        (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Sequence);
        saveManager->RemoveString(__S(1527));
    }
    ::System::String* diveValue = saveManager->GetString_s(__S(2813));
    if ((!::System::String::IsNullOrEmpty(diveValue)))
    {
        (this->_diveCounter = static_cast<float>(::System::Prim<int32_t>::Parse(diveValue)));
        (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Swimming);
        saveManager->RemoveString(__S(2813));
    }
    ::System::String* fishSequence = saveManager->GetString_s(__S(2814));
    if ((!::System::String::IsNullOrEmpty(fishSequence)))
    {
        if (::System::String::op_Equality(fishSequence, __S(73)))
        {
            (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::SwordShowPhoto);
            this->AnimatorWeapons->Play_s(__S(2694));
        }
        if (::System::String::op_Equality(fishSequence, __S(7)))
        {
            (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle);
            saveManager->RemoveString(__S(2814));
        }
    }
    ::System::String* hideHudValue = saveManager->GetString_s(__S(2815));
    if ((!::System::String::IsNullOrEmpty(hideHudValue)))
    {
        gameManager->InGameOverlay->HideHud(true);
        saveManager->RemoveString(__S(2815));
    }
    ::System::String* pushValue = saveManager->GetString_s(__S(2816));
    if ((!::System::String::IsNullOrEmpty(pushValue)))
    {
        ::System::Array<::System::String*>* split = pushValue->Split((char16_t)44, static_cast<::System::StringSplitOptions>(0));
        if ((split->get_Length() == 1))
        {
            (this->_pushStart = this->EntityPosition->get_Position());
            (this->_pushEnd = ::Microsoft::Xna::Framework::Vector2(80.0f, 94.0f));
            (this->_pushTime = ::System::Prim<int32_t>::Parse(split->at(0)));
        }
        else
        {
            float offsetX = ::System::Prim<float>::Parse(split->at(0), static_cast<::System::IFormatProvider*>(::System::Globalization::CultureInfo::get_InvariantCulture()));
            float offsetY = ::System::Prim<float>::Parse(split->at(1), static_cast<::System::IFormatProvider*>(::System::Globalization::CultureInfo::get_InvariantCulture()));
            (this->_pushStart = this->EntityPosition->get_Position());
            (this->_pushEnd = (this->_pushStart + ::Microsoft::Xna::Framework::Vector2(offsetX, offsetY)));
            (this->_pushTime = ::System::Prim<int32_t>::Parse(split->at(2)));
        }
        (this->_pushCounter = 0.0f);
        (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Pushed);
        saveManager->RemoveString(__S(2816));
    }
    ::System::String* linkFinalStairStand = saveManager->GetString_s(__S(2817));
    if ((!::System::String::IsNullOrEmpty(linkFinalStairStand)))
    {
        (this->_forceWalking = false);
        (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::FinalStand);
        saveManager->RemoveString(__S(2817));
    }
    ::System::String* ghostAutoWalk = saveManager->GetString_s(__S(2818));
    if (((!::System::String::IsNullOrEmpty(ghostAutoWalk)) && ::System::String::op_Equality(ghostAutoWalk, __S(73))))
    {
        (this->_forceWalking = false);
        saveManager->RemoveString(__S(2818));
    }
    ::System::String* linkFinal = saveManager->GetString_s(__S(2819));
    if ((!::System::String::IsNullOrEmpty(linkFinal)))
    {
        (this->_finalIndex = 0);
        (this->_finalSeqCounter = 1500.0);
        this->Animation->Play_s(__S(2820));
        (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::FinalInstruments);
        ::ProjectZ::Game1::AudioManager->SetMusic(62, 2, true);
        saveManager->RemoveString(__S(2819));
    }
    bool mntPhoto = ::System::String::op_Equality(saveManager->GetString_s_s(__S(2821), __S(7)), __S(73));
    bool hasRooster = ::System::String::op_Equality(saveManager->GetString_s_s(__S(1384), __S(7)), __S(73));
    bool dropRooster = ::System::String::op_Equality(saveManager->GetString_s_s(__S(2822), __S(7)), __S(73));
    if (((mntPhoto && hasRooster) && dropRooster))
    {
        this->ReleaseCarriedObject();
        this->ReturnToIdle();
        saveManager->RemoveString(__S(2822));
    }
    bool removeDeath = ::System::String::op_Equality(saveManager->GetString_s_s(__S(2823), __S(7)), __S(73));
    if (removeDeath)
    {
        (gameManager->DeathCount--);
        saveManager->RemoveString(__S(2823));
    }
    ::System::String* boomerangValue = saveManager->GetString_s(__S(2824));
    if ((!::System::String::IsNullOrEmpty(boomerangValue)))
    {
        int32_t index_ = (::ProjectZ::InGame::Things::GameSettings::SwapButtons ? 0 : 1);
        ::ProjectZ::InGame::Things::GameItemCollected* item = gameManager->Equipment->at(index_);
        ::System::String* itemName = ((static_cast<::System::Object*>(item) != static_cast<::System::Object*>(nullptr)) ? gameManager->Equipment->at(index_)->Name : __S(0));
        saveManager->RemoveString(__S(2824));
        bool shovelCheck = (((static_cast<::System::Object*>(item) != static_cast<::System::Object*>(nullptr)) && ::System::String::op_Equality(itemName, __S(412))) && ::System::String::op_Equality(saveManager->GetString_s_s(__S(2825), __S(7)), __S(73)));
        bool featherCheck = (((static_cast<::System::Object*>(item) != static_cast<::System::Object*>(nullptr)) && ::System::String::op_Equality(itemName, __S(408))) && ::System::String::op_Equality(saveManager->GetString_s_s(__S(2826), __S(7)), __S(73)));
        bool magicRodCheck = (((static_cast<::System::Object*>(item) != static_cast<::System::Object*>(nullptr)) && ::System::String::op_Equality(itemName, __S(413))) && ::System::String::op_Equality(saveManager->GetString_s_s(__S(2827), __S(7)), __S(73)));
        bool hookshotCheck = (((static_cast<::System::Object*>(item) != static_cast<::System::Object*>(nullptr)) && ::System::String::op_Equality(itemName, __S(414))) && ::System::String::op_Equality(saveManager->GetString_s_s(__S(2828), __S(7)), __S(73)));
        if ((((shovelCheck || featherCheck) || magicRodCheck) || hookshotCheck))
        {
            saveManager->SetString(__S(2829), itemName);
            (gameManager->Equipment->at(index_) = static_cast<::ProjectZ::InGame::Things::GameItemCollected*>(nullptr));
            gameManager->StartDialogPath(__S(2830));
            saveManager->RemoveString(::System::String::Concat(__S(430), itemName));
        }
        else
        {
            gameManager->StartDialogPath(__S(2831));
        }
    }
    ::System::String* boomerangReturnValue = saveManager->GetString_s(__S(2832));
    if ((!::System::String::IsNullOrEmpty(boomerangReturnValue)))
    {
        gameManager->RemoveItem(__S(415), 1);
        saveManager->RemoveString(__S(2833));
        saveManager->RemoveString(__S(2832));
        ::System::String* trade = saveManager->GetString_s(__S(2829));
        ::ProjectZ::InGame::Things::GameItemCollected* item = ([&]() -> ::ProjectZ::InGame::Things::GameItemCollected* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::Things::GameItemCollected>())->__ctor(trade); (__t1->Count = 1); return __t1; }());
        this->PickUpItem(item, true, true, true);
        (this->_pickupDialogOverride = __S(2834));
        saveManager->RemoveString(__S(2829));
    }
    ::System::String* spawnGhostValue = saveManager->GetString_s(__S(2835));
    if ((!::System::String::IsNullOrEmpty(spawnGhostValue)))
    {
        (this->_spawnGhost = true);
    }
    ::System::String* mountainPhoto = saveManager->GetString_s(__S(2836));
    if ((!::System::String::IsNullOrEmpty(mountainPhoto)))
    {
        saveManager->RemoveString(__S(2836));
    }
    ::System::String* borrowRooster = saveManager->GetString_s(__S(2570));
    if (::System::String::op_Equality(borrowRooster, __S(7)))
    {
        saveManager->RemoveString(__S(2570));
        this->Followers->Remove(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObjectFollower*>(this->_objRooster));
        this->Map->Objects->RemoveObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_objRooster));
        (this->_objRooster = static_cast<::ProjectZ::InGame::GameObjects::NPCs::ObjCock*>(nullptr));
    }
    else
    {
        if (::System::String::op_Equality(borrowRooster, __S(73)))
        {
            saveManager->RemoveString(__S(2570));
            ::ProjectZ::InGame::Things::GameItemCollected* itemRooster = ([&]() -> ::ProjectZ::InGame::Things::GameItemCollected* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::Things::GameItemCollected>())->__ctor(__S(512)); (__t2->Count = 1); return __t2; }());
            this->PickUpItem(itemRooster, false, false, true);
            (this->_objRooster = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::NPCs::ObjCock>())->__ctor_Map_i_i_s(this->Map, static_cast<int32_t>((this->EntityPosition->get_X() + (::ProjectZ::InGame::GameObjects::Base::AnimationHelper::DirectionOffset->at(this->Direction)).X)), static_cast<int32_t>((this->EntityPosition->get_Y() + (::ProjectZ::InGame::GameObjects::Base::AnimationHelper::DirectionOffset->at(this->Direction)).X)), __S(2570)));
            this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_objRooster));
            this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_objRooster));
            this->_objRooster->BorrowRooster();
            this->Followers->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObjectFollower*>(this->_objRooster));
        }
    }
    ::System::String* borrowMarin = saveManager->GetString_s(__S(2837));
    if (::System::String::op_Equality(borrowMarin, __S(7)))
    {
        saveManager->RemoveString(__S(2837));
        this->Followers->Remove(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObjectFollower*>(this->_objMarin));
        (this->_objMarin = static_cast<::ProjectZ::InGame::GameObjects::NPCs::ObjMarin*>(nullptr));
    }
    else
    {
        if (::System::String::op_Equality(borrowMarin, __S(73)))
        {
            saveManager->RemoveString(__S(2837));
            ::ProjectZ::InGame::Things::GameItemCollected* itemMarin = ([&]() -> ::ProjectZ::InGame::Things::GameItemCollected* { auto __t3 = (::System::gc_alloc<::ProjectZ::InGame::Things::GameItemCollected>())->__ctor(__S(316)); (__t3->Count = 1); return __t3; }());
            this->PickUpItem(itemMarin, false, false, true);
            this->SpawnMarin();
        }
    }
    ::System::String* egg_turn_around = saveManager->GetString_s(__S(2838));
    if (::System::String::op_Equality(egg_turn_around, __S(7)))
    {
        (this->_eggPreventStart = false);
        (this->_forceWalking = false);
        (this->_eggPreventTimer = 0.0f);
        saveManager->RemoveString(__S(2809));
        saveManager->RemoveString(__S(2838));
    }
    else
    {
        if (::System::String::op_Equality(egg_turn_around, __S(73)))
        {
            this->ReleaseCarriedObject();
            saveManager->SetString(__S(2809), __S(2839));
            this->SeqLockPlayer();
            (this->_eggPreventStart = true);
        }
    }
    if (this->_eggPreventStart)
    {
        (this->_eggPreventTimer += ::ProjectZ::Game1::DeltaTime);
        if ((this->_eggPreventTimer > 2000.0f))
        {
            saveManager->SetString(__S(2838), __S(7));
        }
    }
    ::System::String* slime_key_grabbed = saveManager->GetString_s(__S(2840));
    if ((!::System::String::IsNullOrEmpty(slime_key_grabbed)))
    {
        ::System::String* pothole_achievement = saveManager->GetString_s_s(__S(2841), __S(7));
        if (::System::String::op_Equality(pothole_achievement, __S(73)))
        {
            ::ProjectZ::InGame::SaveLoad::AchievementManager::Earn(34, true);
        }
        saveManager->RemoveString(__S(2840));
        saveManager->RemoveString(__S(2841));
    }
    ::System::String* gy_achievement = saveManager->GetString_s(__S(2842));
    if ((!::System::String::IsNullOrEmpty(gy_achievement)))
    {
        if (::System::String::op_Equality(gy_achievement, __S(73)))
        {
            ::ProjectZ::InGame::SaveLoad::AchievementManager::Earn(41, true);
        }
        saveManager->RemoveString(__S(2842));
    }
    ::System::String* angler_key_grabbed = saveManager->GetString_s(__S(2843));
    if ((!::System::String::IsNullOrEmpty(angler_key_grabbed)))
    {
        ::System::String* yarna_achievement = saveManager->GetString_s_s(__S(2844), __S(7));
        if (::System::String::op_Equality(yarna_achievement, __S(73)))
        {
            ::ProjectZ::InGame::SaveLoad::AchievementManager::Earn(52, true);
        }
        saveManager->RemoveString(__S(2843));
        saveManager->RemoveString(__S(2844));
    }
    ::System::String* face_key_grabbed = saveManager->GetString_s(__S(2845));
    if ((!::System::String::IsNullOrEmpty(face_key_grabbed)))
    {
        ::System::String* ruins_achievement = saveManager->GetString_s_s(__S(2846), __S(7));
        if (::System::String::op_Equality(ruins_achievement, __S(73)))
        {
            ::ProjectZ::InGame::SaveLoad::AchievementManager::Earn(75, true);
        }
        saveManager->RemoveString(__S(2845));
        saveManager->RemoveString(__S(2846));
    }
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::WasBlocked(::ProjectZ::Base::Box box, ::ProjectZ::Base::RectangleF boxRect, ::Microsoft::Xna::Framework::Vector2 boxCenter, ::Microsoft::Xna::Framework::Vector2 bodyCenter, int32_t direction) -> bool {
    if (((!this->IsBlockingState()) && ((!this->_bootsRunning) || (!this->CarryShield))))
    {
        return false;
    }
    ::Microsoft::Xna::Framework::Vector2 delta = (bodyCenter - boxCenter);
    float halfW = ((boxRect).Width / 2.0f);
    float halfH = ((boxRect).Height / 2.0f);
    bool inside = ((::System::Math::Abs((delta).X) <= halfW) && (::System::Math::Abs((delta).Y) <= halfH));
    bool facingDir = (this->Direction == this->ReverseDirection(direction));
    return (((!inside) || (box).Intersects(this->ShieldBlockBox)) && facingDir);
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::HitPlayer_Box_HitType_i_f_i_d_b_b(::ProjectZ::Base::Box box, ::ProjectZ::InGame::Things::HitType type, int32_t damage, float pushMultiplier, int32_t missileDir, double damageCooldown, bool unblockable, bool singleAxisPush) -> bool {
    if ((this->PreventDamageTimer > 0.0f))
    {
        return false;
    }
    ::ProjectZ::Base::RectangleF boxRect = (box).Rectangle();
    ::Microsoft::Xna::Framework::Vector2 boxCenter = ::Microsoft::Xna::Framework::Vector2(((boxRect).X + ((boxRect).Width / 2.0f)), ((boxRect).Y + ((boxRect).Height / 2.0f)));
    ::Microsoft::Xna::Framework::Vector2 bodyCenter = (this->get_BodyRectangle()).get_Center();
    ::Microsoft::Xna::Framework::Vector2 boxDir = (bodyCenter - boxCenter);
    ::Microsoft::Xna::Framework::Vector2 vecDirection = ::Microsoft::Xna::Framework::Vector2{};
    int32_t intDirection = int32_t{};
    ::ProjectZ::Base::RectangleF intersection = (this->get_BodyRectangle()).GetIntersection((box).Rectangle());
    if ((((intersection).Width <= 0.0f) || ((intersection).Height <= 0.0f)))
    {
        (vecDirection = boxDir);
    }
    else
    {
        ::Microsoft::Xna::Framework::Vector2 interCenter = ::Microsoft::Xna::Framework::Vector2(((intersection).X + ((intersection).Width / 2.0f)), ((intersection).Y + ((intersection).Height / 2.0f)));
        (vecDirection = (bodyCenter - interCenter));
    }
    if (singleAxisPush)
    {
        if ((::System::Math::Abs((vecDirection).X) >= ::System::Math::Abs((vecDirection).Y)))
        {
            ((vecDirection).Y = 0.0f);
        }
        else
        {
            ((vecDirection).X = 0.0f);
        }
    }
    if (((vecDirection).LengthSquared() > 1E-06f))
    {
        (vecDirection).Normalize();
    }
    if ((missileDir >= 0))
    {
        (intDirection = missileDir);
    }
    else
    {
        (intDirection = this->ToDirection(vecDirection));
    }
    bool blocked = ((!unblockable) && this->WasBlocked(box, boxRect, boxCenter, bodyCenter, intDirection));
    return this->HitPlayer_Vector2_HitType_i_b_d((vecDirection * pushMultiplier), type, damage, blocked, damageCooldown);
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::HitPlayer_Vector2_HitType_i_b_d(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType type, int32_t damage, bool blocked, double damageCooldown) -> bool {
    if (::ProjectZ::InGame::Things::GameSettings::ChInvincibility)
    {
        return false;
    }
    if (((((((((((this->_hitCount > 0.0) || (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Dying)) || (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::PickingUp)) || (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Drowning)) || (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Drowned)) || (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Knockout)) || this->IsDiving()) || ::ProjectZ::Game1::GameManager->UseShockEffect) || (!this->UpdatePlayer)) || this->Hookshot->IsMoving))
    {
        return false;
    }
    if (blocked)
    {
        if ((type == ::ProjectZ::InGame::Things::HitType::Projectile))
        {
            ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1023), true, 1.0f, 0.0f, false, 0.0f);
        }
        return false;
    }
    if (((type & ::ProjectZ::InGame::Things::HitType::ClassicSword) != static_cast<::ProjectZ::InGame::Things::HitType>(0)))
    {
        ((this->_body->Velocity).Z = 1.0f);
    }
    if (((this->Map->Is2dMap && this->_body->IsGrounded) && ((direction).Y > 0.0f)))
    {
        ((direction).X += ((static_cast<float>(::System::Math::Sign((direction).X)) * ::System::Math::Abs((direction).Y)) * 0.5f));
        ((direction).Y = 0.0f);
    }
    if ((this->Map->Is2dMap && this->_isClimbing))
    {
        (this->_isClimbing = false);
    }
    if (((!this->_isRafting) && (!this->_isTrapped)))
    {
        (this->_hitVelocity += direction);
    }
    else
    {
        (this->_hitVelocity = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    }
    if ((this->_hitCount > 0.0))
    {
        return false;
    }
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(2847), true, 1.0f, 0.0f, false, 0.0f);
    if ((damageCooldown != 0.0))
    {
        (this->_hitCount = damageCooldown);
    }
    else
    {
        (this->_hitCount = static_cast<double>(::ProjectZ::InGame::GameObjects::ObjLink::CooldownTime));
    }
    ::ProjectZ::Game1::GameManager->InflictDamage(damage);
    int32_t freezeTime = 67;
    float shakeMult = ((100.0f / static_cast<float>(freezeTime)) * 3.1415927f);
    (::ProjectZ::Game1::FreezeTime = (::ProjectZ::Game1::TotalGameTime + static_cast<double>(freezeTime)));
    if (::ProjectZ::InGame::Things::GameSettings::ExScreenShake)
    {
        ::ProjectZ::Game1::GameManager->ShakeScreen(freezeTime, static_cast<float>(static_cast<int32_t>(((direction).X * 2.0f))), static_cast<float>(static_cast<int32_t>(((direction).Y * 2.0f))), shakeMult, shakeMult, 1, 1);
    }
    this->UpdateDamageShader();
    this->FailDamageAchievements(false);
    if (this->_bootsRunning)
    {
        (this->_bootsStop = true);
        (this->_bootsReset = true);
    }
    return true;
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::FailDamageAchievements(bool fromHoleCheck) -> void {
    ::ProjectZ::InGame::SaveLoad::SaveManager* saveManager = ::ProjectZ::Game1::GameManager->SaveManager;
    if ((!::System::String::IsNullOrEmpty(saveManager->GetString_s(__S(2848)))))
    {
        saveManager->RemoveString(__S(2848));
    }
    if ((!::System::String::IsNullOrEmpty(saveManager->GetString_s(__S(441)))))
    {
        saveManager->RemoveString(__S(441));
    }
    if ((!::System::String::IsNullOrEmpty(saveManager->GetString_s(__S(2841)))))
    {
        saveManager->RemoveString(__S(2841));
    }
    if (((!fromHoleCheck) && (!::System::String::IsNullOrEmpty(saveManager->GetString_s(__S(2844))))))
    {
        saveManager->RemoveString(__S(2844));
    }
    if ((!::System::String::IsNullOrEmpty(saveManager->GetString_s(__S(447)))))
    {
        saveManager->RemoveString(__S(447));
    }
    if ((!::System::String::IsNullOrEmpty(saveManager->GetString_s(__S(2846)))))
    {
        saveManager->RemoveString(__S(2846));
    }
    if ((!::System::String::IsNullOrEmpty(saveManager->GetString_s(__S(1485)))))
    {
        saveManager->RemoveInt(__S(1488));
        saveManager->RemoveString(__S(1485));
    }
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::FailMoblinCaveAchievement() -> void {
    if ((!::System::String::IsNullOrEmpty(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(__S(2848)))))
    {
        ::ProjectZ::Game1::GameManager->SaveManager->RemoveString(__S(2848));
    }
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::OnDeath() -> void {
    if ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Dying))
    {
        return;
    }
    bool shopPunish = ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s_s(__S(1644), __S(7)), __S(73));
    bool shopFinish = ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s_s(__S(2770), __S(7)), __S(73));
    ::ProjectZ::InGame::Things::GameItemCollected* potion = ::ProjectZ::Game1::GameManager->GetItem(__S(115));
    if ((((static_cast<::System::Object*>(potion) != static_cast<::System::Object*>(nullptr)) && (potion->Count >= 1)) && (!shopPunish)))
    {
        ::ProjectZ::Game1::GameManager->RemoveItem(__S(115), 1);
        ::ProjectZ::Game1::GameManager->HealPlayer(99);
        ::ProjectZ::InGame::Graphics::ItemDrawHelper::EnableHeartAnimationSound();
        return;
    }
    if (shopPunish)
    {
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(__S(1644), __S(7));
    }
    if (this->IsFlying())
    {
        this->ReleaseCarriedObject();
    }
    (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Dying);
    this->Animation->Play_s(__S(958));
    ::ProjectZ::Game1::AudioManager->StopMusic_b(true);
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(2849), true, 1.0f, 0.0f, false, 0.0f);
    ::System::Array<int32_t>* dirToFrame = ::System::Array<int32_t>::Of({0, 2, 1, 3});
    this->Animation->SetFrame(dirToFrame->at(this->Direction));
    if ((!shopFinish))
    {
        ::System::cast<::ProjectZ::InGame::GameSystems::GameOverSystem>(::ProjectZ::Game1::GameManager->GameSystems->get_Item(::System::TypeOf<::ProjectZ::InGame::GameSystems::GameOverSystem>()))->StartDeath();
    }
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::UpdateIgnoresZ() -> void {
    if ((((((((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Swimming) || (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Hookshot)) || (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::TeleporterUp)) || (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::TeleportFallWait)) || this->_isFlying) || this->_isGrabbed) || this->_isClimbing))
    {
        (this->_body->IgnoresZ = true);
    }
    else
    {
        (this->_body->IgnoresZ = false);
    }
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::UpdateIgnoreHeight() -> void {
    (this->_body->IgnoreHeight = (this->_isRafting || this->_railJump));
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::UpdateWalking() -> void {
    if (this->DisableInput)
    {
        return;
    }
    if ((((((((((((((((this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle) && (!this->IsAttackingState())) && (!this->IsChargingState())) && (!this->IsBlockingState())) && (!this->IsPushingState())) && (!this->IsSwimmingState())) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::CarryingItem)) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Powdering)) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Bombing)) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::MagicRod)) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Throwing)) && ((this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Carrying) || this->_isFlying)) && ((!this->IsJumpingState()) || this->_railJump)) || (!this->CanWalk)) || this->_isRafting))
    {
        return;
    }
    ::Microsoft::Xna::Framework::Vector2 walkVelocity = ::Microsoft::Xna::Framework::Vector2::get_Zero();
    if (((!this->_isLocked) && ((!this->IsAttackingState()) || (!this->_body->IsGrounded))))
    {
        (walkVelocity = ::ProjectZ::InGame::Controls::ControlHandler::GetMoveVector2());
    }
    float walkVelLength = (walkVelocity).Length();
    if ((walkVelLength > 1.0f))
    {
        (walkVelocity).Normalize();
    }
    int32_t vectorDirection = this->ToDirection(walkVelocity);
    if ((this->_bootsRunning && ((walkVelLength < 0.0f) || (vectorDirection != this->ReverseDirection(this->Direction)))))
    {
        if ((this->_bootsLastDirection != this->Direction))
        {
            (this->_bootsStop = true);
        }
        if ((!this->_bootsStop))
        {
            (this->_moveVelocity = (::ProjectZ::InGame::GameObjects::Base::AnimationHelper::DirectionOffset->at(this->Direction) * this->BootsRunningSpeed));
            if (((this->Direction % 2) != 0))
            {
                ((this->_moveVelocity).X += (walkVelocity).X);
            }
            else
            {
                if (((this->Direction % 2) == 0))
                {
                    ((this->_moveVelocity).Y += (walkVelocity).Y);
                }
            }
        }
        if (this->_isTrapped)
        {
            (this->_bootsStop = true);
            (this->_moveVelocity = ::Microsoft::Xna::Framework::Vector2::get_Zero());
        }
    }
    else
    {
        if ((walkVelLength > 0.0f))
        {
            if ((::System::Obj_HasFlag(this->_body->CurrentFieldState, ::ProjectZ::InGame::Map::MapStates_FieldStates::Grass) && this->_body->IsGrounded))
            {
                (this->_currentWalkSpeed *= 0.75f);
            }
            if ((::System::Obj_HasFlag(this->_body->CurrentFieldState, ::ProjectZ::InGame::Map::MapStates_FieldStates::Water) && this->_body->IsGrounded))
            {
                (this->_currentWalkSpeed *= 0.75f);
                (this->_waterSoundCounter += ::ProjectZ::Game1::DeltaTime);
                if ((this->_waterSoundCounter > 250.0f))
                {
                    (this->_waterSoundCounter -= 250.0f);
                    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(692), false, 1.0f, 0.0f, false, 0.0f);
                }
            }
            if ((!this->_isTrapped))
            {
                (this->_isWalking = true);
                if (this->_body->IsGrounded)
                {
                    if ((!this->_body->WasGrounded))
                    {
                        (this->_moveVelocity = ::Microsoft::Xna::Framework::Vector2::get_Zero());
                    }
                    (this->_moveVelocity += (walkVelocity * this->_currentWalkSpeed));
                }
            }
            if (((!this->IsAttackingState()) && (!this->IsChargingState())))
            {
                (this->Direction = this->ToDirection(walkVelocity));
            }
        }
        else
        {
            ::Microsoft::Xna::Framework::Vector2 vecMoved = ::ProjectZ::InGame::Controls::ControlHandler::GetMoveVector2();
            if ((((((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Attacking) || (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::AttackBlocking)) && (!this->_isHoldingSword)) && (vecMoved != ::Microsoft::Xna::Framework::Vector2::get_Zero())) && this->_body->IsGrounded))
            {
                (this->Direction = this->ToDirection(vecMoved));
            }
        }
    }
    (this->_lastBaseMoveVelocity = this->_moveVelocity);
    if (((((!this->_startedJumping) && (!this->_hasStartedJumping)) && this->_body->WasGrounded) && (!this->_body->IsGrounded)))
    {
        (this->_lastMoveVelocity = this->_moveVelocity);
    }
    if ((this->_body->IsGrounded && ((this->_body->Velocity).Z <= 0.0f)))
    {
        if ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::AttackJumping))
        {
            (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Attacking);
        }
        (this->_bootsRunJump = false);
    }
    else
    {
        if (this->_bootsWasRunning)
        {
            (this->_bootsRunJump = true);
        }
        ::Microsoft::Xna::Framework::Vector2 targetVelocity = (walkVelocity * this->_currentWalkSpeed);
        float velocityDiff = ((this->_lastMoveVelocity - targetVelocity)).Length();
        float lerpAmount = ::System::Math::Clamp(((0.05f / velocityDiff) * ::ProjectZ::Game1::TimeMultiplier), 0.0f, 1.0f);
        if (((velocityDiff > 0.0f) && (walkVelocity != ::Microsoft::Xna::Framework::Vector2::get_Zero())))
        {
            bool lockX = (::System::Math::Abs((this->_lastMoveVelocity).X) >= ::System::Math::Abs((this->_lastMoveVelocity).Y));
            ::Microsoft::Xna::Framework::Vector2 newMoveVelocity = ::Microsoft::Xna::Framework::Vector2::Lerp(this->_lastMoveVelocity, targetVelocity, lerpAmount);
            if (this->_bootsRunJump)
            {
                float lockedAxis = (lockX ? (this->_lastMoveVelocity).X : (this->_lastMoveVelocity).Y);
                float inputAxis = (lockX ? (walkVelocity).X : (walkVelocity).Y);
                (lockedAxis = (((::System::Math::Sign(inputAxis) != ::System::Math::Sign(lockedAxis)) && (inputAxis != 0.0f)) ? ::Microsoft::Xna::Framework::MathHelper::Lerp(lockedAxis, (inputAxis * this->_currentWalkSpeed), lerpAmount) : (static_cast<float>(::System::Math::Sign(lockedAxis)) * this->_bootsMaxSpeed)));
                (this->_lastMoveVelocity = (lockX ? ::Microsoft::Xna::Framework::Vector2(lockedAxis, (newMoveVelocity).Y) : ::Microsoft::Xna::Framework::Vector2((newMoveVelocity).X, lockedAxis)));
            }
            else
            {
                (this->_lastMoveVelocity = newMoveVelocity);
            }
        }
        (this->_moveVelocity = this->_lastMoveVelocity);
    }
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::OnMoveCollision(::ProjectZ::InGame::Things::Values_BodyCollision collision) -> void {
    if (this->_bootsRunning)
    {
        ::ProjectZ::InGame::Things::Values_HitCollision dashSmashHit = this->Map->Objects->Hit_GameObject_Vector2_Box_HitType_i_b_b(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), (this->_crystalSmashBox).get_Center(), this->_crystalSmashBox, ::ProjectZ::InGame::Things::HitType::CrystalSmash, 0, false, false);
        if ((dashSmashHit == ::ProjectZ::InGame::Things::Values_HitCollision::Blocking))
        {
            return;
        }
    }
    if ((((!this->Is2DMode) && (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle)) && this->_bootsWasRunning))
    {
        bool knockBack = false;
        float pushUpward = 2.65f;
        float pushBackward = 1.85f;
        (this->_knockBackVelocity = ::Microsoft::Xna::Framework::Vector2::get_Zero());
        if ((((collision & ::ProjectZ::InGame::Things::Values_BodyCollision::Horizontal) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)) && ((this->Direction % 2) == 0)))
        {
            int32_t dirX = (((collision & ::ProjectZ::InGame::Things::Values_BodyCollision::Left) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)) ? -1 : 1);
            ((this->_body->Velocity).X = static_cast<float>((-dirX)));
            ((this->_knockBackVelocity).X = (static_cast<float>((-dirX)) * pushBackward));
            (knockBack = true);
            if (::ProjectZ::InGame::Things::GameSettings::ScreenShake)
            {
                ::ProjectZ::Game1::GameManager->ShakeScreen(600, 1.0f, 0.5f, 11.0f, 5.0f, dirX, 1);
            }
        }
        if ((((collision & ::ProjectZ::InGame::Things::Values_BodyCollision::Vertical) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)) && ((this->Direction % 2) != 0)))
        {
            int32_t dirY = (((collision & ::ProjectZ::InGame::Things::Values_BodyCollision::Top) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)) ? -1 : 1);
            ((this->_body->Velocity).Y = static_cast<float>((-dirY)));
            ((this->_knockBackVelocity).Y = (static_cast<float>((-dirY)) * pushBackward));
            (knockBack = true);
            if (::ProjectZ::InGame::Things::GameSettings::ScreenShake)
            {
                ::ProjectZ::Game1::GameManager->ShakeScreen(600, 0.5f, 1.0f, 5.0f, 11.0f, 1, dirY);
            }
        }
        if (knockBack)
        {
            (this->_bootsRunning = false);
            (this->_bootsCounter = 0.0f);
            ((this->_body->Velocity).Z = pushUpward);
            (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::BootKnockback);
            ::Microsoft::Xna::Framework::Vector2 damageOrigin = (this->get_BodyRectangle()).get_Center();
            ::ProjectZ::Base::Box damageBox = this->_body->BodyBox->Box;
            ((damageBox).X += (::ProjectZ::InGame::GameObjects::Base::AnimationHelper::DirectionOffset->at(this->Direction)).X);
            ((damageBox).Y += (::ProjectZ::InGame::GameObjects::Base::AnimationHelper::DirectionOffset->at(this->Direction)).Y);
            ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1006), true, 1.0f, 0.0f, false, 0.0f);
            this->Map->Objects->Hit_GameObject_Vector2_Box_HitType_i_b_b(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), damageOrigin, damageBox, ::ProjectZ::InGame::Things::HitType::PegasusBootsPush, 0, false, true);
        }
    }
    if (((collision & ::ProjectZ::InGame::Things::Values_BodyCollision::Floor) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)))
    {
        (this->_moveVelocity = (this->_lastMoveVelocity * 0.5f));
        (this->_lastBaseMoveVelocity = this->_moveVelocity);
    }
    if (((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::BootKnockback) && ((collision & ::ProjectZ::InGame::Things::Values_BodyCollision::Floor) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0))))
    {
        (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle);
        ((this->_body->Velocity).Z = 0.0f);
    }
    if (this->Is2DMode)
    {
        this->OnMoveCollision2D(collision);
    }
    else
    {
        if (this->_isRotating)
        {
            return;
        }
        if ((((((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle) || (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Blocking)) && this->_body->IsGrounded) && ((this->_body->Velocity != ::Microsoft::Xna::Framework::Vector3::get_Zero()) || (this->_body->VelocityTarget != ::Microsoft::Xna::Framework::Vector2::get_Zero()))) && ((((collision & ::ProjectZ::InGame::Things::Values_BodyCollision::Horizontal) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)) && ((this->Direction == 0) || (this->Direction == 2))) || (((collision & ::ProjectZ::InGame::Things::Values_BodyCollision::Vertical) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)) && ((this->Direction == 1) || (this->Direction == 3))))))
        {
            ::ProjectZ::Base::Box box = this->_body->BodyBox->Box;
            ((box).X += (::ProjectZ::InGame::GameObjects::Base::AnimationHelper::DirectionOffset->at(this->Direction)).X);
            ((box).Y += (::ProjectZ::InGame::GameObjects::Base::AnimationHelper::DirectionOffset->at(this->Direction)).Y);
            ::ProjectZ::Base::Box cBox = ::ProjectZ::Base::Box::Empty;
            ::ProjectZ::Base::Box outBox = ::ProjectZ::Base::Box::Empty;
            if ((::ProjectZ::InGame::Controls::ControlHandler::GetMoveVector2() != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
            {
                if (this->Map->Objects->Collision_Box_Box_CollisionTypes_CollisionTypes_i_i_BoxR(box, cBox, this->_body->CollisionTypes, ::ProjectZ::InGame::Things::Values_CollisionTypes::PushIgnore, this->Direction, this->_body->Level, outBox))
                {
                    if ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Blocking))
                    {
                        (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::BlockPushing);
                    }
                    else
                    {
                        (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Pushing);
                    }
                }
            }
        }
        if ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Swimming))
        {
            if (((collision & ::ProjectZ::InGame::Things::Values_BodyCollision::Horizontal) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)))
            {
                ((this->_moveVelocity).X = 0.0f);
            }
            if (((collision & ::ProjectZ::InGame::Things::Values_BodyCollision::Vertical) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)))
            {
                ((this->_moveVelocity).Y = 0.0f);
            }
        }
        // [perf-keychange] The original sets this key on every frame Link touches a
        // wall, and every Set* wakes all KeyChange listeners of the map (~60 strings
        // allocated per frame by the NPCs). Only the 0 -> 1 transition matters (the
        // final-stairs script locks on it), so set it only when the value differs.
        {
            auto* __sm = ::ProjectZ::Game1::GameManager->SaveManager;
            ::System::String* __cur = __sm->GetString_s(__S(2810));
            if (!__cur || !::System::String::op_Equality(__cur, __S(73))) __sm->SetString(__S(2810), __S(73));
        }
        if ((((collision & ::ProjectZ::InGame::Things::Values_BodyCollision::Horizontal) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)) && ((this->_body->VelocityTarget).X == 0.0f)))
        {
            ((this->_hitVelocity).X = 0.0f);
        }
        if ((((collision & ::ProjectZ::InGame::Things::Values_BodyCollision::Vertical) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)) && ((this->_body->VelocityTarget).Y == 0.0f)))
        {
            ((this->_hitVelocity).Y = 0.0f);
        }
        if ((this->IsChargingState() && ((((((collision & ::ProjectZ::InGame::Things::Values_BodyCollision::Left) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)) && (this->Direction == 0)) || (((collision & ::ProjectZ::InGame::Things::Values_BodyCollision::Top) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)) && (this->Direction == 1))) || (((collision & ::ProjectZ::InGame::Things::Values_BodyCollision::Right) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)) && (this->Direction == 2))) || (((collision & ::ProjectZ::InGame::Things::Values_BodyCollision::Bottom) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)) && (this->Direction == 3)))))
        {
            if ((this->_swordPokeCounter <= 0.0f))
            {
                (this->IsPoking = true);
                (this->_pokeStart = true);
                this->Animation->Play_s(::System::String::Concat(__S(2850), ::System::ToStr(this->Direction)));
                this->PlayWeaponAnimation(__S(2851), this->Direction);
                if ((!this->swordpoke_keeps_charge))
                {
                    (this->_swordChargeCounter = this->sword_charge_time);
                }
                if (this->IsSwimmingState())
                {
                    (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::AttackSwimming);
                }
                else
                {
                    if (this->IsJumpingState())
                    {
                        (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::AttackJumping);
                    }
                    else
                    {
                        if (this->IsBlockingState())
                        {
                            (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::AttackBlocking);
                        }
                        else
                        {
                            (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Attacking);
                        }
                    }
                }
            }
            (this->_swordPokeCounter -= ::ProjectZ::Game1::DeltaTime);
        }
        else
        {
            (this->IsPoking = false);
            (this->_swordPokeCounter = this->_swordPokeTime);
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::BarrierToFacingDirection(int32_t fieldBarrierIndex) -> int32_t {
    return ([&]() -> int32_t {  auto __t1 = fieldBarrierIndex; {  if ((__t1 == 0)) return 3; } {  if ((__t1 == 1)) return 1; } {  if ((__t1 == 2)) return 2; } {  if ((__t1 == 3)) return 0; } {  if (true) return 0; } return ::System::switch_fail<int32_t>(); }());
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::CancelBootsVelocity(int32_t Index) -> void {
    if ((this->Direction == ::ProjectZ::InGame::GameObjects::ObjLink::BarrierToFacingDirection(Index)))
    {
        (this->_knockBackVelocity = ::Microsoft::Xna::Framework::Vector2::get_Zero());
        (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3::get_Zero());
        (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
        (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle);
    }
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::CancelRepelVelocities(bool cancelBodyVelocity) -> void {
    (this->_hitVelocity = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_repelVelocity = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_shieldVelocity = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    if (cancelBodyVelocity)
    {
        ((this->_body->Velocity).X = 0.0f);
        ((this->_body->Velocity).Y = 0.0f);
    }
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::PreventFieldKnockback() -> void {
    if (this->Map->Is2dMap)
    {
        return;
    }
    if ((static_cast<::System::Object*>(this->FieldBarrier) == static_cast<::System::Object*>(nullptr)))
    {
        return;
    }
    {
        int32_t i = 0;
        for (; (i < this->FieldBarrier->get_Length()); (i++))
        {
            int32_t buffer = 2;
            ::ProjectZ::Base::Box fieldBox = ::ProjectZ::Base::Box(static_cast<float>(((this->FieldBarrier->at(i)->Position).X - buffer)), static_cast<float>(((this->FieldBarrier->at(i)->Position).Y - buffer)), 0.0f, static_cast<float>((this->FieldBarrier->at(i)->Width + (buffer * 2))), static_cast<float>((this->FieldBarrier->at(i)->Height + (buffer * 2))), 16.0f);
            if ((this->_body->BodyBox->Box).Intersects(fieldBox))
            {
                if ((this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::BootKnockback))
                {
                    this->CancelRepelVelocities(true);
                }
                else
                {
                    this->CancelBootsVelocity(i);
                }
                return;
            }
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::UpdateMovementPhysics() -> void {
    float moveMultiplier = ::Microsoft::Xna::Framework::MathHelper::Clamp((1.0f - (this->_hitVelocity).Length()), 0.0f, 1.0f);
    ::Microsoft::Xna::Framework::Vector2 finalMove = ((this->_moveVelocity * moveMultiplier) + this->_hitVelocity);
    if (((this->_repelVelocity).Length() > 0.01f))
    {
        ::Microsoft::Xna::Framework::Vector2 stickInput = ::ProjectZ::InGame::Controls::ControlHandler::GetMoveVector2();
        if (((stickInput).Length() > 1.0f))
        {
            (stickInput).Normalize();
        }
        float fightbackAmount = (this->_body->IsGrounded ? 0.4f : 0.85f);
        ::Microsoft::Xna::Framework::Vector2 repelNormal = ::Microsoft::Xna::Framework::Vector2::Normalize(this->_repelVelocity);
        float opposing = (-::Microsoft::Xna::Framework::Vector2::Dot((stickInput * fightbackAmount), repelNormal));
        if ((opposing > 0.0f))
        {
            (this->_repelVelocity -= (((repelNormal * opposing) * this->_repelCancelFactor) * ::ProjectZ::Game1::TimeMultiplier));
        }
        (finalMove = this->_repelVelocity);
    }
    if (((this->_shieldVelocity).Length() > 0.01f))
    {
        ::Microsoft::Xna::Framework::Vector2 stickInput = ::ProjectZ::InGame::Controls::ControlHandler::GetMoveVector2();
        if (((stickInput).Length() > 1.0f))
        {
            (stickInput).Normalize();
        }
        float fightbackAmount = (this->_body->IsGrounded ? 0.4f : 0.85f);
        ::Microsoft::Xna::Framework::Vector2 shieldRepelNormal = ::Microsoft::Xna::Framework::Vector2::Normalize(this->_shieldVelocity);
        float opposing = (-::Microsoft::Xna::Framework::Vector2::Dot((stickInput * fightbackAmount), shieldRepelNormal));
        if ((opposing > 0.0f))
        {
            (this->_shieldVelocity -= (((shieldRepelNormal * opposing) * this->_shieldCancelFactor) * ::ProjectZ::Game1::TimeMultiplier));
        }
        (finalMove = this->_shieldVelocity);
    }
    if ((this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Hookshot))
    {
        if (this->Map->Is2dMap)
        {
            (this->_body->VelocityTarget = ((((this->_moveVector2D * moveMultiplier) + this->_hitVelocity) + this->_repelVelocity) + this->_shieldVelocity));
        }
        else
        {
            if ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::BootKnockback))
            {
                (this->_body->VelocityTarget = this->_knockBackVelocity);
            }
            else
            {
                (this->_body->VelocityTarget = finalMove);
            }
        }
    }
    (this->LastMoveVector = this->_moveVelocity);
    (this->_moveVelocity = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    if (((this->_repelVelocity).Length() > 0.01f))
    {
        ::Microsoft::Xna::Framework::Vector2 repelNormal = this->_repelVelocity;
        (repelNormal).Normalize();
        if ((this->_body->IsGrounded || this->IsSwimmingState()))
        {
            float slowDownAmount = (0.12f + ((this->_repelVelocity).Length() * 0.015f));
            (this->_repelVelocity -= ((repelNormal * slowDownAmount) * ::ProjectZ::Game1::TimeMultiplier));
        }
        else
        {
            if ((static_cast<double>((this->_repelVelocity).Length()) > 1.2))
            {
                float slowDownAmount = (0.05f + ((this->_repelVelocity).Length() * 0.015f));
                (this->_repelVelocity -= ((repelNormal * slowDownAmount) * ::ProjectZ::Game1::TimeMultiplier));
            }
        }
        if (((this->_repelVelocity).Length() < 0.25f))
        {
            (this->_repelVelocity = ::Microsoft::Xna::Framework::Vector2::get_Zero());
        }
        this->PreventFieldKnockback();
    }
    else
    {
        (this->_repelVelocity = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    }
    if (((this->_shieldVelocity).Length() > 0.01f))
    {
        ::Microsoft::Xna::Framework::Vector2 shieldRepelNormal = this->_shieldVelocity;
        (shieldRepelNormal).Normalize();
        if (((this->_body->IsGrounded || this->Map->Is2dMap) || this->IsSwimmingState()))
        {
            float slowDownAmount = (0.12f + ((this->_shieldVelocity).Length() * 0.015f));
            (this->_shieldVelocity -= ((shieldRepelNormal * slowDownAmount) * ::ProjectZ::Game1::TimeMultiplier));
        }
        else
        {
            if ((static_cast<double>((this->_shieldVelocity).Length()) > 1.2))
            {
                float slowDownAmount = (0.12f + ((this->_shieldVelocity).Length() * 0.015f));
                (this->_shieldVelocity -= ((shieldRepelNormal * slowDownAmount) * ::ProjectZ::Game1::TimeMultiplier));
            }
        }
        if (((this->_shieldVelocity).Length() < 0.25f))
        {
            (this->_shieldVelocity = ::Microsoft::Xna::Framework::Vector2::get_Zero());
        }
        this->PreventFieldKnockback();
    }
    else
    {
        (this->_shieldVelocity = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    }
    if (((this->_hitCount > 0.0) && ((this->_hitVelocity).Length() > (0.05f * ::ProjectZ::Game1::TimeMultiplier))))
    {
        ::Microsoft::Xna::Framework::Vector2 hitNormal = this->_hitVelocity;
        (hitNormal).Normalize();
        if ((this->_body->IsGrounded || this->IsSwimmingState()))
        {
            float slowDownAmount = (0.05f + ::Microsoft::Xna::Framework::MathHelper::Clamp(((this->_hitVelocity).Length() / 25.0f), 0.0f, 0.05f));
            (this->_hitVelocity -= ((hitNormal * slowDownAmount) * ::ProjectZ::Game1::TimeMultiplier));
        }
        else
        {
            if ((static_cast<double>((this->_hitVelocity).Length()) > 1.2))
            {
                float slowDownAmount = (0.05f + ((this->_hitVelocity).Length() * 0.015f));
                (this->_hitVelocity -= ((hitNormal * slowDownAmount) * ::ProjectZ::Game1::TimeMultiplier));
            }
        }
        if (((this->_hitVelocity).Length() < 0.25f))
        {
            (this->_hitVelocity = ::Microsoft::Xna::Framework::Vector2::get_Zero());
        }
        this->PreventFieldKnockback();
    }
    else
    {
        (this->_hitVelocity = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    }
    if ((((!this->Is2DMode) && (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::BootKnockback)) && ((this->_knockBackVelocity).Length() > 0.01f)))
    {
        float decayZ = 0.15f;
        ((this->_body->Velocity).Z -= (decayZ * ::ProjectZ::Game1::TimeMultiplier));
        ::Microsoft::Xna::Framework::Vector2 knockbackNormal = this->_knockBackVelocity;
        (knockbackNormal).Normalize();
        float slowDownAmount = 0.08f;
        (this->_knockBackVelocity -= ((knockbackNormal * slowDownAmount) * ::ProjectZ::Game1::TimeMultiplier));
        if (((this->_knockBackVelocity).Length() < 0.2f))
        {
            (this->_knockBackVelocity = ::Microsoft::Xna::Framework::Vector2::get_Zero());
        }
        if (((this->_body->Position->Z <= 0.0f) && ((this->_body->Velocity).Z <= 0.0f)))
        {
            (this->_body->Position->Z = 0.0f);
            ((this->_body->Velocity).Z = 0.0f);
            (this->_knockBackVelocity = ::Microsoft::Xna::Framework::Vector2::get_Zero());
            (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle);
        }
        this->PreventFieldKnockback();
    }
    else
    {
        if (((!this->Is2DMode) && (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::BootKnockback)))
        {
            (this->_knockBackVelocity = ::Microsoft::Xna::Framework::Vector2::get_Zero());
            (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle);
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::RailJumpTarget() -> ::Microsoft::Xna::Framework::Vector2 {
    return this->_railJumpTargetPosition;
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::RailJumpSpeed() -> float {
    return this->_railJumpSpeed;
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::RailJumpHeight() -> float {
    return this->_railJumpHeight;
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::RailJumpAmount() -> float {
    return (this->_railJump ? this->_railJumpPercentage : 0.0f);
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::StartRailJump(::Microsoft::Xna::Framework::Vector2 goalPosition, float jumpHeightMultiply, float jumpSpeedMultiply, float goalPositionZ) -> void {
    if (this->_isRafting)
    {
        return;
    }
    if ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Swimming))
    {
        (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle);
    }
    if ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Carrying))
    {
        this->Jump(true, false);
    }
    else
    {
        if ((!this->Jump(false, false)))
        {
            return;
        }
    }
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1040), true, 1.0f, 0.0f, false, 0.0f);
    (this->_railJump = true);
    (this->_railJumpStartPosition = this->EntityPosition->get_Position());
    (this->_railJumpTargetPosition = goalPosition);
    (this->_railJumpSpeed = (0.045f * jumpSpeedMultiply));
    (this->_railJumpHeight = (12.0f * jumpHeightMultiply));
    (this->_railJumpPositionZ = goalPositionZ);
    (this->_railJumpPercentage = 0.0f);
    (this->_body->IgnoresZ = true);
    ((this->_body->Velocity).Z = 0.0f);
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::UpdateSwimmingPartOne() -> void {
    if (this->_swimRoosterPickup)
    {
        (this->_swimRoosterPickup = (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Pulling));
        return;
    }
    ::ProjectZ::InGame::Map::MapStates_FieldStates fieldState = ::ProjectZ::InGame::GameObjects::Base::Systems::SystemBody::GetFieldState(this->_body);
    if (((((!this->_isRafting) && (!this->_isFlying)) && ::System::Obj_HasFlag(fieldState, ::ProjectZ::InGame::Map::MapStates_FieldStates::DeepWater)) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Dying)))
    {
        if ((((!this->IsJumpingState()) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::PickingUp)) && this->_body->IsGrounded))
        {
            this->ReleaseCarriedObject();
            bool inLava = ::System::Obj_HasFlag(fieldState, ::ProjectZ::InGame::Map::MapStates_FieldStates::Lava);
            if (((this->HasFlippers && (!inLava)) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Swimming)))
            {
                if ((this->Map->Is2dMap && ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Attacking) || (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::AttackSwimming))))
                {
                    (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::AttackSwimming);
                }
                else
                {
                    if ((this->Map->Is2dMap && ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Charging) || (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::ChargeSwimming))))
                    {
                        (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::ChargeSwimming);
                    }
                    else
                    {
                        (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Swimming);
                    }
                }
                (this->_railJump = false);
                (this->_wasFlying = false);
                if ((!::System::Obj_HasFlag(this->_lastFieldState, fieldState)))
                {
                    (this->_body->Velocity = (::Microsoft::Xna::Framework::Vector3((this->_body->VelocityTarget).X, (this->_body->VelocityTarget).Y, 0.0f) * 0.35f));
                }
                ::ProjectZ::InGame::GameObjects::Effects::ObjAnimator* splashAnimator = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_i_i_s_s_b(this->Map, 0, 0, 0, 3, ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(702), __S(96), true);
                splashAnimator->EntityPosition->Set_Vector2(::Microsoft::Xna::Framework::Vector2(((this->_body->Position->get_X() + this->_body->get_OffsetX()) + (this->_body->get_Width() / 2.0f)), ((((this->_body->Position->get_Y() + this->_body->get_OffsetY()) + this->_body->get_Height()) - this->_body->Position->Z) - 6.0f)));
                this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(splashAnimator));
                ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(692), true, 1.0f, 0.0f, false, 0.0f);
                (this->_diveCounter = 0.0f);
                (this->_swimBoostCount = 0.0f);
                (this->_swimVelocity = ::Microsoft::Xna::Framework::Vector2::get_Zero());
            }
            else
            {
                if (((!this->HasFlippers) || inLava))
                {
                    if (((this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Drowning) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Drowned)))
                    {
                        if ((!::System::Obj_HasFlag(this->_lastFieldState, fieldState)))
                        {
                            ::Microsoft::Xna::Framework::Vector2 move = ::ProjectZ::InGame::Controls::ControlHandler::GetMoveVector2();
                            if ((move != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
                            {
                                (move).Normalize();
                                ::Microsoft::Xna::Framework::Vector2 offset = (move * 5.5f);
                                if (((offset).Y < -5.0f))
                                {
                                    (offset = ::Microsoft::Xna::Framework::Vector2((offset).X, -2.0f));
                                }
                                if (((offset).Y > 5.0f))
                                {
                                    (offset = ::Microsoft::Xna::Framework::Vector2((offset).X, 9.0f));
                                }
                                this->EntityPosition->Set_Vector2((this->EntityPosition->get_Position() + offset));
                            }
                        }
                        ::ProjectZ::InGame::GameObjects::Effects::ObjAnimator* splashAnimator = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_i_i_s_s_b(this->Map, 0, 0, 0, 3, ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(702), __S(96), true);
                        splashAnimator->EntityPosition->Set_Vector2(::Microsoft::Xna::Framework::Vector2(((this->_body->Position->get_X() + this->_body->get_OffsetX()) + (this->_body->get_Width() / 2.0f)), ((((this->_body->Position->get_Y() + this->_body->get_OffsetY()) + this->_body->get_Height()) - this->_body->Position->Z) - 6.0f)));
                        this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(splashAnimator));
                        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(2847), true, 1.0f, 0.0f, false, 0.0f);
                        (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Drowning);
                        (this->_drownedInLava = inLava);
                        (this->_hitCount = static_cast<double>((inLava ? ::ProjectZ::InGame::GameObjects::ObjLink::CooldownTime : 0)));
                    }
                }
            }
        }
    }
    else
    {
        if (((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Swimming) && ((!this->IsTransitioning) || (!this->Map->Is2dMap))))
        {
            (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle);
        }
    }
    if ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Swimming))
    {
        (this->EntityPosition->Z = 0.0f);
        (this->_body->IsGrounded = true);
    }
    (this->_lastFieldState = this->_body->CurrentFieldState);
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::UpdateSwimmingPartTwo() -> void {
    if ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Drowning))
    {
        if ((this->Animation->get_CurrentFrameIndex() < 2))
        {
            (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3::get_Zero());
            this->EntityPosition->Set_Vector2(::Microsoft::Xna::Framework::Vector2(::System::MathF::Round(this->EntityPosition->get_X()), ::System::MathF::Round(this->EntityPosition->get_Y())));
        }
        if ((this->Animation->get_CurrentFrameIndex() == 2))
        {
            this->set_IsVisible(false);
            (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Drowned);
            (this->_drownResetCounter = 500.0f);
        }
    }
    else
    {
        if ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Drowned))
        {
            (this->_drownResetCounter -= ::ProjectZ::Game1::DeltaTime);
            if ((this->_drownResetCounter <= 0.0f))
            {
                (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle);
                (this->CanWalk = true);
                this->set_IsVisible(true);
                (this->_hitCount = static_cast<double>(::ProjectZ::InGame::GameObjects::ObjLink::CooldownTime));
                if (this->_drownedInLava)
                {
                    if ((!::ProjectZ::InGame::Things::GameSettings::ChInvincibility))
                    {
                        (::ProjectZ::Game1::GameManager->CurrentHealth -= static_cast<int32_t>(::System::MathF::Ceiling((2.0f * (static_cast<float>(::ProjectZ::InGame::Things::GameSettings::DamageFactor) * 0.25f)))));
                    }
                    (this->_drownedInLava = false);
                }
                (this->_body->CurrentFieldState = ::ProjectZ::InGame::Map::MapStates_FieldStates::None);
                this->EntityPosition->Set_Vector2(this->_drownResetPosition);
            }
        }
    }
    if ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Swimming))
    {
        if ((this->_diveCounter > -100.0f))
        {
            (this->_diveCounter -= ::ProjectZ::Game1::DeltaTime);
            if (::ProjectZ::InGame::Controls::ControlHandler::ButtonPressed(::ProjectZ::InGame::Controls::ControlHandler::CancelButton, false))
            {
                (this->_diveCounter = 0.0f);
            }
        }
        else
        {
            if (::ProjectZ::InGame::Controls::ControlHandler::ButtonPressed(::ProjectZ::InGame::Controls::ControlHandler::CancelButton, false))
            {
                this->StartDiving(1500);
            }
        }
        if ((this->_swimBoostCount > -300.0f))
        {
            (this->_swimBoostCount -= ::ProjectZ::Game1::DeltaTime);
        }
        else
        {
            if (::ProjectZ::InGame::Controls::ControlHandler::ButtonPressed(::ProjectZ::InGame::Controls::ControlHandler::ConfirmButton, false))
            {
                (this->_swimBoostCount = 300.0f);
                ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1604), true, 1.0f, 0.0f, false, 0.0f);
            }
        }
        if ((this->_swimBoostCount > 0.0f))
        {
            (this->_moveVelocity *= this->SwimSpeedA);
        }
        else
        {
            (this->_moveVelocity *= this->SwimSpeed);
        }
        ::Microsoft::Xna::Framework::Vector2 distance = (this->_moveVelocity - this->_swimVelocity);
        float length = (distance).Length();
        if ((distance != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
        {
            (distance).Normalize();
        }
        if ((length < 0.045f))
        {
            (this->_swimVelocity = this->_moveVelocity);
        }
        else
        {
            (this->_swimVelocity += ((distance * ((this->_swimBoostCount > 0.0f) ? 0.06f : 0.045f)) * ::ProjectZ::Game1::TimeMultiplier));
        }
        (this->_moveVelocity = this->_swimVelocity);
    }
    else
    {
        (this->_diveCounter = 0.0f);
    }
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::StartDiving(int32_t diveTime) -> void {
    ::ProjectZ::InGame::GameObjects::Effects::ObjAnimator* splashAnimator = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_i_i_s_s_b(this->Map, 0, 0, 0, 0, ::ProjectZ::InGame::Things::Values::LayerTop, __S(702), __S(96), true);
    splashAnimator->EntityPosition->Set_Vector2(::Microsoft::Xna::Framework::Vector2(((this->_body->Position->get_X() + this->_body->get_OffsetX()) + (this->_body->get_Width() / 2.0f)), ((((this->_body->Position->get_Y() + this->_body->get_OffsetY()) + this->_body->get_Height()) - this->_body->Position->Z) - 3.0f)));
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(splashAnimator));
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(692), true, 1.0f, 0.0f, false, 0.0f);
    (this->_diveCounter = static_cast<float>(diveTime));
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::UpdateDive() -> void {
    (this->_diveCounter -= ::ProjectZ::Game1::DeltaTime);
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::UpdateDrownResetPosition() -> void {
    if (((((!this->IsJumpingState()) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Drowning)) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Drowned)) && this->_body->IsGrounded))
    {
        ::Microsoft::Xna::Framework::Vector2 bodyCenter = ::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() - (this->_body->get_Height() / 2.0f)));
        ((bodyCenter).X = static_cast<float>(((static_cast<int32_t>(((bodyCenter).X / 16.0f)) * 16) + 8)));
        ((bodyCenter).Y = (static_cast<float>(((static_cast<int32_t>(((bodyCenter).Y / 16.0f)) * 16) + 8)) + (this->_body->get_Height() / 2.0f)));
        if ((!::System::Obj_HasFlag(this->Map->GetFieldState_Vector2(bodyCenter), ::ProjectZ::InGame::Map::MapStates_FieldStates::DeepWater)))
        {
            ::ProjectZ::Base::Box bodyBox = ::ProjectZ::Base::Box(((bodyCenter).X + this->_body->get_OffsetX()), ((bodyCenter).Y + this->_body->get_OffsetY()), 0.0f, this->_body->get_Width(), this->_body->get_Height(), this->_body->get_Depth());
            ::ProjectZ::Base::Box cBox = ::ProjectZ::Base::Box::Empty;
            if ((!this->Map->Objects->Collision_Box_Box_CollisionTypes_i_i_BoxR(bodyBox, ::ProjectZ::Base::Box::Empty, (this->_body->CollisionTypes | ::ProjectZ::InGame::Things::Values_CollisionTypes::DrownExclude), 0, 0, cBox)))
            {
                (this->_drownResetPosition = bodyCenter);
            }
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::PlayWeaponAnimation(::System::String* animationName, int32_t direction) -> void {
    ::System::String* dirSuffix = ((direction >= 0) ? ::System::String::Concat(__S(97), ::System::ToStr(direction)) : __S(0));
    ::System::String* basicName = ::System::String::Concat(animationName, dirSuffix);
    ::System::String* nameLevel2 = ::System::String::Concat(::System::String::Concat(animationName, __S(2852)), dirSuffix);
    bool showLevel2 = (this->AnimatorWeapons->HasAnimation(nameLevel2) && (::ProjectZ::Game1::GameManager->SwordLevel > 1));
    this->AnimatorWeapons->Play_s((showLevel2 ? nameLevel2 : basicName));
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::PlayWalkingAnimation(::System::String* shieldString, int32_t animDirection, bool isBlocking, bool isClimbing) -> void {
    ::System::String* targetAnimation = ::System::String::Concat(::System::String::Concat(__S(232), shieldString), ::System::ToStr(animDirection));
    if (isBlocking)
    {
        (targetAnimation = ((this->_isWalking || isClimbing) ? ::System::String::Concat(::System::String::Concat(__S(2853), shieldString), ::System::ToStr(animDirection)) : ::System::String::Concat(::System::String::Concat(__S(2854), shieldString), ::System::ToStr(animDirection))));
    }
    if (::System::String::op_Equality(this->Animation->AnimationID, targetAnimation))
    {
        (this->_landedFromJump = false);
        if (isClimbing)
        {
            (this->Animation->IsPlaying = this->_isWalking);
        }
        return;
    }
    int32_t prevFrame = this->Animation->get_CurrentFrameIndex();
    double prevTime = ::System::fmod_(this->Animation->get_FrameCounter(), static_cast<double>(this->Animation->get_CurrentFrame()->get_FrameTime()));
    if (this->_landedFromJump)
    {
        (prevFrame = 1);
        (prevTime = 0.0);
        (this->_landedFromJump = false);
    }
    this->Animation->Play_s_i_d(targetAnimation, prevFrame, prevTime);
    if (isClimbing)
    {
        (this->Animation->IsPlaying = this->_isWalking);
    }
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::CheckForcePushAnimation() -> bool {
    ::Microsoft::Xna::Framework::Vector2 input = ::ProjectZ::InGame::Controls::ControlHandler::GetMoveVector2();
    if (((input == ::Microsoft::Xna::Framework::Vector2::get_Zero()) || (this->ToDirection(input) != this->Direction)))
    {
        return false;
    }
    int32_t depth = 24;
    float box_X = ((this->EntityPosition->get_X() + ((this->_walkDirection->at(this->Direction)).X * static_cast<float>(depth))) - 8.0f);
    float box_Y = ((((this->get_BodyRectangle()).get_Center()).Y + ((this->_walkDirection->at(this->Direction)).Y * static_cast<float>(depth))) - 8.0f);
    ::ProjectZ::Base::Box probe = ::ProjectZ::Base::Box(box_X, box_Y, 0.0f, 16.0f, 16.0f, 16.0f);
    return (probe).Intersects(this->_pushingBox);
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::UpdateAnimation() -> void {
    if (::ProjectZ::InGame::Map::MapManager::Camera->get_FieldScrolling())
    {
        return;
    }
    if (::ProjectZ::Game1::GameManager->UseShockEffect)
    {
        return;
    }
    int32_t animDirection = (this->_isRotating ? this->_rotateDirection : this->Direction);
    ::System::String* shieldString = (this->CarryShield ? ((::ProjectZ::Game1::GameManager->ShieldLevel == 2) ? __S(2795) : __S(2796)) : __S(97));
    if (((!this->IsTransitioning) && ((this->_bootsHolding || this->_bootsRunning) || this->_forceWalking)))
    {
        (this->_swordChargeCounter = this->sword_charge_time);
        if ((!this->_bootsRunning))
        {
            this->Animation->Play_s(::System::String::Concat(::System::String::Concat(__S(232), shieldString), ::System::ToStr(animDirection)));
        }
        else
        {
            this->Animation->Play_s(::System::String::Concat(::System::String::Concat((this->CarryShield ? __S(2853) : __S(232)), shieldString), ::System::ToStr(animDirection)));
        }
        if ((!this->_forceWalking))
        {
            (this->Animation->SpeedMultiplier = 2.0f);
        }
        return;
    }
    if (this->_forceWalking)
    {
        this->Animation->Play_s(::System::String::Concat(::System::String::Concat((this->CarryShield ? __S(2853) : __S(232)), shieldString), ::System::ToStr(animDirection)));
        return;
    }
    if (((this->IsChargingState() || this->_bootsRunning) && this->_wasRotating))
    {
        (this->Direction = this->_rotateDirection);
        this->Animation->Play_s(::System::String::Concat(::System::String::Concat(__S(226), shieldString), ::System::ToStr(this->Direction)));
        this->PlayWeaponAnimation(__S(226), this->Direction);
    }
    (this->_wasRotating = false);
    (this->Animation->SpeedMultiplier = 1.0f);
    if ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::FinalStand))
    {
        this->Animation->Play_s(__S(2855));
    }
    else
    {
        if (((((((((((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle) && (!this->_isWalking)) && this->_body->IsGrounded) || ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Charging) && (!this->_isWalking))) || ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Rafting) && (!this->_isWalking))) || (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Teleporting)) || (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::ShowInstrumentPart3)) || (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::TeleportFall)) || (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::TeleporterUp)) || (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::FallRotateEntry)))
        {
            this->Animation->Play_s(::System::String::Concat(::System::String::Concat(__S(226), shieldString), ::System::ToStr(animDirection)));
        }
        else
        {
            if ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::ChargeJumping))
            {
                this->Animation->Play_s(::System::String::Concat(::System::String::Concat(__S(2797), shieldString), ::System::ToStr(animDirection)));
            }
            else
            {
                if (((((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle) || (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Charging)) || (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Rafting)) && this->_isWalking))
                {
                    this->PlayWalkingAnimation(shieldString, animDirection, false, false);
                }
                else
                {
                    if ((((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Blocking) || (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::ChargeBlocking)) || (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::BlockPushing)))
                    {
                        if (((this->PushingTimer > 0.0f) && this->CheckForcePushAnimation()))
                        {
                            this->Animation->Play_s(::System::String::Concat(__S(2493), ::System::ToStr(animDirection)));
                        }
                        else
                        {
                            this->PlayWalkingAnimation(shieldString, animDirection, true, false);
                        }
                    }
                    else
                    {
                        if ((((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Carrying) || (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::CarryingItem)) && (!this->_isFlying)))
                        {
                            this->Animation->Play_s(::System::String::Concat(((this->_isWalking && this->_body->IsGrounded) ? __S(2856) : __S(2857)), ::System::ToStr(animDirection)));
                        }
                        else
                        {
                            if (this->IsFlying())
                            {
                                this->Animation->Play_s(::System::String::Concat(__S(2858), ::System::ToStr(animDirection)));
                            }
                            else
                            {
                                if ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Pushing))
                                {
                                    this->Animation->Play_s(::System::String::Concat(__S(2493), ::System::ToStr(animDirection)));
                                }
                                else
                                {
                                    if ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Grabbing))
                                    {
                                        this->Animation->Play_s(::System::String::Concat(__S(2859), ::System::ToStr(animDirection)));
                                    }
                                    else
                                    {
                                        if ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Pulling))
                                        {
                                            this->Animation->Play_s(::System::String::Concat(__S(2860), ::System::ToStr(animDirection)));
                                        }
                                        else
                                        {
                                            if ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Swimming))
                                            {
                                                this->Animation->Play_s(((this->_diveCounter > 0.0f) ? __S(2717) : ::System::String::Concat(__S(2705), ::System::ToStr(animDirection))));
                                                if (((static_cast<double>((this->_swimVelocity).Length()) < 0.1) && (!this->IsTransitioning)))
                                                {
                                                    (this->Animation->IsPlaying = false);
                                                }
                                            }
                                            else
                                            {
                                                if ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Drowning))
                                                {
                                                    this->Animation->Play_s(__S(2861));
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    if ((!this->IsTransitioning))
    {
        (this->_isWalking = false);
    }
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::UpdateDamageShader() -> void {
    if ((this->_hitCount > 0.0))
    {
        (this->_sprite->SpriteShader = ((::System::fmod_((static_cast<double>(::ProjectZ::InGame::GameObjects::ObjLink::CooldownTime) - this->_hitCount), static_cast<double>((::ProjectZ::InGame::GameObjects::ObjLink::BlinkTime * 2))) < static_cast<double>(::ProjectZ::InGame::GameObjects::ObjLink::BlinkTime)) ? ::ProjectZ::InGame::Graphics::Resources::DamageSpriteShader0 : static_cast<::ProjectZ::InGame::Graphics::SpriteShader*>(nullptr)));
    }
    else
    {
        (this->_sprite->SpriteShader = static_cast<::ProjectZ::InGame::Graphics::SpriteShader*>(nullptr));
    }
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::UpdateSpriteShadow() -> void {
    if ((!::ProjectZ::InGame::Things::GameSettings::EnableShadows))
    {
        if ((static_cast<::System::Object*>(this->_spriteShadow) == static_cast<::System::Object*>(nullptr)))
        {
            (this->_spriteShadow = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow>())->__ctor_Map_GameObject_i_s(this->Map, static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(924)));
            this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_spriteShadow));
        }
    }
    else
    {
        if ((static_cast<::System::Object*>(this->_spriteShadow) != static_cast<::System::Object*>(nullptr)))
        {
            this->Map->Objects->RemoveObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_spriteShadow));
            (this->_spriteShadow = static_cast<::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow*>(nullptr));
        }
    }
    if (((static_cast<::System::Object*>(this->_spriteShadow) != static_cast<::System::Object*>(nullptr)) && (static_cast<::System::Object*>(this->_spriteShadow->Map) != static_cast<::System::Object*>(this->Map))))
    {
        if ((static_cast<::System::Object*>(this->_spriteShadow->Map) != static_cast<::System::Object*>(nullptr)))
        {
            this->_spriteShadow->Map->Objects->RemoveObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_spriteShadow));
        }
        this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_spriteShadow));
        this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_spriteShadow));
        (this->_spriteShadow->Map = this->Map);
    }
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::GetLowHPValue() -> int32_t {
    return ([&]() -> int32_t {  auto __t1 = ::ProjectZ::Game1::GameManager->MaxHearts; {  if ((__t1 >= 12)) return 12; } {  if ((__t1 >= 9)) return 8; } {  if ((__t1 >= 6)) return 4; } {  if (true) return 2; } return ::System::switch_fail<int32_t>(); }());
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::UpdateLowHealthFlag() -> void {
    (this->IsLowHealth = (::ProjectZ::Game1::GameManager->CurrentHealth <= this->GetLowHPValue()));
    if (this->IsLowHealth)
    {
        this->UpdateHeartWarningSound();
    }
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::UpdateHeartWarningSound() -> void {
    if (((!::ProjectZ::InGame::Things::GameSettings::HeartBeep) || (!this->_enableHealthBeep)))
    {
        (this->_lowHealthBeepCounter = 0.0f);
        return;
    }
    (this->_lowHealthBeepCounter += ::ProjectZ::Game1::DeltaTime);
    if ((this->_lowHealthBeepCounter > 800.0f))
    {
        (this->_lowHealthBeepCounter = 0.0f);
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(2862), true, 1.0f, 0.0f, false, 0.0f);
    }
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::CreateFieldBarrier() -> void {
    (this->FieldBarrier = ::System::Array<::ProjectZ::InGame::GameObjects::Things::ObjFieldBarrier*>::New(4));
    (this->FieldBarrier->at(0) = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjFieldBarrier>())->__ctor(this->Map, ((this->CurrentField).X - 16), ((this->CurrentField).Y - 16), ::ProjectZ::InGame::Things::Values_CollisionTypes::Field, ::Microsoft::Xna::Framework::Rectangle(0, 0, 192, 16)));
    (this->FieldBarrier->at(1) = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjFieldBarrier>())->__ctor(this->Map, ((this->CurrentField).X - 16), ((this->CurrentField).Y + 128), ::ProjectZ::InGame::Things::Values_CollisionTypes::Field, ::Microsoft::Xna::Framework::Rectangle(0, 0, 192, 16)));
    (this->FieldBarrier->at(2) = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjFieldBarrier>())->__ctor(this->Map, ((this->CurrentField).X - 16), (this->CurrentField).Y, ::ProjectZ::InGame::Things::Values_CollisionTypes::Field, ::Microsoft::Xna::Framework::Rectangle(0, 0, 16, 128)));
    (this->FieldBarrier->at(3) = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjFieldBarrier>())->__ctor(this->Map, ((this->CurrentField).X + 160), (this->CurrentField).Y, ::ProjectZ::InGame::Things::Values_CollisionTypes::Field, ::Microsoft::Xna::Framework::Rectangle(0, 0, 16, 128)));
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->FieldBarrier->at(0)));
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->FieldBarrier->at(1)));
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->FieldBarrier->at(2)));
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->FieldBarrier->at(3)));
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::UpdateFieldBarrier() -> void {
    if ((this->CurrentField == this->ContrastField))
    {
        return;
    }
    this->FieldBarrier->at(0)->SetPosition(((this->CurrentField).X - 16), ((this->CurrentField).Y - 16));
    this->FieldBarrier->at(1)->SetPosition(((this->CurrentField).X - 16), ((this->CurrentField).Y + 128));
    this->FieldBarrier->at(2)->SetPosition(((this->CurrentField).X - 16), (this->CurrentField).Y);
    this->FieldBarrier->at(3)->SetPosition(((this->CurrentField).X + 160), (this->CurrentField).Y);
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::DestroyFieldBarrier() -> void {
    if ((static_cast<::System::Object*>(this->FieldBarrier) == static_cast<::System::Object*>(nullptr)))
    {
        return;
    }
    for (::ProjectZ::InGame::GameObjects::Things::ObjFieldBarrier* fBarrier : ::System::iter(*(this->FieldBarrier)))
    {
        this->Map->Objects->RemoveObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(fBarrier));
    }
    (this->PreventReset = false);
    (this->FieldBarrier = static_cast<::System::Array<::ProjectZ::InGame::GameObjects::Things::ObjFieldBarrier*>*>(nullptr));
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::FieldTransition(::Microsoft::Xna::Framework::Rectangle field) -> bool {
    return (this->FieldChangeComplete && (field != this->CurrentField));
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::UpdateCurrentField() -> void {
    this->UpdateScrollDirection();
    (this->CurrentField = this->Map->GetField_Vector2(this->get_FieldScrollPoint()));
    if (::ProjectZ::InGame::Map::Camera::get_ClassicMode())
    {
        (this->FieldChangeComplete = false);
        if ((this->_fieldChangePending && (!::ProjectZ::InGame::Map::MapManager::Camera->get_FieldScrollActive())))
        {
            (this->FieldChangeComplete = true);
            (this->_fieldChangePending = false);
        }
        float moveDelta = ((this->EntityPosition->get_Position() - this->_lastFieldCheckPosition)).Length();
        bool teleported = (moveDelta > 16.0f);
        (this->_lastFieldCheckPosition = this->EntityPosition->get_Position());
        (this->FieldChange = (this->CurrentField != this->ContrastField));
        if (this->FieldChange)
        {
            (this->PreviousField = this->ContrastField);
            (this->_fieldChangePending = true);
            if (((((this->_fieldSyncPending || this->IsTransitioning) || teleported) || ((this->ContrastField).Width <= 0)) || (this->ContrastField == ::Microsoft::Xna::Framework::Rectangle::get_Empty())))
            {
                (this->_fieldCrossDirection = -1);
                if (((teleported && (!this->IsTransitioning)) && (!this->_fieldSyncPending)))
                {
                    (::ProjectZ::InGame::Map::Camera::SnapCameraOnce = true);
                }
            }
            else
            {
                if (((this->CurrentField).X < (this->ContrastField).X))
                {
                    (this->_fieldCrossDirection = 0);
                }
                else
                {
                    if (((this->CurrentField).Y < (this->ContrastField).Y))
                    {
                        (this->_fieldCrossDirection = 1);
                    }
                    else
                    {
                        if (((this->CurrentField).X > (this->ContrastField).X))
                        {
                            (this->_fieldCrossDirection = 2);
                        }
                        else
                        {
                            if (((this->CurrentField).Y > (this->ContrastField).Y))
                            {
                                (this->_fieldCrossDirection = 3);
                            }
                            else
                            {
                                (this->_fieldCrossDirection = -1);
                            }
                        }
                    }
                }
            }
        }
        if (::ProjectZ::InGame::Map::MapManager::Camera->get_FieldScrolling())
        {
            (this->DisableInput = true);
            (this->DisableItems = true);
        }
        if ((::Microsoft::Xna::Framework::Vector2(static_cast<float>((this->CurrentField).X), static_cast<float>((this->CurrentField).Y)) != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
        {
            if ((static_cast<::System::Object*>(this->FieldBarrier) == static_cast<::System::Object*>(nullptr)))
            {
                this->CreateFieldBarrier();
            }
            else
            {
                this->UpdateFieldBarrier();
            }
        }
        if ((this->PreventResetTimer > 0.0f))
        {
            (this->PreventResetTimer -= ::ProjectZ::Game1::DeltaTime);
            if ((this->PreventResetTimer < 0.0f))
            {
                (this->PreventReset = false);
            }
        }
    }
    else
    {
        this->DestroyFieldBarrier();
    }
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::UpdateFieldScrollPush() -> void {
    if ((!::ProjectZ::InGame::Things::GameSettings::ClassicScrolling))
    {
        (this->_fieldCrossDirection = -1);
        (this->_wasFieldScrolling = false);
        return;
    }
    if (this->PositionControlled)
    {
        (this->_fieldCrossDirection = -1);
        (this->_wasFieldScrolling = false);
        return;
    }
    bool scrolling = (::ProjectZ::InGame::Map::MapManager::Camera->get_FieldScrolling() && (this->_fieldCrossDirection >= 0));
    if ((scrolling && (!this->_wasFieldScrolling)))
    {
        (this->_fieldScrollStart = this->EntityPosition->get_Position());
        (this->_fieldScrollEnd = this->GetFieldScrollTarget());
        bool backwards = bool{};
        switch (this->_fieldCrossDirection)
        {
        case 0:
        {
            (backwards = ((this->_fieldScrollEnd).X > (this->_fieldScrollStart).X));
            break;
        }
        case 1:
        {
            (backwards = ((this->_fieldScrollEnd).Y > (this->_fieldScrollStart).Y));
            break;
        }
        case 2:
        {
            (backwards = ((this->_fieldScrollEnd).X < (this->_fieldScrollStart).X));
            break;
        }
        case 3:
        {
            (backwards = ((this->_fieldScrollEnd).Y < (this->_fieldScrollStart).Y));
            break;
        }
        default:
        {
            (backwards = true);
            break;
        }
        }
        if (backwards)
        {
            (this->_fieldCrossDirection = -1);
            (scrolling = false);
        }
    }
    if (((!scrolling) && this->_wasFieldScrolling))
    {
        (this->_fieldCrossDirection = -1);
    }
    (this->_wasFieldScrolling = scrolling);
    if ((!scrolling))
    {
        return;
    }
    float t = ::ProjectZ::InGame::Map::MapManager::Camera->get_FieldScrollProgress();
    (t = (t * t));
    ::Microsoft::Xna::Framework::Vector2 newPosition = ::Microsoft::Xna::Framework::Vector2::Lerp(this->_fieldScrollStart, this->_fieldScrollEnd, t);
    if ((this->_isRafting && (static_cast<::System::Object*>(this->_objRaft) != static_cast<::System::Object*>(nullptr))))
    {
        ::Microsoft::Xna::Framework::Vector2 delta = (newPosition - this->EntityPosition->get_Position());
        this->_objRaft->EntityPosition->Set_Vector2((this->_objRaft->EntityPosition->get_Position() + delta));
        return;
    }
    if ((this->_isFlying && (static_cast<::System::Object*>(this->_objRooster) != static_cast<::System::Object*>(nullptr))))
    {
        ::Microsoft::Xna::Framework::Vector2 delta = (newPosition - this->EntityPosition->get_Position());
        this->_objRooster->EntityPosition->Set_Vector2((this->_objRooster->EntityPosition->get_Position() + delta));
        return;
    }
    this->EntityPosition->Set_Vector2(newPosition);
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::GetFieldScrollTarget() -> ::Microsoft::Xna::Framework::Vector2 {
    ::Microsoft::Xna::Framework::Rectangle field = this->CurrentField;
    ::Microsoft::Xna::Framework::Vector2 target = this->_fieldScrollStart;
    int32_t sprLeft = 7;
    int32_t sprRight = 9;
    int32_t sprTop = 16;
    int32_t sprBottom = 0;
    switch (this->_fieldCrossDirection)
    {
    case 0:
    {
        ((target).X = static_cast<float>(((((field).X + (field).Width) - 3) - 9)));
        break;
    }
    case 1:
    {
        ((target).Y = static_cast<float>(((((field).Y + (field).Height) - 1) - 0)));
        break;
    }
    case 2:
    {
        ((target).X = static_cast<float>((((field).X + 3) + 7)));
        break;
    }
    case 3:
    {
        ((target).Y = static_cast<float>(((field).Y + 16)));
        break;
    }
    }
    return target;
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::UpdateNPCAvoidance() -> void {
    (this->_npcSwordCross = this->CheckNPCAvoidance());
    float travelDistance = 0.0f;
    if (this->_npcCrossSword)
    {
        (travelDistance = ::Microsoft::Xna::Framework::Vector2::Distance(this->_avoidanceStartPos, this->EntityPosition->get_Position()));
    }
    if (((((!this->_npcSwordCross) && this->_isHoldingSword) && this->_npcCrossSword) && ((this->_avoidanceDirection != this->Direction) || (travelDistance > 22.0f))))
    {
        (this->_npcCrossSword = false);
        this->Animation->Play_s(::System::String::Concat(__S(226), ::System::ToStr(this->Direction)));
        this->PlayWeaponAnimation(__S(226), this->Direction);
        (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Charging);
        (this->_swordChargeCounter = this->sword_charge_time);
        (this->_isHoldingSword = false);
    }
    (this->WasHoleReset = false);
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::CheckNPCAvoidance() -> bool {
    static ::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>* s_npcList = nullptr;
    if (!s_npcList) {
        s_npcList = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
        ::System::gc::pin(s_npcList);
    }
    s_npcList->Clear();
    this->Map->Objects->GetComponentList(s_npcList, static_cast<int32_t>((this->SwordDamageBox).X), static_cast<int32_t>((this->SwordDamageBox).Y), static_cast<int32_t>((this->SwordDamageBox).Width), static_cast<int32_t>((this->SwordDamageBox).Height), ::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Mask);
    for (::ProjectZ::InGame::GameObjects::Base::GameObject* npc : ::System::iter(*(s_npcList)))
    {
        if (npc->get_IsActive())
        {
            ::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent* collisionObject = dynamic_cast<::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent*>(npc->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index));
            ::ProjectZ::InGame::GameObjects::Base::Components::BodyCollisionComponent* collisionBody = dynamic_cast<::ProjectZ::InGame::GameObjects::Base::Components::BodyCollisionComponent*>(npc->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index));
            if (((((static_cast<::System::Object*>(collisionObject) != static_cast<::System::Object*>(nullptr)) && (static_cast<::System::Object*>(collisionBody) != static_cast<::System::Object*>(nullptr))) && collisionBody->IsActive) && ((collisionObject->CollisionType & ::ProjectZ::InGame::Things::Values_CollisionTypes::NPC) != static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(0))))
            {
                ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* bodyObject = dynamic_cast<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent*>(npc->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index));
                if (((static_cast<::System::Object*>(bodyObject) != static_cast<::System::Object*>(nullptr)) && (this->SwordDamageBox).Intersects(bodyObject->BodyBox->Box)))
                {
                    return true;
                }
            }
        }
    }
    return false;
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::StartBedTransition() -> void {
    (this->_startBedTransition = true);
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::UpdateBedTransition() -> void {
    if ((this->_startBedTransition && (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle)))
    {
        (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::BedTransition);
        (this->_startBedTransition = false);
        this->Animation->Play_s(__S(1426));
    }
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::UpdateInstrumentSequence() -> void {
    if ((((static_cast<::System::Object*>(this->ShowItem) != static_cast<::System::Object*>(nullptr)) && this->ShowItem->Name->StartsWith(__S(113))) || this->IsShowingInstrument()))
    {
        (::ProjectZ::Game1::GameManager->InGameOverlay->DisableInventoryToggle = true);
    }
    if ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::ShowInstrumentPart0))
    {
        if (((this->_instrumentPickupTime + 7500.0) < ::ProjectZ::Game1::TotalGameTime))
        {
            ::ProjectZ::Game1::AudioManager->SetMusic(this->_instrumentMusicIndex->at(this->_instrumentIndex), 2, true);
            ::ProjectZ::Game1::AudioManager->PlayMusic(true);
            ::ProjectZ::Game1::AudioManager->SetMusicStopTime(8.0f);
            (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::ShowInstrumentPart1);
        }
    }
    else
    {
        if ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::ShowInstrumentPart1))
        {
            (this->_instrumentCounter += ::ProjectZ::Game1::DeltaTime);
            if ((this->_instrumentCounter > 3500.0f))
            {
                (this->_drawInstrumentEffect = true);
                ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(2863), false, 1.0f, 0.0f, false, 0.0f);
            }
            if ((this->_instrumentCounter > 8000.0f))
            {
                ::ProjectZ::Game1::AudioManager->SetMusic(-1, 0, true);
                ::ProjectZ::Game1::AudioManager->SetMusic(-1, 2, true);
                ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(2864), true, 1.0f, 0.0f, false, 0.0f);
                (this->_instrumentCounter = 0.0f);
                (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::ShowInstrumentPart2);
            }
        }
        else
        {
            if ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::ShowInstrumentPart2))
            {
                ::ProjectZ::Game1::AudioManager->StopMusic_b(true);
                (this->_instrumentCounter += ::ProjectZ::Game1::DeltaTime);
                ::ProjectZ::InGame::GameSystems::MapTransitionSystem* transitionSystem = ::System::cast<::ProjectZ::InGame::GameSystems::MapTransitionSystem>(::ProjectZ::Game1::GameManager->GameSystems->get_Item(::System::TypeOf<::ProjectZ::InGame::GameSystems::MapTransitionSystem>()));
                transitionSystem->ResetTransition();
                transitionSystem->SetColorMode(::Microsoft::Xna::Framework::Color::get_White(), ::Microsoft::Xna::Framework::MathHelper::Clamp((this->_instrumentCounter / 500.0f), 0.0f, 1.0f), true);
                if ((this->_instrumentCounter > 2500.0f))
                {
                    (this->Direction = 3);
                    this->UpdateAnimation();
                    (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::ShowInstrumentPart3);
                    (this->ShowItem = static_cast<::ProjectZ::InGame::Things::GameItem*>(nullptr));
                    (this->_drawInstrumentEffect = false);
                    ::ProjectZ::Game1::GameManager->StartDialogPath(::System::String::Concat({__S(113), ::System::ToStr(this->_instrumentIndex), __S(2865)}));
                }
            }
            else
            {
                if ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::ShowInstrumentPart3))
                {
                    (this->MapTransitionStart = ::System::Nullable<::Microsoft::Xna::Framework::Vector2>((::Microsoft::Xna::Framework::Vector2)(this->EntityPosition->get_Position())));
                    (this->MapTransitionEnd = this->MapTransitionStart);
                    (this->TransitionOutWalking = false);
                    this->EndPickup();
                    ::System::cast<::ProjectZ::InGame::GameSystems::MapTransitionSystem>(::ProjectZ::Game1::GameManager->GameSystems->get_Item(::System::TypeOf<::ProjectZ::InGame::GameSystems::MapTransitionSystem>()))->AppendMapChange_s_s_b_b_Color_b(__S(2663), ::System::String::Concat({__S(1560), ::System::ToStr((this->_instrumentIndex + 1)), __S(2606)}), false, true, ::Microsoft::Xna::Framework::Color::get_White(), true);
                    ::System::String* openDoor = ::System::String::Concat({__S(1560), ::System::ToStr((this->_instrumentIndex + 1)), __S(2866)});
                    ::ProjectZ::Game1::GameManager->SaveManager->SetString(openDoor, __S(73));
                }
            }
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::UpdateSavePosition() -> void {
    ::Microsoft::Xna::Framework::Vector2 bodyCenter = (this->_body->BodyBox->Box).get_Center();
    ::Microsoft::Xna::Framework::Vector3 newResetPosition = this->_holeResetPosition;
    ::Microsoft::Xna::Framework::Point currentTilePosition = ::Microsoft::Xna::Framework::Point(((static_cast<int32_t>((bodyCenter).X) - (this->Map->MapOffsetX * 16)) / 160), ((static_cast<int32_t>((bodyCenter).Y) - (this->Map->MapOffsetY * 16)) / 128));
    ::Microsoft::Xna::Framework::Point tileDiff = (currentTilePosition - this->_lastTilePosition);
    (this->_lastTilePosition = currentTilePosition);
    if ((tileDiff != ::Microsoft::Xna::Framework::Point::get_Zero()))
    {
        int32_t tileSize = 16;
        (this->_altHoleResetPosition = ::Microsoft::Xna::Framework::Vector3::get_Zero());
        ((newResetPosition).X = (((tileDiff).X == 0) ? this->EntityPosition->get_X() : static_cast<float>((static_cast<int32_t>((((bodyCenter).X / static_cast<float>(tileSize)) + static_cast<float>((((tileDiff).X > 0) ? 0 : 1)))) * tileSize))));
        ((newResetPosition).Y = (((tileDiff).Y == 0) ? this->EntityPosition->get_Y() : static_cast<float>((static_cast<int32_t>((((bodyCenter).Y / static_cast<float>(tileSize)) + static_cast<float>((((tileDiff).Y > 0) ? 0 : 1)))) * tileSize))));
        if (((tileDiff).X > 0))
        {
            ((newResetPosition).X += 8.0f);
        }
        if (((tileDiff).X < 0))
        {
            ((newResetPosition).X -= 8.0f);
        }
        if (((tileDiff).Y > 0))
        {
            ((newResetPosition).Y += 16.0f);
        }
        if (((tileDiff).Y < 0))
        {
            ((newResetPosition).Y -= 2.0f);
        }
        ((newResetPosition).Z = (this->_body->IsGrounded ? this->EntityPosition->Z : this->_jumpStartZPos));
        ((newResetPosition).Z = (this->_isFlying ? this->_flyStartZPos : (newResetPosition).Z));
        ::ProjectZ::Base::Box bodyBox = ::ProjectZ::Base::Box(((newResetPosition).X + this->_body->BodyBox->OffsetX), ((newResetPosition).Y + this->_body->BodyBox->OffsetY), 0.0f, this->_body->get_Width(), this->_body->get_Height(), 8.0f);
        ::ProjectZ::Base::Box outBox = ::ProjectZ::Base::Box::Empty;
        if ((!this->Map->Objects->Collision_Box_Box_CollisionTypes_i_i_BoxR(bodyBox, ::ProjectZ::Base::Box::Empty, ::ProjectZ::InGame::Things::Values_CollisionTypes::Hole, 0, 0, outBox)))
        {
            (this->_holeResetPosition = newResetPosition);
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::UpdateFallingIntoHole() -> void {
    if (this->_isFallingIntoHole)
    {
        (this->_holeFallCounter -= ::ProjectZ::Game1::DeltaTime);
        if ((this->_holeFallCounter <= 0.0f))
        {
            (this->_isFallingIntoHole = false);
            if (!::System::String::op_Equality(this->HoleResetRoom, static_cast<::System::String*>(nullptr)))
            {
                ::System::cast<::ProjectZ::InGame::GameSystems::MapTransitionSystem>(::ProjectZ::Game1::GameManager->GameSystems->get_Item(::System::TypeOf<::ProjectZ::InGame::GameSystems::MapTransitionSystem>()))->AppendMapChange_s_s(this->HoleResetRoom, this->HoleResetEntryId);
            }
            else
            {
                if ((this->HoleTeleporterId >= 0))
                {
                    (this->_holeTeleportCounter = 0.0);
                    (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::TeleporterUpWait);
                }
            }
        }
    }
    (this->HoleTeleporterId = -1);
    if (((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Falling) && (!this->Animation->IsPlaying)))
    {
        this->OnHoleReset();
    }
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::SetHoleResetPosition_Vector3(::Microsoft::Xna::Framework::Vector3 position) -> void {
    (this->_holeResetPosition = position);
    ::Microsoft::Xna::Framework::Point offset = ((static_cast<::System::Object*>(this->Map) != static_cast<::System::Object*>(nullptr)) ? ::Microsoft::Xna::Framework::Point(this->Map->MapOffsetX, this->Map->MapOffsetY) : ::Microsoft::Xna::Framework::Point::get_Zero());
    (this->_lastTilePosition = ::Microsoft::Xna::Framework::Point(((static_cast<int32_t>((position).X) - ((offset).X * 16)) / 160), ((static_cast<int32_t>((position).Y) - ((offset).Y * 16)) / 128)));
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::SetHoleResetPosition_Vector3_i(::Microsoft::Xna::Framework::Vector3 position, int32_t direction) -> void {
    float positionZ = (this->_body->IsGrounded ? (position).Z : this->_jumpStartZPos);
    (this->_altHoleResetPosition = ([&]() -> ::Microsoft::Xna::Framework::Vector3 {  auto __t1 = direction; {  if ((__t1 == 0)) return ::Microsoft::Xna::Framework::Vector3(((position).X + ::System::MathF::Ceiling((this->_body->get_Width() / 2.0f))), (((position).Y + 8.0f) + ::System::MathF::Ceiling((this->_body->get_Height() / 2.0f))), positionZ); } {  if ((__t1 == 1)) return ::Microsoft::Xna::Framework::Vector3(((position).X + 8.0f), (((position).Y + this->_body->get_Height()) + 1.0f), positionZ); } {  if ((__t1 == 2)) return ::Microsoft::Xna::Framework::Vector3((((position).X + 16.0f) - ::System::MathF::Ceiling((this->_body->get_Width() / 2.0f))), (((position).Y + 8.0f) + ::System::MathF::Ceiling((this->_body->get_Height() / 2.0f))), positionZ); } {  if ((__t1 == 3)) return ::Microsoft::Xna::Framework::Vector3(((position).X + 8.0f), ((position).Y + 16.0f), positionZ); } {  if (true) return ::Microsoft::Xna::Framework::Vector3::get_Zero(); } return ::System::switch_fail<::Microsoft::Xna::Framework::Vector3>(); }()));
    (this->_drownResetPosition = ::Microsoft::Xna::Framework::Vector2((this->_altHoleResetPosition).X, (this->_altHoleResetPosition).Y));
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::OnHolePull(::Microsoft::Xna::Framework::Vector2 direction, float percentage) -> void {
    if ((percentage >= 0.55f))
    {
        (this->_canJump = false);
    }
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::OnHoleAbsorb() -> void {
    if ((((((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Falling) || (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::TeleporterUpWait)) || (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::TeleporterUp)) || (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::PickingUp)) || (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Dying)))
    {
        return;
    }
    (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Falling);
    (this->HoleFalling = true);
    this->FreeTrappedPlayer();
    this->ReleaseCarriedObject();
    (this->_railJump = false);
    (this->_isFallingIntoHole = true);
    (this->_holeFallCounter = 350.0f);
    this->Animation->Play_s(__S(1183));
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(2867), true, 1.0f, 0.0f, false, 0.0f);
    this->FailDamageAchievements(true);
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::OnHoleReset() -> void {
    if (!::System::String::op_Equality(this->HoleResetRoom, static_cast<::System::String*>(nullptr)))
    {
        return;
    }
    (this->_isFallingIntoHole = false);
    (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle);
    (this->CanWalk = true);
    (this->_hitCount = static_cast<double>(::ProjectZ::InGame::GameObjects::ObjLink::CooldownTime));
    ::ProjectZ::Game1::GameManager->InflictDamage(2);
    this->MoveToHoleResetPosition();
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::MoveToHoleResetPosition() -> void {
    ::Microsoft::Xna::Framework::Vector3 resetPosition = this->_holeResetPosition;
    (this->WasHoleReset = true);
    this->EntityPosition->Set_Vector3(resetPosition);
    ::ProjectZ::Base::Box cBox = ::ProjectZ::Base::Box::Empty;
    if (((this->_altHoleResetPosition != ::Microsoft::Xna::Framework::Vector3::get_Zero()) && this->Map->Objects->Collision_Box_Box_CollisionTypes_i_i_BoxR(this->_body->BodyBox->Box, ::ProjectZ::Base::Box::Empty, this->_body->CollisionTypes, 0, 0, cBox)))
    {
        (resetPosition = this->_altHoleResetPosition);
        this->EntityPosition->Set_Vector3(resetPosition);
    }
    (this->HoleFalling = false);
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::StartRaftRiding(::ProjectZ::InGame::GameObjects::Things::ObjRaft* objRaft) -> void {
    if (this->IsFlying())
    {
        this->ReleaseCarriedObject();
    }
    if ((!this->IsJumpingState()))
    {
        (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Rafting);
    }
    (this->_isRafting = true);
    (this->_objRaft = objRaft);
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::UpdateRafting() -> void {
    if ((this->_isRafting && (((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Rafting) || (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Charging)) || (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::ChargeBlocking))))
    {
        ::Microsoft::Xna::Framework::Vector2 moveVelocity = ::ProjectZ::InGame::Controls::ControlHandler::GetMoveVector2();
        float moveVelocityLength = (moveVelocity).Length();
        if ((moveVelocityLength > 1.0f))
        {
            (moveVelocity).Normalize();
        }
        if ((moveVelocityLength > 0.0f))
        {
            (this->_isWalking = true);
            this->_objRaft->TargetVelocity((moveVelocity * 0.5f));
            if (((this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Charging) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::ChargeBlocking)))
            {
                int32_t vectorDirection = this->ToDirection(moveVelocity);
                (this->Direction = vectorDirection);
            }
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::RaftJump(::Microsoft::Xna::Framework::Vector2 targetPosition) -> void {
    if ((!this->_isRafting))
    {
        return;
    }
    if (this->IsJumpingState())
    {
        return;
    }
    (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Jumping);
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(2868), true, 1.0f, 0.0f, false, 0.0f);
    (this->Direction = 3);
    this->Animation->Play_s(::System::String::Concat(__S(2492), ::System::ToStr(this->Direction)));
    if ((static_cast<::System::Object*>(this->_objRaft) != static_cast<::System::Object*>(nullptr)))
    {
        this->_objRaft->Jump(targetPosition, 100);
    }
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::StopRaft() -> void {
    if (this->_isRafting)
    {
        (this->_objRaft->Body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
        (this->_objRaft->Body->AdditionalMovementVT = ::Microsoft::Xna::Framework::Vector2::get_Zero());
        (this->_objRaft->Body->LastAdditionalMovementVT = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    }
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::ExitRaft() -> void {
    (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle);
    (this->_isRafting = false);
    (this->_objRaft = static_cast<::ProjectZ::InGame::GameObjects::Things::ObjRaft*>(nullptr));
    this->EntityPosition->Set_Vector2(::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() - 1.0f)));
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::UpdateItem() -> void {
    if ((!::ProjectZ::InGame::Map::MapManager::Camera->get_FieldScrolling()))
    {
        bool swordSpinning = ::System::nullable_eq(([&]() -> ::System::Nullable<bool> { auto __t1 = this->AnimatorWeapons->AnimationID; return __t1 != nullptr ? (::System::Nullable<bool>)::System::Nullable<bool>(__t1->StartsWith(__S(2363))) : ::System::Nullable<bool>{}; }()), ::System::Nullable<bool>((bool)(true)));
        bool spinIsPlaying = this->AnimatorWeapons->IsPlaying;
        (this->_isSwordSpinning = (swordSpinning && spinIsPlaying));
        if ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Blocking))
        {
            this->ReturnToIdle();
        }
        else
        {
            (this->_wasBlocking = false);
        }
        if (((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Grabbing) || (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Pulling)))
        {
            this->ReturnToIdle();
        }
        (this->_isPulling = false);
        (this->_isHoldingSword = false);
        (this->_bootsHolding = false);
        (this->_bootsButtonHeld = false);
    }
    if ((!this->_isLocked))
    {
        if (((((((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle) || (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Pushing)) || (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Swimming)) || (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::CarryingItem)) && ::ProjectZ::InGame::Controls::ControlHandler::ButtonPressed(::ProjectZ::InGame::Controls::ControlHandler::ConfirmButton, false)) && this->InteractWithObject()))
        {
            ::ProjectZ::Base::InputHandler::ResetInputState();
            return;
        }
        if (((this->_isTrapped && (!this->_trappedDisableItems)) && (((::ProjectZ::InGame::Controls::ControlHandler::ButtonPressed(::ProjectZ::InGame::Controls::CButtons::A, false) || ::ProjectZ::InGame::Controls::ControlHandler::ButtonPressed(::ProjectZ::InGame::Controls::CButtons::B, false)) || ::ProjectZ::InGame::Controls::ControlHandler::ButtonPressed(::ProjectZ::InGame::Controls::CButtons::X, false)) || ::ProjectZ::InGame::Controls::ControlHandler::ButtonPressed(::ProjectZ::InGame::Controls::CButtons::Y, false))))
        {
            (this->_trapInteractionCount--);
            if ((this->_trapInteractionCount <= 0))
            {
                this->FreeTrappedPlayer();
            }
        }
        if (((!this->DisableItems) && ((!this->_isTrapped) || (!this->_trappedDisableItems))))
        {
            if ((this->Direction < 0))
            {
                (this->Direction = 0);
            }
            {
                int32_t i = 0;
                for (; (i < ::ProjectZ::InGame::Things::Values::HandItemSlots); (i++))
                {
                    if (((static_cast<::System::Object*>(::ProjectZ::Game1::GameManager->Equipment->at(i)) != static_cast<::System::Object*>(nullptr)) && ::ProjectZ::InGame::Controls::ControlHandler::ButtonPressed(static_cast<::ProjectZ::InGame::Controls::CButtons>((16.0 * ::System::Math::Pow(2.0, static_cast<double>(i)))), false)))
                    {
                        this->UseItem(::ProjectZ::Game1::GameManager->Equipment->at(i));
                    }
                    if (((static_cast<::System::Object*>(::ProjectZ::Game1::GameManager->Equipment->at(i)) != static_cast<::System::Object*>(nullptr)) && ::ProjectZ::InGame::Controls::ControlHandler::ButtonDown(static_cast<::ProjectZ::InGame::Controls::CButtons>((16.0 * ::System::Math::Pow(2.0, static_cast<double>(i)))))))
                    {
                        this->HoldItem(::ProjectZ::Game1::GameManager->Equipment->at(i));
                    }
                    if (((static_cast<::System::Object*>(::ProjectZ::Game1::GameManager->Equipment->at(i)) != static_cast<::System::Object*>(nullptr)) && ::ProjectZ::InGame::Controls::ControlHandler::ButtonReleased(static_cast<::ProjectZ::InGame::Controls::CButtons>((16.0 * ::System::Math::Pow(2.0, static_cast<double>(i)))))))
                    {
                        this->ReleaseItem(::ProjectZ::Game1::GameManager->Equipment->at(i));
                    }
                }
            }
        }
        if (this->_instantPickup)
        {
            this->HoldBracelet();
        }
    }
    this->UpdatePegasusBoots();
    if ((this->IsBlockingState() || (this->_bootsRunning && this->CarryShield)))
    {
        this->UpdateShieldPush();
    }
    if ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::PreCarrying))
    {
        (this->_preCarryCounter += ::ProjectZ::Game1::DeltaTime);
        if ((this->_preCarryCounter > 100.0f))
        {
            this->Animation->Play_s(::System::String::Concat(__S(2857), ::System::ToStr(this->Direction)));
        }
        this->UpdatePositionCarriedObject(this->EntityPosition);
    }
    if ((this->IsAttackingState() && (!this->Animation->IsPlaying)))
    {
        (this->_isSwordSpinAttack = false);
        if (this->_isSwordSpinning)
        {
            ::Microsoft::Xna::Framework::Vector2 vecMoved = ::ProjectZ::InGame::Controls::ControlHandler::GetMoveVector2();
            (this->Direction = this->ToDirection(vecMoved));
        }
        if ((((!this->_isHoldingSword) || this->_swordPoked) || this->_stopCharging))
        {
            this->ReturnToIdle();
        }
        else
        {
            (this->CurrentState = ([&]() -> ::ProjectZ::InGame::GameObjects::ObjLink_State {  auto __t2 = this->CurrentState; {  if ((__t2 == ::ProjectZ::InGame::GameObjects::ObjLink_State::Blocking)) return ::ProjectZ::InGame::GameObjects::ObjLink_State::ChargeBlocking; } {  if ((__t2 == ::ProjectZ::InGame::GameObjects::ObjLink_State::AttackBlocking)) return ::ProjectZ::InGame::GameObjects::ObjLink_State::ChargeBlocking; } {  if ((__t2 == ::ProjectZ::InGame::GameObjects::ObjLink_State::Jumping)) return ::ProjectZ::InGame::GameObjects::ObjLink_State::ChargeJumping; } {  if ((__t2 == ::ProjectZ::InGame::GameObjects::ObjLink_State::AttackJumping)) return ::ProjectZ::InGame::GameObjects::ObjLink_State::ChargeJumping; } {  if ((__t2 == ::ProjectZ::InGame::GameObjects::ObjLink_State::AttackSwimming)) return ::ProjectZ::InGame::GameObjects::ObjLink_State::ChargeSwimming; } {  if (true) return ::ProjectZ::InGame::GameObjects::ObjLink_State::Charging; } return ::System::switch_fail<::ProjectZ::InGame::GameObjects::ObjLink_State>(); }()));
            this->PlayWeaponAnimation(__S(226), this->Direction);
            (this->_swordPokeCounter = this->_swordPokeTime);
        }
    }
    if (this->IsChargingState())
    {
        this->UpdateCharging();
    }
    if (((this->IsAttackingState() || (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::SwordShow1)) || (this->_bootsRunning && this->CarrySword)))
    {
        this->UpdateAttacking();
    }
    if ((((!this->IsShowingInstrument()) && (!this->IsShowingCloak())) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::SwordShowLv2)))
    {
        this->UpdatePickup();
    }
    if (((!this->Animation->IsPlaying) && ((((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Powdering) || (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Bombing)) || (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::MagicRod)) || (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Throwing))))
    {
        this->ReturnToIdle();
    }
    this->UpdateHookshot();
    if ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Digging))
    {
        this->UpdateDigging();
    }
    (this->_wasPulling = this->_isPulling);
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::InteractWithObject() -> bool {
    int32_t boxSize = 6;
    ::ProjectZ::Base::Box interactionBox = ::ProjectZ::Base::Box(((this->EntityPosition->get_X() + ((this->_walkDirection->at(this->Direction)).X * (((this->get_BodyRectangle()).Width / 2.0f) + static_cast<float>((boxSize / 2))))) - static_cast<float>((boxSize / 2))), ((((this->get_BodyRectangle()).get_Center()).Y + ((this->_walkDirection->at(this->Direction)).Y * (((this->get_BodyRectangle()).Height / 2.0f) + static_cast<float>((boxSize / 2))))) - static_cast<float>((boxSize / 2))), 0.0f, static_cast<float>(boxSize), static_cast<float>(boxSize), 16.0f);
    return this->Map->Objects->InteractWithObject(interactionBox);
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::UseItem(::ProjectZ::InGame::Things::GameItemCollected* item) -> void {
    ::System::Delegate<void()>* useItem = ([&]() -> ::System::Delegate<void()>* {  auto __t1 = item->Name; {  if (::System::String::op_Equality(__t1, __S(406))) return ([&]() { auto __t2 = this; return ::System::Delegate<void()>::Method((intptr_t)2276, __t2, [__t2]() -> void { __t2->UseSword(); }); }()); } {  if (::System::String::op_Equality(__t1, __S(407))) return ([&]() { auto __t3 = this; return ::System::Delegate<void()>::Method((intptr_t)2276, __t3, [__t3]() -> void { __t3->UseSword(); }); }()); } {  if (::System::String::op_Equality(__t1, __S(408))) return ([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)2277, __t4, [__t4]() -> void { __t4->UseFeather(); }); }()); } {  if (::System::String::op_Equality(__t1, __S(437))) return ([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)2278, __t5, [__t5]() -> void { __t5->UseToadstool(); }); }()); } {  if (::System::String::op_Equality(__t1, __S(83))) return ([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)2279, __t6, [__t6]() -> void { __t6->UsePowder(); }); }()); } {  if (::System::String::op_Equality(__t1, __S(85))) return ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->UseBomb(false);
            return;
        }); } {  if (::System::String::op_Equality(__t1, __S(79))) return ([&]() { auto __t7 = this; return ::System::Delegate<void()>::Method((intptr_t)2280, __t7, [__t7]() -> void { __t7->UseArrow(); }); }()); } {  if (::System::String::op_Equality(__t1, __S(412))) return ([&]() { auto __t8 = this; return ::System::Delegate<void()>::Method((intptr_t)2281, __t8, [__t8]() -> void { __t8->UseShovel(); }); }()); } {  if (::System::String::op_Equality(__t1, __S(409))) return ([&]() { auto __t9 = this; return ::System::Delegate<void()>::Method((intptr_t)2282, __t9, [__t9]() -> void { __t9->UseBracelet(); }); }()); } {  if (::System::String::op_Equality(__t1, __S(410))) return ([&]() { auto __t10 = this; return ::System::Delegate<void()>::Method((intptr_t)2282, __t10, [__t10]() -> void { __t10->UseBracelet(); }); }()); } {  if (::System::String::op_Equality(__t1, __S(414))) return ([&]() { auto __t11 = this; return ::System::Delegate<void()>::Method((intptr_t)2283, __t11, [__t11]() -> void { __t11->UseHookshot(); }); }()); } {  if (::System::String::op_Equality(__t1, __S(415))) return ([&]() { auto __t12 = this; return ::System::Delegate<void()>::Method((intptr_t)2284, __t12, [__t12]() -> void { __t12->UseBoomerang(); }); }()); } {  if (::System::String::op_Equality(__t1, __S(413))) return ([&]() { auto __t13 = this; return ::System::Delegate<void()>::Method((intptr_t)2285, __t13, [__t13]() -> void { __t13->UseMagicRod(); }); }()); } {  if (::System::String::op_Equality(__t1, __S(111))) return ([&]() { auto __t14 = this; return ::System::Delegate<void()>::Method((intptr_t)2286, __t14, [__t14]() -> void { __t14->UseOcarina(); }); }()); } {  if (::System::String::op_Equality(__t1, __S(411))) return ([&]() { auto __t15 = this; return ::System::Delegate<void()>::Method((intptr_t)2287, __t15, [__t15]() -> void { __t15->UsePegasusBoots(); }); }()); } {  if (true) return static_cast<::System::Delegate<void()>*>(nullptr); } return ::System::switch_fail<::System::Delegate<void()>*>(); }());
    { auto __t16 = useItem; if (__t16 != nullptr) { __t16->Invoke(); } };
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::HoldItem(::ProjectZ::InGame::Things::GameItemCollected* item) -> void {
    ::System::Delegate<void()>* holdItem = ([&]() -> ::System::Delegate<void()>* {  auto __t1 = item->Name; {  if (::System::String::op_Equality(__t1, __S(406))) return ([&]() { auto __t2 = this; return ::System::Delegate<void()>::Method((intptr_t)2288, __t2, [__t2]() -> void { __t2->HoldSword(); }); }()); } {  if (::System::String::op_Equality(__t1, __S(407))) return ([&]() { auto __t3 = this; return ::System::Delegate<void()>::Method((intptr_t)2288, __t3, [__t3]() -> void { __t3->HoldSword(); }); }()); } {  if (::System::String::op_Equality(__t1, __S(408))) return ([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)2289, __t4, [__t4]() -> void { __t4->HoldFeather(); }); }()); } {  if (::System::String::op_Equality(__t1, __S(80))) return ([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)2290, __t5, [__t5]() -> void { __t5->HoldShield(); }); }()); } {  if (::System::String::op_Equality(__t1, __S(81))) return ([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)2290, __t6, [__t6]() -> void { __t6->HoldShield(); }); }()); } {  if (::System::String::op_Equality(__t1, __S(409))) return ([&]() { auto __t7 = this; return ::System::Delegate<void()>::Method((intptr_t)2291, __t7, [__t7]() -> void { __t7->HoldBracelet(); }); }()); } {  if (::System::String::op_Equality(__t1, __S(410))) return ([&]() { auto __t8 = this; return ::System::Delegate<void()>::Method((intptr_t)2291, __t8, [__t8]() -> void { __t8->HoldBracelet(); }); }()); } {  if (::System::String::op_Equality(__t1, __S(411))) return ([&]() { auto __t9 = this; return ::System::Delegate<void()>::Method((intptr_t)2292, __t9, [__t9]() -> void { __t9->HoldPegasusBoots(); }); }()); } {  if (true) return static_cast<::System::Delegate<void()>*>(nullptr); } return ::System::switch_fail<::System::Delegate<void()>*>(); }());
    { auto __t10 = holdItem; if (__t10 != nullptr) { __t10->Invoke(); } };
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::ReleaseItem(::ProjectZ::InGame::Things::GameItemCollected* item) -> void {
    ::System::Delegate<void()>* releaseItem = ([&]() -> ::System::Delegate<void()>* {  auto __t1 = item->Name; {  if (::System::String::op_Equality(__t1, __S(80))) return ([&]() { auto __t2 = this; return ::System::Delegate<void()>::Method((intptr_t)2293, __t2, [__t2]() -> void { __t2->ReleaseShield(); }); }()); } {  if (::System::String::op_Equality(__t1, __S(81))) return ([&]() { auto __t3 = this; return ::System::Delegate<void()>::Method((intptr_t)2293, __t3, [__t3]() -> void { __t3->ReleaseShield(); }); }()); } {  if (::System::String::op_Equality(__t1, __S(408))) return ([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)2294, __t4, [__t4]() -> void { __t4->ReleaseFeather(); }); }()); } {  if (::System::String::op_Equality(__t1, __S(409))) return ([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)2295, __t5, [__t5]() -> void { __t5->ReleaseBracelet(); }); }()); } {  if (::System::String::op_Equality(__t1, __S(410))) return ([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)2295, __t6, [__t6]() -> void { __t6->ReleaseBracelet(); }); }()); } {  if (true) return static_cast<::System::Delegate<void()>*>(nullptr); } return ::System::switch_fail<::System::Delegate<void()>*>(); }());
    { auto __t7 = releaseItem; if (__t7 != nullptr) { __t7->Invoke(); } };
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::PickUpItem(::ProjectZ::InGame::Things::GameItemCollected* itemCollected, bool showItem, bool showDialog, bool playSound) -> void {
    if ((static_cast<::System::Object*>(itemCollected) == static_cast<::System::Object*>(nullptr)))
    {
        return;
    }
    if (this->_isRafting)
    {
        if (::System::String::op_Equality(itemCollected->Name, __S(519)))
        {
            this->_objRaft->TrackRupees(10);
        }
    }
    ::ProjectZ::InGame::Things::GameItem* item = ::ProjectZ::Game1::GameManager->ItemManager->get_Item(itemCollected->Name);
    ::ProjectZ::InGame::Things::GameItem* baseItem = ::ProjectZ::Game1::GameManager->ItemManager->get_Item(item->Name);
    (this->_savedPreItemPickup = true);
    if ((!::System::String::op_Equality(item->PickUpDialog, static_cast<::System::String*>(nullptr)) && (!::ProjectZ::Game1::GameManager->SaveManager->get_HistoryEnabled())))
    {
        ::ProjectZ::InGame::SaveLoad::SaveGameSaveLoad::FillSaveState_GameManager(::ProjectZ::Game1::GameManager);
        ::ProjectZ::Game1::GameManager->SaveManager->EnableHistory();
    }
    (this->_showItem = false);
    (this->_pickingUpInstrument = false);
    (this->_pickingUpSword = false);
    (this->_pickingUpAnglerKey = false);
    int32_t equipmentPosition = 0;
    if (::System::String::op_Equality(item->Name, __S(406)))
    {
        (this->_pickingUpSword = true);
        ::ProjectZ::Game1::AudioManager->SetMusic(14, 2, true);
        this->FreezeAnimations(true);
    }
    else
    {
        if (::System::String::op_Equality(item->Name, __S(407)))
        {
            (equipmentPosition = ::ProjectZ::Game1::GameManager->GetEquipmentSlot(__S(406)));
            ::ProjectZ::Game1::GameManager->RemoveItem(__S(406), 99);
            ::ProjectZ::Game1::GameManager->CollectItem(itemCollected, equipmentPosition, true, false);
            ::ProjectZ::Game1::AudioManager->SetMusic(14, 2, true);
        }
        else
        {
            if (::System::String::op_Equality(item->Name, __S(526)))
            {
                (this->_pickingUpAnglerKey = true);
            }
            else
            {
                if (::System::String::op_Equality(baseItem->Name, __S(80)))
                {
                    ::ProjectZ::InGame::Things::GameItemCollected* mirrorShield = ::ProjectZ::Game1::GameManager->GetItem(__S(81));
                    if ((static_cast<::System::Object*>(mirrorShield) != static_cast<::System::Object*>(nullptr)))
                    {
                        if ((!::ProjectZ::Game1::GameManager->SaveManager->ContainsValue(__S(2869))))
                        {
                            ::ProjectZ::Game1::GameManager->SaveManager->SetString(__S(2869), __S(73));
                        }
                        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(item->SoundEffectName, true, 1.0f, 0.0f, item->TurnDownMusic, 0.0f);
                        return;
                    }
                }
                else
                {
                    if (::System::String::op_Equality(item->Name, __S(81)))
                    {
                        (equipmentPosition = ::ProjectZ::Game1::GameManager->GetEquipmentSlot(__S(80)));
                        ::ProjectZ::Game1::GameManager->RemoveItem(__S(80), 99);
                        ::ProjectZ::Game1::GameManager->CollectItem(itemCollected, equipmentPosition, true, false);
                    }
                    else
                    {
                        if (::System::String::op_Equality(itemCollected->Name, __S(410)))
                        {
                            (equipmentPosition = ::ProjectZ::Game1::GameManager->GetEquipmentSlot(__S(409)));
                            ::ProjectZ::Game1::GameManager->RemoveItem(__S(409), 99);
                            ::ProjectZ::Game1::GameManager->CollectItem(itemCollected, equipmentPosition, true, false);
                        }
                        else
                        {
                            if (::System::String::op_Equality(itemCollected->Name, __S(119)))
                            {
                                ::ProjectZ::InGame::Things::GameItemCollected* heart = ::ProjectZ::Game1::GameManager->GetItem(__S(119));
                                if ((::System::nullable_eq(([&]() -> ::System::Nullable<int32_t> { auto __t1 = heart; return __t1 != nullptr ? (::System::Nullable<int32_t>)::System::Nullable<int32_t>(__t1->Count) : ::System::Nullable<int32_t>{}; }()), ::System::Nullable<int32_t>((int32_t)(3))) && (!::ProjectZ::InGame::Things::GameSettings::NoHelperText)))
                                {
                                    (this->_additionalPickupDialog = __S(2870));
                                }
                            }
                            else
                            {
                                if (::System::String::op_Equality(itemCollected->Name, __S(438)))
                                {
                                    ::ProjectZ::Game1::AudioManager->SetMusic(36, 2, true);
                                }
                                else
                                {
                                    if (::System::String::op_Equality(itemCollected->Name, __S(484)))
                                    {
                                        ::System::String* currentShellPresents = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s_s(__S(2347), __S(7));
                                        int32_t shellPresents{};
                                        if (::System::Prim<int32_t>::TryParse(currentShellPresents, shellPresents))
                                        {
                                            (shellPresents++);
                                            ::ProjectZ::Game1::GameManager->SaveManager->SetString(__S(2347), ::System::Prim<int32_t>::ToString(shellPresents));
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    if (::System::String::op_Equality(item->Name, __S(82)))
    {
        if ((::ProjectZ::Game1::GameManager->CurrentHealth < (::ProjectZ::Game1::GameManager->MaxHearts * 4)))
        {
            ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(2349), true, 1.0f, 0.0f, false, 0.0f);
        }
        (::ProjectZ::Game1::GameManager->CurrentHealth += (itemCollected->Count * 4));
        if ((::ProjectZ::Game1::GameManager->CurrentHealth > (::ProjectZ::Game1::GameManager->MaxHearts * 4)))
        {
            (::ProjectZ::Game1::GameManager->CurrentHealth = (::ProjectZ::Game1::GameManager->MaxHearts * 4));
        }
    }
    else
    {
        if ((((item->ShowAnimation == 1) || (item->ShowAnimation == 2)) && showItem))
        {
            (this->_blockButton = false);
            (this->_moveVelocity = ::Microsoft::Xna::Framework::Vector2::get_Zero());
            (this->_hitVelocity = ::Microsoft::Xna::Framework::Vector2::get_Zero());
            (this->_repelVelocity = ::Microsoft::Xna::Framework::Vector2::get_Zero());
            (this->_shieldVelocity = ::Microsoft::Xna::Framework::Vector2::get_Zero());
            (this->_knockBackVelocity = ::Microsoft::Xna::Framework::Vector2::get_Zero());
            ((this->_body->Velocity).X = 0.0f);
            ((this->_body->Velocity).Y = 0.0f);
            (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
            (this->ShowItem = item);
            ((this->_showItemOffset).X = static_cast<float>(((item->ShowAnimation == 1) ? 0 : -4)));
            ((this->_showItemOffset).Y = -15.0f);
            if (!::System::String::op_Equality(this->ShowItem->Name, static_cast<::System::String*>(nullptr)))
            {
                if ((static_cast<::System::Object*>(this->Hookshot) != static_cast<::System::Object*>(nullptr)))
                {
                    this->Hookshot->Despawn();
                }
                if ((static_cast<::System::Object*>(this->Boomerang) != static_cast<::System::Object*>(nullptr)))
                {
                    this->Boomerang->Despawn();
                }
            }
            if (::System::String::op_Equality(this->ShowItem->Name, __S(390)))
            {
                ::ProjectZ::Game1::AudioManager->InitGuardianAcorn();
            }
            else
            {
                if (::System::String::op_Equality(this->ShowItem->Name, __S(391)))
                {
                    if ((::ProjectZ::Game1::GameManager->SwordLevel == 1))
                    {
                        (this->ShowItem = ::ProjectZ::Game1::GameManager->ItemManager->get_Item(__S(530)));
                    }
                    else
                    {
                        if ((::ProjectZ::Game1::GameManager->SwordLevel == 2))
                        {
                            (this->ShowItem = ::ProjectZ::Game1::GameManager->ItemManager->get_Item(__S(532)));
                        }
                    }
                    ::ProjectZ::Game1::AudioManager->InitPieceOfPower();
                }
            }
            ::Microsoft::Xna::Framework::Rectangle sourceRectangle = ([&]() -> ::Microsoft::Xna::Framework::Rectangle { auto __t2 = this->ShowItem->SourceRectangle; return __t2.HasValue ? (::Microsoft::Xna::Framework::Rectangle)__t2.Value : (baseItem->SourceRectangle).get_Value(); }());
            if ((static_cast<::System::Object*>(this->ShowItem->MapSprite) != static_cast<::System::Object*>(nullptr)))
            {
                (sourceRectangle = this->ShowItem->MapSprite->SourceRectangle);
            }
            else
            {
                if ((static_cast<::System::Object*>(baseItem->MapSprite) != static_cast<::System::Object*>(nullptr)))
                {
                    (sourceRectangle = baseItem->MapSprite->SourceRectangle);
                }
            }
            if (item->ShowEffect)
            {
                this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjPickupAnimation>())->__ctor(this->Map, (this->EntityPosition->get_X() + (this->_showItemOffset).X), (((this->EntityPosition->get_Y() - this->EntityPosition->Z) + (this->_showItemOffset).Y) - static_cast<float>(((sourceRectangle).Height / 2))))));
            }
            (this->_showItemOffset -= ::Microsoft::Xna::Framework::Vector2((static_cast<float>((sourceRectangle).Width) / 2.0f), static_cast<float>((sourceRectangle).Height)));
            if (((::System::String::op_Equality(this->ShowItem->Name, __S(390)) || ::System::String::op_Equality(this->ShowItem->Name, __S(530))) || ::System::String::op_Equality(this->ShowItem->Name, __S(532))))
            {
                ::Microsoft::Xna::Framework::Vector2 itemCenter = ::Microsoft::Xna::Framework::Vector2(((this->EntityPosition->get_X() + (this->_showItemOffset).X) + (static_cast<float>((sourceRectangle).Width) / 2.0f)), ((this->EntityPosition->get_Y() + (this->_showItemOffset).Y) + (static_cast<float>((sourceRectangle).Height) / 2.0f)));
                this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjPowerupSparks>())->__ctor(this->Map, this->EntityPosition->get_Position())));
            }
            (this->_pickupWhileSwimming = this->IsInWater2D());
            if ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Carrying))
            {
                ::ProjectZ::InGame::GameObjects::Base::IHasSpriteVisibility* carriedObject{};
                if ((((carriedObject = dynamic_cast<::ProjectZ::InGame::GameObjects::Base::IHasSpriteVisibility*>(this->_carriedGameObject)) != nullptr)))
                {
                    (carriedObject->get_Sprite()->IsVisible = false);
                }
                (this->_itemPickupWasCarrying = true);
            }
            (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::PickingUp);
            ::ProjectZ::Game1::GameManager->SaveManager->SetString(__S(2871), __S(73));
            this->Animation->Play_s(::System::String::Concat(__S(2632), ::System::ToStr(item->ShowAnimation)));
            (this->_itemShowCounter = static_cast<double>(item->ShowTime));
            (this->_showItem = true);
            if ((static_cast<::System::Object*>(this->_collectedShowItem) != static_cast<::System::Object*>(nullptr)))
            {
                ::ProjectZ::Game1::GameManager->CollectItem(this->_collectedShowItem, 0, true, false);
            }
            (this->_collectedShowItem = itemCollected);
            if (::System::String::op_Equality(this->ShowItem->Name, __S(407)))
            {
                (this->_shownSwordLv2Dialog = false);
                (this->_showSwordL2ParticleCounter = 0.0f);
                (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::SwordShowLv2);
            }
        }
        else
        {
            ::ProjectZ::Game1::GameManager->CollectItem(itemCollected, equipmentPosition, true, false);
        }
    }
    if (item->Name->StartsWith(__S(113)))
    {
        ::ProjectZ::Game1::AudioManager->SetMusic(26, 2, true);
        (this->_instrumentPickupTime = ::ProjectZ::Game1::TotalGameTime);
        (this->_instrumentIndex = ::System::Prim<int32_t>::Parse(item->Name->Replace(__S(113), __S(0))));
        (this->_pickingUpInstrument = true);
    }
    if (((!::System::String::op_Equality(item->PickUpDialog, static_cast<::System::String*>(nullptr)) && (!this->_showItem)) && showDialog))
    {
        ::ProjectZ::Game1::GameManager->StartDialogPath(item->PickUpDialog);
    }
    if ((playSound && !::System::String::op_Equality(item->SoundEffectName, static_cast<::System::String*>(nullptr))))
    {
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(item->SoundEffectName, true, 1.0f, 0.0f, item->TurnDownMusic, 0.0f);
    }
    if ((item->MusicName >= 0))
    {
        ::ProjectZ::Game1::AudioManager->SetMusic(item->MusicName, 1, true);
    }
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::UpdatePickup() -> void {
    if ((static_cast<::System::Object*>(this->ShowItem) == static_cast<::System::Object*>(nullptr)))
    {
        return;
    }
    (::ProjectZ::Game1::GameManager->InGameOverlay->DisableInventoryToggle = true);
    (this->_itemShowCounter -= static_cast<double>(::ProjectZ::Game1::DeltaTime));
    if ((this->_itemShowCounter > 0.0))
    {
        return;
    }
    if (this->_showItem)
    {
        (this->_showItem = false);
        if (!::System::String::op_Equality(this->ShowItem->PickUpDialog, static_cast<::System::String*>(nullptr)))
        {
            if (::System::String::IsNullOrEmpty(this->_pickupDialogOverride))
            {
                if ((this->_body->IsGrounded || this->_pickupWhileSwimming))
                {
                    ::ProjectZ::Game1::GameManager->StartDialogPath(this->ShowItem->PickUpDialog);
                }
                else
                {
                    (this->_showItem = true);
                    return;
                }
            }
            else
            {
                ::ProjectZ::Game1::GameManager->StartDialogPath(this->_pickupDialogOverride);
                (this->_pickupDialogOverride = static_cast<::System::String*>(nullptr));
            }
            if ((!::System::String::IsNullOrEmpty(this->_additionalPickupDialog)))
            {
                ::ProjectZ::Game1::GameManager->StartDialogPath(this->_additionalPickupDialog);
                (this->_additionalPickupDialog = static_cast<::System::String*>(nullptr));
            }
        }
        if (::System::String::op_Equality(this->ShowItem->Name, __S(406)))
        {
            (this->_itemShowCounter = 5650.0);
            (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::SwordShow0);
        }
        else
        {
            if (this->ShowItem->Name->StartsWith(__S(113)))
            {
                (this->_itemShowCounter = 1000.0);
            }
            else
            {
                (this->_itemShowCounter = 250.0);
            }
        }
    }
    else
    {
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(__S(2871), __S(7));
        if ((static_cast<::System::Object*>(this->_collectedShowItem) != static_cast<::System::Object*>(nullptr)))
        {
            ::ProjectZ::Game1::GameManager->CollectItem(this->_collectedShowItem, 0, true, false);
            (this->_collectedShowItem = static_cast<::ProjectZ::InGame::Things::GameItemCollected*>(nullptr));
        }
        this->UpdateFollower(false);
        if (::System::String::op_Equality(this->ShowItem->Name, __S(406)))
        {
            ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(2872), true, 1.0f, 0.0f, false, 0.0f);
            this->Animation->Play_s(__S(2873));
            this->AnimatorWeapons->Play_s(__S(2873));
            (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::SwordShow1);
            (this->_swordChargeCounter = 1.0f);
            (this->ShowItem = static_cast<::ProjectZ::InGame::Things::GameItem*>(nullptr));
        }
        else
        {
            if (this->ShowItem->Name->StartsWith(__S(113)))
            {
                ::ProjectZ::Game1::AudioManager->StopPieceOfPower();
                ::ProjectZ::Game1::AudioManager->StopGuardianAcorn();
                (this->_itemShowCounter = 0.0);
                (this->_instrumentCounter = 0.0f);
                (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::ShowInstrumentPart0);
            }
            else
            {
                if (this->_itemPickupWasCarrying)
                {
                    ::ProjectZ::InGame::GameObjects::Base::IHasSpriteVisibility* carriedObject{};
                    if ((((carriedObject = dynamic_cast<::ProjectZ::InGame::GameObjects::Base::IHasSpriteVisibility*>(this->_carriedGameObject)) != nullptr)))
                    {
                        (carriedObject->get_Sprite()->IsVisible = true);
                    }
                    (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Carrying);
                    (this->_itemPickupWasCarrying = false);
                }
                else
                {
                    if ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::PickingUp))
                    {
                        this->ReturnToIdle();
                    }
                }
                (this->ShowItem = static_cast<::ProjectZ::InGame::Things::GameItem*>(nullptr));
                (this->_pickupWhileSwimming = false);
            }
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::EndPickup() -> void {
    (this->_savedPreItemPickup = false);
    ::ProjectZ::InGame::SaveLoad::SaveGameSaveLoad::ClearSaveState();
    ::ProjectZ::Game1::GameManager->SaveManager->DisableHistory();
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::UpdateSwordSequence() -> void {
    if ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::SwordShow1))
    {
        if ((!this->Animation->IsPlaying))
        {
            this->Animation->Play_s(__S(2874));
            (this->_showSwordLv2Counter = 500.0f);
            (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::SwordShow2);
            ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(238), true, 1.0f, 0.0f, false, 0.0f);
            ::ProjectZ::InGame::GameObjects::Effects::ObjSparkingEffect* animation = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjSparkingEffect>())->__ctor(this->Map, 0, 0, 0, 0);
            animation->EntityPosition->Set_Vector2(::Microsoft::Xna::Framework::Vector2((this->get_BodyRectangle()).X, ((this->EntityPosition->get_Y() - this->EntityPosition->Z) - 30.0f)));
            this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(animation));
            ::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>* objects = this->Map->Objects->GetObjectsOfType_Type(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjMusicTile>());
            for (::ProjectZ::InGame::GameObjects::Things::ObjMusicTile* musicTile : ::System::iter(*(::System::Linq::Enumerable::OfType<::ProjectZ::InGame::GameObjects::Things::ObjMusicTile*>(static_cast<::System::Collections::IEnumerable*>(objects)))))
            {
                musicTile->SwordCollected();
            }
        }
        else
        {
            return;
        }
    }
    else
    {
        if ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::SwordShow2))
        {
            (this->_showSwordLv2Counter -= ::ProjectZ::Game1::DeltaTime);
            if ((this->_showSwordLv2Counter < 0.0f))
            {
                (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle);
            }
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::UseSword() -> void {
    if (((this->_isSwordSpinning || (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::PreCarrying)) || (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Carrying)))
    {
        return;
    }
    if (this->_npcCrossSword)
    {
        (this->_npcCrossSword = false);
    }
    (this->Direction = this->GetCorrectDirection(this->Direction));
    if ((((((((!this->IsAttackingState()) && (!this->IsBlockingState())) && (!this->IsPushingState())) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle)) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Rafting)) && ((this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Jumping) || this->_railJump)) && ((this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Swimming) || (!this->Map->Is2dMap))))
    {
        return;
    }
    ::System::Array<::System::String*>* slashSounds = ::System::Array<::System::String*>::Of({__S(2875), __S(2876), __S(2877), __S(2878)});
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(slashSounds->at(::ProjectZ::Game1::RandomNumber->Next(0, 4)), true, 1.0f, 0.0f, false, 0.0f);
    this->Animation->Stop();
    this->AnimatorWeapons->Stop();
    this->Animation->Play_s(::System::String::Concat(__S(2458), ::System::ToStr(this->Direction)));
    this->PlayWeaponAnimation(__S(236), this->Direction);
    (this->IsPoking = false);
    (this->_pokeStart = false);
    (this->_stopCharging = false);
    (this->_swordPoked = false);
    (this->_shotSword = false);
    (this->_isSwordSpinAttack = false);
    (this->_swordChargeCounter = this->sword_charge_time);
    (this->_beamDirection = this->Direction);
    this->StopRaft();
    (this->CurrentState = ([&]() -> ::ProjectZ::InGame::GameObjects::ObjLink_State {  auto __t1 = this->CurrentState; {  if ((__t1 == ::ProjectZ::InGame::GameObjects::ObjLink_State::Blocking)) return ::ProjectZ::InGame::GameObjects::ObjLink_State::AttackBlocking; } {  if ((__t1 == ::ProjectZ::InGame::GameObjects::ObjLink_State::Swimming)) return ::ProjectZ::InGame::GameObjects::ObjLink_State::AttackSwimming; } {  if ((__t1 == ::ProjectZ::InGame::GameObjects::ObjLink_State::Jumping)) return ::ProjectZ::InGame::GameObjects::ObjLink_State::AttackJumping; } {  if (true) return ::ProjectZ::InGame::GameObjects::ObjLink_State::Attacking; } return ::System::switch_fail<::ProjectZ::InGame::GameObjects::ObjLink_State>(); }()));
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::HoldSword() -> void {
    (this->_isHoldingSword = true);
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::UpdateCharging() -> void {
    if ((this->_railJump && (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::ChargeJumping)))
    {
        (this->_isHoldingSword = true);
    }
    if (this->_isHoldingSword)
    {
        if (this->_pokeRepelFix)
        {
            if ((this->_pokeRepelTimer > 0.0f))
            {
                (this->_pokeRepelTimer -= ::ProjectZ::Game1::DeltaTime);
            }
            if ((this->_pokeRepelTimer <= 0.0f))
            {
                (this->_pokeRepelFix = false);
                this->Animation->Play_s(::System::String::Concat(__S(1132), ::System::ToStr(this->Direction)));
                this->PlayWeaponAnimation(__S(226), this->Direction);
            }
        }
        ::ProjectZ::Base::RectangleF collisionRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(this->AnimatorWeapons->CollisionRectangle);
        ::Microsoft::Xna::Framework::Vector2 damageOrigin = (this->get_BodyRectangle()).get_Center();
        (this->SwordDamageBox = this->GetSwordDamageBox(collisionRectangle));
        ::ProjectZ::InGame::Things::HitType hitType = ((::ProjectZ::Game1::GameManager->SwordLevel == 1) ? ::ProjectZ::InGame::Things::HitType::Sword1 : ::ProjectZ::InGame::Things::HitType::Sword2);
        int32_t damage = ((::ProjectZ::Game1::GameManager->SwordLevel == 1) ? 1 : 2);
        if (((::ProjectZ::Game1::GameManager->CloakType == ::ProjectZ::InGame::Things::GameManager::CloakRed) || ::ProjectZ::Game1::GameManager->PieceOfPowerIsActive))
        {
            (damage *= 2);
        }
        bool pieceOfPower = (::ProjectZ::Game1::GameManager->PieceOfPowerIsActive || (::ProjectZ::Game1::GameManager->CloakType == ::ProjectZ::InGame::Things::GameManager::CloakRed));
        ::Microsoft::Xna::Framework::Vector2 direction{};
        ::ProjectZ::InGame::Things::Values_HitCollision hitCollision = this->Map->Objects->Hit_GameObject_Vector2_Box_HitType_i_b_Vector2R_b(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), damageOrigin, this->SwordDamageBox, (hitType | ::ProjectZ::InGame::Things::HitType::SwordHold), damage, pieceOfPower, direction, true);
        if (this->_npcSwordCross)
        {
            (this->_npcCrossSword = true);
            (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle);
            (this->_isHoldingSword = false);
            (this->_avoidanceDirection = this->Direction);
            (this->_avoidanceStartPos = ::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), this->EntityPosition->get_Y()));
            return;
        }
        if (((hitCollision != ::ProjectZ::InGame::Things::Values_HitCollision::None) && (hitCollision != ::ProjectZ::InGame::Things::Values_HitCollision::NoneBlocking)))
        {
            float knockback = (this->IsSwimmingState() ? this->_swimRepelStrength : this->_baseRepelStrength);
            if ((((hitCollision & ::ProjectZ::InGame::Things::Values_HitCollision::RepellingParticle) != static_cast<::ProjectZ::InGame::Things::Values_HitCollision>(0)) && this->IsChargingState()))
            {
                if ((((hitCollision & ::ProjectZ::InGame::Things::Values_HitCollision::Particle) != static_cast<::ProjectZ::InGame::Things::Values_HitCollision>(0)) && ((this->_hitParticleTime + 225.0) < ::ProjectZ::Game1::TotalGameTime)))
                {
                    ::Microsoft::Xna::Framework::Point offset = ([&]() -> ::Microsoft::Xna::Framework::Point {  auto __t1 = this->Direction; {  if ((__t1 == 0)) return ::Microsoft::Xna::Framework::Point(-8, 0); } {  if ((__t1 == 1)) return ::Microsoft::Xna::Framework::Point(2, -11); } {  if ((__t1 == 2)) return ::Microsoft::Xna::Framework::Point(10, 0); } {  if ((__t1 == 3)) return ::Microsoft::Xna::Framework::Point(0, 5); } {  if (true) return ::Microsoft::Xna::Framework::Point(0, 0); } return ::System::switch_fail<::Microsoft::Xna::Framework::Point>(); }());
                    (this->_hitParticleTime = ::ProjectZ::Game1::TotalGameTime);
                    this->SpawnRepelParticle(collisionRectangle, (offset).X, (offset).Y);
                }
                if (((hitCollision & ::ProjectZ::InGame::Things::Values_HitCollision::Repelling2) != static_cast<::ProjectZ::InGame::Things::Values_HitCollision>(0)))
                {
                    (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Attacking);
                    this->Animation->Play_s(::System::String::Concat(__S(2850), ::System::ToStr(this->Direction)));
                    this->PlayWeaponAnimation(__S(2851), this->Direction);
                    (this->_swordChargeCounter = this->sword_charge_time);
                    (this->_pokeRepelFix = true);
                    (this->_pokeRepelTimer = 128.0f);
                }
            }
            else
            {
                (this->_swordPoked = true);
                this->Animation->Play_s(::System::String::Concat(__S(2850), ::System::ToStr(this->Direction)));
                this->PlayWeaponAnimation(__S(2851), this->Direction);
                if ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Blocking))
                {
                    (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::AttackBlocking);
                }
                else
                {
                    (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Attacking);
                }
            }
            this->RepelPlayer(hitCollision, direction, knockback);
        }
        else
        {
            if ((this->_swordChargeCounter > 0.0f))
            {
                if ((!::ProjectZ::InGame::Map::MapManager::Camera->get_FieldScrolling()))
                {
                    (this->_swordChargeCounter -= ::ProjectZ::Game1::DeltaTime);
                    if ((this->_swordChargeCounter <= 0.0f))
                    {
                        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(837), true, 1.0f, 0.0f, false, 0.0f);
                    }
                }
            }
        }
    }
    else
    {
        if ((this->_swordChargeCounter <= 0.0f))
        {
            this->StartSwordSpin();
        }
        else
        {
            if (((!this->_railJump) && (!this->_body->IsGrounded)))
            {
                (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Jumping);
                this->Animation->Play_s(::System::String::Concat(__S(2492), ::System::ToStr(this->Direction)));
            }
            else
            {
                this->ReturnToIdle();
            }
        }
    }
    ::Microsoft::Xna::Framework::Vector2 moveVector = ::ProjectZ::InGame::Controls::ControlHandler::GetMoveVector2();
    int32_t moveDirX = ([&]() -> int32_t {  auto __t2 = (moveVector).X; {  if ((__t2 < 0.0f)) return (this->_lastSwimDirection = 0); } {  if ((__t2 > 0.0f)) return (this->_lastSwimDirection = 2); } {  if (true) return this->_lastSwimDirection; } return ::System::switch_fail<int32_t>(); }());
    if (((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::ChargeSwimming) && ((moveDirX % 2) == 0)))
    {
        this->PlayWeaponAnimation(__S(226), moveDirX);
    }
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::StartSwordSpin() -> void {
    if (this->IsSwimmingState())
    {
        (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::AttackSwimming);
    }
    else
    {
        if (this->IsJumpingState())
        {
            (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::AttackJumping);
        }
        else
        {
            if (this->IsBlockingState())
            {
                (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::AttackBlocking);
            }
            else
            {
                (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Attacking);
            }
        }
    }
    this->Animation->Play_s(::System::String::Concat(__S(2879), ::System::ToStr(this->Direction)));
    this->PlayWeaponAnimation(__S(2363), this->Direction);
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(2872), true, 1.0f, 0.0f, false, 0.0f);
    (this->_swordChargeCounter = this->sword_charge_time);
    (this->_isSwordSpinAttack = true);
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::GetSwordClassicTile(::ProjectZ::Base::Box box) -> ::ProjectZ::Base::Box {
    int32_t TileSize = 16;
    float centerX = ((box).X + ((box).Width * 0.5f));
    float centerY = ((box).Y + ((box).Height * 0.5f));
    if ((this->Direction == 1))
    {
        (centerX += 3.0f);
    }
    else
    {
        if ((this->Direction == 3))
        {
            (centerX -= 3.0f);
        }
    }
    int32_t tileX = static_cast<int32_t>(::System::Math::Floor(static_cast<double>((centerX / 16.0f))));
    int32_t tiley = static_cast<int32_t>(::System::Math::Floor(static_cast<double>((centerY / 16.0f))));
    return ::ProjectZ::Base::Box(static_cast<float>((tileX * 16)), static_cast<float>((tiley * 16)), (box).Z, 16.0f, 16.0f, (box).Depth);
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::GetSwordDamageBox(::ProjectZ::Base::RectangleF collisionRectangle) -> ::ProjectZ::Base::Box {
    return ::ProjectZ::Base::Box((((collisionRectangle).X + this->EntityPosition->get_X()) + static_cast<float>(this->_animationOffsetX)), ((((collisionRectangle).Y + this->EntityPosition->get_Y()) - this->EntityPosition->Z) + static_cast<float>(this->_animationOffsetY)), -8.0f, (collisionRectangle).Width, (collisionRectangle).Height, 16.0f);
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::UpdateAttacking() -> void {
    if ((this->_bootsRunning && this->CarrySword))
    {
        if (this->_isRotating)
        {
            this->PlayWeaponAnimation(__S(226), this->_rotateDirection);
        }
        else
        {
            this->PlayWeaponAnimation(__S(226), this->Direction);
        }
    }
    if ((this->AnimatorWeapons->CollisionRectangle).get_IsEmpty())
    {
        return;
    }
    ::Microsoft::Xna::Framework::Vector2 damageOrigin = (this->get_BodyRectangle()).get_Center();
    if (this->Map->Is2dMap)
    {
        ((damageOrigin).Y -= 4.0f);
    }
    ::ProjectZ::InGame::Things::HitType hitType = (this->_bootsRunning ? ::ProjectZ::InGame::Things::HitType::PegasusBootsSword : ((::ProjectZ::Game1::GameManager->SwordLevel == 1) ? ::ProjectZ::InGame::Things::HitType::Sword1 : ::ProjectZ::InGame::Things::HitType::Sword2));
    int32_t damage = ((::ProjectZ::Game1::GameManager->SwordLevel == 1) ? 1 : 2);
    if ((((this->_isSwordSpinAttack || this->_bootsRunning) || ::ProjectZ::Game1::GameManager->PieceOfPowerIsActive) || (::ProjectZ::Game1::GameManager->CloakType == ::ProjectZ::InGame::Things::GameManager::CloakRed)))
    {
        (damage *= 2);
    }
    if (this->_isSwordSpinAttack)
    {
        (hitType |= ::ProjectZ::InGame::Things::HitType::SwordSpin);
    }
    bool pieceOfPower = (::ProjectZ::Game1::GameManager->PieceOfPowerIsActive || (::ProjectZ::Game1::GameManager->CloakType == ::ProjectZ::InGame::Things::GameManager::CloakRed));
    ::ProjectZ::Base::RectangleF collisionRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(this->AnimatorWeapons->CollisionRectangle);
    (this->SwordDamageBox = this->GetSwordDamageBox(collisionRectangle));
    (this->SwordClassicBox = ::ProjectZ::Base::Box::Empty);
    if (this->get_ClassicSword())
    {
        if ((this->AnimatorWeapons->get_CurrentFrameIndex() == 2))
        {
            (this->SwordClassicBox = this->GetSwordClassicTile(this->SwordDamageBox));
        }
    }
    if ((this->AnimatorWeapons->get_CurrentAnimation()->Frames->get_Length() > (this->AnimatorWeapons->get_CurrentFrameIndex() + 1)))
    {
        float frameState = static_cast<float>((this->AnimatorWeapons->get_FrameCounter() / static_cast<double>(this->AnimatorWeapons->get_CurrentFrame()->get_FrameTime())));
        ::Microsoft::Xna::Framework::Rectangle collisionRectangleNextFrame = this->AnimatorWeapons->GetCollisionBox(this->AnimatorWeapons->get_CurrentAnimation()->Frames->at((this->AnimatorWeapons->get_CurrentFrameIndex() + 1)));
        (collisionRectangle = ::ProjectZ::Base::RectangleF(::Microsoft::Xna::Framework::MathHelper::Lerp((collisionRectangle).X, static_cast<float>((collisionRectangleNextFrame).X), frameState), ::Microsoft::Xna::Framework::MathHelper::Lerp((collisionRectangle).Y, static_cast<float>((collisionRectangleNextFrame).Y), frameState), ::Microsoft::Xna::Framework::MathHelper::Lerp((collisionRectangle).Width, static_cast<float>((collisionRectangleNextFrame).Width), frameState), ::Microsoft::Xna::Framework::MathHelper::Lerp((collisionRectangle).Height, static_cast<float>((collisionRectangleNextFrame).Height), frameState)));
    }
    ::ProjectZ::InGame::Things::Values_HitCollision hitCollision = ::ProjectZ::InGame::Things::Values_HitCollision::None;
    ::Microsoft::Xna::Framework::Vector2 direction = ::Microsoft::Xna::Framework::Vector2::get_Zero();
    if (((!this->_pokeStart) && (!this->Animation->AnimationID->Contains(__S(2851)))))
    {
        ::Microsoft::Xna::Framework::Vector2 outDirection{};
        (hitCollision = this->Map->Objects->Hit_GameObject_Vector2_Box_HitType_i_b_Vector2R_b(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), damageOrigin, this->SwordDamageBox, hitType, damage, pieceOfPower, outDirection, true));
        if ((this->get_ClassicSword() && (!(this->SwordClassicBox).get_IsEmpty())))
        {
            this->Map->Objects->Hit_GameObject_Vector2_Box_HitType_i_b_b(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), damageOrigin, this->SwordClassicBox, ::ProjectZ::InGame::Things::HitType::ClassicSword, damage, pieceOfPower, true);
        }
        (direction = outDirection);
    }
    if (this->_pokeStart)
    {
        (this->_pokeStart = false);
        (hitType |= ::ProjectZ::InGame::Things::HitType::SwordPoke);
        ::Microsoft::Xna::Framework::Vector2 outDirection{};
        (hitCollision = this->Map->Objects->Hit_GameObject_Vector2_Box_HitType_i_b_Vector2R_b(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), damageOrigin, this->SwordDamageBox, hitType, damage, pieceOfPower, outDirection, false));
        (direction = outDirection);
        if ((hitCollision != ::ProjectZ::InGame::Things::Values_HitCollision::NoneBlocking))
        {
            ::Microsoft::Xna::Framework::Rectangle swordRectangle = this->AnimatorWeapons->CollisionRectangle;
            ::ProjectZ::Base::Box swordBox = ::ProjectZ::Base::Box(((static_cast<float>((swordRectangle).X) + this->EntityPosition->get_X()) + static_cast<float>(this->_animationOffsetX)), (((static_cast<float>((swordRectangle).Y) + this->EntityPosition->get_Y()) - this->EntityPosition->Z) + static_cast<float>(this->_animationOffsetY)), 0.0f, static_cast<float>((swordRectangle).Width), static_cast<float>((swordRectangle).Height), 4.0f);
            ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(238), true, 1.0f, 0.0f, false, 0.0f);
            if (this->IsDestroyableWall(swordBox))
            {
                ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1335), true, 1.0f, 0.0f, false, 0.0f);
            }
            ::ProjectZ::InGame::GameObjects::Effects::ObjSparkingEffect* pokeParticle = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjSparkingEffect>())->__ctor(this->Map, 0, 0, 0, 0);
            pokeParticle->EntityPosition->set_X((this->EntityPosition->get_X() + static_cast<float>((this->_pokeAnimationOffset->at(this->Direction)).X)));
            pokeParticle->EntityPosition->set_Y((this->EntityPosition->get_Y() + static_cast<float>((this->_pokeAnimationOffset->at(this->Direction)).Y)));
            this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(pokeParticle));
        }
    }
    if (((hitCollision != ::ProjectZ::InGame::Things::Values_HitCollision::None) && (hitCollision != ::ProjectZ::InGame::Things::Values_HitCollision::NoneBlocking)))
    {
        (this->_stopCharging = true);
    }
    int32_t beamDirection = this->_beamDirection;
    if (((((!this->_shotSword) && ((::ProjectZ::Game1::GameManager->SwordLevel == 2) || this->swordbeam_level1)) && ((::ProjectZ::Game1::GameManager->CurrentHealth >= (::ProjectZ::Game1::GameManager->MaxHearts * 4)) || this->swordbeam_always)) && (this->AnimatorWeapons->get_CurrentFrameIndex() == 2)))
    {
        (this->_shotSword = true);
        ::ProjectZ::InGame::GameObjects::Things::ObjSwordShot* objSwordShot = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSwordShot>())->__ctor(this->Map, this->EntityPosition, this->_shootSwordOffset->at(beamDirection), ::ProjectZ::Game1::GameManager->SwordLevel, beamDirection);
        this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(objSwordShot));
        this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(objSwordShot));
    }
    if ((((hitCollision & ::ProjectZ::InGame::Things::Values_HitCollision::Particle) != static_cast<::ProjectZ::InGame::Things::Values_HitCollision>(0)) && ((this->_hitParticleTime + 225.0) < ::ProjectZ::Game1::TotalGameTime)))
    {
        (this->_hitParticleTime = ::ProjectZ::Game1::TotalGameTime);
        this->SpawnRepelParticle(collisionRectangle, 0, 0);
    }
    float knockback = (this->IsSwimmingState() ? this->_swimRepelStrength : this->_baseRepelStrength);
    this->RepelPlayer(hitCollision, direction, knockback);
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::RepelPlayer(::ProjectZ::InGame::Things::Values_HitCollision collisionType, ::Microsoft::Xna::Framework::Vector2 direction, float customMultiplier) -> void {
    if ((((collisionType & ::ProjectZ::InGame::Things::Values_HitCollision::Repelling) != static_cast<::ProjectZ::InGame::Things::Values_HitCollision>(0)) && ((this->_hitRepelTime + 225.0) < ::ProjectZ::Game1::TotalGameTime)))
    {
        (this->_hitRepelTime = ::ProjectZ::Game1::TotalGameTime);
        float multiplier = (this->Map->Is2dMap ? 1.5f : (this->_bootsRunning ? 1.5f : 1.0f));
        if (((collisionType & ::ProjectZ::InGame::Things::Values_HitCollision::Repelling0) != static_cast<::ProjectZ::InGame::Things::Values_HitCollision>(0)))
        {
            (multiplier = 3.0f);
        }
        else
        {
            if (((collisionType & ::ProjectZ::InGame::Things::Values_HitCollision::Repelling1) != static_cast<::ProjectZ::InGame::Things::Values_HitCollision>(0)))
            {
                (multiplier = 2.0f);
            }
            else
            {
                if (((collisionType & ::ProjectZ::InGame::Things::Values_HitCollision::Repelling2) != static_cast<::ProjectZ::InGame::Things::Values_HitCollision>(0)))
                {
                    (multiplier = 1.5f);
                }
                else
                {
                    if ((customMultiplier > 0.0f))
                    {
                        (multiplier = customMultiplier);
                    }
                }
            }
        }
        if (this->_bootsRunning)
        {
            (this->_bootsStop = true);
        }
        (this->_repelVelocity = (::Microsoft::Xna::Framework::Vector2((-(direction).X), (-(direction).Y)) * multiplier));
    }
    this->PreventFieldKnockback();
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::SpawnRepelParticle(::ProjectZ::Base::RectangleF collisionRectangle, int32_t OffsetX, int32_t OffsetY) -> void {
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(238), true, 1.0f, 0.0f, false, 0.0f);
    int32_t posX = static_cast<int32_t>(((((this->EntityPosition->get_X() - 8.0f) + (collisionRectangle).X) + ((collisionRectangle).Width / 2.0f)) + static_cast<float>(OffsetX)));
    int32_t posY = static_cast<int32_t>(((((this->EntityPosition->get_Y() - 15.0f) + (collisionRectangle).Y) + ((collisionRectangle).Height / 2.0f)) + static_cast<float>(OffsetY)));
    ::ProjectZ::InGame::GameObjects::Effects::ObjSparkingEffect* pokeParticle = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjSparkingEffect>())->__ctor(this->Map, posX, posY, 0, 0);
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(pokeParticle));
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::HoldShield() -> void {
    if (((((((this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Attacking)) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Pushing)) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Rafting)) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Charging)) || this->_bootsRunning))
    {
        return;
    }
    if ((bool)((!this->_wasBlocking) & (!this->_blockButton)))
    {
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(2880), true, 1.0f, 0.0f, false, 0.0f);
    }
    (this->_wasBlocking = (this->_blockButton = true));
    if ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Attacking))
    {
        (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::AttackBlocking);
    }
    else
    {
        if ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Charging))
        {
            (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::ChargeBlocking);
        }
        else
        {
            if ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Pushing))
            {
                (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::BlockPushing);
            }
            else
            {
                (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Blocking);
            }
        }
    }
    this->FailMoblinCaveAchievement();
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::ReleaseShield() -> void {
    (this->_blockButton = false);
    if ((!this->IsBlockingState()))
    {
        return;
    }
    if ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::AttackBlocking))
    {
        (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Attacking);
    }
    else
    {
        if ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::ChargeBlocking))
        {
            (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Charging);
        }
        else
        {
            if ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::BlockPushing))
            {
                (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Pushing);
            }
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::GetShieldBox() -> ::ProjectZ::Base::Box {
    ::ProjectZ::InGame::Things::GameItemCollected* mirrorShield = ::ProjectZ::Game1::GameManager->GetItem(__S(81));
    bool hasMirrorShield = (([&]() -> ::System::Nullable<int32_t> { auto __t1 = mirrorShield; return __t1 != nullptr ? (::System::Nullable<int32_t>)::System::Nullable<int32_t>(__t1->Count) : ::System::Nullable<int32_t>{}; }()) >= ::System::Nullable<int32_t>((int32_t)(1)));
    ::Microsoft::Xna::Framework::Rectangle rect = this->Animation->CollisionRectangle;
    ::System::ValueTuple<int32_t, bool> key = ::System::ValueTuple<int32_t, bool>(this->Direction, hasMirrorShield);
    ::System::ValueTuple<int32_t, int32_t, int32_t, int32_t> offsets = ([&]() -> ::System::ValueTuple<int32_t, int32_t, int32_t, int32_t> {  auto __t2 = key; {  if (((__t2).Item1 == 1) && true) return ::System::ValueTuple<int32_t, int32_t, int32_t, int32_t>(-9, -18, 4, 2); } {  if (((__t2).Item1 == 2) && true) return ::System::ValueTuple<int32_t, int32_t, int32_t, int32_t>(-11, -16, 4, 2); } {  if (((__t2).Item1 == 3) && ((__t2).Item2 == true)) return ::System::ValueTuple<int32_t, int32_t, int32_t, int32_t>(-8, -18, 4, 3); } {  if (((__t2).Item1 == 3) && ((__t2).Item2 == false)) return ::System::ValueTuple<int32_t, int32_t, int32_t, int32_t>(-9, -18, 4, 3); } {  if (true && true) return ::System::ValueTuple<int32_t, int32_t, int32_t, int32_t>(-7, -16, 4, 2); } return ::System::switch_fail<::System::ValueTuple<int32_t, int32_t, int32_t, int32_t>>(); }());
    int32_t xOff{};
    int32_t yOff{};
    int32_t wOff{};
    int32_t hOff{};
    ([&]() { auto __t3 = offsets; xOff = __t3.Item1; yOff = __t3.Item2; wOff = __t3.Item3; hOff = __t3.Item4; }());
    return ::ProjectZ::Base::Box(((this->EntityPosition->get_X() + static_cast<float>((rect).X)) + static_cast<float>(xOff)), ((this->EntityPosition->get_Y() + static_cast<float>((rect).Y)) + static_cast<float>(yOff)), 0.0f, static_cast<float>(((rect).Width + wOff)), static_cast<float>(((rect).Height + hOff)), 12.0f);
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::UpdateShieldPush() -> void {
    if (((this->Animation->CollisionRectangle).get_IsEmpty() || this->_isTrapped))
    {
        return;
    }
    (this->ShieldBlockBox = this->GetShieldBox());
    ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent* pushedRectangle = this->Map->Objects->PushObject(this->ShieldBlockBox, (this->_walkDirection->at(this->Direction) + (this->_body->VelocityTarget * 0.5f)), ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact);
    if ((static_cast<::System::Object*>(pushedRectangle) != static_cast<::System::Object*>(nullptr)))
    {
        (this->_bootsRunning = false);
        (this->_bootsCounter = 0.0f);
        ::Microsoft::Xna::Framework::Vector2 repelDirection = pushedRectangle->LastPushDirection;
        if (((repelDirection).LengthSquared() > 0.0001f))
        {
            (repelDirection).Normalize();
        }
        else
        {
            (repelDirection = this->_walkDirection->at(this->Direction));
        }
        if ((::System::Math::Abs((this->_walkDirection->at(this->Direction)).X) > 0.5f))
        {
            ((repelDirection).Y *= this->_shieldNudgeScale);
        }
        else
        {
            ((repelDirection).X *= this->_shieldNudgeScale);
        }
        (repelDirection).Normalize();
        (repelDirection = (-repelDirection));
        if (((this->_shieldVelocity == ::Microsoft::Xna::Framework::Vector2::get_Zero()) || (::Microsoft::Xna::Framework::Vector2::Dot(this->_shieldVelocity, repelDirection) < 0.0f)))
        {
            (this->_shieldVelocity = (repelDirection * pushedRectangle->RepelMultiplier));
        }
        if (pushedRectangle->RepelParticle)
        {
            int32_t posX = static_cast<int32_t>(((pushedRectangle->PushableBox->Box).X + ((pushedRectangle->PushableBox->Box).Width / 2.0f)));
            int32_t posY = static_cast<int32_t>(((pushedRectangle->PushableBox->Box).Y + ((pushedRectangle->PushableBox->Box).Height / 2.0f)));
            this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjSparkingEffect>())->__ctor(this->Map, posX, posY, 0, 0)));
            ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(238), true, 1.0f, 0.0f, false, 0.0f);
        }
        else
        {
            ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(194), true, 1.0f, 0.0f, false, 0.0f);
        }
    }
    this->PreventFieldKnockback();
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::UseFeather() -> void {
    if (this->Is2DMode)
    {
        this->Jump2D(true);
    }
    else
    {
        this->Jump(false, true);
    }
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::HoldFeather() -> void {
    (this->_jump2DHold = this->Map->Is2dMap);
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::ReleaseFeather() -> void {
    (this->_jump2DHold = false);
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::Jump(bool force, bool playSoundEffect) -> bool {
    if (((((!force) && ((((((((!this->IsPushingState()) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle)) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Attacking)) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::AttackBlocking)) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Charging)) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::ChargeBlocking)) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Blocking)) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Rafting))) || this->_isTrapped) || (!this->_canJump)))
    {
        if ((this->_isTrapped && playSoundEffect))
        {
            ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(2868), true, 1.0f, 0.0f, false, 0.0f);
        }
        return false;
    }
    if ((!this->_body->IsGrounded))
    {
        return false;
    }
    this->FailMoblinCaveAchievement();
    if (playSoundEffect)
    {
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(2868), true, 1.0f, 0.0f, false, 0.0f);
    }
    if (this->_isRafting)
    {
        (this->_moveVelocity = ::Microsoft::Xna::Framework::Vector2::get_Zero());
        (this->_lastMoveVelocity = ::Microsoft::Xna::Framework::Vector2::get_Zero());
        this->StopRaft();
    }
    else
    {
        (this->_lastMoveVelocity = this->_lastBaseMoveVelocity);
    }
    (this->_startedJumping = true);
    ((this->_body->Velocity).Z = this->feather_velocity);
    (this->_jumpStartZPos = this->_body->Position->Z);
    if ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Attacking))
    {
        (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::AttackJumping);
    }
    else
    {
        if (((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Charging) || (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::ChargeBlocking)))
        {
            (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::ChargeJumping);
        }
        else
        {
            if ((!this->_bootsRunning))
            {
                (this->_bootsWasRunning = true);
            }
            if ((this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Carrying))
            {
                this->Animation->Play_s(::System::String::Concat(__S(2492), ::System::ToStr(this->Direction)));
                (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Jumping);
            }
            else
            {
                (this->_carryJumpDirection = this->Direction);
            }
        }
    }
    return true;
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::UpdateJump() -> void {
    bool carryState = (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Carrying);
    if ((!carryState))
    {
        if ((((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle) && (!this->_body->IsGrounded)) && ((this->_body->Velocity).Z > 1.85f)))
        {
            (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Jumping);
            this->Animation->Play_s(::System::String::Concat(__S(2492), ::System::ToStr(this->Direction)));
        }
        if ((!this->IsJumpingState()))
        {
            if (this->_railJump)
            {
                (this->_railJump = false);
            }
            return;
        }
    }
    if (this->_railJump)
    {
        if (carryState)
        {
            (this->Direction = this->_carryJumpDirection);
        }
        if (::ProjectZ::InGame::Map::MapManager::Camera->get_FieldScrolling())
        {
            this->Animation->Pause();
            return;
        }
        this->Animation->Continue();
        (this->_railJumpPercentage += (::ProjectZ::Game1::TimeMultiplier * this->_railJumpSpeed));
        float amount = (::System::MathF::Sin((this->_railJumpPercentage * 0.9424779f)) / ::System::MathF::Sin(0.9424779f));
        ::Microsoft::Xna::Framework::Vector2 newPosition = ::Microsoft::Xna::Framework::Vector2::Lerp(this->_railJumpStartPosition, this->_railJumpTargetPosition, amount);
        this->EntityPosition->Set_Vector2(newPosition);
        (this->EntityPosition->Z = ((::System::MathF::Sin((this->_railJumpPercentage * 3.1415927f)) * this->_railJumpHeight) + (this->_railJumpPercentage * this->_railJumpPositionZ)));
        if ((this->_railJumpPercentage >= 1.0f))
        {
            (this->_railJump = false);
            (this->_body->IgnoresZ = false);
            ((this->_body->Velocity).Z = -1.0f);
            (this->_body->JumpStartHeight = this->_railJumpPositionZ);
            this->EntityPosition->Set_Vector2(this->_railJumpTargetPosition);
            (this->EntityPosition->Z = this->_railJumpPositionZ);
            (this->_lastMoveVelocity = ::Microsoft::Xna::Framework::Vector2::get_Zero());
        }
    }
    if (carryState)
    {
        return;
    }
    if ((this->_body->IsGrounded && ((this->_body->Velocity).Z <= 0.0f)))
    {
        if (::System::Obj_HasFlag(::ProjectZ::InGame::GameObjects::Base::Systems::SystemBody::GetFieldState(this->_body), ::ProjectZ::InGame::Map::MapStates_FieldStates::DeepWater))
        {
            (this->_body->Velocity = (::Microsoft::Xna::Framework::Vector3((this->_body->VelocityTarget).X, (this->_body->VelocityTarget).Y, 0.0f) * 0.5f));
        }
        else
        {
            if ((!this->_railJump))
            {
                (this->_landedFromJump = true);
            }
        }
        (this->_jumpStartZPos = 0.0f);
        if ((!this->_railJump))
        {
            if ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::ChargeJumping))
            {
                (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Charging);
            }
            else
            {
                this->ReturnToIdle();
            }
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::UseToadstool() -> void {
    if (((((this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Rafting)) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Pushing)) && ((this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Swimming) || (!this->Map->Is2dMap))))
    {
        return;
    }
    ::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>* findWitch = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    int32_t boxSize = 14;
    ::ProjectZ::Base::Box interactionBox = ::ProjectZ::Base::Box(((this->EntityPosition->get_X() + ((this->_walkDirection->at(this->Direction)).X * (((this->get_BodyRectangle()).Width / 2.0f) + static_cast<float>((boxSize / 2))))) - static_cast<float>((boxSize / 2))), ((((this->get_BodyRectangle()).get_Center()).Y + ((this->_walkDirection->at(this->Direction)).Y * (((this->get_BodyRectangle()).Height / 2.0f) + static_cast<float>((boxSize / 2))))) - static_cast<float>((boxSize / 2))), 0.0f, static_cast<float>(boxSize), static_cast<float>(boxSize), 16.0f);
    this->Map->Objects->GetComponentList(findWitch, static_cast<int32_t>((interactionBox).X), static_cast<int32_t>((interactionBox).Y), static_cast<int32_t>((interactionBox).Width), static_cast<int32_t>((interactionBox).Height), ::ProjectZ::InGame::GameObjects::Base::Components::InteractComponent::Mask);
    for (::ProjectZ::InGame::GameObjects::Base::GameObject* obj : ::System::iter(*(findWitch)))
    {
        ::ProjectZ::InGame::GameObjects::NPCs::ObjPerson* theWitch{};
        if (((((theWitch = dynamic_cast<::ProjectZ::InGame::GameObjects::NPCs::ObjPerson*>(obj)) != nullptr)) && ::System::String::op_Equality(theWitch->get_PersonID(), __S(2881))))
        {
            ::Microsoft::Xna::Framework::Vector2 dotWitch = (theWitch->EntityPosition->get_Position() - this->EntityPosition->get_Position());
            if ((::Microsoft::Xna::Framework::Vector2::Dot(dotWitch, this->_walkDirection->at(this->Direction)) > 15.0f))
            {
                continue;
            }
            ::ProjectZ::Base::RectangleF witchRect = (theWitch->get_Body()->BodyBox->Box).Rectangle();
            float checkRectX = ((this->EntityPosition->get_X() + ((this->_walkDirection->at(this->Direction)).X * ((this->_body->get_Width() / 2.0f) + 5.0f))) - 1.0f);
            float checkRectY = (((this->EntityPosition->get_Y() - (this->_body->get_Height() / 2.0f)) + ((this->_walkDirection->at(this->Direction)).Y * ((this->_body->get_Height() / 2.0f) + 5.0f))) - 1.0f);
            ::ProjectZ::Base::RectangleF _checkRectangle = ::ProjectZ::Base::RectangleF(checkRectX, checkRectY, 2.0f, 2.0f);
            if ((!(_checkRectangle).Intersects(witchRect)))
            {
                continue;
            }
            theWitch->ForceInteract();
            return;
        }
    }
    (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::ShowToadstool);
    this->Animation->Play_s(__S(2874));
    ::ProjectZ::Game1::GameManager->StartDialogPath(__S(2882));
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::UsePowder() -> void {
    if ((((((this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Jumping)) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Rafting)) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Pushing)) && ((this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Swimming) || (!this->Map->Is2dMap))))
    {
        return;
    }
    if ((!::ProjectZ::Game1::GameManager->RemoveItem(__S(83), 1)))
    {
        return;
    }
    int32_t direction = this->GetCorrectDirection(this->Direction);
    ::Microsoft::Xna::Framework::Vector2 spawnPosition = (::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), this->EntityPosition->get_Y()) + this->_powderOffset->at(direction));
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjPowder>())->__ctor(this->Map, (spawnPosition).X, (spawnPosition).Y, this->EntityPosition->Z, true)));
    if ((this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Jumping))
    {
        this->StopRaft();
        (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Powdering);
        this->Animation->Play_s(::System::String::Concat(__S(2565), ::System::ToStr(direction)));
    }
    ::ProjectZ::Game1::GameManager->StartDialogPath(__S(2883));
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::UseBomb(bool autoPickup) -> void {
    if (this->_railJump)
    {
        return;
    }
    if ((static_cast<::System::Object*>(this->_carriedGameObject) != static_cast<::System::Object*>(nullptr)))
    {
        this->ThrowCarriedObject();
        return;
    }
    if (((((((!autoPickup) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle)) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Rafting)) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Pushing)) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Jumping)) && ((this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Swimming) || (!this->Map->Is2dMap))))
    {
        return;
    }
    float bombRectX = ((this->EntityPosition->get_X() + ((this->_walkDirection->at(this->Direction)).X * (this->_body->get_Width() / 2.0f))) - 4.0f);
    float bombRectY = (((this->EntityPosition->get_Y() - (this->_body->get_Height() / 2.0f)) + ((this->_walkDirection->at(this->Direction)).Y * (this->_body->get_Height() / 2.0f))) - 4.0f);
    int32_t bombRectW = 8;
    int32_t bombRectH = 8;
    ::ProjectZ::Base::RectangleF _bombGrabRectangle = ::ProjectZ::Base::RectangleF(bombRectX, bombRectY, static_cast<float>(bombRectW), static_cast<float>(bombRectH));
    if (this->_body->IsGrounded)
    {
        for (::ProjectZ::InGame::GameObjects::Things::ObjBomb* objBomb : ::System::iter(*(this->BombList)))
        {
            ::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent* carriableComponent = dynamic_cast<::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent*>(objBomb->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent::Index));
            if (((!carriableComponent->IsActive) || (!(carriableComponent->Rectangle->Rectangle).Intersects(_bombGrabRectangle))))
            {
                continue;
            }
            { auto __t1 = carriableComponent; if (__t1 != nullptr) { { auto __t2 = __t1->StartGrabbing; if (__t2 != nullptr) { __t2->Invoke(); } }; } };
            this->StartPickup(carriableComponent);
            this->Animation->Play_s(::System::String::Concat(__S(2860), ::System::ToStr(this->Direction)));
            return;
        }
    }
    if ((this->BombList->get_Count() > 0))
    {
        for (::ProjectZ::InGame::GameObjects::Things::ObjBomb* objBomb : ::System::iter(*(::System::Linq::Enumerable::ToList<::ProjectZ::InGame::GameObjects::Things::ObjBomb*>(static_cast<::System::Collections::Generic::IEnumerable<::ProjectZ::InGame::GameObjects::Things::ObjBomb*>*>(this->BombList)))))
        {
            if (objBomb->get_RemoteBombs())
            {
                objBomb->Explode();
                return;
            }
        }
    }
    if ((!::ProjectZ::Game1::GameManager->RemoveItem(__S(85), 1)))
    {
        if ((!::ProjectZ::Game1::AudioManager->IsPlaying(__S(35))))
        {
            ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(35), true, 1.0f, 0.0f, false, 0.0f);
        }
        return;
    }
    int32_t direction = this->GetCorrectDirection(this->Direction);
    ::Microsoft::Xna::Framework::Vector2 spawnPosition = (::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), this->EntityPosition->get_Y()) + this->_bombOffset->at(direction));
    ::ProjectZ::InGame::GameObjects::Things::ObjBomb* bombObject = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjBomb>())->__ctor(this->Map, (spawnPosition).X, (spawnPosition).Y, true, false, 2000, 1.75f);
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(bombObject));
    (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Bombing);
    this->Animation->Play_s(::System::String::Concat(__S(2565), ::System::ToStr(direction)));
    if (((bombObject->get_AutoPickup() && (!autoPickup)) && this->_body->IsGrounded))
    {
        this->UseBomb(true);
    }
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::UseArrow() -> void {
    if (((((((this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Jumping)) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Rafting)) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Bombing)) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Pushing)) && ((this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Swimming) || (!this->Map->Is2dMap))))
    {
        return;
    }
    if ((!::ProjectZ::Game1::GameManager->RemoveItem(__S(79), 1)))
    {
        if ((!::ProjectZ::Game1::AudioManager->IsPlaying(__S(35))))
        {
            ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(35), true, 1.0f, 0.0f, false, 0.0f);
        }
        return;
    }
    int32_t direction = this->GetCorrectDirection(this->Direction);
    ::ProjectZ::InGame::GameObjects::Things::ObjArrow* arrow = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjArrow>())->__ctor(this->Map, this->EntityPosition, this->_arrowOffset->at(direction), direction);
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(arrow));
    this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(arrow));
    if ((this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Jumping))
    {
        this->StopRaft();
        (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Powdering);
        this->Animation->Play_s(::System::String::Concat(__S(2565), ::System::ToStr(direction)));
    }
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1064), true, 1.0f, 0.0f, false, 0.0f);
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::UseShovel() -> void {
    if (((this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle) || this->_isClimbing))
    {
        return;
    }
    (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Digging);
    (this->_hasDug = false);
    this->Animation->Play_s(::System::String::Concat(__S(2884), ::System::ToStr(this->Direction)));
    (this->_digPosition = ::Microsoft::Xna::Framework::Point(static_cast<int32_t>(((this->EntityPosition->get_X() + (this->_shovelOffset->at(this->Direction)).X) / static_cast<float>(::ProjectZ::InGame::Things::Values::TileSize))), static_cast<int32_t>(((this->EntityPosition->get_Y() + (this->_shovelOffset->at(this->Direction)).Y) / static_cast<float>(::ProjectZ::InGame::Things::Values::TileSize)))));
    (this->_canDig = this->Map->CanDig(this->_digPosition));
    if (this->_canDig)
    {
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(2885), true, 1.0f, 0.0f, false, 0.0f);
    }
    else
    {
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(238), true, 1.0f, 0.0f, false, 0.0f);
    }
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::UpdateDigging() -> void {
    if (((this->Animation->get_CurrentFrameIndex() > 0) && (!this->_hasDug)))
    {
        (this->_hasDug = true);
        if (this->_canDig)
        {
            this->Map->Dig(this->_digPosition, this->EntityPosition->get_Position(), this->Direction);
        }
    }
    if ((!this->Animation->IsPlaying))
    {
        (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle);
    }
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::UseBracelet() -> void {
    (this->_braceletThrowLock = false);
    if (((((static_cast<::System::Object*>(this->_carriedComponent) == static_cast<::System::Object*>(nullptr)) || (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Carrying)) || (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Attacking)) || (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Jumping)))
    {
        return;
    }
    if ((!this->_railJump))
    {
        this->ThrowCarriedObject();
    }
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::ReleaseBracelet() -> void {
    (this->_braceletThrowLock = false);
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::GetGrabRectangle(int32_t dir, float size) -> ::ProjectZ::Base::RectangleF {
    float bias = 0.16f;
    float recX = (((this->EntityPosition->get_X() + ((this->_walkDirection->at(dir)).X * (this->_body->get_Width() / 2.0f))) - 1.0f) - (bias / 2.0f));
    float recY = ((((this->EntityPosition->get_Y() - (this->_body->get_Height() / 2.0f)) + ((this->_walkDirection->at(dir)).Y * (this->_body->get_Height() / 2.0f))) - 1.0f) - (bias / 2.0f));
    return ::ProjectZ::Base::RectangleF(recX, recY, (::System::Math::Min(size, 3.0f) + bias), (size + bias));
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::HoldBracelet() -> void {
    if (this->_braceletThrowLock)
    {
        return;
    }
    if (((((this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Pushing)) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Swimming)) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Throwing)))
    {
        return;
    }
    ::ProjectZ::InGame::GameObjects::Base::GameObject* grabbedObject = static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(nullptr);
    if (((static_cast<::System::Object*>(this->_carriedComponent) == static_cast<::System::Object*>(nullptr)) && (static_cast<::System::Object*>(this->_instantPickupObject) == static_cast<::System::Object*>(nullptr))))
    {
        if (this->Map->Is2dMap)
        {
            (this->GrabRectangle = this->GetGrabRectangle(this->Direction, 8.0f));
            (grabbedObject = this->Map->Objects->GetCarryableObjects(this->GrabRectangle));
            ::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent* carriableComponent2D = dynamic_cast<::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::Component* { auto __t1 = grabbedObject; return __t1 != nullptr ? (::ProjectZ::InGame::GameObjects::Base::Components::Component*)([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::Component* { auto __t2 = __t1->Components; return __t2 != nullptr ? (::ProjectZ::InGame::GameObjects::Base::Components::Component*)__t2->at(::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent::Index) : static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(nullptr); }()) : static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(nullptr); }()));
            if (((static_cast<::System::Object*>(carriableComponent2D) == static_cast<::System::Object*>(nullptr)) || (!carriableComponent2D->IsInstant)))
            {
                (this->GrabRectangle = this->GetGrabRectangle(this->Direction, 2.0f));
                (grabbedObject = this->Map->Objects->GetCarryableObjects(this->GrabRectangle));
            }
        }
        else
        {
            (this->GrabRectangle = this->GetGrabRectangle(this->Direction, 2.0f));
            (grabbedObject = this->Map->Objects->GetCarryableObjects(this->GrabRectangle));
        }
        if ((static_cast<::System::Object*>(grabbedObject) != static_cast<::System::Object*>(nullptr)))
        {
            ::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent* carriableComponent = dynamic_cast<::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::Component* { auto __t3 = grabbedObject; return __t3 != nullptr ? (::ProjectZ::InGame::GameObjects::Base::Components::Component*)([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::Component* { auto __t4 = __t3->Components; return __t4 != nullptr ? (::ProjectZ::InGame::GameObjects::Base::Components::Component*)__t4->at(::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent::Index) : static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(nullptr); }()) : static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(nullptr); }()));
            if (((static_cast<::System::Object*>(carriableComponent) == static_cast<::System::Object*>(nullptr)) || (carriableComponent->Thrown == true)))
            {
                return;
            }
            ::ProjectZ::InGame::GameObjects::NPCs::ObjCock* cock{};
            if ((((cock = dynamic_cast<::ProjectZ::InGame::GameObjects::NPCs::ObjCock*>(grabbedObject)) != nullptr)))
            {
                if ((cock->EntityPosition->Z > 8.0f))
                {
                    return;
                }
            }
            if (carriableComponent->IsActive)
            {
                if ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Swimming))
                {
                    if ((!((dynamic_cast<::ProjectZ::InGame::GameObjects::NPCs::ObjCock*>(grabbedObject) != nullptr))))
                    {
                        return;
                    }
                    (this->_swimRoosterPickup = true);
                }
                (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Grabbing);
                if (((!carriableComponent->IsHeavy) || (::ProjectZ::Game1::GameManager->StoneGrabberLevel > 1)))
                {
                    { auto __t5 = carriableComponent; if (__t5 != nullptr) { { auto __t6 = __t5->StartGrabbing; if (__t6 != nullptr) { __t6->Invoke(); } }; } };
                }
            }
        }
    }
    if (this->_wasPulling)
    {
        (this->_pullCounter += ::ProjectZ::Game1::DeltaTime);
    }
    else
    {
        (this->_pullCounter = 0.0f);
    }
    if ((static_cast<::System::Object*>(this->_instantPickupObject) != static_cast<::System::Object*>(nullptr)))
    {
        (grabbedObject = this->_instantPickupObject);
    }
    if (((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Grabbing) || this->_instantPickup))
    {
        ::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent* carriableComponent = dynamic_cast<::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent*>(grabbedObject->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent::Index));
        if (((static_cast<::System::Object*>(carriableComponent) == static_cast<::System::Object*>(nullptr)) || (!carriableComponent->IsActive)))
        {
            (this->_instantPickupObject = static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(nullptr));
            (this->_instantPickup = false);
            (this->_pullCounter = 0.0f);
            (this->_isPulling = false);
            (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle);
            return;
        }
        if ((!this->_instantPickup))
        {
            bool canLiftWeight = ((!carriableComponent->IsHeavy) || (::ProjectZ::Game1::GameManager->StoneGrabberLevel > 1));
            bool playerEnabled = (this->bracelet_fast_pickup && canLiftWeight);
            bool isInstantType = carriableComponent->IsInstant;
            if (((!carriableComponent->IsCollision) && (playerEnabled || isInstantType)))
            {
                (this->_instantPickupObject = grabbedObject);
                (this->_instantPickup = true);
            }
        }
        ::Microsoft::Xna::Framework::Vector2 moveVec = ::ProjectZ::InGame::Controls::ControlHandler::GetMoveVector2();
        if ((([&]() -> ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2)>* { auto __t7 = carriableComponent; return __t7 != nullptr ? (::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2)>*)__t7->Pull : static_cast<::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2)>*>(nullptr); }()) != static_cast<::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2)>*>(nullptr)))
        {
            ::Microsoft::Xna::Framework::Vector2 pullVector = ((this->_pullCounter > 0.0f) ? moveVec : ::Microsoft::Xna::Framework::Vector2::get_Zero());
            if (((!carriableComponent->Pull->Invoke(pullVector)) && (this->_pullCounter < 0.0f)))
            {
                (this->_pullCounter = -133.0f);
            }
        }
        if (((static_cast<double>((moveVec).Length()) > 0.5) || this->_instantPickup))
        {
            int32_t moveDir = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::GetDirection(moveVec, 3.926991f);
            if (((this->ReverseDirection(moveDir) == this->Direction) || this->_instantPickup))
            {
                if ((this->_pullCounter >= 0.0f))
                {
                    (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Pulling);
                }
                (this->_isPulling = true);
                if (((!carriableComponent->IsHeavy) || (::ProjectZ::Game1::GameManager->StoneGrabberLevel > 1)))
                {
                    if (((this->_pullCounter >= 100.0f) && (static_cast<::System::Object*>(grabbedObject) != static_cast<::System::Object*>(nullptr))))
                    {
                        this->StartPickup(carriableComponent);
                        (this->_instantPickupObject = static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(nullptr));
                        (this->_instantPickup = false);
                    }
                    if (((this->_pullCounter > 400.0f) && carriableComponent->IsStruggle))
                    {
                        (this->_pullCounter = -133.0f);
                    }
                }
            }
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::UpdatePositionCarriedObject(::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition* newPosition) -> void {
    if ((static_cast<::System::Object*>(this->_carriedComponent) == static_cast<::System::Object*>(nullptr)))
    {
        return;
    }
    ::Microsoft::Xna::Framework::Vector3 targetPosition = ::Microsoft::Xna::Framework::Vector3(this->EntityPosition->get_X(), this->EntityPosition->get_Y(), (this->EntityPosition->Z + static_cast<float>(this->_carriedComponent->CarryHeight)));
    if ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::PreCarrying))
    {
        if ((this->_preCarryCounter >= 200.0f))
        {
            (this->_preCarryCounter = 200.0f);
            (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Carrying);
        }
        float pickupTime = (1.0f - ::System::MathF::Cos(((this->_preCarryCounter / 200.0f) * 1.5707964f)));
        ::Microsoft::Xna::Framework::Vector2 carryPositionXY = ::Microsoft::Xna::Framework::Vector2::Lerp(::Microsoft::Xna::Framework::Vector2((this->_carryStartPosition).X, (this->_carryStartPosition).Y), ::Microsoft::Xna::Framework::Vector2((targetPosition).X, (targetPosition).Y), (1.0f - ::System::MathF::Cos((pickupTime * 1.5707964f))));
        float carryPositionZ = ::Microsoft::Xna::Framework::MathHelper::Lerp((this->_carryStartPosition).Z, (targetPosition).Z, ::System::MathF::Sin((pickupTime * 1.5707964f)));
        if ((!this->_carriedComponent->UpdatePosition->Invoke(::Microsoft::Xna::Framework::Vector3((carryPositionXY).X, (carryPositionXY).Y, carryPositionZ))))
        {
            (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle);
            this->ReleaseCarriedObject();
        }
    }
    else
    {
        if ((!this->_isFlying))
        {
            if (((this->Direction % 2) == 0))
            {
                ((targetPosition).Z += static_cast<float>((this->_isWalking ? this->Animation->get_CurrentFrameIndex() : 1)));
            }
            else
            {
                if (this->Map->Is2dMap)
                {
                    ((targetPosition).Z += 1.0f);
                }
            }
            if ((!this->_carriedComponent->UpdatePosition->Invoke(targetPosition)))
            {
                (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle);
                this->ReleaseCarriedObject();
            }
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::ThrowCarriedObject() -> void {
    this->_carriedComponent->Throw->Invoke((this->_walkDirection->at(this->Direction) * 3.0f));
    this->RemoveCarriedObject();
    (this->_braceletThrowLock = true);
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1040), true, 1.0f, 0.0f, false, 0.0f);
    this->Animation->Play_s(::System::String::Concat(__S(899), ::System::ToStr(this->Direction)));
    (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Throwing);
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::StartPickup(::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent* carriableComponent) -> void {
    if ((([&]() -> ::System::Delegate<::Microsoft::Xna::Framework::Vector3()>* { auto __t1 = carriableComponent; return __t1 != nullptr ? (::System::Delegate<::Microsoft::Xna::Framework::Vector3()>*)__t1->Init : static_cast<::System::Delegate<::Microsoft::Xna::Framework::Vector3()>*>(nullptr); }()) == static_cast<::System::Delegate<::Microsoft::Xna::Framework::Vector3()>*>(nullptr)))
    {
        return;
    }
    if ((!carriableComponent->IsActive))
    {
        return;
    }
    (this->_carriedComponent = carriableComponent);
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(2886), true, 1.0f, 0.0f, false, 0.0f);
    (this->_carryStartPosition = this->_carriedComponent->Init->Invoke());
    (this->_carriedComponent->IsPickedUp = true);
    (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::PreCarrying);
    (this->_preCarryCounter = 0.0f);
    (this->_carriedGameObject = carriableComponent->Owner);
    (this->_carriedObjDrawComp = dynamic_cast<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent*>(carriableComponent->Owner->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index)));
    if ((static_cast<::System::Object*>(this->_carriedObjDrawComp) != static_cast<::System::Object*>(nullptr)))
    {
        (this->_carriedObjDrawComp->IsActive = false);
    }
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::ReleaseCarriedObject() -> void {
    if ((static_cast<::System::Object*>(this->_carriedComponent) == static_cast<::System::Object*>(nullptr)))
    {
        return;
    }
    this->_carriedComponent->Throw->Invoke(::Microsoft::Xna::Framework::Vector2(0.0f, 0.0f));
    this->RemoveCarriedObject();
    this->ReturnToIdle();
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::RemoveCarriedObject() -> void {
    (this->_carriedComponent->IsPickedUp = false);
    (this->_carriedComponent = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent*>(nullptr));
    (this->_carriedGameObject = static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(nullptr));
    if ((static_cast<::System::Object*>(this->_carriedObjDrawComp) != static_cast<::System::Object*>(nullptr)))
    {
        (this->_carriedObjDrawComp->IsActive = true);
        (this->_carriedObjDrawComp = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent*>(nullptr));
    }
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::UseHookshot() -> void {
    if ((this->_hookshotCooldown > 0.0f))
    {
        return;
    }
    if ((((((this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Rafting)) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Pushing)) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Hookshot)) && ((!this->Map->Is2dMap) || (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Swimming))))
    {
        return;
    }
    if (this->_hookshotActive)
    {
        this->Hookshot->ForceComeback();
        return;
    }
    (this->_hookshotActive = true);
    (this->_hookshotCounter = 0.0f);
    int32_t direction = this->GetCorrectDirection(this->Direction);
    int32_t hookshotDirection = ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Swimming) ? this->_swimDirection : direction);
    ::Microsoft::Xna::Framework::Vector3 spawnPosition = ::Microsoft::Xna::Framework::Vector3((this->EntityPosition->get_X() + (this->_hookshotOffset->at(hookshotDirection)).X), (this->EntityPosition->get_Y() + (this->_hookshotOffset->at(hookshotDirection)).Y), this->EntityPosition->Z);
    this->Hookshot->Start(this->Map, spawnPosition, ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::DirectionOffset->at(hookshotDirection));
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->Hookshot));
    this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->Hookshot));
    (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Hookshot);
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_body->HoleAbsorption = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_body->IgnoreHoles = true);
    this->StopRaft();
    this->Animation->Play_s(::System::String::Concat(__S(2565), ::System::ToStr(hookshotDirection)));
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::UpdateHookshot() -> void {
    if ((this->_hookshotCooldown > 0.0f))
    {
        (this->_hookshotCooldown -= ::ProjectZ::Game1::DeltaTime);
    }
    (this->_hookshotCounter += ::ProjectZ::Game1::DeltaTime);
    if ((this->_hookshotCounter > 1350.0f))
    {
        (this->_hookshotCounter = 0.0f);
        if (this->_hookshotActive)
        {
            (this->_hookshotActive = false);
            this->Hookshot->Despawn();
            this->ReturnToIdle();
            return;
        }
    }
    if ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Hookshot))
    {
        if (this->Hookshot->IsMoving)
        {
            return;
        }
        (this->_hookshotActive = false);
        (this->_hookshotCounter = 0.0f);
        (this->_hookshotCooldown = 75.0f);
        (this->_body->IgnoreHoles = false);
        this->ReturnToIdle();
    }
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::StartHookshotPull() -> void {
    (this->_hookshotPull = true);
    if (this->Map->Is2dMap)
    {
        ((this->_body->Velocity).Y = 0.0f);
        (this->_body->LastVelocityCollision = ::ProjectZ::InGame::Things::Values_BodyCollision::None);
    }
    if (((this->_body->CurrentFieldState & ::ProjectZ::InGame::Map::MapStates_FieldStates::UpperLevel) != static_cast<::ProjectZ::InGame::Map::MapStates_FieldStates>(0)))
    {
        (this->_body->IsGrounded = false);
        (this->_body->Level = ::ProjectZ::InGame::Map::MapStates::GetLevel(this->_body->CurrentFieldState));
    }
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::UpdateHookshotPull() -> bool {
    ::Microsoft::Xna::Framework::Vector2 distance = ((this->_body->BodyBox->Box).get_Center() - this->Hookshot->get_HookshotPosition()->get_Position());
    ::Microsoft::Xna::Framework::Vector2 pullVector = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::DirectionOffset->at(this->Direction);
    bool check01 = ((distance).Length() < ((distance + pullVector)).Length());
    bool check02 = ((this->_body->LastVelocityCollision != ::ProjectZ::InGame::Things::Values_BodyCollision::None) && ((this->_body->SlideOffset == ::Microsoft::Xna::Framework::Vector2::get_Zero()) || (this->_body->BodyBox->Box).Contains_Vector2(this->Hookshot->get_HookshotPosition()->get_Position())));
    bool check03 = this->IsDying();
    if (((check01 || check02) || check03))
    {
        (this->_hookshotPull = false);
        (this->_body->IgnoresZ = false);
        (this->_body->IgnoreHoles = false);
        (this->_body->Level = 0);
        return false;
    }
    (this->_body->VelocityTarget = (pullVector * 3.0f));
    return true;
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::UseBoomerang() -> void {
    if (((((((this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Jumping)) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Pushing)) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Rafting)) && ((this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Swimming) || (!this->Map->Is2dMap))) || (static_cast<::System::Object*>(this->Boomerang->Map) != static_cast<::System::Object*>(nullptr))))
    {
        return;
    }
    ::Microsoft::Xna::Framework::Vector3 spawnPosition = ::Microsoft::Xna::Framework::Vector3((this->EntityPosition->get_X() + (this->_boomerangOffset->at(this->Direction)).X), (this->EntityPosition->get_Y() + (this->_boomerangOffset->at(this->Direction)).Y), this->EntityPosition->Z);
    ::Microsoft::Xna::Framework::Vector2 boomerangVector = ::ProjectZ::InGame::Controls::ControlHandler::GetMoveVector2();
    if ((boomerangVector != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
    {
        (boomerangVector).Normalize();
    }
    else
    {
        (boomerangVector = this->_lastBaseMoveVelocity);
    }
    if ((boomerangVector != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
    {
        (boomerangVector).Normalize();
    }
    else
    {
        (boomerangVector = this->_walkDirection->at(this->Direction));
    }
    int32_t direction = this->GetCorrectDirection(this->Direction);
    this->Boomerang->Start(this->Map, spawnPosition, boomerangVector);
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->Boomerang));
    this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->Boomerang));
    if (((this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Jumping) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::ChargeJumping)))
    {
        (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Powdering);
        this->Animation->Play_s(::System::String::Concat(__S(2565), ::System::ToStr(direction)));
    }
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::UseMagicRod() -> void {
    if ((((((this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Rafting)) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Pushing)) && ((this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Swimming) || (!this->Map->Is2dMap))) && ((this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Jumping) || this->_railJump)))
    {
        return;
    }
    int32_t direction = this->GetCorrectDirection(this->Direction);
    ::ProjectZ::InGame::GameObjects::Things::ObjMagicRodShot* magicShot = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjMagicRodShot>())->__ctor(this->Map, this->EntityPosition, this->_magicRodOffset->at(direction), direction);
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(magicShot));
    this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(magicShot));
    (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::MagicRod);
    (this->_swordChargeCounter = this->sword_charge_time);
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(949), true, 1.0f, 0.0f, false, 0.0f);
    this->StopRaft();
    this->Animation->Play_s(::System::String::Concat(__S(2887), ::System::ToStr(direction)));
    this->PlayWeaponAnimation(__S(1403), direction);
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::UseOcarina() -> void {
    if (((((this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Pushing)) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Ocarina)) || this->_isClimbing))
    {
        return;
    }
    if ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Ocarina))
    {
        this->StopOcarina();
        return;
    }
    (this->_ocarinaNoteIndex = 0);
    (this->_ocarinaCounter = 0.0f);
    ::ProjectZ::Game1::AudioManager->PauseMusic();
    (::ProjectZ::Game1::AudioManager->MusicLocked = true);
    (this->_ocarinaSong = ::ProjectZ::Game1::GameManager->SelectedOcarinaSong);
    ::System::String* ocarinaSong = ([&]() -> ::System::String* {  auto __t1 = this->_ocarinaSong; {  if ((__t1 == 0)) return __S(2888); } {  if ((__t1 == 1)) return __S(2889); } {  if ((__t1 == 2)) return __S(2890); } {  if (true) return __S(2891); } return ::System::switch_fail<::System::String*>(); }());
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(ocarinaSong, true, 1.0f, 0.0f, false, 0.0f);
    (this->_preOcarinaDirection = this->Direction);
    (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Ocarina);
    (this->Direction = 3);
    this->Animation->Play_s(__S(111));
    (this->PreventDamageTimer = 8000.0f);
    this->FreezeAnimations(true);
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::StopOcarina() -> void {
    ::ProjectZ::Game1::AudioManager->StopSoundEffect(__S(2888));
    ::ProjectZ::Game1::AudioManager->StopSoundEffect(__S(2889));
    ::ProjectZ::Game1::AudioManager->StopSoundEffect(__S(2890));
    ::ProjectZ::Game1::AudioManager->StopSoundEffect(__S(2891));
    ::ProjectZ::Game1::AudioManager->PlayMusic(true);
    (::ProjectZ::Game1::AudioManager->MusicLocked = false);
    (this->PreventDamageTimer = 0.0f);
    (this->Direction = this->_preOcarinaDirection);
    (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle);
    this->FreezeAnimations(false);
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::UpdateOcarina() -> void {
    if ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Ocarina))
    {
        (::ProjectZ::Game1::GameManager->InGameOverlay->DisableInventoryToggle = true);
        if ((!this->Animation->IsPlaying))
        {
            this->FinishedOcarinaSong();
            return;
        }
        this->UpdateOcarinaAnimation();
    }
    else
    {
        if ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::OcarinaTeleport))
        {
            (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle);
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::StartOcarinaDuo() -> void {
    (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Ocarina);
    (this->_ocarinaNoteIndex = 0);
    (this->_ocarinaCounter = 0.0f);
    this->Animation->Play_s(__S(2892));
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::StopOcarinaDuo() -> void {
    (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle);
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::UpdateOcarinaAnimation() -> void {
    if ((this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Ocarina))
    {
        return;
    }
    (this->_ocarinaCounter += ::ProjectZ::Game1::DeltaTime);
    if ((this->_ocarinaCounter > static_cast<float>((100 + (this->_ocarinaNoteIndex * 910)))))
    {
        (this->_ocarinaNoteIndex++);
        int32_t dir = (((this->_ocarinaNoteIndex % 2) == 1) ? -1 : 1);
        ::ProjectZ::InGame::GameObjects::Things::ObjNote* objNote = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjNote>())->__ctor(this->Map, ::Microsoft::Xna::Framework::Vector2((this->EntityPosition->get_X() + static_cast<float>((dir * 7))), this->EntityPosition->get_Y()), dir);
        this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(objNote));
    }
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::FinishedOcarinaSong() -> void {
    (this->Direction = this->_preOcarinaDirection);
    (this->PreventDamageTimer = 200.0f);
    this->FreezeAnimations(false);
    (::ProjectZ::Game1::AudioManager->MusicLocked = false);
    if ((this->_ocarinaSong != 1))
    {
        ::ProjectZ::Game1::AudioManager->PlayMusic(true);
        ::System::String* mariaState = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(__S(442));
        if ((((static_cast<::System::Object*>(this->_objMarin) != static_cast<::System::Object*>(nullptr)) && this->_objMarin->get_IsActive()) && (::System::String::op_Equality(mariaState, __S(464)) || ::System::String::op_Equality(mariaState, __S(2684)))))
        {
            ::ProjectZ::Game1::GameManager->StartDialogPath(__S(2893));
        }
    }
    if ((this->_ocarinaSong == -1))
    {
        this->ReturnToIdle();
        ::ProjectZ::Game1::GameManager->StartDialogPath(__S(2894));
        return;
    }
    if ((this->_ocarinaSong == 1))
    {
        if ((((::ProjectZ::InGame::Things::GameSettings::MapTeleport >= 2) && (!this->Map->IsDungeon)) && (!this->Map->IsEgg)))
        {
            (this->ManboTeleport = true);
            ::ProjectZ::Game1::GameManager->InGameOverlay->StartSequence(__S(201));
            ::ProjectZ::Game1::AudioManager->PlayMusic(true);
            this->ReturnToIdle();
            return;
        }
        this->FreezeAnimations(true);
        (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::OcarinaTeleport);
        (this->MapTransitionStart = ::System::Nullable<::Microsoft::Xna::Framework::Vector2>((::Microsoft::Xna::Framework::Vector2)(this->EntityPosition->get_Position())));
        (this->MapTransitionEnd = ::System::Nullable<::Microsoft::Xna::Framework::Vector2>((::Microsoft::Xna::Framework::Vector2)(this->EntityPosition->get_Position())));
        (this->TransitionOutWalking = false);
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(2895), true, 1.0f, 0.0f, false, 0.0f);
        ::ProjectZ::InGame::GameSystems::MapTransitionSystem* transitionSystem = ::System::cast<::ProjectZ::InGame::GameSystems::MapTransitionSystem>(::ProjectZ::Game1::GameManager->GameSystems->get_Item(::System::TypeOf<::ProjectZ::InGame::GameSystems::MapTransitionSystem>()));
        transitionSystem->ResetTransition();
        if ((this->Map->IsDungeon || this->Map->IsEgg))
        {
            if (((this->SavePosition == ::Microsoft::Xna::Framework::Vector2(280.0f, 102.0f)) && ::System::String::op_Equality(this->SaveMap, __S(2663))))
            {
                (this->SavePosition = ::Microsoft::Xna::Framework::Vector2(576.0f, 1028.0f));
                (this->SaveMap = __S(1501));
            }
            this->SetNextMapPosition_Vector2(this->SavePosition);
            transitionSystem->AppendMapChange_s_s_b_b_Color_b(this->SaveMap, static_cast<::System::String*>(nullptr), false, false, ::Microsoft::Xna::Framework::Color::get_White(), true);
            (this->OcarinaDungeonTeleport = true);
        }
        else
        {
            transitionSystem->AppendMapChange_s_s_b_b_Color_b(__S(2663), __S(1505), false, false, ::Microsoft::Xna::Framework::Color::get_White(), true);
        }
        (transitionSystem->StartTeleportTransition = true);
        return;
    }
    this->ReturnToIdle();
    ::Microsoft::Xna::Framework::Rectangle field = this->CurrentField;
    this->_ocarinaList->Clear();
    this->Map->Objects->GetComponentList(this->_ocarinaList, (field).X, (field).Y, (field).Width, (field).Height, ::ProjectZ::InGame::GameObjects::Base::Components::OcarinaListenerComponent::Mask);
    for (::ProjectZ::InGame::GameObjects::Base::GameObject* objOcarinaListener : ::System::iter(*(this->_ocarinaList)))
    {
        ::ProjectZ::InGame::GameObjects::Base::Components::OcarinaListenerComponent* ocarinaComponent = ::System::cast<::ProjectZ::InGame::GameObjects::Base::Components::OcarinaListenerComponent>(objOcarinaListener->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::OcarinaListenerComponent::Index));
        if ((field).Contains(static_cast<int32_t>(objOcarinaListener->EntityPosition->get_X()), static_cast<int32_t>(objOcarinaListener->EntityPosition->get_Y())))
        {
            { auto __t1 = ocarinaComponent->OcarinaPlayedFunction; if (__t1 != nullptr) { __t1->Invoke(::ProjectZ::Game1::GameManager->SelectedOcarinaSong); } };
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::UsePegasusBoots() -> void {
    if ((bool)((!this->_bootsHolding) & this->_bootsRunning))
    {
        (this->_bootsStop = true);
    }
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::HoldPegasusBoots() -> void {
    (this->_bootsButtonHeld = true);
    if (((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::BootKnockback) || this->_isTrapped))
    {
        return;
    }
    (this->_bootsHolding = true);
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::GetCrystalSmashBox() -> ::ProjectZ::Base::Box {
    int32_t key = this->Direction;
    ::System::ValueTuple<int32_t, int32_t, int32_t, int32_t> offsets = ([&]() -> ::System::ValueTuple<int32_t, int32_t, int32_t, int32_t> {  auto __t1 = key; {  if ((__t1 == 1)) return ::System::ValueTuple<int32_t, int32_t, int32_t, int32_t>(-7, -16, 14, 5); } {  if ((__t1 == 2)) return ::System::ValueTuple<int32_t, int32_t, int32_t, int32_t>(5, -12, 5, 14); } {  if ((__t1 == 3)) return ::System::ValueTuple<int32_t, int32_t, int32_t, int32_t>(-7, 1, 14, 5); } {  if (true) return ::System::ValueTuple<int32_t, int32_t, int32_t, int32_t>(-10, -12, 5, 14); } return ::System::switch_fail<::System::ValueTuple<int32_t, int32_t, int32_t, int32_t>>(); }());
    int32_t xOff{};
    int32_t yOff{};
    int32_t wOff{};
    int32_t hOff{};
    ([&]() { auto __t2 = offsets; xOff = __t2.Item1; yOff = __t2.Item2; wOff = __t2.Item3; hOff = __t2.Item4; }());
    return ::ProjectZ::Base::Box((this->EntityPosition->get_X() + static_cast<float>(xOff)), (this->EntityPosition->get_Y() + static_cast<float>(yOff)), 4.0f, static_cast<float>(wOff), static_cast<float>(hOff), 4.0f);
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::UpdatePegasusBoots() -> void {
    (this->_bootsWasRunning = this->_bootsRunning);
    if (((((this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Blocking) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle)) || this->_isClimbing) || (this->Map->Is2dMap && ((this->Direction % 2) != 0))))
    {
        (this->_bootsHolding = false);
        (this->_bootsRunning = false);
        (this->_bootsCounter = 0.0f);
        return;
    }
    if ((this->_bootsStop && ((this->_body->Velocity).Length() < 0.25f)))
    {
        (this->_bootsStop = false);
        (this->_bootsRunning = false);
        (this->_bootsCounter = ((this->boots_charge_time >= 500.0f) ? (this->boots_charge_time - 300.0f) : ((this->boots_charge_time > 0.0f) ? (this->boots_charge_time / 2.0f) : this->boots_charge_time)));
        if (this->_bootsReset)
        {
            (this->_bootsReset = false);
            (this->_bootsCounter = 0.0f);
        }
    }
    if ((this->_bootsHolding || this->_bootsRunning))
    {
        float lastCounter = this->_bootsCounter;
        (this->_bootsCounter += ::ProjectZ::Game1::DeltaTime);
        if ((::System::fmod_(this->_bootsCounter, this->_bootsParticleTime) < ::System::fmod_(lastCounter, this->_bootsParticleTime)))
        {
            if (::System::Obj_HasFlag(this->_body->CurrentFieldState, ::ProjectZ::InGame::Map::MapStates_FieldStates::Water))
            {
                ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(692), true, 1.0f, 0.0f, false, 0.0f);
                ::ProjectZ::InGame::GameObjects::Effects::ObjAnimator* splashAnimator = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_i_i_s_s_b(this->_body->Owner->Map, 0, 0, 0, 3, 1, __S(702), __S(96), true);
                splashAnimator->EntityPosition->Set_Vector2(::Microsoft::Xna::Framework::Vector2(((this->_body->Position->get_X() + this->_body->get_OffsetX()) + (this->_body->get_Width() / 2.0f)), ((((this->_body->Position->get_Y() + this->_body->get_OffsetY()) + this->_body->get_Height()) - this->_body->Position->Z) - 3.0f)));
                this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(splashAnimator));
            }
            else
            {
                ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(703), true, 1.0f, 0.0f, false, 0.0f);
                ::ProjectZ::InGame::GameObjects::Effects::ObjAnimator* animator = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_i_i_s_s_b(this->Map, static_cast<int32_t>(this->EntityPosition->get_X()), static_cast<int32_t>((this->EntityPosition->get_Y() + 1.0f)), 0, (-1 - static_cast<int32_t>(this->EntityPosition->Z)), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(2450), __S(752), true);
                this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(animator));
            }
        }
        if (((!this->_bootsRunning) && (this->_bootsCounter > this->boots_charge_time)))
        {
            (this->_bootsLastDirection = this->Direction);
            (this->_bootsRunning = true);
            (this->_bootsWasRunning = true);
            (this->_bootsStop = false);
        }
        if (this->_bootsRunning)
        {
            (this->_crystalSmashBox = this->GetCrystalSmashBox());
        }
    }
    else
    {
        (this->_crystalSmashBox = ::ProjectZ::Base::Box::Empty);
        (this->_bootsCounter = 0.0f);
    }
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::UpdateStoreItemPosition(::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition* position) -> void {
    ((this->_storePickupPosition).X = (position->get_X() - (static_cast<float>(this->_storeItemWidth) / 2.0f)));
    ((this->_storePickupPosition).Y = (((position->get_Y() - this->EntityPosition->Z) - 14.0f) - static_cast<float>(this->_storeItemHeight)));
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::StartHoldingItem(::ProjectZ::InGame::Things::GameItem* item) -> void {
    (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::CarryingItem);
    (this->StoreItem = item);
    (this->_storeItemWidth = ((item->SourceRectangle).get_Value()).Width);
    (this->_storeItemHeight = ((item->SourceRectangle).get_Value()).Height);
    this->EntityPosition->AddPositionListener(::System::TypeOf<::ProjectZ::InGame::GameObjects::ObjLink>(), ([&]() { auto __t1 = this; return ::System::Delegate<void(::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition*)>::Method((intptr_t)2296, __t1, [__t1](::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition* __a0) -> void { __t1->UpdateStoreItemPosition(__a0); }); }()));
    this->UpdateStoreItemPosition(this->EntityPosition);
    ::ProjectZ::Game1::GameManager->SaveManager->SetString(__S(1645), __S(73));
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::StopHoldingItem() -> void {
    (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle);
    (this->StoreItem = static_cast<::ProjectZ::InGame::Things::GameItem*>(nullptr));
    this->EntityPosition->PositionChangedDict->Remove(::System::TypeOf<::ProjectZ::InGame::GameObjects::ObjLink>());
    ::ProjectZ::Game1::GameManager->SaveManager->SetString(__S(1645), __S(7));
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::StealItem() -> void {
    this->StopHoldingItem();
    ::ProjectZ::Game1::GameManager->SaveManager->SetString(__S(1646), __S(7));
    (::ProjectZ::Game1::GameManager->ThiefState = true);
    ::System::String* strItem = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(__S(74));
    ::System::String* strCount = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(__S(76));
    ::ProjectZ::InGame::Things::GameItemCollected* item = ([&]() -> ::ProjectZ::InGame::Things::GameItemCollected* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::Things::GameItemCollected>())->__ctor(strItem); (__t1->Count = ::System::Prim<int32_t>::Parse(strCount)); return __t1; }());
    this->PickUpItem(item, false, false, true);
    ::ProjectZ::Game1::GameManager->SaveManager->SetString(__S(1644), __S(73));
    (this->_showStealMessage = true);
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::UpdateFollower(bool mapInit) -> void {
    bool hasFollower = false;
    ::ProjectZ::InGame::Things::GameItemCollected* itemMarin = ::ProjectZ::Game1::GameManager->GetItem(__S(316));
    if (((static_cast<::System::Object*>(itemMarin) != static_cast<::System::Object*>(nullptr)) && (itemMarin->Count > 0)))
    {
        if (((!this->Followers->Contains(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObjectFollower*>(this->_objMarin))) && (!this->_objMarin->get_DungeonLeaveSequence())))
        {
            this->SpawnMarin();
        }
        else
        {
            this->Followers->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObjectFollower*>(this->_objMarin));
        }
        (hasFollower = true);
    }
    ::ProjectZ::InGame::Things::GameItemCollected* itemRooster = ::ProjectZ::Game1::GameManager->GetItem(__S(512));
    if (((static_cast<::System::Object*>(itemRooster) != static_cast<::System::Object*>(nullptr)) && (itemRooster->Count > 0)))
    {
        this->Followers->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObjectFollower*>(this->_objRooster));
        (hasFollower = true);
    }
    ::ProjectZ::InGame::Things::GameItemCollected* itemGhost = ::ProjectZ::Game1::GameManager->GetItem(__S(513));
    if (((static_cast<::System::Object*>(itemGhost) != static_cast<::System::Object*>(nullptr)) && (itemGhost->Count > 0)))
    {
        this->Followers->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObjectFollower*>(this->_objGhost));
        (hasFollower = true);
    }
    if (hasFollower)
    {
        for (::ProjectZ::InGame::GameObjects::Base::GameObjectFollower* follower : ::System::iter(*(this->Followers)))
        {
            if ((static_cast<::System::Object*>(follower->Map) != static_cast<::System::Object*>(this->Map)))
            {
                if ((mapInit && (this->NextMapPositionStart).HasValue))
                {
                    follower->EntityPosition->Set_Vector2((this->NextMapPositionStart).get_Value());
                }
                else
                {
                    follower->EntityPosition->Set_Vector2(this->EntityPosition->get_Position());
                }
                (follower->Map = this->Map);
                this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(follower));
            }
            this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(follower));
        }
    }
    else
    {
        if ((this->Followers->get_Count() > 0))
        {
            for (::ProjectZ::InGame::GameObjects::Base::GameObjectFollower* follower : ::System::iter(*(::System::Linq::Enumerable::ToList<::ProjectZ::InGame::GameObjects::Base::GameObjectFollower*>(static_cast<::System::Collections::Generic::IEnumerable<::ProjectZ::InGame::GameObjects::Base::GameObjectFollower*>*>(this->Followers)))))
            {
                this->Followers->Remove(follower);
                this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(follower));
            }
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::GetMarinSpawnOffset(int32_t direction, float distance) -> ::Microsoft::Xna::Framework::Vector2 {
    return ([&]() -> ::Microsoft::Xna::Framework::Vector2 {  auto __t1 = direction; {  if ((__t1 == 0)) return ::Microsoft::Xna::Framework::Vector2(distance, 0.0f); } {  if ((__t1 == 1)) return ::Microsoft::Xna::Framework::Vector2(0.0f, distance); } {  if ((__t1 == 2)) return ::Microsoft::Xna::Framework::Vector2((-distance), 0.0f); } {  if ((__t1 == 3)) return ::Microsoft::Xna::Framework::Vector2(0.0f, (-distance)); } {  if (true) return ::Microsoft::Xna::Framework::Vector2::get_Zero(); } return ::System::switch_fail<::Microsoft::Xna::Framework::Vector2>(); }());
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::SpawnMarin() -> void {
    ::Microsoft::Xna::Framework::Vector2 offset = ::ProjectZ::InGame::GameObjects::ObjLink::GetMarinSpawnOffset(this->Direction, 13.0f);
    ::Microsoft::Xna::Framework::Vector2 marinSpawnPos = (::Microsoft::Xna::Framework::Vector2(this->_body->Position->get_X(), this->_body->Position->get_Y()) + offset);
    (this->_objMarin = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::NPCs::ObjMarin>())->__ctor_Map_i_i(this->Map, static_cast<int32_t>(this->EntityPosition->get_X()), static_cast<int32_t>(this->EntityPosition->get_Y())));
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_objMarin));
    this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_objMarin));
    this->_objMarin->SetPosition(marinSpawnPos);
    this->_objMarin->SetFacingDirection(this->Direction);
    this->Followers->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObjectFollower*>(this->_objMarin));
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::UpdateGhostSpawn() -> void {
    if (((!this->_spawnGhost) || (!this->Map->IsOverworld)))
    {
        return;
    }
    ::Microsoft::Xna::Framework::Vector2 dungeonEntryPosition = ::Microsoft::Xna::Framework::Vector2(1840.0f, 272.0f);
    ::Microsoft::Xna::Framework::Vector2 distance = (this->get_Position() - dungeonEntryPosition);
    if (((::System::MathF::Abs((distance).X) > 512.0f) || (::System::MathF::Abs((distance).Y) > 256.0f)))
    {
        (this->_spawnGhost = false);
        ::ProjectZ::Game1::GameManager->SaveManager->RemoveString(__S(2835));
        ([&]() { auto __t1 = ::ProjectZ::Game1::GameManager; auto __t2 = ([&]() -> ::ProjectZ::InGame::Things::GameItemCollected* { auto __t3 = (::System::gc_alloc<::ProjectZ::InGame::Things::GameItemCollected>())->__ctor(__S(513)); (__t3->Count = 1); return __t3; }()); auto __t4 = 0; auto __t5 = true; auto __t6 = false; __t1->CollectItem(__t2, __t4, __t5, __t6); }());
        this->UpdateFollower(false);
        this->_objGhost->StartFollowing();
    }
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::StartFlying(::ProjectZ::InGame::GameObjects::NPCs::ObjCock* objCock) -> void {
    (this->_isFlying = true);
    (this->_wasFlying = false);
    (this->_objRooster = objCock);
    (this->_flyStartZPos = ::System::MathF::Truncate(this->EntityPosition->Z));
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::StopFlying(::Microsoft::Xna::Framework::Vector2 velocity) -> void {
    (this->_isFlying = false);
    (this->_wasFlying = true);
    (this->_body->IgnoresZ = false);
    (this->_body->IsGrounded = false);
    (this->_body->JumpStartHeight = 0.0f);
    (this->_flyStartZPos = 0.0f);
    (this->_lastMoveVelocity = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    if ((static_cast<::System::Object*>(this->_objRooster) != static_cast<::System::Object*>(nullptr)))
    {
        this->_objRooster->StopFlying();
    }
    (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3(((velocity).X * 4.0f), ((velocity).Y * 4.0f), 0.0f));
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::UpdateFlying() -> void {
    if ((this->_isFlying && (static_cast<::System::Object*>(this->_objRooster) != static_cast<::System::Object*>(nullptr))))
    {
        this->_objRooster->PauseFlying(::ProjectZ::InGame::Map::MapManager::Camera->get_FieldScrolling());
        if (::ProjectZ::InGame::Map::MapManager::Camera->get_FieldScrolling())
        {
            return;
        }
    }
    if (this->IsFlying())
    {
        ::Microsoft::Xna::Framework::Vector2 moveVelocity = (::ProjectZ::InGame::Controls::ControlHandler::GetMoveVector2() + (this->_hitVelocity * 3.0f));
        float moveVelocityLength = (moveVelocity).Length();
        if ((moveVelocityLength > 1.0f))
        {
            (moveVelocity).Normalize();
        }
        if ((moveVelocityLength > 0.0f))
        {
            this->_objRooster->TargetVelocity(moveVelocity, this->_flyingSpeed, this->Direction);
            int32_t vectorDirection = this->ToDirection(moveVelocity);
            (this->Direction = vectorDirection);
        }
    }
    if ((((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle) && this->_body->IsGrounded) && this->_wasFlying))
    {
        ::ProjectZ::InGame::Map::MapStates_FieldStates fieldState = ::ProjectZ::InGame::GameObjects::Base::Systems::SystemBody::GetFieldState(this->_body);
        if (::System::Obj_HasFlag(fieldState, ::ProjectZ::InGame::Map::MapStates_FieldStates::DeepWater))
        {
            (this->_body->Velocity = (this->_body->Velocity * 0.5f));
        }
        else
        {
            (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3::get_Zero());
        }
        (this->_wasFlying = false);
    }
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::UpdateSaveLocation() -> void {
    (this->SaveMap = this->Map->MapName);
    (this->SavePosition = this->EntityPosition->get_Position());
    (this->SaveDirection = this->Direction);
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::StartIntro() -> void {
    ::ProjectZ::Game1::AudioManager->SetMusic(27, 2, true);
    (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Intro);
    this->Animation->Play_s(__S(2896));
    (this->NextMapPositionStart = ::System::Nullable<::Microsoft::Xna::Framework::Vector2>{});
    (this->NextMapPositionEnd = ::System::Nullable<::Microsoft::Xna::Framework::Vector2>{});
    this->SetPosition(::Microsoft::Xna::Framework::Vector2(56.0f, 51.0f));
    ::ProjectZ::InGame::Map::MapManager::Camera->ForceUpdate(::ProjectZ::Game1::GameManager->MapManager->GetCameraTarget());
    (this->SaveMap = this->Map->MapName);
    (this->SavePosition = ::Microsoft::Xna::Framework::Vector2(70.0f, 70.0f));
    (this->SaveDirection = 3);
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::UpdateIntro() -> void {
    if ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Intro))
    {
        ::Microsoft::Xna::Framework::Vector2 walkVelocity = ::ProjectZ::InGame::Controls::ControlHandler::GetMoveVector2();
        (::ProjectZ::Game1::GameManager->InGameOverlay->DisableInventoryToggle = true);
        if (((::System::String::op_Equality(this->Animation->get_CurrentAnimation()->Id, __S(1548)) && (!::ProjectZ::Game1::GameManager->InGameOverlay->TextboxOverlay->IsOpen)) && ((walkVelocity).Length() > 0.0f)))
        {
            (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle);
            (this->Direction = 2);
            this->StartRailJump((this->EntityPosition->get_Position() + ::Microsoft::Xna::Framework::Vector2(12.0f, 4.0f)), 1.0f, 1.0f, 0.0f);
            this->Animation->Play_s(__S(2897));
            ::ProjectZ::Game1::GameManager->SaveManager->SetString(__S(1547), __S(73));
        }
        return;
    }
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::InitGame() -> void {
    this->Animation->Play_s(::System::String::Concat((this->CarryShield ? __S(2898) : __S(1132)), ::System::ToStr(this->Direction)));
    (this->SpriteTransparency = 1.0f);
    (this->NextMapFallStart = false);
    (this->NextMapFallRotateStart = false);
    (::ProjectZ::Game1::GameManager->SwordLevel = 0);
    (::ProjectZ::Game1::GameManager->ShieldLevel = 0);
    (::ProjectZ::Game1::GameManager->StoneGrabberLevel = 0);
    (::ProjectZ::Game1::GameManager->SelectedOcarinaSong = -1);
    (::ProjectZ::Game1::GameManager->OcarinaSongs->at(0) = 0);
    (::ProjectZ::Game1::GameManager->OcarinaSongs->at(1) = 0);
    (::ProjectZ::Game1::GameManager->OcarinaSongs->at(2) = 0);
    (::ProjectZ::Game1::GameManager->HasMagnifyingLens = false);
    (this->_spawnGhost = false);
    (this->HasFlippers = false);
    (this->StoreItem = static_cast<::ProjectZ::InGame::Things::GameItem*>(nullptr));
    (this->_body->IsActive = true);
    (this->_forceWalking = false);
    (this->_objMarin = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::NPCs::ObjMarin>())->__ctor_Map_i_i(this->Map, 0, 0));
    (this->_objRooster = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::NPCs::ObjCock>())->__ctor_Map_i_i_s(this->Map, 0, 0, static_cast<::System::String*>(nullptr)));
    (this->_objGhost = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::NPCs::ObjGhost>())->__ctor_Map_i_i(this->Map, 0, 0));
    this->MapInit();
    (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle);
    (::ProjectZ::Game1::InProgress = true);
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::InitEnabledCheats() -> void {
    if (::ProjectZ::InGame::Things::GameSettings::ChNoClipping)
    {
        ::ProjectZ::InGame::GameSystems::CheatSystem::ToggleNoClipping();
    }
    if (::ProjectZ::InGame::Things::GameSettings::ChGiveAllItems)
    {
        ::ProjectZ::InGame::GameSystems::CheatSystem::EnableGiveAllItems();
    }
    else
    {
        ::ProjectZ::InGame::GameSystems::CheatSystem::RestoreMissingTrackedItems();
    }
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::MapInit() -> void {
    if (((!this->IsSwimmingState()) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::OcarinaTeleport)))
    {
        (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle);
    }
    this->Hookshot->Reset();
    (this->_hookshotPull = false);
    (this->_railJump = false);
    this->set_IsVisible(true);
    (this->_fieldCrossDirection = -1);
    (this->_wasFieldScrolling = false);
    (this->_fieldSyncPending = true);
    (this->_lastFieldCheckPosition = this->EntityPosition->get_Position());
    (this->_fieldChangePending = false);
    (this->_scrollDirection = this->Direction);
    (this->_isRafting = false);
    (this->_isFlying = false);
    (this->_wasFlying = false);
    (this->_isClimbing = false);
    (this->_isTrapped = false);
    (this->_shadowComponent->IsActive = true);
    (this->_isGrabbed = false);
    (this->ShowItem = static_cast<::ProjectZ::InGame::Things::GameItem*>(nullptr));
    (this->_collectedShowItem = static_cast<::ProjectZ::InGame::Things::GameItemCollected*>(nullptr));
    this->Followers->Clear();
    (this->_hitRepelTime = 0.0);
    (this->_hitParticleTime = 0.0);
    (this->_hitCount = 0.0);
    (this->_sprite->SpriteShader = static_cast<::ProjectZ::InGame::Graphics::SpriteShader*>(nullptr));
    (this->_moveVelocity = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_lastMoveVelocity = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_hitVelocity = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3::get_Zero());
    (this->_body->IgnoreHoles = false);
    (this->_body->DeepWaterOffset = -3);
    (this->_body->Level = 0);
    (this->_body->IsGrounded = true);
    (this->_body->CornerCorrection = (!this->Is2DMode));
    (this->_bootsHolding = false);
    (this->_bootsRunning = false);
    (this->_bootsCounter = 0.0f);
    (this->_carriedGameObject = static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(nullptr));
    (this->_carriedComponent = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent*>(nullptr));
    (this->_carriedObjDrawComp = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent*>(nullptr));
    (this->_drawInstrumentEffect = false);
    (this->_diveCounter = 0.0f);
    (this->_swimVelocity = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_inWater = false);
    (this->_pickupWhileSwimming = false);
    (this->PreventDamageTimer = 0.0f);
    if (this->NextMapFallStart)
    {
        (this->EntityPosition->Z = 64.0f);
        ((this->_body->Velocity).Z = -3.75f);
        (this->_body->IgnoresZ = false);
        (this->_body->JumpStartHeight = this->EntityPosition->Z);
        (this->NextMapFallStart = false);
    }
    if (this->NextMapFallRotateStart)
    {
        (this->EntityPosition->Z = 160.0f);
        ((this->_body->Velocity).Z = -3.75f);
        (this->_body->IgnoresZ = false);
        (this->_body->IsGrounded = false);
        (this->_body->JumpStartHeight = this->EntityPosition->Z);
        (this->_fallEntryCounter = 0.0);
        (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::FallRotateEntry);
        (this->NextMapFallRotateStart = false);
    }
    if ((this->NextMapPositionEnd).HasValue)
    {
        this->SetHoleResetPosition_Vector3(::Microsoft::Xna::Framework::Vector3(((this->NextMapPositionEnd).get_Value()).X, ((this->NextMapPositionEnd).get_Value()).Y, 0.0f));
    }
    if (this->Is2DMode)
    {
        this->MapInit2D();
    }
    if (((static_cast<::System::Object*>(this->Map) != static_cast<::System::Object*>(nullptr)) && (static_cast<::System::Object*>(this->_previousMap) != static_cast<::System::Object*>(nullptr))))
    {
        bool isOverworld = (this->Map->IsOverworld || this->_previousMap->IsOverworld);
        bool mapIsCave = (this->Map->IsCave || this->_previousMap->IsCave);
        bool mapIsDungeon = ((this->Map->IsDungeon || this->Map->IsCastle) || this->Map->IsEgg);
        if ((isOverworld || ((!mapIsCave) && (!mapIsDungeon))))
        {
            ::ProjectZ::Game1::AudioManager->StopGuardianAcorn();
            ::ProjectZ::Game1::AudioManager->StopPieceOfPower();
        }
    }
    if ((((static_cast<::System::Object*>(this->Map) != static_cast<::System::Object*>(nullptr)) && this->Map->IsDungeon) || !::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s_s(__S(1381), __S(7)), __S(73))))
    {
        (this->_objBowWow = static_cast<::ProjectZ::InGame::GameObjects::NPCs::ObjBowWow*>(nullptr));
    }
    if ((static_cast<::System::Object*>(this->Map) != static_cast<::System::Object*>(nullptr)))
    {
        (this->_body->CollisionTypes = ((::ProjectZ::InGame::Things::GameSettings::ChNoClipping && (!this->Map->Is2dMap)) ? static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(84) : static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(85)));
    }
    (::ProjectZ::Game1::GameManager->UseShockEffect = false);
    (::ProjectZ::Game1::AudioManager->MusicLocked = false);
    (::ProjectZ::InGame::Map::Camera::ForceClassic = false);
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::FinishLoadingMap(::ProjectZ::InGame::Map::Map* map) -> void {
    (this->Map = map);
    (this->Is2DMode = map->Is2dMap);
    (this->_body->EnableStepUp = this->Is2DMode);
    if ((this->NextMapPositionStart).HasValue)
    {
        this->SetPosition((this->NextMapPositionStart).get_Value());
    }
    this->MapInit();
    this->UpdateFollower(true);
    if ((this->Followers->get_Count() > 0))
    {
        for (::ProjectZ::InGame::GameObjects::Base::GameObjectFollower* follower : ::System::iter(*(this->Followers)))
        {
            follower->EntityPosition->Set_Vector2((this->NextMapPositionStart).get_Value());
        }
    }
    if ((static_cast<::System::Object*>(this->_spriteShadow) != static_cast<::System::Object*>(nullptr)))
    {
        this->_spriteShadow->EntityPosition->Set_Vector2((this->NextMapPositionStart).get_Value());
    }
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::Respawn() -> void {
    this->Animation->Play_s(::System::String::Concat((this->CarryShield ? __S(2898) : __S(1132)), ::System::ToStr(this->Direction)));
    (this->StoreItem = static_cast<::ProjectZ::InGame::Things::GameItem*>(nullptr));
    (this->_body->IsActive = true);
    int32_t hearts = 3;
    if ((::ProjectZ::Game1::GameManager->MaxHearts >= 14))
    {
        (hearts = 10);
    }
    else
    {
        if ((::ProjectZ::Game1::GameManager->MaxHearts >= 10))
        {
            (hearts = 7);
        }
        else
        {
            if ((::ProjectZ::Game1::GameManager->MaxHearts >= 6))
            {
                (hearts = 5);
            }
        }
    }
    (::ProjectZ::Game1::GameManager->CurrentHealth = (hearts * 4));
    (::ProjectZ::Game1::GameManager->DeathCount++);
    this->MapInit();
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::SetPosition(::Microsoft::Xna::Framework::Vector2 newPosition) -> void {
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    this->EntityPosition->Set_Vector2(::Microsoft::Xna::Framework::Vector2((newPosition).X, (newPosition).Y));
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::FreezePlayer() -> void {
    (this->UpdatePlayer = false);
    (this->_isWalking = false);
    (this->_bootsRunning = false);
    (this->_bootsHolding = false);
    if (((static_cast<::System::Object*>(this->Map) != static_cast<::System::Object*>(nullptr)) && (!this->Map->Is2dMap)))
    {
        ((this->_body->Velocity).X = 0.0f);
        ((this->_body->Velocity).Y = 0.0f);
        if ((this->IsJumpingState() || (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Powdering)))
        {
            (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle);
        }
    }
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_moveVelocity = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_hitVelocity = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_swimVelocity = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    if (this->IsPushingState())
    {
        (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle);
    }
    if (((static_cast<::System::Object*>(this->Map) != static_cast<::System::Object*>(nullptr)) && this->Map->Is2dMap))
    {
        this->UpdateAnimation2D();
    }
    else
    {
        this->UpdateAnimation();
    }
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::UpdateTeleporting() -> void {
    if ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Teleporting))
    {
        if (((this->_teleportCounterFull < 1250.0f) || (this->Direction <= 2)))
        {
            (this->_teleportCounter += ::ProjectZ::Game1::DeltaTime);
        }
        (this->_teleportCounterFull += ::ProjectZ::Game1::DeltaTime);
        float rotationSpeed = (150.0f - (static_cast<float>(::System::Math::Sin((static_cast<double>((this->_teleportCounterFull / 2000.0f)) * 3.141592653589793))) * 50.0f));
        if ((this->_teleportCounter > rotationSpeed))
        {
            (this->_teleportCounter -= rotationSpeed);
            (this->Direction = ((this->Direction + 1) % 4));
            this->UpdateAnimation();
        }
        ::ProjectZ::InGame::GameSystems::MapTransitionSystem* transitionSystem = ::System::cast<::ProjectZ::InGame::GameSystems::MapTransitionSystem>(::ProjectZ::Game1::GameManager->GameSystems->get_Item(::System::TypeOf<::ProjectZ::InGame::GameSystems::MapTransitionSystem>()));
        transitionSystem->ResetTransition();
        if (((this->_teleportState == 0) && (this->_teleportCounterFull >= 1250.0f)))
        {
            if ((static_cast<::System::Object*>(this->_teleporter) != static_cast<::System::Object*>(nullptr)))
            {
                (this->_teleportState = 1);
                this->EntityPosition->Set_Vector2(this->_teleporter->TeleportPosition);
                this->_teleporter->Lock();
                ::Microsoft::Xna::Framework::Vector2 goalPosition = ::ProjectZ::Game1::GameManager->MapManager->GetCameraTarget();
                ::ProjectZ::InGame::Map::MapManager::Camera->SoftUpdate(goalPosition);
            }
            else
            {
                if (((this->Direction == 3) && (this->_teleportCounterFull >= 1450.0f)))
                {
                    (this->MapTransitionStart = ::System::Nullable<::Microsoft::Xna::Framework::Vector2>((::Microsoft::Xna::Framework::Vector2)(this->EntityPosition->get_Position())));
                    (this->MapTransitionEnd = ::System::Nullable<::Microsoft::Xna::Framework::Vector2>((::Microsoft::Xna::Framework::Vector2)(this->EntityPosition->get_Position())));
                    (this->TransitionOutWalking = false);
                    transitionSystem->AppendMapChange_s_s_b_b_Color_b(this->_teleportMap, this->_teleporterId, false, true, ::Microsoft::Xna::Framework::Color::get_White(), true);
                }
            }
            transitionSystem->SetColorMode(::Microsoft::Xna::Framework::Color::get_White(), 1.0f, true);
        }
        float fadeOutTime = 250.0f;
        int32_t fadeoutStart = 1750;
        float fadeoutEnd = (1750.0f + fadeOutTime);
        if (((this->_teleportCounterFull >= 750.0f) && (this->_teleportCounterFull < 1250.0f)))
        {
            transitionSystem->SetColorMode(::Microsoft::Xna::Framework::Color::get_White(), ((this->_teleportCounterFull - 750.0f) / 500.0f), true);
        }
        else
        {
            if ((((this->_teleportState == 1) && (this->_teleportCounterFull >= static_cast<float>(fadeoutStart))) && (this->_teleportCounterFull < fadeoutEnd)))
            {
                transitionSystem->SetColorMode(::Microsoft::Xna::Framework::Color::get_White(), (1.0f - ((this->_teleportCounterFull - static_cast<float>(fadeoutStart)) / fadeOutTime)), true);
            }
            else
            {
                if (((this->_teleportState == 1) && (this->_teleportCounterFull >= fadeoutEnd)))
                {
                    (this->_drawBody->Layer = ::ProjectZ::InGame::Things::Values::LayerPlayer);
                    transitionSystem->SetColorMode(::Microsoft::Xna::Framework::Color::get_White(), 0.0f, true);
                    (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle);
                    (::ProjectZ::InGame::Map::Camera::SnapCamera = false);
                }
            }
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::StartTeleportation_ObjDungeonTeleporter(::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonTeleporter* teleporter) -> void {
    (this->_teleporter = teleporter);
    (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Teleporting);
    (this->_drawBody->Layer = ::ProjectZ::InGame::Things::Values::LayerTop);
    (this->_teleportState = 0);
    (this->_teleportCounter = 0.0f);
    (this->_teleportCounterFull = 0.0f);
    this->ReleaseCarriedObject();
    if (::ProjectZ::InGame::Map::Camera::get_ClassicMode())
    {
        (::ProjectZ::InGame::Map::Camera::SnapCamera = true);
    }
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::StartTeleportation_s_s(::System::String* teleportMap, ::System::String* teleporterId) -> void {
    (this->_teleporter = static_cast<::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonTeleporter*>(nullptr));
    (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Teleporting);
    (this->_drawBody->Layer = ::ProjectZ::InGame::Things::Values::LayerTop);
    (this->_teleportMap = teleportMap);
    (this->_teleporterId = teleporterId);
    (this->_teleportState = 0);
    (this->_teleportCounter = 0.0f);
    (this->_teleportCounterFull = 0.0f);
    this->ReleaseCarriedObject();
    if (::ProjectZ::InGame::Map::Camera::get_ClassicMode())
    {
        (::ProjectZ::InGame::Map::Camera::SnapCamera = true);
    }
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::StartWorldTelportation(::Microsoft::Xna::Framework::Vector2 newPosition) -> void {
    (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::TeleportFallWait);
    ::Microsoft::Xna::Framework::Vector2 positionDistance = (this->EntityPosition->get_Position() - newPosition);
    ::Microsoft::Xna::Framework::Vector2 fallPositionV2 = ::Microsoft::Xna::Framework::Vector2((newPosition).X, (newPosition).Y);
    ::Microsoft::Xna::Framework::Vector3 fallPositionV3 = ::Microsoft::Xna::Framework::Vector3((newPosition).X, (newPosition).Y, 128.0f);
    this->EntityPosition->Set_Vector3(fallPositionV3);
    (this->HoleFalling = false);
    if ((this->Followers->get_Count() > 0))
    {
        ::ProjectZ::InGame::Things::GameItemCollected* itemGhost = ::ProjectZ::Game1::GameManager->GetItem(__S(513));
        if (((static_cast<::System::Object*>(itemGhost) != static_cast<::System::Object*>(nullptr)) && (itemGhost->Count >= 0)))
        {
            this->_objGhost->EntityPosition->Set_Vector2(fallPositionV2);
        }
        else
        {
            for (::ProjectZ::InGame::GameObjects::Base::GameObjectFollower* follower : ::System::iter(*(this->Followers)))
            {
                follower->EntityPosition->Set_Vector3(fallPositionV3);
                ::ProjectZ::InGame::GameObjects::NPCs::ObjMarin* marin{};
                if ((((marin = dynamic_cast<::ProjectZ::InGame::GameObjects::NPCs::ObjMarin*>(follower)) != nullptr)))
                {
                    marin->HoldForWorldTeleportFall(650.0f);
                }
                else
                {
                    ::ProjectZ::InGame::GameObjects::NPCs::ObjCock* cock{};
                    if ((((cock = dynamic_cast<::ProjectZ::InGame::GameObjects::NPCs::ObjCock*>(follower)) != nullptr)))
                    {
                        cock->HoldForWorldTeleportFall(650.0f);
                    }
                }
            }
        }
    }
    if ((static_cast<::System::Object*>(this->_objBowWow) != static_cast<::System::Object*>(nullptr)))
    {
        this->_objBowWow->EntityPosition->Set_Vector3(fallPositionV3);
        this->_objBowWow->HoldForWorldTeleportFall(650.0f);
    }
    if ((static_cast<::System::Object*>(this->_spriteShadow) != static_cast<::System::Object*>(nullptr)))
    {
        this->_spriteShadow->EntityPosition->Set_Vector2(fallPositionV2);
    }
    if (((!::ProjectZ::InGame::Map::Camera::get_ClassicMode()) && ((positionDistance).Length() > 64.0f)))
    {
        ::ProjectZ::InGame::Map::MapManager::Camera->ForceUpdate(::ProjectZ::Game1::GameManager->MapManager->GetCameraTarget());
    }
    else
    {
        (::ProjectZ::InGame::Map::Camera::SnapCamera = true);
    }
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::SetNextMapPosition_Vector2(::Microsoft::Xna::Framework::Vector2 playerPosition) -> void {
    (this->NextMapPositionStart = ::System::Nullable<::Microsoft::Xna::Framework::Vector2>((::Microsoft::Xna::Framework::Vector2)(playerPosition)));
    (this->NextMapPositionEnd = ::System::Nullable<::Microsoft::Xna::Framework::Vector2>((::Microsoft::Xna::Framework::Vector2)(playerPosition)));
    (this->NextMapPositionId = static_cast<::System::String*>(nullptr));
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::SetNextMapPosition_s(::System::String* nextMapPositionId) -> void {
    (this->NextMapPositionId = nextMapPositionId);
    (this->NextMapPositionStart = ::System::Nullable<::Microsoft::Xna::Framework::Vector2>{});
    (this->NextMapPositionEnd = ::System::Nullable<::Microsoft::Xna::Framework::Vector2>{});
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::OnAppendMapChange() -> void {
    if ((static_cast<::System::Object*>(this->_objMarin) != static_cast<::System::Object*>(nullptr)))
    {
        this->_objMarin->OnAppendMapChange();
    }
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::StartTransitioning() -> void {
    (this->IsTransitioning = true);
    this->Boomerang->Despawn();
    this->CancelRepelVelocities(false);
    (this->_previousMap = this->Map);
    (this->_drawBody->Layer = ::ProjectZ::InGame::Things::Values::LayerTop);
    (this->_isWalking = true);
    (this->_bootsRunning = false);
    (this->PreventDamageTimer = 3000.0f);
    if ((static_cast<::System::Object*>(this->StoreItem) != static_cast<::System::Object*>(nullptr)))
    {
        this->StealItem();
    }
    this->ReleaseCarriedObject();
    if (this->IsFlying())
    {
        this->StopFlying(::Microsoft::Xna::Framework::Vector2::get_Zero());
    }
    if (((((((this->MapTransitionStart).HasValue && (this->MapTransitionEnd).HasValue) && (!this->IsSwimmingState())) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::BedTransition)) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Knockout)) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::OcarinaTeleport)))
    {
        (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle);
    }
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    if (this->Map->Is2dMap)
    {
        if (this->_ladderCollision)
        {
            (this->_isClimbing = true);
            (this->Direction = 1);
        }
        (this->_body->IgnoresZ = true);
        ((this->_body->Velocity).Y = 0.0f);
    }
    else
    {
        (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3::get_Zero());
    }
    ::ProjectZ::Game1::GameManager->SaveManager->RemoveInt(__S(448));
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::UpdateMapTransitionOut(float state) -> void {
    (this->TransitioningOut = true);
    if (((this->MapTransitionStart).HasValue && (this->MapTransitionEnd).HasValue))
    {
        ::Microsoft::Xna::Framework::Vector2 newPosition = ::Microsoft::Xna::Framework::Vector2::Lerp((this->MapTransitionStart).get_Value(), (this->MapTransitionEnd).get_Value(), state);
        this->SetPosition(newPosition);
    }
    if (((!this->Map->Is2dMap) || (this->Direction == 1)))
    {
        (::ProjectZ::Game1::GameManager->MapManager->UpdateCameraY = ::System::nullable_eq(this->MapTransitionStart, this->MapTransitionEnd));
    }
    (this->_isWalking = this->TransitionOutWalking);
    if ((this->Map->Is2dMap && this->_isClimbing))
    {
        (this->Direction = 1);
    }
    (this->HoleFalling = false);
    if (this->Is2DMode)
    {
        this->UpdateAnimation2D();
    }
    else
    {
        this->UpdateAnimation();
    }
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::UpdateMapTransitionIn(float state) -> void {
    (this->TransitioningIn = true);
    (this->TransitioningOut = false);
    if ((state == 0.0f))
    {
        if (this->Map->Is2dMap)
        {
            (this->_body->IgnoresZ = true);
        }
    }
    if ((this->DirectionEntry >= 0))
    {
        (this->Direction = this->DirectionEntry);
    }
    if (((this->NextMapPositionStart).HasValue && (this->NextMapPositionEnd).HasValue))
    {
        ::Microsoft::Xna::Framework::Vector2 newPosition = ::Microsoft::Xna::Framework::Vector2::Lerp((this->NextMapPositionStart).get_Value(), (this->NextMapPositionEnd).get_Value(), state);
        this->SetPosition(newPosition);
        if ((this->Followers->get_Count() > 0))
        {
            for (::ProjectZ::InGame::GameObjects::Base::GameObjectFollower* follower : ::System::iter(*(this->Followers)))
            {
                ::Microsoft::Xna::Framework::Vector2 followerPosition = ::Microsoft::Xna::Framework::Vector2::Lerp((this->NextMapPositionStart).get_Value(), (this->NextMapPositionEnd).get_Value(), (state * 0.5f));
                follower->SetPosition(followerPosition);
                if (((this->Map->NoFollowers || this->Map->Is2dMap) && (this->Followers->get_Count() > 0)))
                {
                    follower->set_IsActive(false);
                }
                else
                {
                    if ((static_cast<::System::Object*>(follower) != static_cast<::System::Object*>(this->_objMarin)))
                    {
                        follower->set_IsActive(true);
                    }
                }
            }
        }
    }
    if (((!this->Map->Is2dMap) || (this->Direction == 1)))
    {
        (::ProjectZ::Game1::GameManager->MapManager->UpdateCameraY = ::System::nullable_eq(this->NextMapPositionStart, this->NextMapPositionEnd));
    }
    (this->_isWalking = this->TransitionInWalking);
    (this->_holeResetPosition = this->EntityPosition->ToVector3());
    (this->_drownResetPosition = this->EntityPosition->get_Position());
    this->UpdateSwimmingPartOne();
    this->UpdateIgnoresZ();
    if (this->Is2DMode)
    {
        this->UpdateAnimation2D();
    }
    else
    {
        this->UpdateAnimation();
    }
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::EndTransitioning() -> void {
    (this->IsTransitioning = false);
    (this->TransitioningIn = false);
    (this->_fieldCrossDirection = -1);
    (this->_wasFieldScrolling = false);
    (this->NoFadeObjMusicTile = true);
    (this->_blockButton = false);
    (this->_body->HoleAbsorption = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->PreventDamageTimer = 0.0f);
    if (this->OcarinaDungeonTeleport)
    {
        (this->Direction = 1);
        this->Animation->Play_s(::System::String::Concat(__S(1132), ::System::ToStr(this->Direction)));
        (this->OcarinaDungeonTeleport = false);
    }
    if ((!this->Map->Is2dMap))
    {
        ((this->_body->Velocity).X = 0.0f);
        ((this->_body->Velocity).Y = 0.0f);
    }
    if (((((::ProjectZ::InGame::GameObjects::Base::Systems::SystemBody::GetFieldState(this->_body) & ::ProjectZ::InGame::Map::MapStates_FieldStates::DeepWater) == static_cast<::ProjectZ::InGame::Map::MapStates_FieldStates>(0)) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Swimming)) && (!this->_isClimbing)))
    {
        (this->_body->IgnoresZ = false);
    }
    (this->_drawBody->Layer = ::ProjectZ::InGame::Things::Values::LayerPlayer);
    (::ProjectZ::InGame::Map::MapManager::Camera->CameraFollowMultiplier = 1.0f);
    if (this->_showStealMessage)
    {
        (this->_showStealMessage = false);
        ::ProjectZ::Game1::GameManager->StartDialogPath(__S(2899));
    }
    if (((!::ProjectZ::InGame::Things::GameSettings::MutePowerups) && ::ProjectZ::InGame::Map::MapManager::ObjLink->get_HasPowerup()))
    {
        ::ProjectZ::Game1::AudioManager->StartPowerupMusic(1);
    }
    this->DestroyFieldBarrier();
    this->FreezeAnimations(false);
    if (::ProjectZ::InGame::Map::Camera::get_ClassicMode())
    {
        (this->PreventReset = true);
        (this->PreventResetTimer = 200.0f);
    }
    else
    {
        (this->BlackScreenOverride = false);
    }
    (this->_fieldChangePending = false);
    (this->_scrollDirection = this->Direction);
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::get_IsVisible() -> bool {
    return this->_isVisible;
}

void ::ProjectZ::InGame::GameObjects::ObjLink::set_IsVisible(bool value) {
    (this->_isVisible = value);
    (this->_sprite->IsVisible = value);
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::get_Position() -> ::Microsoft::Xna::Framework::Vector2 {
    return this->EntityPosition->get_Position();
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::get_CenterPosition() -> ::Microsoft::Xna::Framework::Vector2 {
    return ::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() - 4.0f));
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::get_PosX() -> float {
    return this->EntityPosition->get_X();
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::get_PosY() -> float {
    return this->EntityPosition->get_Y();
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::get_PosZ() -> float {
    return this->EntityPosition->Z;
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::get_ForwardVector() -> ::Microsoft::Xna::Framework::Vector2 {
    return this->_walkDirection->at(this->Direction);
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::get_Body() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* {
    return this->_body;
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::get_BodyRectangle() -> ::ProjectZ::Base::RectangleF {
    return (this->_body->BodyBox->Box).Rectangle();
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::get_PlayerRectangle() -> ::ProjectZ::Base::RectangleF {
    return ::ProjectZ::Base::RectangleF((this->get_PosX() - 4.0f), ((this->get_PosY() - 12.0f) - this->get_PosZ()), 8.0f, 12.0f);
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::get_InDamageState() -> bool {
    return (this->_hitCount > 0.0);
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::get_FieldScrollPoint() -> ::Microsoft::Xna::Framework::Vector2 {
    return (((((!::ProjectZ::InGame::Map::Camera::get_ClassicMode()) || (!::ProjectZ::InGame::Things::GameSettings::ClassicScrolling)) || this->IsTransitioning) || this->PositionControlled) ? this->get_CenterPosition() : ([&]() -> ::Microsoft::Xna::Framework::Vector2 {  auto __t1 = this->_scrollDirection; {  if ((__t1 == 0)) return ::Microsoft::Xna::Framework::Vector2(((this->EntityPosition->get_X() + static_cast<float>((this->EntitySize).X)) + 4.0f), (this->get_CenterPosition()).Y); } {  if ((__t1 == 1)) return ::Microsoft::Xna::Framework::Vector2((this->get_CenterPosition()).X, ((this->EntityPosition->get_Y() + static_cast<float>((this->EntitySize).Y)) + 4.0f)); } {  if ((__t1 == 2)) return ::Microsoft::Xna::Framework::Vector2(((this->EntityPosition->get_X() + static_cast<float>((this->EntitySize).X)) + 12.0f), (this->get_CenterPosition()).Y); } {  if ((__t1 == 3)) return ::Microsoft::Xna::Framework::Vector2((this->get_CenterPosition()).X, ((this->EntityPosition->get_Y() + static_cast<float>((this->EntitySize).Y)) + 12.0f)); } {  if (true) return this->get_CenterPosition(); } return ::System::switch_fail<::Microsoft::Xna::Framework::Vector2>(); }()));
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::get_IsHoldingSword() -> bool {
    return this->_isHoldingSword;
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::get_ShieldVelocity() -> ::Microsoft::Xna::Framework::Vector2 {
    return this->_shieldVelocity;
}

void ::ProjectZ::InGame::GameObjects::ObjLink::set_ShieldVelocity(::Microsoft::Xna::Framework::Vector2 value) {
    (this->_shieldVelocity = value);
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::get_SavePreItemPickup() -> bool {
    return this->_savedPreItemPickup;
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::get_BootsRunning() -> bool {
    return this->_bootsRunning;
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::get_BootsWasRunning() -> bool {
    return this->_bootsWasRunning;
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::get_CarriedObject() -> ::ProjectZ::InGame::GameObjects::Base::GameObject* {
    return this->_carriedGameObject;
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::get_DisableGuardianAcorn() -> bool {
    return this->disable_acorn_spawn;
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::get_DisablePieceOfPower() -> bool {
    return this->disable_power_spawn;
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::get_HasPowerup() -> bool {
    return (::ProjectZ::Game1::GameManager->PieceOfPowerIsActive || ::ProjectZ::Game1::GameManager->GuardianAcornIsActive);
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::get_ClassicSword() -> bool {
    return (::ProjectZ::InGame::Things::GameSettings::ClassicSword && (!this->_isSwordSpinning));
}


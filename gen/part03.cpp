// Generated. Do not edit.
#include "types_impl.h"
// ---- Basics.cs
auto ::ProjectZ::Base::Basics::DrawStringCenter(::Microsoft::Xna::Framework::Graphics::SpriteFont* font, ::System::String* text, ::Microsoft::Xna::Framework::Rectangle position, ::Microsoft::Xna::Framework::Color color) -> void {
    ::Microsoft::Xna::Framework::Vector2 textSize = font->MeasureString(text);
    ::Microsoft::Xna::Framework::Vector2 drawPosition = ::Microsoft::Xna::Framework::Vector2(static_cast<float>(static_cast<int32_t>((static_cast<float>(((position).X + ((position).Width / 2))) - ((textSize).X / 2.0f)))), static_cast<float>(static_cast<int32_t>((static_cast<float>(((position).Y + ((position).Height / 2))) - ((textSize).Y / 2.0f)))));
    ::ProjectZ::Game1::SpriteBatch->DrawString(font, text, drawPosition, color);
}

// ---- GeneralMemory.cs
auto ::GBSPlayer::GeneralMemory::__ctor(::GBSPlayer::Cartridge* cartridge, ::GBSPlayer::Sound* gbSound) -> ::GBSPlayer::GeneralMemory* {
    (this->_cartridge = cartridge);
    (this->_gbSound = gbSound);
    return this;
}

auto ::GBSPlayer::GeneralMemory::Init() -> void {
    (this->Memory = ::System::Array<uint8_t>::New(65536));
}

auto ::GBSPlayer::GeneralMemory::get_Item(int32_t index_) -> uint8_t {
    if ((index_ < 32768))
    {
        return this->_cartridge->get_Item(index_);
    }
    if (((40960 <= index_) && (index_ < 57344)))
    {
        return this->Memory->at(index_);
    }
    if (((57344 <= index_) && (index_ < 65024)))
    {
        return this->Memory->at((index_ - 8192));
    }
    if (((65296 <= index_) && (index_ <= 65343)))
    {
        return this->_gbSound->get_Item(index_);
    }
    if (((65408 <= index_) && (index_ <= 65535)))
    {
        return this->Memory->at(index_);
    }
    return ((uint8_t)0);
}

void ::GBSPlayer::GeneralMemory::set_Item(int32_t index_, uint8_t value) {
    if ((index_ < 32768))
    {
        this->_cartridge->set_Item(index_, value);
    }
    else
    {
        if ((index_ < 40960))
        {
        }
        else
        {
            if ((index_ < 57344))
            {
                (this->Memory->at(index_) = value);
            }
            else
            {
                if ((index_ < 65024))
                {
                    (this->Memory->at((index_ - 8192)) = value);
                }
                else
                {
                    if ((index_ < 65285))
                    {
                    }
                    else
                    {
                        if ((index_ == 65285))
                        {
                        }
                        else
                        {
                            if ((index_ == 65286))
                            {
                            }
                            else
                            {
                                if ((index_ == 65287))
                                {
                                }
                                else
                                {
                                    if ((index_ < 65296))
                                    {
                                    }
                                    else
                                    {
                                        if (((65296 <= index_) && (index_ <= 65343)))
                                        {
                                            this->_gbSound->set_Item(index_, value);
                                        }
                                        else
                                        {
                                            if ((index_ < 65408))
                                            {
                                            }
                                            else
                                            {
                                                if ((index_ < 65535))
                                                {
                                                    (this->Memory->at(index_) = value);
                                                }
                                                else
                                                {
                                                    if ((index_ == 65535))
                                                    {
                                                        (this->Memory->at(index_) = value);
                                                    }
                                                    else
                                                    {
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
    }
}

// ---- CPosition.cs
auto ::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition::__ctor_f_f_f(float x, float y, float z) -> ::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition* {
    this->PositionChangedDict = ::System::gc_new<::System::Collections::Generic::Dictionary<::System::Type*, ::System::Delegate<void(::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition*)>*>>();
    (this->_position = ::Microsoft::Xna::Framework::Vector2(x, y));
    (this->Z = z);
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition::__ctor_Vector3(::Microsoft::Xna::Framework::Vector3 position) -> ::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition* {
    this->PositionChangedDict = ::System::gc_new<::System::Collections::Generic::Dictionary<::System::Type*, ::System::Delegate<void(::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition*)>*>>();
    (this->_position = ::Microsoft::Xna::Framework::Vector2((position).X, (position).Y));
    (this->Z = (position).Z);
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition::AddPositionListener(::System::Type* type, ::System::Delegate<void(::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition*)>* positionChanged) -> void {
    if (this->PositionChangedDict->ContainsKey(type))
    {
        this->PositionChangedDict->set_Item(type, ::System::Delegate_Combine(this->PositionChangedDict->get_Item(type), positionChanged));
    }
    else
    {
        this->PositionChangedDict->Add(type, positionChanged);
    }
}

auto ::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition::RemovePositionListener(::System::Type* type) -> void {
    if (this->PositionChangedDict->ContainsKey(type))
    {
        this->PositionChangedDict->Remove(type);
    }
}

auto ::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition::Set_Vector2(::Microsoft::Xna::Framework::Vector2 position) -> void {
    (this->_position = position);
    this->NotifyListeners();
}

auto ::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition::Set_Vector3(::Microsoft::Xna::Framework::Vector3 position) -> void {
    ((this->_position).X = (position).X);
    ((this->_position).Y = (position).Y);
    (this->Z = (position).Z);
    this->NotifyListeners();
}

auto ::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition::SetZ(float posZ) -> void {
    (this->Z = posZ);
    this->NotifyListeners();
}

auto ::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition::Set_CPosition(::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition* position) -> void {
    ((this->_position).X = position->get_X());
    ((this->_position).Y = position->get_Y());
    (this->Z = position->Z);
    this->NotifyListeners();
}

auto ::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition::ToVector3() -> ::Microsoft::Xna::Framework::Vector3 {
    return ::Microsoft::Xna::Framework::Vector3(this->get_X(), this->get_Y(), this->Z);
}

auto ::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition::Move(::Microsoft::Xna::Framework::Vector2 velocity) -> void {
    (this->_position += (velocity * ::ProjectZ::Game1::TimeMultiplier));
    this->NotifyListeners();
}

auto ::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition::Offset(::Microsoft::Xna::Framework::Vector2 offset) -> void {
    (this->_position += offset);
    this->NotifyListeners();
}

auto ::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition::NotifyListeners() -> void {
    for (::System::Collections::Generic::KeyValuePair<::System::Type*, ::System::Delegate<void(::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition*)>*> listener : ::System::iter(*(this->PositionChangedDict)))
    {
        (listener).get_Value()->Invoke(this);
    }
    this->set_LastPosition(this->get_Position());
    (this->_lastZ = this->Z);
}

auto ::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition::UpdateParent(::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition* position) -> void {
    ((this->_position).X = (position->get_X() + (this->_parentOffset).X));
    ((this->_position).Y = (position->get_Y() + (this->_parentOffset).Y));
    (this->Z = position->Z);
    this->NotifyListeners();
}

auto ::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition::UpdateParentOffsetZ(::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition* position) -> void {
    ((this->_position).X = (position->get_X() + (this->_parentOffset).X));
    ((this->_position).Y = ((position->get_Y() + (this->_parentOffset).Y) - position->Z));
    this->NotifyListeners();
}

auto ::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition::SetParent(::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition* position, ::Microsoft::Xna::Framework::Vector2 offset, bool offsetZ) -> void {
    (this->_parentOffset = offset);
    if ((!offsetZ))
    {
        this->UpdateParent(position);
        position->AddPositionListener(::System::TypeOf<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>(), ([&]() { auto __t1 = this; return ::System::Delegate<void(::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition*)>::Method((intptr_t)4, __t1, [__t1](::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition* __a0) -> void { __t1->UpdateParent(__a0); }); }()));
    }
    else
    {
        this->UpdateParentOffsetZ(position);
        position->AddPositionListener(::System::TypeOf<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>(), ([&]() { auto __t2 = this; return ::System::Delegate<void(::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition*)>::Method((intptr_t)5, __t2, [__t2](::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition* __a0) -> void { __t2->UpdateParentOffsetZ(__a0); }); }()));
    }
}

auto ::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition::HasChanged() -> bool {
    return ((this->_position != this->get_LastPosition()) || (this->Z != this->_lastZ));
}

auto ::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition::get_Position() -> ::Microsoft::Xna::Framework::Vector2 {
    return this->_position;
}

auto ::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition::get_X() -> float {
    return (this->_position).X;
}

void ::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition::set_X(float value) {
    ((this->_position).X = value);
}

auto ::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition::get_Y() -> float {
    return (this->_position).Y;
}

void ::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition::set_Y(float value) {
    ((this->_position).Y = value);
}

// ---- DrawShadowSpriteComponent.cs
auto ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowSpriteComponent::__ctor_CSprite_s_CPosition_Nullablef_Nullablef(::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite, ::System::String* spriteId, ::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition* position, ::System::Nullable<float> shadowHeight, ::System::Nullable<float> shadowRotation) -> ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowSpriteComponent* {
    this->Color = ::Microsoft::Xna::Framework::Color::get_White();
    this->::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::__ctor_0();
    (this->Sprite = sprite);
    (this->SpriteId = ::ProjectZ::InGame::Graphics::Resources::GetSprite(spriteId));
    (this->Texture = this->SpriteId->Texture);
    (this->Position = position);
    (this->SourceRectangle = this->SpriteId->SourceRectangle);
    (this->Width = static_cast<float>((this->SpriteId->SourceRectangle).Width));
    (this->Height = static_cast<float>((this->SpriteId->SourceRectangle).Height));
    (this->DrawOffset = (-this->SpriteId->Origin));
    (this->ShadowHeight = shadowHeight);
    (this->ShadowRotation = shadowRotation);
    (this->Draw = ([&]() { auto __t1 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)33, __t1, [__t1](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t1->DrawShadow(__a0); }); }()));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowSpriteComponent::__ctor_CSprite_Texture2D_CPosition_Rectangle_Vector2_Nullablef_Nullablef(::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite, ::Microsoft::Xna::Framework::Graphics::Texture2D* texture, ::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition* position, ::Microsoft::Xna::Framework::Rectangle sourceRectangle, ::Microsoft::Xna::Framework::Vector2 drawOffset, ::System::Nullable<float> shadowHeight, ::System::Nullable<float> shadowRotation) -> ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowSpriteComponent* {
    this->Color = ::Microsoft::Xna::Framework::Color::get_White();
    this->::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::__ctor_0();
    (this->Sprite = sprite);
    (this->Texture = texture);
    (this->Position = position);
    (this->SourceRectangle = sourceRectangle);
    (this->Width = static_cast<float>((sourceRectangle).Width));
    (this->Height = static_cast<float>((sourceRectangle).Height));
    (this->DrawOffset = drawOffset);
    (this->ShadowHeight = shadowHeight);
    (this->ShadowRotation = shadowRotation);
    (this->Draw = ([&]() { auto __t1 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)33, __t1, [__t1](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t1->DrawShadow(__a0); }); }()));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowSpriteComponent::__ctor_CSprite_Texture2D_CPosition_Rectangle_Vector2_i_i(::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite, ::Microsoft::Xna::Framework::Graphics::Texture2D* texture, ::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition* position, ::Microsoft::Xna::Framework::Rectangle sourceRectangle, ::Microsoft::Xna::Framework::Vector2 drawOffset, int32_t width, int32_t height) -> ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowSpriteComponent* {
    this->Color = ::Microsoft::Xna::Framework::Color::get_White();
    this->::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::__ctor_0();
    (this->Sprite = sprite);
    (this->Texture = texture);
    (this->Position = position);
    (this->SourceRectangle = sourceRectangle);
    (this->DrawOffset = drawOffset);
    (this->Width = static_cast<float>(width));
    (this->Height = static_cast<float>(height));
    (this->ShadowHeight = ::System::Nullable<float>((float)(1.0f)));
    (this->ShadowRotation = ::System::Nullable<float>((float)(0.0f)));
    (this->Draw = ([&]() { auto __t1 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)33, __t1, [__t1](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t1->DrawShadow(__a0); }); }()));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowSpriteComponent::DrawShadow(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    if (((!this->IsActive) || ((static_cast<::System::Object*>(this->Sprite) != static_cast<::System::Object*>(nullptr)) && (!this->Sprite->IsVisible))))
    {
        return;
    }
    ::Microsoft::Xna::Framework::Vector2 position = ::Microsoft::Xna::Framework::Vector2((this->Position->get_X() + (this->DrawOffset).X), (this->Position->get_Y() + (this->DrawOffset).Y));
    ::ProjectZ::InGame::Graphics::DrawHelper::DrawShadow(this->Texture, position, this->SourceRectangle, this->Width, this->Height, false, ([&]() -> float { auto __t1 = this->ShadowHeight; return __t1.HasValue ? (float)__t1.Value : this->Owner->Map->ShadowHeight; }()), ([&]() -> float { auto __t2 = this->ShadowRotation; return __t2.HasValue ? (float)__t2.Value : this->Owner->Map->ShadowRotation; }()), this->Color);
}

// ---- BossEvilEagleFeather.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::BossEvilEagleFeather::__ctor(::ProjectZ::InGame::Map::Map* map, ::ProjectZ::InGame::GameObjects::Bosses::BossEvilEagle* owner, ::Microsoft::Xna::Framework::Vector2 position, ::Microsoft::Xna::Framework::Vector2 velocity) -> ::ProjectZ::InGame::GameObjects::Enemies::BossEvilEagleFeather* {
    this->_liveTime = 750.0;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f((position).X, (position).Y, 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-5, -5, 10, 10));
    (this->_owner = owner);
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_s_CPosition_Vector2(__S(1022), this->EntityPosition, ::Microsoft::Xna::Framework::Vector2::get_Zero()));
    (this->_sprite->Center = ::Microsoft::Xna::Framework::Vector2(12.0f, 4.0f));
    if (((velocity).X > 0.0f))
    {
        (this->_sprite->Center = ::Microsoft::Xna::Framework::Vector2(3.0f, 4.0f));
        (this->_sprite->SpriteEffect = static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(1));
    }
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -3, -3, 6, 6, 8); (__t1->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_f_f((position).X, (position).Y))); (__t1->FieldLocked = false); (__t1->IgnoresZ = true); (__t1->IgnoreHoles = true); (__t1->CollisionTypes = ::ProjectZ::InGame::Things::Values_CollisionTypes::None); return __t1; }()));
    (this->_body->VelocityTarget = velocity);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -3.0f, -3.0f, 0.0f, 6.0f, 6.0f, 8.0f, false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* pushBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -4.0f, -3.0f, 0.0f, 8.0f, 6.0f, 8.0f, false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -6.0f, -3.0f, 0.0f, 12.0f, 6.0f, 8.0f, false);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableBox, ([&]() { auto __t2 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)417, __t2, [__t2](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t2->OnHit(__a0, __a1, __a2, __a3, __a4); }); }()))));
    ([&]() { auto __t3 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t4 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageFieldComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent* { auto __t5 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageBox, ::ProjectZ::InGame::Things::HitType::Enemy, 8); (__t5->OnDamagedPlayer = ([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)418, __t6, [__t6]() -> void { __t6->OnDamagedPlayer(); }); }())); return __t5; }()))); this->AddComponent(__t3, __t4); }());
    ([&]() { auto __t7 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t8 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent* { auto __t10 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(pushBox, ([&]() { auto __t9 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)419, __t9, [__t9](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t9->OnPush(__a0, __a1); }); }())); (__t10->RepelMultiplier = 0.2f); return __t10; }())); this->AddComponent(__t7, __t8); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t11 = this; return ::System::Delegate<void()>::Method((intptr_t)420, __t11, [__t11]() -> void { __t11->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent>())->__ctor(this->_sprite, ::ProjectZ::InGame::Things::Values::LayerBottom)));
    this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::BossEvilEagleFeather::Update() -> void {
    (this->_liveTime -= static_cast<double>(::ProjectZ::Game1::DeltaTime));
    if ((this->_liveTime <= 75.0))
    {
        (this->_sprite->Color = (::Microsoft::Xna::Framework::Color::get_White() * (static_cast<float>(this->_liveTime) / 75.0f)));
    }
    if ((this->_liveTime < 0.0))
    {
        this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::BossEvilEagleFeather::OnDamagedPlayer() -> void {
    if ((static_cast<::System::Object*>(this->_owner) != static_cast<::System::Object*>(nullptr)))
    {
        this->_owner->OnDamagedPlayer();
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::BossEvilEagleFeather::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* originObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    this->Reflect();
    return ::ProjectZ::InGame::Things::Values_HitCollision::Enemy;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::BossEvilEagleFeather::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    if ((type == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact))
    {
        this->Reflect();
        return true;
    }
    return false;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::BossEvilEagleFeather::Reflect() -> void {
    if (this->_reflected)
    {
        return;
    }
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1023), true, 1.0f, 0.0f, false, 0.0f);
    (this->_reflected = true);
    (this->_damageFieldComponent->IsActive = false);
    ((this->_body->VelocityTarget).Y = (-(this->_body->VelocityTarget).Y));
    (this->_sprite->SpriteEffect |= static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(2));
}

// ---- BossGenieBottle.cs
auto ::ProjectZ::InGame::GameObjects::Bosses::BossGenieBottle::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Bosses::BossGenieBottle* {
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::GenieBottle;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(917));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossGenieBottle::__ctor_Map_i_i_s(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* saveKey) -> ::ProjectZ::InGame::GameObjects::Bosses::BossGenieBottle* {
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::GenieBottle;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -32, 16, 32));
    (this->_spawnTargetPosition = ::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() + 24.0f)));
    if (((!::System::String::IsNullOrWhiteSpace(saveKey)) && ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(saveKey), __S(73))))
    {
        this->SpawnHeart();
        (this->IsDead = true);
        return this;
    }
    (this->_objGenie = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Bosses::BossGenie>())->__ctor(map, saveKey, ::Microsoft::Xna::Framework::Vector3(this->EntityPosition->get_X(), this->EntityPosition->get_Y(), 0.0f), this));
    map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_objGenie));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(918), false));
    this->_animator->Play_s(__S(96));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition);
    (this->_animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, sprite, ::Microsoft::Xna::Framework::Vector2::get_Zero()));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -5, -10, 10, 10, 8); (__t1->CollisionTypes = ::ProjectZ::InGame::Things::Values_CollisionTypes::Normal); (__t1->Bounciness = 0.0f); (__t1->Gravity = -0.15f); (__t1->Drag = 0.65f); (__t1->DragAir = 1.0f); (__t1->MoveCollision = ([&]() { auto __t2 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)260, __t2, [__t2](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t2->OnCollision(__a0); }); }())); (__t1->IgnoreInsideCollision = false); (__t1->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(this->Map->GetField_i_i(posX, posY))); return __t1; }()));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -8.0f, -16.0f, 0.0f, 16.0f, 16.0f, 8.0f, true);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* pushableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -8.0f, -16.0f, 0.0f, 16.0f, 16.0f, 8.0f, true);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageCollider = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, -7.0f, -14.0f, 14.0f, 14.0f, 8.0f);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CRectangle* carryRectangle = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CRectangle>())->__ctor_CPosition_Rectangle_b(this->EntityPosition, ::Microsoft::Xna::Framework::Rectangle(-8, -16, 16, 16), false);
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateIdle = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t3 = this; return ::System::Delegate<void()>::Method((intptr_t)261, __t3, [__t3]() -> void { __t3->UpdateIdle(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateTriggered = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateTriggered->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(500, static_cast<::System::Delegate<void(double)>*>(nullptr), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(752), false);
            return;
        }), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateSpawn = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t5 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)262, __t4, [__t4]() -> void { __t4->UpdateSpawn(); }); }())); (__t5->Init = ([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)263, __t6, [__t6]() -> void { __t6->InitSpawn(); }); }())); return __t5; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateSpawnDelay = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t7 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t7->Init = ([&]() { auto __t8 = this; return ::System::Delegate<void()>::Method((intptr_t)264, __t8, [__t8]() -> void { __t8->InitSpawnDelay(); }); }())); return __t7; }());
    stateSpawnDelay->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(3300, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t9 = this; return ::System::Delegate<void()>::Method((intptr_t)265, __t9, [__t9]() -> void { __t9->EndSpawnDelay(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateReturnDelay = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateReturnDelay->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(800, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t10 = this; return ::System::Delegate<void()>::Method((intptr_t)265, __t10, [__t10]() -> void { __t10->EndSpawnDelay(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateSpawned = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateFollow = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t12 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t11 = this; return ::System::Delegate<void()>::Method((intptr_t)266, __t11, [__t11]() -> void { __t11->UpdateFollow(); }); }())); (__t12->Init = ([&]() { auto __t13 = this; return ::System::Delegate<void()>::Method((intptr_t)267, __t13, [__t13]() -> void { __t13->InitFollow(); }); }())); return __t12; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateStunned = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t14 = this; return ::System::Delegate<void()>::Method((intptr_t)268, __t14, [__t14]() -> void { __t14->UpdateStunned(); }); }()));
    stateStunned->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(2500, static_cast<::System::Delegate<void(double)>*>(nullptr), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(711), false);
            return;
        }), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateShaking = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateShaking->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((this->_triggerCountdown = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(600, ([&]() { auto __t15 = this; return ::System::Delegate<void(double)>::Method((intptr_t)269, __t15, [__t15](double __a0) -> void { __t15->TickShake(__a0); }); }()), ([&]() { auto __t16 = this; return ::System::Delegate<void()>::Method((intptr_t)270, __t16, [__t16]() -> void { __t16->ShakeEnd(); }); }()), true))));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateGrabbed = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateReturn = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t18 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t17 = this; return ::System::Delegate<void()>::Method((intptr_t)271, __t17, [__t17]() -> void { __t17->UpdateReturn(); }); }())); (__t18->Init = ([&]() { auto __t19 = this; return ::System::Delegate<void()>::Method((intptr_t)272, __t19, [__t19]() -> void { __t19->InitReturn(); }); }())); return __t18; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateThrown = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t20 = this; return ::System::Delegate<void()>::Method((intptr_t)273, __t20, [__t20]() -> void { __t20->UpdateThrown(); }); }()));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((this->_aiDamageSwitch = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerSwitch>())->__ctor(500))));
    this->_aiComponent->States->Add(__S(96), stateIdle);
    this->_aiComponent->States->Add(__S(919), stateTriggered);
    this->_aiComponent->States->Add(__S(752), stateSpawn);
    this->_aiComponent->States->Add(__S(726), stateSpawnDelay);
    this->_aiComponent->States->Add(__S(920), stateReturnDelay);
    this->_aiComponent->States->Add(__S(921), stateSpawned);
    this->_aiComponent->States->Add(__S(907), stateFollow);
    this->_aiComponent->States->Add(__S(698), stateStunned);
    this->_aiComponent->States->Add(__S(711), stateShaking);
    this->_aiComponent->States->Add(__S(922), stateGrabbed);
    this->_aiComponent->States->Add(__S(909), stateReturn);
    this->_aiComponent->States->Add(__S(923), stateThrown);
    (this->_damageState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState* { auto __t21 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, this->_aiComponent, sprite, this->_lives, 0, true, true, 396); (__t21->MoveBody = false); (__t21->OnDeath = ([&]() { auto __t22 = this; return ::System::Delegate<void(bool)>::Method((intptr_t)274, __t22, [__t22](bool __a0) -> void { __t22->OnDeath(__a0); }); }())); (__t21->BossHitSound = true); return __t21; }()));
    this->_aiComponent->ChangeState(__S(96), false);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(pushableBox, ([&]() { auto __t23 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)275, __t23, [__t23](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t23->OnPush(__a0, __a1); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    ([&]() { auto __t24 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t25 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent* { auto __t26 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageCollider, ::ProjectZ::InGame::Things::HitType::Enemy, 4); (__t26->OnDamagedPlayer = ([&]() { auto __t27 = this; return ::System::Delegate<void()>::Method((intptr_t)276, __t27, [__t27]() -> void { __t27->OnDamagedPlayer(); }); }())); (__t26->IsActive = false); return __t26; }()))); this->AddComponent(__t24, __t25); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableBox, ([&]() { auto __t28 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)277, __t28, [__t28](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t28->OnHit(__a0, __a1, __a2, __a3, __a4); }); }()))));
    ([&]() { auto __t29 = ::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent::Index; auto __t30 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_carriableComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent* { auto __t34 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent>())->__ctor(carryRectangle, ([&]() { auto __t31 = this; return ::System::Delegate<::Microsoft::Xna::Framework::Vector3()>::Method((intptr_t)278, __t31, [__t31]() -> ::Microsoft::Xna::Framework::Vector3 { return __t31->CarryInit(); }); }()), ([&]() { auto __t32 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector3)>::Method((intptr_t)279, __t32, [__t32](::Microsoft::Xna::Framework::Vector3 __a0) -> bool { return __t32->CarryUpdate(__a0); }); }()), ([&]() { auto __t33 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Vector2)>::Method((intptr_t)280, __t33, [__t33](::Microsoft::Xna::Framework::Vector2 __a0) -> void { __t33->CarryThrow(__a0); }); }())); (__t34->IsInstant = true); (__t34->StartGrabbing = ([&]() { auto __t35 = this; return ::System::Delegate<void()>::Method((intptr_t)281, __t35, [__t35]() -> void { __t35->StartGrabbing(); }); }())); (__t34->IsActive = false); return __t34; }()))); this->AddComponent(__t29, __t30); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    ([&]() { auto __t36 = ::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index; auto __t37 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_collisionComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BoxCollisionComponent* { auto __t38 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BoxCollisionComponent>())->__ctor(pushableBox, ::ProjectZ::InGame::Things::Values_CollisionTypes::Enemy); (__t38->IsActive = false); return __t38; }()))); this->AddComponent(__t36, __t37); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent>())->__ctor(sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    ([&]() { auto __t39 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index; auto __t40 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent* { auto __t41 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent>())->__ctor(this->_body, sprite); (__t41->ShadowWidth = 12); (__t41->ShadowHeight = 6); return __t41; }())); this->AddComponent(__t39, __t40); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t42 = this; return ::System::Delegate<void()>::Method((intptr_t)282, __t42, [__t42]() -> void { __t42->Update(); }); }()))));
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow>())->__ctor_Map_GameObject_i_s(map, static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(924));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossGenieBottle::Update() -> void {
    if ((!::System::String::op_Equality(this->_animator->AnimationID, __S(803)) || ::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(907))))
    {
        return;
    }
    ::ProjectZ::InGame::GameObjects::ObjLink* link = ::ProjectZ::InGame::Map::MapManager::ObjLink;
    ::ProjectZ::Base::Box bottleRect = ::ProjectZ::Base::Box(static_cast<float>((static_cast<int32_t>(this->EntityPosition->get_X()) - 10)), static_cast<float>((static_cast<int32_t>(this->EntityPosition->get_Y()) - 18)), 0.0f, 20.0f, 20.0f, 8.0f);
    if ((bottleRect).Intersects(link->get_Body()->BodyBox->Box))
    {
        ::Microsoft::Xna::Framework::Vector2 direction = (link->get_Position() - ::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() - 8.0f)));
        if ((direction != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
        {
            (direction).Normalize();
        }
        link->set_ShieldVelocity((::Microsoft::Xna::Framework::Vector2((direction).X, (direction).Y) * 2.65f));
        if ((!::ProjectZ::Game1::AudioManager->IsPlaying(__S(194))))
        {
            ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(194), true, 1.0f, 0.0f, false, 0.0f);
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossGenieBottle::OnDamagedPlayer() -> void {
    if ((static_cast<::System::Object*>(this->_objGenie) != static_cast<::System::Object*>(nullptr)))
    {
        this->_objGenie->OnDamagedPlayer();
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossGenieBottle::UpdateIdle() -> void {
    if ((this->_body->FieldRectangle).Contains_Vector2(::ProjectZ::InGame::Map::MapManager::ObjLink->get_CenterPosition()))
    {
        ::ProjectZ::Game1::GameManager->StartDialogPath(__S(925));
        this->_aiComponent->ChangeState(__S(919), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossGenieBottle::UpdateStunned() -> void {
    if ((this->_body->IsGrounded && (!this->_showedStunnedMessage)))
    {
        (this->_showedStunnedMessage = true);
        ::ProjectZ::Game1::GameManager->StartDialogPath(__S(926));
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossGenieBottle::OnDeath(bool pieceOfPower) -> void {
    this->_objGenie->AttackSpawn(::Microsoft::Xna::Framework::Vector3(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() + 38.0f), 27.0f));
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(927), true, 1.0f, 0.0f, false, 0.0f);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossGenieBottle::StartFollowing() -> void {
    this->_aiComponent->ChangeState(__S(907), false);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossGenieBottle::EndSpawnDelay() -> void {
    this->_objGenie->Spawn(::Microsoft::Xna::Framework::Vector3(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() + 1.0f), 27.0f));
    this->_aiComponent->ChangeState(__S(921), false);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossGenieBottle::InitSpawnDelay() -> void {
    (this->_collisionComponent->IsActive = true);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossGenieBottle::InitReturn() -> void {
    this->_animator->Play_s(__S(803));
    (this->_body->CollisionTypes = ::ProjectZ::InGame::Things::Values_CollisionTypes::None);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossGenieBottle::UpdateReturn() -> void {
    ::Microsoft::Xna::Framework::Vector2 direction = (this->_spawnTargetPosition - this->EntityPosition->get_Position());
    if ((!this->MoveTowards(direction)))
    {
        (this->_body->CollisionTypes = ::ProjectZ::InGame::Things::Values_CollisionTypes::Normal);
        this->_aiComponent->ChangeState(__S(920), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossGenieBottle::StartGrabbing() -> void {
    if (this->_isThrown)
    {
        (::ProjectZ::InGame::Map::MapManager::ObjLink->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle);
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossGenieBottle::CarryInit() -> ::Microsoft::Xna::Framework::Vector3 {
    this->_aiComponent->ChangeState(__S(922), false);
    (this->_carriableComponent->IsActive = false);
    (this->_body->IsActive = false);
    return ::Microsoft::Xna::Framework::Vector3(this->EntityPosition->get_X(), this->EntityPosition->get_Y(), this->EntityPosition->Z);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossGenieBottle::CarryUpdate(::Microsoft::Xna::Framework::Vector3 newPosition) -> bool {
    this->EntityPosition->Set_Vector3(newPosition);
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossGenieBottle::CarryThrow(::Microsoft::Xna::Framework::Vector2 velocity) -> void {
    this->_aiComponent->ChangeState(__S(923), false);
    (this->_body->Bounciness = 0.65f);
    (this->_body->DragAir = 0.99f);
    (this->_body->IsGrounded = false);
    (this->_body->JumpStartHeight = 0.0f);
    (this->_body->IsActive = true);
    (this->_body->Velocity = (::Microsoft::Xna::Framework::Vector3((velocity).X, (velocity).Y, 0.0f) * 0.85f));
    (this->_isThrown = true);
    (this->_carriableComponent->Thrown = true);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossGenieBottle::UpdateThrown() -> void {
    if (((this->_body->Velocity).Length() < 0.1f))
    {
        this->_aiComponent->ChangeState(__S(909), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossGenieBottle::InitSpawn() -> void {
    this->_animator->Play_s(__S(803));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossGenieBottle::UpdateSpawn() -> void {
    ::Microsoft::Xna::Framework::Vector2 direction = (this->_spawnTargetPosition - this->EntityPosition->get_Position());
    if ((!this->MoveTowards(direction)))
    {
        this->_aiComponent->ChangeState(__S(726), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossGenieBottle::MoveTowards(::Microsoft::Xna::Framework::Vector2 direction) -> bool {
    if (this->_body->IsGrounded)
    {
        ((this->_body->Velocity).Z = 1.25f);
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(841), true, 1.0f, 0.0f, false, 0.0f);
    }
    if (((direction).Length() > (0.5f * ::ProjectZ::Game1::TimeMultiplier)))
    {
        (direction).Normalize();
        (this->_body->VelocityTarget = (direction * 0.5f));
    }
    else
    {
        this->EntityPosition->Set_Vector2(this->_spawnTargetPosition);
        (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
        return false;
    }
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossGenieBottle::InitFollow() -> void {
    (this->_collisionComponent->IsActive = false);
    (this->_damageField->IsActive = true);
    this->_animator->Play_s(__S(803));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossGenieBottle::UpdateFollow() -> void {
    if (((!this->_body->IsGrounded) || ((this->_body->Velocity).Z > 0.0f)))
    {
        return;
    }
    ((this->_body->Velocity).X = 0.0f);
    ((this->_body->Velocity).Y = 0.0f);
    ((this->_body->Velocity).Z = 1.25f);
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(841), true, 1.0f, 0.0f, false, 0.0f);
    ::Microsoft::Xna::Framework::Vector2 direction = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - ::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() - 4.0f)));
    if ((direction != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
    {
        (direction).Normalize();
        (this->_body->VelocityTarget = (direction * 0.75f));
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossGenieBottle::ToStun(::Microsoft::Xna::Framework::Vector2 velocity) -> void {
    (this->_carriableComponent->IsActive = true);
    (this->_damageField->IsActive = false);
    (this->_body->Bounciness = 0.0f);
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3((velocity).X, (velocity).Y, 2.0f));
    (this->_collisionComponent->IsActive = true);
    this->_animator->Play_s(__S(96));
    this->_aiComponent->ChangeState(__S(698), false);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossGenieBottle::TickShake(double time_) -> void {
    ((this->_animationComponent->SpriteOffset).X = static_cast<float>(::System::Math::Sin((time_ / 25.0))));
    this->_animationComponent->UpdateSprite();
    if ((this->_triggerCountdown->CurrentTime < 100.0))
    {
        (this->_carriableComponent->IsActive = false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossGenieBottle::ShakeEnd() -> void {
    ((this->_animationComponent->SpriteOffset).X = 0.0f);
    this->_animationComponent->UpdateSprite();
    (this->_carriableComponent->IsActive = false);
    this->_aiComponent->ChangeState(__S(907), false);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossGenieBottle::SpawnHeart() -> void {
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjItem>())->__ctor_Map_i_i_s_s_s_s_b(this->Map, (static_cast<int32_t>(this->EntityPosition->get_X()) - 8), static_cast<int32_t>(this->EntityPosition->get_Y()), __S(0), __S(916), __S(438), static_cast<::System::String*>(nullptr), false)));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossGenieBottle::OnCollision(::ProjectZ::InGame::Things::Values_BodyCollision collision) -> void {
    if ((::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(923)) && ((collision & static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(96)) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0))))
    {
        this->_aiComponent->ChangeState(__S(909), false);
        this->_damageState->OnHit(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(::ProjectZ::InGame::Map::MapManager::ObjLink), ::Microsoft::Xna::Framework::Vector2::get_Zero(), ::ProjectZ::InGame::Things::HitType::ThrownObject, 1, false);
        ((this->_body->Velocity).X = ((-(this->_body->Velocity).X) * 0.2f));
        ((this->_body->Velocity).Y = ((-(this->_body->Velocity).Y) * 0.2f));
        (this->_body->Bounciness = 0.5f);
    }
    if (((collision & ::ProjectZ::InGame::Things::Values_BodyCollision::Floor) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)))
    {
        (this->_isThrown = false);
        (this->_carriableComponent->Thrown = false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossGenieBottle::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if ((((hitType & ::ProjectZ::InGame::Things::HitType::AnySword) == static_cast<::ProjectZ::InGame::Things::HitType>(0)) && ((hitType & ::ProjectZ::InGame::Things::HitType::Bomb) == static_cast<::ProjectZ::InGame::Things::HitType>(0))))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::RepellingParticle;
    }
    if (::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(907)))
    {
        this->_aiDamageSwitch->Reset();
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(682), true, 1.0f, 0.0f, false, 0.0f);
        this->ToStun((direction * 0.75f));
        return ::ProjectZ::InGame::Things::Values_HitCollision::Blocking;
    }
    if (this->_aiDamageSwitch->State)
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::RepellingParticle;
    }
    return ::ProjectZ::InGame::Things::Values_HitCollision::None;
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossGenieBottle::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    if ((type != ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact))
    {
        return false;
    }
    if (::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(907)))
    {
        (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3((direction).X, (direction).Y, 1.0f));
        (this->_body->Bounciness = 0.0f);
    }
    return true;
}

// ---- ObjKillTrigger.cs
auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjKillTrigger::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Dungeon::ObjKillTrigger* {
    this->_enemyList = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1385));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjKillTrigger::__ctor_Map_i_i_s(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* triggerKey) -> ::ProjectZ::InGame::GameObjects::Dungeon::ObjKillTrigger* {
    this->_enemyList = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::None);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(0, 0, 16, 16));
    (this->_triggerKey = triggerKey);
    (this->_triggerField = map->GetField_i_i(posX, posY));
    if (::System::String::op_Equality(this->_triggerKey, static_cast<::System::String*>(nullptr)))
    {
        (this->IsDead = true);
        return this;
    }
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1395, __t1, [__t1]() -> void { __t1->Update(); }); }()))));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjKillTrigger::Update() -> void {
    this->Map->Objects->GetGameObjectsWithTag(this->_enemyList, ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy, (this->_triggerField).X, (this->_triggerField).Y, (this->_triggerField).Width, (this->_triggerField).Height);
    bool enemy0Alive = false;
    bool enemy1Alive = false;
    bool enemy2Alive = false;
    for (::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject : ::System::iter(*(this->_enemyList)))
    {
        if ((dynamic_cast<::ProjectZ::InGame::GameObjects::Enemies::EnemyPolsVoice*>(gameObject) != nullptr))
        {
            (enemy0Alive = true);
        }
        if ((dynamic_cast<::ProjectZ::InGame::GameObjects::Enemies::EnemyKeese*>(gameObject) != nullptr))
        {
            (enemy1Alive = true);
        }
        if ((dynamic_cast<::ProjectZ::InGame::GameObjects::Enemies::EnemyShroudedStalfos*>(gameObject) != nullptr))
        {
            (enemy2Alive = true);
        }
    }
    if (((((this->_currentState == 0) && (!enemy0Alive)) && enemy1Alive) && enemy2Alive))
    {
        (this->_currentState = 1);
    }
    if (((((this->_currentState == 1) && (!enemy0Alive)) && (!enemy1Alive)) && enemy2Alive))
    {
        (this->_currentState = 2);
    }
    if (((((this->_currentState == 2) && (!enemy0Alive)) && (!enemy1Alive)) && (!enemy2Alive)))
    {
        (this->_currentState = 3);
    }
    if ((this->_currentState < 3))
    {
        return;
    }
    ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_triggerKey, __S(73));
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
}

// ---- ObjSwordShotSpark.cs
auto ::ProjectZ::InGame::GameObjects::Effects::ObjSwordShotSpark::__ctor(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, int32_t offsetX, int32_t offsetY) -> ::ProjectZ::InGame::GameObjects::Effects::ObjSwordShotSpark* {
    this->light_source = true;
    this->light_red = 255;
    this->light_grn = 255;
    this->light_blu = 255;
    this->light_bright = 1.0f;
    this->light_size = 26;
    this->light_fade = 0.15f;
    this->::ProjectZ::InGame::GameObjects::Effects::ObjAnimator::__ctor_Map_i_i_i_i_i_s_s_b(map, posX, posY, offsetX, offsetY, ::ProjectZ::InGame::Things::Values::LayerTop, __S(1413), __S(196), true);
    ::System::String* modFile = ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::get_PathLAHDMods(), __S(1414));
    ::ProjectZ::InGame::Things::ModFile::Parse(modFile, static_cast<::System::Object*>(this));
    this->ConfigureLight(this->light_source, this->light_red, this->light_grn, this->light_blu, this->light_bright, this->light_size, this->light_fade);
    return this;
}

// ---- EnemyArmos.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyArmos::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyArmos* {
    this->_moveSpeed = 0.5f;
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::Armos;
    this->_dropIndex = 11;
    this->_offsetY = 1;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1045));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyArmos::__ctor_Map_i_i_b(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, bool darkArmos) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyArmos* {
    this->_moveSpeed = 0.5f;
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::Armos;
    this->_dropIndex = 11;
    this->_offsetY = 1;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->ResetPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -16, 16, 17));
    (this->CanReset = true);
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)466, __t1, [__t1]() -> void { __t1->Reset(); }); }()));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1046), false));
    (this->_animationPrefix = (darkArmos ? __S(1047) : __S(0)));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition);
    (this->_animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, sprite, ::Microsoft::Xna::Framework::Vector2(-8.0f, -16.0f)));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -7, -12, 14, 12, 8); (__t2->MoveCollision = ([&]() { auto __t3 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)467, __t3, [__t3](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t3->OnMoveCollision(__a0); }); }())); (__t2->CollisionTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(1048593)); (__t2->AvoidTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(130)); (__t2->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_i_i(posX, posY))); (__t2->IgnoreInsideCollision = true); (__t2->InsideCollisionEscape = 0.5f); (__t2->Bounciness = 0.25f); (__t2->Drag = 0.8f); return __t2; }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateIdle = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t4 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t4->Init = ([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)468, __t5, [__t5]() -> void { __t5->InitIdle(); }); }())); return __t4; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateAwaking = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t7 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)469, __t6, [__t6]() -> void { __t6->UpdateAwaking(); }); }())); (__t7->Init = ([&]() { auto __t8 = this; return ::System::Delegate<void()>::Method((intptr_t)470, __t8, [__t8]() -> void { __t8->InitAwaking(); }); }())); return __t7; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateWalking = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t9 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t9->Init = ([&]() { auto __t10 = this; return ::System::Delegate<void()>::Method((intptr_t)471, __t10, [__t10]() -> void { __t10->InitWalking(); }); }())); return __t9; }());
    stateWalking->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((this->_walkCounter = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(([&]() { auto __t11 = this; return ::System::Delegate<void()>::Method((intptr_t)472, __t11, [__t11]() -> void { __t11->ChangeDirection(); }); }()), 1000, 1500))));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->States->Add(__S(96), stateIdle);
    this->_aiComponent->States->Add(__S(1048), stateAwaking);
    this->_aiComponent->States->Add(__S(1049), stateWalking);
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiFallState>())->__ctor(this->_aiComponent, this->_body, static_cast<::System::Delegate<void()>*>(nullptr), static_cast<::System::Delegate<void()>*>(nullptr), 600);
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDeepWaterState>())->__ctor(this->_body);
    (this->_aiStunnedState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiStunnedState* { auto __t12 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiStunnedState>())->__ctor(this->_body, this->_aiComponent, this->_animationComponent, 3300, 900); (__t12->ShakeOffset = 1.0f); (__t12->SilentStateChange = false); (__t12->ReturnState = __S(1049)); (__t12->OnStun = ([&]() { auto __t13 = this; return ::System::Delegate<void()>::Method((intptr_t)473, __t13, [__t13]() -> void { __t13->OnStun(); }); }())); (__t12->OnStunRelease = ([&]() { auto __t14 = this; return ::System::Delegate<void()>::Method((intptr_t)474, __t14, [__t14]() -> void { __t14->OnStunRelease(); }); }())); return __t12; }()));
    (this->_aiDamageState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState* { auto __t15 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, this->_aiComponent, sprite, this->_lives, this->_dropIndex, true, false, 396); (__t15->SpawnPowerups = false); return __t15; }()));
    this->_aiComponent->ChangeState(__S(96), false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -3.0f, -8.0f, 0.0f, 6.0f, 6.0f, 4.0f, false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -7.0f, -15.0f, 0.0f, 14.0f, 15.0f, 8.0f, false);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    ([&]() { auto __t16 = ::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent::Index; auto __t17 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_carriableComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent* { auto __t21 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent>())->__ctor((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CRectangle>())->__ctor_CPosition_Rectangle_b(this->EntityPosition, ::Microsoft::Xna::Framework::Rectangle(-6, -12, 12, 12), false), ([&]() { auto __t18 = this; return ::System::Delegate<::Microsoft::Xna::Framework::Vector3()>::Method((intptr_t)475, __t18, [__t18]() -> ::Microsoft::Xna::Framework::Vector3 { return __t18->CarryInit(); }); }()), ([&]() { auto __t19 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector3)>::Method((intptr_t)476, __t19, [__t19](::Microsoft::Xna::Framework::Vector3 __a0) -> bool { return __t19->CarryUpdate(__a0); }); }()), ([&]() { auto __t20 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Vector2)>::Method((intptr_t)477, __t20, [__t20](::Microsoft::Xna::Framework::Vector2 __a0) -> void { __t20->CarryThrow(__a0); }); }())); (__t21->IsInstant = true); (__t21->StartGrabbing = ([&]() { auto __t22 = this; return ::System::Delegate<void()>::Method((intptr_t)478, __t22, [__t22]() -> void { __t22->StartGrabbing(); }); }())); (__t21->IsActive = false); return __t21; }()))); this->AddComponent(__t16, __t17); }());
    ([&]() { auto __t23 = ::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index; auto __t24 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_bodyCollision = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyCollisionComponent>())->__ctor(this->_body, ::ProjectZ::InGame::Things::Values_CollisionTypes::Enemy))); this->AddComponent(__t23, __t24); }());
    ([&]() { auto __t25 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t26 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent* { auto __t27 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageBox, ::ProjectZ::InGame::Things::HitType::Enemy, 8); (__t27->IsActive = false); return __t27; }()))); this->AddComponent(__t25, __t26); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowCSpriteComponent>())->__ctor(sprite)));
    ([&]() { auto __t28 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t29 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* { auto __t31 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableBox, ([&]() { auto __t30 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)479, __t30, [__t30](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t30->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())); (__t31->StunHookshot = true); (__t31->StunThrown = true); (__t31->BombMultiplier = true); (__t31->ArrowMultiplier = true); return __t31; }())); this->AddComponent(__t28, __t29); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(this->_body->BodyBox, ([&]() { auto __t32 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)480, __t32, [__t32](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t32->OnPush(__a0, __a1); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t33 = this; return ::System::Delegate<void()>::Method((intptr_t)481, __t33, [__t33]() -> void { __t33->Update(); }); }()))));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyArmos::Reset() -> void {
    if (this->_carriableComponent->IsPickedUp)
    {
        return;
    }
    this->_aiStunnedState->EndStun();
    (this->_damageField->IsActive = false);
    (this->_bodyCollision->IsActive = true);
    (this->_carriableComponent->IsActive = false);
    this->_aiComponent->ChangeState(__S(96), false);
    this->_aiComponent->ChangeState(__S(96), false);
    (this->_isThrown = false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyArmos::OnStun() -> void {
    (this->_carriableComponent->IsActive = true);
    (this->_damageField->IsActive = false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyArmos::OnStunRelease() -> void {
    (this->_carriableComponent->IsActive = false);
    (this->_damageField->IsActive = true);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyArmos::Update() -> void {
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

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyArmos::StartGrabbing() -> void {
    if (this->_isThrown)
    {
        (::ProjectZ::InGame::Map::MapManager::ObjLink->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyArmos::CarryInit() -> ::Microsoft::Xna::Framework::Vector3 {
    (this->_body->IsActive = false);
    (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3::get_Zero());
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_body->BodyBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, -4.0f, static_cast<float>((-8 + this->_offsetY)), 8.0f, 8.0f, 12.0f));
    return ::Microsoft::Xna::Framework::Vector3(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() - static_cast<float>(this->_offsetY)), this->EntityPosition->Z);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyArmos::CarryUpdate(::Microsoft::Xna::Framework::Vector3 newPosition) -> bool {
    this->_aiStunnedState->ResetStun();
    this->EntityPosition->set_X((newPosition).X);
    this->EntityPosition->set_Y(((newPosition).Y - static_cast<float>(this->_offsetY)));
    (this->EntityPosition->Z = (newPosition).Z);
    this->EntityPosition->NotifyListeners();
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyArmos::CarryThrow(::Microsoft::Xna::Framework::Vector2 velocity) -> void {
    (this->_isThrown = true);
    (this->_carriableComponent->Thrown = true);
    (this->_body->IsGrounded = false);
    (this->_body->IsActive = true);
    (this->_body->Velocity = (::Microsoft::Xna::Framework::Vector3((velocity).X, (velocity).Y, 0.0f) * 2.0f));
    (this->_body->Level = ::ProjectZ::InGame::Map::MapStates::GetLevel(::ProjectZ::InGame::Map::MapManager::ObjLink->get_Body()->CurrentFieldState));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyArmos::InitIdle() -> void {
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    this->_animator->Play_s(::System::String::Concat(__S(96), this->_animationPrefix));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyArmos::InitAwaking() -> void {
    this->_animator->Play_s(::System::String::Concat(__S(1048), this->_animationPrefix));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyArmos::UpdateAwaking() -> void {
    (this->_counter += ::ProjectZ::Game1::DeltaTime);
    ((this->_animationComponent->SpriteOffset).X = (-8.0f + (1.0f * ::System::MathF::Sin((3.1415927f * ((this->_counter / 1000.0f) * 15.0f))))));
    if ((!this->_animator->IsPlaying))
    {
        ((this->_animationComponent->SpriteOffset).X = -8.0f);
        this->_aiComponent->ChangeState(__S(1049), false);
    }
    this->_animationComponent->UpdateSprite();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyArmos::InitWalking() -> void {
    this->ChangeDirection();
    this->_animator->Play_s(::System::String::Concat(__S(1049), this->_animationPrefix));
    (this->_damageField->IsActive = true);
    (this->_bodyCollision->IsActive = false);
    (this->_collided = false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyArmos::ChangeDirection() -> void {
    (this->_direction = ::ProjectZ::Game1::RandomNumber->Next(0, 8));
    float radius = (3.1415927f * (static_cast<float>(this->_direction) / 4.0f));
    (this->_body->VelocityTarget = (::Microsoft::Xna::Framework::Vector2(static_cast<float>(::System::Math::Sin(static_cast<double>(radius))), static_cast<float>(::System::Math::Cos(static_cast<double>(radius)))) * this->_moveSpeed));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyArmos::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    if ((type == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact))
    {
        (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3(((direction).X * 2.5f), ((direction).Y * 2.5f), (this->_body->Velocity).Z));
    }
    else
    {
        if (::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(96)))
        {
            this->_aiComponent->ChangeState(__S(1048), false);
        }
    }
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyArmos::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if (this->_aiDamageState->IsInDamageState())
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    if ((::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(96)) || ::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(1048))))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::RepellingParticle;
    }
    if (((hitType == ::ProjectZ::InGame::Things::HitType::MagicRod) || (hitType == ::ProjectZ::InGame::Things::HitType::MagicPowder)))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::Blocking;
    }
    if ((((((hitType == ::ProjectZ::InGame::Things::HitType::Bow) || (hitType == ::ProjectZ::InGame::Things::HitType::Bomb)) || (hitType == ::ProjectZ::InGame::Things::HitType::Boomerang)) || (hitType == ::ProjectZ::InGame::Things::HitType::Hookshot)) || (hitType == ::ProjectZ::InGame::Things::HitType::ThrownObject)))
    {
        return this->_aiDamageState->OnHit(gameObject, direction, hitType, damage, pieceOfPower);
    }
    this->_aiDamageState->HitKnockBack(gameObject, direction, hitType, pieceOfPower, false);
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(194), true, 1.0f, 0.0f, false, 0.0f);
    if (pieceOfPower)
    {
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(684), true, 1.0f, 0.0f, false, 0.0f);
    }
    return ::ProjectZ::InGame::Things::Values_HitCollision::Blocking;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyArmos::OnMoveCollision(::ProjectZ::InGame::Things::Values_BodyCollision direction) -> void {
    if ((!this->_collided))
    {
        (this->_walkCounter->CurrentTime /= 2.0);
        (this->_collided = true);
    }
    if ((this->_isThrown && ((direction & ::ProjectZ::InGame::Things::Values_BodyCollision::Floor) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0))))
    {
        (this->_isThrown = false);
        (this->_carriableComponent->Thrown = false);
        this->_aiStunnedState->ResetBodyState();
        (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
        this->_aiStunnedState->ResetStun();
    }
}

// ---- EnemyFloorLayerFloor.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyFloorLayerFloor::__ctor(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyFloorLayerFloor* {
    this->_underlyingObjects = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(0, 0, 16, 16));
    (this->CanReset = false);
    this->_underlyingObjects->Clear();
    this->Map->Objects->GetGameObjectsWithTag(this->_underlyingObjects, static_cast<::ProjectZ::InGame::Things::Values_GameObjectTag>(10), posX, posY, 16, 16);
    this->SetHoleState(false);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawSpriteComponent>())->__ctor_s_CPosition_Vector2_i(__S(1151), this->EntityPosition, ::Microsoft::Xna::Framework::Vector2::get_Zero(), ::ProjectZ::InGame::Things::Values::LayerBottom)));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyFloorLayerFloor::SetHoleState(bool active) -> void {
    for (::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject : ::System::iter(*(this->_underlyingObjects)))
    {
        if ((gameObject->EntityPosition->get_Position() != this->EntityPosition->get_Position()))
        {
            continue;
        }
        ::ProjectZ::InGame::GameObjects::Things::ObjHole* hole{};
        if ((((hole = dynamic_cast<::ProjectZ::InGame::GameObjects::Things::ObjHole*>(gameObject)) != nullptr)))
        {
            hole->set_IsActive(active);
        }
        else
        {
            ::ProjectZ::InGame::GameObjects::Things::ObjLava* lava{};
            if ((((lava = dynamic_cast<::ProjectZ::InGame::GameObjects::Things::ObjLava*>(gameObject)) != nullptr)))
            {
                lava->SetActive(active);
            }
        }
    }
}

// ---- EnemyGhiniGiant.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGhiniGiant::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyGhiniGiant* {
    this->_flyHeight = 7;
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::GhiniGiant;
    this->_dropIndex = 9;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1165));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGhiniGiant::__ctor_Map_i_i_b_s(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, bool spawnAnimation, ::System::String* spawnKey) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyGhiniGiant* {
    this->_flyHeight = 7;
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::GhiniGiant;
    this->_dropIndex = 9;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    this->set_IsVisible(false);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->BowWowImmune = true);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>(((posY + 16) + 7)), static_cast<float>((spawnAnimation ? 0 : this->_flyHeight))));
    (this->ResetPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>(((posY + 16) + 7)), static_cast<float>((spawnAnimation ? 0 : this->_flyHeight))));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-16, (-(30 + this->_flyHeight)), 32, (30 + this->_flyHeight)));
    (this->CanReset = true);
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)730, __t1, [__t1]() -> void { __t1->Reset(); }); }()));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1166), false));
    this->_animator->Play_s(__S(257));
    (this->_spawnKey = spawnKey);
    (this->_spawnAnimation = spawnAnimation);
    (this->_sprite = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition); (__t2->Color = (spawnAnimation ? ::Microsoft::Xna::Framework::Color::get_Transparent() : ::Microsoft::Xna::Framework::Color::get_White())); return __t2; }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2(-16.0f, -30.0f));
    (this->_fieldRectangle = map->GetField_i_i_i(posX, posY, 16));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t3 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -12, -30, 24, 30, 8); (__t3->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_i_i(posX, posY))); (__t3->FieldLocked = false); (__t3->CollisionTypes = ::ProjectZ::InGame::Things::Values_CollisionTypes::Field); (__t3->AvoidTypes = ::ProjectZ::InGame::Things::Values_CollisionTypes::NPCWall); (__t3->IgnoreHoles = true); (__t3->IgnoresZ = true); return __t3; }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateSpawning = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)731, __t4, [__t4]() -> void { __t4->UpdateSpawning(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateFlying = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)732, __t5, [__t5]() -> void { __t5->UpdateFlying(); }); }()));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->States->Add(__S(723), stateSpawning);
    this->_aiComponent->States->Add(__S(885), stateFlying);
    this->_aiComponent->ChangeState((spawnAnimation ? __S(723) : __S(885)), false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -9.0f, -22.0f, 0.0f, 18.0f, 18.0f, 8.0f, true);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -13.0f, -29.0f, 0.0f, 26.0f, 28.0f, 8.0f, true);
    (this->_damageState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState* { auto __t6 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, this->_aiComponent, this->_sprite, this->_lives, this->_dropIndex, true, false, 396); (__t6->OnDeath = ([&]() { auto __t7 = this; return ::System::Delegate<void(bool)>::Method((intptr_t)733, __t7, [__t7](bool __a0) -> void { __t7->OnDeath(__a0); }); }())); (__t6->IsActive = (!spawnAnimation)); return __t6; }()));
    ([&]() { auto __t8 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t9 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent* { auto __t10 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageBox, ::ProjectZ::InGame::Things::HitType::Enemy, 4); (__t10->IsActive = (!spawnAnimation)); return __t10; }()))); this->AddComponent(__t8, __t9); }());
    ([&]() { auto __t11 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t12 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* { auto __t14 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableBox, ([&]() { auto __t13 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)734, __t13, [__t13](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t13->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())); (__t14->ArrowMultiplier = true); (__t14->BombMultiplier = true); (__t14->BoomerangMultiplier = true); (__t14->MagicRodMultiplier = true); return __t14; }()))); this->AddComponent(__t11, __t12); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, this->_sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    ([&]() { auto __t15 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index; auto __t16 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::ShadowBodyDrawComponent* { auto __t17 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::ShadowBodyDrawComponent>())->__ctor(this->EntityPosition); (__t17->ShadowWidth = 24); (__t17->ShadowHeight = 6); return __t17; }())); this->AddComponent(__t15, __t16); }());
    ([&]() { auto __t18 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t19 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_pushComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(hittableBox, ([&]() { auto __t20 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)735, __t20, [__t20](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t20->OnPush(__a0, __a1); }); }())))); this->AddComponent(__t18, __t19); }());
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow>())->__ctor_Map_GameObject_i_s(map, static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(839));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGhiniGiant::Reset() -> void {
    (this->_damageState->CurrentLives = ::ProjectZ::InGame::GameObjects::EnemyLives::GhiniGiant);
    if ((this->_spawnAnimation && (!::System::String::IsNullOrEmpty(this->_spawnKey))))
    {
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_spawnKey, __S(7));
        this->_aiComponent->ChangeState(__S(723), false);
        this->set_IsVisible(false);
        (this->EntityPosition->Z = 0.0f);
        (this->_sprite->Color = ::Microsoft::Xna::Framework::Color::get_Transparent());
        (this->_damageField->IsActive = false);
        (this->_damageState->IsActive = false);
        (this->_transparency = 0.0f);
        (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGhiniGiant::UpdateSpawning() -> void {
    (this->_transparency = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::MoveToTarget_f_f_f(this->_transparency, 1.0f, (::ProjectZ::Game1::TimeMultiplier * 0.15f)));
    (this->_sprite->Color = (::Microsoft::Xna::Framework::Color::get_White() * this->_transparency));
    (this->EntityPosition->Z += (::ProjectZ::Game1::TimeMultiplier * 0.25f));
    if ((this->EntityPosition->Z >= static_cast<float>(this->_flyHeight)))
    {
        (this->EntityPosition->Z = static_cast<float>(this->_flyHeight));
        this->_aiComponent->ChangeState(__S(885), false);
        this->_aiComponent->ChangeState(__S(885), false);
        (this->_damageState->IsActive = true);
        (this->_damageField->IsActive = true);
    }
    if ((this->_transparency > 0.5f))
    {
        this->set_IsVisible(true);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGhiniGiant::UpdateFlying() -> void {
    (this->_dirChangeCount -= ::ProjectZ::Game1::DeltaTime);
    if ((this->_dirChangeCount <= 0.0f))
    {
        float newDirection = (static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(0, 628)) / 100.0f);
        (this->_vecDirection = ::Microsoft::Xna::Framework::Vector2(static_cast<float>(::System::Math::Cos(static_cast<double>(newDirection))), static_cast<float>(::System::Math::Sin(static_cast<double>(newDirection)))));
        (this->_direction = static_cast<double>(newDirection));
        (this->_dirChangeCount = static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(600, 1200)));
        (this->_rotationDirection = (static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(-100, 100)) / 1000.0f));
    }
    (this->_velocity *= static_cast<float>(::System::Math::Pow(0.949999988079071, static_cast<double>(::ProjectZ::Game1::TimeMultiplier))));
    (this->_velocity += ((::Microsoft::Xna::Framework::Vector2(static_cast<float>(::System::Math::Cos(this->_direction)), static_cast<float>(::System::Math::Sin(this->_direction))) * 0.025f) * ::ProjectZ::Game1::TimeMultiplier));
    (this->_direction += static_cast<double>((this->_rotationDirection * ::ProjectZ::Game1::TimeMultiplier)));
    (this->_velocity += ((this->_vecDirection * 0.025f) * ::ProjectZ::Game1::TimeMultiplier));
    if ((((this->EntityPosition->get_X() < static_cast<float>((this->_fieldRectangle).X)) && ((this->_vecDirection).X < 0.0f)) || ((this->EntityPosition->get_X() > static_cast<float>(((this->_fieldRectangle).X + (this->_fieldRectangle).Width))) && ((this->_vecDirection).X > 0.0f))))
    {
        ((this->_vecDirection).X = static_cast<float>((-::System::Math::Sign((this->_vecDirection).X))));
        ((this->_vecDirection).Y = 0.0f);
        (this->_dirChangeCount += 500.0f);
        (this->_direction = 1.0);
    }
    if ((((this->EntityPosition->get_Y() < static_cast<float>((this->_fieldRectangle).Y)) && ((this->_vecDirection).Y < 0.0f)) || ((this->EntityPosition->get_Y() > static_cast<float>(((this->_fieldRectangle).Y + (this->_fieldRectangle).Height))) && ((this->_vecDirection).Y > 0.0f))))
    {
        ((this->_vecDirection).X = 0.0f);
        ((this->_vecDirection).Y = static_cast<float>((-::System::Math::Sign((this->_vecDirection).Y))));
        (this->_dirChangeCount += 500.0f);
    }
    (this->_body->VelocityTarget = this->_velocity);
    this->_animator->Play_s(::System::String::Concat(__S(1128), ::System::ToStr((((this->_body->VelocityTarget).X < 0.0f) ? -1 : 1))));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGhiniGiant::OnDeath(bool pieceOfPower) -> void {
    this->_damageState->BaseOnDeath(pieceOfPower);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGhiniGiant::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    if ((type == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact))
    {
        (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3(((direction).X * 2.5f), ((direction).Y * 2.5f), (this->_body->Velocity).Z));
    }
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGhiniGiant::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* originObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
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

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGhiniGiant::get_AIComponent() -> ::ProjectZ::InGame::GameObjects::Base::Components::AiComponent* {
    return this->_aiComponent;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGhiniGiant::get_AIDamageState() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState* {
    return this->_damageState;
}

// ---- EnemyMoblinSwordSword.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinSwordSword::__ctor(::ProjectZ::InGame::Map::Map* map, ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinSword* owner) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinSwordSword* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->_owner = owner);
    this->_owner->EntityPosition->AddPositionListener(::System::TypeOf<::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinSwordSword>(), ([&]() { auto __t1 = this; return ::System::Delegate<void(::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition*)>::Method((intptr_t)950, __t1, [__t1](::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition* __a0) -> void { __t1->PositionChange(__a0); }); }()));
    (this->_direction = this->_owner->get_Direction());
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(owner->EntityPosition->get_X(), (owner->EntityPosition->get_Y() - 1.0f), owner->EntityPosition->Z));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-22, -32, 44, 48));
    (this->CanReset = false);
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1230), false));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2(-8.0f, -15.0f));
    (this->_damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_f_f_f_f_f_f(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 4.0f));
    (this->_collisionBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_f_f_f_f_f_f(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 4.0f));
    this->UpdateBoxes();
    ([&]() { auto __t2 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t3 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(this->_damageBox, ::ProjectZ::InGame::Things::HitType::Enemy, 2))); this->AddComponent(__t2, __t3); }());
    ([&]() { auto __t4 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t5 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(this->_collisionBox, ([&]() { auto __t6 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)951, __t6, [__t6](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t6->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())))); this->AddComponent(__t4, __t5); }());
    ([&]() { auto __t7 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t8 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_pushComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent* { auto __t10 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(this->_damageBox, ([&]() { auto __t9 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)952, __t9, [__t9](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t9->OnPush(__a0, __a1); }); }())); (__t10->RepelParticle = true); return __t10; }()))); this->AddComponent(__t7, __t8); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t11 = this; return ::System::Delegate<void()>::Method((intptr_t)953, __t11, [__t11]() -> void { __t11->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent>())->__ctor(this->get_Sprite(), ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinSwordSword::PositionChange(::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition* position) -> void {
    this->EntityPosition->Set_Vector2(::Microsoft::Xna::Framework::Vector2(position->get_X(), ((position->get_Y() - position->Z) - 1.0f)));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinSwordSword::Update() -> void {
    (this->_direction = this->_owner->get_Direction());
    this->UpdateBoxes();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinSwordSword::UpdateBoxes() -> void {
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

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinSwordSword::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    if ((type == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact))
    {
        ((this->_owner->get_Body()->Velocity).X = ((direction).X * 2.5f));
        ((this->_owner->get_Body()->Velocity).Y = ((direction).Y * 2.5f));
    }
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinSwordSword::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if (((((((hitType == ::ProjectZ::InGame::Things::HitType::MagicRod) || (hitType == ::ProjectZ::InGame::Things::HitType::MagicPowder)) || (hitType == ::ProjectZ::InGame::Things::HitType::Bow)) || (hitType == ::ProjectZ::InGame::Things::HitType::Hookshot)) || (hitType == ::ProjectZ::InGame::Things::HitType::Boomerang)) || ((this->_lastHitTime != 0.0) && ((::ProjectZ::Game1::TotalGameTime - this->_lastHitTime) < 250.0))))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    (this->_lastHitTime = ::ProjectZ::Game1::TotalGameTime);
    ((this->_owner->get_Body()->Velocity).X = ((direction).X * 1.5f));
    ((this->_owner->get_Body()->Velocity).Y = ((direction).Y * 1.5f));
    return static_cast<::ProjectZ::InGame::Things::Values_HitCollision>(152);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinSwordSword::get_Animator() -> ::ProjectZ::InGame::GameObjects::Base::Animator* {
    return this->_animator;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinSwordSword::get_Sprite() -> ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* {
    return this->_sprite;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinSwordSword::get_DamageField() -> ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent* {
    return this->_damageField;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinSwordSword::get_HitComponent() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* {
    return this->_hitComponent;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinSwordSword::get_PushComponent() -> ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent* {
    return this->_pushComponent;
}

// ---- EnemyPokeyPart.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPokeyPart::__ctor(::ProjectZ::InGame::Map::Map* map, float posX, float posY, ::Microsoft::Xna::Framework::Vector2 velocityTarget, ::Microsoft::Xna::Framework::Vector3 velocity) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyPokeyPart* {
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::PokeyPart;
    this->_dropIndex = 2;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(posX, posY, 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-7, -14, 14, 14));
    (this->CanReset = false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_Texture2D_CPosition_Rectangle_Vector2(::ProjectZ::InGame::Graphics::Resources::SprEnemies, this->EntityPosition, ::Microsoft::Xna::Framework::Rectangle(18, 369, 14, 14), ::Microsoft::Xna::Framework::Vector2(-7.0f, -14.0f));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -7, -14, 14, 14, 8); (__t1->CollisionTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(1048577)); (__t1->MoveCollision = ([&]() { auto __t2 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)1072, __t2, [__t2](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t2->OnCollision(__a0); }); }())); (__t1->Velocity = velocity); (__t1->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_f_f(posX, posY))); (__t1->VelocityTarget = velocityTarget); (__t1->Drag = 0.8f); (__t1->DragAir = 0.8f); (__t1->IgnoreHeight = true); (__t1->IgnoresZ = true); return __t1; }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateSpawning = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateSpawning->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(500, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t3 = this; return ::System::Delegate<void()>::Method((intptr_t)1073, __t3, [__t3]() -> void { __t3->ToMoving(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateMoving = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateMoving->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(403, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)1074, __t4, [__t4]() -> void { __t4->EnableDamageField(); }); }()), true)));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->States->Add(__S(723), stateSpawning);
    this->_aiComponent->States->Add(__S(709), stateMoving);
    this->_aiComponent->ChangeState(__S(723), false);
    (this->_aiDamageState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState* { auto __t5 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, this->_aiComponent, sprite, this->_lives, this->_dropIndex, true, true, 396); (__t5->IsActive = false); return __t5; }()));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -3.0f, -8.0f, 0.0f, 6.0f, 6.0f, 16.0f, false);
    ([&]() { auto __t6 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t7 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent* { auto __t8 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageBox, ::ProjectZ::InGame::Things::HitType::Enemy, 2); (__t8->OnDamage = ([&]() { auto __t9 = this; return ::System::Delegate<bool()>::Method((intptr_t)1075, __t9, [__t9]() -> bool { return __t9->OnDamage(); }); }())); (__t8->IsActive = false); return __t8; }()))); this->AddComponent(__t6, __t7); }());
    ([&]() { auto __t10 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t11 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* { auto __t13 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(this->_body->BodyBox, ([&]() { auto __t12 = this->_aiDamageState; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)514, __t12, [__t12](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t12->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())); (__t13->BoomerangMultiplier = true); return __t13; }())); this->AddComponent(__t10, __t11); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    ([&]() { auto __t14 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t15 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent* { auto __t17 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(this->_body->BodyBox, ([&]() { auto __t16 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)1076, __t16, [__t16](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t16->OnPush(__a0, __a1); }); }())); (__t17->RepelMultiplier = 0.2f); return __t17; }())); this->AddComponent(__t14, __t15); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent>())->__ctor(sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::ShadowBodyDrawComponent>())->__ctor(this->EntityPosition)));
    this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPokeyPart::ToMoving() -> void {
    this->_aiComponent->ChangeState(__S(709), false);
    (this->_aiDamageState->IsActive = true);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPokeyPart::EnableDamageField() -> void {
    (this->_damageField->IsActive = true);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPokeyPart::OnDamage() -> bool {
    this->Despawn();
    return this->_damageField->DamagePlayer();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPokeyPart::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    this->Despawn();
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPokeyPart::OnCollision(::ProjectZ::InGame::Things::Values_BodyCollision direction) -> void {
    if (((direction & ::ProjectZ::InGame::Things::Values_BodyCollision::Horizontal) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)))
    {
        ((this->_body->VelocityTarget).X = (-(this->_body->VelocityTarget).X));
        (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3::get_Zero());
        (this->_collisionCount++);
    }
    else
    {
        if (((direction & ::ProjectZ::InGame::Things::Values_BodyCollision::Vertical) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)))
        {
            ((this->_body->VelocityTarget).Y = (-(this->_body->VelocityTarget).Y));
            (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3::get_Zero());
            (this->_collisionCount++);
        }
    }
    if ((this->_collisionCount > 2))
    {
        this->Despawn();
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPokeyPart::Despawn() -> void {
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_s_s_b(this->Map, (static_cast<int32_t>(this->EntityPosition->get_X()) - 8), (static_cast<int32_t>(this->EntityPosition->get_Y()) - 16), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(688), __S(196), true)));
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1080), true, 1.0f, 0.0f, false, 0.0f);
}

// ---- EnemyStalfosKnightSword.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyStalfosKnightSword::__ctor(::ProjectZ::InGame::Map::Map* map, ::ProjectZ::InGame::GameObjects::Enemies::EnemyStalfosKnight* owner) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyStalfosKnightSword* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->_owner = owner);
    this->_owner->EntityPosition->AddPositionListener(::System::TypeOf<::ProjectZ::InGame::GameObjects::Enemies::EnemyStalfosKnightSword>(), ([&]() { auto __t1 = this; return ::System::Delegate<void(::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition*)>::Method((intptr_t)1215, __t1, [__t1](::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition* __a0) -> void { __t1->PositionChange(__a0); }); }()));
    (this->_fieldRect = (this->_owner->get_Body()->FieldRectangle).ToRectangle());
    (this->_direction = this->_owner->get_Direction());
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(owner->EntityPosition->get_X(), (owner->EntityPosition->get_Y() - 1.0f), owner->EntityPosition->Z));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-22, -32, 44, 48));
    (this->CanReset = false);
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1299), false));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, this->get_Sprite(), ::Microsoft::Xna::Framework::Vector2(-8.0f, -15.0f));
    (this->_damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_f_f_f_f_f_f(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 4.0f));
    (this->_collisionBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_f_f_f_f_f_f(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 4.0f));
    this->UpdateBoxes();
    ([&]() { auto __t2 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t3 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(this->_damageBox, ::ProjectZ::InGame::Things::HitType::Enemy, 2))); this->AddComponent(__t2, __t3); }());
    ([&]() { auto __t4 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t5 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(this->_collisionBox, ([&]() { auto __t6 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)1216, __t6, [__t6](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t6->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())))); this->AddComponent(__t4, __t5); }());
    ([&]() { auto __t7 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t8 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_pushComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent* { auto __t10 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(this->_damageBox, ([&]() { auto __t9 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)1217, __t9, [__t9](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t9->OnPush(__a0, __a1); }); }())); (__t10->RepelParticle = true); return __t10; }()))); this->AddComponent(__t7, __t8); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t11 = this; return ::System::Delegate<void()>::Method((intptr_t)1218, __t11, [__t11]() -> void { __t11->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent>())->__ctor(this->get_Sprite(), ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyStalfosKnightSword::PositionChange(::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition* position) -> void {
    this->EntityPosition->Set_Vector2(::Microsoft::Xna::Framework::Vector2(position->get_X(), ((position->get_Y() - position->Z) - 1.0f)));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyStalfosKnightSword::Update() -> void {
    (this->_difference = ::Microsoft::Xna::Framework::Vector2((::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->get_X() - this->_owner->EntityPosition->get_X()), (::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->get_Y() - this->_owner->EntityPosition->get_Y())));
    (this->_direction = this->_owner->get_Direction());
    this->UpdateBoxes();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyStalfosKnightSword::UpdateBoxes() -> void {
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

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyStalfosKnightSword::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    if ((type == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact))
    {
        ((this->_owner->get_Body()->Velocity).X = ((direction).X * 2.5f));
        ((this->_owner->get_Body()->Velocity).Y = ((direction).Y * 2.5f));
    }
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyStalfosKnightSword::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if (((((((hitType == ::ProjectZ::InGame::Things::HitType::MagicRod) || (hitType == ::ProjectZ::InGame::Things::HitType::MagicPowder)) || (hitType == ::ProjectZ::InGame::Things::HitType::Bow)) || (hitType == ::ProjectZ::InGame::Things::HitType::Hookshot)) || (hitType == ::ProjectZ::InGame::Things::HitType::Boomerang)) || ((this->_lastHitTime != 0.0) && ((::ProjectZ::Game1::TotalGameTime - this->_lastHitTime) < 250.0))))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    (this->_lastHitTime = ::ProjectZ::Game1::TotalGameTime);
    ((this->_owner->get_Body()->Velocity).X = ((direction).X * 1.5f));
    ((this->_owner->get_Body()->Velocity).Y = ((direction).Y * 1.5f));
    return static_cast<::ProjectZ::InGame::Things::Values_HitCollision>(152);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyStalfosKnightSword::get_Animator() -> ::ProjectZ::InGame::GameObjects::Base::Animator* {
    return this->_animator;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyStalfosKnightSword::get_Sprite() -> ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* {
    return this->_sprite;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyStalfosKnightSword::get_DamageField() -> ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent* {
    return this->_damageField;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyStalfosKnightSword::get_HitComponent() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* {
    return this->_hitComponent;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyStalfosKnightSword::get_PushComponent() -> ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent* {
    return this->_pushComponent;
}

// ---- GameObjectTemplates.cs
auto ::ProjectZ::InGame::GameObjects::GameObjectTemplate::__ctor(::System::Type* objectType, ::System::Array<::System::Object*>* parameter) -> ::ProjectZ::InGame::GameObjects::GameObjectTemplate* {
    (this->ObjectType = objectType);
    (this->Parameter = parameter);
    return this;
}

auto ::ProjectZ::InGame::GameObjects::GameObjectTemplates::SetUpGameObjects() -> void {
    ::Microsoft::Xna::Framework::Color colliderColor = (::Microsoft::Xna::Framework::Color::get_OrangeRed() * 0.65f);
    ::Microsoft::Xna::Framework::Color lowerColliderColor = (::Microsoft::Xna::Framework::Color::get_Green() * 0.65f);
    ::Microsoft::Xna::Framework::Color specColliderColor = (::Microsoft::Xna::Framework::Color::get_Orange() * 0.65f);
    ::ProjectZ::InGame::Things::Values_CollisionTypes lowerCollisionType = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(196609);
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1683), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjCollider>(), ::System::Array<::System::Object*>::Of({::System::box<bool>(true), ::System::box<::Microsoft::Xna::Framework::Color>(colliderColor), ::System::box<::ProjectZ::InGame::Things::Values_CollisionTypes>(::ProjectZ::InGame::Things::Values_CollisionTypes::Normal), static_cast<::System::Object*>(::System::Array<::Microsoft::Xna::Framework::Rectangle>::Of({::Microsoft::Xna::Framework::Rectangle(0, 0, 16, 16)}))})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1684), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjCollider>(), ::System::Array<::System::Object*>::Of({::System::box<bool>(true), ::System::box<::Microsoft::Xna::Framework::Color>(colliderColor), ::System::box<::ProjectZ::InGame::Things::Values_CollisionTypes>(::ProjectZ::InGame::Things::Values_CollisionTypes::Normal), static_cast<::System::Object*>(::System::Array<::Microsoft::Xna::Framework::Rectangle>::Of({::Microsoft::Xna::Framework::Rectangle(0, 8, 16, 8)}))})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1685), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjCollider>(), ::System::Array<::System::Object*>::Of({::System::box<bool>(true), ::System::box<::Microsoft::Xna::Framework::Color>(colliderColor), ::System::box<::ProjectZ::InGame::Things::Values_CollisionTypes>(::ProjectZ::InGame::Things::Values_CollisionTypes::Normal), static_cast<::System::Object*>(::System::Array<::Microsoft::Xna::Framework::Rectangle>::Of({::Microsoft::Xna::Framework::Rectangle(0, 0, 16, 8)}))})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1686), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjCollider>(), ::System::Array<::System::Object*>::Of({::System::box<bool>(true), ::System::box<::Microsoft::Xna::Framework::Color>(colliderColor), ::System::box<::ProjectZ::InGame::Things::Values_CollisionTypes>(::ProjectZ::InGame::Things::Values_CollisionTypes::Normal), static_cast<::System::Object*>(::System::Array<::Microsoft::Xna::Framework::Rectangle>::Of({::Microsoft::Xna::Framework::Rectangle(0, 0, 8, 16)}))})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1687), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjCollider>(), ::System::Array<::System::Object*>::Of({::System::box<bool>(true), ::System::box<::Microsoft::Xna::Framework::Color>(colliderColor), ::System::box<::ProjectZ::InGame::Things::Values_CollisionTypes>(::ProjectZ::InGame::Things::Values_CollisionTypes::Normal), static_cast<::System::Object*>(::System::Array<::Microsoft::Xna::Framework::Rectangle>::Of({::Microsoft::Xna::Framework::Rectangle(8, 0, 8, 16)}))})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1688), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjCollider>(), ::System::Array<::System::Object*>::Of({::System::box<bool>(true), ::System::box<::Microsoft::Xna::Framework::Color>(colliderColor), ::System::box<::ProjectZ::InGame::Things::Values_CollisionTypes>(::ProjectZ::InGame::Things::Values_CollisionTypes::Normal), static_cast<::System::Object*>(::System::Array<::Microsoft::Xna::Framework::Rectangle>::Of({::Microsoft::Xna::Framework::Rectangle(0, 8, 8, 8), ::Microsoft::Xna::Framework::Rectangle(0, 0, 16, 8)}))})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1689), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjCollider>(), ::System::Array<::System::Object*>::Of({::System::box<bool>(true), ::System::box<::Microsoft::Xna::Framework::Color>(colliderColor), ::System::box<::ProjectZ::InGame::Things::Values_CollisionTypes>(::ProjectZ::InGame::Things::Values_CollisionTypes::Normal), static_cast<::System::Object*>(::System::Array<::Microsoft::Xna::Framework::Rectangle>::Of({::Microsoft::Xna::Framework::Rectangle(8, 8, 8, 8), ::Microsoft::Xna::Framework::Rectangle(0, 0, 16, 8)}))})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1690), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjCollider>(), ::System::Array<::System::Object*>::Of({::System::box<bool>(true), ::System::box<::Microsoft::Xna::Framework::Color>(colliderColor), ::System::box<::ProjectZ::InGame::Things::Values_CollisionTypes>(::ProjectZ::InGame::Things::Values_CollisionTypes::Normal), static_cast<::System::Object*>(::System::Array<::Microsoft::Xna::Framework::Rectangle>::Of({::Microsoft::Xna::Framework::Rectangle(0, 0, 8, 8), ::Microsoft::Xna::Framework::Rectangle(0, 8, 16, 8)}))})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1691), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjCollider>(), ::System::Array<::System::Object*>::Of({::System::box<bool>(true), ::System::box<::Microsoft::Xna::Framework::Color>(colliderColor), ::System::box<::ProjectZ::InGame::Things::Values_CollisionTypes>(::ProjectZ::InGame::Things::Values_CollisionTypes::Normal), static_cast<::System::Object*>(::System::Array<::Microsoft::Xna::Framework::Rectangle>::Of({::Microsoft::Xna::Framework::Rectangle(8, 0, 8, 8), ::Microsoft::Xna::Framework::Rectangle(0, 8, 16, 8)}))})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1692), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjCollider>(), ::System::Array<::System::Object*>::Of({::System::box<bool>(true), ::System::box<::Microsoft::Xna::Framework::Color>(colliderColor), ::System::box<::ProjectZ::InGame::Things::Values_CollisionTypes>(::ProjectZ::InGame::Things::Values_CollisionTypes::Normal), static_cast<::System::Object*>(::System::Array<::Microsoft::Xna::Framework::Rectangle>::Of({::Microsoft::Xna::Framework::Rectangle(0, 8, 7, 8)}))})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1693), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjCollider>(), ::System::Array<::System::Object*>::Of({::System::box<bool>(true), ::System::box<::Microsoft::Xna::Framework::Color>(colliderColor), ::System::box<::ProjectZ::InGame::Things::Values_CollisionTypes>(::ProjectZ::InGame::Things::Values_CollisionTypes::Normal), static_cast<::System::Object*>(::System::Array<::Microsoft::Xna::Framework::Rectangle>::Of({::Microsoft::Xna::Framework::Rectangle(7, 9, 1, 7)}))})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1694), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjCollider>(), ::System::Array<::System::Object*>::Of({::System::box<bool>(true), ::System::box<::Microsoft::Xna::Framework::Color>(colliderColor), ::System::box<::ProjectZ::InGame::Things::Values_CollisionTypes>(::ProjectZ::InGame::Things::Values_CollisionTypes::Normal), static_cast<::System::Object*>(::System::Array<::Microsoft::Xna::Framework::Rectangle>::Of({::Microsoft::Xna::Framework::Rectangle(8, 10, 8, 6)}))})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1695), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjCollider>(), ::System::Array<::System::Object*>::Of({::System::box<bool>(true), ::System::box<::Microsoft::Xna::Framework::Color>(lowerColliderColor), ::System::box<::ProjectZ::InGame::Things::Values_CollisionTypes>(lowerCollisionType), static_cast<::System::Object*>(::System::Array<::Microsoft::Xna::Framework::Rectangle>::Of({::Microsoft::Xna::Framework::Rectangle(0, 0, 16, 16)}))})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1696), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjCollider>(), ::System::Array<::System::Object*>::Of({::System::box<bool>(true), ::System::box<::Microsoft::Xna::Framework::Color>(lowerColliderColor), ::System::box<::ProjectZ::InGame::Things::Values_CollisionTypes>(lowerCollisionType), static_cast<::System::Object*>(::System::Array<::Microsoft::Xna::Framework::Rectangle>::Of({::Microsoft::Xna::Framework::Rectangle(0, 8, 16, 8)}))})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1697), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjCollider>(), ::System::Array<::System::Object*>::Of({::System::box<bool>(true), ::System::box<::Microsoft::Xna::Framework::Color>(lowerColliderColor), ::System::box<::ProjectZ::InGame::Things::Values_CollisionTypes>(lowerCollisionType), static_cast<::System::Object*>(::System::Array<::Microsoft::Xna::Framework::Rectangle>::Of({::Microsoft::Xna::Framework::Rectangle(0, 0, 16, 8)}))})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1698), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjCollider>(), ::System::Array<::System::Object*>::Of({::System::box<bool>(true), ::System::box<::Microsoft::Xna::Framework::Color>(lowerColliderColor), ::System::box<::ProjectZ::InGame::Things::Values_CollisionTypes>(lowerCollisionType), static_cast<::System::Object*>(::System::Array<::Microsoft::Xna::Framework::Rectangle>::Of({::Microsoft::Xna::Framework::Rectangle(0, 0, 8, 16)}))})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1699), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjCollider>(), ::System::Array<::System::Object*>::Of({::System::box<bool>(true), ::System::box<::Microsoft::Xna::Framework::Color>(lowerColliderColor), ::System::box<::ProjectZ::InGame::Things::Values_CollisionTypes>(lowerCollisionType), static_cast<::System::Object*>(::System::Array<::Microsoft::Xna::Framework::Rectangle>::Of({::Microsoft::Xna::Framework::Rectangle(8, 0, 8, 16)}))})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1700), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjCollider>(), ::System::Array<::System::Object*>::Of({::System::box<bool>(true), ::System::box<::Microsoft::Xna::Framework::Color>(lowerColliderColor), ::System::box<::ProjectZ::InGame::Things::Values_CollisionTypes>(lowerCollisionType), static_cast<::System::Object*>(::System::Array<::Microsoft::Xna::Framework::Rectangle>::Of({::Microsoft::Xna::Framework::Rectangle(0, 0, 8, 8)}))})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1701), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjCollider>(), ::System::Array<::System::Object*>::Of({::System::box<bool>(true), ::System::box<::Microsoft::Xna::Framework::Color>(lowerColliderColor), ::System::box<::ProjectZ::InGame::Things::Values_CollisionTypes>(lowerCollisionType), static_cast<::System::Object*>(::System::Array<::Microsoft::Xna::Framework::Rectangle>::Of({::Microsoft::Xna::Framework::Rectangle(8, 0, 8, 8)}))})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1702), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjCollider>(), ::System::Array<::System::Object*>::Of({::System::box<bool>(true), ::System::box<::Microsoft::Xna::Framework::Color>(lowerColliderColor), ::System::box<::ProjectZ::InGame::Things::Values_CollisionTypes>(lowerCollisionType), static_cast<::System::Object*>(::System::Array<::Microsoft::Xna::Framework::Rectangle>::Of({::Microsoft::Xna::Framework::Rectangle(0, 8, 8, 8)}))})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1703), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjCollider>(), ::System::Array<::System::Object*>::Of({::System::box<bool>(true), ::System::box<::Microsoft::Xna::Framework::Color>(lowerColliderColor), ::System::box<::ProjectZ::InGame::Things::Values_CollisionTypes>(lowerCollisionType), static_cast<::System::Object*>(::System::Array<::Microsoft::Xna::Framework::Rectangle>::Of({::Microsoft::Xna::Framework::Rectangle(8, 8, 8, 8)}))})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1704), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjCollider>(), ::System::Array<::System::Object*>::Of({::System::box<bool>(true), ::System::box<::Microsoft::Xna::Framework::Color>(lowerColliderColor), ::System::box<::ProjectZ::InGame::Things::Values_CollisionTypes>(lowerCollisionType), static_cast<::System::Object*>(::System::Array<::Microsoft::Xna::Framework::Rectangle>::Of({::Microsoft::Xna::Framework::Rectangle(0, 8, 8, 8), ::Microsoft::Xna::Framework::Rectangle(0, 0, 16, 8)}))})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1705), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjCollider>(), ::System::Array<::System::Object*>::Of({::System::box<bool>(true), ::System::box<::Microsoft::Xna::Framework::Color>(lowerColliderColor), ::System::box<::ProjectZ::InGame::Things::Values_CollisionTypes>(lowerCollisionType), static_cast<::System::Object*>(::System::Array<::Microsoft::Xna::Framework::Rectangle>::Of({::Microsoft::Xna::Framework::Rectangle(8, 8, 8, 8), ::Microsoft::Xna::Framework::Rectangle(0, 0, 16, 8)}))})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1706), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjCollider>(), ::System::Array<::System::Object*>::Of({::System::box<bool>(true), ::System::box<::Microsoft::Xna::Framework::Color>(lowerColliderColor), ::System::box<::ProjectZ::InGame::Things::Values_CollisionTypes>(lowerCollisionType), static_cast<::System::Object*>(::System::Array<::Microsoft::Xna::Framework::Rectangle>::Of({::Microsoft::Xna::Framework::Rectangle(0, 0, 8, 8), ::Microsoft::Xna::Framework::Rectangle(0, 8, 16, 8)}))})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1707), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjCollider>(), ::System::Array<::System::Object*>::Of({::System::box<bool>(true), ::System::box<::Microsoft::Xna::Framework::Color>(lowerColliderColor), ::System::box<::ProjectZ::InGame::Things::Values_CollisionTypes>(lowerCollisionType), static_cast<::System::Object*>(::System::Array<::Microsoft::Xna::Framework::Rectangle>::Of({::Microsoft::Xna::Framework::Rectangle(8, 0, 8, 8), ::Microsoft::Xna::Framework::Rectangle(0, 8, 16, 8)}))})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1708), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjCollider>(), ::System::Array<::System::Object*>::Of({::System::box<bool>(false), ::System::box<int32_t>(32), ::System::box<::Microsoft::Xna::Framework::Rectangle>(::Microsoft::Xna::Framework::Rectangle(0, 0, 16, 16)), ::System::box<::ProjectZ::InGame::Things::Values_CollisionTypes>(::ProjectZ::InGame::Things::Values_CollisionTypes::NPCWall), ::System::box<int32_t>(-1)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1709), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjCollider>(), ::System::Array<::System::Object*>::Of({::System::box<bool>(false), ::System::box<int32_t>(32), ::System::box<::Microsoft::Xna::Framework::Rectangle>(::Microsoft::Xna::Framework::Rectangle(0, 0, 16, 16)), ::System::box<::ProjectZ::InGame::Things::Values_CollisionTypes>(::ProjectZ::InGame::Things::Values_CollisionTypes::DrownExclude), ::System::box<int32_t>(-1)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1710), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjCollider>(), ::System::Array<::System::Object*>::Of({::System::box<bool>(false), ::System::box<int32_t>(32), ::System::box<::Microsoft::Xna::Framework::Rectangle>(::Microsoft::Xna::Framework::Rectangle(0, 0, 16, 16)), ::System::box<::ProjectZ::InGame::Things::Values_CollisionTypes>(::ProjectZ::InGame::Things::Values_CollisionTypes::Hookshot), ::System::box<int32_t>(-1)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1711), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjCollider>(), ::System::Array<::System::Object*>::Of({::System::box<bool>(true), ::System::box<int32_t>(32), ::System::box<::Microsoft::Xna::Framework::Rectangle>(::Microsoft::Xna::Framework::Rectangle(0, 0, 16, 16)), ::System::box<::ProjectZ::InGame::Things::Values_CollisionTypes>(::ProjectZ::InGame::Things::Values_CollisionTypes::Normal), ::System::box<int32_t>(0)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1712), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjCollider>(), ::System::Array<::System::Object*>::Of({::System::box<bool>(true), ::System::box<int32_t>(32), ::System::box<::Microsoft::Xna::Framework::Rectangle>(::Microsoft::Xna::Framework::Rectangle(0, 8, 16, 8)), ::System::box<::ProjectZ::InGame::Things::Values_CollisionTypes>(::ProjectZ::InGame::Things::Values_CollisionTypes::Normal), ::System::box<int32_t>(0)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1713), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjCollider>(), ::System::Array<::System::Object*>::Of({::System::box<bool>(true), ::System::box<int32_t>(32), ::System::box<::Microsoft::Xna::Framework::Rectangle>(::Microsoft::Xna::Framework::Rectangle(0, 0, 8, 16)), ::System::box<::ProjectZ::InGame::Things::Values_CollisionTypes>(::ProjectZ::InGame::Things::Values_CollisionTypes::Normal), ::System::box<int32_t>(0)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1714), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjCollider>(), ::System::Array<::System::Object*>::Of({::System::box<bool>(false), ::System::box<int32_t>(32), ::System::box<::Microsoft::Xna::Framework::Rectangle>(::Microsoft::Xna::Framework::Rectangle(0, 0, 16, 16)), ::System::box<::ProjectZ::InGame::Things::Values_CollisionTypes>(::ProjectZ::InGame::Things::Values_CollisionTypes::Normal), ::System::box<int32_t>(1)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1715), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjCollider>(), ::System::Array<::System::Object*>::Of({::System::box<bool>(false), ::System::box<int32_t>(32), ::System::box<::Microsoft::Xna::Framework::Rectangle>(::Microsoft::Xna::Framework::Rectangle(0, 0, 16, 16)), ::System::box<::ProjectZ::InGame::Things::Values_CollisionTypes>(::ProjectZ::InGame::Things::Values_CollisionTypes::RaftExit), ::System::box<int32_t>(1)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1716), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjCollider>(), ::System::Array<::System::Object*>::Of({::System::box<bool>(false), ::System::box<int32_t>(32), ::System::box<::Microsoft::Xna::Framework::Rectangle>(::Microsoft::Xna::Framework::Rectangle(0, 0, 16, 16)), ::System::box<::ProjectZ::InGame::Things::Values_CollisionTypes>(::ProjectZ::InGame::Things::Values_CollisionTypes::NonWater), ::System::box<int32_t>(1)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1717), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjCollider>(), ::System::Array<::System::Object*>::Of({::System::box<bool>(false), ::System::box<::Microsoft::Xna::Framework::Color>(colliderColor), ::System::box<::ProjectZ::InGame::Things::Values_CollisionTypes>(static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(16385)), static_cast<::System::Object*>(::System::Array<::Microsoft::Xna::Framework::Rectangle>::Of({::Microsoft::Xna::Framework::Rectangle(0, 0, 16, 16)}))})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1718), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjColliderOneWay>(), ::System::Array<::System::Object*>::Of({::System::box<::Microsoft::Xna::Framework::Rectangle>(::Microsoft::Xna::Framework::Rectangle(15, 0, 1, 16)), ::System::box<::ProjectZ::InGame::Things::Values_CollisionTypes>(::ProjectZ::InGame::Things::Values_CollisionTypes::Normal), ::System::box<int32_t>(2), ::System::box<bool>(false)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1719), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjColliderOneWay>(), ::System::Array<::System::Object*>::Of({::System::box<::Microsoft::Xna::Framework::Rectangle>(::Microsoft::Xna::Framework::Rectangle(0, 0, 1, 16)), ::System::box<::ProjectZ::InGame::Things::Values_CollisionTypes>(::ProjectZ::InGame::Things::Values_CollisionTypes::Normal), ::System::box<int32_t>(0), ::System::box<bool>(false)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1720), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjColliderOneWay>(), ::System::Array<::System::Object*>::Of({::System::box<::Microsoft::Xna::Framework::Rectangle>(::Microsoft::Xna::Framework::Rectangle(0, 0, 16, 1)), ::System::box<::ProjectZ::InGame::Things::Values_CollisionTypes>(::ProjectZ::InGame::Things::Values_CollisionTypes::Normal), ::System::box<int32_t>(3), ::System::box<bool>(true)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1721), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjColliderOneWay>(), ::System::Array<::System::Object*>::Of({::System::box<::Microsoft::Xna::Framework::Rectangle>(::Microsoft::Xna::Framework::Rectangle(1, 0, 14, 1)), ::System::box<::ProjectZ::InGame::Things::Values_CollisionTypes>(::ProjectZ::InGame::Things::Values_CollisionTypes::Normal), ::System::box<int32_t>(3), ::System::box<bool>(true)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1722), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjCollider>(), ::System::Array<::System::Object*>::Of({::System::box<bool>(true), ::System::box<::Microsoft::Xna::Framework::Color>(specColliderColor), ::System::box<::ProjectZ::InGame::Things::Values_CollisionTypes>(::ProjectZ::InGame::Things::Values_CollisionTypes::Normal), static_cast<::System::Object*>(::System::Array<::Microsoft::Xna::Framework::Rectangle>::Of({::Microsoft::Xna::Framework::Rectangle(4, 0, 8, 1), ::Microsoft::Xna::Framework::Rectangle(3, 1, 10, 1), ::Microsoft::Xna::Framework::Rectangle(2, 2, 12, 1), ::Microsoft::Xna::Framework::Rectangle(1, 3, 14, 1), ::Microsoft::Xna::Framework::Rectangle(0, 4, 16, 12)}))})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1723), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjCollider>(), ::System::Array<::System::Object*>::Of({::System::box<bool>(true), ::System::box<::Microsoft::Xna::Framework::Color>(specColliderColor), ::System::box<::ProjectZ::InGame::Things::Values_CollisionTypes>(::ProjectZ::InGame::Things::Values_CollisionTypes::Normal), static_cast<::System::Object*>(::System::Array<::Microsoft::Xna::Framework::Rectangle>::Of({::Microsoft::Xna::Framework::Rectangle(4, 0, 12, 1), ::Microsoft::Xna::Framework::Rectangle(3, 1, 13, 1), ::Microsoft::Xna::Framework::Rectangle(2, 2, 14, 1), ::Microsoft::Xna::Framework::Rectangle(1, 3, 15, 1), ::Microsoft::Xna::Framework::Rectangle(0, 4, 16, 12)}))})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1724), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjCollider>(), ::System::Array<::System::Object*>::Of({::System::box<bool>(true), ::System::box<::Microsoft::Xna::Framework::Color>(specColliderColor), ::System::box<::ProjectZ::InGame::Things::Values_CollisionTypes>(::ProjectZ::InGame::Things::Values_CollisionTypes::Normal), static_cast<::System::Object*>(::System::Array<::Microsoft::Xna::Framework::Rectangle>::Of({::Microsoft::Xna::Framework::Rectangle(0, 0, 12, 1), ::Microsoft::Xna::Framework::Rectangle(0, 1, 13, 1), ::Microsoft::Xna::Framework::Rectangle(0, 2, 14, 1), ::Microsoft::Xna::Framework::Rectangle(0, 3, 15, 1), ::Microsoft::Xna::Framework::Rectangle(0, 4, 16, 12)}))})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1725), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjCollider>(), ::System::Array<::System::Object*>::Of({::System::box<bool>(true), ::System::box<::Microsoft::Xna::Framework::Color>(specColliderColor), ::System::box<::ProjectZ::InGame::Things::Values_CollisionTypes>(::ProjectZ::InGame::Things::Values_CollisionTypes::Normal), static_cast<::System::Object*>(::System::Array<::Microsoft::Xna::Framework::Rectangle>::Of({::Microsoft::Xna::Framework::Rectangle(0, 0, 16, 6)}))})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1726), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjCollider>(), ::System::Array<::System::Object*>::Of({::System::box<bool>(true), ::System::box<::Microsoft::Xna::Framework::Color>(specColliderColor), ::System::box<::ProjectZ::InGame::Things::Values_CollisionTypes>(lowerCollisionType), static_cast<::System::Object*>(::System::Array<::Microsoft::Xna::Framework::Rectangle>::Of({::Microsoft::Xna::Framework::Rectangle(0, 10, 16, 6)}))})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1727), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Bosses::BossAnglerBarrier>(), ::System::Array<::System::Object*>::Of({::System::box<bool>(false)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1728), static_cast<::ProjectZ::InGame::GameObjects::GameObjectTemplate*>(nullptr));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1729), static_cast<::ProjectZ::InGame::GameObjects::GameObjectTemplate*>(nullptr));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1730), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjSprite>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1731)), ::System::box<::Microsoft::Xna::Framework::Vector2>(::Microsoft::Xna::Framework::Vector2(16.0f, 24.0f)), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerPlayer), static_cast<::System::Object*>(__S(1732)), ::System::box<::Microsoft::Xna::Framework::Rectangle>(::Microsoft::Xna::Framework::Rectangle(-16, -20, 32, 28)), ::System::box<::ProjectZ::InGame::Things::Values_CollisionTypes>(::ProjectZ::InGame::Things::Values_CollisionTypes::Normal)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1733), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjSprite>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1734)), ::System::box<::Microsoft::Xna::Framework::Vector2>(::Microsoft::Xna::Framework::Vector2(16.0f, 24.0f)), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerPlayer), static_cast<::System::Object*>(__S(1732)), ::System::box<::Microsoft::Xna::Framework::Rectangle>(::Microsoft::Xna::Framework::Rectangle(-16, -20, 32, 28)), ::System::box<::ProjectZ::InGame::Things::Values_CollisionTypes>(::ProjectZ::InGame::Things::Values_CollisionTypes::Normal)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1735), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjSprite>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1736)), ::System::box<::Microsoft::Xna::Framework::Vector2>(::Microsoft::Xna::Framework::Vector2(16.0f, 24.0f)), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerPlayer), static_cast<::System::Object*>(__S(1732)), ::System::box<::Microsoft::Xna::Framework::Rectangle>(::Microsoft::Xna::Framework::Rectangle(-16, -20, 32, 27)), ::System::box<::ProjectZ::InGame::Things::Values_CollisionTypes>(::ProjectZ::InGame::Things::Values_CollisionTypes::Normal)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1737), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjSprite>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1738)), ::System::box<::Microsoft::Xna::Framework::Vector2>(::Microsoft::Xna::Framework::Vector2(16.0f, 24.0f)), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerPlayer), static_cast<::System::Object*>(__S(1739)), ::System::box<::Microsoft::Xna::Framework::Rectangle>(::Microsoft::Xna::Framework::Rectangle(-16, -20, 32, 28)), ::System::box<::ProjectZ::InGame::Things::Values_CollisionTypes>(::ProjectZ::InGame::Things::Values_CollisionTypes::Normal)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1740), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjSprite>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1741)), ::System::box<::Microsoft::Xna::Framework::Vector2>(::Microsoft::Xna::Framework::Vector2(16.0f, 24.0f)), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerPlayer), static_cast<::System::Object*>(__S(1742)), ::System::box<::Microsoft::Xna::Framework::Rectangle>(::Microsoft::Xna::Framework::Rectangle(-16, -20, 32, 28)), ::System::box<::ProjectZ::InGame::Things::Values_CollisionTypes>(::ProjectZ::InGame::Things::Values_CollisionTypes::Normal)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1743), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjSprite>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1744)), ::System::box<::Microsoft::Xna::Framework::Vector2>(::Microsoft::Xna::Framework::Vector2(16.0f, 24.0f)), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerPlayer), static_cast<::System::Object*>(__S(1742)), ::System::box<::Microsoft::Xna::Framework::Rectangle>(::Microsoft::Xna::Framework::Rectangle(-16, -20, 32, 28)), ::System::box<::ProjectZ::InGame::Things::Values_CollisionTypes>(::ProjectZ::InGame::Things::Values_CollisionTypes::Normal)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1745), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjSprite>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1746)), ::System::box<::Microsoft::Xna::Framework::Vector2>(::Microsoft::Xna::Framework::Vector2(16.0f, 24.0f)), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerPlayer), static_cast<::System::Object*>(__S(1747)), ::System::box<::Microsoft::Xna::Framework::Rectangle>(::Microsoft::Xna::Framework::Rectangle(-16, -20, 32, 28)), ::System::box<::ProjectZ::InGame::Things::Values_CollisionTypes>(::ProjectZ::InGame::Things::Values_CollisionTypes::Normal)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1748), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjSprite>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1749)), ::System::box<::Microsoft::Xna::Framework::Vector2>(::Microsoft::Xna::Framework::Vector2(16.0f, 24.0f)), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerPlayer), static_cast<::System::Object*>(__S(1750)), ::System::box<::Microsoft::Xna::Framework::Rectangle>(::Microsoft::Xna::Framework::Rectangle(-16, -20, 32, 28)), ::System::box<::ProjectZ::InGame::Things::Values_CollisionTypes>(::ProjectZ::InGame::Things::Values_CollisionTypes::Normal)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1751), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjSprite>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1752)), ::System::box<::Microsoft::Xna::Framework::Vector2>(::Microsoft::Xna::Framework::Vector2(8.0f, 24.0f)), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerPlayer), static_cast<::System::Object*>(__S(1753)), ::System::box<::Microsoft::Xna::Framework::Rectangle>(::Microsoft::Xna::Framework::Rectangle(-8, -8, 16, 16)), ::System::box<::ProjectZ::InGame::Things::Values_CollisionTypes>(::ProjectZ::InGame::Things::Values_CollisionTypes::Normal)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1754), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjSprite>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1755)), ::System::box<::Microsoft::Xna::Framework::Vector2>(::Microsoft::Xna::Framework::Vector2(24.0f, 24.0f)), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerPlayer), static_cast<::System::Object*>(__S(1756)), ::System::box<::Microsoft::Xna::Framework::Rectangle>(::Microsoft::Xna::Framework::Rectangle(-24, -20, 48, 12)), ::System::box<::ProjectZ::InGame::Things::Values_CollisionTypes>(::ProjectZ::InGame::Things::Values_CollisionTypes::Normal)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1757), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjSprite>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1758)), ::System::box<::Microsoft::Xna::Framework::Vector2>(::Microsoft::Xna::Framework::Vector2(16.0f, 24.0f)), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerPlayer), static_cast<::System::Object*>(__S(1759)), ::System::box<::Microsoft::Xna::Framework::Rectangle>(::Microsoft::Xna::Framework::Rectangle(-16, -20, 32, 28)), ::System::box<::ProjectZ::InGame::Things::Values_CollisionTypes>(::ProjectZ::InGame::Things::Values_CollisionTypes::Normal)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1760), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjSprite>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1760)), ::System::box<::Microsoft::Xna::Framework::Vector2>(::Microsoft::Xna::Framework::Vector2(24.0f, 24.0f)), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerPlayer), static_cast<::System::Object*>(__S(1761)), ::System::box<::Microsoft::Xna::Framework::Rectangle>(::Microsoft::Xna::Framework::Rectangle(-24, -20, 48, 12)), ::System::box<::ProjectZ::InGame::Things::Values_CollisionTypes>(::ProjectZ::InGame::Things::Values_CollisionTypes::Normal)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1762), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjSprite>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1763)), ::System::box<::Microsoft::Xna::Framework::Vector2>(::Microsoft::Xna::Framework::Vector2(8.0f, 12.0f)), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerPlayer), static_cast<::System::Object*>(__S(1764)), ::System::box<::Microsoft::Xna::Framework::Rectangle>(::Microsoft::Xna::Framework::Rectangle(-8, -8, 15, 12)), ::System::box<::ProjectZ::InGame::Things::Values_CollisionTypes>(::ProjectZ::InGame::Things::Values_CollisionTypes::Normal)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1765), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjSprite>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1766)), ::System::box<::Microsoft::Xna::Framework::Vector2>(::Microsoft::Xna::Framework::Vector2(8.0f, 12.0f)), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerPlayer), static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1767), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjSprite>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1767)), ::System::box<::Microsoft::Xna::Framework::Vector2>(::Microsoft::Xna::Framework::Vector2(8.0f, 28.0f)), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerPlayer), static_cast<::System::Object*>(__S(1767)), ::System::box<::Microsoft::Xna::Framework::Rectangle>(::Microsoft::Xna::Framework::Rectangle(-8, -12, 16, 16)), ::System::box<::ProjectZ::InGame::Things::Values_CollisionTypes>(::ProjectZ::InGame::Things::Values_CollisionTypes::Normal)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1768), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjSprite>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1768)), ::System::box<::Microsoft::Xna::Framework::Vector2>(::Microsoft::Xna::Framework::Vector2(8.0f, 28.0f)), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerPlayer), static_cast<::System::Object*>(__S(1768)), ::System::box<::Microsoft::Xna::Framework::Rectangle>(::Microsoft::Xna::Framework::Rectangle(-8, -12, 16, 16)), ::System::box<::ProjectZ::InGame::Things::Values_CollisionTypes>(::ProjectZ::InGame::Things::Values_CollisionTypes::Normal)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1769), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjSprite>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1770)), ::System::box<::Microsoft::Xna::Framework::Vector2>(::Microsoft::Xna::Framework::Vector2(8.0f, 13.0f)), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerPlayer), static_cast<::System::Object*>(__S(1770)), ::System::box<::Microsoft::Xna::Framework::Rectangle>(::Microsoft::Xna::Framework::Rectangle(-8, -10, 16, 13)), ::System::box<::ProjectZ::InGame::Things::Values_CollisionTypes>(::ProjectZ::InGame::Things::Values_CollisionTypes::Normal)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1771), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjSprite>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1772)), ::System::box<::Microsoft::Xna::Framework::Vector2>(::Microsoft::Xna::Framework::Vector2(8.0f, 13.0f)), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerPlayer), static_cast<::System::Object*>(__S(1772)), ::System::box<::Microsoft::Xna::Framework::Rectangle>(::Microsoft::Xna::Framework::Rectangle(-8, -10, 16, 13)), ::System::box<::ProjectZ::InGame::Things::Values_CollisionTypes>(::ProjectZ::InGame::Things::Values_CollisionTypes::Normal)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1773), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjSprite>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1774)), ::System::box<::Microsoft::Xna::Framework::Vector2>(::Microsoft::Xna::Framework::Vector2(8.0f, 13.0f)), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerPlayer), static_cast<::System::Object*>(__S(1774)), ::System::box<::Microsoft::Xna::Framework::Rectangle>(::Microsoft::Xna::Framework::Rectangle(-8, -10, 16, 13)), ::System::box<::ProjectZ::InGame::Things::Values_CollisionTypes>(::ProjectZ::InGame::Things::Values_CollisionTypes::Normal)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1775), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjSprite>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1775)), ::System::box<::Microsoft::Xna::Framework::Vector2>(::Microsoft::Xna::Framework::Vector2(8.0f, 28.0f)), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerPlayer), static_cast<::System::Object*>(__S(1775)), ::System::box<::Microsoft::Xna::Framework::Rectangle>(::Microsoft::Xna::Framework::Rectangle(-8, -8, 16, 12)), ::System::box<::ProjectZ::InGame::Things::Values_CollisionTypes>(::ProjectZ::InGame::Things::Values_CollisionTypes::Normal)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1776), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjSprite>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1777)), ::System::box<::Microsoft::Xna::Framework::Vector2>(::Microsoft::Xna::Framework::Vector2(7.0f, 12.0f)), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerPlayer), static_cast<::System::Object*>(__S(1777)), ::System::box<::Microsoft::Xna::Framework::Rectangle>(::Microsoft::Xna::Framework::Rectangle(-7, -8, 15, 12)), ::System::box<::ProjectZ::InGame::Things::Values_CollisionTypes>(::ProjectZ::InGame::Things::Values_CollisionTypes::Normal)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1778), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjSprite>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1779)), ::System::box<::Microsoft::Xna::Framework::Vector2>(::Microsoft::Xna::Framework::Vector2(8.0f, 28.0f)), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerPlayer), static_cast<::System::Object*>(__S(1779)), ::System::box<::Microsoft::Xna::Framework::Rectangle>(::Microsoft::Xna::Framework::Rectangle(-8, -20, 15, 24)), ::System::box<::ProjectZ::InGame::Things::Values_CollisionTypes>(::ProjectZ::InGame::Things::Values_CollisionTypes::Normal)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1780), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjSprite>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1780)), ::System::box<::Microsoft::Xna::Framework::Vector2>(::Microsoft::Xna::Framework::Vector2(8.0f, 14.0f)), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerPlayer), static_cast<::System::Object*>(__S(1780)), ::System::box<::Microsoft::Xna::Framework::Rectangle>(::Microsoft::Xna::Framework::Rectangle(-8, -10, 16, 12)), ::System::box<::ProjectZ::InGame::Things::Values_CollisionTypes>(::ProjectZ::InGame::Things::Values_CollisionTypes::Normal)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1781), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjSprite>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1781)), ::System::box<::Microsoft::Xna::Framework::Vector2>(::Microsoft::Xna::Framework::Vector2(8.0f, 14.0f)), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerPlayer), static_cast<::System::Object*>(__S(1781)), ::System::box<::Microsoft::Xna::Framework::Rectangle>(::Microsoft::Xna::Framework::Rectangle(-8, -10, 16, 12)), ::System::box<::ProjectZ::InGame::Things::Values_CollisionTypes>(::ProjectZ::InGame::Things::Values_CollisionTypes::Normal)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1782), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjSprite>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1045)), ::System::box<::Microsoft::Xna::Framework::Vector2>(::Microsoft::Xna::Framework::Vector2(8.0f, 14.0f)), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerPlayer), static_cast<::System::Object*>(__S(1045)), ::System::box<::Microsoft::Xna::Framework::Rectangle>(::Microsoft::Xna::Framework::Rectangle(-8, -10, 16, 12)), ::System::box<::ProjectZ::InGame::Things::Values_CollisionTypes>(::ProjectZ::InGame::Things::Values_CollisionTypes::Normal)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1783), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjSprite>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1784)), ::System::box<::Microsoft::Xna::Framework::Vector2>(::Microsoft::Xna::Framework::Vector2(8.0f, 14.0f)), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerPlayer), static_cast<::System::Object*>(__S(1784)), ::System::box<::Microsoft::Xna::Framework::Rectangle>(::Microsoft::Xna::Framework::Rectangle(-8, -10, 16, 12)), ::System::box<::ProjectZ::InGame::Things::Values_CollisionTypes>(::ProjectZ::InGame::Things::Values_CollisionTypes::Normal)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1785), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjSprite>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1785)), ::System::box<::Microsoft::Xna::Framework::Vector2>(::Microsoft::Xna::Framework::Vector2(8.0f, 14.0f)), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerPlayer), static_cast<::System::Object*>(__S(1785)), ::System::box<::Microsoft::Xna::Framework::Rectangle>(::Microsoft::Xna::Framework::Rectangle(-8, -10, 16, 12)), ::System::box<::ProjectZ::InGame::Things::Values_CollisionTypes>(::ProjectZ::InGame::Things::Values_CollisionTypes::Normal)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1786), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjSprite>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1786)), ::System::box<::Microsoft::Xna::Framework::Vector2>(::Microsoft::Xna::Framework::Vector2(8.0f, 12.0f)), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerPlayer), static_cast<::System::Object*>(__S(1786)), ::System::box<::Microsoft::Xna::Framework::Rectangle>(::Microsoft::Xna::Framework::Rectangle(-8, -8, 16, 12)), ::System::box<::ProjectZ::InGame::Things::Values_CollisionTypes>(::ProjectZ::InGame::Things::Values_CollisionTypes::Normal)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1787), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjSprite>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1788)), ::System::box<::Microsoft::Xna::Framework::Vector2>(::Microsoft::Xna::Framework::Vector2(8.0f, 16.0f)), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerPlayer), static_cast<::System::Object*>(__S(1788)), ::System::box<::Microsoft::Xna::Framework::Rectangle>(::Microsoft::Xna::Framework::Rectangle(-8, -14, 16, 14)), ::System::box<::ProjectZ::InGame::Things::Values_CollisionTypes>(::ProjectZ::InGame::Things::Values_CollisionTypes::Normal)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1789), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjSprite>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1789)), ::System::box<::Microsoft::Xna::Framework::Vector2>(::Microsoft::Xna::Framework::Vector2(8.0f, 14.0f)), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerPlayer), static_cast<::System::Object*>(__S(1789)), ::System::box<::Microsoft::Xna::Framework::Rectangle>(::Microsoft::Xna::Framework::Rectangle(-7, -8, 14, 10)), ::System::box<::ProjectZ::InGame::Things::Values_CollisionTypes>(::ProjectZ::InGame::Things::Values_CollisionTypes::Normal)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1790), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjSprite>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1791)), ::System::box<::Microsoft::Xna::Framework::Vector2>(::Microsoft::Xna::Framework::Vector2(8.0f, 30.0f)), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerPlayer), static_cast<::System::Object*>(__S(1791)), ::System::box<::Microsoft::Xna::Framework::Rectangle>(::Microsoft::Xna::Framework::Rectangle(-8, -14, 16, 16)), ::System::box<::ProjectZ::InGame::Things::Values_CollisionTypes>(::ProjectZ::InGame::Things::Values_CollisionTypes::Normal)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1792), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjSprite>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1793)), ::System::box<::Microsoft::Xna::Framework::Vector2>(::Microsoft::Xna::Framework::Vector2(8.0f, 30.0f)), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerPlayer), static_cast<::System::Object*>(__S(1793)), ::System::box<::Microsoft::Xna::Framework::Rectangle>(::Microsoft::Xna::Framework::Rectangle(-8, -14, 16, 16)), ::System::box<::ProjectZ::InGame::Things::Values_CollisionTypes>(::ProjectZ::InGame::Things::Values_CollisionTypes::Normal)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1794), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjSprite>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1795)), ::System::box<::Microsoft::Xna::Framework::Vector2>(::Microsoft::Xna::Framework::Vector2(8.0f, 28.0f)), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerPlayer), static_cast<::System::Object*>(__S(1795)), ::System::box<::Microsoft::Xna::Framework::Rectangle>(::Microsoft::Xna::Framework::Rectangle(-8, -14, 16, 14)), ::System::box<::ProjectZ::InGame::Things::Values_CollisionTypes>(::ProjectZ::InGame::Things::Values_CollisionTypes::Normal)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1796), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjSprite>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1797)), ::System::box<::Microsoft::Xna::Framework::Vector2>(::Microsoft::Xna::Framework::Vector2(8.0f, 13.0f)), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerPlayer), static_cast<::System::Object*>(__S(1797)), ::System::box<::Microsoft::Xna::Framework::Rectangle>(::Microsoft::Xna::Framework::Rectangle(-8, -11, 16, 12)), ::System::box<::ProjectZ::InGame::Things::Values_CollisionTypes>(static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(1025))})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1798), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjSprite>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1798)), ::System::box<::Microsoft::Xna::Framework::Vector2>(::Microsoft::Xna::Framework::Vector2(8.0f, 14.0f)), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerPlayer), static_cast<::System::Object*>(__S(1798)), ::System::box<::Microsoft::Xna::Framework::Rectangle>(::Microsoft::Xna::Framework::Rectangle(-8, -12, 16, 14)), ::System::box<::ProjectZ::InGame::Things::Values_CollisionTypes>(::ProjectZ::InGame::Things::Values_CollisionTypes::Normal)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1799), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjSprite>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1799)), ::System::box<::Microsoft::Xna::Framework::Vector2>(::Microsoft::Xna::Framework::Vector2(8.0f, 0.0f)), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerPlayer), static_cast<::System::Object*>(__S(1799)), ::System::box<::Microsoft::Xna::Framework::Rectangle>(::Microsoft::Xna::Framework::Rectangle(-8, 0, 16, 16)), ::System::box<::ProjectZ::InGame::Things::Values_CollisionTypes>(static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(1025))})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1800), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjSprite>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1800)), ::System::box<::Microsoft::Xna::Framework::Vector2>(::Microsoft::Xna::Framework::Vector2(0.0f, 1.0f)), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerPlayer), static_cast<::System::Object*>(nullptr), ::System::box<::Microsoft::Xna::Framework::Rectangle>(::Microsoft::Xna::Framework::Rectangle(0, -1, 32, 16)), ::System::box<::ProjectZ::InGame::Things::Values_CollisionTypes>(static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(131073))})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1801), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjSprite>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1801)), ::System::box<::Microsoft::Xna::Framework::Vector2>(::Microsoft::Xna::Framework::Vector2(0.0f, 0.0f)), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerPlayer), static_cast<::System::Object*>(nullptr), ::System::box<::Microsoft::Xna::Framework::Rectangle>(::Microsoft::Xna::Framework::Rectangle(0, 0, 16, 32)), ::System::box<::ProjectZ::InGame::Things::Values_CollisionTypes>(static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(131073))})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1802), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjSprite>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1802)), ::System::box<::Microsoft::Xna::Framework::Vector2>(::Microsoft::Xna::Framework::Vector2(8.0f, 16.0f)), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerPlayer), static_cast<::System::Object*>(__S(1802))})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1803), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjSprite>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1803)), ::System::box<::Microsoft::Xna::Framework::Vector2>(::Microsoft::Xna::Framework::Vector2(8.0f, 16.0f)), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerPlayer), static_cast<::System::Object*>(__S(1803))})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1804), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjSprite>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1804)), ::System::box<::Microsoft::Xna::Framework::Vector2>(::Microsoft::Xna::Framework::Vector2(0.0f, 12.0f)), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerPlayer), static_cast<::System::Object*>(__S(1805)), ::System::box<::Microsoft::Xna::Framework::Rectangle>(::Microsoft::Xna::Framework::Rectangle(0, -12, 16, 16)), ::System::box<::ProjectZ::InGame::Things::Values_CollisionTypes>(::ProjectZ::InGame::Things::Values_CollisionTypes::Normal)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1806), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjSprite>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1806)), ::System::box<::Microsoft::Xna::Framework::Vector2>(::Microsoft::Xna::Framework::Vector2(0.0f, 24.0f)), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerPlayer), static_cast<::System::Object*>(__S(1806))})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1807), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjSprite>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1807)), ::System::box<::Microsoft::Xna::Framework::Vector2>(::Microsoft::Xna::Framework::Vector2(0.0f, 17.0f)), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerPlayer), static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1808), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjSprite>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1808)), ::System::box<::Microsoft::Xna::Framework::Vector2>(::Microsoft::Xna::Framework::Vector2(0.0f, 17.0f)), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerPlayer), static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1809), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjSprite>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1809)), ::System::box<::Microsoft::Xna::Framework::Vector2>(::Microsoft::Xna::Framework::Vector2(0.0f, 17.0f)), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerPlayer), static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1810), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjSprite>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1810)), ::System::box<::Microsoft::Xna::Framework::Vector2>(::Microsoft::Xna::Framework::Vector2(0.0f, 0.0f)), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerPlayer), static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1811), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjSprite>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1811)), ::System::box<::Microsoft::Xna::Framework::Vector2>(::Microsoft::Xna::Framework::Vector2(0.0f, 16.0f)), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerPlayer), static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1812), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjSprite>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1812)), ::System::box<::Microsoft::Xna::Framework::Vector2>(::Microsoft::Xna::Framework::Vector2(0.0f, 16.0f)), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerPlayer), static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1813), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjSprite>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1814)), ::System::box<::Microsoft::Xna::Framework::Vector2>(::Microsoft::Xna::Framework::Vector2(0.0f, 18.0f)), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerPlayer), static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1815), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjSprite>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1816)), ::System::box<::Microsoft::Xna::Framework::Vector2>(::Microsoft::Xna::Framework::Vector2(0.0f, 18.0f)), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerPlayer), static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1817), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjSprite>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1818)), ::System::box<::Microsoft::Xna::Framework::Vector2>(::Microsoft::Xna::Framework::Vector2(0.0f, 18.0f)), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerPlayer), static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1819), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjSprite>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1820)), ::System::box<::Microsoft::Xna::Framework::Vector2>(::Microsoft::Xna::Framework::Vector2(0.0f, 16.0f)), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerPlayer), static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1821), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjSprite>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1822)), ::System::box<::Microsoft::Xna::Framework::Vector2>(::Microsoft::Xna::Framework::Vector2(0.0f, 18.0f)), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerPlayer), static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1823), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjSprite>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1824)), ::System::box<::Microsoft::Xna::Framework::Vector2>(::Microsoft::Xna::Framework::Vector2(0.0f, 18.0f)), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerPlayer), static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1825), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjSprite>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1825)), ::System::box<::Microsoft::Xna::Framework::Vector2>(::Microsoft::Xna::Framework::Vector2::get_Zero()), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerPlayer), static_cast<::System::Object*>(__S(1826))})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1827), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjSprite>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1827)), ::System::box<::Microsoft::Xna::Framework::Vector2>(::Microsoft::Xna::Framework::Vector2(0.0f, 30.0f)), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerPlayer), static_cast<::System::Object*>(__S(1828))})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1829), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjSprite>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1829)), ::System::box<::Microsoft::Xna::Framework::Vector2>(::Microsoft::Xna::Framework::Vector2(0.0f, 0.0f)), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerTop), static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1830), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjSprite>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1831)), ::System::box<::Microsoft::Xna::Framework::Vector2>(::Microsoft::Xna::Framework::Vector2::get_Zero()), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerBottom), static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1832), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjSprite>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1833)), ::System::box<::Microsoft::Xna::Framework::Vector2>(::Microsoft::Xna::Framework::Vector2::get_Zero()), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerBottom), static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1834), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjSprite>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1835)), ::System::box<::Microsoft::Xna::Framework::Vector2>(::Microsoft::Xna::Framework::Vector2::get_Zero()), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerBottom), static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1836), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjSprite>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1837)), ::System::box<::Microsoft::Xna::Framework::Vector2>(::Microsoft::Xna::Framework::Vector2::get_Zero()), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerBottom), static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1838), static_cast<::ProjectZ::InGame::GameObjects::GameObjectTemplate*>(nullptr));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1839), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjAnimatedTile>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1840)), ::System::box<int32_t>(8), ::System::box<int32_t>(125), ::System::box<bool>(true), ::System::box<int32_t>(0), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerBottom)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1841), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjAnimatedTile>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1842)), ::System::box<int32_t>(8), ::System::box<int32_t>(125), ::System::box<bool>(true), ::System::box<int32_t>(0), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerBottom)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1843), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjAnimatedTile>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1844)), ::System::box<int32_t>(8), ::System::box<int32_t>(125), ::System::box<bool>(true), ::System::box<int32_t>(0), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerBottom)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1845), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjAnimatedTile>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1846)), ::System::box<int32_t>(8), ::System::box<int32_t>(125), ::System::box<bool>(true), ::System::box<int32_t>(0), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerBottom)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1669), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjAnimatedTile>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1550)), ::System::box<int32_t>(8), ::System::box<int32_t>(125), ::System::box<bool>(true), ::System::box<int32_t>(0), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerBottom)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1847), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjAnimatedTile>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1848)), ::System::box<int32_t>(8), ::System::box<int32_t>(125), ::System::box<bool>(true), ::System::box<int32_t>(0), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerBottom)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1849), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjAnimatedTile>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1850)), ::System::box<int32_t>(8), ::System::box<int32_t>(125), ::System::box<bool>(true), ::System::box<int32_t>(0), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerBottom)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1851), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjAnimatedTile>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1852)), ::System::box<int32_t>(8), ::System::box<int32_t>(125), ::System::box<bool>(true), ::System::box<int32_t>(0), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerBottom)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1667), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjAnimatedTile>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1853)), ::System::box<int32_t>(8), ::System::box<int32_t>(150), ::System::box<bool>(true), ::System::box<int32_t>(0), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerBottom)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1854), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjAnimatedTile>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1855)), ::System::box<int32_t>(8), ::System::box<int32_t>(150), ::System::box<bool>(true), ::System::box<int32_t>(0), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerBottom)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1856), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjAnimatedTile>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1857)), ::System::box<int32_t>(8), ::System::box<int32_t>(150), ::System::box<bool>(true), ::System::box<int32_t>(0), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerBackground)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1858), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjAnimatedTile>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1859)), ::System::box<int32_t>(8), ::System::box<int32_t>(150), ::System::box<bool>(true), ::System::box<int32_t>(0), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerBackground)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1668), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjAnimatedTile>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1860)), ::System::box<int32_t>(4), ::System::box<int32_t>(100), ::System::box<bool>(true), ::System::box<int32_t>(0), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerBottom)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1861), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjAnimatedTile>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1862)), ::System::box<int32_t>(4), ::System::box<int32_t>(100), ::System::box<bool>(true), ::System::box<int32_t>(0), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerBottom)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1863), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjAnimatedTile>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1864)), ::System::box<int32_t>(4), ::System::box<int32_t>(100), ::System::box<bool>(true), ::System::box<int32_t>(0), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerBottom)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1865), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjAnimatedTile>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1866)), ::System::box<int32_t>(4), ::System::box<int32_t>(100), ::System::box<bool>(true), ::System::box<int32_t>(0), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerBottom)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1867), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjAnimatedTile>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1868)), ::System::box<int32_t>(4), ::System::box<int32_t>(100), ::System::box<bool>(true), ::System::box<int32_t>(0), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerBottom)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1869), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjAnimatedTile>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1870)), ::System::box<int32_t>(4), ::System::box<int32_t>(250), ::System::box<bool>(false), ::System::box<int32_t>(0), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerBottom)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1871), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjAnimatedTile>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1872)), ::System::box<int32_t>(4), ::System::box<int32_t>(250), ::System::box<bool>(false), ::System::box<int32_t>(0), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerBottom)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1873), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjAnimatedTile>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1874)), ::System::box<int32_t>(4), ::System::box<int32_t>(250), ::System::box<bool>(false), ::System::box<int32_t>(0), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerBottom)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1875), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjAnimatedTile>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1876)), ::System::box<int32_t>(4), ::System::box<int32_t>(250), ::System::box<bool>(false), ::System::box<int32_t>(0), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerBottom)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1877), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjAnimatedTile>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1878)), ::System::box<int32_t>(4), ::System::box<int32_t>(250), ::System::box<bool>(false), ::System::box<int32_t>(0), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerBottom)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1879), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjAnimatedTile>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1880)), ::System::box<int32_t>(4), ::System::box<int32_t>(250), ::System::box<bool>(false), ::System::box<int32_t>(0), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerBottom)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1881), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjAnimatedTile>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1882)), ::System::box<int32_t>(4), ::System::box<int32_t>(250), ::System::box<bool>(false), ::System::box<int32_t>(0), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerBottom)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1883), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjAnimatedTile>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1884)), ::System::box<int32_t>(4), ::System::box<int32_t>(175), ::System::box<bool>(true), ::System::box<int32_t>(0), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerBackground)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1885), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjAnimatedTile>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1886)), ::System::box<int32_t>(4), ::System::box<int32_t>(175), ::System::box<bool>(true), ::System::box<int32_t>(0), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerBackground)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1887), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjAnimatedTile>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1888)), ::System::box<int32_t>(4), ::System::box<int32_t>(175), ::System::box<bool>(true), ::System::box<int32_t>(0), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerBackground)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1889), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjAnimatedShiftedTile>(), ::System::Array<::System::Object*>::Of({::System::box<::Microsoft::Xna::Framework::Rectangle>(::ProjectZ::InGame::Graphics::Resources::SourceRectangle(__S(1890))), ::System::box<int32_t>(-2), ::System::box<int32_t>(0), ::System::box<int32_t>(366), ::System::box<int32_t>(0)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1891), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjAnimatedShiftedTile>(), ::System::Array<::System::Object*>::Of({::System::box<::Microsoft::Xna::Framework::Rectangle>(::ProjectZ::InGame::Graphics::Resources::SourceRectangle(__S(1892))), ::System::box<int32_t>(-2), ::System::box<int32_t>(0), ::System::box<int32_t>(366), ::System::box<int32_t>(0)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1893), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjAnimatedShiftedTile>(), ::System::Array<::System::Object*>::Of({::System::box<::Microsoft::Xna::Framework::Rectangle>(::ProjectZ::InGame::Graphics::Resources::SourceRectangle(__S(1894))), ::System::box<int32_t>(-2), ::System::box<int32_t>(0), ::System::box<int32_t>(350), ::System::box<int32_t>(0)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1895), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjAnimatedShiftedTile>(), ::System::Array<::System::Object*>::Of({::System::box<::Microsoft::Xna::Framework::Rectangle>(::ProjectZ::InGame::Graphics::Resources::SourceRectangle(__S(1896))), ::System::box<int32_t>(-2), ::System::box<int32_t>(0), ::System::box<int32_t>(366), ::System::box<int32_t>(0)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1897), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjAnimatedShiftedTile>(), ::System::Array<::System::Object*>::Of({::System::box<::Microsoft::Xna::Framework::Rectangle>(::ProjectZ::InGame::Graphics::Resources::SourceRectangle(__S(1898))), ::System::box<int32_t>(-2), ::System::box<int32_t>(0), ::System::box<int32_t>(366), ::System::box<int32_t>(0)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1899), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjAnimatedTile>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1900)), ::System::box<int32_t>(4), ::System::box<int32_t>(200), ::System::box<bool>(true), ::System::box<int32_t>(0), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerBottom)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1901), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjAnimatedTile>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1902)), ::System::box<int32_t>(4), ::System::box<int32_t>(200), ::System::box<bool>(true), ::System::box<int32_t>(0), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerBottom)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1903), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjAnimatedTile>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1904)), ::System::box<int32_t>(4), ::System::box<int32_t>(200), ::System::box<bool>(true), ::System::box<int32_t>(0), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerBottom)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1905), static_cast<::ProjectZ::InGame::GameObjects::GameObjectTemplate*>(nullptr));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(330), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Dungeon::ObjTowerBackground>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1529), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjFinalStairs>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1906), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1907), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjWindfish>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1522), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjFinalFountain>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1521), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjFinalBackgroundStairs>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1512), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjFence>(), ::System::Array<::System::Object*>::Of({::System::box<int32_t>(15)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1908), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjFence>(), ::System::Array<::System::Object*>::Of({::System::box<int32_t>(14)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1909), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjFence>(), ::System::Array<::System::Object*>::Of({::System::box<int32_t>(12)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1910), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjFence>(), ::System::Array<::System::Object*>::Of({::System::box<int32_t>(13)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1911), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjFence>(), ::System::Array<::System::Object*>::Of({::System::box<int32_t>(10)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1912), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjFence>(), ::System::Array<::System::Object*>::Of({::System::box<int32_t>(5)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1913), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjFence>(), ::System::Array<::System::Object*>::Of({::System::box<int32_t>(11)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1914), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjFence>(), ::System::Array<::System::Object*>::Of({::System::box<int32_t>(3)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1915), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjFence>(), ::System::Array<::System::Object*>::Of({::System::box<int32_t>(7)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1916), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjFence>(), ::System::Array<::System::Object*>::Of({::System::box<int32_t>(4)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1917), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjFence>(), ::System::Array<::System::Object*>::Of({::System::box<int32_t>(8)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1918), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjFence>(), ::System::Array<::System::Object*>::Of({::System::box<int32_t>(1)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1919), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjFence>(), ::System::Array<::System::Object*>::Of({::System::box<int32_t>(2)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1920), static_cast<::ProjectZ::InGame::GameObjects::GameObjectTemplate*>(nullptr));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1921), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Identifiers::ObjOverworld>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1922), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Identifiers::ObjCave>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1923), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Identifiers::ObjHouse>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1924), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjDoor>(), ::System::Array<::System::Object*>::Of({::System::box<int32_t>(16), ::System::box<int32_t>(16), static_cast<::System::Object*>(nullptr), static_cast<::System::Object*>(nullptr), static_cast<::System::Object*>(nullptr), ::System::box<int32_t>(0), ::System::box<int32_t>(0), ::System::box<bool>(true)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1925), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjDoor2d>(), ::System::Array<::System::Object*>::Of({::System::box<int32_t>(16), ::System::box<int32_t>(16), static_cast<::System::Object*>(nullptr), static_cast<::System::Object*>(nullptr), static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1926), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjDoorEgg>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1927), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjFloor>(), ::System::Array<::System::Object*>::Of({::System::box<int32_t>(-2)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(700), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjWater>(), ::System::Array<::System::Object*>::Of({::System::box<int32_t>(-2)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1928), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjWaterDeep>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1929), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Dungeon::ObjEggTeleporter>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1930), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjSlow>(), ::System::Array<::System::Object*>::Of({::System::box<float>(0.5f)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1931), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjRaccoonTeleporter>(), ::System::Array<::System::Object*>::Of({::System::box<int32_t>(0), ::System::box<int32_t>(0), ::System::box<int32_t>(16), ::System::box<int32_t>(16), ::System::box<int32_t>(0)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1087), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjJump>(), ::System::Array<::System::Object*>::Of({::System::box<int32_t>(0), ::System::box<int32_t>(0), ::System::box<int32_t>(16), ::System::box<int32_t>(16), ::System::box<float>(1.0f), ::System::box<float>(1.0f), ::System::box<int32_t>(0), ::System::box<bool>(false), ::System::box<bool>(false)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1932), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjJumpRaft>(), ::System::Array<::System::Object*>::Of({::System::box<int32_t>(16), ::System::box<int32_t>(80)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1933), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjObjectSpawner>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr), static_cast<::System::Object*>(nullptr), static_cast<::System::Object*>(nullptr), static_cast<::System::Object*>(nullptr), ::System::box<bool>(true)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1934), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjObjectRespawner>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr), static_cast<::System::Object*>(nullptr), static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1935), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjPositionDialog>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr), static_cast<::System::Object*>(nullptr), static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1936), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjKeySetter>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr), static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1937), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjKeyConditionSetter>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr), static_cast<::System::Object*>(nullptr), ::System::box<bool>(true)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(653), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjButton>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1938), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjButtonLeave>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr), ::System::box<int32_t>(0), ::System::box<int32_t>(16), ::System::box<int32_t>(16), ::System::box<bool>(false), ::System::box<bool>(false)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1939), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjButtonPush>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr), ::System::box<int32_t>(1), ::System::box<int32_t>(0), ::System::box<int32_t>(16), ::System::box<int32_t>(16)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1940), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjButtonTouch>(), ::System::Array<::System::Object*>::Of({::System::box<int32_t>(16), ::System::box<int32_t>(16), static_cast<::System::Object*>(nullptr), static_cast<::System::Object*>(nullptr), ::System::box<bool>(true), ::System::box<bool>(false)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1941), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Dungeon::ObjButtonOrder>(), ::System::Array<::System::Object*>::Of({::System::box<int32_t>(0), static_cast<::System::Object*>(nullptr), static_cast<::System::Object*>(nullptr), ::System::box<bool>(false)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1942), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonTilePuzzle>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr), static_cast<::System::Object*>(nullptr), static_cast<::System::Object*>(nullptr), ::System::box<bool>(false)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1943), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjIntroStarter>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1944), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjDialogBox>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1945), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjScriptOnTouch>(), ::System::Array<::System::Object*>::Of({::System::box<int32_t>(16), ::System::box<int32_t>(16), static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1946), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjItemDisabler>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1947), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjShadowDisabler>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1948), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjShadowSetter>(), ::System::Array<::System::Object*>::Of({::System::box<float>(0.75f), ::System::box<float>(0.125f)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1949), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjCandyGrabber>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1950), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjCandyGrabberControls>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1951), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Identifiers::ObjShellHouse>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1952), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjSwordSpawner>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1953), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjQuicksand>(), ::System::Array<::System::Object*>::Of({::System::box<float>(-0.5f), ::System::box<float>(0.0f), ::System::box<int32_t>(1)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1954), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjQuicksand>(), ::System::Array<::System::Object*>::Of({::System::box<float>(0.0f), ::System::box<float>(-0.5f), ::System::box<int32_t>(1)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1955), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjQuicksand>(), ::System::Array<::System::Object*>::Of({::System::box<float>(0.5f), ::System::box<float>(0.0f), ::System::box<int32_t>(1)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1956), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjQuicksand>(), ::System::Array<::System::Object*>::Of({::System::box<float>(0.0f), ::System::box<float>(0.5f), ::System::box<int32_t>(1)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1957), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjQuicksand>(), ::System::Array<::System::Object*>::Of({::System::box<float>(-0.75f), ::System::box<float>(0.0f), ::System::box<int32_t>(1)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1958), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjQuicksand>(), ::System::Array<::System::Object*>::Of({::System::box<float>(0.0f), ::System::box<float>(-0.75f), ::System::box<int32_t>(1)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1959), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjQuicksand>(), ::System::Array<::System::Object*>::Of({::System::box<float>(0.75f), ::System::box<float>(0.0f), ::System::box<int32_t>(1)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1960), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjQuicksand>(), ::System::Array<::System::Object*>::Of({::System::box<float>(0.0f), ::System::box<float>(0.75f), ::System::box<int32_t>(1)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1961), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjQuicksand>(), ::System::Array<::System::Object*>::Of({::System::box<float>(0.0f), ::System::box<float>(0.0f), ::System::box<int32_t>(0)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1962), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjRollBand>(), ::System::Array<::System::Object*>::Of({::System::box<int32_t>(0)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1963), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjRollBandEdge>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1964), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>(), ::System::Array<::System::Object*>::Of({::System::box<int32_t>(0), static_cast<::System::Object*>(nullptr), static_cast<::System::Object*>(nullptr), ::System::box<bool>(false)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1965), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjFog>(), ::System::Array<::System::Object*>::Of({::System::box<float>(1.0f), ::System::box<float>(0.4f)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1966), static_cast<::ProjectZ::InGame::GameObjects::GameObjectTemplate*>(nullptr));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1967), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjDestroyableStone>(), ::System::Array<::System::Object*>::Of({::System::box<::Microsoft::Xna::Framework::Rectangle>(::ProjectZ::InGame::Graphics::Resources::SourceRectangle(__S(1967))), static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(211), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjWeatherBird>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1478), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjChest>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr), static_cast<::System::Object*>(nullptr), static_cast<::System::Object*>(nullptr), ::System::box<int32_t>(0), ::System::box<bool>(false)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1557), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjItem>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(0)), static_cast<::System::Object*>(__S(0)), static_cast<::System::Object*>(__S(0)), static_cast<::System::Object*>(__S(0)), ::System::box<bool>(false)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1968), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjItemTester>(), ::System::Array<::System::Object*>::Of({::System::box<int32_t>(16)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1969), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjStoreItem>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr), ::System::box<int32_t>(0), ::System::box<int32_t>(1)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1970), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjSignpost>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr), static_cast<::System::Object*>(__S(1607)), ::System::box<::Microsoft::Xna::Framework::Rectangle>(::Microsoft::Xna::Framework::Rectangle(0, 4, 16, 12)), ::System::box<int32_t>(1)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1971), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjSignpost>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr), static_cast<::System::Object*>(__S(1972)), ::System::box<::Microsoft::Xna::Framework::Rectangle>(::Microsoft::Xna::Framework::Rectangle(0, 4, 16, 12)), ::System::box<int32_t>(1)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1973), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjSignpost>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr), static_cast<::System::Object*>(nullptr), ::System::box<::Microsoft::Xna::Framework::Rectangle>(::Microsoft::Xna::Framework::Rectangle(0, 0, 16, 16)), ::System::box<int32_t>(-1)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1974), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjOnPushDialog>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr), ::System::box<int32_t>(16), ::System::box<int32_t>(16), ::System::box<int32_t>(0)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1975), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjOnPushKeySetter>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr), ::System::box<int32_t>(75), ::System::box<bool>(true)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1976), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjOnHitKeySetter>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr), ::System::box<int32_t>(0), ::System::box<bool>(true), ::System::box<int32_t>(16), ::System::box<int32_t>(16)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1977), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjOnDashSpawner>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr), static_cast<::System::Object*>(__S(117))})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1978), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjIslandBackground>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1979), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjAquaticPlant>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1670), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjStoneSpawner>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1980), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjBush>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr), static_cast<::System::Object*>(__S(1291)), ::System::box<bool>(true), ::System::box<bool>(true), ::System::box<bool>(false), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerPlayer), static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1981), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjBush>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr), static_cast<::System::Object*>(__S(1982)), ::System::box<bool>(true), ::System::box<bool>(true), ::System::box<bool>(false), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerPlayer), static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1983), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjBush>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr), static_cast<::System::Object*>(__S(1984)), ::System::box<bool>(false), ::System::box<bool>(false), ::System::box<bool>(true), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerBottom), static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1985), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjBush>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr), static_cast<::System::Object*>(__S(1986)), ::System::box<bool>(false), ::System::box<bool>(false), ::System::box<bool>(true), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerBottom), static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1987), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjBush>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr), static_cast<::System::Object*>(__S(1988)), ::System::box<bool>(false), ::System::box<bool>(false), ::System::box<bool>(true), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerBottom), static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1989), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjBush>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr), static_cast<::System::Object*>(__S(1990)), ::System::box<bool>(false), ::System::box<bool>(false), ::System::box<bool>(true), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerBottom), static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1991), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjBush>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr), static_cast<::System::Object*>(__S(1992)), ::System::box<bool>(false), ::System::box<bool>(false), ::System::box<bool>(true), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerBottom), static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1993), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjBush>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr), static_cast<::System::Object*>(__S(1994)), ::System::box<bool>(false), ::System::box<bool>(false), ::System::box<bool>(true), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerBottom), static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1995), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjBush>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr), static_cast<::System::Object*>(__S(1996)), ::System::box<bool>(false), ::System::box<bool>(false), ::System::box<bool>(true), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerBottom), static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(210), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjMoveStone>(), ::System::Array<::System::Object*>::Of({::System::box<int32_t>(15), static_cast<::System::Object*>(nullptr), static_cast<::System::Object*>(__S(210)), ::System::box<::Microsoft::Xna::Framework::Rectangle>(::Microsoft::Xna::Framework::Rectangle(0, -12, 16, 12)), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerPlayer), ::System::box<int32_t>(1), ::System::box<bool>(true), static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1997), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjMoveStone>(), ::System::Array<::System::Object*>::Of({::System::box<int32_t>(15), static_cast<::System::Object*>(nullptr), static_cast<::System::Object*>(__S(1580)), ::System::box<::Microsoft::Xna::Framework::Rectangle>(::Microsoft::Xna::Framework::Rectangle(0, -16, 16, 16)), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerBottom), ::System::box<int32_t>(0), ::System::box<bool>(false), static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1998), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjMoveStone>(), ::System::Array<::System::Object*>::Of({::System::box<int32_t>(15), static_cast<::System::Object*>(nullptr), static_cast<::System::Object*>(__S(1999)), ::System::box<::Microsoft::Xna::Framework::Rectangle>(::Microsoft::Xna::Framework::Rectangle(0, -16, 16, 16)), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerBottom), ::System::box<int32_t>(0), ::System::box<bool>(false), static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2000), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjMoveStone>(), ::System::Array<::System::Object*>::Of({::System::box<int32_t>(15), static_cast<::System::Object*>(nullptr), static_cast<::System::Object*>(__S(2001)), ::System::box<::Microsoft::Xna::Framework::Rectangle>(::Microsoft::Xna::Framework::Rectangle(0, -16, 16, 16)), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerBottom), ::System::box<int32_t>(0), ::System::box<bool>(false), static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2002), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjMoveStone>(), ::System::Array<::System::Object*>::Of({::System::box<int32_t>(15), static_cast<::System::Object*>(nullptr), static_cast<::System::Object*>(__S(2003)), ::System::box<::Microsoft::Xna::Framework::Rectangle>(::Microsoft::Xna::Framework::Rectangle(0, -16, 16, 16)), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerBottom), ::System::box<int32_t>(0), ::System::box<bool>(false), static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2004), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjLeverStone>(), ::System::Array<::System::Object*>::Of({::System::box<int32_t>(0)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1013), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjStone>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1292)), static_cast<::System::Object*>(nullptr), static_cast<::System::Object*>(nullptr), static_cast<::System::Object*>(__S(1013)), ::System::box<bool>(false), ::System::box<bool>(false), ::System::box<bool>(false)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2005), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjStone>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(2006)), static_cast<::System::Object*>(nullptr), static_cast<::System::Object*>(nullptr), static_cast<::System::Object*>(__S(1013)), ::System::box<bool>(false), ::System::box<bool>(false), ::System::box<bool>(false)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2007), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjStone>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1293)), static_cast<::System::Object*>(nullptr), static_cast<::System::Object*>(nullptr), static_cast<::System::Object*>(nullptr), ::System::box<bool>(false), ::System::box<bool>(false), ::System::box<bool>(false)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(763), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjStone>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(2008)), static_cast<::System::Object*>(nullptr), static_cast<::System::Object*>(nullptr), static_cast<::System::Object*>(__S(1013)), ::System::box<bool>(false), ::System::box<bool>(true), ::System::box<bool>(false)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2009), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjStone>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(2010)), static_cast<::System::Object*>(nullptr), static_cast<::System::Object*>(nullptr), static_cast<::System::Object*>(__S(1013)), ::System::box<bool>(false), ::System::box<bool>(true), ::System::box<bool>(false)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2011), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjStone>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1638)), static_cast<::System::Object*>(nullptr), static_cast<::System::Object*>(nullptr), static_cast<::System::Object*>(nullptr), ::System::box<bool>(false), ::System::box<bool>(false), ::System::box<bool>(false)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2012), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjStone>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(2013)), static_cast<::System::Object*>(nullptr), static_cast<::System::Object*>(nullptr), static_cast<::System::Object*>(nullptr), ::System::box<bool>(true), ::System::box<bool>(false), ::System::box<bool>(false)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2014), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjCastleDoor>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1447), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjCactus>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2015), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjOverworldTeleporter>(), ::System::Array<::System::Object*>::Of({::System::box<int32_t>(-1)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1439), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjBridge>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2016), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjPullBridge>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr), ::System::box<bool>(false)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2017), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjWaterfall>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2018), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjBook>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr), static_cast<::System::Object*>(nullptr), ::System::box<int32_t>(0)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1426), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjBed>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr), static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1625), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjRaft>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2019), static_cast<::ProjectZ::InGame::GameObjects::GameObjectTemplate*>(nullptr));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2020), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Identifiers::ObjDungeon>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr), ::System::box<bool>(true), ::System::box<int32_t>(0)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2021), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Identifiers::ObjDungeonEgg>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr), ::System::box<bool>(true)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2022), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Identifiers::ObjCastle>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr), ::System::box<bool>(true)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2023), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Dungeon::ObjNoFollower>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2024), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjCameraField>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2025), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjCameraFieldEnding>(), ::System::Array<::System::Object*>::Of({::System::box<int32_t>(0)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2026), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjCameraFieldBoss>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2027), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjCameraFieldMStalfos>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr), ::System::box<int32_t>(0)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2028), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjUpperLevel>(), ::System::Array<::System::Object*>::Of({::System::box<int32_t>(1)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2029), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjUpperLevel>(), ::System::Array<::System::Object*>::Of({::System::box<int32_t>(2)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2030), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonBlackRoom>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr), ::System::box<int32_t>(160), ::System::box<int32_t>(128)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2031), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Dungeon::ObjRoomDarkener>(), ::System::Array<::System::Object*>::Of({::System::box<float>(0.8f), ::System::box<float>(0.1f)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2032), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjColorShift>(), ::System::Array<::System::Object*>::Of({::System::box<int32_t>(0), ::System::box<int32_t>(16), ::System::box<int32_t>(16)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2033), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjKeyhole>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr), static_cast<::System::Object*>(nullptr), static_cast<::System::Object*>(nullptr), ::System::box<int32_t>(2250), ::System::box<float>(1.75f), ::System::box<float>(5.5f), ::System::box<int32_t>(2800)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2034), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjEnemyTrigger>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr), ::System::box<bool>(false)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2035), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjEnemyDeathSync>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr), ::System::box<bool>(false), ::System::box<float>(50.0f)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2036), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjHitTrigger>(), ::System::Array<::System::Object*>::Of({::System::box<int32_t>(0), static_cast<::System::Object*>(nullptr), ::System::box<int32_t>(16), ::System::box<int32_t>(16), ::System::box<int32_t>(200), ::System::box<bool>(true), ::System::box<bool>(true)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2037), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Dungeon::ObjKillTrigger>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2038), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Dungeon::ObjGraveTrigger>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2039), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjObjectHider>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2040), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Identifiers::Obj2DMode>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2041), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjLadder>(), ::System::Array<::System::Object*>::Of({::System::box<bool>(false)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2042), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjLadder>(), ::System::Array<::System::Object*>::Of({::System::box<bool>(true)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2043), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjPullLever>(), ::System::Array<::System::Object*>::Of({::System::box<float>(0.18f), static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2044), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonDoor>(), ::System::Array<::System::Object*>::Of({::System::box<int32_t>(0), static_cast<::System::Object*>(nullptr), ::System::box<int32_t>(0), static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2045), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonEntrance>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(2046)), static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1369), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonSixEntry>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2047), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Dungeon::ObjTower>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1586), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjMermaidStatue>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2048), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Dungeon::ObjDestroyableBarrier>(), ::System::Array<::System::Object*>::Of({::System::box<::Microsoft::Xna::Framework::Rectangle>(::ProjectZ::InGame::Graphics::Resources::SourceRectangle(__S(2048))), static_cast<::System::Object*>(__S(0)), ::System::box<int32_t>(0), ::System::box<bool>(false), static_cast<::System::Object*>(__S(1342))})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2049), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Dungeon::ObjDestroyableBarrier>(), ::System::Array<::System::Object*>::Of({::System::box<::Microsoft::Xna::Framework::Rectangle>(::ProjectZ::InGame::Graphics::Resources::SourceRectangle(__S(2050))), static_cast<::System::Object*>(__S(0)), ::System::box<int32_t>(0), ::System::box<bool>(true), static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2051), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Dungeon::ObjDestroyableBarrier>(), ::System::Array<::System::Object*>::Of({::System::box<::Microsoft::Xna::Framework::Rectangle>(::ProjectZ::InGame::Graphics::Resources::SourceRectangle(__S(2052))), static_cast<::System::Object*>(__S(0)), ::System::box<int32_t>(0), ::System::box<bool>(true), static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2053), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Dungeon::ObjDestroyableBarrier>(), ::System::Array<::System::Object*>::Of({::System::box<::Microsoft::Xna::Framework::Rectangle>(::ProjectZ::InGame::Graphics::Resources::SourceRectangle(__S(2054))), static_cast<::System::Object*>(__S(0)), ::System::box<int32_t>(0), ::System::box<bool>(true), static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2055), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Dungeon::ObjDestroyableBarrier>(), ::System::Array<::System::Object*>::Of({::System::box<::Microsoft::Xna::Framework::Rectangle>(::ProjectZ::InGame::Graphics::Resources::SourceRectangle(__S(2056))), static_cast<::System::Object*>(__S(0)), ::System::box<int32_t>(0), ::System::box<bool>(true), static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2057), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjCrystal>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(2058)), ::System::box<int32_t>(0), ::System::box<bool>(false), static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2059), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjCrystal>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(2060)), ::System::box<int32_t>(1), ::System::box<bool>(false), static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2061), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjCrystal>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(2062)), ::System::box<int32_t>(1), ::System::box<bool>(false), static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2063), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjCrystal>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(1498)), ::System::box<int32_t>(1), ::System::box<bool>(true), static_cast<::System::Object*>(__S(1498))})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2064), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Dungeon::ObjBreakingFloor>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(2065))})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2066), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Dungeon::ObjBreakingFloor>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(2067))})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2068), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Dungeon::ObjBreakingFloor>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(2069))})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2070), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Dungeon::ObjBreakingFloor>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(2071))})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2072), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Dungeon::ObjBreakingFloor>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(2073))})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2074), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Dungeon::ObjBreakingFloor>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(2075))})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2076), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Dungeon::ObjBreakingFloor>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(2077))})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2078), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Dungeon::ObjBreakingFloor>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(2079))})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2080), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Dungeon::ObjBreakingFloor>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(2081))})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2082), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonBlacker>(), ::System::Array<::System::Object*>::Of({::System::box<int32_t>(255), ::System::box<int32_t>(255), ::System::box<int32_t>(255), ::System::box<int32_t>(200)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2083), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonBlacker>(), ::System::Array<::System::Object*>::Of({::System::box<int32_t>(255), ::System::box<int32_t>(220), ::System::box<int32_t>(180), ::System::box<int32_t>(175)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2084), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonBlacker>(), ::System::Array<::System::Object*>::Of({::System::box<int32_t>(255), ::System::box<int32_t>(230), ::System::box<int32_t>(200), ::System::box<int32_t>(125)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2085), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjMusic>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2086), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjMusicTile>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2087), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjCompassSound>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2088), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjShoreSound>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2089), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjWaterfallSound>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2090), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonFairy>(), ::System::Array<::System::Object*>::Of({::System::box<int32_t>(0), static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2091), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Dungeon::ObjBall>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2092), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonPillar>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1575), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjLava>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2093), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjLavaField>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(2094)), ::System::box<int32_t>(4), ::System::box<int32_t>(175), ::System::box<bool>(true), ::System::box<int32_t>(0), ::System::box<int32_t>(::ProjectZ::InGame::Things::Values::LayerBackground)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2095), static_cast<::ProjectZ::InGame::GameObjects::GameObjectTemplate*>(nullptr));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2096), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjLight>(), ::System::Array<::System::Object*>::Of({::System::box<int32_t>(128), ::System::box<int32_t>(255), ::System::box<int32_t>(255), ::System::box<int32_t>(255), ::System::box<int32_t>(255), ::System::box<int32_t>(0)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2097), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjLight>(), ::System::Array<::System::Object*>::Of({::System::box<int32_t>(128), ::System::box<int32_t>(255), ::System::box<int32_t>(255), ::System::box<int32_t>(255), ::System::box<int32_t>(100), ::System::box<int32_t>(0)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2098), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjLight>(), ::System::Array<::System::Object*>::Of({::System::box<int32_t>(128), ::System::box<int32_t>(255), ::System::box<int32_t>(255), ::System::box<int32_t>(255), ::System::box<int32_t>(100), ::System::box<int32_t>(0)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2099), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjLight>(), ::System::Array<::System::Object*>::Of({::System::box<int32_t>(96), ::System::box<int32_t>(255), ::System::box<int32_t>(200), ::System::box<int32_t>(200), ::System::box<int32_t>(200), ::System::box<int32_t>(0)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2100), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjLightSprite>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr), ::System::box<int32_t>(255), ::System::box<int32_t>(255), ::System::box<int32_t>(255), ::System::box<int32_t>(100), ::System::box<int32_t>(0), ::System::box<int32_t>(0)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2101), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjLamp>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(2102)), ::System::box<int32_t>(0), ::System::box<bool>(true), ::System::box<bool>(false), static_cast<::System::Object*>(nullptr), ::System::box<bool>(true)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2103), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjLamp>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(2104)), ::System::box<int32_t>(0), ::System::box<bool>(false), ::System::box<bool>(false), static_cast<::System::Object*>(nullptr), ::System::box<bool>(true)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2105), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjLamp>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(2106)), ::System::box<int32_t>(0), ::System::box<bool>(false), ::System::box<bool>(false), static_cast<::System::Object*>(nullptr), ::System::box<bool>(true)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2107), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjLamp>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(2108)), ::System::box<int32_t>(0), ::System::box<bool>(false), ::System::box<bool>(false), static_cast<::System::Object*>(nullptr), ::System::box<bool>(true)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2109), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjLamp>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(2110)), ::System::box<int32_t>(0), ::System::box<bool>(false), ::System::box<bool>(false), static_cast<::System::Object*>(nullptr), ::System::box<bool>(true)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2111), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjLamp>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(2112)), ::System::box<int32_t>(0), ::System::box<bool>(false), ::System::box<bool>(false), static_cast<::System::Object*>(nullptr), ::System::box<bool>(true)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2113), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjLamp>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(2112)), ::System::box<int32_t>(1), ::System::box<bool>(false), ::System::box<bool>(false), static_cast<::System::Object*>(nullptr), ::System::box<bool>(true)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2114), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjLamp>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(2112)), ::System::box<int32_t>(2), ::System::box<bool>(false), ::System::box<bool>(false), static_cast<::System::Object*>(nullptr), ::System::box<bool>(true)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2115), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjLamp>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(2112)), ::System::box<int32_t>(3), ::System::box<bool>(false), ::System::box<bool>(false), static_cast<::System::Object*>(nullptr), ::System::box<bool>(true)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2116), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjLamp>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(2117)), ::System::box<int32_t>(0), ::System::box<bool>(false), ::System::box<bool>(false), static_cast<::System::Object*>(nullptr), ::System::box<bool>(true)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2118), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjLamp>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(2117)), ::System::box<int32_t>(1), ::System::box<bool>(false), ::System::box<bool>(false), static_cast<::System::Object*>(nullptr), ::System::box<bool>(true)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2119), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjLamp>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(2117)), ::System::box<int32_t>(2), ::System::box<bool>(false), ::System::box<bool>(false), static_cast<::System::Object*>(nullptr), ::System::box<bool>(true)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2120), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjLamp>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(2117)), ::System::box<int32_t>(3), ::System::box<bool>(false), ::System::box<bool>(false), static_cast<::System::Object*>(nullptr), ::System::box<bool>(true)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2121), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjLamp>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(2122)), ::System::box<int32_t>(0), ::System::box<bool>(false), ::System::box<bool>(false), static_cast<::System::Object*>(nullptr), ::System::box<bool>(true)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2123), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjLamp>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(2122)), ::System::box<int32_t>(1), ::System::box<bool>(false), ::System::box<bool>(false), static_cast<::System::Object*>(nullptr), ::System::box<bool>(true)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2124), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjLamp>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(2122)), ::System::box<int32_t>(2), ::System::box<bool>(false), ::System::box<bool>(false), static_cast<::System::Object*>(nullptr), ::System::box<bool>(true)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2125), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjLamp>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(2122)), ::System::box<int32_t>(3), ::System::box<bool>(false), ::System::box<bool>(false), static_cast<::System::Object*>(nullptr), ::System::box<bool>(true)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2126), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjLamp>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(2127)), ::System::box<int32_t>(0), ::System::box<bool>(false), ::System::box<bool>(false), static_cast<::System::Object*>(nullptr), ::System::box<bool>(true)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2128), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjLamp>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(2129)), ::System::box<int32_t>(0), ::System::box<bool>(false), ::System::box<bool>(false), static_cast<::System::Object*>(nullptr), ::System::box<bool>(true)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2130), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Dungeon::ObjDestroyableBarrier>(), ::System::Array<::System::Object*>::Of({::System::box<::Microsoft::Xna::Framework::Rectangle>(::ProjectZ::InGame::Graphics::Resources::SourceRectangle(__S(2131))), static_cast<::System::Object*>(__S(0)), ::System::box<int32_t>(0), ::System::box<bool>(true), static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2132), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Dungeon::ObjDestroyableBarrier>(), ::System::Array<::System::Object*>::Of({::System::box<::Microsoft::Xna::Framework::Rectangle>(::ProjectZ::InGame::Graphics::Resources::SourceRectangle(__S(2133))), static_cast<::System::Object*>(__S(0)), ::System::box<int32_t>(0), ::System::box<bool>(true), static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2134), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Dungeon::ObjDestroyableBarrier>(), ::System::Array<::System::Object*>::Of({::System::box<::Microsoft::Xna::Framework::Rectangle>(::ProjectZ::InGame::Graphics::Resources::SourceRectangle(__S(2135))), static_cast<::System::Object*>(__S(0)), ::System::box<int32_t>(0), ::System::box<bool>(true), static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2136), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Dungeon::ObjDestroyableBarrier>(), ::System::Array<::System::Object*>::Of({::System::box<::Microsoft::Xna::Framework::Rectangle>(::ProjectZ::InGame::Graphics::Resources::SourceRectangle(__S(2137))), static_cast<::System::Object*>(__S(0)), ::System::box<int32_t>(0), ::System::box<bool>(false), static_cast<::System::Object*>(__S(2138))})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2139), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Dungeon::ObjDestroyableBarrier>(), ::System::Array<::System::Object*>::Of({::System::box<::Microsoft::Xna::Framework::Rectangle>(::ProjectZ::InGame::Graphics::Resources::SourceRectangle(__S(2140))), static_cast<::System::Object*>(__S(0)), ::System::box<int32_t>(0), ::System::box<bool>(true), static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2141), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Dungeon::ObjDestroyableBarrier>(), ::System::Array<::System::Object*>::Of({::System::box<::Microsoft::Xna::Framework::Rectangle>(::ProjectZ::InGame::Graphics::Resources::SourceRectangle(__S(2142))), static_cast<::System::Object*>(__S(0)), ::System::box<int32_t>(0), ::System::box<bool>(true), static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2143), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Dungeon::ObjDestroyableBarrier>(), ::System::Array<::System::Object*>::Of({::System::box<::Microsoft::Xna::Framework::Rectangle>(::ProjectZ::InGame::Graphics::Resources::SourceRectangle(__S(2144))), static_cast<::System::Object*>(__S(0)), ::System::box<int32_t>(0), ::System::box<bool>(true), static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2145), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Dungeon::ObjDestroyableBarrier>(), ::System::Array<::System::Object*>::Of({::System::box<::Microsoft::Xna::Framework::Rectangle>(::ProjectZ::InGame::Graphics::Resources::SourceRectangle(__S(2146))), static_cast<::System::Object*>(__S(0)), ::System::box<int32_t>(0), ::System::box<bool>(true), static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2147), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Dungeon::ObjDestroyableBarrier>(), ::System::Array<::System::Object*>::Of({::System::box<::Microsoft::Xna::Framework::Rectangle>(::ProjectZ::InGame::Graphics::Resources::SourceRectangle(__S(2148))), static_cast<::System::Object*>(__S(0)), ::System::box<int32_t>(0), ::System::box<bool>(true), static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2149), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonSwitch>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1360), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonOneWay>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2150), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonTeleporter>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr), static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2151), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjKeyholeBlock>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2152), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonBarrier>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr), ::System::box<bool>(false), ::System::box<int32_t>(0), ::System::box<bool>(false)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2153), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonBarrier>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr), ::System::box<bool>(false), ::System::box<int32_t>(1), ::System::box<bool>(false)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2154), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonBarrier>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr), ::System::box<bool>(false), ::System::box<int32_t>(2), ::System::box<bool>(false)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2155), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonColorSwitch>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr), ::System::box<int32_t>(0), ::System::box<int32_t>(2), ::System::box<int32_t>(0), ::System::box<int32_t>(0)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2156), static_cast<::ProjectZ::InGame::GameObjects::GameObjectTemplate*>(nullptr));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1195), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjHole>(), ::System::Array<::System::Object*>::Of({::System::box<int32_t>(14), ::System::box<int32_t>(14), ::System::box<::Microsoft::Xna::Framework::Rectangle>(::Microsoft::Xna::Framework::Rectangle::get_Empty()), ::System::box<int32_t>(1), ::System::box<int32_t>(1), ::System::box<int32_t>(0)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2157), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjHole>(), ::System::Array<::System::Object*>::Of({::System::box<int32_t>(14), ::System::box<int32_t>(14), ::System::box<::Microsoft::Xna::Framework::Rectangle>(::ProjectZ::InGame::Graphics::Resources::SourceRectangle(__S(1538))), ::System::box<int32_t>(1), ::System::box<int32_t>(1), ::System::box<int32_t>(0)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2158), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjHole>(), ::System::Array<::System::Object*>::Of({::System::box<int32_t>(16), ::System::box<int32_t>(16), ::System::box<::Microsoft::Xna::Framework::Rectangle>(::Microsoft::Xna::Framework::Rectangle::get_Empty()), ::System::box<int32_t>(0), ::System::box<int32_t>(0), ::System::box<int32_t>(0)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2159), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjHoleResetPoint>(), ::System::Array<::System::Object*>::Of({::System::box<int32_t>(0)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2160), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjHoleTeleporter>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr), static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1427), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjBoat>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2161), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjMovingPlatform>(), ::System::Array<::System::Object*>::Of({::System::box<int32_t>(0), ::System::box<int32_t>(0), ::System::box<float>(0.0f), ::System::box<int32_t>(1000), ::System::box<int32_t>(0)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2162), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjChainPlatform>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr), ::System::box<int32_t>(0), ::System::box<int32_t>(0)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2163), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjSpikes2D>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2164), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjRollBandDungeon>(), ::System::Array<::System::Object*>::Of({::System::box<int32_t>(0)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2165), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonOwl>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2166), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonHorseHead>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr), ::System::box<int32_t>(0)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2167), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Dungeon::ObjColorJumpTile>(), ::System::Array<::System::Object*>::Of({::System::box<int32_t>(0)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1636), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjSpikes>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2168), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjIceBlock>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2169), static_cast<::ProjectZ::InGame::GameObjects::GameObjectTemplate*>(nullptr));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2170), static_cast<::ProjectZ::InGame::GameObjects::GameObjectTemplate*>(nullptr));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2171), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::NPCs::ObjPerson>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr), ::System::box<::Microsoft::Xna::Framework::Rectangle>(::Microsoft::Xna::Framework::Rectangle(0, 0, 14, 10)), ::System::box<::Microsoft::Xna::Framework::Vector2>(::Microsoft::Xna::Framework::Vector2::get_Zero()), static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2172), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::NPCs::ObjPersonNew>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr), static_cast<::System::Object*>(nullptr), static_cast<::System::Object*>(nullptr), static_cast<::System::Object*>(nullptr), ::System::box<::Microsoft::Xna::Framework::Rectangle>(::Microsoft::Xna::Framework::Rectangle(0, 0, 14, 10)), ::System::box<bool>(false), ::System::box<int32_t>(32)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2173), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::NPCs::ObjLetterBoy>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2174), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::NPCs::ObjLetterGirl>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2175), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::NPCs::ObjMarin>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2176), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjMarinDisabler>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2177), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::NPCs::ObjGrandmother>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr), static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2178), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjMarinDungeonEntry>(), ::System::Array<::System::Object*>::Of({::System::box<int32_t>(0), ::System::box<int32_t>(0)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1507), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::NPCs::ObjOwl>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr), ::System::box<::Microsoft::Xna::Framework::Rectangle>(::Microsoft::Xna::Framework::Rectangle(-16, 32, 48, 32)), ::System::box<bool>(false), static_cast<::System::Object*>(__S(1507)), ::System::box<int32_t>(0), ::System::box<bool>(false)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2179), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::NPCs::ObjFisherman>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2180), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::NPCs::ObjAlligator>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2181), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::NPCs::ObjRaccoon>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2182), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::NPCs::ObjShopkeeper>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2183), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::NPCs::ObjTracy>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2184), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::NPCs::ObjMamu>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2185), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::NPCs::ObjManbo>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2186), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::NPCs::ObjWalrus>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2187), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::NPCs::ObjWalrusSwim>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2188), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::NPCs::ObjMermaid>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(513), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::NPCs::ObjGhost>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2189), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::NPCs::ObjPapahlLost>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2190), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::NPCs::ObjPhotoMouse>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr), static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2191), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::NPCs::ObjChickenDude>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2192), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::NPCs::ObjPainter>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2193), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::NPCs::ObjHippo>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(213), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjPainting>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr), static_cast<::System::Object*>(__S(213)), ::System::box<::Microsoft::Xna::Framework::Rectangle>(::Microsoft::Xna::Framework::Rectangle(0, 4, 16, 12)), ::System::box<int32_t>(1)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2194), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::NPCs::ObjTrendy>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2195), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2196), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::NPCs::ObjBowWow>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2197), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::NPCs::ObjMonkey>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2198), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::NPCs::ObjBowWowSmall>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2199), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::NPCs::ObjBird>(), ::System::Array<::System::Object*>::Of({::System::box<bool>(false)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2200), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::NPCs::ObjCock>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2201), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::NPCs::ObjLetterBird>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(2202))})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2203), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::NPCs::ObjLetterBird>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(__S(2204))})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2205), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::NPCs::ObjDog>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2206), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::NPCs::ObjMouse>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2207), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::NPCs::ObjFrog>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2208), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::NPCs::ObjButterfly>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(473), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::NPCs::ObjFairy>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2209), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::NPCs::ObjBat>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2210), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::NPCs::ObjColorDungeonNPC>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr), ::System::box<bool>(false)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2211), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::NPCs::ObjHoneycomb>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2212), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjZZZSpawner>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2213), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::NPCs::ObjFish>(), ::System::Array<::System::Object*>::Of({::System::box<int32_t>(0), ::System::box<int32_t>(0), ::System::box<int32_t>(0)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2214), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::NPCs::ObjFish>(), ::System::Array<::System::Object*>::Of({::System::box<int32_t>(1), ::System::box<int32_t>(0), ::System::box<int32_t>(0)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2215), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::NPCs::ObjLinkFishing>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2216), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::NPCs::ObjBallGame>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2217), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::NPCs::ObjBallChildrenAttacked>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2218), static_cast<::ProjectZ::InGame::GameObjects::GameObjectTemplate*>(nullptr));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2219), static_cast<::ProjectZ::InGame::GameObjects::GameObjectTemplate*>(nullptr));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2220), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjEnemyRespawner>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr), static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2221), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Enemies::EnemySeaUrchin>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2222), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Enemies::EnemyOctorok>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2223), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Enemies::EnemyOctorokWinged>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2224), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Enemies::EnemyLeever>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2225), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Enemies::EnemyCrab>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2226), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblin>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2227), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinSword>(), ::System::Array<::System::Object*>::Of({::System::box<bool>(false)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2228), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Enemies::EnemyShroudedStalfos>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2229), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Enemies::EnemyStalfosKnight>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2230), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinPig>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2231), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinPigSword>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2232), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Enemies::EnemyDarknutSpear>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2233), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Enemies::EnemyDarknut>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2234), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Dungeon::ObjWallKnight>(), ::System::Array<::System::Object*>::Of({::System::box<bool>(false)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2235), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Enemies::EnemyMadBomber>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2236), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Enemies::EnemyBladeTrap>(), ::System::Array<::System::Object*>::Of({::System::box<int32_t>(0), ::System::box<int32_t>(0), ::System::box<int32_t>(0), ::System::box<int32_t>(0), ::System::box<bool>(false)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2237), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Enemies::EnemyHardhatBeetle>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2238), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Enemies::EnemyGreenZol>(), ::System::Array<::System::Object*>::Of({::System::box<int32_t>(0), ::System::box<bool>(false), static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2239), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Enemies::EnemyRedZol>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2240), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Enemies::EnemyGel>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2241), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Enemies::EnemyKeese>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2242), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Enemies::EnemySpark>(), ::System::Array<::System::Object*>::Of({::System::box<int32_t>(0), ::System::box<bool>(true), static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2243), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Enemies::EnemyAntiFairy>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2244), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Enemies::EnemyMiniMoldorm>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2245), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Enemies::EnemyPolsVoice>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2246), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Enemies::EnemyBooBuddy>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2247), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Enemies::EnemyBomber>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2248), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Enemies::EnemyPokey>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2249), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Enemies::EnemySpinyBeetle>(), ::System::Array<::System::Object*>::Of({::System::box<int32_t>(0)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2250), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Enemies::EnemyTektite>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2251), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Enemies::EnemyStalfosOrange>(), ::System::Array<::System::Object*>::Of({::System::box<bool>(false)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2252), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Enemies::EnemyStalfosGreen>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2253), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Enemies::EnemyArmos>(), ::System::Array<::System::Object*>::Of({::System::box<bool>(false)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2254), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Enemies::EnemyVacuum>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr), static_cast<::System::Object*>(nullptr), ::System::box<bool>(false)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2255), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Enemies::EnemyBombite>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2256), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Enemies::EnemyBombiteGreen>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2257), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Enemies::EnemyLikeLike>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2258), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Enemies::EnemyBuzzBlob>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2259), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Enemies::EnemyRiverZora>(), ::System::Array<::System::Object*>::Of({::System::box<bool>(false), ::System::box<int32_t>(0), ::System::box<int32_t>(0)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2260), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Enemies::EnemyCrow>(), ::System::Array<::System::Object*>::Of({::System::box<bool>(false)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2261), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Enemies::EnemyRaven>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2262), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Enemies::EnemyGhini>(), ::System::Array<::System::Object*>::Of({::System::box<bool>(false), ::System::box<bool>(false), static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2263), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Enemies::EnemyGhiniGiant>(), ::System::Array<::System::Object*>::Of({::System::box<bool>(false), static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(1329), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Enemies::EnemyZombie>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2264), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Enemies::ObjZombieSpawner>(), ::System::Array<::System::Object*>::Of({::System::box<int32_t>(1250)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2265), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Enemies::EnemyPincer>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2266), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Enemies::EnemyBeetle>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2267), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjBeetleSpawner>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2268), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Enemies::EnemySpikedBeetle>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2269), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Enemies::EnemyGopongaFlower>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2270), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Enemies::EnemyGopongaFlowerGiant>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2271), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Enemies::EnemyFish>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2272), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Enemies::EnemyCardBoy>(), ::System::Array<::System::Object*>::Of({::System::box<int32_t>(0), static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2273), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Enemies::EnemyMonkey>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2274), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Enemies::EnemyTorchTrap>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2275), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Enemies::EnemyPairodd>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2276), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Enemies::EnemyMaskMimic>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2277), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Enemies::EnemyArmMimic>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2278), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Enemies::EnemyWaterTektite>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2279), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Enemies::EnemyPeahat>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2280), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Enemies::EnemyIronMask>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2281), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Enemies::EnemyStar>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2282), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Enemies::EnemyFlyingTile>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr), ::System::box<int32_t>(0), ::System::box<int32_t>(0)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2283), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Enemies::EnemyWizzrobe>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2284), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Enemies::EnemyBeamos>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2285), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Enemies::EnemyCamoGoblin>(), ::System::Array<::System::Object*>::Of({::System::box<int32_t>(0)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2286), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Enemies::EnemyBonePutter>(), ::System::Array<::System::Object*>::Of({::System::box<bool>(true)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2287), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Enemies::EnemyKarakoro>(), ::System::Array<::System::Object*>::Of({::System::box<int32_t>(0), static_cast<::System::Object*>(nullptr), static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2288), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Enemies::EnemyGibdo>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2289), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Enemies::EnemyAntiKirby>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2290), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Enemies::EnemyVire>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2291), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Enemies::EnemyRope>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2292), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Enemies::EnemyFlameFountain>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2293), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Enemies::EnemyFloorLayer>(), ::System::Array<::System::Object*>::Of({::System::box<int32_t>(0), static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2294), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Enemies::EnemyRockSpawner>(), ::System::Array<::System::Object*>::Of({::System::box<int32_t>(160), ::System::box<int32_t>(128)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2295), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Enemies::EnemyAnglerFry>(), ::System::Array<::System::Object*>::Of({::System::box<int32_t>(0)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2296), static_cast<::ProjectZ::InGame::GameObjects::GameObjectTemplate*>(nullptr));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2297), static_cast<::ProjectZ::InGame::GameObjects::GameObjectTemplate*>(nullptr));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2298), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Enemies::EnemyGoomba>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2299), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Enemies::EnemyCheepCheep>(), ::System::Array<::System::Object*>::Of({::System::box<int32_t>(0), ::System::box<bool>(false)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2300), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Enemies::EnemyBloober>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2301), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Enemies::EnemyGiantBubble>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2302), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Enemies::EnemyThwimp>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2303), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Enemies::EnemyPiranhaPlant>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2304), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Enemies::EnemyMegaThwomp>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2305), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::EnemySpikedThwomp>(), ::System::Array<::System::Object*>::Of({})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2306), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Enemies::EnemyPodoboo>(), ::System::Array<::System::Object*>::Of({::System::box<int32_t>(0)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2307), static_cast<::ProjectZ::InGame::GameObjects::GameObjectTemplate*>(nullptr));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2308), static_cast<::ProjectZ::InGame::GameObjects::GameObjectTemplate*>(nullptr));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2309), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::MidBoss::MBossRollingBones>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr), static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2310), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::MidBoss::MBossKingMoblin>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr), static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2311), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::MidBoss::MBossHinox>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr), ::System::box<int32_t>(0)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2312), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::MidBoss::MBossBallAndChainSoldier>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2313), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::MidBoss::MBossDodongoSnake>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr), ::System::box<int32_t>(0), ::System::box<bool>(false)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2314), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::MidBoss::MBossDesertLanmola>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr), static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2315), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::MidBoss::MBossCueBall>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr), static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2316), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::MidBoss::MBossMasterStalfos>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr), ::System::box<int32_t>(0)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2317), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::MidBoss::MBossGohma>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr), ::System::box<bool>(false)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2318), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::MidBoss::MBossArmosKnight>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2319), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::MidBoss::MBossSmasher>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2320), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::MidBoss::MBossStoneHinox>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2321), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::MidBoss::MBossGiantBuzzBlob>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2322), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::MidBoss::MBossGrimCreeper>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2323), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Bosses::MBossTurtleRock>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2324), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::MidBoss::MBossBlaino>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr), static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2325), static_cast<::ProjectZ::InGame::GameObjects::GameObjectTemplate*>(nullptr));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2326), static_cast<::ProjectZ::InGame::GameObjects::GameObjectTemplate*>(nullptr));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2327), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Bosses::BossMoldorm>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr), static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2328), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Bosses::BossGenieBottle>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2329), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEye>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr), static_cast<::System::Object*>(nullptr), static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2330), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Bosses::BossAnglerFish>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2331), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEelSpawn>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(749), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Bosses::BossFacade>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr), static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2332), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Bosses::BossHardhitBeetle>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2333), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Bosses::BossEvilEagle>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2334), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Bosses::BossHotHead>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr)})));
    ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->Add(__S(2335), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectTemplate>())->__ctor(::System::TypeOf<::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss>(), ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(nullptr)})));
    for (::System::Collections::Generic::KeyValuePair<::System::String*, ::ProjectZ::InGame::GameObjects::GameObjectTemplate*> objectTemplate : ::System::iter(*(::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates)))
    {
        ::System::String* name = (objectTemplate).get_Key();
        ::ProjectZ::InGame::GameObjects::GameObjectTemplate* gameObjectTemplate = (objectTemplate).get_Value();
        if ((static_cast<::System::Object*>(gameObjectTemplate) == static_cast<::System::Object*>(nullptr)))
        {
            continue;
        }
        for (::System::Reflection::ConstructorInfo* constructor : ::System::iter(*(gameObjectTemplate->ObjectType->GetConstructors())))
        {
            ::System::Array<::System::Reflection::ParameterInfo*>* parameters = constructor->GetParameters();
            if (((gameObjectTemplate->Parameter->get_Length() + 3) != parameters->get_Length()))
            {
                continue;
            }
            bool correctParameter = true;
            {
                int32_t i = 3;
                for (; (i < parameters->get_Length()); (i++))
                {
                    if (((gameObjectTemplate->Parameter->at((i - 3)) != static_cast<::System::Object*>(nullptr)) && (parameters->at(i)->get_ParameterType() != gameObjectTemplate->Parameter->at((i - 3))->GetType())))
                    {
                        (correctParameter = false);
                        break;
                    }
                }
            }
            if ((!correctParameter))
            {
                continue;
            }
            ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectSpawner->Add(name, ::ProjectZ::Base::ObjActivator::GetActivator<::ProjectZ::InGame::GameObjects::Base::GameObject*>(constructor));
            ::ProjectZ::InGame::GameObjects::GameObjectTemplates::GameObjectParameter->Add(name, constructor->GetParameters());
        }
    }
    if (::ProjectZ::Game1::EditorMode)
    {
        { auto __t1 = ::ProjectZ::Game1::EditorManager; if (__t1 != nullptr) { __t1->PopulateEditorObjectTemplates(::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates, ::System::Delegate<::System::Array<::System::Object*>*(::System::Array<::System::Object*>*, ::ProjectZ::InGame::Map::Map*, int32_t, int32_t)>::Method((intptr_t)1695, nullptr, [](::System::Array<::System::Object*>* __a0, ::ProjectZ::InGame::Map::Map* __a1, int32_t __a2, int32_t __a3) -> ::System::Array<::System::Object*>* { return ::ProjectZ::InGame::GameObjects::GameObjectTemplates::AddPositionToParameterArray(__a0, __a1, __a2, __a3); })); } };
    }
}

auto ::ProjectZ::InGame::GameObjects::GameObjectTemplates::AddPositionToParameterArray(::System::Array<::System::Object*>* objParameter, ::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::System::Array<::System::Object*>* {
    if ((static_cast<::System::Object*>(objParameter) == static_cast<::System::Object*>(nullptr)))
    {
        return ::System::Array<::System::Object*>::Of({static_cast<::System::Object*>(map), ::System::box<int32_t>(posX), ::System::box<int32_t>(posY)});
    }
    ::System::Array<::System::Object*>* outParameter = ::System::Array<::System::Object*>::New((objParameter->get_Length() + 3));
    ::System::ArrayBase::Copy(static_cast<::System::ArrayBase*>(objParameter), 0, static_cast<::System::ArrayBase*>(outParameter), 3, objParameter->get_Length());
    (outParameter->at(0) = static_cast<::System::Object*>(map));
    (outParameter->at(1) = ::System::box<int32_t>(posX));
    (outParameter->at(2) = ::System::box<int32_t>(posY));
    return outParameter;
}


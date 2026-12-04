// Generated. Do not edit.
#include "types_impl.h"
// ---- Values.cs
auto ::ProjectZ::InGame::Things::Values::get_PathSaveFolder() -> ::System::String* {
    return ::ProjectZ::InGame::SaveLoad::SaveManager::GetSaveFilePath();
}

auto ::ProjectZ::InGame::Things::Values::get_PathMods() -> ::System::String* {
    return ::ProjectZ::Game1::get_UserDataPaths()->get_ModsRoot();
}

auto ::ProjectZ::InGame::Things::Values::get_ResolvedMods() -> ::System::String* {
    return (::ProjectZ::InGame::Things::Values::_resolvedMods != nullptr ? ::ProjectZ::InGame::Things::Values::_resolvedMods : (::ProjectZ::InGame::Things::Values::_resolvedMods = (((!::System::String::IsNullOrEmpty(::ProjectZ::Game1::get_UserDataPaths()->get_InternalModsRoot())) && ::ProjectZ::InGame::Things::GameFS::IsDirectory(::ProjectZ::Game1::get_UserDataPaths()->get_InternalModsRoot())) ? ::ProjectZ::Game1::get_UserDataPaths()->get_InternalModsRoot() : ::ProjectZ::InGame::Things::Values::get_PathMods())));
}

auto ::ProjectZ::InGame::Things::Values::get_PathAnimationMods() -> ::System::String* {
    return ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::get_ResolvedMods(), __S(368));
}

auto ::ProjectZ::InGame::Things::Values::get_PathDungeonMods() -> ::System::String* {
    return ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::get_ResolvedMods(), __S(369));
}

auto ::ProjectZ::InGame::Things::Values::get_PathGraphicsMods() -> ::System::String* {
    return ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::get_ResolvedMods(), __S(370));
}

auto ::ProjectZ::InGame::Things::Values::get_PathMusicMods() -> ::System::String* {
    return ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::get_ResolvedMods(), __S(371));
}

auto ::ProjectZ::InGame::Things::Values::get_PathLanguageMods() -> ::System::String* {
    return ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::get_ResolvedMods(), __S(372));
}

auto ::ProjectZ::InGame::Things::Values::get_PathLAHDMods() -> ::System::String* {
    return ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::get_ResolvedMods(), __S(373));
}

auto ::ProjectZ::InGame::Things::Values::get_PathMapMods() -> ::System::String* {
    return ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::get_ResolvedMods(), __S(374));
}

auto ::ProjectZ::InGame::Things::Values::get_PathSoundEffectMods() -> ::System::String* {
    return ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::get_ResolvedMods(), __S(375));
}

auto ::ProjectZ::InGame::Things::Values::get_MinHeight() -> int32_t {
    return ::ProjectZ::Game1::get_PlatformPresentation()->get_MinimumHeight();
}

// ---- VirtualButton.cs
auto ::ProjectZ::InGame::Controls::VirtualButton::__ctor(::System::String* sprite, ::ProjectZ::InGame::Controls::CButtons button, ::Microsoft::Xna::Framework::Rectangle bounds) -> ::ProjectZ::InGame::Controls::VirtualButton* {
    this->DisplayAlpha = (static_cast<float>(::ProjectZ::InGame::Things::GameSettings::TouchOpacity) * 0.01f);
    this->ShadowAlpha = (static_cast<float>(::ProjectZ::InGame::Things::GameSettings::ShadowOpacity) * 0.01f);
    (this->Sprite = ::ProjectZ::InGame::Graphics::Resources::GetSprite(sprite));
    (this->SpriteName = sprite);
    (this->Button = button);
    (this->Bounds = bounds);
    (this->DefaultBounds = bounds);
    (this->LayoutAnchor = bounds);
    (this->LayoutKey = ::ProjectZ::InGame::Controls::VirtualController::GetLayoutKey(button));
    (this->IsDown = false);
    (this->WasDown = false);
    (this->TouchId = ::System::Nullable<int32_t>{});
    return this;
}

auto ::ProjectZ::InGame::Controls::VirtualButton::BeginUpdate() -> void {
    (this->WasDown = this->IsDown);
    (this->IsDown = false);
}

auto ::ProjectZ::InGame::Controls::VirtualButton::Pressed() -> bool {
    return (this->IsDown && (!this->WasDown));
}

auto ::ProjectZ::InGame::Controls::VirtualButton::Released() -> bool {
    return ((!this->IsDown) && this->WasDown);
}

auto ::ProjectZ::InGame::Controls::VirtualButton::Contains(::Microsoft::Xna::Framework::Point point) -> bool {
    return (this->Bounds).Contains(point);
}

auto ::ProjectZ::InGame::Controls::VirtualButton::ContainsExpanded(::Microsoft::Xna::Framework::Point point, int32_t padding) -> bool {
    ::Microsoft::Xna::Framework::Rectangle expanded = ::Microsoft::Xna::Framework::Rectangle(((this->Bounds).X - padding), ((this->Bounds).Y - padding), ((this->Bounds).Width + (padding * 2)), ((this->Bounds).Height + (padding * 2)));
    return (expanded).Contains(point);
}

// ---- CBox.cs
auto ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox::__ctor_f_f_f_f_f_f(float posX, float posY, float posZ, float width, float height, float depth) -> ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* {
    (this->Box = ::ProjectZ::Base::Box(posX, posY, posZ, width, height, depth));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox::__ctor_CPosition_f_f_f_f_f_f_b(::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition* position, float offsetX, float offsetY, float offsetZ, float width, float height, float depth, bool followZ) -> ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* {
    (this->OffsetX = offsetX);
    (this->OffsetY = offsetY);
    (this->OffsetZ = offsetZ);
    ((this->Box).Width = width);
    ((this->Box).Height = height);
    ((this->Box).Depth = depth);
    (this->_followZ = followZ);
    this->Set(position);
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox::__ctor_CPosition_f_f_f_f_f(::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition* position, float offsetX, float offsetY, float width, float height, float depth) -> ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* {
    this->::ProjectZ::InGame::GameObjects::Base::CObjects::CBox::__ctor_CPosition_f_f_f_f_f_f_b(position, offsetX, offsetY, 0.0f, width, height, depth, false);
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox::Set(::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition* position) -> void {
    if (this->_followZ)
    {
        position->AddPositionListener(::System::TypeOf<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>(), ([&]() { auto __t1 = this; return ::System::Delegate<void(::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition*)>::Method((intptr_t)2, __t1, [__t1](::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition* __a0) -> void { __t1->UpdateBoxZ(__a0); }); }()));
        this->UpdateBoxZ(position);
    }
    else
    {
        position->AddPositionListener(::System::TypeOf<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>(), ([&]() { auto __t2 = this; return ::System::Delegate<void(::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition*)>::Method((intptr_t)3, __t2, [__t2](::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition* __a0) -> void { __t2->UpdateBox(__a0); }); }()));
        this->UpdateBox(position);
    }
}

auto ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox::UpdateBoxZ(::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition* position) -> void {
    (this->Box = ::ProjectZ::Base::Box((position->get_X() + this->OffsetX), ((position->get_Y() + this->OffsetY) - position->Z), this->OffsetZ, (this->Box).Width, (this->Box).Height, (this->Box).Depth));
}

auto ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox::UpdateBox(::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition* position) -> void {
    (this->Box = ::ProjectZ::Base::Box((position->get_X() + this->OffsetX), (position->get_Y() + this->OffsetY), (position->Z + this->OffsetZ), (this->Box).Width, (this->Box).Height, (this->Box).Depth));
}

// ---- AiTriggerSwitch.cs
auto ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerSwitch::__ctor(int32_t startTime) -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerSwitch* {
    this->::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger::__ctor();
    (this->StartTime = startTime);
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerSwitch::OnInit() -> void {
    (this->State = true);
    (this->CurrentTime = 0.0);
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerSwitch::Update() -> void {
    if ((this->CurrentTime > 0.0))
    {
        (this->CurrentTime -= static_cast<double>(::ProjectZ::Game1::DeltaTime));
    }
    if ((this->CurrentTime <= 0.0))
    {
        (this->State = true);
    }
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerSwitch::Reset() -> void {
    (this->CurrentTime = static_cast<double>(this->StartTime));
    (this->State = false);
}

// ---- AnimationComponent.cs
auto ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent::__ctor(::ProjectZ::InGame::GameObjects::Base::Animator* animator, ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite, ::Microsoft::Xna::Framework::Vector2 spriteOffset) -> ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* {
    this->::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::__ctor();
    (this->Animator = animator);
    (this->Animator->OnFrameChange = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)24, __t1, [__t1]() -> void { __t1->UpdateSprite(); }); }()));
    (this->SpriteOffset = spriteOffset);
    (this->Sprite = sprite);
    (this->Sprite->SprTexture = animator->SprTexture);
    this->UpdateSprite();
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent::UpdateSprite() -> void {
    int32_t offsetX = (this->get_MirroredH() ? -1 : 1);
    ((this->Sprite->DrawOffset).X = ((this->SpriteOffset).X + static_cast<float>((((this->Animator->get_CurrentAnimation()->Offset).X + (this->Animator->get_CurrentFrame()->Offset).X) * offsetX))));
    int32_t offsetY = (this->get_MirroredV() ? -1 : 1);
    ((this->Sprite->DrawOffset).Y = ((this->SpriteOffset).Y + static_cast<float>((((this->Animator->get_CurrentAnimation()->Offset).Y + (this->Animator->get_CurrentFrame()->Offset).Y) * offsetY))));
    if (this->get_MirroredH())
    {
        ((this->Sprite->DrawOffset).X -= static_cast<float>((this->Animator->get_CurrentFrame()->SourceRectangle).Width));
    }
    if (this->get_MirroredV())
    {
        ((this->Sprite->DrawOffset).Y -= static_cast<float>((this->Animator->get_CurrentFrame()->SourceRectangle).Height));
    }
    (this->Sprite->SourceRectangle = this->Animator->get_CurrentFrame()->SourceRectangle);
    (this->Sprite->SpriteEffect = (((bool)(this->Animator->get_CurrentFrame()->MirroredV ^ this->get_MirroredV()) ? static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(2) : static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0)) | ((bool)(this->Animator->get_CurrentFrame()->MirroredH ^ this->get_MirroredH()) ? static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(1) : static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0))));
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent::UpdateAnimation() -> void {
    this->Animator->Update();
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent::get_MirroredV() -> bool {
    return this->_mirroredV;
}

void ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent::set_MirroredV(bool value) {
    (this->_mirroredV = value);
    this->UpdateSprite();
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent::get_MirroredH() -> bool {
    return this->_mirroredH;
}

void ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent::set_MirroredH(bool value) {
    (this->_mirroredH = value);
    this->UpdateSprite();
}

// ---- HittableComponent.cs
auto ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::__ctor(::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox, ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>* hit) -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* {
    this->IsActive = true;
    this->::ProjectZ::InGame::GameObjects::Base::Components::Component::__ctor();
    (this->HittableBox = hittableBox);
    (this->Hit = hit);
    return this;
}

// ---- ObjectCollisionComponent.cs
auto ::ProjectZ::InGame::GameObjects::Base::Components::ObjectCollisionComponent::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Base::Components::ObjectCollisionComponent* {
    this->TriggerOnCollision = true;
    this->::ProjectZ::InGame::GameObjects::Base::Components::Component::__ctor();
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::ObjectCollisionComponent::__ctor_Rectangle_ObjectCollisionTemplate(::Microsoft::Xna::Framework::Rectangle collisionRectangle, ::System::Delegate<void(::ProjectZ::InGame::GameObjects::Base::GameObject*)>* onCollision) -> ::ProjectZ::InGame::GameObjects::Base::Components::ObjectCollisionComponent* {
    this->TriggerOnCollision = true;
    this->::ProjectZ::InGame::GameObjects::Base::Components::Component::__ctor();
    (this->CollisionRectangle = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CRectangle>())->__ctor_Rectangle(collisionRectangle));
    (this->OnCollision = onCollision);
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::ObjectCollisionComponent::__ctor_CRectangle_ObjectCollisionTemplate(::ProjectZ::InGame::GameObjects::Base::CObjects::CRectangle* collisionRectangle, ::System::Delegate<void(::ProjectZ::InGame::GameObjects::Base::GameObject*)>* onCollision) -> ::ProjectZ::InGame::GameObjects::Base::Components::ObjectCollisionComponent* {
    this->TriggerOnCollision = true;
    this->::ProjectZ::InGame::GameObjects::Base::Components::Component::__ctor();
    (this->CollisionRectangle = collisionRectangle);
    (this->OnCollision = onCollision);
    return this;
}

// ---- SystemBody.cs
auto ::ProjectZ::InGame::GameObjects::Base::Systems::SystemBody::__ctor(::ProjectZ::InGame::Map::ObjectManager* objectManager) -> ::ProjectZ::InGame::GameObjects::Base::Systems::SystemBody* {
    this->_objectList = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->_objectListSet = ::System::gc_new<::System::Collections::Generic::HashSet<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->_holeList = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->_dropList = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    (this->_objectManager = objectManager);
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Base::Systems::SystemBody::Update() -> void {
    if (::ProjectZ::InGame::Map::MapManager::Camera->get_FieldScrolling())
    {
        return;
    }
    if ((::ProjectZ::Game1::TimeMultiplier <= 0.0f))
    {
        return;
    }
    this->_objectList->Clear();
    this->_objectListSet->Clear();
    if ((::ProjectZ::InGame::Map::Camera::get_ClassicMode() && (!::ProjectZ::InGame::Map::Camera::LockCamera)))
    {
        this->Pool->GetComponentList(this->_objectList, (::ProjectZ::InGame::Map::ObjectManager::UpdateField).X, (::ProjectZ::InGame::Map::ObjectManager::UpdateField).Y, (::ProjectZ::InGame::Map::ObjectManager::UpdateField).Width, (::ProjectZ::InGame::Map::ObjectManager::UpdateField).Height, ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Mask);
        ::ProjectZ::InGame::Map::ObjectManager::FilterObjectsInField(this->_objectList, ::ProjectZ::Base::RectangleF::op_Implicit(::ProjectZ::InGame::Map::ObjectManager::ActualField));
        this->_objectListSet->UnionWith(static_cast<::System::Collections::Generic::IEnumerable<::ProjectZ::InGame::GameObjects::Base::GameObject*>*>(this->_objectList));
    }
    else
    {
        this->Pool->GetComponentList(this->_objectList, ::ProjectZ::InGame::Map::ObjectManager::ViewportX, ::ProjectZ::InGame::Map::ObjectManager::ViewportY, ::ProjectZ::InGame::Map::ObjectManager::ViewportW, ::ProjectZ::InGame::Map::ObjectManager::ViewportH, ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Mask);
        ::ProjectZ::InGame::Map::ObjectManager::FilterObjectsInFog(this->_objectList);
        this->_objectListSet->UnionWith(static_cast<::System::Collections::Generic::IEnumerable<::ProjectZ::InGame::GameObjects::Base::GameObject*>*>(this->_objectList));
    }
    {
        int32_t i = 0;
        for (; (i < this->_objectManager->get_AlwaysAnimateObjectsTemp()->get_Count()); (i++))
        {
            ::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject = this->_objectManager->get_AlwaysAnimateObjectsTemp()->get_Item(i);
            if ((((static_cast<::System::Object*>(gameObject) != static_cast<::System::Object*>(nullptr)) && (!gameObject->IsDead)) && this->_objectListSet->Add(gameObject)))
            {
                this->_objectList->Add(gameObject);
            }
        }
    }
    {
        int32_t i = 0;
        for (; (i < this->_objectList->get_Count()); (i++))
        {
            ::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject = this->_objectList->get_Item(i);
            if (((!gameObject->get_IsActive()) || (this->GameWorldFrozen && (!gameObject->FreezePersist))))
            {
                continue;
            }
            ::ProjectZ::InGame::GameObjects::Base::Components::Component* __t1{};
            ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* bodyComponent{};
            if (((((bodyComponent = dynamic_cast<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent*>((__t1 = gameObject->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index)))) != nullptr)) && bodyComponent->IsActive))
            {
                this->UpdateBody(bodyComponent);
            }
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Base::Systems::SystemBody::UpdateBody(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* body) -> void {
    ::ProjectZ::InGame::Things::Values_BodyCollision collisionType = ::ProjectZ::InGame::Things::Values_BodyCollision::None;
    (body->SpeedMultiply = 1.0f);
    (body->WasGrounded = body->IsGrounded);
    if ((!this->Pool->Map->Is2dMap))
    {
        if ((!body->IgnoresZ))
        {
            (collisionType |= this->UpdateVelocityZ(body));
        }
        if ((!body->IgnoreHoles))
        {
            this->UpdateHole(body);
        }
        else
        {
            (body->HoleAbsorption = ::Microsoft::Xna::Framework::Vector2::get_Zero());
        }
    }
    float velocityTargetMult = 1.0f;
    if ((!body->DisableVelocityTargetMultiplier))
    {
        float velocityLength = float{};
        if ((this->Pool->Map->Is2dMap && (!::System::Obj_HasFlag(body->CurrentFieldState, ::ProjectZ::InGame::Map::MapStates_FieldStates::DeepWater))))
        {
            (velocityLength = (::System::Math::Abs((body->Velocity).X) * 2.5f));
        }
        else
        {
            (velocityLength = (((::Microsoft::Xna::Framework::Vector2((body->Velocity).X, (body->Velocity).Y)).Length() + (body->HoleAbsorption).Length()) * 1.5f));
        }
        (velocityTargetMult = ::Microsoft::Xna::Framework::MathHelper::Clamp((1.0f - velocityLength), 0.0f, 1.0f));
    }
    (body->DisableVelocityTargetMultiplier = false);
    ::Microsoft::Xna::Framework::Vector2 velocityTarget = ((body->VelocityTarget * body->SpeedMultiply) * velocityTargetMult);
    ::Microsoft::Xna::Framework::Vector2 bodyOffset = (velocityTarget + body->AdditionalMovementVT);
    ::Microsoft::Xna::Framework::Vector2 slideOffset = body->SlideOffset;
    (body->SlideOffset = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    ::Microsoft::Xna::Framework::Vector2 externalMove = (slideOffset + (bodyOffset * ::ProjectZ::Game1::TimeMultiplier));
    ::Microsoft::Xna::Framework::Vector2 holeMove = (body->HoleAbsorption * ::ProjectZ::Game1::TimeMultiplier);
    ::Microsoft::Xna::Framework::Vector2 velocityOffset = ((::Microsoft::Xna::Framework::Vector2((body->Velocity).X, (body->Velocity).Y) * (0.5f + (body->SpeedMultiply * 0.5f))) * ::ProjectZ::Game1::TimeMultiplier);
    (body->LastVelocityTarget = body->VelocityTarget);
    (body->LastAdditionalMovementVT = body->AdditionalMovementVT);
    (collisionType |= ::ProjectZ::InGame::GameObjects::Base::Systems::SystemBody::MoveBody(body, externalMove, (body->CollisionTypes | body->AvoidTypes), body->IsPusher, body->IsSlider, false));
    if ((holeMove != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
    {
        ::ProjectZ::InGame::GameObjects::Base::Systems::SystemBody::MoveBody(body, holeMove, body->CollisionTypes, false, false, true);
    }
    if (body->RestAdditionalMovement)
    {
        (body->AdditionalMovementVT = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    }
    (collisionType |= ::ProjectZ::InGame::GameObjects::Base::Systems::SystemBody::MoveBody(body, velocityOffset, body->CollisionTypes, (this->Pool->Map->Is2dMap && body->IsPusher), false, true));
    if (this->Pool->Map->Is2dMap)
    {
        (body->IsGrounded = (((collisionType & ::ProjectZ::InGame::Things::Values_BodyCollision::Vertical) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)) && ((body->Velocity).Y > 0.0f)));
        if (body->IsGrounded)
        {
            if (((!body->WasGrounded) && (((body->Velocity).Y * body->Bounciness2D) > 0.4f)))
            {
                ((body->Velocity).Y = ((-(body->Velocity).Y) * body->Bounciness2D));
            }
            else
            {
                ((body->Velocity).Y = 0.0f);
            }
        }
        if (((!body->IgnoresZ) && ((body->CurrentFieldState & ::ProjectZ::InGame::Map::MapStates_FieldStates::Init) == static_cast<::ProjectZ::InGame::Map::MapStates_FieldStates>(0))))
        {
            if (((!body->IgnoresZ) && ((body->CurrentFieldState & ::ProjectZ::InGame::Map::MapStates_FieldStates::DeepWater) == static_cast<::ProjectZ::InGame::Map::MapStates_FieldStates>(0))))
            {
                ((body->Velocity).Y += (body->Gravity2D * ::ProjectZ::Game1::TimeMultiplier));
            }
            else
            {
                if (((!body->IgnoresZ) && ((body->CurrentFieldState & ::ProjectZ::InGame::Map::MapStates_FieldStates::DeepWater) != static_cast<::ProjectZ::InGame::Map::MapStates_FieldStates>(0))))
                {
                    ((body->Velocity).Y += (body->Gravity2DWater * ::ProjectZ::Game1::TimeMultiplier));
                }
            }
        }
    }
    float drag = (body->IsGrounded ? body->Drag : body->DragAir);
    if (::System::Obj_HasFlag(body->CurrentFieldState, ::ProjectZ::InGame::Map::MapStates_FieldStates::DeepWater))
    {
        (drag = body->DragWater);
    }
    float tm = ::ProjectZ::Game1::TimeMultiplier;
    bool unitTm = ::System::MathF::Abs(tm - 1.0f) < 0.001f;
    ((body->Velocity).X *= (unitTm ? drag : static_cast<float>(::System::Math::Pow(static_cast<double>(drag), static_cast<double>(tm)))));
    if ((::System::Math::Abs((body->Velocity).X) < (0.01f * tm)))
    {
        ((body->Velocity).X = 0.0f);
    }
    if (((!this->Pool->Map->Is2dMap) || ::System::Obj_HasFlag(body->CurrentFieldState, ::ProjectZ::InGame::Map::MapStates_FieldStates::DeepWater)))
    {
        ((body->Velocity).Y *= (unitTm ? drag : static_cast<float>(::System::Math::Pow(static_cast<double>(drag), static_cast<double>(tm)))));
        if ((::System::Math::Abs((body->Velocity).Y) < (0.01f * tm)))
        {
            ((body->Velocity).Y = 0.0f);
        }
    }
    if (body->Position->HasChanged())
    {
        body->Position->NotifyListeners();
    }
    ::ProjectZ::InGame::Map::MapStates_FieldStates lastFieldState = body->CurrentFieldState;
    if (body->UpdateFieldState)
    {
        (body->CurrentFieldState = ::ProjectZ::InGame::GameObjects::Base::Systems::SystemBody::GetFieldState(body));
    }
    if (((((body->Position->Z <= 0.0f) && body->SplashEffect) && (lastFieldState != ::ProjectZ::InGame::Map::MapStates_FieldStates::Init)) && ((body->CurrentFieldState & ::ProjectZ::InGame::Map::MapStates_FieldStates::DeepWater) != static_cast<::ProjectZ::InGame::Map::MapStates_FieldStates>(0))))
    {
        if ((static_cast<::System::Object*>(body->Owner->Map) == static_cast<::System::Object*>(nullptr)))
        {
            ::System::Diagnostics::Debug::WriteLine(__S(701));
            return;
        }
        if ((body->Owner->Map->Is2dMap && ((lastFieldState & ::ProjectZ::InGame::Map::MapStates_FieldStates::DeepWater) == static_cast<::ProjectZ::InGame::Map::MapStates_FieldStates>(0))))
        {
            ((body->Velocity).Y *= 0.25f);
            ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(692), true, 1.0f, 0.0f, false, 0.0f);
            ::ProjectZ::InGame::GameObjects::Effects::ObjAnimator* splashAnimator = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_i_i_s_s_b(body->Owner->Map, 0, 0, 0, 3, 1, __S(702), __S(96), true);
            splashAnimator->EntityPosition->Set_Vector2(::Microsoft::Xna::Framework::Vector2(body->Position->get_X(), (body->Position->get_Y() - 9.0f)));
            ::ProjectZ::Game1::GameManager->MapManager->CurrentMap->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(splashAnimator));
        }
        { auto __t1 = body->OnDeepWaterFunction; if (__t1 != nullptr) { __t1->Invoke(); } };
    }
    (body->VelocityCollision = collisionType);
    if ((collisionType != ::ProjectZ::InGame::Things::Values_BodyCollision::None))
    {
        { auto __t2 = body->MoveCollision; if (__t2 != nullptr) { __t2->Invoke(collisionType); } };
    }
    (body->LastVelocityCollision = collisionType);
}

auto ::ProjectZ::InGame::GameObjects::Base::Systems::SystemBody::GetFieldState(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* body) -> ::ProjectZ::InGame::Map::MapStates_FieldStates {
    ::ProjectZ::InGame::Map::MapStates_FieldStates state = ((::ProjectZ::Game1::GameManager->MapManager->CurrentMap->GetFieldState_Vector2(::Microsoft::Xna::Framework::Vector2(((body->BodyBox->Box).X + ((body->BodyBox->Box).Width / 2.0f)), ((body->BodyBox->Box).get_Front() - 0.01f))) & static_cast<::ProjectZ::InGame::Map::MapStates_FieldStates>(-29)) | (::ProjectZ::Game1::GameManager->MapManager->CurrentMap->GetFieldState_Vector2(::Microsoft::Xna::Framework::Vector2(((body->BodyBox->Box).X + ((body->BodyBox->Box).Width / 2.0f)), ((body->BodyBox->Box).get_Front() + static_cast<float>(body->DeepWaterOffset)))) & static_cast<::ProjectZ::InGame::Map::MapStates_FieldStates>(28)));
    return state;
}

auto ::ProjectZ::InGame::GameObjects::Base::Systems::SystemBody::MoveBody(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* body, ::Microsoft::Xna::Framework::Vector2 offset, ::ProjectZ::InGame::Things::Values_CollisionTypes collisionTypes, bool isPusher, bool slide, bool ignoreField) -> ::ProjectZ::InGame::Things::Values_BodyCollision {
    if (body->IgnoreCollision)
    {
        body->Position->set_X(static_cast<float>(body->Position->get_X() + (offset).X));
        body->Position->set_Y(static_cast<float>(body->Position->get_Y() + (offset).Y));
        return ::ProjectZ::InGame::Things::Values_BodyCollision::None;
    }
    ::ProjectZ::InGame::Things::Values_BodyCollision collisionType = ::ProjectZ::InGame::Things::Values_BodyCollision::None;
    if (body->SimpleMovement)
    {
        ::ProjectZ::Base::Box collidingBox = ::ProjectZ::Base::Box::Empty;
        int32_t direction = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::GetDirection(offset, 3.926991f);
        if ((!::ProjectZ::InGame::GameObjects::Base::Systems::SystemBody::Collision(body, (body->Position->get_X() + (offset).X), (body->Position->get_Y() + (offset).Y), direction, collisionTypes, ignoreField, collidingBox)))
        {
            body->Position->set_X(static_cast<float>(body->Position->get_X() + (offset).X));
            body->Position->set_Y(static_cast<float>(body->Position->get_Y() + (offset).Y));
        }
        else
        {
            (collisionType |= (((direction % 2) == 0) ? ::ProjectZ::InGame::Things::Values_BodyCollision::Horizontal : ::ProjectZ::InGame::Things::Values_BodyCollision::Vertical));
            if ((direction == 0))
            {
                (collisionType |= ::ProjectZ::InGame::Things::Values_BodyCollision::Left);
            }
            else
            {
                if ((direction == 1))
                {
                    (collisionType |= ::ProjectZ::InGame::Things::Values_BodyCollision::Top);
                }
                else
                {
                    if ((direction == 2))
                    {
                        (collisionType |= ::ProjectZ::InGame::Things::Values_BodyCollision::Right);
                    }
                    else
                    {
                        if ((direction == 3))
                        {
                            (collisionType |= ::ProjectZ::InGame::Things::Values_BodyCollision::Bottom);
                        }
                    }
                }
            }
        }
        return collisionType;
    }
    if (((offset).X != 0.0f))
    {
        ::ProjectZ::Base::Box collidingBox = ::ProjectZ::Base::Box::Empty;
        if ((!::ProjectZ::InGame::GameObjects::Base::Systems::SystemBody::Collision(body, (body->Position->get_X() + (offset).X), body->Position->get_Y(), (((offset).X < 0.0f) ? 0 : 2), collisionTypes, ignoreField, collidingBox)))
        {
            body->Position->set_X(static_cast<float>(body->Position->get_X() + (offset).X));
        }
        else
        {
            bool correctedX = false;
            if ((body->CornerCorrection && (::System::Math::Abs((offset).X) >= ::System::Math::Abs((offset).Y))))
            {
                float playerTop = (body->Position->get_Y() + body->get_OffsetY());
                float playerBottom = (playerTop + body->get_Height());
                float wallTop = (collidingBox).Y;
                float wallBottom = (collidingBox).get_Front();
                float overlapTop = (playerBottom - wallTop);
                float overlapBottom = (wallBottom - playerTop);
                float nudge = 0.0f;
                if ((((overlapTop > 0.0f) && (overlapTop <= body->CornerCorrectionThreshold)) && (overlapBottom > body->get_Height())))
                {
                    (nudge = ((-overlapTop) - 0.01f));
                }
                else
                {
                    if ((((overlapBottom > 0.0f) && (overlapBottom <= body->CornerCorrectionThreshold)) && (overlapTop > body->get_Height())))
                    {
                        (nudge = (overlapBottom + 0.01f));
                    }
                }
                if ((nudge != 0.0f))
                {
                    ::ProjectZ::Base::Box testBox = ::ProjectZ::Base::Box::Empty;
                    if ((!::ProjectZ::InGame::GameObjects::Base::Systems::SystemBody::Collision(body, (body->Position->get_X() + (offset).X), (body->Position->get_Y() + nudge), (((offset).X < 0.0f) ? 0 : 2), collisionTypes, ignoreField, testBox)))
                    {
                        body->Position->set_Y(static_cast<float>(body->Position->get_Y() + nudge));
                        body->Position->set_X(static_cast<float>(body->Position->get_X() + (offset).X));
                        (correctedX = true);
                    }
                }
            }
            if ((!correctedX))
            {
                ::ProjectZ::Base::Box nullBox = ::ProjectZ::Base::Box::Empty;
                (collisionType |= (((offset).X < 0.0f) ? ::ProjectZ::InGame::Things::Values_BodyCollision::Left : ::ProjectZ::InGame::Things::Values_BodyCollision::Right));
                (collisionType |= ::ProjectZ::InGame::Things::Values_BodyCollision::Horizontal);
                if (slide)
                {
                    float sliderOffset = ::System::Math::Abs(((offset).X * 0.5f));
                    if ((((offset).Y >= 0.0f) && (!::ProjectZ::InGame::GameObjects::Base::Systems::SystemBody::Collision(body, (body->Position->get_X() + (offset).X), (body->Position->get_Y() + body->MaxSlideDistance), (((offset).X < 0.0f) ? 0 : 2), collisionTypes, ignoreField, nullBox))))
                    {
                        ((body->SlideOffset).Y += sliderOffset);
                    }
                    else
                    {
                        if ((((offset).Y <= 0.0f) && (!::ProjectZ::InGame::GameObjects::Base::Systems::SystemBody::Collision(body, (body->Position->get_X() + (offset).X), (body->Position->get_Y() - body->MaxSlideDistance), (((offset).X < 0.0f) ? 0 : 2), collisionTypes, ignoreField, nullBox))))
                        {
                            ((body->SlideOffset).Y -= sliderOffset);
                        }
                    }
                }
                if (((((offset).X < 0.0f) && (::System::Math::Abs(((body->Position->get_X() - (collidingBox).get_Right()) + body->get_OffsetX())) < ::System::Math::Abs((offset).X))) && (!::ProjectZ::InGame::GameObjects::Base::Systems::SystemBody::Collision(body, ((collidingBox).get_Right() - body->get_OffsetX()), body->Position->get_Y(), 0, collisionTypes, ignoreField, nullBox))))
                {
                    body->Position->set_X(((collidingBox).get_Right() - body->get_OffsetX()));
                }
                else
                {
                    if (((((offset).X > 0.0f) && (::System::Math::Abs((body->Position->get_X() - ((collidingBox).X - (body->get_Width() + body->get_OffsetX())))) < ::System::Math::Abs((offset).X))) && (!::ProjectZ::InGame::GameObjects::Base::Systems::SystemBody::Collision(body, ((collidingBox).X - (body->get_Width() + body->get_OffsetX())), body->Position->get_Y(), 2, collisionTypes, ignoreField, nullBox))))
                    {
                        body->Position->set_X(((collidingBox).X - (body->get_Width() + body->get_OffsetX())));
                    }
                }
                if ((isPusher && (::System::Math::Abs((offset).X) >= ::System::Math::Abs((offset).Y))))
                {
                    ::ProjectZ::Base::Box pushRectangle = ::ProjectZ::Base::Box(((body->Position->get_X() + (offset).X) + body->get_OffsetX()), (body->Position->get_Y() + body->get_OffsetY()), body->Position->Z, body->get_Width(), body->get_Height(), body->get_Depth());
                    ::ProjectZ::Game1::GameManager->MapManager->CurrentMap->Objects->PushObject(pushRectangle, ::Microsoft::Xna::Framework::Vector2(static_cast<float>(::System::Math::Sign((offset).X)), 0.0f), ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Continues);
                }
                if ((((body->EnableStepUp && body->IsGrounded) && ((offset).X != 0.0f)) && ((offset).Y == 0.0f)))
                {
                    {
                        int32_t step = 1;
                        for (; (step <= body->MaxStepHeight); (step++))
                        {
                            ::ProjectZ::Base::Box testBox = ::ProjectZ::Base::Box::Empty;
                            if (::ProjectZ::InGame::GameObjects::Base::Systems::SystemBody::Collision(body, body->Position->get_X(), (body->Position->get_Y() - static_cast<float>(step)), 1, collisionTypes, ignoreField, testBox))
                            {
                                break;
                            }
                            float posX = (body->Position->get_X() + (offset).X);
                            float posY = (body->Position->get_Y() - static_cast<float>(step));
                            int32_t direction = (((offset).X < 0.0f) ? 0 : 2);
                            if ((!::ProjectZ::InGame::GameObjects::Base::Systems::SystemBody::Collision(body, posX, posY, direction, collisionTypes, ignoreField, testBox)))
                            {
                                body->Position->set_Y(static_cast<float>(body->Position->get_Y() - static_cast<float>(step)));
                                body->Position->set_X(static_cast<float>(body->Position->get_X() + (offset).X));
                                return ::ProjectZ::InGame::Things::Values_BodyCollision::None;
                            }
                        }
                    }
                }
            }
        }
    }
    if (((offset).Y != 0.0f))
    {
        ::ProjectZ::Base::Box collidingBox = ::ProjectZ::Base::Box::Empty;
        if ((!::ProjectZ::InGame::GameObjects::Base::Systems::SystemBody::Collision(body, body->Position->get_X(), (body->Position->get_Y() + (offset).Y), (((offset).Y < 0.0f) ? 1 : 3), collisionTypes, ignoreField, collidingBox)))
        {
            body->Position->set_Y(static_cast<float>(body->Position->get_Y() + (offset).Y));
        }
        else
        {
            bool correctedY = false;
            if ((body->CornerCorrection && (::System::Math::Abs((offset).Y) > ::System::Math::Abs((offset).X))))
            {
                float playerLeft = (body->Position->get_X() + body->get_OffsetX());
                float playerRight = (playerLeft + body->get_Width());
                float wallLeft = (collidingBox).X;
                float wallRight = (collidingBox).get_Right();
                float overlapLeft = (playerRight - wallLeft);
                float overlapRight = (wallRight - playerLeft);
                float nudge = 0.0f;
                if ((((overlapLeft > 0.0f) && (overlapLeft <= body->CornerCorrectionThreshold)) && (overlapRight > body->get_Width())))
                {
                    (nudge = ((-overlapLeft) - 0.01f));
                }
                else
                {
                    if ((((overlapRight > 0.0f) && (overlapRight <= body->CornerCorrectionThreshold)) && (overlapLeft > body->get_Width())))
                    {
                        (nudge = (overlapRight + 0.01f));
                    }
                }
                if ((nudge != 0.0f))
                {
                    ::ProjectZ::Base::Box testBox = ::ProjectZ::Base::Box::Empty;
                    if ((!::ProjectZ::InGame::GameObjects::Base::Systems::SystemBody::Collision(body, (body->Position->get_X() + nudge), (body->Position->get_Y() + (offset).Y), (((offset).Y < 0.0f) ? 1 : 3), collisionTypes, ignoreField, testBox)))
                    {
                        body->Position->set_X(static_cast<float>(body->Position->get_X() + nudge));
                        body->Position->set_Y(static_cast<float>(body->Position->get_Y() + (offset).Y));
                        (correctedY = true);
                    }
                }
            }
            if ((!correctedY))
            {
                ::ProjectZ::Base::Box nullBox = ::ProjectZ::Base::Box::Empty;
                (collisionType |= (((offset).Y < 0.0f) ? ::ProjectZ::InGame::Things::Values_BodyCollision::Top : ::ProjectZ::InGame::Things::Values_BodyCollision::Bottom));
                (collisionType |= ::ProjectZ::InGame::Things::Values_BodyCollision::Vertical);
                if (slide)
                {
                    float sliderOffset = ::System::Math::Abs(((offset).Y * 0.5f));
                    if ((((offset).X >= 0.0f) && (!::ProjectZ::InGame::GameObjects::Base::Systems::SystemBody::Collision(body, (body->Position->get_X() + body->MaxSlideDistance), (body->Position->get_Y() + (offset).Y), (((offset).Y < 0.0f) ? 1 : 3), collisionTypes, ignoreField, nullBox))))
                    {
                        ((body->SlideOffset).X += sliderOffset);
                    }
                    else
                    {
                        if ((((offset).X <= 0.0f) && (!::ProjectZ::InGame::GameObjects::Base::Systems::SystemBody::Collision(body, (body->Position->get_X() - body->MaxSlideDistance), (body->Position->get_Y() + (offset).Y), (((offset).Y < 0.0f) ? 1 : 3), collisionTypes, ignoreField, nullBox))))
                        {
                            ((body->SlideOffset).X -= sliderOffset);
                        }
                    }
                }
                if (((((offset).Y < 0.0f) && (::System::Math::Abs((body->Position->get_Y() - ((collidingBox).get_Front() - body->get_OffsetY()))) < ::System::Math::Abs((offset).Y))) && (!::ProjectZ::InGame::GameObjects::Base::Systems::SystemBody::Collision(body, body->Position->get_X(), ((collidingBox).get_Front() - body->get_OffsetY()), 1, collisionTypes, ignoreField, nullBox))))
                {
                    body->Position->set_Y(((collidingBox).get_Front() - body->get_OffsetY()));
                }
                else
                {
                    if (((((offset).Y > 0.0f) && (::System::Math::Abs((body->Position->get_Y() - ((collidingBox).Y - (body->get_Height() + body->get_OffsetY())))) < ::System::Math::Abs((offset).Y))) && (!::ProjectZ::InGame::GameObjects::Base::Systems::SystemBody::Collision(body, body->Position->get_X(), ((collidingBox).Y - (body->get_Height() + body->get_OffsetY())), 3, collisionTypes, ignoreField, nullBox))))
                    {
                        body->Position->set_Y(((collidingBox).Y - (body->get_Height() + body->get_OffsetY())));
                    }
                }
                if ((isPusher && (::System::Math::Abs((offset).X) <= ::System::Math::Abs((offset).Y))))
                {
                    ::ProjectZ::Base::Box pushRectangle = ::ProjectZ::Base::Box((body->Position->get_X() + body->get_OffsetX()), ((body->Position->get_Y() + (offset).Y) + body->get_OffsetY()), body->Position->Z, body->get_Width(), body->get_Height(), body->get_Depth());
                    ::ProjectZ::Game1::GameManager->MapManager->CurrentMap->Objects->PushObject(pushRectangle, ::Microsoft::Xna::Framework::Vector2(0.0f, static_cast<float>(::System::Math::Sign((offset).Y))), ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Continues);
                }
            }
        }
    }
    return collisionType;
}

auto ::ProjectZ::InGame::GameObjects::Base::Systems::SystemBody::PlayDroppingSoundEffect(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* body) -> void {
    if (((static_cast<::System::Object*>(body) != static_cast<::System::Object*>(::ProjectZ::InGame::Map::MapManager::ObjLink->get_Body())) || (!this->_inAir)))
    {
        return;
    }
    ::Microsoft::Xna::Framework::Vector2 linkPos = ::ProjectZ::InGame::Map::MapManager::ObjLink->get_CenterPosition();
    ::ProjectZ::InGame::Map::ObjectManager* objects = ::ProjectZ::Game1::GameManager->MapManager->CurrentMap->Objects;
    bool onHole = false;
    this->_dropList->Clear();
    objects->GetComponentList(this->_dropList, static_cast<int32_t>((linkPos).X), static_cast<int32_t>((linkPos).Y), 8, 8, ::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Mask);
    for (::ProjectZ::InGame::GameObjects::Base::GameObject* obj : ::System::iter(*(this->_dropList)))
    {
        ::ProjectZ::InGame::GameObjects::Things::ObjHole* hole{};
        if ((((hole = dynamic_cast<::ProjectZ::InGame::GameObjects::Things::ObjHole*>(obj)) != nullptr)))
        {
            ::ProjectZ::Base::RectangleF holeRect = (hole->CollisionBox->Box).Rectangle();
            ::Microsoft::Xna::Framework::Rectangle overRect = ::Microsoft::Xna::Framework::Rectangle((static_cast<int32_t>((holeRect).X) + 2), (static_cast<int32_t>((holeRect).Y) + 3), (static_cast<int32_t>((holeRect).Width) - 4), (static_cast<int32_t>((holeRect).Height) - 5));
            ::Microsoft::Xna::Framework::Point position = ::Microsoft::Xna::Framework::Point(static_cast<int32_t>((linkPos).X), static_cast<int32_t>((linkPos).Y));
            if ((hole->get_IsActive() && (overRect).Contains(position)))
            {
                (onHole = true);
                break;
            }
        }
        else
        {
            ::ProjectZ::InGame::GameObjects::Things::ObjOverworldTeleporter* teleporter{};
            if ((((teleporter = dynamic_cast<::ProjectZ::InGame::GameObjects::Things::ObjOverworldTeleporter*>(obj)) != nullptr)))
            {
                ::ProjectZ::Base::RectangleF holeRect = (teleporter->CollisionBox->Box).Rectangle();
                ::Microsoft::Xna::Framework::Rectangle overRect = ::Microsoft::Xna::Framework::Rectangle((static_cast<int32_t>((holeRect).X) + 2), (static_cast<int32_t>((holeRect).Y) + 2), (static_cast<int32_t>((holeRect).Width) - 4), (static_cast<int32_t>((holeRect).Height) - 4));
                if ((overRect).Contains(linkPos))
                {
                    (onHole = true);
                    break;
                }
            }
        }
    }
    if ((!onHole))
    {
        if (((body->CurrentFieldState & static_cast<::ProjectZ::InGame::Map::MapStates_FieldStates>(12)) == static_cast<::ProjectZ::InGame::Map::MapStates_FieldStates>(0)))
        {
            ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(703), true, 1.0f, 0.0f, false, 0.0f);
        }
        else
        {
            if (((body->CurrentFieldState & ::ProjectZ::InGame::Map::MapStates_FieldStates::DeepWater) == static_cast<::ProjectZ::InGame::Map::MapStates_FieldStates>(0)))
            {
                ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(692), true, 1.0f, 0.0f, false, 0.0f);
            }
        }
    }
    (this->_inAir = false);
}

auto ::ProjectZ::InGame::GameObjects::Base::Systems::SystemBody::UpdateVelocityZ(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* body) -> ::ProjectZ::InGame::Things::Values_BodyCollision {
    ::ProjectZ::InGame::Things::Values_BodyCollision collision = ::ProjectZ::InGame::Things::Values_BodyCollision::None;
    if (body->IgnoresZ)
    {
        (body->IsGrounded = false);
        return collision;
    }
    float floorHeight = 0.0f;
    if ((!body->IgnoreHeight))
    {
        ::ProjectZ::Base::Box depthBox = ::ProjectZ::Base::Box((body->Position->get_X() + body->get_OffsetX()), (body->Position->get_Y() + body->get_OffsetY()), ((body->Position->Z - body->get_Depth()) + 1.0f), body->get_Width(), body->get_Height(), body->get_Depth());
        (floorHeight = ::ProjectZ::Game1::GameManager->MapManager->CurrentMap->Objects->GetDepth(depthBox, body->CollisionTypes, (body->JumpStartHeight + body->MaxJumpHeight)));
    }
    ((body->Velocity).Z += (body->Gravity * ::ProjectZ::Game1::TimeMultiplier));
    ((body->Velocity).Z = ::System::Math::Clamp((body->Velocity).Z, -6.0f, 6.0f));
    if ((((body->Position->Z + ((body->Velocity).Z * ::ProjectZ::Game1::TimeMultiplier)) > floorHeight) && (((!body->IsGrounded) || ((body->Velocity).Z >= 0.0f)) || (::System::Math::Abs((floorHeight - body->Position->Z)) > 2.0f))))
    {
        if (body->IsGrounded)
        {
            (body->JumpStartHeight = body->Position->Z);
        }
        (body->Position->Z += ((body->Velocity).Z * ::ProjectZ::Game1::TimeMultiplier));
        (body->IsGrounded = false);
        if ((static_cast<::System::Object*>(body) == static_cast<::System::Object*>(::ProjectZ::InGame::Map::MapManager::ObjLink->get_Body())))
        {
            (this->_inAir = true);
        }
    }
    else
    {
        if (((::System::Obj_HasFlag(body->CurrentFieldState, ::ProjectZ::InGame::Map::MapStates_FieldStates::Water) && (!body->IgnoreHeight)) && ((body->Velocity).Z < -0.5f)))
        {
            ::ProjectZ::InGame::GameObjects::Effects::ObjAnimator* splashAnimator = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_i_i_s_s_b(body->Owner->Map, 0, 0, 0, 3, ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(702), __S(96), true);
            splashAnimator->EntityPosition->Set_Vector2(::Microsoft::Xna::Framework::Vector2(((body->Position->get_X() + body->get_OffsetX()) + (body->get_Width() / 2.0f)), ((((body->Position->get_Y() + body->get_OffsetY()) + body->get_Height()) - body->Position->Z) - 3.0f)));
            ::ProjectZ::Game1::GameManager->MapManager->CurrentMap->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(splashAnimator));
        }
        if (((((body->Velocity).Z * body->Bounciness) < -0.4f) && (!::System::Obj_HasFlag(body->CurrentFieldState, ::ProjectZ::InGame::Map::MapStates_FieldStates::DeepWater))))
        {
            ((body->Velocity).Z *= (-body->Bounciness));
        }
        else
        {
            ((body->Velocity).Z = 0.0f);
        }
        if ((!body->IsGrounded))
        {
            (collision |= ::ProjectZ::InGame::Things::Values_BodyCollision::Floor);
        }
        if (((body->Position->Z > floorHeight) || (::System::Math::Abs((body->Position->Z - floorHeight)) <= 3.0f)))
        {
            (body->Position->Z = floorHeight);
        }
        (body->JumpStartHeight = body->Position->Z);
        (body->IsGrounded = true);
        this->PlayDroppingSoundEffect(body);
    }
    return collision;
}

auto ::ProjectZ::InGame::GameObjects::Base::Systems::SystemBody::UpdateHole(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* body) -> void {
    if ((body->Position->Z > 0.0f))
    {
        (body->WasHolePulled = false);
        return;
    }
    ::ProjectZ::Base::Box bodyBox = body->BodyBox->Box;
    float bodyArea = ((bodyBox).Width * (bodyBox).Height);
    if ((bodyArea <= 0.0f))
    {
        return;
    }
    ::Microsoft::Xna::Framework::Vector2 bodyBoxCenter = (bodyBox).get_Center();
    ::Microsoft::Xna::Framework::Vector2 holeCollisionCoM = ::Microsoft::Xna::Framework::Vector2::get_Zero();
    float holeCollisionArea = 0.0f;
    ::Microsoft::Xna::Framework::Vector2 noneCollisionCoM = bodyBoxCenter;
    float noneCollisionArea = bodyArea;
    this->_holeList->Clear();
    ::ProjectZ::Game1::GameManager->MapManager->CurrentMap->Objects->GetComponentList(this->_holeList, static_cast<int32_t>((bodyBox).X), static_cast<int32_t>((bodyBox).Y), static_cast<int32_t>((bodyBox).Width), static_cast<int32_t>((bodyBox).Height), ::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Mask);
    for (::ProjectZ::InGame::GameObjects::Base::GameObject* hole : ::System::iter(*(this->_holeList)))
    {
        if ((!hole->get_IsActive()))
        {
            continue;
        }
        ::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent* collisionObject = dynamic_cast<::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent*>(hole->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index));
        ::ProjectZ::Base::Box collidingBox = ::ProjectZ::Base::Box::Empty;
        if ((((collisionObject->CollisionType & ::ProjectZ::InGame::Things::Values_CollisionTypes::Hole) == static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(0)) || (!collisionObject->Collision->Invoke(bodyBox, 0, 0, collidingBox))))
        {
            continue;
        }
        ::ProjectZ::Base::RectangleF collidingRec = ((bodyBox).Rectangle()).GetIntersection((collidingBox).Rectangle());
        if ((((collidingRec).Width <= 0.0f) || ((collidingRec).Height <= 0.0f)))
        {
            continue;
        }
        float holeCenterY = ((collidingBox).get_Center()).Y;
        float playerCenterY = (bodyBoxCenter).Y;
        float yDiff = (playerCenterY - holeCenterY);
        if ((yDiff > 0.0f))
        {
            float biasStrength = ((static_cast<::System::Object*>(body) == static_cast<::System::Object*>(::ProjectZ::InGame::Map::MapManager::ObjLink->get_Body())) ? 2.5f : 0.0f);
            float effectiveOffset = ::System::Math::Clamp(yDiff, 0.0f, biasStrength);
            ((collidingRec).Y -= effectiveOffset);
            ((collidingRec).Height = ::System::Math::Max(0.0f, ((collidingRec).Height - effectiveOffset)));
        }
        float collidingArea = ((collidingRec).Width * (collidingRec).Height);
        if (((collidingArea <= 0.0f) || ::System::Prim<float>::IsNaN(collidingArea)))
        {
            continue;
        }
        float totalArea = (holeCollisionArea + collidingArea);
        if ((totalArea > 0.0f))
        {
            ::Microsoft::Xna::Framework::Vector2 collidingCenterV = ::Microsoft::Xna::Framework::Vector2(((collidingRec).get_Center()).X, ((collidingRec).get_Center()).Y);
            (holeCollisionCoM = ((holeCollisionCoM * (holeCollisionArea / totalArea)) + (collidingCenterV * (collidingArea / totalArea))));
        }
        (holeCollisionArea += collidingArea);
    }
    (noneCollisionCoM += ((noneCollisionCoM - holeCollisionCoM) * (holeCollisionArea / ::System::Math::Max(noneCollisionArea, 0.0001f))));
    (noneCollisionArea = ::System::Math::Max(0.0f, (noneCollisionArea - holeCollisionArea)));
    (body->SpeedMultiply = ((bodyArea > 0.0f) ? ::System::Math::Clamp((1.0f - (holeCollisionArea / bodyArea)), 0.0f, 1.0f) : 1.0f));
    ::Microsoft::Xna::Framework::Vector2 holeDirection = (holeCollisionCoM - noneCollisionCoM);
    if ((holeDirection != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
    {
        (holeDirection).Normalize();
    }
    (body->IsAbsorbed = false);
    float collisionAreaPercentage = ((bodyArea > 0.0f) ? (holeCollisionArea / bodyArea) : 0.0f);
    if ((collisionAreaPercentage > body->AbsorbStop))
    {
        float normalized = ((collisionAreaPercentage - body->AbsorbStop) / (1.0f - body->AbsorbStop));
        float slowdown = ::System::MathF::Pow(::System::Math::Clamp(normalized, 0.0f, 0.8f), 1.0f);
        (body->SpeedMultiply = (1.0f - slowdown));
    }
    else
    {
        (body->SpeedMultiply = 1.0f);
    }
    if ((holeCollisionArea >= (bodyArea * body->AbsorbPercentage)))
    {
        if ((!body->WasHolePulled))
        {
            (body->HoleAbsorption = ::Microsoft::Xna::Framework::Vector2::get_Zero());
        }
        (body->Velocity = ::Microsoft::Xna::Framework::Vector3::get_Zero());
        (body->HoleAbsorption *= static_cast<float>(::System::Math::Pow(0.8500000238418579, static_cast<double>(::ProjectZ::Game1::TimeMultiplier))));
        { auto __t1 = body->HoleAbsorb; if (__t1 != nullptr) { __t1->Invoke(); } };
        (body->IsAbsorbed = true);
    }
    else
    {
        if ((collisionAreaPercentage > body->AbsorbStop))
        {
            ::Microsoft::Xna::Framework::Vector2 holePull = ((::Microsoft::Xna::Framework::Vector2((holeDirection).X, (holeDirection).Y) * collisionAreaPercentage) * 0.6f);
            float oldPercentage = static_cast<float>(::System::Math::Pow(0.5, static_cast<double>(::ProjectZ::Game1::TimeMultiplier)));
            (body->HoleAbsorption = ((body->HoleAbsorption * oldPercentage) + (holePull * (1.0f - oldPercentage))));
            { auto __t2 = body->HoleOnPull; if (__t2 != nullptr) { __t2->Invoke(holePull, collisionAreaPercentage); } };
            (body->WasHolePulled = true);
        }
        else
        {
            if ((body->HoleAbsorption != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
            {
                (body->HoleAbsorption = ::Microsoft::Xna::Framework::Vector2::get_Zero());
                { auto __t3 = body->HoleOnPull; if (__t3 != nullptr) { __t3->Invoke(::Microsoft::Xna::Framework::Vector2::get_Zero(), collisionAreaPercentage); } };
                (body->WasHolePulled = false);
            }
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Base::Systems::SystemBody::Collision(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* body, float posX, float posY, int32_t direction, ::ProjectZ::InGame::Things::Values_CollisionTypes collisionTypes, bool ignoreField, ::ProjectZ::Base::Box& collidingBox) -> bool {
    ::ProjectZ::Base::Box box = ::ProjectZ::Base::Box((posX + body->get_OffsetX()), (posY + body->get_OffsetY()), ::System::Math::Min((body->JumpStartHeight + body->MaxJumpHeight), (body->Position->Z + 2.0f)), body->get_Width(), body->get_Height(), body->get_Depth());
    ::ProjectZ::Base::Box oldBox = ::ProjectZ::Base::Box((body->Position->get_X() + body->get_OffsetX()), (body->Position->get_Y() + body->get_OffsetY()), ::System::Math::Min((body->JumpStartHeight + body->MaxJumpHeight), body->Position->Z), body->get_Width(), body->get_Height(), body->get_Depth());
    if ((((((!ignoreField) && body->FieldLocked) && ((body->FieldRectangle).Width > 0.0f)) && (!(body->FieldRectangle).Contains_RectangleF((box).Rectangle()))) && (body->FieldRectangle).Contains_RectangleF((oldBox).Rectangle())))
    {
        return true;
    }
    ::ProjectZ::InGame::Map::ObjectManager* objects = ::ProjectZ::Game1::GameManager->MapManager->CurrentMap->Objects;
    ::ProjectZ::Base::Box cBox = ::ProjectZ::Base::Box::Empty;
    if (body->IgnoreInsideCollision)
    {
        if (objects->Collision_Box_Box_CollisionTypes_CollisionTypes_i_i_BoxR(box, oldBox, collisionTypes, body->CollisionTypesIgnore, direction, body->Level, cBox))
        {
            (collidingBox = cBox);
            return true;
        }
        return false;
    }
    if ((!objects->Collision_Box_Box_CollisionTypes_CollisionTypes_i_i_BoxR(box, ::ProjectZ::Base::Box::Empty, collisionTypes, body->CollisionTypesIgnore, direction, body->Level, cBox)))
    {
        return false;
    }
    (collidingBox = cBox);
    if ((body->InsideCollisionEscape <= 0.0f))
    {
        return true;
    }
    ::ProjectZ::InGame::Things::Values_CollisionTypes escapeTypes = (collisionTypes & static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(-3));
    if ((escapeTypes == static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(0)))
    {
        return true;
    }
    ::ProjectZ::Base::Box eBox = ::ProjectZ::Base::Box::Empty;
    if ((!objects->Collision_Box_Box_CollisionTypes_CollisionTypes_i_i_BoxR(box, ::ProjectZ::Base::Box::Empty, escapeTypes, body->CollisionTypesIgnore, direction, body->Level, eBox)))
    {
        return true;
    }
    float oldOverlap = objects->GetCollisionOverlapArea(oldBox, escapeTypes, body->CollisionTypesIgnore, direction, body->Level);
    if ((oldOverlap <= 0.0f))
    {
        return true;
    }
    float newOverlap = objects->GetCollisionOverlapArea(box, escapeTypes, body->CollisionTypesIgnore, direction, body->Level);
    float bodyArea = ((box).Width * (box).Height);
    float epsilon = 0.01f;
    if ((newOverlap > (oldOverlap + 0.01f)))
    {
        return true;
    }
    if ((newOverlap < (oldOverlap - 0.01f)))
    {
        return false;
    }
    if ((oldOverlap >= (bodyArea - 0.01f)))
    {
        return false;
    }
    return ((bodyArea <= 0.0f) || ((newOverlap / bodyArea) >= body->InsideCollisionEscape));
}

// ---- ObjBurningEffect.cs
auto ::ProjectZ::InGame::GameObjects::Effects::ObjBurningEffect::__ctor(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, int32_t offsetX, int32_t offsetY, bool rod) -> ::ProjectZ::InGame::GameObjects::Effects::ObjBurningEffect* {
    this->light_source = true;
    this->light_red = 255;
    this->light_grn = 230;
    this->light_blu = 230;
    this->light_bright = 0.7f;
    this->light_size = 120;
    this->light_fade = 0.35f;
    this->::ProjectZ::InGame::GameObjects::Effects::ObjAnimator::__ctor_Map_i_i_i_i_i_s_s_b(map, posX, posY, offsetX, offsetY, ::ProjectZ::InGame::Things::Values::LayerTop, __S(1402), (rod ? __S(1403) : __S(96)), true);
    (this->_rod = rod);
    ::System::String* modFile = ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::get_PathLAHDMods(), __S(1404));
    ::ProjectZ::InGame::Things::ModFile::Parse(modFile, static_cast<::System::Object*>(this));
    this->ConfigureLight(this->light_source, this->light_red, this->light_grn, this->light_blu, this->light_bright, this->light_size, this->light_fade);
    if (this->_rod)
    {
        (this->_posX = posX);
        (this->_posY = posY);
        (this->_burnBox = ::ProjectZ::Base::Box(static_cast<float>((posX - 6)), static_cast<float>((posY - 6)), 0.0f, 12.0f, 12.0f, 8.0f));
        this->Map->Objects->Hit_GameObject_Vector2_Box_HitType_i_b_b(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), ::Microsoft::Xna::Framework::Vector2(static_cast<float>(this->_posX), static_cast<float>(this->_posY)), this->_burnBox, ::ProjectZ::InGame::Things::HitType::MagicRod, 1, false, false);
    }
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Effects::ObjBurningEffect::Update() -> void {
    this->::ProjectZ::InGame::GameObjects::Effects::ObjAnimator::Update();
    if (((!this->_rod) || (!this->Sprite->IsVisible)))
    {
        return;
    }
    (this->_burnIteration += ::ProjectZ::Game1::DeltaTime);
    if ((this->_burnIteration >= 100.0f))
    {
        (this->_burnIteration = 0.0f);
        this->Map->Objects->Hit_GameObject_Vector2_Box_HitType_i_b_b(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), ::Microsoft::Xna::Framework::Vector2(static_cast<float>(this->_posX), static_cast<float>(this->_posY)), this->_burnBox, ::ProjectZ::InGame::Things::HitType::MagicRod, 1, false, false);
    }
}

// ---- EnemyBeamos.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBeamos::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyBeamos* {
    this->_projectiles = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Enemies::EnemyBeamosProjectile*>>();
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1050));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBeamos::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyBeamos* {
    this->_projectiles = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Enemies::EnemyBeamosProjectile*>>();
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Trap);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 14)), 0.0f));
    (this->ResetPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 14)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -14, 16, 16));
    (this->CanReset = true);
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)482, __t1, [__t1]() -> void { __t1->Reset(); }); }()));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1051), false));
    this->_animator->Play_s(__S(96));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2::get_Zero());
    ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* body = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -7, -12, 14, 14, 8);
    (this->_fieldRectangle = this->Map->GetField_i_i(posX, posY));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateIdle = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t2 = this; return ::System::Delegate<void()>::Method((intptr_t)483, __t2, [__t2]() -> void { __t2->UpdateIdle(); }); }()));
    stateIdle->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((this->_shotCooldown = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerSwitch>())->__ctor(1000))));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* statePreShot = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    statePreShot->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(266, ([&]() { auto __t3 = this; return ::System::Delegate<void(double)>::Method((intptr_t)484, __t3, [__t3](double __a0) -> void { __t3->TickPreShot(__a0); }); }()), ([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)485, __t4, [__t4]() -> void { __t4->PreShotEnd(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateShot = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)486, __t5, [__t5]() -> void { __t5->UpdateShot(); }); }()));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->States->Add(__S(96), stateIdle);
    this->_aiComponent->States->Add(__S(1052), statePreShot);
    this->_aiComponent->States->Add(__S(1053), stateShot);
    this->_aiComponent->ChangeState(__S(96), false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -3.0f, -8.0f, 0.0f, 6.0f, 6.0f, 4.0f, false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -5.0f, -12.0f, 0.0f, 10.0f, 14.0f, 8.0f, false);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageBox, ::ProjectZ::InGame::Things::HitType::Enemy, 2)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableBox, ([&]() { auto __t6 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)487, __t6, [__t6](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t6->OnHit(__a0, __a1, __a2, __a3, __a4); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(damageBox, ([&]() { auto __t7 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)488, __t7, [__t7](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t7->OnPush(__a0, __a1); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent>())->__ctor(this->_sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBeamos::Reset() -> void {
    (this->_reset = true);
    this->_aiComponent->ChangeState(__S(96), false);
    this->_animator->Play_s(__S(96));
    this->_shotCooldown->Reset();
    (this->_sprite->SpriteShader = static_cast<::ProjectZ::InGame::Graphics::SpriteShader*>(nullptr));
    ::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Enemies::EnemyBeamosProjectile*>* projectilesCopy = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Enemies::EnemyBeamosProjectile*>>(static_cast<::System::Collections::Generic::IEnumerable<::ProjectZ::InGame::GameObjects::Enemies::EnemyBeamosProjectile*>*>(this->_projectiles));
    for (::ProjectZ::InGame::GameObjects::Enemies::EnemyBeamosProjectile* projectile : ::System::iter(*(projectilesCopy)))
    {
        projectile->Neutralize();
        projectile->DeleteProjectile(false);
    }
    this->_projectiles->Clear();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBeamos::GetOrigin() -> ::Microsoft::Xna::Framework::Vector2 {
    return (::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() - 8.0f)) + (::Microsoft::Xna::Framework::Vector2((-::System::MathF::Cos(this->_beamosRotation)), (-::System::MathF::Sin(this->_beamosRotation))) * 4.0f));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBeamos::UpdateIdle() -> void {
    if ((!this->_shotCooldown->State))
    {
        return;
    }
    int32_t animationFrame = this->_animator->get_CurrentFrameIndex();
    (this->_beamosRotation = ((static_cast<float>(animationFrame) * 6.2831855f) / 8.0f));
    (this->_shotOrigin = (::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() - 8.0f)) + (::Microsoft::Xna::Framework::Vector2((-::System::MathF::Cos(this->_beamosRotation)), (-::System::MathF::Sin(this->_beamosRotation))) * 4.0f)));
    ::Microsoft::Xna::Framework::Vector2 playerPosition = ::ProjectZ::InGame::Map::MapManager::ObjLink->get_CenterPosition();
    ::Microsoft::Xna::Framework::Vector2 targetPosition = ::Microsoft::Xna::Framework::Vector2((playerPosition).X, ((playerPosition).Y - 2.0f));
    ::Microsoft::Xna::Framework::Vector2 playerDirection = (targetPosition - this->_shotOrigin);
    if (((playerDirection != ::Microsoft::Xna::Framework::Vector2::get_Zero()) && (((playerDirection).Length() < 72.0f) || (this->_fieldRectangle).Contains(::ProjectZ::InGame::Map::MapManager::ObjLink->get_CenterPosition()))))
    {
        (playerDirection).Normalize();
        float playerRotation = ::System::MathF::Atan2((-(playerDirection).Y), (-(playerDirection).X));
        if ((playerRotation < 0.0f))
        {
            (playerRotation += 6.2831855f);
        }
        float rotationDistance = ::System::MathF::Abs((this->_beamosRotation - playerRotation));
        if ((rotationDistance > 3.1415927f))
        {
            (rotationDistance = (3.1415927f - ::System::fmod_(rotationDistance, 3.1415927f)));
        }
        if ((rotationDistance < 0.41887903f))
        {
            (this->_shotDirection = playerDirection);
            if ((!this->CheckForCollision(this->_shotOrigin, targetPosition)))
            {
                this->ToPreShot();
            }
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBeamos::CheckForCollision(::Microsoft::Xna::Framework::Vector2 startPosition, ::Microsoft::Xna::Framework::Vector2 endPosition) -> bool {
    ::Microsoft::Xna::Framework::Vector2 direction = (endPosition - startPosition);
    float distance = (direction).Length();
    (direction).Normalize();
    ::Microsoft::Xna::Framework::Vector2 currentPosition = startPosition;
    int32_t steps = 15;
    while (true)
    {
        (steps--);
        float modX = ::System::fmod_((currentPosition).X, static_cast<float>(::ProjectZ::InGame::Things::Values::TileSize));
        float modY = ::System::fmod_((currentPosition).Y, static_cast<float>(::ProjectZ::InGame::Things::Values::TileSize));
        float stepX = ::System::Math::Abs(((static_cast<float>(((static_cast<int32_t>(((currentPosition).X / static_cast<float>(::ProjectZ::InGame::Things::Values::TileSize))) + ((modX == 0.0f) ? ::System::Math::Sign((direction).X) : (((direction).X < 0.0f) ? 0 : 1))) * ::ProjectZ::InGame::Things::Values::TileSize)) - (currentPosition).X) / (direction).X));
        float stepY = ::System::Math::Abs(((static_cast<float>(((static_cast<int32_t>(((currentPosition).Y / static_cast<float>(::ProjectZ::InGame::Things::Values::TileSize))) + ((modY == 0.0f) ? ::System::Math::Sign((direction).Y) : (((direction).Y < 0.0f) ? 0 : 1))) * ::ProjectZ::InGame::Things::Values::TileSize)) - (currentPosition).Y) / (direction).Y));
        (currentPosition += (direction * ((stepX < stepY) ? stepX : stepY)));
        float traveledDistance = ((startPosition - currentPosition)).Length();
        if (((distance < traveledDistance) || (steps < 0)))
        {
            return false;
        }
        ::ProjectZ::Base::Box outBox = ::ProjectZ::Base::Box::Empty;
        int32_t tileX = (static_cast<int32_t>((((currentPosition).X + static_cast<float>((((direction).X < 0.0f) ? -1 : 1))) / static_cast<float>(::ProjectZ::InGame::Things::Values::TileSize))) * ::ProjectZ::InGame::Things::Values::TileSize);
        int32_t tileY = (static_cast<int32_t>((((currentPosition).Y + static_cast<float>((((direction).Y < 0.0f) ? -1 : 1))) / static_cast<float>(::ProjectZ::InGame::Things::Values::TileSize))) * ::ProjectZ::InGame::Things::Values::TileSize);
        if (this->Map->Objects->Collision_Box_Box_CollisionTypes_i_i_BoxR(::ProjectZ::Base::Box(static_cast<float>(tileX), static_cast<float>(tileY), 2.0f, 16.0f, 16.0f, 4.0f), ::ProjectZ::Base::Box::Empty, ::ProjectZ::InGame::Things::Values_CollisionTypes::Normal, 0, 1, outBox))
        {
            return true;
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBeamos::TickPreShot(double count) -> void {
    (this->_sprite->SpriteShader = ((::System::fmod_(count, 133.3333282470703) >= 66.66666412353516) ? ::ProjectZ::InGame::Graphics::Resources::DamageSpriteShader0 : static_cast<::ProjectZ::InGame::Graphics::SpriteShader*>(nullptr)));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBeamos::PreShotEnd() -> void {
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1054), true, 1.0f, 0.0f, false, 0.0f);
    this->_aiComponent->ChangeState(__S(1053), false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBeamos::ToPreShot() -> void {
    (this->_shotCounter = 0.0f);
    (this->_shotsFired = 0);
    this->_animator->Pause();
    this->_aiComponent->ChangeState(__S(1052), false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBeamos::UpdateShot() -> void {
    (this->_shotCounter += ::ProjectZ::Game1::DeltaTime);
    float projectileInterval = 16.666666f;
    while ((this->_shotCounter > projectileInterval))
    {
        (this->_shotCounter -= projectileInterval);
        (this->_shotsFired++);
        if (this->_reset)
        {
            (this->_reset = false);
            break;
        }
        (this->_shotOrigin = this->GetOrigin());
        ::Microsoft::Xna::Framework::Vector2 spawnPosition = this->_shotOrigin;
        ::ProjectZ::InGame::GameObjects::Enemies::EnemyBeamosProjectile* newProjectile = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Enemies::EnemyBeamosProjectile>())->__ctor(this->Map, this, spawnPosition, (this->_shotDirection * 4.0f), (this->_shotsFired == 1));
        this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(newProjectile));
        this->_projectiles->Add(newProjectile);
        if ((this->_shotsFired >= 16))
        {
            this->_animator->Continue();
            this->_aiComponent->ChangeState(__S(96), false);
            this->_shotCooldown->Reset();
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBeamos::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType pushType) -> bool {
    if ((pushType == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact))
    {
        return true;
    }
    return false;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBeamos::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* originObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if (((hitType & ::ProjectZ::InGame::Things::HitType::AnySword) != static_cast<::ProjectZ::InGame::Things::HitType>(0)))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    if (((hitType == ::ProjectZ::InGame::Things::HitType::MagicRod) || (hitType == ::ProjectZ::InGame::Things::HitType::Boomerang)))
    {
        return static_cast<::ProjectZ::InGame::Things::Values_HitCollision>(258);
    }
    return ::ProjectZ::InGame::Things::Values_HitCollision::RepellingParticle;
}

// ---- EnemyFish.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyFish::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyFish* {
    this->_speed = 0.5f;
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::Fish;
    this->_dropIndex = 2;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1139));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyFish::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyFish* {
    this->_speed = 0.5f;
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::Fish;
    this->_dropIndex = 2;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 11)), 0.0f));
    (this->ResetPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 11)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -27, 16, 32));
    (this->CanReset = true);
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)677, __t1, [__t1]() -> void { __t1->Reset(); }); }()));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1140), false));
    this->_animator->Play_s(__S(1141));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    (this->_animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2(0.0f, 4.0f)));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -5, -7, 10, 8, 8); (__t2->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_i_i(posX, posY))); (__t2->FieldLocked = false); (__t2->MoveCollision = ([&]() { auto __t3 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)678, __t3, [__t3](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t3->OnCollision(__a0); }); }())); (__t2->Gravity = -0.075f); (__t2->DragAir = 1.0f); (__t2->IgnoreHeight = true); (__t2->CollisionTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(1572993)); return __t2; }()));
    (this->_direction = ((::ProjectZ::Game1::RandomNumber->Next(0, 2) * 2) - 1));
    ((this->_body->VelocityTarget).X = (static_cast<float>(this->_direction) * this->_speed));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateSwim = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t5 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)679, __t4, [__t4]() -> void { __t4->UpdateSwim(); }); }())); (__t5->Init = ([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)680, __t6, [__t6]() -> void { __t6->StartSwimming(); }); }())); return __t5; }());
    stateSwim->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(1087), false);
            return;
        }), 1500, 3000)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateJump = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t8 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t7 = this; return ::System::Delegate<void()>::Method((intptr_t)681, __t7, [__t7]() -> void { __t7->UpdateJump(); }); }())); (__t8->Init = ([&]() { auto __t9 = this; return ::System::Delegate<void()>::Method((intptr_t)682, __t9, [__t9]() -> void { __t9->StartJump(); }); }())); return __t8; }());
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->States->Add(__S(1141), stateSwim);
    this->_aiComponent->States->Add(__S(1087), stateJump);
    (this->_damageState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState* { auto __t10 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, this->_aiComponent, this->_sprite, this->_lives, this->_dropIndex, true, true, 396); (__t10->HitMultiplierX = 0.0f); (__t10->HitMultiplierY = 0.0f); (__t10->FlameOffset = ::Microsoft::Xna::Framework::Point(0, 2)); (__t10->IsActive = false); (__t10->OnBurn = ([&]() { auto __t11 = this; return ::System::Delegate<void()>::Method((intptr_t)683, __t11, [__t11]() -> void { __t11->OnBurn(); }); }())); return __t10; }()));
    this->_aiComponent->ChangeState(__S(1141), false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -3.0f, -8.0f, 0.0f, 6.0f, 6.0f, 4.0f, true);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -8.0f, -11.0f, 0.0f, 16.0f, 14.0f, 8.0f, true);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* pushableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -7.0f, -11.0f, 0.0f, 14.0f, 14.0f, 8.0f, true);
    ([&]() { auto __t12 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t13 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageBox, ::ProjectZ::InGame::Things::HitType::Enemy, 2))); this->AddComponent(__t12, __t13); }());
    ([&]() { auto __t14 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t15 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* { auto __t17 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableBox, ([&]() { auto __t16 = this->_damageState; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)514, __t16, [__t16](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t16->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())); (__t17->BoomerangMultiplier = true); return __t17; }()))); this->AddComponent(__t14, __t15); }());
    ([&]() { auto __t18 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t19 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_pushComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(pushableBox, ([&]() { auto __t20 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)684, __t20, [__t20](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t20->OnPush(__a0, __a1); }); }())))); this->AddComponent(__t18, __t19); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_animationComponent));
    ([&]() { auto __t21 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index; auto __t22 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent* { auto __t23 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, this->_sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer); (__t23->DeepWaterOutline = true); (__t23->WaterOutlineOffsetY = 1); return __t23; }())); this->AddComponent(__t21, __t22); }());
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyFish::Reset() -> void {
    this->_animator->Continue();
    (this->_damageField->IsActive = true);
    (this->_hitComponent->IsActive = true);
    (this->_pushComponent->IsActive = true);
    this->_aiComponent->ChangeState(__S(1141), false);
    this->_aiComponent->ChangeState(__S(1141), false);
    (this->_body->IgnoresZ = false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyFish::OnBurn() -> void {
    this->_animator->Pause();
    (this->_damageField->IsActive = false);
    (this->_hitComponent->IsActive = false);
    (this->_pushComponent->IsActive = false);
    (this->_body->IgnoresZ = true);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyFish::StartSwimming() -> void {
    (this->_damageState->IsActive = false);
    this->_animator->Play_s(__S(1141));
    ((this->_body->VelocityTarget).X = (static_cast<float>(this->_direction) * this->_speed));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyFish::UpdateSwim() -> void {
    this->_animationComponent->set_MirroredH((this->_direction > 0));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyFish::Splash() -> void {
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_Vector2_f(__S(692), false, this->EntityPosition->get_Position(), 256.0f);
    ::ProjectZ::InGame::GameObjects::Effects::ObjAnimator* fallAnimation = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_s_s_b(this->_body->Owner->Map, static_cast<int32_t>(((this->_body->Position->get_X() + this->_body->get_OffsetX()) + (this->_body->get_Width() / 2.0f))), static_cast<int32_t>(((this->_body->Position->get_Y() + this->_body->get_OffsetY()) + 9.0f)), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(693), __S(96), true);
    this->_body->Owner->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(fallAnimation));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyFish::StartJump() -> void {
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3((static_cast<float>(this->_direction) * 0.85f), 0.0f, 1.5f));
    (this->_body->DragAir = 1.0f);
    this->Splash();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyFish::UpdateJump() -> void {
    this->_animator->Play_s((((this->_body->Velocity).Z > 0.0f) ? __S(1142) : __S(1143)));
    (this->_damageState->IsActive = true);
    (this->_sprite->SpriteEffect = ((this->_direction > 0) ? static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(1) : static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0)));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyFish::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType pushType) -> bool {
    if (((pushType == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact) && ::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(1087))))
    {
        ((this->_body->Velocity).X += (direction).X);
        ((this->_body->Velocity).Y += (direction).Y);
        (this->_body->DragAir = 0.95f);
    }
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyFish::MakeVulerable() -> void {
    (this->_damageState->IsActive = true);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyFish::OnCollision(::ProjectZ::InGame::Things::Values_BodyCollision direction) -> void {
    if ((::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(677)) || this->_damageState->IsInDamageState()))
    {
        return;
    }
    ((this->_body->Velocity).X = 0.0f);
    ((this->_body->Velocity).Y = 0.0f);
    if (::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(1141)))
    {
        (this->_direction = (-this->_direction));
        ((this->_body->VelocityTarget).X = (static_cast<float>(this->_direction) * this->_speed));
    }
    else
    {
        if (((direction & ::ProjectZ::InGame::Things::Values_BodyCollision::Floor) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)))
        {
            this->Splash();
            this->_aiComponent->ChangeState(__S(1141), false);
        }
    }
}

// ---- EnemyMaskMimic.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMaskMimic::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyMaskMimic* {
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::MaskMimic;
    this->_dropIndex = 2;
    this->_offsetY = 1;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1211));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMaskMimic::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyMaskMimic* {
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::MaskMimic;
    this->_dropIndex = 2;
    this->_offsetY = 1;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->ResetPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -16, 16, 16));
    (this->CanReset = true);
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)876, __t1, [__t1]() -> void { __t1->Reset(); }); }()));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1212), false));
    this->_animator->Play_s(__S(232));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition);
    (this->_animatorComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, sprite, ::Microsoft::Xna::Framework::Vector2::get_Zero()));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -7, -12, 14, 12, 8); (__t2->MoveCollision = ([&]() { auto __t3 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)877, __t3, [__t3](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t3->OnMoveCollision(__a0); }); }())); (__t2->Gravity = -0.075f); (__t2->DragAir = 1.0f); (__t2->CollisionTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(1048577)); (__t2->AvoidTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(130)); (__t2->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_i_i(posX, posY))); (__t2->IsSlider = true); (__t2->IgnoreInsideCollision = false); (__t2->InsideCollisionEscape = 0.5f); (__t2->MaxSlideDistance = 4.0f); return __t2; }()));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateUpdate = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    this->_aiComponent->States->Add(__S(96), stateUpdate);
    (this->_aiStunnedState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiStunnedState* { auto __t4 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiStunnedState>())->__ctor(this->_body, this->_aiComponent, this->_animatorComponent, 3300, 900); (__t4->OnStun = ([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)878, __t5, [__t5]() -> void { __t5->OnStun(); }); }())); (__t4->OnStunRelease = ([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)879, __t6, [__t6]() -> void { __t6->OnStunRelease(); }); }())); return __t4; }()));
    (this->_aiDamageState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState* { auto __t7 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, this->_aiComponent, sprite, this->_lives, this->_dropIndex, true, true, 396); (__t7->OnBurn = ([&]() { auto __t8 = this; return ::System::Delegate<void()>::Method((intptr_t)880, __t8, [__t8]() -> void { __t8->OnBurn(); }); }())); return __t7; }()));
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiFallState>())->__ctor(this->_aiComponent, this->_body, static_cast<::System::Delegate<void()>*>(nullptr), static_cast<::System::Delegate<void()>*>(nullptr), 300);
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDeepWaterState>())->__ctor(this->_body);
    this->_aiComponent->ChangeState(__S(96), false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -4.0f, -10.0f, 2.0f, 8.0f, 8.0f, 4.0f, false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -7.0f, -15.0f, 2.0f, 14.0f, 15.0f, 8.0f, false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* pushableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -7.0f, -14.0f, 2.0f, 14.0f, 14.0f, 8.0f, false);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_animatorComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    ([&]() { auto __t9 = ::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent::Index; auto __t10 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_carriableComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent* { auto __t14 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent>())->__ctor((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CRectangle>())->__ctor_CPosition_Rectangle_b(this->EntityPosition, ::Microsoft::Xna::Framework::Rectangle(-6, -12, 12, 12), false), ([&]() { auto __t11 = this; return ::System::Delegate<::Microsoft::Xna::Framework::Vector3()>::Method((intptr_t)881, __t11, [__t11]() -> ::Microsoft::Xna::Framework::Vector3 { return __t11->CarryInit(); }); }()), ([&]() { auto __t12 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector3)>::Method((intptr_t)882, __t12, [__t12](::Microsoft::Xna::Framework::Vector3 __a0) -> bool { return __t12->CarryUpdate(__a0); }); }()), ([&]() { auto __t13 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Vector2)>::Method((intptr_t)883, __t13, [__t13](::Microsoft::Xna::Framework::Vector2 __a0) -> void { __t13->CarryThrow(__a0); }); }())); (__t14->IsInstant = true); (__t14->StartGrabbing = ([&]() { auto __t15 = this; return ::System::Delegate<void()>::Method((intptr_t)884, __t15, [__t15]() -> void { __t15->StartGrabbing(); }); }())); (__t14->IsActive = false); return __t14; }()))); this->AddComponent(__t9, __t10); }());
    ([&]() { auto __t16 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t17 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageBox, ::ProjectZ::InGame::Things::HitType::Enemy, 2))); this->AddComponent(__t16, __t17); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent>())->__ctor(this->_body, sprite)));
    ([&]() { auto __t18 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t19 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* { auto __t21 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableBox, ([&]() { auto __t20 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)885, __t20, [__t20](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t20->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())); (__t21->StunHookshot = true); (__t21->StunBoomerang = true); (__t21->BombMultiplier = true); return __t21; }()))); this->AddComponent(__t18, __t19); }());
    ([&]() { auto __t22 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t23 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_pushComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(pushableBox, ([&]() { auto __t24 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)886, __t24, [__t24](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t24->OnPush(__a0, __a1); }); }())))); this->AddComponent(__t22, __t23); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t25 = this; return ::System::Delegate<void()>::Method((intptr_t)887, __t25, [__t25]() -> void { __t25->Update(); }); }()))));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMaskMimic::Reset() -> void {
    if (this->_carriableComponent->IsPickedUp)
    {
        return;
    }
    (this->_damageField->IsActive = true);
    (this->_hitComponent->IsActive = true);
    (this->_pushComponent->IsActive = true);
    (this->_carriableComponent->IsActive = false);
    this->_aiComponent->ChangeState(__S(96), false);
    this->_aiComponent->ChangeState(__S(96), false);
    (this->_aiDamageState->CurrentLives = ::ProjectZ::InGame::GameObjects::EnemyLives::MaskMimic);
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_body->Gravity = -0.075f);
    (this->_body->DragAir = 1.0f);
    (this->_body->IsSlider = true);
    (this->_isThrown = false);
    (this->_wasColliding = true);
    this->_aiStunnedState->EndStun();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMaskMimic::OnBurn() -> void {
    this->_animator->Pause();
    (this->_damageField->IsActive = false);
    (this->_hitComponent->IsActive = false);
    (this->_pushComponent->IsActive = false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMaskMimic::OnStun() -> void {
    (this->_carriableComponent->IsActive = true);
    (this->_damageField->IsActive = false);
    (this->_body->Gravity = -0.25f);
    (this->_body->DragAir = 0.9f);
    (this->_body->IsSlider = false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMaskMimic::OnStunRelease() -> void {
    (this->_carriableComponent->IsActive = false);
    (this->_damageField->IsActive = true);
    (this->_body->Gravity = -0.075f);
    (this->_body->DragAir = 1.0f);
    (this->_body->IsSlider = true);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMaskMimic::Update() -> void {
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
    if ((!this->_aiStunnedState->Active))
    {
        (this->_damageField->IsActive = true);
    }
    if ((this->_body->FieldRectangle).Contains_Vector2(::ProjectZ::InGame::Map::MapManager::ObjLink->get_CenterPosition()))
    {
        if (this->_wasColliding)
        {
            ::Microsoft::Xna::Framework::Vector2 moveVelocity = (-::ProjectZ::InGame::Map::MapManager::ObjLink->LastMoveVector);
            ::Microsoft::Xna::Framework::Vector2 diff = ((::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - this->_lastPosition) / ::ProjectZ::Game1::TimeMultiplier);
            (moveVelocity = ::Microsoft::Xna::Framework::Vector2((::System::Math::Min(::System::Math::Abs((moveVelocity).X), ::System::Math::Abs((diff).X)) * static_cast<float>(::System::Math::Sign((moveVelocity).X))), (::System::Math::Min(::System::Math::Abs((moveVelocity).Y), ::System::Math::Abs((diff).Y)) * static_cast<float>(::System::Math::Sign((moveVelocity).Y)))));
            (this->_body->VelocityTarget = (moveVelocity * 0.75f));
            if (((moveVelocity).Length() > 0.01f))
            {
                (moved = true);
                if ((!::ProjectZ::InGame::Map::MapManager::ObjLink->IsChargingState()))
                {
                    if (((::System::Math::Abs((moveVelocity).X) * (((this->_direction % 2) == 0) ? 1.1f : 1.0f)) > (::System::Math::Abs((moveVelocity).Y) * (((this->_direction % 2) != 0) ? 1.1f : 1.0f))))
                    {
                        (this->_direction = (((moveVelocity).X < 0.0f) ? 0 : 2));
                    }
                    else
                    {
                        (this->_direction = (((moveVelocity).Y < 0.0f) ? 1 : 3));
                    }
                }
                ::System::String* playAnimation = ::System::String::Concat(__S(1044), ::System::ToStr(this->_direction));
                if (!::System::String::op_Equality(this->_animator->get_CurrentAnimation()->Id, playAnimation))
                {
                    this->_animator->Play_s(playAnimation);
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

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMaskMimic::StartGrabbing() -> void {
    if (this->_isThrown)
    {
        (::ProjectZ::InGame::Map::MapManager::ObjLink->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMaskMimic::CarryInit() -> ::Microsoft::Xna::Framework::Vector3 {
    (this->_body->IsActive = false);
    (this->_body->BodyBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, -4.0f, static_cast<float>((-8 + this->_offsetY)), 8.0f, 8.0f, 12.0f));
    return ::Microsoft::Xna::Framework::Vector3(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() - static_cast<float>(this->_offsetY)), this->EntityPosition->Z);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMaskMimic::CarryUpdate(::Microsoft::Xna::Framework::Vector3 newPosition) -> bool {
    this->_aiStunnedState->ResetStun();
    this->EntityPosition->set_X((newPosition).X);
    this->EntityPosition->set_Y(((newPosition).Y - static_cast<float>(this->_offsetY)));
    (this->EntityPosition->Z = (newPosition).Z);
    this->EntityPosition->NotifyListeners();
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMaskMimic::CarryThrow(::Microsoft::Xna::Framework::Vector2 velocity) -> void {
    (this->_isThrown = true);
    (this->_carriableComponent->Thrown = true);
    (this->_body->IsGrounded = false);
    (this->_body->IsActive = true);
    (this->_body->Velocity = (::Microsoft::Xna::Framework::Vector3((velocity).X, (velocity).Y, 0.0f) * 2.0f));
    (this->_body->Level = ::ProjectZ::InGame::Map::MapStates::GetLevel(::ProjectZ::InGame::Map::MapManager::ObjLink->get_Body()->CurrentFieldState));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMaskMimic::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    if ((type == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact))
    {
        (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3(((direction).X * 2.5f), ((direction).Y * 2.5f), (this->_body->Velocity).Z));
    }
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMaskMimic::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if ((hitType == ::ProjectZ::InGame::Things::HitType::MagicPowder))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    int32_t dir = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::GetDirection(direction, 3.926991f);
    if ((((((dir == this->_direction) || (hitType == ::ProjectZ::InGame::Things::HitType::Bomb)) || (hitType == ::ProjectZ::InGame::Things::HitType::Bow)) || (hitType == ::ProjectZ::InGame::Things::HitType::SwordShot)) || (hitType == ::ProjectZ::InGame::Things::HitType::MagicRod)))
    {
        return this->_aiDamageState->OnHit(gameObject, direction, hitType, damage, pieceOfPower);
    }
    if (((hitType == ::ProjectZ::InGame::Things::HitType::Hookshot) || (hitType == ::ProjectZ::InGame::Things::HitType::Boomerang)))
    {
        return this->_aiDamageState->OnHit(gameObject, direction, hitType, damage, pieceOfPower);
    }
    return static_cast<::ProjectZ::InGame::Things::Values_HitCollision>(88);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMaskMimic::OnMoveCollision(::ProjectZ::InGame::Things::Values_BodyCollision direction) -> void {
    if ((this->_isThrown && ((direction & ::ProjectZ::InGame::Things::Values_BodyCollision::Floor) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0))))
    {
        (this->_isThrown = false);
        (this->_carriableComponent->Thrown = false);
        this->_aiStunnedState->ResetBodyState();
    }
}

// ---- EnemyRedZol.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyRedZol::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyRedZol* {
    this->_jumpAcceleration = 1.5f;
    this->_spawnSmallZols = true;
    this->_multipleHits = false;
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::RedZol;
    this->_dropIndex = 2;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1269));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyRedZol::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyRedZol* {
    this->_jumpAcceleration = 1.5f;
    this->_spawnSmallZols = true;
    this->_multipleHits = false;
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::RedZol;
    this->_dropIndex = 2;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 13)), 0.0f));
    (this->ResetPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 13)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -16, 16, 16));
    (this->CanReset = true);
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1100, __t1, [__t1]() -> void { __t1->Reset(); }); }()));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1270), false));
    this->_animator->Play_s(__S(1131));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition);
    (this->_animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, sprite, ::Microsoft::Xna::Framework::Vector2(-6.0f, -16.0f)));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -6, -10, 12, 10, 8); (__t2->MoveCollision = ([&]() { auto __t3 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)1101, __t3, [__t3](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t3->OnCollision(__a0); }); }())); (__t2->CollisionTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(1048577)); (__t2->AvoidTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(2176)); (__t2->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_i_i(posX, posY))); (__t2->Gravity = -0.15f); (__t2->Bounciness = 0.25f); (__t2->Drag = 0.85f); return __t2; }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateWaiting = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t4 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t4->Init = ([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)1102, __t5, [__t5]() -> void { __t5->InitWaiting(); }); }())); return __t4; }());
    stateWaiting->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)1103, __t6, [__t6]() -> void { __t6->EndWaiting(); }); }()), 200, 200)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateWalking = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t8 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t7 = this; return ::System::Delegate<void()>::Method((intptr_t)1104, __t7, [__t7]() -> void { __t7->StateWalking(); }); }())); (__t8->Init = ([&]() { auto __t9 = this; return ::System::Delegate<void()>::Method((intptr_t)1105, __t9, [__t9]() -> void { __t9->InitWalking(); }); }())); return __t8; }());
    stateWalking->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(708), false);
            return;
        }), 132, 132)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateShaking = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateShaking->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(1000, ([&]() { auto __t10 = this; return ::System::Delegate<void(double)>::Method((intptr_t)1106, __t10, [__t10](double __a0) -> void { __t10->TickShake(__a0); }); }()), ([&]() { auto __t11 = this; return ::System::Delegate<void()>::Method((intptr_t)1107, __t11, [__t11]() -> void { __t11->ShakeEnd(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateJumping = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t12 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t12->Init = ([&]() { auto __t13 = this; return ::System::Delegate<void()>::Method((intptr_t)1108, __t13, [__t13]() -> void { __t13->InitJumping(); }); }())); return __t12; }());
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->States->Add(__S(708), stateWaiting);
    this->_aiComponent->States->Add(__S(1049), stateWalking);
    this->_aiComponent->States->Add(__S(711), stateShaking);
    this->_aiComponent->States->Add(__S(940), stateJumping);
    (this->_damageState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState* { auto __t14 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, this->_aiComponent, sprite, this->_lives, this->_dropIndex, true, true, 396); (__t14->OnDeath = ([&]() { auto __t15 = this; return ::System::Delegate<void(bool)>::Method((intptr_t)1109, __t15, [__t15](bool __a0) -> void { __t15->OnDeath(__a0); }); }())); (__t14->OnBurn = ([&]() { auto __t16 = this; return ::System::Delegate<void()>::Method((intptr_t)1110, __t16, [__t16]() -> void { __t16->OnBurn(); }); }())); return __t14; }()));
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiFallState>())->__ctor(this->_aiComponent, this->_body, static_cast<::System::Delegate<void()>*>(nullptr), static_cast<::System::Delegate<void()>*>(nullptr), 100);
    ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDeepWaterState* { auto __t17 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDeepWaterState>())->__ctor(this->_body); (__t17->FallTime = 50); (__t17->OnDrown = ([&]() { auto __t18 = this; return ::System::Delegate<void()>::Method((intptr_t)1111, __t18, [__t18]() -> void { __t18->OnDrown(); }); }())); return __t17; }());
    this->_aiComponent->ChangeState(__S(708), false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -3.0f, -6.0f, 0.0f, 6.0f, 4.0f, 4.0f, false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -6.0f, -10.0f, 0.0f, 12.0f, 10.0f, 8.0f, false);
    ([&]() { auto __t19 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t20 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageBox, ::ProjectZ::InGame::Things::HitType::Enemy, 2))); this->AddComponent(__t19, __t20); }());
    ([&]() { auto __t21 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t22 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* { auto __t24 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableBox, ([&]() { auto __t23 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)1112, __t23, [__t23](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t23->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())); (__t24->BoomerangMultiplier = true); (__t24->MagicRodMultiplier = true); return __t24; }()))); this->AddComponent(__t21, __t22); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    ([&]() { auto __t25 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t26 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_pushComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(this->_body->BodyBox, ([&]() { auto __t27 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)1113, __t27, [__t27](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t27->OnPush(__a0, __a1); }); }())))); this->AddComponent(__t25, __t26); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent>())->__ctor(this->_body, sprite)));
    (this->_gel0 = ([&]() -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyGel* { auto __t28 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Enemies::EnemyGel>())->__ctor_Map_i_i(this->Map, posX, posY); __t28->set_IsActive(false); return __t28; }()));
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_gel0));
    (this->_gel1 = ([&]() -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyGel* { auto __t29 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Enemies::EnemyGel>())->__ctor_Map_i_i(this->Map, posX, posY); __t29->set_IsActive(false); return __t29; }()));
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_gel1));
    ::Microsoft::Xna::Framework::Vector2 ZolRespawnPos = ::Microsoft::Xna::Framework::Vector2(static_cast<float>(posX), static_cast<float>(posY));
    this->_gel0->SetOtherGel(this->_gel1, false, ZolRespawnPos);
    this->_gel1->SetOtherGel(this->_gel0, true, ZolRespawnPos);
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow>())->__ctor_Map_GameObject_i_s(map, static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(924));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyRedZol::Reset() -> void {
    this->_animator->Continue();
    (this->_spawnSmallZols = true);
    (this->_damageField->IsActive = true);
    (this->_hitComponent->IsActive = true);
    (this->_pushComponent->IsActive = true);
    this->_aiComponent->ChangeState(__S(708), false);
    this->_aiComponent->ChangeState(__S(708), false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyRedZol::OnBurn() -> void {
    this->_animator->Pause();
    (this->_damageField->IsActive = false);
    (this->_hitComponent->IsActive = false);
    (this->_pushComponent->IsActive = false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyRedZol::OnDrown() -> void {
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_gel0));
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_gel1));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyRedZol::InitWaiting() -> void {
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    this->_animator->Play_s(__S(96));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyRedZol::EndWaiting() -> void {
    if ((!(this->_body->FieldRectangle).Contains_Vector2(::ProjectZ::InGame::Map::MapManager::ObjLink->get_CenterPosition())))
    {
        return;
    }
    if ((::ProjectZ::Game1::RandomNumber->Next(0, 10) == 0))
    {
        this->_aiComponent->ChangeState(__S(711), false);
    }
    else
    {
        this->_aiComponent->ChangeState(__S(1049), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyRedZol::InitWalking() -> void {
    this->_animator->Play_s(__S(232));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyRedZol::StateWalking() -> void {
    this->MoveToPlayer(0.4f);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyRedZol::TickShake(double time_) -> void {
    ((this->_animationComponent->SpriteOffset).X = (-6.0f + static_cast<float>(::System::Math::Sin((time_ / 25.0)))));
    this->_animationComponent->UpdateSprite();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyRedZol::ShakeEnd() -> void {
    ((this->_animationComponent->SpriteOffset).X = -6.0f);
    this->_animationComponent->UpdateSprite();
    this->_aiComponent->ChangeState(__S(940), false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyRedZol::InitJumping() -> void {
    this->_animator->Play_s(__S(232));
    ((this->_body->Velocity).Z = this->_jumpAcceleration);
    this->MoveToPlayer(1.25f);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyRedZol::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    if ((type == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact))
    {
        (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3(((direction).X * 2.5f), ((direction).Y * 2.5f), (this->_body->Velocity).Z));
    }
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyRedZol::OnCollision(::ProjectZ::InGame::Things::Values_BodyCollision type) -> void {
    if (((type & ::ProjectZ::InGame::Things::Values_BodyCollision::Floor) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)))
    {
        this->_aiComponent->ChangeState(__S(708), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyRedZol::MoveToPlayer(float speed) -> void {
    ::Microsoft::Xna::Framework::Vector2 vecDirection = ::Microsoft::Xna::Framework::Vector2((::ProjectZ::InGame::Map::MapManager::ObjLink->get_PosX() - this->EntityPosition->get_X()), (::ProjectZ::InGame::Map::MapManager::ObjLink->get_PosY() - this->EntityPosition->get_Y()));
    if ((vecDirection == ::Microsoft::Xna::Framework::Vector2::get_Zero()))
    {
        return;
    }
    (vecDirection).Normalize();
    (this->_body->VelocityTarget = (vecDirection * speed));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyRedZol::OnDeath(bool pieceOfPower) -> void {
    this->_damageState->BaseOnDeath(pieceOfPower);
    if ((!this->_spawnSmallZols))
    {
        this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_gel0));
        this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_gel1));
        return;
    }
    this->_gel0->EntityPosition->Set_Vector2(::Microsoft::Xna::Framework::Vector2(((this->EntityPosition->get_X() - 1.9f) - static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(0, 2))), (this->EntityPosition->get_Y() - static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(0, 2)))));
    this->_gel0->set_IsActive(true);
    this->_gel0->InitSpawn();
    this->_gel1->EntityPosition->Set_Vector2(::Microsoft::Xna::Framework::Vector2(((this->EntityPosition->get_X() + 2.9f) + static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(0, 2))), (this->EntityPosition->get_Y() - static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(0, 2)))));
    this->_gel1->set_IsActive(true);
    this->_gel1->InitSpawn();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyRedZol::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* originObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    bool swordHit = ((hitType & ::ProjectZ::InGame::Things::HitType::AnySword) != static_cast<::ProjectZ::InGame::Things::HitType>(0));
    if (swordHit)
    {
        (this->_damageState->MoveBody = false);
    }
    if ((damage > this->_lives))
    {
        if (swordHit)
        {
            this->_damageState->set_CooldownTime(0);
        }
        if ((!this->_multipleHits))
        {
            (this->_spawnSmallZols = false);
        }
        (this->_damageField->IsActive = false);
        (this->_hitComponent->IsActive = false);
        (this->_pushComponent->IsActive = false);
    }
    else
    {
        (this->_multipleHits = true);
        (this->_damageState->MoveBody = false);
        this->_damageState->NullifyDeathEffects(true);
    }
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    return this->_damageState->OnHit(originObject, direction, hitType, damage, pieceOfPower);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyRedZol::AddToEnemyTriggerGroup(::ProjectZ::InGame::GameObjects::Things::ObjEnemyTrigger* etrigger) -> void {
    etrigger->EnemyTriggerList->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_gel0));
    etrigger->EnemyTriggerList->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_gel1));
}

// ---- EnemyLives.cs
auto ::ProjectZ::InGame::GameObjects::EnemyLives::Initialize() -> void {
    ::ProjectZ::InGame::GameObjects::EnemyLives::ParseModFile();
    ::ProjectZ::InGame::GameObjects::EnemyLives::BackupDefaultHP();
    if ((::ProjectZ::InGame::Things::GameSettings::EnemyBonusHP > 0))
    {
        ::ProjectZ::InGame::GameObjects::EnemyLives::AddToEnemyHP(::ProjectZ::InGame::Things::GameSettings::EnemyBonusHP);
    }
}

auto ::ProjectZ::InGame::GameObjects::EnemyLives::ParseModFile() -> void {
    ::ProjectZ::InGame::GameObjects::EnemyLives::ParseLines(::ProjectZ::InGame::GameObjects::EnemyLives::ReadAdvancedSection(__S(1681)));
    ::System::String* modFile = ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::get_PathLAHDMods(), __S(1682));
    if (::ProjectZ::InGame::Things::GameFS::Exists(modFile))
    {
        ::ProjectZ::InGame::GameObjects::EnemyLives::ParseLines(static_cast<::System::Collections::Generic::IEnumerable<::System::String*>*>(::ProjectZ::InGame::Things::GameFS::ReadAllLines(modFile)));
    }
}

auto ::ProjectZ::InGame::GameObjects::EnemyLives::ReadAdvancedSection(::System::String* sectionName) -> ::System::Collections::Generic::IEnumerable<::System::String*>* {
    auto __yield = ::System::gc_new<::System::Collections::Generic::List<::System::String*>>();
    ::System::String* advancedFile = ::ProjectZ::InGame::SaveLoad::SaveManager::GetAdvancedFile();
    if ((!::System::IO::File::Exists(advancedFile)))
    {
        return __yield;
    }
    bool inSection = false;
    for (::System::String* fileLine : ::System::iter(*(::ProjectZ::InGame::Things::GameFS::ReadAllLines(advancedFile))))
    {
        if (fileLine->TrimStart()->StartsWith(__S(364)))
        {
            (inSection = ::System::String::op_Equality(fileLine->TrimStart()->Substring(4)->Trim(), sectionName));
            continue;
        }
        if (((inSection && (!::System::String::IsNullOrWhiteSpace(fileLine))) && (!fileLine->TrimStart()->StartsWith(__S(365)))))
        {
            __yield->Add(fileLine);
        }
    }
    return __yield;
}

auto ::ProjectZ::InGame::GameObjects::EnemyLives::ParseLines(::System::Collections::Generic::IEnumerable<::System::String*>* lines) -> void {
    for (::System::String* line : ::System::iter(*(lines)))
    {
        if ((::System::String::IsNullOrWhiteSpace(line) || line->StartsWith(__S(365))))
        {
            continue;
        }
        ::System::Array<::System::String*>* splitLine = line->Split(::System::Array<char16_t>::Of({(char16_t)61, (char16_t)47}));
        if ((splitLine->get_Length() < 2))
        {
            continue;
        }
        ::System::String* varName = splitLine->at(0)->Trim();
        ::System::String* varValue = splitLine->at(1)->Trim();
        ::System::Reflection::FieldInfo* field = ::System::TypeOf<::ProjectZ::InGame::GameObjects::EnemyLives>()->GetField(varName, static_cast<::System::Reflection::BindingFlags>(24));
        if ((field == static_cast<::System::Reflection::FieldInfo*>(nullptr)))
        {
            continue;
        }
        {
            try
            {
                ::System::Object* convertedValue = ::System::Convert::ChangeType(static_cast<::System::Object*>(varValue), field->get_FieldType(), static_cast<::System::IFormatProvider*>(::System::Globalization::CultureInfo::get_InvariantCulture()));
                field->SetValue(static_cast<::System::Object*>(nullptr), convertedValue);
            }
            catch (...)
            {
                {
                }
            }
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::EnemyLives::BackupDefaultHP() -> void {
    (::ProjectZ::InGame::GameObjects::EnemyLives::_defaultValues = ::System::gc_new<::System::Collections::Generic::Dictionary<::System::String*, int32_t>>());
    ::System::Array<::System::Reflection::FieldInfo*>* enemyHP = ::System::TypeOf<::ProjectZ::InGame::GameObjects::EnemyLives>()->GetFields(static_cast<::System::Reflection::BindingFlags>(24));
    for (::System::Reflection::FieldInfo* enemy : ::System::iter(*(enemyHP)))
    {
        if ((enemy->get_FieldType() == ::System::TypeOf<int32_t>()))
        {
            ::ProjectZ::InGame::GameObjects::EnemyLives::_defaultValues->set_Item(enemy->get_Name(), ::System::unbox<int32_t>(enemy->GetValue(static_cast<::System::Object*>(nullptr))));
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::EnemyLives::RestoreDefaultHP() -> void {
    ::System::Array<::System::Reflection::FieldInfo*>* enemyHP = ::System::TypeOf<::ProjectZ::InGame::GameObjects::EnemyLives>()->GetFields(static_cast<::System::Reflection::BindingFlags>(24));
    for (::System::Reflection::FieldInfo* enemy : ::System::iter(*(enemyHP)))
    {
        int32_t value{};
        if (((enemy->get_FieldType() == ::System::TypeOf<int32_t>()) && ::ProjectZ::InGame::GameObjects::EnemyLives::_defaultValues->TryGetValue(enemy->get_Name(), value)))
        {
            enemy->SetValue(static_cast<::System::Object*>(nullptr), ::System::box<int32_t>(value));
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::EnemyLives::AddToEnemyHP(int32_t amount) -> void {
    ::System::Array<::System::Reflection::FieldInfo*>* enemyHP = ::System::TypeOf<::ProjectZ::InGame::GameObjects::EnemyLives>()->GetFields(static_cast<::System::Reflection::BindingFlags>(24));
    for (::System::Reflection::FieldInfo* enemy : ::System::iter(*(enemyHP)))
    {
        if ((enemy->get_FieldType() == ::System::TypeOf<int32_t>()))
        {
            int32_t current = ::System::unbox<int32_t>(enemy->GetValue(static_cast<::System::Object*>(nullptr)));
            enemy->SetValue(static_cast<::System::Object*>(nullptr), ::System::box<int32_t>((current + amount)));
        }
    }
}

// ---- MBossDesertLanmolaHead.cs
auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossDesertLanmolaHead::__ctor(::ProjectZ::InGame::Map::Map* map, ::ProjectZ::InGame::GameObjects::MidBoss::MBossDesertLanmola* owner, ::Microsoft::Xna::Framework::Vector2 position) -> ::ProjectZ::InGame::GameObjects::MidBoss::MBossDesertLanmolaHead* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    this->set_IsVisible(true);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f((position).X, (position).Y, 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -48, 16, 48));
    (this->CanReset = false);
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1769, __t1, [__t1]() -> void { __t1->Reset_0(); }); }()));
    (this->_owner = owner);
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(2389), false));
    this->_animator->Play_s(__S(976));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2(0.0f, 0.0f));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -7.0f, -15.0f, 0.0f, 14.0f, 14.0f, 8.0f, true);
    ([&]() { auto __t2 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t3 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageBox, ::ProjectZ::InGame::Things::HitType::Enemy, 4))); this->AddComponent(__t2, __t3); }());
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -7.0f, -15.0f, 0.0f, 14.0f, 14.0f, 8.0f, true);
    ([&]() { auto __t4 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t5 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* { auto __t7 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableBox, ([&]() { auto __t6 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)1770, __t6, [__t6](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t6->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())); (__t7->ArrowMultiplier = true); (__t7->BombMultiplier = true); (__t7->BoomerangMultiplier = true); (__t7->MagicRodMultiplier = true); return __t7; }())); this->AddComponent(__t4, __t5); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent>())->__ctor(this->_sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    ([&]() { auto __t8 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index; auto __t9 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_shadowComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::ShadowBodyDrawComponent>())->__ctor(this->EntityPosition))); this->AddComponent(__t8, __t9); }());
    (this->_spriteShadow = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow>())->__ctor_Map_GameObject_i_s(map, static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(924)));
    this->_spriteShadow->UpdateVisibility(false);
    return this;
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossDesertLanmolaHead::Reset_0() -> void {
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossDesertLanmolaHead::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* originObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if ((!this->get_IsVisible()))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    return this->_owner->OnHit(originObject, direction, hitType, damage, pieceOfPower);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossDesertLanmolaHead::Hide() -> void {
    this->set_IsVisible(false);
    (this->_sprite->IsVisible = false);
    (this->_shadowComponent->IsActive = false);
    (this->_damageComponent->IsActive = false);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossDesertLanmolaHead::Spawn(::Microsoft::Xna::Framework::Vector2 direction) -> void {
    this->set_IsVisible(true);
    (this->_sprite->IsVisible = true);
    (this->_shadowComponent->IsActive = true);
    (this->_damageComponent->IsActive = true);
    if ((::System::Math::Abs((direction).Y) > ::System::Math::Abs((direction).X)))
    {
        (this->_direction = (((direction).Y > 0.0f) ? 3 : 1));
    }
    else
    {
        (this->_direction = (((direction).X > 0.0f) ? 2 : 0));
    }
    this->_animator->Play_s(::System::String::Concat(__S(2395), ::System::ToStr(this->_direction)));
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossDesertLanmolaHead::SetDown() -> void {
    this->_animator->Play_s(__S(2396));
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossDesertLanmolaHead::Death() -> void {
    (this->_damageComponent->IsActive = false);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossDesertLanmolaHead::get_Sprite() -> ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* {
    return this->_sprite;
}

// ---- MBossSmasherBall.cs
auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossSmasherBall::__ctor(::ProjectZ::InGame::Map::Map* map, ::Microsoft::Xna::Framework::Vector2 position, ::ProjectZ::InGame::GameObjects::MidBoss::MBossSmasher* owner) -> ::ProjectZ::InGame::GameObjects::MidBoss::MBossSmasherBall* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f((position).X, (position).Y, 0.0f));
    (this->ResetPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f((position).X, (position).Y, 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -32, 16, 32));
    (this->CanReset = false);
    (this->_owner = owner);
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -4, -10, 8, 10, 14); (__t1->CollisionTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(129)); (__t1->MoveCollision = ([&]() { auto __t2 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)1951, __t2, [__t2](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t2->Collision(__a0); }); }())); (__t1->IgnoreInsideCollision = false); (__t1->DragAir = 1.0f); (__t1->Gravity = -0.125f); (__t1->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_i_i(static_cast<int32_t>((position).X), static_cast<int32_t>((position).Y)))); return __t1; }()));
    if ((static_cast<::System::Object*>(map) != static_cast<::System::Object*>(nullptr)))
    {
        (this->_fieldRectangle = map->GetField_i_i(static_cast<int32_t>((position).X), static_cast<int32_t>((position).Y)));
    }
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_s_CPosition_Vector2(__S(2504), this->EntityPosition, ::Microsoft::Xna::Framework::Vector2(-8.0f, -15.0f)));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* bodyBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, -7.0f, -12.0f, 14.0f, 11.0f, 14.0f);
    (this->_damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -7.0f, -14.0f, 0.0f, 14.0f, 14.0f, 14.0f, true));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    ([&]() { auto __t3 = ::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent::Index; auto __t4 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_carriableComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent* { auto __t8 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent>())->__ctor((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CRectangle>())->__ctor_CPosition_Rectangle_b(this->EntityPosition, ::Microsoft::Xna::Framework::Rectangle(-7, -14, 14, 14), false), ([&]() { auto __t5 = this; return ::System::Delegate<::Microsoft::Xna::Framework::Vector3()>::Method((intptr_t)1952, __t5, [__t5]() -> ::Microsoft::Xna::Framework::Vector3 { return __t5->CarryInit(); }); }()), ([&]() { auto __t6 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector3)>::Method((intptr_t)1953, __t6, [__t6](::Microsoft::Xna::Framework::Vector3 __a0) -> bool { return __t6->CarryUpdate(__a0); }); }()), ([&]() { auto __t7 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Vector2)>::Method((intptr_t)1954, __t7, [__t7](::Microsoft::Xna::Framework::Vector2 __a0) -> void { __t7->CarryThrow(__a0); }); }())); (__t8->IsInstant = true); (__t8->StartGrabbing = ([&]() { auto __t9 = this; return ::System::Delegate<void()>::Method((intptr_t)1955, __t9, [__t9]() -> void { __t9->StartGrabbing(); }); }())); return __t8; }()))); this->AddComponent(__t3, __t4); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(bodyBox, ([&]() { auto __t10 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)1956, __t10, [__t10](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t10->OnPush(__a0, __a1); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(bodyBox, ([&]() { auto __t11 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)1957, __t11, [__t11](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t11->OnHit(__a0, __a1, __a2, __a3, __a4); }); }()))));
    ([&]() { auto __t12 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t13 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent* { auto __t14 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(this->_damageBox, ::ProjectZ::InGame::Things::HitType::ThrownObject, 4); (__t14->IsActive = false); return __t14; }()))); this->AddComponent(__t12, __t13); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t15 = this; return ::System::Delegate<void()>::Method((intptr_t)1958, __t15, [__t15]() -> void { __t15->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent>())->__ctor(this->_sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    ([&]() { auto __t16 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index; auto __t17 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent* { auto __t18 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent>())->__ctor(this->_body, this->_sprite); (__t18->ShadowWidth = 12); (__t18->ShadowHeight = 6); return __t18; }())); this->AddComponent(__t16, __t17); }());
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow>())->__ctor_Map_GameObject_i_s(map, static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(924));
    this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossSmasherBall::Update() -> void {
    if (this->_hitEnemies)
    {
        ::ProjectZ::InGame::Things::Values_HitCollision collision = this->Map->Objects->Hit_GameObject_Vector2_Box_HitType_i_b_b(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->EntityPosition->get_Position(), this->_damageBox->Box, ::ProjectZ::InGame::Things::HitType::ThrownObject, 2, false, true);
        if ((collision != ::ProjectZ::InGame::Things::Values_HitCollision::None))
        {
            ((this->_body->Velocity).X = ((-(this->_body->Velocity).X) * 0.45f));
            ((this->_body->Velocity).Y = ((-(this->_body->Velocity).Y) * 0.45f));
        }
    }
    if (this->_owner->get_IsDying())
    {
        return;
    }
    if (((!this->_initialized) && this->get__playerInField()))
    {
        (this->_initialized = true);
    }
    else
    {
        if ((this->_initialized && (!this->get__playerInField())))
        {
            ::ProjectZ::InGame::Map::MapManager::ObjLink->ReleaseCarriedObject();
            (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
            (this->_initialized = false);
            if ((!::ProjectZ::InGame::Map::Camera::get_ClassicMode()))
            {
                ::ProjectZ::InGame::GameObjects::Effects::ObjAnimator* anim = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_s_s_b(this->Map, (static_cast<int32_t>(this->EntityPosition->get_X()) - 8), ((static_cast<int32_t>(this->EntityPosition->get_Y()) - static_cast<int32_t>(this->EntityPosition->Z)) - 16), ::ProjectZ::InGame::Things::Values::LayerTop, __S(688), __S(196), true);
                this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(anim));
                (anim->Animator->SpeedMultiplier = 1.75f);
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

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossSmasherBall::Destroy() -> void {
    ::ProjectZ::InGame::GameObjects::Effects::ObjDeathExplodeEffect* animation = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjDeathExplodeEffect>())->__ctor(this->Map, 0, 0, 0, 0, false);
    animation->EntityPosition->Set_Vector2(::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), ((this->EntityPosition->get_Y() - this->EntityPosition->Z) - 8.0f)));
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(animation));
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonFairy>())->__ctor_Map_i_i_i_s(this->Map, static_cast<int32_t>(this->EntityPosition->get_X()), (static_cast<int32_t>(this->EntityPosition->get_Y()) - 8), 0, static_cast<::System::String*>(nullptr))));
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossSmasherBall::IsAvailable() -> bool {
    return ((!this->_isPickedUp) && this->_body->IsGrounded);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossSmasherBall::InitPickup() -> bool {
    if (this->_isPickedUp)
    {
        return false;
    }
    (this->_carriableComponent->IsActive = false);
    (this->_damageField->IsActive = true);
    (this->_body->IgnoresZ = true);
    return true;
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossSmasherBall::EndPickup() -> void {
    (this->_body->IgnoresZ = false);
    (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3::get_Zero());
    (this->_carriableComponent->IsActive = true);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossSmasherBall::Throw(::Microsoft::Xna::Framework::Vector3 direction) -> void {
    (this->_body->IsGrounded = false);
    (this->_body->JumpStartHeight = 0.0f);
    (this->_body->IgnoresZ = false);
    (this->_body->Velocity = direction);
    (this->_carriableComponent->IsActive = false);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossSmasherBall::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* originObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if ((static_cast<::System::Object*>(originObject) == static_cast<::System::Object*>(this)))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    if (((hitType == ::ProjectZ::InGame::Things::HitType::MagicRod) || (hitType == ::ProjectZ::InGame::Things::HitType::Boomerang)))
    {
        return static_cast<::ProjectZ::InGame::Things::Values_HitCollision>(258);
    }
    return ::ProjectZ::InGame::Things::Values_HitCollision::RepellingParticle;
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossSmasherBall::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType pushType) -> bool {
    if ((pushType == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact))
    {
        return true;
    }
    return false;
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossSmasherBall::StartGrabbing() -> void {
    if (this->_isThrown)
    {
        (::ProjectZ::InGame::Map::MapManager::ObjLink->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle);
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossSmasherBall::CarryInit() -> ::Microsoft::Xna::Framework::Vector3 {
    (this->_isPickedUp = true);
    (this->_body->IsActive = false);
    return ::Microsoft::Xna::Framework::Vector3(this->EntityPosition->get_X(), this->EntityPosition->get_Y(), this->EntityPosition->Z);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossSmasherBall::CarryUpdate(::Microsoft::Xna::Framework::Vector3 newPosition) -> bool {
    this->EntityPosition->Set_Vector3(::Microsoft::Xna::Framework::Vector3((newPosition).X, (newPosition).Y, (newPosition).Z));
    return true;
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossSmasherBall::CarryThrow(::Microsoft::Xna::Framework::Vector2 velocity) -> void {
    this->Release();
    (this->_body->Velocity = (::Microsoft::Xna::Framework::Vector3((velocity).X, (velocity).Y, 0.0f) * 1.0f));
    (this->_hitEnemies = true);
    (this->_isThrown = true);
    (this->_carriableComponent->Thrown = true);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossSmasherBall::Release() -> void {
    (this->_isPickedUp = false);
    (this->_body->JumpStartHeight = 0.0f);
    (this->_body->IsGrounded = false);
    (this->_body->IsActive = true);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossSmasherBall::DisableDamageField() -> void {
    (this->_damageField->IsActive = false);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossSmasherBall::Collision(::ProjectZ::InGame::Things::Values_BodyCollision direction) -> void {
    if (((direction & ::ProjectZ::InGame::Things::Values_BodyCollision::Floor) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)))
    {
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(194), true, 1.0f, 0.0f, false, 0.0f);
        (this->_damageField->IsActive = false);
        (this->_hitEnemies = false);
        (this->_isThrown = false);
        (this->_carriableComponent->IsActive = true);
        (this->_carriableComponent->Thrown = false);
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

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossSmasherBall::get__playerInField() -> bool {
    return (this->_fieldRectangle).Contains(::ProjectZ::InGame::Map::MapManager::ObjLink->get_CenterPosition());
}

// ---- ObjChickenDude.cs
auto ::ProjectZ::InGame::GameObjects::NPCs::ObjChickenDude::__ctor_0() -> ::ProjectZ::InGame::GameObjects::NPCs::ObjChickenDude* {
    this->_flyTime = 1000;
    this->_powderDir = -1;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(2563));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjChickenDude::__ctor_Map_i_i_s(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* dialogId) -> ::ProjectZ::InGame::GameObjects::NPCs::ObjChickenDude* {
    this->_flyTime = 1000;
    this->_powderDir = -1;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -16, 16, 16));
    (this->_dialogId = dialogId);
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(2564), false));
    this->_animator->Play_s(__S(96));
    (this->_map = map);
    if ((((!::System::String::IsNullOrEmpty(this->_dialogId)) && ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(this->_dialogId), __S(88))) || ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(this->_dialogId), __S(464))))
    {
        this->StartFlying(posX, posY);
    }
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition);
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, sprite, ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -5, -10, 10, 10, 8); (__t1->Gravity = -0.15f); (__t1->Drag = 0.95f); (__t1->DragAir = 0.995f); (__t1->IgnoresZ = true); (__t1->JumpStartHeight = 8.0f); (__t1->CollisionTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(129)); (__t1->MoveCollision = ([&]() { auto __t2 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)2049, __t2, [__t2](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t2->OnMoveCollision(__a0); }); }())); return __t1; }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateIdle = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t3 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t3->Init = ([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)2050, __t4, [__t4]() -> void { __t4->InitIdle(); }); }())); return __t3; }());
    stateIdle->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(250, static_cast<::System::Delegate<void(double)>*>(nullptr), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(83), false);
            return;
        }), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* statePowder = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t5 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t5->Init = ([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)2051, __t6, [__t6]() -> void { __t6->InitPowder(); }); }())); return __t5; }());
    statePowder->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(850, static_cast<::System::Delegate<void(double)>*>(nullptr), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(96), false);
            return;
        }), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateFlying = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t8 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t7 = this; return ::System::Delegate<void()>::Method((intptr_t)2052, __t7, [__t7]() -> void { __t7->UpdateFlying(); }); }())); (__t8->Init = ([&]() { auto __t9 = this; return ::System::Delegate<void()>::Method((intptr_t)2050, __t9, [__t9]() -> void { __t9->InitIdle(); }); }())); return __t8; }());
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->States->Add(__S(96), stateIdle);
    this->_aiComponent->States->Add(__S(83), statePowder);
    this->_aiComponent->States->Add(__S(885), stateFlying);
    this->_aiComponent->ChangeState((this->_flyingMode ? __S(885) : __S(96)), false);
    if (((!::System::String::IsNullOrEmpty(this->_dialogId)) && (!this->_flyingMode)))
    {
        this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::InteractComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::InteractComponent>())->__ctor(this->_body->BodyBox, ([&]() { auto __t10 = this; return ::System::Delegate<bool()>::Method((intptr_t)2053, __t10, [__t10]() -> bool { return __t10->Interact(); }); }()))));
    }
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyCollisionComponent>())->__ctor(this->_body, static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(278544))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent>())->__ctor(this->_body, sprite)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent>())->__ctor_KeyChangeTemplate(([&]() { auto __t11 = this; return ::System::Delegate<void()>::Method((intptr_t)2054, __t11, [__t11]() -> void { __t11->OnKeyChange(); }); }()))));
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow>())->__ctor_Map_GameObject_i_s(map, static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(924));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjChickenDude::InitIdle() -> void {
    this->_animator->Play_s(::System::String::Concat(__S(1041), ::System::ToStr(this->_powderDir)));
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjChickenDude::InitPowder() -> void {
    if ((::ProjectZ::Game1::RandomNumber->Next(0, 3) == 0))
    {
        (this->_powderDir = (-this->_powderDir));
    }
    this->_animator->Play_s(::System::String::Concat(__S(2565), ::System::ToStr(this->_powderDir)));
    ::Microsoft::Xna::Framework::Vector2 spawnPosition = ::Microsoft::Xna::Framework::Vector2((this->EntityPosition->get_X() + static_cast<float>((this->_powderDir * 10))), this->EntityPosition->get_Y());
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjPowder>())->__ctor(this->Map, (spawnPosition).X, (spawnPosition).Y, 0.0f, false)));
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjChickenDude::StartFlying(int32_t posX, int32_t posY) -> void {
    (this->_flyingMode = true);
    this->_animator->Play_s(__S(2566));
    (this->_objChicken = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_s_s_b(this->_map, posX, posY, ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(2567), __S(246), false));
    (this->_objChicken->Animator->SpeedMultiplier = 2.0f);
    this->_map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_objChicken));
    (this->EntityPosition->Z = 16.0f);
    this->EntityPosition->AddPositionListener(::System::TypeOf<::ProjectZ::InGame::GameObjects::NPCs::ObjChickenDude>(), ([&]() { auto __t1 = this; return ::System::Delegate<void(::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition*)>::Method((intptr_t)2055, __t1, [__t1](::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition* __a0) -> void { __t1->UpdateChickenPosition(__a0); }); }()));
    this->UpdateChickenPosition(this->EntityPosition);
    this->NewDirection();
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjChickenDude::NewDirection() -> void {
    float radDirection = (((static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(0, 100)) / 100.0f) * 3.1415927f) * 2.0f);
    (this->_direction = ::Microsoft::Xna::Framework::Vector2(::System::MathF::Sin(radDirection), ::System::MathF::Cos(radDirection)));
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjChickenDude::StartMoving() -> void {
    if (::ProjectZ::Game1::GameManager->InGameOverlay->TextboxOverlay->IsOpen)
    {
        return;
    }
    ((this->_body->Velocity).X = ((this->_direction).X * 0.65f));
    ((this->_body->Velocity).Y = ((this->_direction).Y * 0.65f));
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjChickenDude::UpdateChickenPosition(::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition* newPosition) -> void {
    this->_objChicken->EntityPosition->Set_Vector3(::Microsoft::Xna::Framework::Vector3(newPosition->get_X(), newPosition->get_Y(), (newPosition->Z + 16.0f)));
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjChickenDude::UpdateFlying() -> void {
    this->DialogTriggerUpdate();
    (this->_flyCounter -= static_cast<double>(::ProjectZ::Game1::DeltaTime));
    double _hoverCounter = ::System::fmod_(((this->_flyCounter + static_cast<double>(this->_flyTime)) - static_cast<double>((this->_flyTime / 4))), static_cast<double>(this->_flyTime));
    if (((this->_direction).X != 0.0f))
    {
        (this->_aniDirection = (((this->_direction).X < 0.0f) ? -1 : 1));
    }
    if (((static_cast<double>((this->_flyTime / 4)) < _hoverCounter) && (_hoverCounter < static_cast<double>((this->_flyTime - (this->_flyTime / 4))))))
    {
        this->_animator->Play_s(::System::String::Concat(__S(2568), ::System::ToStr(this->_aniDirection)));
    }
    else
    {
        this->_animator->Play_s(::System::String::Concat(__S(2569), ::System::ToStr(this->_aniDirection)));
    }
    this->_objChicken->Animator->Play_s(::System::String::Concat(__S(1132), ::System::ToStr(((this->_aniDirection == -1) ? 0 : 2))));
    (this->EntityPosition->Z = (13.0f + (1.5f + (::System::MathF::Sin((((static_cast<float>(_hoverCounter) / static_cast<float>(this->_flyTime)) * 3.1415927f) * 2.0f)) * 1.5f))));
    if ((this->_flyCounter < 0.0))
    {
        (this->_flyCounter += static_cast<double>(this->_flyTime));
        if ((::ProjectZ::Game1::RandomNumber->Next(0, 4) == 0))
        {
            this->NewDirection();
        }
        this->StartMoving();
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjChickenDude::DialogTriggerUpdate() -> void {
    if (::ProjectZ::Game1::GameManager->InGameOverlay->TextboxOverlay->IsOpen)
    {
        return;
    }
    if ((this->_dialogCounter > 0.0))
    {
        (this->_dialogCounter -= static_cast<double>(::ProjectZ::Game1::DeltaTime));
    }
    else
    {
        ::Microsoft::Xna::Framework::Vector2 playerDirection = (this->EntityPosition->get_Position() - ::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position());
        if (((playerDirection).Length() < 24.0f))
        {
            ::ProjectZ::Game1::GameManager->StartDialogPath(this->_dialogId);
            (this->_dialogCounter = 3500.0);
            (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3::get_Zero());
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjChickenDude::OnMoveCollision(::ProjectZ::InGame::Things::Values_BodyCollision collision) -> void {
    if (((collision & ::ProjectZ::InGame::Things::Values_BodyCollision::Horizontal) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)))
    {
        ((this->_body->Velocity).X = (-(this->_body->Velocity).X));
        ((this->_direction).X = (-(this->_direction).X));
    }
    if (((collision & ::ProjectZ::InGame::Things::Values_BodyCollision::Vertical) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)))
    {
        ((this->_body->Velocity).Y = (-(this->_body->Velocity).Y));
        ((this->_direction).Y = (-(this->_direction).Y));
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjChickenDude::Interact() -> bool {
    ::ProjectZ::Game1::GameManager->StartDialogPath(this->_dialogId);
    return true;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjChickenDude::OnKeyChange() -> void {
    ::System::String* borrowRooster = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(__S(2570));
    if (::System::String::op_Equality(borrowRooster, __S(7)))
    {
        this->StartFlying(static_cast<int32_t>(this->EntityPosition->get_X()), static_cast<int32_t>(this->EntityPosition->get_Y()));
        this->_aiComponent->ChangeState((this->_flyingMode ? __S(885) : __S(96)), false);
        this->RemoveComponent(::ProjectZ::InGame::GameObjects::Base::Components::InteractComponent::Index);
    }
    else
    {
        if (::System::String::op_Equality(borrowRooster, __S(73)))
        {
            this->_aiComponent->ChangeState(__S(96), false);
            this->_animator->Play_s(__S(96));
            this->_map->Objects->RemoveObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_objChicken));
            (this->EntityPosition->Z = 0.0f);
            this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::InteractComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::InteractComponent>())->__ctor(this->_body->BodyBox, ([&]() { auto __t1 = this; return ::System::Delegate<bool()>::Method((intptr_t)2053, __t1, [__t1]() -> bool { return __t1->Interact(); }); }()))));
        }
    }
}

// ---- ObjPainter.cs
auto ::ProjectZ::InGame::GameObjects::NPCs::ObjPainter::__ctor_0() -> ::ProjectZ::InGame::GameObjects::NPCs::ObjPainter* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(2192));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjPainter::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::NPCs::ObjPainter* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-12, -24, 24, 24));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(2737), false));
    this->_animator->Play_s(__S(96));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition);
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, sprite, ::Microsoft::Xna::Framework::Vector2::get_Zero());
    ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* body = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -9, -13, 18, 12, 8);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyCollisionComponent>())->__ctor(body, static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(262145))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::InteractComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::InteractComponent>())->__ctor((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, -9.0f, -5.0f, 18.0f, 5.0f, 8.0f), ([&]() { auto __t1 = this; return ::System::Delegate<bool()>::Method((intptr_t)2218, __t1, [__t1]() -> bool { return __t1->Interact(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t2 = this; return ::System::Delegate<void()>::Method((intptr_t)2219, __t2, [__t2]() -> void { __t2->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(body, sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent>())->__ctor(body, sprite)));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjPainter::Update() -> void {
    if ((!::ProjectZ::Game1::GameManager->InGameOverlay->TextboxOverlay->IsOpen))
    {
        this->_animator->Play_s(__S(96));
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjPainter::Interact() -> bool {
    if ((this->EntityPosition->get_X() < ::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->get_X()))
    {
        this->_animator->Play_s(__S(2738));
    }
    else
    {
        this->_animator->Play_s(__S(2739));
    }
    ::ProjectZ::Game1::GameManager->StartDialogPath(__S(2740));
    return true;
}

// ---- ObjShopKeeper.cs
auto ::ProjectZ::InGame::GameObjects::NPCs::ObjShopkeeper::__ctor_0() -> ::ProjectZ::InGame::GameObjects::NPCs::ObjShopkeeper* {
    this->_thunderTop = ::Microsoft::Xna::Framework::Rectangle(444, 118, 14, 16);
    this->_thunderBottom = ::Microsoft::Xna::Framework::Rectangle(476, 107, 32, 32);
    this->_lastDirection = -1;
    this->_isPunishing = true;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(2182));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjShopkeeper::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::NPCs::ObjShopkeeper* {
    this->_thunderTop = ::Microsoft::Xna::Framework::Rectangle(444, 118, 14, 16);
    this->_thunderBottom = ::Microsoft::Xna::Framework::Rectangle(476, 107, 32, 32);
    this->_lastDirection = -1;
    this->_isPunishing = true;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -16, 16, 16));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(2769), false));
    (this->_punishMode = ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(__S(1644)), __S(73)));
    if (this->_punishMode)
    {
        (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(((posX + 8) - 39)), static_cast<float>(((posY + 16) - 32)), 0.0f));
        this->_animator->Play_s(__S(1225));
    }
    else
    {
        this->_animator->Play_s(__S(246));
    }
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition);
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, sprite, ::Microsoft::Xna::Framework::Vector2(-8.0f, -16.0f));
    (this->_body = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -7, -10, 14, 10, 8));
    (this->_bodyDrawComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, sprite, 1));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* interactionBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, -7.0f, -14.0f, 14.0f, 14.0f, 8.0f);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent>())->__ctor_KeyChangeTemplate(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)2238, __t1, [__t1]() -> void { __t1->OnKeyChange(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyCollisionComponent>())->__ctor(this->_body, static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(262145))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::InteractComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::InteractComponent>())->__ctor(interactionBox, ([&]() { auto __t2 = this; return ::System::Delegate<bool()>::Method((intptr_t)2239, __t2, [__t2]() -> bool { return __t2->OnInteract(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t3 = this; return ::System::Delegate<void()>::Method((intptr_t)2240, __t3, [__t3]() -> void { __t3->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent>())->__ctor_DrawTemplate_i_CPosition(([&]() { auto __t4 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)2241, __t4, [__t4](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t4->Draw(__a0); }); }()), ::ProjectZ::InGame::Things::Values::LayerPlayer, this->EntityPosition)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowCSpriteComponent>())->__ctor(sprite)));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjShopkeeper::Init() -> void {
    if (this->_punishMode)
    {
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(__S(2770), __S(73));
        (::ProjectZ::InGame::Map::MapManager::ObjLink->NextMapPositionEnd = ::System::Nullable<::Microsoft::Xna::Framework::Vector2>((::Microsoft::Xna::Framework::Vector2)(::Microsoft::Xna::Framework::Vector2(((::ProjectZ::InGame::Map::MapManager::ObjLink->NextMapPositionEnd).get_Value()).X, (((::ProjectZ::InGame::Map::MapManager::ObjLink->NextMapPositionEnd).get_Value()).Y - 5.0f)))));
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjShopkeeper::Update() -> void {
    if ((!this->_punishMode))
    {
        this->UpdateNormal();
    }
    else
    {
        this->UpdatePunishMode();
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjShopkeeper::UpdateNormal() -> void {
    ::Microsoft::Xna::Framework::Vector2 playerDistance = ::Microsoft::Xna::Framework::Vector2((::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->get_X() - this->EntityPosition->get_X()), (::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->get_Y() - (this->EntityPosition->get_Y() - 4.0f)));
    int32_t dir = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::GetDirection(playerDistance, 3.926991f);
    if ((this->_lastDirection != dir))
    {
        (this->_directionChange -= ::ProjectZ::Game1::DeltaTime);
        if ((this->_directionChange <= 0.0f))
        {
            if ((::ProjectZ::Game1::GameManager->SwordLevel == 0))
            {
                (this->_directionChange = 0.0f);
            }
            else
            {
                (this->_directionChange = static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(0, 2500)));
            }
            this->_animator->Play_s(::System::String::Concat(__S(1132), ::System::ToStr(dir)));
            (this->_lastDirection = dir);
        }
    }
    bool blockPath = (this->_isHoldingItem && ((this->_lastDirection == 0) || (this->_lastDirection == 3)));
    ::ProjectZ::Game1::GameManager->SaveManager->SetString(__S(2771), (blockPath ? __S(73) : __S(7)));
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjShopkeeper::UpdatePunishMode() -> void {
    if (::ProjectZ::Game1::GameManager->InGameOverlay->TextboxOverlay->IsOpen)
    {
        return;
    }
    (::ProjectZ::Game1::GameManager->InGameOverlay->DisableInventoryToggle = true);
    if (this->_showThunder)
    {
        (this->_punishCount += ::ProjectZ::Game1::DeltaTime);
        (::ProjectZ::Game1::GameManager->UseShockEffect = (::System::fmod_(this->_punishCount, 200.0f) < 100.0f));
        if ((!this->_soundEffect))
        {
            (this->_soundEffect = true);
            ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(2531), true, 1.0f, 0.0f, false, 0.0f);
        }
    }
    if ((this->_punishCount > 50.0f))
    {
        (this->_punishTimer += ::ProjectZ::Game1::DeltaTime);
        if ((this->_punishTimer >= 50.0f))
        {
            (this->_punishTimer = 0.0f);
            (::ProjectZ::Game1::GameManager->CurrentHealth -= 1);
        }
    }
    if (((!this->_punishDialog) && (!::ProjectZ::InGame::Map::MapManager::ObjLink->IsTransitioning)))
    {
        ::ProjectZ::Game1::GameManager->StartDialogPath(__S(2772));
        (this->_punishDialog = true);
        (this->_showThunder = true);
    }
    if (((this->_punishCount >= 3500.0f) && this->_isPunishing))
    {
        (this->_isPunishing = false);
        (this->_showThunder = false);
        (::ProjectZ::Game1::GameManager->UseShockEffect = false);
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(__S(2770), __S(7));
        ::ProjectZ::Game1::GameManager->SaveManager->DisableHistory();
        ::System::cast<::ProjectZ::InGame::GameSystems::GameOverSystem>(::ProjectZ::Game1::GameManager->GameSystems->get_Item(::System::TypeOf<::ProjectZ::InGame::GameSystems::GameOverSystem>()))->StartDeath();
    }
    if ((::ProjectZ::InGame::Map::MapManager::ObjLink->IsTransitioning || this->_showThunder))
    {
        (::ProjectZ::InGame::Map::MapManager::ObjLink->UpdatePlayer = false);
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjShopkeeper::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    this->_bodyDrawComponent->Draw->Invoke(spriteBatch);
    if ((!this->_showThunder))
    {
        return;
    }
    int32_t offsetY = -5;
    bool animationOffset = (::System::fmod_(this->_punishCount, 133.0f) < 66.0f);
    if ((this->_punishCount > 0.0f))
    {
        spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprNpCs, ::Microsoft::Xna::Framework::Vector2((this->EntityPosition->get_X() - 8.0f), (this->EntityPosition->get_Y() + static_cast<float>(offsetY))), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(::Microsoft::Xna::Framework::Rectangle(((this->_thunderTop).X + (animationOffset ? ((this->_thunderTop).Width + 1) : 0)), (this->_thunderTop).Y, (this->_thunderTop).Width, (this->_thunderTop).Height))), ::Microsoft::Xna::Framework::Color::get_White());
    }
    if ((this->_punishCount > 66.0f))
    {
        spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprNpCs, ::Microsoft::Xna::Framework::Vector2((this->EntityPosition->get_X() - 8.0f), ((this->EntityPosition->get_Y() + static_cast<float>(offsetY)) + 16.0f)), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(::Microsoft::Xna::Framework::Rectangle(((this->_thunderTop).X + (animationOffset ? ((this->_thunderTop).Width + 1) : 0)), (this->_thunderTop).Y, (this->_thunderTop).Width, (this->_thunderTop).Height))), ::Microsoft::Xna::Framework::Color::get_White());
    }
    if ((this->_punishCount > 133.0f))
    {
        spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprNpCs, ::Microsoft::Xna::Framework::Vector2((this->EntityPosition->get_X() - 17.0f), ((this->EntityPosition->get_Y() + static_cast<float>(offsetY)) + 32.0f)), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(::Microsoft::Xna::Framework::Rectangle(((this->_thunderBottom).X + (animationOffset ? ((this->_thunderBottom).Width + 1) : 0)), (this->_thunderBottom).Y, (this->_thunderBottom).Width, (this->_thunderBottom).Height))), ::Microsoft::Xna::Framework::Color::get_White());
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjShopkeeper::OnKeyChange() -> void {
    ::System::String* value = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(__S(1645));
    (this->_isHoldingItem = ::System::String::op_Equality(value, __S(73)));
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjShopkeeper::OnInteract() -> bool {
    ::ProjectZ::Game1::GameManager->StartDialogPath(__S(2182));
    return true;
}

// ---- ObjBushRespawner.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjBushRespawner::__ctor(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* spawnItem, ::System::String* spriteId, bool hasCollider, bool drawShadow, bool setGrassField, int32_t drawLayer, ::System::String* pickupKey) -> ::ProjectZ::InGame::GameObjects::Things::ObjBushRespawner* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(0, 0, 16, 16));
    (this->_spawnItem = spawnItem);
    (this->_spriteId = spriteId);
    (this->_hasCollider = hasCollider);
    (this->_drawShadow = drawShadow);
    (this->_setGrassField = setGrassField);
    (this->_drawLayer = drawLayer);
    (this->_pickupKey = pickupKey);
    (this->_objectField = this->Map->GetField_Vector2(::Microsoft::Xna::Framework::Vector2(static_cast<float>((posX + 8)), static_cast<float>((posY + 8)))));
    (this->_lastFieldTime = this->Map->GetUpdateState_Vector2(this->EntityPosition->get_Position()));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1466, __t1, [__t1]() -> void { __t1->Update(); }); }()))));
    this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjBushRespawner::Update() -> void {
    if (::ProjectZ::InGame::Map::Camera::get_ClassicMode())
    {
        if (::ProjectZ::InGame::Map::MapManager::ObjLink->FieldTransition(this->_objectField))
        {
            this->SpawnObject();
        }
    }
    else
    {
        int32_t updateState = this->Map->GetUpdateState_Vector2(this->EntityPosition->get_Position());
        if ((this->_lastFieldTime < updateState))
        {
            this->SpawnObject();
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjBushRespawner::SpawnObject() -> void {
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjBush>())->__ctor(this->Map, static_cast<int32_t>(this->EntityPosition->get_X()), static_cast<int32_t>(this->EntityPosition->get_Y()), this->_spawnItem, this->_spriteId, this->_hasCollider, this->_drawShadow, this->_setGrassField, this->_drawLayer, this->_pickupKey)));
}

// ---- ObjCactus.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjCactus::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Things::ObjCactus* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1447));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjCactus::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Things::ObjCactus* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -16, 16, 16));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_s_CPosition(__S(1447), this->EntityPosition);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* pushableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_f_f_f_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f, 16.0f, 16.0f, 8.0f);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_f_f_f_f_f_f(static_cast<float>((posX + 2)), static_cast<float>((posY + 2)), 0.0f, 12.0f, 14.0f, 8.0f);
    (this->_collisionBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_f_f_f_f_f_f(static_cast<float>((posX + 3)), static_cast<float>((posY + 3)), 0.0f, 10.0f, 12.0f, 32.0f));
    (this->_collisionBoxBlocking = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_f_f_f_f_f_f(static_cast<float>(posX), static_cast<float>((posY + 1)), 0.0f, 16.0f, 15.0f, 32.0f));
    map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjCollider>())->__ctor_Map_i_i_b_i_Rectangle_CollisionTypes_i(map, posX, posY, false, 32, ::Microsoft::Xna::Framework::Rectangle(3, 3, 10, 12), ::ProjectZ::InGame::Things::Values_CollisionTypes::Normal, -1)));
    ([&]() { auto __t1 = ::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index; auto __t2 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->collisionComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BoxCollisionComponent>())->__ctor(this->_collisionBox, ::ProjectZ::InGame::Things::Values_CollisionTypes::Normal))); this->AddComponent(__t1, __t2); }());
    ([&]() { auto __t3 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t4 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent* { auto __t5 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageBox, ::ProjectZ::InGame::Things::HitType::Enemy, 2); (__t5->PushMultiplier = 0.85f); (__t5->DashPushMultiplier = 2.3f); (__t5->SingleAxisPush = true); (__t5->OnDamagedPlayer = ([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)1474, __t6, [__t6]() -> void { __t6->OnDamagedPlayer(); }); }())); (__t5->OverrideCooldown = static_cast<double>((::ProjectZ::InGame::GameObjects::ObjLink::CooldownTime / 2))); return __t5; }())); this->AddComponent(__t3, __t4); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent>())->__ctor(sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowCSpriteComponent>())->__ctor(sprite)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t7 = this; return ::System::Delegate<void()>::Method((intptr_t)1475, __t7, [__t7]() -> void { __t7->Update(); }); }()))));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjCactus::Update() -> void {
    ::ProjectZ::InGame::GameObjects::ObjLink* Link = ::ProjectZ::InGame::Map::MapManager::ObjLink;
    (this->collisionComponent->CollisionBox = ((Link->IsBlockingState() || (Link->get_BootsRunning() && Link->CarryShield)) ? this->_collisionBoxBlocking : this->_collisionBox));
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjCactus::OnDamagedPlayer() -> void {
    ::ProjectZ::InGame::GameObjects::ObjLink* Link = ::ProjectZ::InGame::Map::MapManager::ObjLink;
    float height = (Link->get_BootsRunning() ? 1.25f : 1.0f);
    (Link->get_Body()->Velocity = ::Microsoft::Xna::Framework::Vector3((Link->get_Body()->Velocity).X, (Link->get_Body()->Velocity).Y, height));
}

// ---- ObjColorShift.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjColorShift::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Things::ObjColorShift* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1494));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjColorShift::__ctor_Map_i_i_i_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, int32_t colorDirection, int32_t width, int32_t height) -> ::ProjectZ::InGame::GameObjects::Things::ObjColorShift* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->_collisionRectangle = ::Microsoft::Xna::Framework::Rectangle(posX, posY, width, height));
    (this->_colorDirection = colorDirection);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::ObjectCollisionComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::ObjectCollisionComponent>())->__ctor_Rectangle_ObjectCollisionTemplate(this->_collisionRectangle, ([&]() { auto __t1 = this; return ::System::Delegate<void(::ProjectZ::InGame::GameObjects::Base::GameObject*)>::Method((intptr_t)1500, __t1, [__t1](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0) -> void { __t1->OnCollision(__a0); }); }()))));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjColorShift::OnCollision(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject) -> void {
    if ((this->_colorDirection == 1))
    {
        (::ProjectZ::Game1::GameManager->ForestColorState = (1.0f - ((::ProjectZ::InGame::Map::MapManager::ObjLink->get_PosX() - static_cast<float>((this->_collisionRectangle).X)) / static_cast<float>((this->_collisionRectangle).Width))));
    }
    else
    {
        if ((this->_colorDirection == 2))
        {
            (::ProjectZ::Game1::GameManager->ForestColorState = (1.0f - ((::ProjectZ::InGame::Map::MapManager::ObjLink->get_PosY() - static_cast<float>((this->_collisionRectangle).Y)) / static_cast<float>((this->_collisionRectangle).Height))));
        }
        else
        {
            if ((this->_colorDirection == 3))
            {
                (::ProjectZ::Game1::GameManager->ForestColorState = ((::ProjectZ::InGame::Map::MapManager::ObjLink->get_PosY() - static_cast<float>((this->_collisionRectangle).Y)) / static_cast<float>((this->_collisionRectangle).Height)));
            }
            else
            {
                (::ProjectZ::Game1::GameManager->ForestColorState = (::Microsoft::Xna::Framework::MathHelper::Clamp(::ProjectZ::Game1::GameManager->ForestColorState, 0.0f, 1.0f) * 0.55f));
            }
        }
    }
}

// ---- ObjDestroyableStone.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjDestroyableStone::__ctor(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::Microsoft::Xna::Framework::Rectangle sourceRectangle, ::System::String* saveKey) -> ::ProjectZ::InGame::GameObjects::Things::ObjDestroyableStone* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EditorIconSource = sourceRectangle);
    (this->SprEditorImage = ::ProjectZ::InGame::Graphics::Resources::get_SprObjects());
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(0, 0, (sourceRectangle).Width, (sourceRectangle).Height));
    if ((!::System::String::op_Equality(saveKey, static_cast<::System::String*>(nullptr)) && ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(saveKey), __S(73))))
    {
        (this->IsDead = true);
        return this;
    }
    (this->_saveKey = saveKey);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* rectangle = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_f_f_f_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f, static_cast<float>((sourceRectangle).Width), static_cast<float>((sourceRectangle).Height), 16.0f);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_Texture2D_CPosition_Rectangle_Vector2(::ProjectZ::InGame::Graphics::Resources::get_SprObjects(), this->EntityPosition, this->EditorIconSource, ::Microsoft::Xna::Framework::Vector2(0.0f, 0.0f));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BoxCollisionComponent>())->__ctor(rectangle, ::ProjectZ::InGame::Things::Values_CollisionTypes::Normal)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(rectangle, ([&]() { auto __t1 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)1507, __t1, [__t1](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t1->OnHit(__a0, __a1, __a2, __a3, __a4); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent>())->__ctor(sprite, ::ProjectZ::InGame::Things::Values::LayerBottom)));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjDestroyableStone::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if ((hitType == ::ProjectZ::InGame::Things::HitType::Bomb))
    {
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1343), true, 1.0f, 0.0f, false, 0.0f);
        this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
        if ((!::System::String::IsNullOrEmpty(this->_saveKey)))
        {
            ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_saveKey, __S(73));
        }
        {
            int32_t y = 0;
            for (; (y < 2); (y++))
            {
                {
                    int32_t x = 0;
                    for (; (x < 2); (x++))
                    {
                        float upVec = 1.5f;
                        float spread = 200.0f;
                        ::Microsoft::Xna::Framework::Vector3 vector0 = (((::Microsoft::Xna::Framework::Vector3(-1.0f, -1.0f, 0.0f) * static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(50, 150))) / 200.0f) + ::Microsoft::Xna::Framework::Vector3(0.0f, 0.0f, 1.5f));
                        ::Microsoft::Xna::Framework::Vector3 vector1 = (((::Microsoft::Xna::Framework::Vector3(-1.0f, 0.0f, 0.0f) * static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(50, 150))) / 200.0f) + ::Microsoft::Xna::Framework::Vector3(0.0f, 0.0f, 1.5f));
                        ::Microsoft::Xna::Framework::Vector3 vector2 = (((::Microsoft::Xna::Framework::Vector3(1.0f, -1.0f, 0.0f) * static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(50, 150))) / 200.0f) + ::Microsoft::Xna::Framework::Vector3(0.0f, 0.0f, 1.5f));
                        ::Microsoft::Xna::Framework::Vector3 vector3 = (((::Microsoft::Xna::Framework::Vector3(1.0f, 0.0f, 0.0f) * static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(50, 150))) / 200.0f) + ::Microsoft::Xna::Framework::Vector3(0.0f, 0.0f, 1.5f));
                        ::ProjectZ::InGame::GameObjects::Things::ObjSmallStone* stone0 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSmallStone>())->__ctor(this->Map, ((static_cast<int32_t>(this->EntityPosition->get_X()) + 4) + (x * 16)), ((static_cast<int32_t>(this->EntityPosition->get_Y()) + 4) + (y * 16)), static_cast<int32_t>(this->EntityPosition->Z), vector0, false, 0);
                        ::ProjectZ::InGame::GameObjects::Things::ObjSmallStone* stone1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSmallStone>())->__ctor(this->Map, ((static_cast<int32_t>(this->EntityPosition->get_X()) + 4) + (x * 16)), ((static_cast<int32_t>(this->EntityPosition->get_Y()) + 12) + (y * 16)), static_cast<int32_t>(this->EntityPosition->Z), vector1, false, 0);
                        ::ProjectZ::InGame::GameObjects::Things::ObjSmallStone* stone2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSmallStone>())->__ctor(this->Map, ((static_cast<int32_t>(this->EntityPosition->get_X()) + 12) + (x * 16)), ((static_cast<int32_t>(this->EntityPosition->get_Y()) + 4) + (y * 16)), static_cast<int32_t>(this->EntityPosition->Z), vector2, false, 0);
                        ::ProjectZ::InGame::GameObjects::Things::ObjSmallStone* stone3 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSmallStone>())->__ctor(this->Map, ((static_cast<int32_t>(this->EntityPosition->get_X()) + 12) + (x * 16)), ((static_cast<int32_t>(this->EntityPosition->get_Y()) + 12) + (y * 16)), static_cast<int32_t>(this->EntityPosition->Z), vector3, false, 0);
                        this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(stone0));
                        this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(stone1));
                        this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(stone2));
                        this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(stone3));
                    }
                }
            }
        }
        return ::ProjectZ::InGame::Things::Values_HitCollision::Blocking;
    }
    return ::ProjectZ::InGame::Things::Values_HitCollision::None;
}

// ---- ObjIslandBackground.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjIslandBackground::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Things::ObjIslandBackground* {
    this->cloudSourceRectangles = ::System::Array<::Microsoft::Xna::Framework::Rectangle>::New(3);
    this->_colorSky = ::Microsoft::Xna::Framework::Color(65, 90, 255);
    this->_colorOceanBright = ::Microsoft::Xna::Framework::Color(66, 89, 255);
    this->_topWaveSpeed = 250;
    this->sky_color_red = 65;
    this->sky_color_grn = 90;
    this->sky_color_blu = 255;
    this->ocean_color_red = 66;
    this->ocean_color_grn = 89;
    this->ocean_color_blu = 255;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1550));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjIslandBackground::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Things::ObjIslandBackground* {
    this->cloudSourceRectangles = ::System::Array<::Microsoft::Xna::Framework::Rectangle>::New(3);
    this->_colorSky = ::Microsoft::Xna::Framework::Color(65, 90, 255);
    this->_colorOceanBright = ::Microsoft::Xna::Framework::Color(66, 89, 255);
    this->_topWaveSpeed = 250;
    this->sky_color_red = 65;
    this->sky_color_grn = 90;
    this->sky_color_blu = 255;
    this->ocean_color_red = 66;
    this->ocean_color_grn = 89;
    this->ocean_color_blu = 255;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    ::System::String* modFile = ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::get_PathLAHDMods(), __S(1551));
    ::ProjectZ::InGame::Things::ModFile::Parse(modFile, static_cast<::System::Object*>(this));
    (this->_colorSky = ::Microsoft::Xna::Framework::Color(this->sky_color_red, this->sky_color_grn, this->sky_color_blu));
    (this->_colorOceanBright = ::Microsoft::Xna::Framework::Color(this->ocean_color_red, this->ocean_color_grn, this->ocean_color_blu));
    (this->_waveSource = ::ProjectZ::InGame::Graphics::Resources::SourceRectangle(__S(1550)));
    ((this->_waveSource).Width = 16);
    (this->_topWaveSource = ::ProjectZ::InGame::Graphics::Resources::SourceRectangle(__S(1552)));
    ((this->_topWaveSource).Width = 16);
    (this->cloudSourceRectangles->at(0) = ::ProjectZ::InGame::Graphics::Resources::SourceRectangle(__S(1553)));
    (this->cloudSourceRectangles->at(1) = ::ProjectZ::InGame::Graphics::Resources::SourceRectangle(__S(1554)));
    (this->cloudSourceRectangles->at(2) = ::ProjectZ::InGame::Graphics::Resources::SourceRectangle(__S(1555)));
    (this->_clouds = ::System::Array<::ProjectZ::InGame::GameObjects::Things::ObjIslandBackground_Cloud*>::New(50));
    (this->_oceanGradient = ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(1556)));
    int32_t positionX = -1300;
    {
        int32_t i = 0;
        for (; (i < this->_clouds->get_Length()); (i++))
        {
            int32_t index_ = ::ProjectZ::Game1::RandomNumber->Next(0, this->cloudSourceRectangles->get_Length());
            (this->_clouds->at(i) = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjIslandBackground_Cloud>())->__ctor(index_, ::Microsoft::Xna::Framework::Vector2(static_cast<float>(positionX), static_cast<float>((32 - (this->cloudSourceRectangles->at(index_)).Height)))));
            (positionX += ((this->cloudSourceRectangles->at(index_)).Width + (::ProjectZ::Game1::RandomNumber->Next(1, 7) * 16)));
        }
    }
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1546, __t1, [__t1]() -> void { __t1->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent>())->__ctor_DrawTemplate_i_CPosition(([&]() { auto __t2 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)1547, __t2, [__t2](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t2->Draw(__a0); }); }()), ::ProjectZ::InGame::Things::Values::LayerBackground, (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f))));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjIslandBackground::Update() -> void {
    (this->_topWaveFrame = ((static_cast<int32_t>(::ProjectZ::Game1::TotalGameTime) % (4 * this->_topWaveSpeed)) / this->_topWaveSpeed));
    for (::ProjectZ::InGame::GameObjects::Things::ObjIslandBackground_Cloud* cloud : ::System::iter(*(this->_clouds)))
    {
        double cloudSpeed = ((((::System::Math::Sin(static_cast<double>(((cloud->Position).X / 100.0f))) * 0.125) + 1.0) * 0.015) * static_cast<double>(::ProjectZ::Game1::TimeMultiplier));
        ((cloud->Position).X -= static_cast<float>(cloudSpeed));
        if (((cloud->Position).X < -1300.0f))
        {
            float rightPosition = 0.0f;
            for (::ProjectZ::InGame::GameObjects::Things::ObjIslandBackground_Cloud* cloud1 : ::System::iter(*(this->_clouds)))
            {
                if (((cloud1->Position).X > rightPosition))
                {
                    (rightPosition = ((cloud1->Position).X + static_cast<float>((this->cloudSourceRectangles->at(cloud1->Index)).Width)));
                }
            }
            ((cloud->Position).X = (rightPosition + static_cast<float>((::ProjectZ::Game1::RandomNumber->Next(1, 7) * 16))));
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjIslandBackground::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    if ((::ProjectZ::InGame::Map::MapManager::Camera->Scale <= 0.0f))
    {
        return;
    }
    ::Microsoft::Xna::Framework::Rectangle cameraRectangle = ::ProjectZ::InGame::Map::MapManager::Camera->GetCameraRectangle();
    int32_t left = (static_cast<int32_t>((static_cast<float>(((cameraRectangle).X / (this->_waveSource).Width)) / ::ProjectZ::InGame::Map::MapManager::Camera->Scale)) - 1);
    int32_t right = (static_cast<int32_t>((static_cast<float>(((cameraRectangle).get_Right() / (this->_waveSource).Width)) / ::ProjectZ::InGame::Map::MapManager::Camera->Scale)) + 1);
    int32_t top = static_cast<int32_t>((static_cast<float>(((cameraRectangle).Y / (this->_waveSource).Height)) / ::ProjectZ::InGame::Map::MapManager::Camera->Scale));
    int32_t bottom = (static_cast<int32_t>((static_cast<float>(((cameraRectangle).get_Bottom() / (this->_waveSource).Height)) / ::ProjectZ::InGame::Map::MapManager::Camera->Scale)) + 1);
    if (((cameraRectangle).X < 0))
    {
        (left--);
        (right++);
    }
    if (((cameraRectangle).Y < 0))
    {
        (top--);
        (bottom++);
    }
    if (((top <= 2) && (bottom > 2)))
    {
        {
            int32_t x = left;
            for (; (x < (right + 1)); (x++))
            {
                spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::get_SprObjects(), ::Microsoft::Xna::Framework::Rectangle((x * (this->_topWaveSource).Width), (2 * (this->_topWaveSource).Height), (this->_topWaveSource).Width, (this->_topWaveSource).Height), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(::Microsoft::Xna::Framework::Rectangle(((this->_topWaveSource).X + ((this->_topWaveSource).Width * this->_topWaveFrame)), (this->_topWaveSource).Y, (this->_topWaveSource).Width, (this->_topWaveSource).Height))), ::Microsoft::Xna::Framework::Color::get_White());
            }
        }
    }
    spriteBatch->End();
    ::ProjectZ::InGame::Map::ObjectManager::SpriteBatchBeginAnisotropic(spriteBatch, static_cast<::Microsoft::Xna::Framework::Graphics::Effect*>(nullptr));
    if (((top <= 10) && (bottom >= 4)))
    {
        this->DrawGradient(spriteBatch, left, right, 3, 11);
    }
    if ((left < 1))
    {
        this->DrawGradient(spriteBatch, left, 2, ::System::Math::Max(3, top), ::System::Math::Min(bottom, 123));
    }
    if ((right > 160))
    {
        this->DrawGradient(spriteBatch, 160, right, ::System::Math::Max(3, top), ::System::Math::Min(bottom, 123));
    }
    spriteBatch->End();
    ::ProjectZ::InGame::Map::ObjectManager::SpriteBatchBegin(spriteBatch, static_cast<::ProjectZ::InGame::Graphics::SpriteShader*>(nullptr));
    int32_t oceanBottomTop = ::System::Math::Max(123, top);
    int32_t oceanBottomBottom = ::System::Math::Max(123, bottom);
    spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprWhite, ::Microsoft::Xna::Framework::Rectangle((left * ::ProjectZ::InGame::Things::Values::TileSize), (oceanBottomTop * ::ProjectZ::InGame::Things::Values::TileSize), (((right - left) + 1) * ::ProjectZ::InGame::Things::Values::TileSize), (((oceanBottomBottom - oceanBottomTop) + 1) * ::ProjectZ::InGame::Things::Values::TileSize)), this->_colorOceanBright);
    if ((top < 2))
    {
        spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprWhite, ::Microsoft::Xna::Framework::Rectangle((left * 16), ((top - 1) * 16), (((right - left) + 1) * 16), (((-top) + 3) * 16)), this->_colorSky);
    }
    for (::ProjectZ::InGame::GameObjects::Things::ObjIslandBackground_Cloud* cloud : ::System::iter(*(this->_clouds)))
    {
        ::ProjectZ::InGame::Graphics::DrawHelper::DrawNormalized_SpriteBatch_Texture2D_Vector2_Rectangle_Color_f(spriteBatch, ::ProjectZ::InGame::Graphics::Resources::get_SprObjects(), cloud->Position, this->cloudSourceRectangles->at(cloud->Index), (::Microsoft::Xna::Framework::Color::get_White() * cloud->Transparency), 1.0f);
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjIslandBackground::DrawGradient(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch, int32_t left, int32_t right, int32_t top, int32_t bottom) -> void {
    ::Microsoft::Xna::Framework::Rectangle rect1 = ::Microsoft::Xna::Framework::Rectangle((left * ::ProjectZ::InGame::Things::Values::TileSize), (top * ::ProjectZ::InGame::Things::Values::TileSize), ((right - left) * ::ProjectZ::InGame::Things::Values::TileSize), ((bottom - top) * ::ProjectZ::InGame::Things::Values::TileSize));
    ::Microsoft::Xna::Framework::Rectangle rect2 = ::Microsoft::Xna::Framework::Rectangle((this->_oceanGradient->ScaledRectangle).X, ((this->_oceanGradient->ScaledRectangle).Y + static_cast<int32_t>((static_cast<float>((this->_oceanGradient->ScaledRectangle).Height) * (static_cast<float>((top + 0)) / 120.0f)))), (this->_oceanGradient->ScaledRectangle).Width, static_cast<int32_t>((static_cast<float>((this->_oceanGradient->ScaledRectangle).Height) * (static_cast<float>((bottom - (top + 3))) / 120.0f))));
    spriteBatch->Draw(this->_oceanGradient->Texture, rect1, ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(rect2)), ::Microsoft::Xna::Framework::Color::get_White());
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjIslandBackground_Cloud::__ctor(int32_t index_, ::Microsoft::Xna::Framework::Vector2 position) -> ::ProjectZ::InGame::GameObjects::Things::ObjIslandBackground_Cloud* {
    this->Transparency = 1.0f;
    (this->Index = index_);
    (this->Position = position);
    (this->LiveCounter = static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(5000, 50000)));
    return this;
}

// ---- ObjPainting.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjPainting::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Things::ObjPainting* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(213));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjPainting::__ctor_Map_i_i_s_s_Rectangle_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* signText, ::System::String* spriteId, ::Microsoft::Xna::Framework::Rectangle interactionRectangle, int32_t direction) -> ::ProjectZ::InGame::GameObjects::Things::ObjPainting* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->_signText = signText);
    (this->_direction = direction);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -16, 16, 16));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* interactBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_f_f_f_f_f_f(static_cast<float>((posX + (interactionRectangle).X)), static_cast<float>((posY + (interactionRectangle).Y)), 0.0f, static_cast<float>((interactionRectangle).Width), static_cast<float>((interactionRectangle).Height), 16.0f);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::InteractComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::InteractComponent>())->__ctor(interactBox, ([&]() { auto __t1 = this; return ::System::Delegate<bool()>::Method((intptr_t)1615, __t1, [__t1]() -> bool { return __t1->OnInteract(); }); }()))));
    if (::System::String::IsNullOrEmpty(spriteId))
    {
        return this;
    }
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BoxCollisionComponent>())->__ctor(interactBox, ::ProjectZ::InGame::Things::Values_CollisionTypes::Normal)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawSpriteComponent>())->__ctor_s_CPosition_i(spriteId, this->EntityPosition, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowSpriteComponent>())->__ctor_CSprite_s_CPosition_Nullablef_Nullablef(static_cast<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite*>(nullptr), spriteId, this->EntityPosition, ::System::Nullable<float>(), ::System::Nullable<float>())));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjPainting::OnInteract() -> bool {
    if (((this->_direction >= 0) && (::ProjectZ::InGame::Map::MapManager::ObjLink->Direction != this->_direction)))
    {
        return false;
    }
    ::ProjectZ::Game1::GameManager->StartDialogPath(__S(1609));
    return true;
}

// ---- ObjRollBandDungeon.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjRollBandDungeon::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Things::ObjRollBandDungeon* {
    this->_collidingObjects = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->_animationSpeed = 12.0f;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1627));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjRollBandDungeon::__ctor_Map_i_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, int32_t direction) -> ::ProjectZ::InGame::GameObjects::Things::ObjRollBandDungeon* {
    this->_collidingObjects = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->_animationSpeed = 12.0f;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->_sourceRectangle = ::ProjectZ::InGame::Graphics::Resources::SourceRectangle(__S(1627)));
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(0, 0, 16, 16));
    (this->_drawPosition = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((posX + 8)), static_cast<float>((posY + 8))));
    (this->_direction = static_cast<float>(((static_cast<double>(direction) * 3.141592653589793) / 2.0)));
    (this->_vecRollBand = ((::ProjectZ::InGame::GameObjects::Base::AnimationHelper::DirectionOffset->at(direction) * 1.0f) / 5.0f));
    int32_t marginX = (((direction == 0) || (direction == 2)) ? 0 : 3);
    int32_t marginY = (((direction == 0) || (direction == 2)) ? 3 : 0);
    (this->_collisionBox = ::ProjectZ::Base::Box(static_cast<float>((posX + marginX)), static_cast<float>((posY + marginY)), 0.0f, static_cast<float>((16 - (marginX * 2))), static_cast<float>((16 - (marginY * 2))), 8.0f));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1644, __t1, [__t1]() -> void { __t1->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent>())->__ctor_DrawTemplate_i_CPosition(([&]() { auto __t2 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)1645, __t2, [__t2](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t2->Draw(__a0); }); }()), ::ProjectZ::InGame::Things::Values::LayerBottom, this->EntityPosition)));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjRollBandDungeon::Update() -> void {
    (this->_animationCount = static_cast<float>((static_cast<int32_t>(((::ProjectZ::Game1::TotalGameTime / 1000.0) * static_cast<double>(this->_animationSpeed))) % 16)));
    this->_collidingObjects->Clear();
    this->Map->Objects->GetComponentList(this->_collidingObjects, static_cast<int32_t>((this->_collisionBox).get_Left()), static_cast<int32_t>((this->_collisionBox).get_Back()), static_cast<int32_t>((this->_collisionBox).Width), static_cast<int32_t>((this->_collisionBox).Height), ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Mask);
    for (::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject : ::System::iter(*(this->_collidingObjects)))
    {
        if ((dynamic_cast<::ProjectZ::InGame::GameObjects::Enemies::EnemyPairodd*>(gameObject) != nullptr))
        {
            continue;
        }
        if ((dynamic_cast<::ProjectZ::InGame::GameObjects::Enemies::EnemyKeese*>(gameObject) != nullptr))
        {
            continue;
        }
        ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* gameObjectBody = ::System::cast<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>(gameObject->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index));
        if (((gameObjectBody->IsActive && gameObjectBody->IsGrounded) && (this->_collisionBox).Intersects(gameObjectBody->BodyBox->Box)))
        {
            ::ProjectZ::InGame::Things::Values_BodyCollision lastCollision = gameObjectBody->LastVelocityCollision;
            bool collidedAlong = (((this->_vecRollBand).X != 0.0f) ? ((lastCollision & ::ProjectZ::InGame::Things::Values_BodyCollision::Horizontal) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)) : ((lastCollision & ::ProjectZ::InGame::Things::Values_BodyCollision::Vertical) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)));
            bool collidedAcross = (((this->_vecRollBand).X != 0.0f) ? ((lastCollision & ::ProjectZ::InGame::Things::Values_BodyCollision::Vertical) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)) : ((lastCollision & ::ProjectZ::InGame::Things::Values_BodyCollision::Horizontal) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)));
            bool ownedByThisBelt = (gameObjectBody->LastAdditionalMovementVT == this->_vecRollBand);
            bool onNoBelt = (gameObjectBody->LastAdditionalMovementVT == ::Microsoft::Xna::Framework::Vector2::get_Zero());
            if (((onNoBelt || (ownedByThisBelt && (!collidedAlong))) || ((!ownedByThisBelt) && collidedAcross)))
            {
                (gameObjectBody->AdditionalMovementVT = this->_vecRollBand);
            }
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjRollBandDungeon::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::get_SprObjects(), this->_drawPosition, ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(::Microsoft::Xna::Framework::Rectangle(((this->_sourceRectangle).X + (static_cast<int32_t>(this->_animationCount) % 16)), (this->_sourceRectangle).Y, 16, (this->_sourceRectangle).Height))), ::Microsoft::Xna::Framework::Color::get_White(), this->_direction, ::Microsoft::Xna::Framework::Vector2(8.0f, 8.0f), ::Microsoft::Xna::Framework::Vector2::get_One(), ((::System::fmod_(this->_direction, 2.0f) != 0.0f) ? static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(2) : static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0)), 0.0f);
}

// ---- ObjWaterDeep.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjWaterDeep::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Things::ObjWaterDeep* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1666));
    (this->EditorColor = (::Microsoft::Xna::Framework::Color::get_CadetBlue() * 0.65f));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjWaterDeep::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Things::ObjWaterDeep* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(0, 0, 16, 16));
    this->Map->AddFieldState((posX / 16), (posY / 16), ::ProjectZ::InGame::Map::MapStates_FieldStates::DeepWater);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BoxCollisionComponent>())->__ctor((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_f_f_f_f_f_f(static_cast<float>(posX), static_cast<float>(posY), -12.0f, 16.0f, 16.0f, 10.0f), ::ProjectZ::InGame::Things::Values_CollisionTypes::Normal)));
    map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjCollider>())->__ctor_Map_i_i_b_i_Rectangle_CollisionTypes_i(map, posX, posY, false, 3, ::Microsoft::Xna::Framework::Rectangle(0, 0, 16, 16), ::ProjectZ::InGame::Things::Values_CollisionTypes::DeepWater, 0)));
    return this;
}

// ---- CheatSystem.cs
auto ::ProjectZ::InGame::GameSystems::CheatSystem::RefreshItemCheat(bool cheatEnabled, ::System::String* upgrade, int32_t countLow, int32_t countHigh, ::System::String* itemName) -> void {
    if ((!cheatEnabled))
    {
        return;
    }
    if ((cheatEnabled && ::System::String::op_Equality(itemName, __S(83))))
    {
        ::ProjectZ::Game1::GameManager->RemoveItem(__S(437), 1);
    }
    bool hasUpgrade = ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s_s(upgrade, __S(7)), __S(73));
    int32_t count = (hasUpgrade ? countHigh : countLow);
    ::ProjectZ::InGame::Things::GameItemCollected* item = ::ProjectZ::Game1::GameManager->GetItem(itemName);
    if ((static_cast<::System::Object*>(item) == static_cast<::System::Object*>(nullptr)))
    {
        ([&]() { auto __t1 = ::ProjectZ::Game1::GameManager; auto __t2 = ([&]() -> ::ProjectZ::InGame::Things::GameItemCollected* { auto __t3 = (::System::gc_alloc<::ProjectZ::InGame::Things::GameItemCollected>())->__ctor(itemName); (__t3->Count = count); return __t3; }()); auto __t4 = -1; auto __t5 = false; auto __t6 = true; __t1->CollectItem(__t2, __t4, __t5, __t6); }());
    }
    else
    {
        (item->Count = count);
    }
    if (::System::String::op_Equality(itemName, __S(77)))
    {
        ::ProjectZ::InGame::Graphics::ItemDrawHelper::InstantRupeeCollection(999);
    }
}

auto ::ProjectZ::InGame::GameSystems::CheatSystem::ToggleNoClipping() -> void {
    ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* body = ::ProjectZ::InGame::Map::MapManager::ObjLink->get_Body();
    if ((static_cast<::System::Object*>(::ProjectZ::InGame::Map::MapManager::ObjLink->Map) != static_cast<::System::Object*>(nullptr)))
    {
        (body->CollisionTypes = ((::ProjectZ::InGame::Things::GameSettings::ChNoClipping && (!::ProjectZ::InGame::Map::MapManager::ObjLink->Map->Is2dMap)) ? static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(84) : static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(85)));
    }
}

auto ::ProjectZ::InGame::GameSystems::CheatSystem::SlotOf(::System::Array<::System::String*>* itemNames) -> int32_t {
    ::ProjectZ::InGame::Things::GameManager* gm = ::ProjectZ::Game1::GameManager;
    {
        int32_t i = 0;
        for (; (i < gm->Equipment->get_Length()); (i++))
        {
            if (((static_cast<::System::Object*>(gm->Equipment->at(i)) != static_cast<::System::Object*>(nullptr)) && (::System::ArrayBase::IndexOf<::System::String*>(itemNames, gm->Equipment->at(i)->Name) >= 0)))
            {
                return i;
            }
        }
    }
    return -1;
}

auto ::ProjectZ::InGame::GameSystems::CheatSystem::EnableGiveAllItems() -> void {
    std::function<void(::System::String*, int32_t, ::System::Array<::System::String*>*)> Replace;
    ::ProjectZ::InGame::Things::GameManager* gm = ::ProjectZ::Game1::GameManager;
    ::ProjectZ::Game1::GameManager->RemoveItem(__S(437), 1);
    Replace = [&](::System::String* giveItemName, int32_t count, ::System::Array<::System::String*>* removeItemNames) -> void
    {
        int32_t getSlot = ::ProjectZ::InGame::GameSystems::CheatSystem::SlotOf(removeItemNames);
        int32_t useSlot = ((getSlot < 0) ? 0 : getSlot);
        for (::System::String* itemName : ::System::iter(*(removeItemNames)))
        {
            gm->RemoveEquipment(itemName);
        }
        ([&]() { auto __t1 = gm; auto __t2 = ([&]() -> ::ProjectZ::InGame::Things::GameItemCollected* { auto __t3 = (::System::gc_alloc<::ProjectZ::InGame::Things::GameItemCollected>())->__ctor(giveItemName); (__t3->Count = count); return __t3; }()); auto __t4 = useSlot; auto __t5 = false; auto __t6 = true; __t1->CollectItem(__t2, __t4, __t5, __t6); }());
        return;
    };
    Replace(__S(407), 1, ::System::Array<::System::String*>::Of({__S(406), __S(407)}));
    Replace(__S(81), 1, ::System::Array<::System::String*>::Of({__S(80), __S(81)}));
    Replace(__S(410), 1, ::System::Array<::System::String*>::Of({__S(409), __S(410)}));
    Replace(__S(411), 1, ::System::Array<::System::String*>::Of({__S(411)}));
    Replace(__S(83), 20, ::System::Array<::System::String*>::Of({__S(83)}));
    Replace(__S(85), 30, ::System::Array<::System::String*>::Of({__S(85)}));
    Replace(__S(79), 30, ::System::Array<::System::String*>::Of({__S(79)}));
    Replace(__S(111), 1, ::System::Array<::System::String*>::Of({__S(111)}));
    Replace(__S(114), 1, ::System::Array<::System::String*>::Of({__S(114)}));
    ::System::String* tradedItem = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s_s(__S(2829), __S(7));
    if (!::System::String::op_Equality(tradedItem, __S(412)))
    {
        Replace(__S(412), 1, ::System::Array<::System::String*>::Of({__S(412)}));
    }
    if (!::System::String::op_Equality(tradedItem, __S(408)))
    {
        Replace(__S(408), 1, ::System::Array<::System::String*>::Of({__S(408)}));
    }
    if (!::System::String::op_Equality(tradedItem, __S(413)))
    {
        Replace(__S(413), 1, ::System::Array<::System::String*>::Of({__S(413)}));
    }
    if (!::System::String::op_Equality(tradedItem, __S(414)))
    {
        Replace(__S(414), 1, ::System::Array<::System::String*>::Of({__S(414)}));
    }
}

auto ::ProjectZ::InGame::GameSystems::CheatSystem::DisableGiveAllItems() -> void {
    std::function<int32_t(::System::Array<::System::String*>*)> CountOf;
    std::function<void(::System::Array<::System::String*>*)> Restore;
    ::ProjectZ::InGame::Things::GameManager* gm = ::ProjectZ::Game1::GameManager;
    CountOf = [&](::System::Array<::System::String*>* itemNames) -> int32_t
    {
        for (::System::String* name : ::System::iter(*(itemNames)))
        {
            ::ProjectZ::InGame::Things::GameItemCollected* itemCollected = gm->GetItem(name);
            if ((static_cast<::System::Object*>(itemCollected) != static_cast<::System::Object*>(nullptr)))
            {
                return itemCollected->Count;
            }
        }
        return 1;
    };
    Restore = [&](::System::Array<::System::String*>* restoreItemNames) -> void
    {
        int32_t getSlot = ::ProjectZ::InGame::GameSystems::CheatSystem::SlotOf(restoreItemNames);
        int32_t useSlot = ((getSlot < 0) ? 0 : getSlot);
        int32_t itemCount = CountOf(restoreItemNames);
        ::System::String* restoreItem = __S(0);
        for (::System::String* itemName : ::System::iter(*(restoreItemNames)))
        {
            gm->RemoveEquipment(itemName);
        }
        for (::System::String* itemName : ::System::iter(*(restoreItemNames)))
        {
            if (::System::String::op_Equality(gm->SaveManager->GetString_s(::System::String::Concat(__S(430), itemName)), __S(73)))
            {
                (restoreItem = itemName);
            }
        }
        if ((!::System::String::IsNullOrEmpty(restoreItem)))
        {
            ([&]() { auto __t1 = gm; auto __t2 = ([&]() -> ::ProjectZ::InGame::Things::GameItemCollected* { auto __t3 = (::System::gc_alloc<::ProjectZ::InGame::Things::GameItemCollected>())->__ctor(restoreItem); (__t3->Count = itemCount); return __t3; }()); auto __t4 = useSlot; auto __t5 = false; auto __t6 = true; __t1->CollectItem(__t2, __t4, __t5, __t6); }());
        }
        return;
    };
    Restore(::System::Array<::System::String*>::Of({__S(406), __S(407)}));
    Restore(::System::Array<::System::String*>::Of({__S(80), __S(81)}));
    Restore(::System::Array<::System::String*>::Of({__S(408)}));
    Restore(::System::Array<::System::String*>::Of({__S(409), __S(410)}));
    Restore(::System::Array<::System::String*>::Of({__S(411)}));
    Restore(::System::Array<::System::String*>::Of({__S(412)}));
    Restore(::System::Array<::System::String*>::Of({__S(413)}));
    Restore(::System::Array<::System::String*>::Of({__S(414)}));
    Restore(::System::Array<::System::String*>::Of({__S(415)}));
    Restore(::System::Array<::System::String*>::Of({__S(83)}));
    Restore(::System::Array<::System::String*>::Of({__S(85)}));
    Restore(::System::Array<::System::String*>::Of({__S(79)}));
    Restore(::System::Array<::System::String*>::Of({__S(111)}));
    Restore(::System::Array<::System::String*>::Of({__S(114)}));
}

auto ::ProjectZ::InGame::GameSystems::CheatSystem::RestoreMissingTrackedItems() -> void {
    std::function<void(::System::Array<::System::String*>*)> AddMissing;
    ::ProjectZ::InGame::Things::GameManager* gm = ::ProjectZ::Game1::GameManager;
    AddMissing = [&](::System::Array<::System::String*>* itemNames) -> void
    {
        ::System::String* owned = static_cast<::System::String*>(nullptr);
        for (::System::String* name : ::System::iter(*(itemNames)))
        {
            if (::System::String::op_Equality(gm->SaveManager->GetString_s(::System::String::Concat(__S(430), name)), __S(73)))
            {
                (owned = name);
            }
        }
        if ((::System::String::op_Equality(owned, static_cast<::System::String*>(nullptr)) || (static_cast<::System::Object*>(gm->GetItem(owned)) != static_cast<::System::Object*>(nullptr))))
        {
            return;
        }
        ([&]() { auto __t1 = gm; auto __t2 = ([&]() -> ::ProjectZ::InGame::Things::GameItemCollected* { auto __t3 = (::System::gc_alloc<::ProjectZ::InGame::Things::GameItemCollected>())->__ctor(owned); (__t3->Count = 1); return __t3; }()); auto __t4 = 0; auto __t5 = false; auto __t6 = true; __t1->CollectItem(__t2, __t4, __t5, __t6); }());
        return;
    };
    AddMissing(::System::Array<::System::String*>::Of({__S(406), __S(407)}));
    AddMissing(::System::Array<::System::String*>::Of({__S(80), __S(81)}));
    AddMissing(::System::Array<::System::String*>::Of({__S(408)}));
    AddMissing(::System::Array<::System::String*>::Of({__S(409), __S(410)}));
    AddMissing(::System::Array<::System::String*>::Of({__S(411)}));
    AddMissing(::System::Array<::System::String*>::Of({__S(412)}));
    AddMissing(::System::Array<::System::String*>::Of({__S(413)}));
    AddMissing(::System::Array<::System::String*>::Of({__S(414)}));
    AddMissing(::System::Array<::System::String*>::Of({__S(415)}));
    AddMissing(::System::Array<::System::String*>::Of({__S(111)}));
    AddMissing(::System::Array<::System::String*>::Of({__S(114)}));
}

// ---- Map.cs
auto ::ProjectZ::InGame::Map::Map::__ctor() -> ::ProjectZ::InGame::Map::Map* {
    this->MapMusic = ::System::Array<int32_t>::Of({-1, -1, -1});
    this->DungeonTeleporters = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonTeleporter*>>();
    this->_digList = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    (this->TileMap = (::System::gc_alloc<::ProjectZ::InGame::Map::TileMap>())->__ctor());
    (this->HoleMap = (::System::gc_alloc<::ProjectZ::InGame::Map::TileMap>())->__ctor());
    (this->Objects = (::System::gc_alloc<::ProjectZ::InGame::Map::ObjectManager>())->__ctor(this));
    return this;
}

auto ::ProjectZ::InGame::Map::Map::CreateEmptyMap() -> ::ProjectZ::InGame::Map::Map* {
    ::ProjectZ::InGame::Map::Map* emptyMap = (::System::gc_alloc<::ProjectZ::InGame::Map::Map>())->__ctor();
    emptyMap->Objects->Clear();
    emptyMap->Objects->LoadObjects();
    (emptyMap->StateMap = ::System::Array2<::ProjectZ::InGame::Map::MapStates_FieldStates>::New(1, 1));
    (emptyMap->UpdateMap = ::System::Array2<int32_t>::New(1, 1));
    return emptyMap;
}

auto ::ProjectZ::InGame::Map::Map::Reset() -> void {
    (this->IsOverworld = false);
    (this->IsHouse = false);
    (this->IsCave = false);
    (this->Is2dMap = false);
    (this->IsDungeon = false);
    (this->IsCastle = false);
    (this->IsEgg = false);
    (this->IsFinalMap = false);
    (this->CameraTarget = ::System::Nullable<::Microsoft::Xna::Framework::Vector2>{});
    (this->NoFollowers = false);
    (this->LocationName = static_cast<::System::String*>(nullptr));
    (this->UseLight = false);
    (this->MapMusic = ::System::Array<int32_t>::Of({-1, -1, -1}));
    (this->UseShadows = true);
    (this->LightState = 0.0f);
    (this->ShadowHeight = ::ProjectZ::InGame::Things::Values::ShadowHeightDefault);
    (this->ShadowRotation = ::ProjectZ::InGame::Things::Values::ShadowRotationDefault);
    this->DungeonTeleporters->Clear();
}

auto ::ProjectZ::InGame::Map::Map::SetFieldState(int32_t posX, int32_t posY, ::ProjectZ::InGame::Map::MapStates_FieldStates newState) -> void {
    if (((((0 <= posX) && (posX < this->StateMap->GetLength(0))) && (0 <= posY)) && (posY < this->StateMap->GetLength(1))))
    {
        (this->StateMap->at(posX, posY) = newState);
    }
}

auto ::ProjectZ::InGame::Map::Map::AddFieldState(int32_t posX, int32_t posY, ::ProjectZ::InGame::Map::MapStates_FieldStates addState) -> void {
    if (((((0 <= posX) && (posX < this->StateMap->GetLength(0))) && (0 <= posY)) && (posY < this->StateMap->GetLength(1))))
    {
        (this->StateMap->at(posX, posY) |= addState);
    }
}

auto ::ProjectZ::InGame::Map::Map::RemoveFieldState(int32_t posX, int32_t posY, ::ProjectZ::InGame::Map::MapStates_FieldStates removeState) -> void {
    if (((((0 <= posX) && (posX < this->StateMap->GetLength(0))) && (0 <= posY)) && (posY < this->StateMap->GetLength(1))))
    {
        (this->StateMap->at(posX, posY) &= (~removeState));
    }
}

auto ::ProjectZ::InGame::Map::Map::GetFieldState_i_i(int32_t posX, int32_t posY) -> ::ProjectZ::InGame::Map::MapStates_FieldStates {
    if (((((0 <= posX) && (posX < this->StateMap->GetLength(0))) && (0 <= posY)) && (posY < this->StateMap->GetLength(1))))
    {
        return this->StateMap->at(posX, posY);
    }
    return ::ProjectZ::InGame::Map::MapStates_FieldStates::None;
}

auto ::ProjectZ::InGame::Map::Map::GetFieldState_Vector2(::Microsoft::Xna::Framework::Vector2 centerF) -> ::ProjectZ::InGame::Map::MapStates_FieldStates {
    if ((((centerF).X < 0.0f) || ((centerF).Y < 0.0f)))
    {
        return ::ProjectZ::InGame::Map::MapStates_FieldStates::None;
    }
    int32_t posX = static_cast<int32_t>(((centerF).X / static_cast<float>(::ProjectZ::InGame::Things::Values::TileSize)));
    int32_t posY = static_cast<int32_t>(((centerF).Y / static_cast<float>(::ProjectZ::InGame::Things::Values::TileSize)));
    return this->GetFieldState_i_i(posX, posY);
}

auto ::ProjectZ::InGame::Map::Map::GetUpdateState_Vector2(::Microsoft::Xna::Framework::Vector2 center) -> int32_t {
    int32_t posX = (static_cast<int32_t>(((center).X - static_cast<float>((this->MapOffsetX * ::ProjectZ::InGame::Things::Values::TileSize)))) / ::ProjectZ::InGame::Things::Values::FieldWidth);
    int32_t posY = (static_cast<int32_t>(((center).Y - static_cast<float>((this->MapOffsetY * ::ProjectZ::InGame::Things::Values::TileSize)))) / ::ProjectZ::InGame::Things::Values::FieldHeight);
    return this->GetUpdateState_i_i(posX, posY);
}

auto ::ProjectZ::InGame::Map::Map::GetUpdateState_i_i(int32_t posX, int32_t posY) -> int32_t {
    if (((((0 <= posX) && (posX < this->UpdateMap->GetLength(0))) && (0 <= posY)) && (posY < this->UpdateMap->GetLength(1))))
    {
        return this->UpdateMap->at(posX, posY);
    }
    return 0;
}

auto ::ProjectZ::InGame::Map::Map::ChangeUpdateState(int32_t posX, int32_t posY, int32_t addition) -> void {
    if (((((0 <= posX) && (posX < this->UpdateMap->GetLength(0))) && (0 <= posY)) && (posY < this->UpdateMap->GetLength(1))))
    {
        (this->UpdateMap->at(posX, posY) += addition);
    }
}

auto ::ProjectZ::InGame::Map::Map::UpdateMapUpdateState() -> void {
    ::Microsoft::Xna::Framework::Vector2 cameraPosition = ::Microsoft::Xna::Framework::Vector2(::ProjectZ::InGame::Map::MapManager::ObjLink->get_PosX(), (::ProjectZ::InGame::Map::MapManager::ObjLink->get_PosY() - 4.0f));
    ::Microsoft::Xna::Framework::Point fieldPosition = ::Microsoft::Xna::Framework::Point((static_cast<int32_t>(((cameraPosition).X - static_cast<float>((this->MapOffsetX * ::ProjectZ::InGame::Things::Values::TileSize)))) / ::ProjectZ::InGame::Things::Values::FieldWidth), (static_cast<int32_t>(((cameraPosition).Y - static_cast<float>((this->MapOffsetY * ::ProjectZ::InGame::Things::Values::TileSize)))) / ::ProjectZ::InGame::Things::Values::FieldHeight));
    {
        int32_t y = ((this->_lastFieldPosition).Y - 2);
        for (; (y <= ((this->_lastFieldPosition).Y + 2)); (y++))
        {
            {
                int32_t x = ((this->_lastFieldPosition).X - 2);
                for (; (x <= ((this->_lastFieldPosition).X + 2)); (x++))
                {
                    if (((::System::Math::Abs((x - (fieldPosition).X)) > 2) || (::System::Math::Abs((y - (fieldPosition).Y)) > 2)))
                    {
                        this->ChangeUpdateState(x, y, 1);
                        this->ClearHoleMap(x, y);
                    }
                }
            }
        }
    }
    (this->_lastFieldPosition = fieldPosition);
}

auto ::ProjectZ::InGame::Map::Map::ClearHoleMap(int32_t posX, int32_t posY) -> void {
    if ((static_cast<::System::Object*>(this->HoleMap->ArrayTileMap) == static_cast<::System::Object*>(nullptr)))
    {
        return;
    }
    if (((((posX < 0) || (this->HoleMap->ArrayTileMap->GetLength(0) < ((posX + 1) * 10))) || (posY < 0)) || (this->HoleMap->ArrayTileMap->GetLength(1) < ((posY + 1) * 8))))
    {
        return;
    }
    {
        int32_t y = 0;
        for (; (y < 8); (y++))
        {
            {
                int32_t x = 0;
                for (; (x < 10); (x++))
                {
                    (this->HoleMap->ArrayTileMap->at(((posX * 10) + x), ((posY * 8) + y), 0) = -1);
                }
            }
        }
    }
}

auto ::ProjectZ::InGame::Map::Map::ResizeMap(int32_t newWidth, int32_t newHeight, int32_t posX, int32_t posY) -> void {
    ::ProjectZ::InGame::Map::TileMap* newTileMap = (::System::gc_alloc<::ProjectZ::InGame::Map::TileMap>())->__ctor();
    newTileMap->SetTileset(this->TileMap->SprTileset, this->TileMap->TileSize);
    (newTileMap->TilesetPath = this->TileMap->TilesetPath);
    int32_t depth = this->TileMap->ArrayTileMap->GetLength(2);
    (newTileMap->ArrayTileMap = ::System::Array3<int32_t>::New(newWidth, newHeight, depth));
    {
        int32_t z = 0;
        for (; (z < newTileMap->ArrayTileMap->GetLength(2)); (z++))
        {
            {
                int32_t y = 0;
                for (; (y < newTileMap->ArrayTileMap->GetLength(1)); (y++))
                {
                    {
                        int32_t x = 0;
                        for (; (x < newTileMap->ArrayTileMap->GetLength(0)); (x++))
                        {
                            (newTileMap->ArrayTileMap->at(x, y, z) = -1);
                        }
                    }
                }
            }
        }
    }
    {
        int32_t z = 0;
        for (; (z < this->TileMap->ArrayTileMap->GetLength(2)); (z++))
        {
            {
                int32_t y = 0;
                for (; (y < this->TileMap->ArrayTileMap->GetLength(1)); (y++))
                {
                    {
                        int32_t x = 0;
                        for (; (x < this->TileMap->ArrayTileMap->GetLength(0)); (x++))
                        {
                            if (((((((0 <= (posX + x)) && ((posX + x) < newWidth)) && (0 <= (posY + y))) && ((posY + y) < newHeight)) && (0 <= z)) && (z < depth)))
                            {
                                (newTileMap->ArrayTileMap->at((posX + x), (posY + y), z) = this->TileMap->ArrayTileMap->at(x, y, z));
                            }
                        }
                    }
                }
            }
        }
    }
    (this->TileMap = newTileMap);
    this->OffsetDigMap(newWidth, newHeight, posX, posY);
    { auto __t1 = ::ProjectZ::Game1::EditorManager; if (__t1 != nullptr) { __t1->OffsetObjects(this, (posX * ::ProjectZ::InGame::Things::Values::TileSize), (posY * ::ProjectZ::InGame::Things::Values::TileSize)); } };
}

auto ::ProjectZ::InGame::Map::Map::OffsetDigMap(int32_t newWidth, int32_t newHeight, int32_t posX, int32_t posY) -> void {
    ::System::Array2<::System::String*>* newDigMap = ::System::Array2<::System::String*>::New(newWidth, newHeight);
    {
        int32_t y = 0;
        for (; (y < newHeight); (y++))
        {
            {
                int32_t x = 0;
                for (; (x < newWidth); (x++))
                {
                    (newDigMap->at(x, y) = __S(0));
                }
            }
        }
    }
    if ((static_cast<::System::Object*>(this->DigMap) != static_cast<::System::Object*>(nullptr)))
    {
        int32_t oldW = this->DigMap->GetLength(0);
        int32_t oldH = this->DigMap->GetLength(1);
        {
            int32_t y = 0;
            for (; (y < oldH); (y++))
            {
                {
                    int32_t x = 0;
                    for (; (x < oldW); (x++))
                    {
                        int32_t nx = (posX + x);
                        int32_t ny = (posY + y);
                        if (((((0 <= nx) && (nx < newWidth)) && (0 <= ny)) && (ny < newHeight)))
                        {
                            (newDigMap->at(nx, ny) = ([&]() -> ::System::String* { auto __t1 = this->DigMap->at(x, y); return __t1 != nullptr ? (::System::String*)__t1 : __S(0); }()));
                        }
                    }
                }
            }
        }
    }
    (this->DigMap = newDigMap);
}

auto ::ProjectZ::InGame::Map::Map::GetRoomCenter(float x, float y) -> ::Microsoft::Xna::Framework::Vector2 {
    return ::Microsoft::Xna::Framework::Vector2((((static_cast<float>(static_cast<int32_t>(((x - static_cast<float>((this->MapOffsetX * ::ProjectZ::InGame::Things::Values::TileSize))) / static_cast<float>(::ProjectZ::InGame::Things::Values::FieldWidth)))) + 0.5f) * static_cast<float>(::ProjectZ::InGame::Things::Values::FieldWidth)) + static_cast<float>((this->MapOffsetX * ::ProjectZ::InGame::Things::Values::TileSize))), (((static_cast<float>(static_cast<int32_t>(((y - static_cast<float>((this->MapOffsetY * ::ProjectZ::InGame::Things::Values::TileSize))) / static_cast<float>(::ProjectZ::InGame::Things::Values::FieldHeight)))) + 0.5f) * static_cast<float>(::ProjectZ::InGame::Things::Values::FieldHeight)) + static_cast<float>((this->MapOffsetY * ::ProjectZ::InGame::Things::Values::TileSize))));
}

auto ::ProjectZ::InGame::Map::Map::FloorDiv(int32_t value, int32_t size) -> int32_t {
    return ((value >= 0) ? (value / size) : (((value - size) + 1) / size));
}

auto ::ProjectZ::InGame::Map::Map::GetField_Vector2(::Microsoft::Xna::Framework::Vector2 vec) -> ::Microsoft::Xna::Framework::Rectangle {
    return this->GetField_i_i_i(static_cast<int32_t>(::System::MathF::Floor((vec).X)), static_cast<int32_t>(::System::MathF::Floor((vec).Y)), 0);
}

auto ::ProjectZ::InGame::Map::Map::GetField_CPosition(::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition* pos) -> ::Microsoft::Xna::Framework::Rectangle {
    return this->GetField_i_i_i(static_cast<int32_t>(::System::MathF::Floor(pos->get_X())), static_cast<int32_t>(::System::MathF::Floor(pos->get_Y())), 0);
}

auto ::ProjectZ::InGame::Map::Map::GetField_Point(::Microsoft::Xna::Framework::Point loc) -> ::Microsoft::Xna::Framework::Rectangle {
    return this->GetField_i_i_i((loc).X, (loc).Y, 0);
}

auto ::ProjectZ::InGame::Map::Map::GetField_i_i(int32_t x, int32_t y) -> ::Microsoft::Xna::Framework::Rectangle {
    return this->GetField_i_i_i(x, y, 0);
}

auto ::ProjectZ::InGame::Map::Map::GetField_f_f(float x, float y) -> ::Microsoft::Xna::Framework::Rectangle {
    return this->GetField_i_i_i(static_cast<int32_t>(x), static_cast<int32_t>(y), 0);
}

auto ::ProjectZ::InGame::Map::Map::GetField_i_i_i(int32_t x, int32_t y, int32_t margin) -> ::Microsoft::Xna::Framework::Rectangle {
    int32_t offsetX = (this->MapOffsetX * ::ProjectZ::InGame::Things::Values::TileSize);
    int32_t offsetY = (this->MapOffsetY * ::ProjectZ::InGame::Things::Values::TileSize);
    return ::Microsoft::Xna::Framework::Rectangle((((::ProjectZ::InGame::Map::Map::FloorDiv((x - offsetX), ::ProjectZ::InGame::Things::Values::FieldWidth) * ::ProjectZ::InGame::Things::Values::FieldWidth) + margin) + offsetX), (((::ProjectZ::InGame::Map::Map::FloorDiv((y - offsetY), ::ProjectZ::InGame::Things::Values::FieldHeight) * ::ProjectZ::InGame::Things::Values::FieldHeight) + margin) + offsetY), (::ProjectZ::InGame::Things::Values::FieldWidth - (2 * margin)), (::ProjectZ::InGame::Things::Values::FieldHeight - (2 * margin)));
}

auto ::ProjectZ::InGame::Map::Map::GetFieldBox_i_i_i(int32_t x, int32_t y, int32_t height) -> ::ProjectZ::Base::Box {
    return this->GetFieldBox_i_i_i_i(x, y, height, 0);
}

auto ::ProjectZ::InGame::Map::Map::GetFieldBox_i_i_i_i(int32_t x, int32_t y, int32_t height, int32_t margin) -> ::ProjectZ::Base::Box {
    int32_t offsetX = (this->MapOffsetX * ::ProjectZ::InGame::Things::Values::TileSize);
    int32_t offsetY = (this->MapOffsetY * ::ProjectZ::InGame::Things::Values::TileSize);
    return ::ProjectZ::Base::Box(static_cast<float>((((::ProjectZ::InGame::Map::Map::FloorDiv((x - offsetX), ::ProjectZ::InGame::Things::Values::FieldWidth) * ::ProjectZ::InGame::Things::Values::FieldWidth) + margin) + offsetX)), static_cast<float>((((::ProjectZ::InGame::Map::Map::FloorDiv((y - offsetY), ::ProjectZ::InGame::Things::Values::FieldHeight) * ::ProjectZ::InGame::Things::Values::FieldHeight) + margin) + offsetY)), 0.0f, static_cast<float>((::ProjectZ::InGame::Things::Values::FieldWidth - (2 * margin))), static_cast<float>((::ProjectZ::InGame::Things::Values::FieldHeight - (2 * margin))), static_cast<float>(height));
}

auto ::ProjectZ::InGame::Map::Map::CanDig(::Microsoft::Xna::Framework::Point position) -> bool {
    ::Microsoft::Xna::Framework::Vector2 worldPosition = ((position).ToVector2() * static_cast<float>(::ProjectZ::InGame::Things::Values::TileSize));
    if ((::ProjectZ::InGame::Map::Camera::get_ClassicMode() && (!(::ProjectZ::InGame::Map::MapManager::ObjLink->CurrentField).Contains(worldPosition))))
    {
        return false;
    }
    if ((((((((0 > (position).X) || ((position).X >= this->HoleMap->ArrayTileMap->GetLength(0))) || (0 > (position).Y)) || ((position).Y >= this->HoleMap->ArrayTileMap->GetLength(1))) || ((this->StateMap->at((position).X, (position).Y) | ::ProjectZ::InGame::Map::MapStates_FieldStates::UpperLevel) != ::ProjectZ::InGame::Map::MapStates_FieldStates::UpperLevel)) || (this->HoleMap->ArrayTileMap->at((position).X, (position).Y, 0) >= 0)) || ((((position).X < this->DigMap->GetLength(0)) && ((position).Y < this->DigMap->GetLength(1))) && ::System::String::IsNullOrEmpty(this->DigMap->at((position).X, (position).Y)))))
    {
        return false;
    }
    else
    {
        this->_digList->Clear();
        ::ProjectZ::Base::Box digBox = ::ProjectZ::Base::Box(static_cast<float>((((position).X * 16) + 2)), static_cast<float>((((position).Y * 16) + 2)), 0.0f, 12.0f, 12.0f, 8.0f);
        this->Objects->GetComponentList(this->_digList, static_cast<int32_t>((digBox).X), static_cast<int32_t>((digBox).Y), 12, 12, ::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Mask);
        ::ProjectZ::Base::Box collidingBox = ::ProjectZ::Base::Box::Empty;
        for (::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject : ::System::iter(*(this->_digList)))
        {
            ::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent* collisionObject = dynamic_cast<::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent*>(gameObject->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index));
            if (((collisionObject->Owner->get_IsActive() && ((collisionObject->CollisionType & static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(3)) != static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(0))) && collisionObject->Collision->Invoke(digBox, 0, 0, collidingBox)))
            {
                return false;
            }
        }
    }
    return true;
}

auto ::ProjectZ::InGame::Map::Map::Dig(::Microsoft::Xna::Framework::Point position, ::Microsoft::Xna::Framework::Vector2 diggerPosition, int32_t dir) -> void {
    ::System::String* strObject = static_cast<::System::String*>(nullptr);
    ::System::String* strSaveKey = static_cast<::System::String*>(nullptr);
    int32_t digTileIndex = 0;
    ::System::String* itemString = this->DigMap->at((position).X, (position).Y);
    int32_t result{};
    if (::System::Prim<int32_t>::TryParse(itemString, result))
    {
        int32_t random = ::ProjectZ::Game1::RandomNumber->Next(0, 100);
        if ((random < 6))
        {
            (strObject = __S(77));
        }
        else
        {
            if (((!::ProjectZ::InGame::Things::GameSettings::NoHeartDrops) && (random < 9)))
            {
                (strObject = __S(82));
            }
        }
        (digTileIndex = (result - 1));
    }
    else
    {
        if ((!::System::String::IsNullOrEmpty(itemString)))
        {
            ::System::Array<::System::String*>* split = itemString->Split((char16_t)58, static_cast<::System::StringSplitOptions>(0));
            (strObject = split->at(0));
            if ((split->get_Length() >= 2))
            {
                (strSaveKey = split->at(1));
            }
            if ((split->get_Length() >= 3))
            {
                int32_t tileIndex{};
                if (::System::Prim<int32_t>::TryParse(split->at(2), tileIndex))
                {
                    (digTileIndex = (tileIndex - 1));
                }
            }
        }
    }
    if (!::System::String::op_Equality(strObject, static_cast<::System::String*>(nullptr)))
    {
        ::Microsoft::Xna::Framework::Vector2 itemPosition = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((((position).X * ::ProjectZ::InGame::Things::Values::TileSize) + 8)), static_cast<float>((((position).Y * ::ProjectZ::InGame::Things::Values::TileSize) + 12)));
        ::Microsoft::Xna::Framework::Vector2 direction = (itemPosition - diggerPosition);
        if ((direction != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
        {
            (direction).Normalize();
        }
        (direction = ((direction * 0.75f) + (::ProjectZ::InGame::GameObjects::Base::AnimationHelper::DirectionOffset->at(dir) * 0.75f)));
        ::ProjectZ::InGame::GameObjects::Things::ObjItem* objItem = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjItem>())->__ctor_Map_i_i_s_s_s_s_b(this, 0, 0, __S(691), strSaveKey, strObject, static_cast<::System::String*>(nullptr), true);
        if ((!objItem->IsDead))
        {
            objItem->EntityPosition->Set_Vector2(itemPosition);
            objItem->SetVelocity(::Microsoft::Xna::Framework::Vector3((direction).X, (direction).Y, 1.25f));
            this->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(objItem));
        }
    }
    ::ProjectZ::Game1::GameManager->StartDialogPath(__S(3117));
    (this->HoleMap->ArrayTileMap->at((position).X, (position).Y, 0) = digTileIndex);
}

auto ::ProjectZ::InGame::Map::Map::ResetHoleMap() -> void {
    if (((static_cast<::System::Object*>(this->HoleMap) == static_cast<::System::Object*>(nullptr)) || (static_cast<::System::Object*>(this->HoleMap->ArrayTileMap) == static_cast<::System::Object*>(nullptr))))
    {
        return;
    }
    int32_t sizeX = this->HoleMap->ArrayTileMap->GetLength(0);
    int32_t sizeY = this->HoleMap->ArrayTileMap->GetLength(1);
    int32_t sizeZ = this->HoleMap->ArrayTileMap->GetLength(2);
    {
        int32_t x = 0;
        for (; (x < sizeX); (x++))
        {
            {
                int32_t y = 0;
                for (; (y < sizeY); (y++))
                {
                    (this->HoleMap->ArrayTileMap->at(x, y, 0) = -1);
                    {
                        int32_t z = 1;
                        for (; (z < sizeZ); (z++))
                        {
                            (this->HoleMap->ArrayTileMap->at(x, y, z) = 0);
                        }
                    }
                }
            }
        }
    }
}

auto ::ProjectZ::InGame::Map::Map::FieldHasDugHole(::Microsoft::Xna::Framework::Rectangle field) -> bool {
    if (((static_cast<::System::Object*>(this->HoleMap) == static_cast<::System::Object*>(nullptr)) || (static_cast<::System::Object*>(this->HoleMap->ArrayTileMap) == static_cast<::System::Object*>(nullptr))))
    {
        return false;
    }
    int32_t tileLeft = ((field).get_Left() / ::ProjectZ::InGame::Things::Values::TileSize);
    int32_t tileTop = ((field).get_Top() / ::ProjectZ::InGame::Things::Values::TileSize);
    int32_t tileRight = (((field).get_Right() - 1) / ::ProjectZ::InGame::Things::Values::TileSize);
    int32_t tileBottom = (((field).get_Bottom() - 1) / ::ProjectZ::InGame::Things::Values::TileSize);
    int32_t maxX = this->HoleMap->ArrayTileMap->GetLength(0);
    int32_t maxY = this->HoleMap->ArrayTileMap->GetLength(1);
    (tileLeft = ::System::Math::Max(tileLeft, 0));
    (tileTop = ::System::Math::Max(tileTop, 0));
    (tileRight = ::System::Math::Min(tileRight, (maxX - 1)));
    (tileBottom = ::System::Math::Min(tileBottom, (maxY - 1)));
    {
        int32_t y = tileTop;
        for (; (y <= tileBottom); (y++))
        {
            {
                int32_t x = tileLeft;
                for (; (x <= tileRight); (x++))
                {
                    if ((this->HoleMap->ArrayTileMap->at(x, y, 0) >= 0))
                    {
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

auto ::ProjectZ::InGame::Map::Map::get_MapWidth() -> int32_t {
    return ([&]() -> int32_t { auto __t1 = ([&]() -> ::System::Nullable<int32_t> { auto __t2 = this->TileMap->ArrayTileMap; return __t2 != nullptr ? (::System::Nullable<int32_t>)::System::Nullable<int32_t>(__t2->GetLength(0)) : ::System::Nullable<int32_t>{}; }()); return __t1.HasValue ? (int32_t)__t1.Value : 0; }());
}

auto ::ProjectZ::InGame::Map::Map::get_MapHeight() -> int32_t {
    return ([&]() -> int32_t { auto __t1 = ([&]() -> ::System::Nullable<int32_t> { auto __t2 = this->TileMap->ArrayTileMap; return __t2 != nullptr ? (::System::Nullable<int32_t>)::System::Nullable<int32_t>(__t2->GetLength(1)) : ::System::Nullable<int32_t>{}; }()); return __t1.HasValue ? (int32_t)__t1.Value : 0; }());
}

// ---- GameOverPage.cs
auto ::ProjectZ::InGame::Pages::GameOverPage::__ctor(int32_t width, int32_t height) -> ::ProjectZ::InGame::Pages::GameOverPage* {
    this->::ProjectZ::InGame::Interface::InterfacePage::__ctor();
    (this->_pageLayout = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t1->Size = ::Microsoft::Xna::Framework::Point(width, height)); (__t1->Selectable = true); return __t1; }()));
    (this->_layout0 = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t2->Size = ::Microsoft::Xna::Framework::Point(width, 75)); (__t2->ContentAlignment = ::ProjectZ::InGame::Interface::InterfaceElement_Gravities::Bottom); return __t2; }()));
    (this->_gameOverImage = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceImage>())->__ctor_DictAtlasEntry_Point(::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(3149)), ::Microsoft::Xna::Framework::Point::get_Zero()));
    ::ProjectZ::InGame::Interface::InterfaceListLayout* layout1 = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t3 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t3->Size = ::Microsoft::Xna::Framework::Point((width - 10), 55)); return __t3; }());
    ::ProjectZ::InGame::Interface::InterfaceListLayout* layout2 = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t4 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t4->Size = ::Microsoft::Xna::Framework::Point(width, 75)); (__t4->ContentAlignment = ::ProjectZ::InGame::Interface::InterfaceElement_Gravities::Top); (__t4->Selectable = true); return __t4; }());
    this->_pageLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_layout0));
    this->_pageLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(layout1));
    this->_pageLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(layout2));
    this->_layout0->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_gameOverImage));
    layout2->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(([&]() -> ::ProjectZ::InGame::Interface::InterfaceButton* { auto __t6 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceButton>())->__ctor_Point_Point_s_BFunction(::Microsoft::Xna::Framework::Point(85, 20), ::Microsoft::Xna::Framework::Point::get_Zero(), __S(3150), ([&]() { auto __t5 = this; return ::System::Delegate<void(::ProjectZ::InGame::Interface::InterfaceElement*)>::Method((intptr_t)2303, __t5, [__t5](::ProjectZ::InGame::Interface::InterfaceElement* __a0) -> void { __t5->OnClickContinue(__a0); }); }())); (__t6->Margin = ::Microsoft::Xna::Framework::Point(2, 2)); return __t6; }())));
    layout2->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(([&]() -> ::ProjectZ::InGame::Interface::InterfaceButton* { auto __t8 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceButton>())->__ctor_Point_Point_s_BFunction(::Microsoft::Xna::Framework::Point(85, 20), ::Microsoft::Xna::Framework::Point::get_Zero(), __S(3151), ([&]() { auto __t7 = this; return ::System::Delegate<void(::ProjectZ::InGame::Interface::InterfaceElement*)>::Method((intptr_t)2304, __t7, [__t7](::ProjectZ::InGame::Interface::InterfaceElement* __a0) -> void { __t7->OnClickQuit(__a0); }); }())); (__t8->Margin = ::Microsoft::Xna::Framework::Point(2, 2)); return __t8; }())));
    (this->PageLayout = static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_pageLayout));
    return this;
}

auto ::ProjectZ::InGame::Pages::GameOverPage::OnLoad(::System::Collections::Generic::Dictionary<::System::String*, ::System::Object*>* intent) -> void {
    this->_gameOverImage->UpdateSprite(::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(3149)));
    this->PageLayout->Deselect(false);
    this->PageLayout->Select(::ProjectZ::InGame::Interface::InterfaceElement_Directions::Top, false);
    ::ProjectZ::Game1::AudioManager->ResetMusic();
    ::ProjectZ::Game1::AudioManager->SetMusic(2, 0, true);
    ::ProjectZ::Game1::AudioManager->SetMusicVolumeMultiplier(1.0f);
    ::ProjectZ::Game1::AudioManager->PlayMusic(true);
    (this->_pageLayout->Recalculate = true);
    (this->_layout0->Recalculate = true);
    ((this->_layout0->Size).Y = (75 - static_cast<int32_t>((::ProjectZ::InGame::Map::MapManager::Camera->Scale * 2.0f))));
}

auto ::ProjectZ::InGame::Pages::GameOverPage::OnClickContinue(::ProjectZ::InGame::Interface::InterfaceElement* element) -> void {
    ::ProjectZ::Game1::UiPageManager->ClearStack();
    ::ProjectZ::Game1::ScreenManager->ChangeScreen(__S(55));
    ::System::cast<::ProjectZ::InGame::GameSystems::GameOverSystem>(::ProjectZ::Game1::GameManager->GameSystems->get_Item(::System::TypeOf<::ProjectZ::InGame::GameSystems::GameOverSystem>()))->EndSystem();
    ::ProjectZ::Game1::GameManager->RespawnPlayer();
}

auto ::ProjectZ::InGame::Pages::GameOverPage::OnClickQuit(::ProjectZ::InGame::Interface::InterfaceElement* element) -> void {
    ::System::cast<::ProjectZ::InGame::GameSystems::GameOverSystem>(::ProjectZ::Game1::GameManager->GameSystems->get_Item(::System::TypeOf<::ProjectZ::InGame::GameSystems::GameOverSystem>()))->EndSystem();
    ::ProjectZ::Game1::ScreenManager->ChangeScreen(__S(3152));
}

auto ::ProjectZ::InGame::Pages::GameOverPage::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch, ::Microsoft::Xna::Framework::Vector2 position, float scale, float transparency) -> void {
    { auto __t1 = this->PageLayout; if (__t1 != nullptr) { __t1->Draw(spriteBatch, position, scale, transparency); } };
}

// ---- CameraSettingsPage.cs
auto ::ProjectZ::InGame::Pages::CameraSettingsPage::__ctor(int32_t width, int32_t height) -> ::ProjectZ::InGame::Pages::CameraSettingsPage* {
    this->_tooltips = ::System::gc_new<::System::Collections::Generic::List<::System::String*>>();
    this->::ProjectZ::InGame::Interface::InterfacePage::__ctor();
    (this->EnableTooltips = true);
    int32_t buttonWidth = 320;
    int32_t buttonHeight = 14;
    int32_t sliderHeight = 12;
    (this->_cameraOptionsList = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t1->Size = ::Microsoft::Xna::Framework::Point(width, (height - 12))); (__t1->Selectable = true); return __t1; }()));
    this->_cameraOptionsList->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>((::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceLabel>())->__ctor_SpriteFont_s_Point_Point(::ProjectZ::InGame::Graphics::Resources::GameHeaderFont, __S(3244), ::Microsoft::Xna::Framework::Point(buttonWidth, static_cast<int32_t>((static_cast<double>(height) * ::ProjectZ::InGame::Things::Values::MenuHeaderSize))), ::Microsoft::Xna::Framework::Point(0, 0))));
    (this->_contentLayout = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t2->Size = ::Microsoft::Xna::Framework::Point(width, (static_cast<int32_t>((static_cast<double>(height) * ::ProjectZ::InGame::Things::Values::MenuContentSize)) - 12))); (__t2->Selectable = true); (__t2->ContentAlignment = ::ProjectZ::InGame::Interface::InterfaceElement_Gravities::Top); (__t2->Scrollable = true); return __t2; }()));
    (this->_sliderCameraType = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceSlider* { auto __t12 = ([&]() { auto __t3 = __S(3245); auto __t4 = buttonWidth; auto __t5 = sliderHeight; auto __t6 = ::Microsoft::Xna::Framework::Point(1, 2); auto __t7 = 0; auto __t8 = 2; auto __t9 = 1; auto __t10 = ::ProjectZ::InGame::Things::GameSettings::CameraMode; auto __t11 = ::System::Delegate<void(int32_t)>::New({static_cast<::System::Object*>(this)}, [=, this](int32_t number) -> void
        {
            (::ProjectZ::InGame::Things::GameSettings::CameraMode = number);
            (::ProjectZ::Game1::ScaleChanged = true);
            (::ProjectZ::InGame::Map::Camera::SnapCameraTimer = 20.0f);
            this->UpdateCameraSettings(false);
            return;
        }); return (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceSlider>())->__ctor_s_i_i_Point_i_i_i_i_BFunction(__t3, __t4, __t5, __t6, __t7, __t8, __t9, __t10, __t11); }()); (__t12->SetString = ::System::Delegate<::System::String*(int32_t)>::New({static_cast<::System::Object*>(this)}, [=, this](int32_t number) -> ::System::String*
        {
            return this->SetCameraSetting(number);
        })); return __t12; }()));
    (this->_buttonCustomSettings = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceButton>())->__ctor_Point_Point_s_BFunction(::Microsoft::Xna::Framework::Point(buttonWidth, buttonHeight), ::Microsoft::Xna::Framework::Point(1, 2), __S(3246), ::System::Delegate<void(::ProjectZ::InGame::Interface::InterfaceElement*)>::New({}, [=](::ProjectZ::InGame::Interface::InterfaceElement* element) -> void
        {
            ::ProjectZ::Game1::UiPageManager->ChangePage_Type(::System::TypeOf<::ProjectZ::InGame::Pages::CameraCustomPage>());
            return;
        })));
    (this->_toggleModernFogOfWar = ([&]() { auto __t13 = ::Microsoft::Xna::Framework::Point(buttonWidth, buttonHeight); auto __t14 = ::Microsoft::Xna::Framework::Point(5, 2); auto __t15 = __S(3247); auto __t16 = ::ProjectZ::InGame::Things::GameSettings::ModernFogEnabled; auto __t17 = ::System::Delegate<void(bool)>::New({}, [=](bool newState) -> void
        {
            (::ProjectZ::InGame::Things::GameSettings::ModernFogEnabled = newState);
            return;
        }); auto __t18 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); auto __t19 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); return ::ProjectZ::InGame::Interface::InterfaceToggle::GetToggleButton(__t13, __t14, __t15, __t16, __t17, __t18, __t19); }()));
    (this->_toggleModernFogDungeon = ([&]() { auto __t20 = ::Microsoft::Xna::Framework::Point(buttonWidth, buttonHeight); auto __t21 = ::Microsoft::Xna::Framework::Point(5, 2); auto __t22 = __S(3248); auto __t23 = ::ProjectZ::InGame::Things::GameSettings::ModernFogDungeon; auto __t24 = ::System::Delegate<void(bool)>::New({}, [=](bool newState) -> void
        {
            (::ProjectZ::InGame::Things::GameSettings::ModernFogDungeon = newState);
            return;
        }); auto __t25 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); auto __t26 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); return ::ProjectZ::InGame::Interface::InterfaceToggle::GetToggleButton(__t20, __t21, __t22, __t23, __t24, __t25, __t26); }()));
    (this->_sliderFogEdgeSharp = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceSlider* { auto __t36 = ([&]() { auto __t27 = __S(3249); auto __t28 = buttonWidth; auto __t29 = sliderHeight; auto __t30 = ::Microsoft::Xna::Framework::Point(1, 2); auto __t31 = 1; auto __t32 = 100; auto __t33 = 1; auto __t34 = static_cast<int32_t>(::System::MathF::Round((::ProjectZ::InGame::Things::GameSettings::ModernFogSharp * 100.0f))); auto __t35 = ::System::Delegate<void(int32_t)>::New({}, [=](int32_t number) -> void
        {
            (::ProjectZ::InGame::Things::GameSettings::ModernFogSharp = static_cast<float>((static_cast<double>(number) * 0.01)));
            return;
        }); return (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceSlider>())->__ctor_s_i_i_Point_i_i_i_i_BFunction(__t27, __t28, __t29, __t30, __t31, __t32, __t33, __t34, __t35); }()); (__t36->SetString = ::System::Delegate<::System::String*(int32_t)>::New({static_cast<::System::Object*>(this)}, [=, this](int32_t number) -> ::System::String*
        {
            return this->SetPercentageValueText(number);
        })); return __t36; }()));
    (this->_sliderFogOpacity = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceSlider* { auto __t46 = ([&]() { auto __t37 = __S(3250); auto __t38 = buttonWidth; auto __t39 = sliderHeight; auto __t40 = ::Microsoft::Xna::Framework::Point(1, 2); auto __t41 = 0; auto __t42 = 100; auto __t43 = 1; auto __t44 = static_cast<int32_t>(::System::MathF::Round((::ProjectZ::InGame::Things::GameSettings::ModernFogOpacity * 100.0f))); auto __t45 = ::System::Delegate<void(int32_t)>::New({}, [=](int32_t number) -> void
        {
            (::ProjectZ::InGame::Things::GameSettings::ModernFogOpacity = static_cast<float>((static_cast<double>(number) * 0.01)));
            return;
        }); return (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceSlider>())->__ctor_s_i_i_Point_i_i_i_i_BFunction(__t37, __t38, __t39, __t40, __t41, __t42, __t43, __t44, __t45); }()); (__t46->SetString = ::System::Delegate<::System::String*(int32_t)>::New({static_cast<::System::Object*>(this)}, [=, this](int32_t number) -> ::System::String*
        {
            return this->SetPercentageValueText(number);
        })); return __t46; }()));
    (this->_sliderFogFadeTime = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceSlider* { auto __t56 = ([&]() { auto __t47 = __S(3251); auto __t48 = buttonWidth; auto __t49 = sliderHeight; auto __t50 = ::Microsoft::Xna::Framework::Point(1, 2); auto __t51 = 0; auto __t52 = 2000; auto __t53 = 25; auto __t54 = ::ProjectZ::InGame::Things::GameSettings::ModernFogFade; auto __t55 = ::System::Delegate<void(int32_t)>::New({}, [=](int32_t number) -> void
        {
            (::ProjectZ::InGame::Things::GameSettings::ModernFogFade = number);
            return;
        }); return (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceSlider>())->__ctor_s_i_i_Point_i_i_i_i_BFunction(__t47, __t48, __t49, __t50, __t51, __t52, __t53, __t54, __t55); }()); (__t56->SetString = ::System::Delegate<::System::String*(int32_t)>::New({static_cast<::System::Object*>(this)}, [=, this](int32_t number) -> ::System::String*
        {
            return this->ModernFogFadeTimeAdjustment(number);
        })); return __t56; }()));
    (this->_sliderCameraBorder = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceSlider* { auto __t66 = ([&]() { auto __t57 = __S(3252); auto __t58 = buttonWidth; auto __t59 = sliderHeight; auto __t60 = ::Microsoft::Xna::Framework::Point(1, 2); auto __t61 = 0; auto __t62 = 2; auto __t63 = 1; auto __t64 = ::ProjectZ::InGame::Things::GameSettings::ClassicBorder; auto __t65 = ::System::Delegate<void(int32_t)>::New({}, [=](int32_t number) -> void
        {
            (::ProjectZ::InGame::Things::GameSettings::ClassicBorder = number);
            (::ProjectZ::Game1::ScaleChanged = true);
            (::ProjectZ::InGame::Map::Camera::SnapCameraTimer = 20.0f);
            return;
        }); return (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceSlider>())->__ctor_s_i_i_Point_i_i_i_i_BFunction(__t57, __t58, __t59, __t60, __t61, __t62, __t63, __t64, __t65); }()); (__t66->SetString = ::System::Delegate<::System::String*(int32_t)>::New({static_cast<::System::Object*>(this)}, [=, this](int32_t number) -> ::System::String*
        {
            return this->ClassicBorderAdjustment(number);
        })); return __t66; }()));
    (this->_sliderBorderOpacity = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceSlider* { auto __t76 = ([&]() { auto __t67 = __S(3253); auto __t68 = buttonWidth; auto __t69 = sliderHeight; auto __t70 = ::Microsoft::Xna::Framework::Point(1, 2); auto __t71 = 0; auto __t72 = 100; auto __t73 = 5; auto __t74 = static_cast<int32_t>(::System::MathF::Round((::ProjectZ::InGame::Things::GameSettings::ClassicAlpha * 100.0f))); auto __t75 = ::System::Delegate<void(int32_t)>::New({}, [=](int32_t number) -> void
        {
            (::ProjectZ::InGame::Things::GameSettings::ClassicAlpha = static_cast<float>((static_cast<double>(number) * 0.01)));
            return;
        }); return (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceSlider>())->__ctor_s_i_i_Point_i_i_i_i_BFunction(__t67, __t68, __t69, __t70, __t71, __t72, __t73, __t74, __t75); }()); (__t76->SetString = ::System::Delegate<::System::String*(int32_t)>::New({static_cast<::System::Object*>(this)}, [=, this](int32_t number) -> ::System::String*
        {
            return this->SetPercentageValueText(number);
        })); return __t76; }()));
    (this->_sliderBorderBias = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceSlider* { auto __t86 = ([&]() { auto __t77 = __S(3254); auto __t78 = buttonWidth; auto __t79 = sliderHeight; auto __t80 = ::Microsoft::Xna::Framework::Point(1, 2); auto __t81 = 0; auto __t82 = 2; auto __t83 = 1; auto __t84 = ::ProjectZ::InGame::Things::GameSettings::ClassicBias; auto __t85 = ::System::Delegate<void(int32_t)>::New({}, [=](int32_t number) -> void
        {
            (::ProjectZ::InGame::Things::GameSettings::ClassicBias = number);
            return;
        }); return (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceSlider>())->__ctor_s_i_i_Point_i_i_i_i_BFunction(__t77, __t78, __t79, __t80, __t81, __t82, __t83, __t84, __t85); }()); (__t86->SetString = ::System::Delegate<::System::String*(int32_t)>::New({static_cast<::System::Object*>(this)}, [=, this](int32_t number) -> ::System::String*
        {
            return this->ClassicBorderBiasAdjustment(number);
        })); return __t86; }()));
    (this->_toggleClassicScrolling = ([&]() { auto __t87 = ::Microsoft::Xna::Framework::Point(buttonWidth, buttonHeight); auto __t88 = ::Microsoft::Xna::Framework::Point(5, 2); auto __t89 = __S(3255); auto __t90 = ::ProjectZ::InGame::Things::GameSettings::ClassicScrolling; auto __t91 = ::System::Delegate<void(bool)>::New({}, [=](bool newState) -> void
        {
            (::ProjectZ::InGame::Things::GameSettings::ClassicScrolling = newState);
            (::ProjectZ::Game1::ScaleChanged = true);
            (::ProjectZ::InGame::Map::Camera::SnapCameraTimer = 20.0f);
            return;
        }); auto __t92 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); auto __t93 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); return ::ProjectZ::InGame::Interface::InterfaceToggle::GetToggleButton(__t87, __t88, __t89, __t90, __t91, __t92, __t93); }()));
    (this->_toggleClassicScaling = ([&]() { auto __t94 = ::Microsoft::Xna::Framework::Point(buttonWidth, buttonHeight); auto __t95 = ::Microsoft::Xna::Framework::Point(5, 2); auto __t96 = __S(3256); auto __t97 = ::ProjectZ::InGame::Things::GameSettings::ClassicScaling; auto __t98 = ::System::Delegate<void(bool)>::New({}, [=](bool newState) -> void
        {
            (::ProjectZ::InGame::Things::GameSettings::ClassicScaling = newState);
            (::ProjectZ::Game1::ScaleChanged = true);
            (::ProjectZ::InGame::Map::Camera::SnapCameraTimer = 20.0f);
            return;
        }); auto __t99 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); auto __t100 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); return ::ProjectZ::InGame::Interface::InterfaceToggle::GetToggleButton(__t94, __t95, __t96, __t97, __t98, __t99, __t100); }()));
    (this->_toggleClassicItemDrops = ([&]() { auto __t101 = ::Microsoft::Xna::Framework::Point(buttonWidth, buttonHeight); auto __t102 = ::Microsoft::Xna::Framework::Point(5, 2); auto __t103 = __S(3257); auto __t104 = ::ProjectZ::InGame::Things::GameSettings::ClassicItemDrop; auto __t105 = ::System::Delegate<void(bool)>::New({}, [=](bool newState) -> void
        {
            (::ProjectZ::InGame::Things::GameSettings::ClassicItemDrop = newState);
            return;
        }); auto __t106 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); auto __t107 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); return ::ProjectZ::InGame::Interface::InterfaceToggle::GetToggleButton(__t101, __t102, __t103, __t104, __t105, __t106, __t107); }()));
    (this->_toggleCameraLock = ([&]() { auto __t108 = ::Microsoft::Xna::Framework::Point(buttonWidth, buttonHeight); auto __t109 = ::Microsoft::Xna::Framework::Point(5, 2); auto __t110 = __S(3258); auto __t111 = ::ProjectZ::InGame::Things::GameSettings::CameraLock; auto __t112 = ::System::Delegate<void(bool)>::New({static_cast<::System::Object*>(this)}, [=, this](bool newState) -> void
        {
            (::ProjectZ::InGame::Things::GameSettings::CameraLock = newState);
            this->ReloadVirtualController();
            return;
        }); auto __t113 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); auto __t114 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); return ::ProjectZ::InGame::Interface::InterfaceToggle::GetToggleButton(__t108, __t109, __t110, __t111, __t112, __t113, __t114); }()));
    (this->_toggleCameraSmooth = ([&]() { auto __t115 = ::Microsoft::Xna::Framework::Point(buttonWidth, buttonHeight); auto __t116 = ::Microsoft::Xna::Framework::Point(5, 2); auto __t117 = __S(3259); auto __t118 = ::ProjectZ::InGame::Things::GameSettings::SmoothCamera; auto __t119 = ::System::Delegate<void(bool)>::New({}, [=](bool newState) -> void
        {
            (::ProjectZ::InGame::Things::GameSettings::SmoothCamera = newState);
            return;
        }); auto __t120 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); auto __t121 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); return ::ProjectZ::InGame::Interface::InterfaceToggle::GetToggleButton(__t115, __t116, __t117, __t118, __t119, __t120, __t121); }()));
    (this->_bottomBar = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t122 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t122->Size = ::Microsoft::Xna::Framework::Point(width, static_cast<int32_t>((static_cast<double>(height) * ::ProjectZ::InGame::Things::Values::MenuFooterSize)))); (__t122->Selectable = true); (__t122->HorizontalMode = true); return __t122; }()));
    this->_bottomBar->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>((::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceButton>())->__ctor_Point_Point_s_BFunction(::Microsoft::Xna::Framework::Point(100, 18), ::Microsoft::Xna::Framework::Point(2, 4), __S(3197), ::System::Delegate<void(::ProjectZ::InGame::Interface::InterfaceElement*)>::New({}, [=](::ProjectZ::InGame::Interface::InterfaceElement* element) -> void
        {
            ::ProjectZ::Game1::UiPageManager->PopPage(static_cast<::System::Collections::Generic::Dictionary<::System::String*, ::System::Object*>*>(nullptr), ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::RightToLeft, ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::RightToLeft, false);
            return;
        }))));
    this->_cameraOptionsList->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_contentLayout));
    this->_cameraOptionsList->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_bottomBar));
    (this->PageLayout = static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_cameraOptionsList));
    this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_sliderCameraType));
    this->UpdateCameraSettings(true);
    this->UpdateInterfaceColors();
    return this;
}

auto ::ProjectZ::InGame::Pages::CameraSettingsPage::SetCameraActiveType(int32_t value) -> void {
    this->_sliderCameraType->SetValue(value);
}

auto ::ProjectZ::InGame::Pages::CameraSettingsPage::SetModernFogEnabled(bool state) -> void {
    this->_toggleModernFogOfWar->get_Toggle()->SetValue(state);
}

auto ::ProjectZ::InGame::Pages::CameraSettingsPage::SetModernFogDungeons(bool state) -> void {
    this->_toggleModernFogDungeon->get_Toggle()->SetValue(state);
}

auto ::ProjectZ::InGame::Pages::CameraSettingsPage::SetModernFogSharpness(int32_t value) -> void {
    this->_sliderFogEdgeSharp->SetValue(value);
}

auto ::ProjectZ::InGame::Pages::CameraSettingsPage::SetModernFogOpacity(int32_t value) -> void {
    this->_sliderFogOpacity->SetValue(value);
}

auto ::ProjectZ::InGame::Pages::CameraSettingsPage::SetModernFogFadeTime(int32_t value) -> void {
    this->_sliderFogFadeTime->SetValue(value);
}

auto ::ProjectZ::InGame::Pages::CameraSettingsPage::SetClassicCamBorder(int32_t value) -> void {
    this->_sliderCameraBorder->SetValue(value);
}

auto ::ProjectZ::InGame::Pages::CameraSettingsPage::SetClassicBorderAlpha(int32_t value) -> void {
    this->_sliderBorderOpacity->SetValue(value);
}

auto ::ProjectZ::InGame::Pages::CameraSettingsPage::SetClassicBorderBias(int32_t value) -> void {
    this->_sliderBorderBias->SetValue(value);
}

auto ::ProjectZ::InGame::Pages::CameraSettingsPage::SetClassicScrolling(bool state) -> void {
    this->_toggleClassicScrolling->get_Toggle()->SetValue(state);
}

auto ::ProjectZ::InGame::Pages::CameraSettingsPage::SetClassicScaleLock(bool state) -> void {
    this->_toggleClassicScaling->get_Toggle()->SetValue(state);
}

auto ::ProjectZ::InGame::Pages::CameraSettingsPage::SetClassicItemDrops(bool state) -> void {
    this->_toggleClassicItemDrops->get_Toggle()->SetValue(state);
}

auto ::ProjectZ::InGame::Pages::CameraSettingsPage::SetCameraLock(bool state) -> void {
    this->_toggleCameraLock->get_Toggle()->SetValue(state);
}

auto ::ProjectZ::InGame::Pages::CameraSettingsPage::SetCameraSmoothCam(bool state) -> void {
    this->_toggleCameraSmooth->get_Toggle()->SetValue(state);
}

auto ::ProjectZ::InGame::Pages::CameraSettingsPage::SetCameraSetting(int32_t number) -> ::System::String* {
    (::ProjectZ::Game1::ScaleChanged = true);
    this->UpdateInterfaceColors();
    return ::System::String::Concat(__S(61), ([&]() -> ::System::String* {  auto __t1 = number; {  if ((__t1 == 0)) return ::ProjectZ::Game1::LanguageManager->GetString(__S(3260), __S(38), false, false); } {  if ((__t1 == 1)) return ::ProjectZ::Game1::LanguageManager->GetString(__S(3261), __S(38), false, false); } {  if ((__t1 == 2)) return ::ProjectZ::Game1::LanguageManager->GetString(__S(3262), __S(38), false, false); } {  if (true) return static_cast<::System::String*>(::System::throw_expr(static_cast<::System::Exception*>(::System::gc_new<::System::Runtime::CompilerServices::SwitchExpressionException>()))); } return ::System::switch_fail<::System::String*>(); }()));
}

auto ::ProjectZ::InGame::Pages::CameraSettingsPage::UpdateCameraSettings(bool firstRun) -> void {
    if (((!firstRun) && (this->_lastCameraSetting == ::ProjectZ::InGame::Things::GameSettings::CameraMode)))
    {
        return;
    }
    this->_tooltips->Clear();
    this->_tooltips->Add(__S(3263));
    this->_contentLayout->RemoveElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_buttonCustomSettings));
    this->_contentLayout->RemoveElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_toggleModernFogOfWar));
    this->_contentLayout->RemoveElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_toggleModernFogDungeon));
    this->_contentLayout->RemoveElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_sliderFogEdgeSharp));
    this->_contentLayout->RemoveElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_sliderFogOpacity));
    this->_contentLayout->RemoveElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_sliderFogFadeTime));
    this->_contentLayout->RemoveElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_sliderCameraBorder));
    this->_contentLayout->RemoveElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_sliderBorderOpacity));
    this->_contentLayout->RemoveElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_sliderBorderBias));
    this->_contentLayout->RemoveElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_toggleClassicScrolling));
    this->_contentLayout->RemoveElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_toggleClassicScaling));
    this->_contentLayout->RemoveElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_toggleClassicItemDrops));
    this->_contentLayout->RemoveElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_toggleCameraLock));
    this->_contentLayout->RemoveElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_toggleCameraSmooth));
    if ((::ProjectZ::InGame::Things::GameSettings::CameraMode == 0))
    {
        this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_toggleModernFogOfWar));
        this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_toggleModernFogDungeon));
        this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_sliderFogEdgeSharp));
        this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_sliderFogOpacity));
        this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_sliderFogFadeTime));
        this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_toggleCameraLock));
        this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_toggleCameraSmooth));
        this->_tooltips->Add(__S(3264));
        this->_tooltips->Add(__S(3265));
        this->_tooltips->Add(__S(3266));
        this->_tooltips->Add(__S(3267));
        this->_tooltips->Add(__S(3268));
        this->_tooltips->Add(__S(3269));
        this->_tooltips->Add(__S(3270));
    }
    else
    {
        if ((::ProjectZ::InGame::Things::GameSettings::CameraMode == 1))
        {
            this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_sliderCameraBorder));
            this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_sliderBorderOpacity));
            this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_sliderBorderBias));
            this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_toggleClassicScrolling));
            this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_toggleClassicScaling));
            this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_toggleClassicItemDrops));
            this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_toggleCameraSmooth));
            this->_tooltips->Add(__S(3271));
            this->_tooltips->Add(__S(3272));
            this->_tooltips->Add(__S(3273));
            this->_tooltips->Add(__S(3274));
            this->_tooltips->Add(__S(3275));
            this->_tooltips->Add(__S(3276));
            this->_tooltips->Add(__S(3270));
        }
        else
        {
            if ((::ProjectZ::InGame::Things::GameSettings::CameraMode == 2))
            {
                this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_buttonCustomSettings));
                this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_toggleModernFogOfWar));
                this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_toggleModernFogDungeon));
                this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_sliderFogEdgeSharp));
                this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_sliderFogOpacity));
                this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_sliderFogFadeTime));
                this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_sliderCameraBorder));
                this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_sliderBorderOpacity));
                this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_sliderBorderBias));
                this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_toggleClassicScrolling));
                this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_toggleClassicScaling));
                this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_toggleClassicItemDrops));
                this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_toggleCameraLock));
                this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_toggleCameraSmooth));
                this->_tooltips->Add(__S(3277));
                this->_tooltips->Add(__S(3264));
                this->_tooltips->Add(__S(3265));
                this->_tooltips->Add(__S(3266));
                this->_tooltips->Add(__S(3267));
                this->_tooltips->Add(__S(3268));
                this->_tooltips->Add(__S(3271));
                this->_tooltips->Add(__S(3272));
                this->_tooltips->Add(__S(3273));
                this->_tooltips->Add(__S(3274));
                this->_tooltips->Add(__S(3275));
                this->_tooltips->Add(__S(3276));
                this->_tooltips->Add(__S(3269));
                this->_tooltips->Add(__S(3270));
            }
        }
    }
    (this->_lastCameraSetting = ::ProjectZ::InGame::Things::GameSettings::CameraMode);
}

auto ::ProjectZ::InGame::Pages::CameraSettingsPage::Update(::ProjectZ::InGame::Controls::CButtons pressedButtons, ::Microsoft::Xna::Framework::GameTime* gameTime) -> void {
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

auto ::ProjectZ::InGame::Pages::CameraSettingsPage::OnLoad(::System::Collections::Generic::Dictionary<::System::String*, ::System::Object*>* intent) -> void {
    this->_bottomBar->Deselect(false);
    this->_bottomBar->Select(::ProjectZ::InGame::Interface::InterfaceElement_Directions::Left, false);
    this->_bottomBar->Deselect(false);
    this->PageLayout->Deselect(false);
    this->PageLayout->Select(::ProjectZ::InGame::Interface::InterfaceElement_Directions::Top, false);
}

auto ::ProjectZ::InGame::Pages::CameraSettingsPage::ReloadVirtualController() -> void {
    if (::ProjectZ::Game1::get_PlatformInput()->get_HasTouchInput())
    {
        ::ProjectZ::InGame::Controls::VirtualController::Initialize(::ProjectZ::Game1::WindowWidth, ::ProjectZ::Game1::WindowHeight, ::System::Nullable<bool>((bool)(true)));
    }
}

auto ::ProjectZ::InGame::Pages::CameraSettingsPage::UpdateInterfaceColors() -> void {
    bool modern = (::ProjectZ::InGame::Things::GameSettings::CameraMode != 1);
    bool classic = (::ProjectZ::InGame::Things::GameSettings::CameraMode != 0);
    this->_toggleCameraLock->ToggleElementColors(modern);
    this->_toggleClassicScaling->ToggleElementColors(classic);
    this->_sliderCameraBorder->ToggleSliderColors(classic);
    this->_sliderBorderOpacity->ToggleSliderColors(classic);
    this->_sliderBorderBias->ToggleSliderColors(classic);
}

auto ::ProjectZ::InGame::Pages::CameraSettingsPage::SetPercentageValueText(int32_t number) -> ::System::String* {
    return ::System::String::Concat(::System::String::Concat(__S(61), ::System::ToStr(number)), __S(3203));
}

auto ::ProjectZ::InGame::Pages::CameraSettingsPage::ModernFogFadeTimeAdjustment(int32_t number) -> ::System::String* {
    return ::System::String::Concat(::System::String::Concat(__S(61), ::System::ToStr(number)), __S(3278));
}

auto ::ProjectZ::InGame::Pages::CameraSettingsPage::ClassicBorderAdjustment(int32_t number) -> ::System::String* {
    return ::System::String::Concat(__S(61), ([&]() -> ::System::String* {  auto __t1 = number; {  if ((__t1 == 0)) return ::ProjectZ::Game1::LanguageManager->GetString(__S(3279), __S(38), false, false); } {  if ((__t1 == 1)) return ::ProjectZ::Game1::LanguageManager->GetString(__S(3280), __S(38), false, false); } {  if ((__t1 == 2)) return ::ProjectZ::Game1::LanguageManager->GetString(__S(3281), __S(38), false, false); } {  if (true) return ::ProjectZ::Game1::LanguageManager->GetString(__S(3279), __S(38), false, false); } return ::System::switch_fail<::System::String*>(); }()));
}

auto ::ProjectZ::InGame::Pages::CameraSettingsPage::ClassicBorderBiasAdjustment(int32_t number) -> ::System::String* {
    return ::System::String::Concat(__S(61), ([&]() -> ::System::String* {  auto __t1 = number; {  if ((__t1 == 0)) return ::ProjectZ::Game1::LanguageManager->GetString(__S(3282), __S(38), false, false); } {  if ((__t1 == 1)) return ::ProjectZ::Game1::LanguageManager->GetString(__S(3283), __S(38), false, false); } {  if ((__t1 == 2)) return ::ProjectZ::Game1::LanguageManager->GetString(__S(3284), __S(38), false, false); } {  if (true) return ::ProjectZ::Game1::LanguageManager->GetString(__S(3282), __S(38), false, false); } return ::System::switch_fail<::System::String*>(); }()));
}

auto ::ProjectZ::InGame::Pages::CameraSettingsPage::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch, ::Microsoft::Xna::Framework::Vector2 position, float height, float alpha) -> void {
    this->::ProjectZ::InGame::Interface::InterfacePage::Draw(spriteBatch, position, height, alpha);
    if (this->_showTooltip)
    {
        ::System::String* tooltipText = ::ProjectZ::InGame::Interface::PageTooltip::GetTooltipIndex(this->_cameraOptionsList, this->_contentLayout, this->_tooltips);
        ::ProjectZ::InGame::Interface::PageTooltip::Draw(spriteBatch, tooltipText);
    }
}


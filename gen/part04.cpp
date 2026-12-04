// Generated. Do not edit.
#include "types_impl.h"
// ---- Box.cs
::ProjectZ::Base::Box::Box(float x, float y, float z, float width, float height, float depth) {
    (this->X = x);
    (this->Y = y);
    (this->Z = z);
    (this->Width = width);
    (this->Height = height);
    (this->Depth = depth);
}

::ProjectZ::Base::Box::Box(::Microsoft::Xna::Framework::Vector3 position, ::Microsoft::Xna::Framework::Vector3 size) {
    (this->X = (position).X);
    (this->Y = (position).Y);
    (this->Z = (position).Z);
    (this->Width = (size).X);
    (this->Height = (size).Y);
    (this->Depth = (size).Z);
}

auto ::ProjectZ::Base::Box::Rectangle() -> ::ProjectZ::Base::RectangleF {
    return ::ProjectZ::Base::RectangleF(this->X, this->Y, this->Width, this->Height);
}

auto ::ProjectZ::Base::Box::Intersects(::ProjectZ::Base::Box value) -> bool {
    return (((((((value).get_Left() < this->get_Right()) && (this->get_Left() < (value).get_Right())) && ((value).get_Back() < this->get_Front())) && (this->get_Back() < (value).get_Front())) && ((value).get_Bottom() < this->get_Top())) && (this->get_Bottom() < (value).get_Top()));
}

auto ::ProjectZ::Base::Box::Contains_Box(::ProjectZ::Base::Box value) -> bool {
    return ((((((this->get_Left() <= (value).get_Left()) && ((value).get_Right() <= this->get_Right())) && (this->get_Back() <= (value).get_Back())) && ((value).get_Front() <= this->get_Front())) && (this->get_Bottom() <= (value).get_Bottom())) && ((value).get_Top() <= this->get_Top()));
}

auto ::ProjectZ::Base::Box::Contains_Vector2(::Microsoft::Xna::Framework::Vector2 value) -> bool {
    return ((((this->get_Left() <= (value).X) && ((value).X <= this->get_Right())) && (this->get_Back() <= (value).Y)) && ((value).Y <= this->get_Front()));
}

auto ::ProjectZ::Base::Box::Equals(::System::Object* obj) -> bool {
    ::ProjectZ::Base::Box box{};
    return ((((((((((((((::System::try_unbox<::ProjectZ::Base::Box>(obj, box)) && (this->X == (box).X)) && (this->Y == (box).Y)) && (this->Z == (box).Z)) && (this->Width == (box).Width)) && (this->Height == (box).Height)) && (this->Depth == (box).Depth)) && (this->get_Left() == (box).get_Left())) && (this->get_Right() == (box).get_Right())) && (this->get_Back() == (box).get_Back())) && (this->get_Front() == (box).get_Front())) && (this->get_Top() == (box).get_Top())) && (this->get_Bottom() == (box).get_Bottom())) && (this->get_Center()).Equals((box).get_Center()));
}

auto ::ProjectZ::Base::Box::GetHashCode() -> int32_t {
    ::System::HashCode hash = ::System::HashCode{};
    (hash).Add<float>(this->X);
    (hash).Add<float>(this->Y);
    (hash).Add<float>(this->Z);
    (hash).Add<float>(this->Width);
    (hash).Add<float>(this->Height);
    (hash).Add<float>(this->Depth);
    (hash).Add<float>(this->get_Left());
    (hash).Add<float>(this->get_Right());
    (hash).Add<float>(this->get_Back());
    (hash).Add<float>(this->get_Front());
    (hash).Add<float>(this->get_Top());
    (hash).Add<float>(this->get_Bottom());
    (hash).Add<::Microsoft::Xna::Framework::Vector2>(this->get_Center());
    return (hash).ToHashCode();
}

auto ::ProjectZ::Base::Box::op_Equality(::ProjectZ::Base::Box a, ::ProjectZ::Base::Box b) -> bool {
    return (((((((a).X == (b).X) && ((a).Y == (b).Y)) && ((a).Z == (b).Z)) && ((a).Width == (b).Width)) && ((a).Height == (b).Height)) && ((a).Depth == (b).Depth));
}

auto ::ProjectZ::Base::Box::op_Inequality(::ProjectZ::Base::Box a, ::ProjectZ::Base::Box b) -> bool {
    return ((((((a).X != (b).X) || ((a).Y != (b).Y)) || (((a).Z != (b).Z) && ((a).Width != (b).Width))) || ((a).Height != (b).Height)) || ((a).Depth != (b).Depth));
}

auto ::ProjectZ::Base::Box::get_IsEmpty() -> bool {
    return (((this->Width <= 0.0f) || (this->Height <= 0.0f)) || (this->Depth <= 0.0f));
}

auto ::ProjectZ::Base::Box::get_Left() -> float {
    return this->X;
}

auto ::ProjectZ::Base::Box::get_Right() -> float {
    return (this->X + this->Width);
}

auto ::ProjectZ::Base::Box::get_Back() -> float {
    return this->Y;
}

auto ::ProjectZ::Base::Box::get_Front() -> float {
    return (this->Y + this->Height);
}

auto ::ProjectZ::Base::Box::get_Top() -> float {
    return (this->Z + this->Depth);
}

auto ::ProjectZ::Base::Box::get_Bottom() -> float {
    return this->Z;
}

auto ::ProjectZ::Base::Box::get_Center() -> ::Microsoft::Xna::Framework::Vector2 {
    return ::Microsoft::Xna::Framework::Vector2((this->X + (this->Width / 2.0f)), (this->Y + (this->Height / 2.0f)));
}

// ---- SheetAnimator.cs
auto ::ProjectZ::InGame::GameObjects::Base::SheetAnimator::Update() -> void {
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
        }
    }
    if (((!this->IsPlaying) && !::System::String::op_Equality(this->Animations->get_Item(this->_currentAnimation)->NextAnimation, static_cast<::System::String*>(nullptr))))
    {
        this->Play_s(this->Animations->get_Item(this->_currentAnimation)->NextAnimation);
    }
}

auto ::ProjectZ::InGame::GameObjects::Base::SheetAnimator::ResetFrameCounter() -> void {
    (this->_frameCounter = 0.0);
}

auto ::ProjectZ::InGame::GameObjects::Base::SheetAnimator::SetFrame(int32_t frame) -> void {
    if ((frame < this->Animations->get_Item(this->_currentAnimation)->Frames->get_Length()))
    {
        this->set_CurrentFrameIndex(frame);
    }
}

auto ::ProjectZ::InGame::GameObjects::Base::SheetAnimator::SetTime(double time_) -> void {
    (this->_frameCounter = time_);
}

auto ::ProjectZ::InGame::GameObjects::Base::SheetAnimator::GetAnimationIndex(::System::String* animationId) -> int32_t {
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

auto ::ProjectZ::InGame::GameObjects::Base::SheetAnimator::Play_i(int32_t animationId) -> void {
    if ((((this->_currentAnimation == animationId) && this->IsPlaying) || (animationId < 0)))
    {
        return;
    }
    (this->IsPlaying = true);
    (this->_currentAnimation = animationId);
    this->set_CurrentFrameIndex(0);
    (this->_currentLoop = 0);
    (this->_frameCounter = 0.0);
}

auto ::ProjectZ::InGame::GameObjects::Base::SheetAnimator::Play_s(::System::String* animationId) -> void {
    this->Play_i(this->GetAnimationIndex(animationId));
}

auto ::ProjectZ::InGame::GameObjects::Base::SheetAnimator::Stop() -> void {
    (this->IsPlaying = false);
    this->set_CurrentFrameIndex(0);
    (this->_currentLoop = 0);
}

auto ::ProjectZ::InGame::GameObjects::Base::SheetAnimator::Pause() -> void {
    (this->IsPlaying = false);
}

auto ::ProjectZ::InGame::GameObjects::Base::SheetAnimator::Continue() -> void {
    (this->IsPlaying = true);
}

auto ::ProjectZ::InGame::GameObjects::Base::SheetAnimator::get_CurrentAnimation() -> ::ProjectZ::InGame::GameObjects::Base::SheetAnimation* {
    return this->Animations->get_Item(this->_currentAnimation);
}

auto ::ProjectZ::InGame::GameObjects::Base::SheetAnimator::get_CurrentFrame() -> ::ProjectZ::InGame::GameObjects::Base::AFrame* {
    return this->Animations->get_Item(this->_currentAnimation)->Frames->at(this->get_CurrentFrameIndex());
}

auto ::ProjectZ::InGame::GameObjects::Base::SheetAnimator::get_CurrentFrameIndex() -> int32_t {
    return this->_currentFrameIndex;
}

void ::ProjectZ::InGame::GameObjects::Base::SheetAnimator::set_CurrentFrameIndex(int32_t value) {
    (this->_currentFrameIndex = value);
    { auto __t1 = this->OnFrameChange; if (__t1 != nullptr) { __t1->Invoke(); } };
}

auto ::ProjectZ::InGame::GameObjects::Base::SheetAnimator::get_FrameCounter() -> double {
    return this->_frameCounter;
}

// ---- BodyCollisionComponent.cs
auto ::ProjectZ::InGame::GameObjects::Base::Components::BodyCollisionComponent::__ctor(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* body, ::ProjectZ::InGame::Things::Values_CollisionTypes collisionType) -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyCollisionComponent* {
    this->IsActive = true;
    this->::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::__ctor_0();
    (this->Body = body);
    (this->CollisionType = collisionType);
    (this->Collision = ([&]() { auto __t1 = this; return ::System::Delegate<bool(::ProjectZ::Base::Box, int32_t, int32_t, ::ProjectZ::Base::Box&)>::Method((intptr_t)25, __t1, [__t1](::ProjectZ::Base::Box __a0, int32_t __a1, int32_t __a2, ::ProjectZ::Base::Box& __a3) -> bool { return __t1->IsColliding(__a0, __a1, __a2, __a3); }); }()));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::BodyCollisionComponent::IsColliding(::ProjectZ::Base::Box box, int32_t dir, int32_t level, ::ProjectZ::Base::Box& collidingBox) -> bool {
    if (((!this->IsActive) || (!(box).Intersects(this->Body->BodyBox->Box))))
    {
        return false;
    }
    (collidingBox = this->Body->BodyBox->Box);
    return true;
}

// ---- DamageFieldComponent.cs
auto ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::__ctor(::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* collisionBox, ::ProjectZ::InGame::Things::HitType hitType, int32_t damageStrength) -> ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent* {
    this->Direction = -1;
    this->OverrideCooldown = 0.0;
    this->IsActive = true;
    this->Unblockable = false;
    this->PushMultiplier = 1.85f;
    this->DashPushMultiplier = 1.85f;
    this->::ProjectZ::InGame::GameObjects::Base::Components::Component::__ctor();
    (this->CollisionBox = collisionBox);
    (this->HitType = hitType);
    (this->Strength = damageStrength);
    (this->OnDamage = ([&]() { auto __t1 = this; return ::System::Delegate<bool()>::Method((intptr_t)30, __t1, [__t1]() -> bool { return __t1->DamagePlayer(); }); }()));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::DamagePlayer() -> bool {
    ::ProjectZ::InGame::GameObjects::ObjLink* Link = ::ProjectZ::InGame::Map::MapManager::ObjLink;
    if ((Link->HoleFalling == true))
    {
        return false;
    }
    float pushMultiplier = ((Link->get_BootsRunning() || Link->get_BootsWasRunning()) ? this->DashPushMultiplier : this->PushMultiplier);
    (this->DealtDamage = Link->HitPlayer_Box_HitType_i_f_i_d_b_b(this->CollisionBox->Box, this->HitType, this->Strength, pushMultiplier, this->Direction, this->OverrideCooldown, this->Unblockable, this->SingleAxisPush));
    if (this->DealtDamage)
    {
        if ((this->OnDamagedPlayer != static_cast<::System::Delegate<void()>*>(nullptr)))
        {
            this->OnDamagedPlayer->Invoke();
        }
    }
    return this->DealtDamage;
}

// ---- InteractComponent.cs
auto ::ProjectZ::InGame::GameObjects::Base::Components::InteractComponent::__ctor(::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* box, ::System::Delegate<bool()>* interactFunction) -> ::ProjectZ::InGame::GameObjects::Base::Components::InteractComponent* {
    this->IsActive = true;
    this->::ProjectZ::InGame::GameObjects::Base::Components::Component::__ctor();
    (this->BoxInteractable = box);
    (this->InteractFunction = interactFunction);
    return this;
}

// ---- OcarinaListenerComponent.cs
auto ::ProjectZ::InGame::GameObjects::Base::Components::OcarinaListenerComponent::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Base::Components::OcarinaListenerComponent* {
    this->::ProjectZ::InGame::GameObjects::Base::Components::Component::__ctor();
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::OcarinaListenerComponent::__ctor_OcarinaPlayedTemplate(::System::Delegate<void(int32_t)>* ocarinaPlayedFunction) -> ::ProjectZ::InGame::GameObjects::Base::Components::OcarinaListenerComponent* {
    this->::ProjectZ::InGame::GameObjects::Base::Components::Component::__ctor();
    (this->OcarinaPlayedFunction = ocarinaPlayedFunction);
    return this;
}

// ---- ComponentDrawPool.cs
auto ::ProjectZ::InGame::GameObjects::Base::Pools::ComponentDrawPool::__ctor(int32_t width, int32_t height, int32_t tileWidth, int32_t tileHeight) -> ::ProjectZ::InGame::GameObjects::Base::Pools::ComponentDrawPool* {
    this->NoneTiledObjects = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent*>>();
    if ((width <= 0))
    {
        (width = 1);
    }
    if ((height <= 0))
    {
        (height = 1);
    }
    int32_t tWidth = (width * 16);
    int32_t tHeight = (height * 16);
    (this->TileWidth = tileWidth);
    (this->TileHeight = tileHeight);
    (this->ComponentTiles = ::System::Array2<::ProjectZ::InGame::GameObjects::Base::Pools::ComponentDrawPool_DrawTile*>::New(static_cast<int32_t>(::System::Math::Ceiling(static_cast<double>((static_cast<float>(tWidth) / static_cast<float>(this->TileWidth))))), static_cast<int32_t>(::System::Math::Ceiling(static_cast<double>((static_cast<float>(tHeight) / static_cast<float>(this->TileHeight)))))));
    {
        int32_t y = 0;
        for (; (y < this->ComponentTiles->GetLength(1)); (y++))
        {
            {
                int32_t x = 0;
                for (; (x < this->ComponentTiles->GetLength(0)); (x++))
                {
                    (this->ComponentTiles->at(x, y) = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Pools::ComponentDrawPool_DrawTile>())->__ctor());
                }
            }
        }
    }
    return this;
}

// [perf-lazytile] DrawTile lists are created on first use.
static inline ::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent*>* __drawTileList(::ProjectZ::InGame::GameObjects::Base::Pools::ComponentDrawPool_DrawTile* t) {
    if (!t->DrawComponents) t->DrawComponents = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent*>>();
    return t->DrawComponents;
}
auto ::ProjectZ::InGame::GameObjects::Base::Pools::ComponentDrawPool::AddEntity(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject) -> void {
    auto __c_gameObject = ::System::gc_new<::System::Cell<::ProjectZ::InGame::GameObjects::Base::GameObject*>>(gameObject);
    if ((static_cast<::System::Object*>(__c_gameObject->v->EntityPosition) == static_cast<::System::Object*>(nullptr)))
    {
        this->NoneTiledObjects->Add(dynamic_cast<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent*>(__c_gameObject->v->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index)));
        return;
    }
    int32_t left = static_cast<int32_t>(((__c_gameObject->v->EntityPosition->get_X() + static_cast<float>((__c_gameObject->v->EntitySize).X)) / static_cast<float>(this->TileWidth)));
    int32_t right = static_cast<int32_t>((((__c_gameObject->v->EntityPosition->get_X() + static_cast<float>((__c_gameObject->v->EntitySize).X)) + static_cast<float>((__c_gameObject->v->EntitySize).Width)) / static_cast<float>(this->TileWidth)));
    int32_t top = static_cast<int32_t>(((__c_gameObject->v->EntityPosition->get_Y() + static_cast<float>((__c_gameObject->v->EntitySize).Y)) / static_cast<float>(this->TileHeight)));
    int32_t bottom = static_cast<int32_t>((((__c_gameObject->v->EntityPosition->get_Y() + static_cast<float>((__c_gameObject->v->EntitySize).Y)) + static_cast<float>((__c_gameObject->v->EntitySize).Height)) / static_cast<float>(this->TileHeight)));
    (left = ::Microsoft::Xna::Framework::MathHelper::Clamp(left, 0, (this->ComponentTiles->GetLength(0) - 1)));
    (right = ::Microsoft::Xna::Framework::MathHelper::Clamp(right, 0, (this->ComponentTiles->GetLength(0) - 1)));
    (top = ::Microsoft::Xna::Framework::MathHelper::Clamp(top, 0, (this->ComponentTiles->GetLength(1) - 1)));
    (bottom = ::Microsoft::Xna::Framework::MathHelper::Clamp(bottom, 0, (this->ComponentTiles->GetLength(1) - 1)));
    {
        int32_t y = top;
        for (; (y <= bottom); (y++))
        {
            {
                int32_t x = left;
                for (; (x <= right); (x++))
                {
                    __drawTileList(this->ComponentTiles->at(x, y))->Add(dynamic_cast<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent*>(__c_gameObject->v->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index)));
                }
            }
        }
    }
    __c_gameObject->v->EntityPosition->AddPositionListener(::System::TypeOf<::ProjectZ::InGame::GameObjects::Base::Pools::ComponentPool>(), ::System::Delegate<void(::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition*)>::New({static_cast<::System::Object*>(this), __c_gameObject}, [=, this](::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition* position) -> void
        {
            this->UpdatePartition(__c_gameObject->v);
            return;
        }));
}

auto ::ProjectZ::InGame::GameObjects::Base::Pools::ComponentDrawPool::RemoveEntity(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject) -> void {
    if ((static_cast<::System::Object*>(gameObject->EntityPosition) == static_cast<::System::Object*>(nullptr)))
    {
        this->NoneTiledObjects->Remove(dynamic_cast<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent*>(gameObject->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index)));
        return;
    }
    gameObject->EntityPosition->PositionChangedDict->Remove(::System::TypeOf<::ProjectZ::InGame::GameObjects::Base::Pools::ComponentPool>());
    int32_t left = static_cast<int32_t>(((gameObject->EntityPosition->get_X() + static_cast<float>((gameObject->EntitySize).X)) / static_cast<float>(this->TileWidth)));
    int32_t right = static_cast<int32_t>((((gameObject->EntityPosition->get_X() + static_cast<float>((gameObject->EntitySize).X)) + static_cast<float>((gameObject->EntitySize).Width)) / static_cast<float>(this->TileWidth)));
    int32_t top = static_cast<int32_t>(((gameObject->EntityPosition->get_Y() + static_cast<float>((gameObject->EntitySize).Y)) / static_cast<float>(this->TileHeight)));
    int32_t bottom = static_cast<int32_t>((((gameObject->EntityPosition->get_Y() + static_cast<float>((gameObject->EntitySize).Y)) + static_cast<float>((gameObject->EntitySize).Height)) / static_cast<float>(this->TileHeight)));
    (left = ::Microsoft::Xna::Framework::MathHelper::Clamp(left, 0, (this->ComponentTiles->GetLength(0) - 1)));
    (right = ::Microsoft::Xna::Framework::MathHelper::Clamp(right, 0, (this->ComponentTiles->GetLength(0) - 1)));
    (top = ::Microsoft::Xna::Framework::MathHelper::Clamp(top, 0, (this->ComponentTiles->GetLength(1) - 1)));
    (bottom = ::Microsoft::Xna::Framework::MathHelper::Clamp(bottom, 0, (this->ComponentTiles->GetLength(1) - 1)));
    {
        int32_t y = top;
        for (; (y <= bottom); (y++))
        {
            {
                int32_t x = left;
                for (; (x <= right); (x++))
                {
                    if (auto* __l = this->ComponentTiles->at(x, y)->DrawComponents) __l->Remove(dynamic_cast<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent*>(gameObject->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index)));
                }
            }
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Base::Pools::ComponentDrawPool::UpdatePartition(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject) -> void {
    int32_t left = static_cast<int32_t>((((gameObject->EntityPosition->get_LastPosition()).X + static_cast<float>((gameObject->EntitySize).X)) / static_cast<float>(this->TileWidth)));
    int32_t right = static_cast<int32_t>(((((gameObject->EntityPosition->get_LastPosition()).X + static_cast<float>((gameObject->EntitySize).X)) + static_cast<float>((gameObject->EntitySize).Width)) / static_cast<float>(this->TileWidth)));
    int32_t top = static_cast<int32_t>((((gameObject->EntityPosition->get_LastPosition()).Y + static_cast<float>((gameObject->EntitySize).Y)) / static_cast<float>(this->TileHeight)));
    int32_t bottom = static_cast<int32_t>(((((gameObject->EntityPosition->get_LastPosition()).Y + static_cast<float>((gameObject->EntitySize).Y)) + static_cast<float>((gameObject->EntitySize).Height)) / static_cast<float>(this->TileHeight)));
    (left = ::Microsoft::Xna::Framework::MathHelper::Clamp(left, 0, (this->ComponentTiles->GetLength(0) - 1)));
    (right = ::Microsoft::Xna::Framework::MathHelper::Clamp(right, 0, (this->ComponentTiles->GetLength(0) - 1)));
    (top = ::Microsoft::Xna::Framework::MathHelper::Clamp(top, 0, (this->ComponentTiles->GetLength(1) - 1)));
    (bottom = ::Microsoft::Xna::Framework::MathHelper::Clamp(bottom, 0, (this->ComponentTiles->GetLength(1) - 1)));
    int32_t leftNew = static_cast<int32_t>(((gameObject->EntityPosition->get_X() + static_cast<float>((gameObject->EntitySize).X)) / static_cast<float>(this->TileWidth)));
    int32_t rightNew = static_cast<int32_t>((((gameObject->EntityPosition->get_X() + static_cast<float>((gameObject->EntitySize).X)) + static_cast<float>((gameObject->EntitySize).Width)) / static_cast<float>(this->TileWidth)));
    int32_t topNew = static_cast<int32_t>(((gameObject->EntityPosition->get_Y() + static_cast<float>((gameObject->EntitySize).Y)) / static_cast<float>(this->TileHeight)));
    int32_t bottomNew = static_cast<int32_t>((((gameObject->EntityPosition->get_Y() + static_cast<float>((gameObject->EntitySize).Y)) + static_cast<float>((gameObject->EntitySize).Height)) / static_cast<float>(this->TileHeight)));
    (leftNew = ::Microsoft::Xna::Framework::MathHelper::Clamp(leftNew, 0, (this->ComponentTiles->GetLength(0) - 1)));
    (rightNew = ::Microsoft::Xna::Framework::MathHelper::Clamp(rightNew, 0, (this->ComponentTiles->GetLength(0) - 1)));
    (topNew = ::Microsoft::Xna::Framework::MathHelper::Clamp(topNew, 0, (this->ComponentTiles->GetLength(1) - 1)));
    (bottomNew = ::Microsoft::Xna::Framework::MathHelper::Clamp(bottomNew, 0, (this->ComponentTiles->GetLength(1) - 1)));
    {
        int32_t y = top;
        for (; (y <= bottom); (y++))
        {
            {
                int32_t x = left;
                for (; (x <= right); (x++))
                {
                    if ((!((((leftNew <= x) && (x <= rightNew)) && (topNew <= y)) && (y <= bottomNew))))
                    {
                        if (auto* __l = this->ComponentTiles->at(x, y)->DrawComponents) __l->Remove(dynamic_cast<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent*>(gameObject->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index)));
                    }
                }
            }
        }
    }
    {
        int32_t y = topNew;
        for (; (y <= bottomNew); (y++))
        {
            {
                int32_t x = leftNew;
                for (; (x <= rightNew); (x++))
                {
                    if ((!((((left <= x) && (x <= right)) && (top <= y)) && (y <= bottom))))
                    {
                        __drawTileList(this->ComponentTiles->at(x, y))->Add(dynamic_cast<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent*>(gameObject->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index)));
                    }
                }
            }
        }
    }
}

// Hand-written (not transpiled): stable insertion sort with the same order as List::Sort()
// (DrawComponent::CompareTo through compare_). List::Sort is std::stable_sort, which
// allocates a temporary buffer on every call; DrawPool sorts every visible cell on every
// frame and the lists are nearly always sorted already, where this is one pass, no heap.
static void SortDrawComponents(::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent*>* list) {
    if (!list) return;   // [perf-lazytile] tile without components
    auto& v = list->items;
    const size_t n = v.size();
    for (size_t i = 1; i < n; ++i) {
        auto* c = v[i];
        if (::System::compare_(c, v[i - 1]) >= 0) continue;
        size_t j = i;
        do { v[j] = v[j - 1]; --j; } while (j > 0 && ::System::compare_(c, v[j - 1]) < 0);
        v[j] = c;
    }
}

auto ::ProjectZ::InGame::GameObjects::Base::Pools::ComponentDrawPool::DrawPool(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch, int32_t posX, int32_t posY, int32_t width, int32_t height, int32_t startLayer, int32_t endLayer) -> void {
    int32_t left = (posX / this->TileWidth);
    int32_t right = ((((posX + width) + this->TileWidth) - 1) / this->TileWidth);
    int32_t top = (posY / this->TileHeight);
    int32_t bottom = ((((posY + height) + this->TileHeight) - 1) / this->TileHeight);
    (left = ::Microsoft::Xna::Framework::MathHelper::Clamp(left, 0, (this->ComponentTiles->GetLength(0) - 1)));
    (right = ::Microsoft::Xna::Framework::MathHelper::Clamp(right, 0, (this->ComponentTiles->GetLength(0) - 1)));
    (top = ::Microsoft::Xna::Framework::MathHelper::Clamp(top, 0, (this->ComponentTiles->GetLength(1) - 1)));
    (bottom = ::Microsoft::Xna::Framework::MathHelper::Clamp(bottom, 0, (this->ComponentTiles->GetLength(1) - 1)));
    if ((startLayer == 0))
    {
        PROFZ(9);
        SortDrawComponents(this->NoneTiledObjects);
        (this->_noneTiledIndex = 0);
        {
            int32_t y = top;
            for (; (y <= bottom); (y++))
            {
                {
                    int32_t x = left;
                    for (; (x <= right); (x++))
                    {
                        (this->ComponentTiles->at(x, y)->DrawIndex = 0);
                        SortDrawComponents(this->ComponentTiles->at(x, y)->DrawComponents);
                    }
                }
            }
        }
    }
    {
        int32_t z = startLayer;
        for (; (z < endLayer); (z++))
        {
            {
                int32_t y = top;
                for (; (y <= bottom); (y++))
                {
                    this->DrawTileRow(spriteBatch, z, y, left, right, top, bottom);
                }
            }
            {
                for (; (this->_noneTiledIndex < this->NoneTiledObjects->get_Count()); (this->_noneTiledIndex++))
                {
                    ::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent* gameObject = this->NoneTiledObjects->get_Item(this->_noneTiledIndex);
                    if ((!gameObject->IsActive))
                    {
                        continue;
                    }
                    if ((gameObject->Layer > z))
                    {
                        break;
                    }
                    { PROFZ(20); gameObject->Draw->Invoke(spriteBatch); }
                }
            }
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Base::Pools::ComponentDrawPool::DrawTileRow(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch, int32_t layer, int32_t y, int32_t left, int32_t right, int32_t top, int32_t bottom) -> void {
    // Hand-optimized on top of the transpiled code: same algorithm (merge the cells of a row
    // by the Y of their next component), but each cell and its component vector are fetched
    // once instead of through bounds-checked Array2::at and virtual List calls for every
    // field (this loop was ~2 ms of the frame on the 3DS).
    constexpr float kDone = 3.4028235E+38f;
    auto* tiles = this->ComponentTiles;
    if ((left > right)) return;
    (void)tiles->at(left, y);    // same range check as the original, once
    (void)tiles->at(right, y);
    auto* const* column = tiles->data.data();
    const size_t stride = (size_t)tiles->h;
    auto cell = [column, stride, y](int32_t x) { return column[(size_t)x * stride + (size_t)y]; };
    auto next = [layer](::ProjectZ::InGame::GameObjects::Base::Pools::ComponentDrawPool_DrawTile* t) -> ::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent* {
        if (!t->DrawComponents) return nullptr;
        auto& v = t->DrawComponents->items;
        if ((uint32_t)t->DrawIndex >= v.size()) return nullptr;
        auto* c = v[(size_t)t->DrawIndex];
        return (c->Layer > layer) ? nullptr : c;
    };
    int32_t currentX = left;
    int32_t finishedX = left;
    for (int32_t x = left; (x <= right); (x++))
    {
        auto* t = cell(x);
        if (auto* c = next(t)) { (t->DrawPosition = c->Position->get_Y()); }
        else { (t->DrawPosition = kDone); (finishedX++); }
    }
    const float tileW = static_cast<float>(this->TileWidth);
    const float tileH = static_cast<float>(this->TileHeight);
    while ((finishedX <= right))
    {
        auto* cur = cell(currentX);
        if ((cur->DrawPosition == kDone))
        {
            (currentX++);
            if ((currentX > right))
            {
                (currentX = left);
            }
            continue;
        }
        while ((cur->DrawPosition < kDone))
        {
            if (((left <= (currentX - 1)) && (cell((currentX - 1))->DrawPosition < cur->DrawPosition)))
            {
                (currentX--);
                break;
            }
            if ((((currentX + 1) <= right) && (cur->DrawPosition > cell((currentX + 1))->DrawPosition)))
            {
                (currentX++);
                break;
            }
            ::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent* drawComponent = cur->DrawComponents->get_Item(cur->DrawIndex);
            int32_t posX = static_cast<int32_t>((drawComponent->Position->get_X() / tileW));
            int32_t posY = static_cast<int32_t>((drawComponent->Position->get_Y() / tileH));
            if (((drawComponent->Owner->get_IsActive() && (((posX == currentX) || ((posX < left) && (currentX == left))) || ((right < posX) && (currentX == right)))) && (((posY == y) || ((posY < top) && (y == top))) || ((bottom < posY) && (y == bottom)))))
            {
                { PROFZ(20); drawComponent->Draw->Invoke(spriteBatch); }
            }
            (cur->DrawIndex++);
            if (auto* c = next(cur)) { (cur->DrawPosition = c->Position->get_Y()); }
            else { (finishedX++); (cur->DrawPosition = kDone); }
        }
    }
}

// ---- BossMoldorm.cs
auto ::ProjectZ::InGame::GameObjects::Bosses::BossMoldorm::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Bosses::BossMoldorm* {
    this->_headSourceRectangle = ::Microsoft::Xna::Framework::Rectangle(2, 4, 28, 24);
    this->_headSourceRectangleDamage = ::Microsoft::Xna::Framework::Rectangle(34, 4, 28, 24);
    this->_tailRectangles = ::System::Array<::Microsoft::Xna::Framework::Rectangle>::Of({::Microsoft::Xna::Framework::Rectangle(8, 40, 16, 16), ::Microsoft::Xna::Framework::Rectangle(8, 40, 16, 16), ::Microsoft::Xna::Framework::Rectangle(41, 41, 14, 14)});
    this->_tailRectanglesDamage = ::System::Array<::Microsoft::Xna::Framework::Rectangle>::Of({::Microsoft::Xna::Framework::Rectangle(8, 72, 16, 16), ::Microsoft::Xna::Framework::Rectangle(8, 72, 16, 16), ::Microsoft::Xna::Framework::Rectangle(41, 73, 14, 14)});
    this->_tailPositions = ::System::Array<::Microsoft::Xna::Framework::Vector2>::New(4);
    this->_tailDistance = ::System::Array<float>::Of({7.0f, 6.0f, 6.0f, 5.0f});
    this->_savedPosition = ::System::Array<::Microsoft::Xna::Framework::Vector2>::New(28);
    this->_saveInterval = 33.0f;
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::Moldorm;
    this->_dyingState = 4;
    this->_tailState = 2;
    this->_dyingCounter = 250.0f;
    this->_soundTimer = 200.0f;
    this->_turnDirection = 1;
    this->_angleTimer = 6;
    this->_holdTimer = 16;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(817));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossMoldorm::__ctor_Map_i_i_s_s(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* saveKey, ::System::String* triggerKey) -> ::ProjectZ::InGame::GameObjects::Bosses::BossMoldorm* {
    this->_headSourceRectangle = ::Microsoft::Xna::Framework::Rectangle(2, 4, 28, 24);
    this->_headSourceRectangleDamage = ::Microsoft::Xna::Framework::Rectangle(34, 4, 28, 24);
    this->_tailRectangles = ::System::Array<::Microsoft::Xna::Framework::Rectangle>::Of({::Microsoft::Xna::Framework::Rectangle(8, 40, 16, 16), ::Microsoft::Xna::Framework::Rectangle(8, 40, 16, 16), ::Microsoft::Xna::Framework::Rectangle(41, 41, 14, 14)});
    this->_tailRectanglesDamage = ::System::Array<::Microsoft::Xna::Framework::Rectangle>::Of({::Microsoft::Xna::Framework::Rectangle(8, 72, 16, 16), ::Microsoft::Xna::Framework::Rectangle(8, 72, 16, 16), ::Microsoft::Xna::Framework::Rectangle(41, 73, 14, 14)});
    this->_tailPositions = ::System::Array<::Microsoft::Xna::Framework::Vector2>::New(4);
    this->_tailDistance = ::System::Array<float>::Of({7.0f, 6.0f, 6.0f, 5.0f});
    this->_savedPosition = ::System::Array<::Microsoft::Xna::Framework::Vector2>::New(28);
    this->_saveInterval = 33.0f;
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::Moldorm;
    this->_dyingState = 4;
    this->_tailState = 2;
    this->_dyingCounter = 250.0f;
    this->_soundTimer = 200.0f;
    this->_turnDirection = 1;
    this->_angleTimer = 6;
    this->_holdTimer = 16;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    if (((!::System::String::IsNullOrEmpty(saveKey)) && ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(saveKey), __S(73))))
    {
        (this->IsDead = true);
        return this;
    }
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 16)), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-24, -24, 48, 48));
    {
        int32_t i = 0;
        for (; (i < 4); (i++))
        {
            (this->_tailPositions->at(i) = this->EntityPosition->get_Position());
        }
    }
    {
        int32_t i = 0;
        for (; (i < this->_savedPosition->get_Length()); (i++))
        {
            (this->_savedPosition->at(i) = this->EntityPosition->get_Position());
        }
    }
    (this->_saveKey = saveKey);
    (this->_triggerKey = triggerKey);
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    (this->_sprite->SprTexture = ::ProjectZ::InGame::Graphics::Resources::SprNightmares);
    (this->_sprite->SourceRectangle = this->_headSourceRectangle);
    (this->_sprite->Center = ::Microsoft::Xna::Framework::Vector2(16.0f, 12.0f));
    (this->_direction = 6.2831855f);
    (this->_sprite->Rotation = ((-this->_direction) - 1.5707964f));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -7, -7, 14, 14, 8); (__t1->MoveCollision = ([&]() { auto __t2 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)329, __t2, [__t2](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t2->OnCollision(__a0); }); }())); (__t1->AbsorbPercentage = 1.0f); (__t1->Gravity = -0.1f); (__t1->DragAir = 1.0f); (__t1->Drag = 0.925f); (__t1->CollisionTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(3)); (__t1->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_i_i(posX, posY))); return __t1; }()));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateWaiting = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateMoving = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t3 = this; return ::System::Delegate<void()>::Method((intptr_t)330, __t3, [__t3]() -> void { __t3->UpdateMoving(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateRunning = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)331, __t4, [__t4]() -> void { __t4->UpdateRunning(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateDamage = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)332, __t5, [__t5]() -> void { __t5->UpdateDamage(); }); }()));
    stateDamage->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(500, ([&]() { auto __t6 = this; return ::System::Delegate<void(double)>::Method((intptr_t)333, __t6, [__t6](double __a0) -> void { __t6->UpdateDamageTick(__a0); }); }()), ([&]() { auto __t7 = this; return ::System::Delegate<void()>::Method((intptr_t)334, __t7, [__t7]() -> void { __t7->ToRunning(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateDying = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t8 = this; return ::System::Delegate<void()>::Method((intptr_t)335, __t8, [__t8]() -> void { __t8->UpdateDying(); }); }()));
    this->_aiComponent->States->Add(__S(708), stateWaiting);
    this->_aiComponent->States->Add(__S(709), stateMoving);
    this->_aiComponent->States->Add(__S(957), stateRunning);
    this->_aiComponent->States->Add(__S(677), stateDamage);
    this->_aiComponent->States->Add(__S(958), stateDying);
    this->_aiComponent->ChangeState(__S(708), false);
    (this->_bodyDrawComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, this->_sprite, 1));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageCollider = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -8.0f, -8.0f, 0.0f, 16.0f, 16.0f, 8.0f, false);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent>())->__ctor_KeyChangeTemplate(([&]() { auto __t9 = this; return ::System::Delegate<void()>::Method((intptr_t)336, __t9, [__t9]() -> void { __t9->OnKeyChange(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    ([&]() { auto __t10 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t11 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent* { auto __t13 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(this->_body->BodyBox, ([&]() { auto __t12 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)337, __t12, [__t12](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t12->OnPush(__a0, __a1); }); }())); (__t13->RepelMultiplier = 2.35f); return __t13; }())); this->AddComponent(__t10, __t11); }());
    ([&]() { auto __t14 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t15 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(damageCollider, ([&]() { auto __t16 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)338, __t16, [__t16](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t16->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())))); this->AddComponent(__t14, __t15); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent>())->__ctor_DrawTemplate_i_CPosition(([&]() { auto __t17 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)339, __t17, [__t17](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t17->Draw(__a0); }); }()), ::ProjectZ::InGame::Things::Values::LayerPlayer, this->EntityPosition)));
    ([&]() { auto __t18 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t19 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent* { auto __t20 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageCollider, ::ProjectZ::InGame::Things::HitType::Enemy, 4); (__t20->PushMultiplier = 2.5f); (__t20->OnDamagedPlayer = ([&]() { auto __t21 = this; return ::System::Delegate<void()>::Method((intptr_t)340, __t21, [__t21]() -> void { __t21->OnDamagedPlayer(); }); }())); return __t20; }()))); this->AddComponent(__t18, __t19); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t22 = this; return ::System::Delegate<void()>::Method((intptr_t)341, __t22, [__t22]() -> void { __t22->Update(); }); }()))));
    (this->_tail = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Bosses::BossMoldormTail>())->__ctor(map, this));
    map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_tail));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossMoldorm::OnDamagedPlayer() -> void {
    (this->DealtPlayerDamage = true);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossMoldorm::Update() -> void {
    if (::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(958)))
    {
        return;
    }
    if (::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(709)))
    {
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(959), false, 1.0f, 0.0f, false, 0.0f);
    }
    else
    {
        if ((::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(957)) || ::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(677))))
        {
            ::ProjectZ::Game1::AudioManager->StopSoundEffect(__S(959));
            (this->_soundTimer -= ::ProjectZ::Game1::DeltaTime);
            if ((this->_soundTimer <= 0.0f))
            {
                ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(960), true, 1.0f, 0.0f, false, 0.0f);
                (this->_soundTimer = 200.0f);
            }
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossMoldorm::UpdateMoving() -> void {
    this->Move(false);
    this->UpdateTailPositions(1.0f);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossMoldorm::ToRunning() -> void {
    this->_aiComponent->ChangeState(__S(957), false);
    (this->_sprite->SourceRectangle = this->_headSourceRectangle);
    (this->_blinking = false);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossMoldorm::UpdateRunning() -> void {
    if ((this->_lives > 1))
    {
        (this->_runCounter -= ::ProjectZ::Game1::DeltaTime);
        if ((this->_runCounter <= 0.0f))
        {
            this->_aiComponent->ChangeState(__S(709), false);
        }
    }
    this->Move(true);
    this->UpdateTailPositions(2.0f);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossMoldorm::LerpAngle(float from, float to, float amount) -> float {
    float diff = ::System::MathF::IEEERemainder((to - from), 6.2831855f);
    return (from + (diff * ::System::MathF::Min(amount, 1.0f)));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossMoldorm::Move(bool enraged) -> void {
    (this->_stepAccumulator += ::ProjectZ::Game1::DeltaTime);
    while ((this->_stepAccumulator >= 16.666666f))
    {
        (this->_stepAccumulator -= 16.666666f);
        this->MovementStep();
    }
    (this->_direction = ((static_cast<float>(this->_headingIndex) * 3.1415927f) / 8.0f));
    ::Microsoft::Xna::Framework::Vector2 vecDirection = ::Microsoft::Xna::Framework::Vector2(::System::MathF::Sin(this->_direction), ::System::MathF::Cos(this->_direction));
    (this->_body->VelocityTarget = (vecDirection * (enraged ? 2.0f : 1.0f)));
    (this->_visualDirection = ::ProjectZ::InGame::GameObjects::Bosses::BossMoldorm::LerpAngle(this->_visualDirection, this->_direction, (0.25f * ::ProjectZ::Game1::TimeMultiplier)));
    (this->_sprite->Rotation = ((-this->_visualDirection) - 1.5707964f));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossMoldorm::MovementStep() -> void {
    if (([&]() { auto __t1 = (--this->_angleTimer); auto __t2 = 0; return (__t1 <= __t2); }()))
    {
        (this->_angleTimer = 6);
        (this->_headingIndex = ((this->_headingIndex + this->_turnDirection) & 15));
    }
    if (([&]() { auto __t3 = (--this->_holdTimer); auto __t4 = 0; return (__t3 <= __t4); }()))
    {
        (this->_holdTimer = ::ProjectZ::Game1::RandomNumber->Next(16, 48));
        (this->_turnDirection = ((::ProjectZ::Game1::RandomNumber->Next(0, 2) == 0) ? 1 : -1));
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossMoldorm::UpdateDamage() -> void {
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    this->UpdateTailPositions(1.0f);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossMoldorm::UpdateDamageTick(double time_) -> void {
    (this->_blinking = (::System::fmod_(time_, 150.0) >= 75.0));
    (this->_visualDirection += (((static_cast<float>(this->_turnDirection) * static_cast<float>(::System::Math::Sin((((time_ + 150.0) / 800.0) * 3.141592653589793)))) * 0.1f) * ::ProjectZ::Game1::TimeMultiplier));
    (this->_sprite->Rotation = ((-this->_visualDirection) - 1.5707964f));
    (this->_sprite->SourceRectangle = (this->_blinking ? this->_headSourceRectangleDamage : this->_headSourceRectangle));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossMoldorm::ToDying() -> void {
    (this->_damageField->IsActive = false);
    (this->_hitComponent->IsActive = false);
    (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3((this->_body->VelocityTarget).X, (this->_body->VelocityTarget).Y, (this->_body->Velocity).Z));
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    this->_aiComponent->ChangeState(__S(958), false);
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(689), true, 1.0f, 0.0f, false, 0.0f);
    ::ProjectZ::Game1::AudioManager->StopSoundEffect(__S(959));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossMoldorm::UpdateDying() -> void {
    this->UpdateTailPositions((this->_body->Velocity).Length());
    (this->_dyingCounter -= ::ProjectZ::Game1::DeltaTime);
    if ((this->_dyingCounter <= 0.0f))
    {
        (this->_dyingCounter = 250.0f);
        (this->_dyingState--);
        if ((static_cast<::System::Object*>(this->_tail) != static_cast<::System::Object*>(nullptr)))
        {
            this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_tail));
            (this->_tail = static_cast<::ProjectZ::InGame::GameObjects::Bosses::BossMoldormTail*>(nullptr));
        }
        else
        {
            (this->_tailState--);
        }
        if ((this->_dyingState < -10))
        {
            this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
            ::ProjectZ::Game1::AudioManager->StopAllMusic(20);
            ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(717), true, 1.0f, 0.0f, false, 0.0f);
            ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_saveKey, __S(73));
            this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjItem>())->__ctor_Map_i_i_s_s_s_s_b(this->Map, (static_cast<int32_t>(this->EntityPosition->get_X()) - 8), (static_cast<int32_t>(this->EntityPosition->get_Y()) - 8), __S(691), __S(961), __S(438), static_cast<::System::String*>(nullptr), false)));
            if ((!this->DealtPlayerDamage))
            {
                ::ProjectZ::InGame::SaveLoad::AchievementManager::Earn(10, true);
            }
        }
        else
        {
            if ((this->_dyingState < 0))
            {
                (this->_dyingCounter = 50.0f);
                ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(685), true, 1.0f, 0.0f, false, 0.0f);
                ::Microsoft::Xna::Framework::Point position = ::Microsoft::Xna::Framework::Point(static_cast<int32_t>((::System::Math::Sin(static_cast<double>((static_cast<float>((-this->_dyingState)) / 1.5f))) * 8.0)), static_cast<int32_t>((::System::Math::Cos(static_cast<double>((static_cast<float>((-this->_dyingState)) / 1.5f))) * 8.0)));
                this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_s_s_b(this->Map, ((static_cast<int32_t>(this->EntityPosition->get_X()) - 8) + (position).X), ((static_cast<int32_t>(this->EntityPosition->get_Y()) - 8) + (position).Y), ::ProjectZ::InGame::Things::Values::LayerTop, __S(688), __S(196), true)));
            }
            else
            {
                ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(685), true, 1.0f, 0.0f, false, 0.0f);
                this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_s_s_b(this->Map, (static_cast<int32_t>((this->_tailPositions->at(this->_dyingState)).X) - 8), (static_cast<int32_t>((this->_tailPositions->at(this->_dyingState)).Y) - 8), ::ProjectZ::InGame::Things::Values::LayerTop, __S(688), __S(196), true)));
            }
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossMoldorm::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    ::System::Array<::Microsoft::Xna::Framework::Rectangle>* tailRectangles = (this->_blinking ? this->_tailRectanglesDamage : this->_tailRectangles);
    {
        int32_t i = this->_tailState;
        for (; (i >= 0); (i--))
        {
            ::Microsoft::Xna::Framework::Vector2 rawPosition = (this->_tailPositions->at(i) - ::Microsoft::Xna::Framework::Vector2((static_cast<float>((tailRectangles->at(i)).Width) / 2.0f), (static_cast<float>((tailRectangles->at(i)).Height) / 2.0f)));
            ::Microsoft::Xna::Framework::Vector2 position = (::ProjectZ::InGame::Things::GameSettings::PixelSnapping ? ::Microsoft::Xna::Framework::Vector2(::System::MathF::Round((rawPosition).X), ::System::MathF::Round((rawPosition).Y)) : rawPosition);
            spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprNightmares, position, ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(tailRectangles->at(i))), ::Microsoft::Xna::Framework::Color::get_White());
        }
    }
    this->_bodyDrawComponent->Draw->Invoke(spriteBatch);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossMoldorm::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    return ::ProjectZ::InGame::Things::Values_HitCollision::RepellingParticle;
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossMoldorm::OnHitTail(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if ((::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(677)) || ::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(958))))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    if (((hitType & ::ProjectZ::InGame::Things::HitType::Sword) == static_cast<::ProjectZ::InGame::Things::HitType>(0)))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    (this->_lives -= damage);
    (this->_runCounter = 2000.0f);
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(686), true, 1.0f, 0.0f, false, 0.0f);
    if ((this->_lives > 0))
    {
        (this->_soundTimer = 0.0f);
        this->_aiComponent->ChangeState(__S(677), false);
    }
    else
    {
        this->ToDying();
    }
    return ::ProjectZ::InGame::Things::Values_HitCollision::Enemy;
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossMoldorm::UpdateTailPositions(float speedMultiplier) -> void {
    this->SavePosition(speedMultiplier);
    float indexCount = (static_cast<float>(this->_saveIndex) + (this->_saveCounter / this->_saveInterval));
    float timeDiff = (this->_saveCounter + (this->_saveInterval * 1000.0f));
    {
        int32_t i = 0;
        for (; (i < this->_tailPositions->get_Length()); (i++))
        {
            (indexCount -= this->_tailDistance->at(i));
            if ((indexCount < 0.0f))
            {
                (indexCount += static_cast<float>(this->_savedPosition->get_Length()));
            }
            (timeDiff -= (this->_tailDistance->at(i) * this->_saveInterval));
            int32_t index_ = static_cast<int32_t>(indexCount);
            (this->_tailPositions->at(i) = ::Microsoft::Xna::Framework::Vector2::Lerp(this->_savedPosition->at(index_), this->_savedPosition->at(((index_ + 1) % this->_savedPosition->get_Length())), (::System::fmod_(timeDiff, this->_saveInterval) / this->_saveInterval)));
        }
    }
    { auto __t1 = this->_tail; if (__t1 != nullptr) { __t1->EntityPosition->Set_Vector2(this->_tailPositions->at((this->_tailPositions->get_Length() - 1))); } };
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossMoldorm::SavePosition(float speedMultiplier) -> void {
    ::Microsoft::Xna::Framework::Vector2 position = (this->EntityPosition->get_Position() + (this->_body->VelocityTarget * (::ProjectZ::Game1::DeltaTime / 16.6667f)));
    (this->_saveCounter += (::ProjectZ::Game1::DeltaTime * speedMultiplier));
    float diff = ::System::fmod_(this->_saveCounter, this->_saveInterval);
    int32_t updateSteps = static_cast<int32_t>((this->_saveCounter / this->_saveInterval));
    (this->_saveIndex = ((this->_saveIndex + updateSteps) % this->_savedPosition->get_Length()));
    int32_t index_ = this->_saveIndex;
    float currentDirection = this->_direction;
    while ((this->_saveCounter >= this->_saveInterval))
    {
        (this->_saveCounter -= this->_saveInterval);
        (index_--);
        if ((index_ < 0))
        {
            (index_ = (this->_savedPosition->get_Length() - 1));
        }
        ::Microsoft::Xna::Framework::Vector2 vecDir = ::Microsoft::Xna::Framework::Vector2(static_cast<float>(::System::Math::Sin(static_cast<double>(currentDirection))), static_cast<float>(::System::Math::Cos(static_cast<double>(currentDirection))));
        (this->_savedPosition->at(index_) = (position - (vecDir * (diff / 16.6667f))));
        (position = this->_savedPosition->at(index_));
        (diff = this->_saveInterval);
        (currentDirection -= ((static_cast<float>(this->_turnDirection) * 0.06544985f) * (this->_saveInterval / 16.6667f)));
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossMoldorm::OnCollision(::ProjectZ::InGame::Things::Values_BodyCollision collision) -> void {
    if (((collision & ::ProjectZ::InGame::Things::Values_BodyCollision::Horizontal) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)))
    {
        (this->_headingIndex = (((this->_body->VelocityTarget).X > 0.0f) ? 12 : 4));
    }
    else
    {
        if (((collision & ::ProjectZ::InGame::Things::Values_BodyCollision::Vertical) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)))
        {
            (this->_headingIndex = (((this->_body->VelocityTarget).Y > 0.0f) ? 8 : 0));
        }
    }
    if ((::ProjectZ::Game1::RandomNumber->Next(0, 2) == 0))
    {
        (this->_turnDirection = (-this->_turnDirection));
    }
    (this->_holdTimer = 16);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossMoldorm::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    if ((type == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact))
    {
        (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3(((direction).X * 0.25f), ((direction).Y * 0.25f), (this->_body->Velocity).Z));
    }
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossMoldorm::OnKeyChange() -> void {
    if (((::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(708)) && (!::System::String::IsNullOrEmpty(this->_triggerKey))) && ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(this->_triggerKey), __S(73))))
    {
        this->_aiComponent->ChangeState(__S(709), false);
    }
}

// ---- ObjAnimator.cs
auto ::ProjectZ::InGame::GameObjects::Effects::ObjAnimator::__ctor_Map_i_i_i_s_s_b(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, int32_t layer, ::System::String* animatorName, ::System::String* animationName, bool deleteOnFinish) -> ::ProjectZ::InGame::GameObjects::Effects::ObjAnimator* {
    this->::ProjectZ::InGame::GameObjects::Effects::ObjAnimator::__ctor_Map_i_i_i_i_i_s_s_b(map, posX, posY, 0, 0, layer, animatorName, animationName, deleteOnFinish);
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Effects::ObjAnimator::__ctor_Map_i_i_i_s_s_b_b_i_i_i_f_i_f(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, int32_t layer, ::System::String* animatorName, ::System::String* animationName, bool deleteOnFinish, bool useLight, int32_t red, int32_t grn, int32_t blu, float brightness, int32_t lightArea, float fadeDuration) -> ::ProjectZ::InGame::GameObjects::Effects::ObjAnimator* {
    this->::ProjectZ::InGame::GameObjects::Effects::ObjAnimator::__ctor_Map_i_i_i_i_i_s_s_b_b_i_i_i_f_i_f(map, posX, posY, 0, 0, layer, animatorName, animationName, deleteOnFinish, useLight, red, grn, blu, brightness, lightArea, fadeDuration);
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Effects::ObjAnimator::__ctor_Map_i_i_i_i_i_s_s_b_b_i_i_i_f_i_f(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, int32_t offsetX, int32_t offsetY, int32_t layer, ::System::String* animatorName, ::System::String* animationName, bool deleteOnFinish, bool useLight, int32_t red, int32_t grn, int32_t blu, float brightness, int32_t lightArea, float fadeDuration) -> ::ProjectZ::InGame::GameObjects::Effects::ObjAnimator* {
    this->::ProjectZ::InGame::GameObjects::Effects::ObjAnimator::__ctor_Map_i_i_i_i_i_s_s_b(map, posX, posY, offsetX, offsetY, layer, animatorName, animationName, deleteOnFinish);
    (this->light_source = useLight);
    (this->light_red = red);
    (this->light_grn = grn);
    (this->light_blu = blu);
    (this->light_bright = brightness);
    (this->light_size = lightArea);
    (this->light_fade = fadeDuration);
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Effects::ObjAnimator::__ctor_Map_i_i_i_i_i_s_s_b(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, int32_t offsetX, int32_t offsetY, int32_t layer, ::System::String* animatorName, ::System::String* animationName, bool deleteOnFinish) -> ::ProjectZ::InGame::GameObjects::Effects::ObjAnimator* {
    this->deathState = ::ProjectZ::InGame::GameObjects::Effects::ObjAnimator_DeathState::Alive;
    this->fadeTimer = 0.0f;
    this->light_source = false;
    this->light_red = 255;
    this->light_grn = 220;
    this->light_blu = 100;
    this->light_bright = 0.8f;
    this->light_size = 32;
    this->light_fade = 0.35f;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->SprEditorImage = ::ProjectZ::InGame::Graphics::Resources::get_SprItem());
    (this->EditorIconSource = ::Microsoft::Xna::Framework::Rectangle(64, 168, 16, 16));
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->Animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(animatorName, false));
    if ((static_cast<::System::Object*>(this->Animator) == static_cast<::System::Object*>(nullptr)))
    {
        ::System::Diagnostics::Debug::WriteLine(__S(1401), animatorName);
        (this->IsDead = true);
        return this;
    }
    this->Animator->Play_s(animationName);
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(((offsetX + (this->Animator->get_CurrentAnimation()->Offset).X) + this->Animator->get_CurrentAnimation()->AnimationLeft), ((offsetY + (this->Animator->get_CurrentAnimation()->Offset).Y) + this->Animator->get_CurrentAnimation()->AnimationTop), this->Animator->get_CurrentAnimation()->AnimationWidth, this->Animator->get_CurrentAnimation()->AnimationHeight));
    (this->Sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    (this->AnimationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->Animator, this->Sprite, ::Microsoft::Xna::Framework::Vector2(static_cast<float>(offsetX), static_cast<float>(offsetY))));
    if (deleteOnFinish)
    {
        (this->Animator->OnAnimationFinished = ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
            {
                (this->deathState = ::ProjectZ::InGame::GameObjects::Effects::ObjAnimator_DeathState::FadingLight);
                (this->Sprite->IsVisible = false);
                (this->fadeTimer = 0.0f);
                (this->startBrightness = this->light_bright);
                return;
            }));
    }
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->AnimationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent>())->__ctor(this->Sprite, layer)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::LightDrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::LightDrawComponent>())->__ctor_DrawTemplate(([&]() { auto __t1 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)1404, __t1, [__t1](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t1->DrawLight(__a0); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t2 = this; return ::System::Delegate<void()>::Method((intptr_t)1405, __t2, [__t2]() -> void { __t2->Update(); }); }()))));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Effects::ObjAnimator::Update() -> void {
    if ((this->deathState == ::ProjectZ::InGame::GameObjects::Effects::ObjAnimator_DeathState::FadingLight))
    {
        (this->fadeTimer += (::ProjectZ::Game1::DeltaTime / 1000.0f));
        float t = (this->fadeTimer / this->light_fade);
        (t = ::Microsoft::Xna::Framework::MathHelper::Clamp(t, 0.0f, 1.0f));
        (this->light_bright = ::Microsoft::Xna::Framework::MathHelper::Lerp(this->startBrightness, 0.0f, t));
        if ((t >= 1.0f))
        {
            (this->deathState = ::ProjectZ::InGame::GameObjects::Effects::ObjAnimator_DeathState::Dead);
        }
    }
    if ((this->deathState == ::ProjectZ::InGame::GameObjects::Effects::ObjAnimator_DeathState::Dead))
    {
        (this->deathState = ::ProjectZ::InGame::GameObjects::Effects::ObjAnimator_DeathState::Deleted);
        ::ProjectZ::InGame::Map::Map* mapRef = ([&]() -> ::ProjectZ::InGame::Map::Map* { auto __t1 = this->Map; return __t1 != nullptr ? (::ProjectZ::InGame::Map::Map*)__t1 : ::ProjectZ::InGame::Map::MapManager::ObjLink->Map; }());
        mapRef->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    }
}

auto ::ProjectZ::InGame::GameObjects::Effects::ObjAnimator::ConfigureLight(bool useLight, int32_t red, int32_t grn, int32_t blu, float brightness, int32_t size, float fadeDuration) -> void {
    (this->light_source = useLight);
    (this->light_red = red);
    (this->light_grn = grn);
    (this->light_blu = blu);
    (this->light_bright = brightness);
    (this->light_size = size);
    (this->light_fade = fadeDuration);
}

auto ::ProjectZ::InGame::GameObjects::Effects::ObjAnimator::DrawLight(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    if ((((!::ProjectZ::InGame::Things::GameSettings::ObjectLights) || (!this->light_source)) || (this->light_bright <= 0.0f)))
    {
        return;
    }
    ::Microsoft::Xna::Framework::Rectangle rect = ::Microsoft::Xna::Framework::Rectangle((static_cast<int32_t>(this->EntityPosition->get_X()) - (this->light_size / 2)), (static_cast<int32_t>(this->EntityPosition->get_Y()) - (this->light_size / 2)), this->light_size, this->light_size);
    ::ProjectZ::InGame::Graphics::DrawHelper::DrawLight(spriteBatch, rect, (::Microsoft::Xna::Framework::Color(this->light_red, this->light_grn, this->light_blu) * this->light_bright));
}

// ---- EnemyBooBuddy.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBooBuddy::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyBooBuddy* {
    this->_fadeTime = 250;
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::BooBuddy;
    this->_dropIndex = 5;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1088));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBooBuddy::__ctor_Map_i_i_s(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* lightKey) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyBooBuddy* {
    this->_fadeTime = 250;
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::BooBuddy;
    this->_dropIndex = 5;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 24)), 0.0f));
    (this->ResetPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 24)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -21, 16, 21));
    (this->CanReset = true);
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)562, __t1, [__t1]() -> void { __t1->Reset(); }); }()));
    (this->_ligthKey = lightKey);
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1089), false));
    this->_animator->Play_s(__S(236));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition);
    (this->_animatorComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, sprite, ::Microsoft::Xna::Framework::Vector2(0.0f, -5.0f)));
    (this->_rangeBox = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_i_i_i(posX, posY, 8)));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -7, -20, 14, 14, 8); (__t2->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_i_i(posX, posY))); (__t2->FieldLocked = false); (__t2->IgnoresZ = true); (__t2->CollisionTypes = ::ProjectZ::InGame::Things::Values_CollisionTypes::None); return __t2; }()));
    (::ProjectZ::InGame::GameObjects::Enemies::EnemyBooBuddy::_positionRadiant += 3.1415927f);
    (this->_targetPositionOffset = ::Microsoft::Xna::Framework::Vector2((static_cast<float>(::System::Math::Sin(static_cast<double>(::ProjectZ::InGame::GameObjects::Enemies::EnemyBooBuddy::_positionRadiant))) * 6.0f), ((static_cast<float>(::System::Math::Cos(static_cast<double>(::ProjectZ::InGame::GameObjects::Enemies::EnemyBooBuddy::_positionRadiant))) * 6.0f) + 4.0f)));
    (this->_speed = (0.55f + (static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(0, 101)) / 1000.0f)));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateAttacking = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t4 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t3 = this; return ::System::Delegate<void()>::Method((intptr_t)563, __t3, [__t3]() -> void { __t3->UpdateAttacking(); }); }())); (__t4->Init = ([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)564, __t5, [__t5]() -> void { __t5->InitAttacking(); }); }())); return __t4; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateCooldown = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t7 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)565, __t6, [__t6]() -> void { __t6->UpdateCooldown(); }); }())); (__t7->Init = ([&]() { auto __t8 = this; return ::System::Delegate<void()>::Method((intptr_t)566, __t8, [__t8]() -> void { __t8->InitCooldown(); }); }())); return __t7; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateFleeing = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t10 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t9 = this; return ::System::Delegate<void()>::Method((intptr_t)567, __t9, [__t9]() -> void { __t9->UpdateFleeing(); }); }())); (__t10->Init = ([&]() { auto __t11 = this; return ::System::Delegate<void()>::Method((intptr_t)568, __t11, [__t11]() -> void { __t11->InitFleeing(); }); }())); return __t10; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateFading = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateFading->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(this->_fadeTime, ([&]() { auto __t12 = this; return ::System::Delegate<void(double)>::Method((intptr_t)569, __t12, [__t12](double __a0) -> void { __t12->UpdateFading(__a0); }); }()), ([&]() { auto __t13 = this; return ::System::Delegate<void()>::Method((intptr_t)570, __t13, [__t13]() -> void { __t13->FinishedFading(); }); }()), true)));
    this->_aiComponent->States->Add(__S(1090), stateAttacking);
    this->_aiComponent->States->Add(__S(1063), stateCooldown);
    this->_aiComponent->States->Add(__S(1073), stateFleeing);
    this->_aiComponent->States->Add(__S(1091), stateFading);
    (this->_aiDamageState = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, this->_aiComponent, sprite, this->_lives, this->_dropIndex, true, false, 396));
    (this->_aiStunnedState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiStunnedState* { auto __t14 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiStunnedState>())->__ctor(this->_body, this->_aiComponent, this->_animatorComponent, 3300, 900); (__t14->ShakeOffset = 1.0f); (__t14->SilentStateChange = false); (__t14->ReturnState = __S(1090)); return __t14; }()));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -3.0f, -16.0f, 0.0f, 6.0f, 6.0f, 4.0f, false);
    ([&]() { auto __t15 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t16 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageBox, ::ProjectZ::InGame::Things::HitType::Enemy, 4))); this->AddComponent(__t15, __t16); }());
    ([&]() { auto __t17 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t18 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* { auto __t20 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(this->_body->BodyBox, ([&]() { auto __t19 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)571, __t19, [__t19](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t19->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())); (__t20->StunThrown = true); (__t20->MagicRodMultiplier = true); return __t20; }()))); this->AddComponent(__t17, __t18); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_animatorComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    ([&]() { auto __t21 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index; auto __t22 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_shadowDrawComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowCSpriteComponent>())->__ctor(sprite))); this->AddComponent(__t21, __t22); }());
    if ((!::System::String::IsNullOrEmpty(this->_ligthKey)))
    {
        this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent>())->__ctor_KeyChangeTemplate(([&]() { auto __t23 = this; return ::System::Delegate<void()>::Method((intptr_t)572, __t23, [__t23]() -> void { __t23->KeyChanged(); }); }()))));
    }
    this->_aiComponent->ChangeState(__S(1090), false);
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow>())->__ctor_Map_GameObject_i_s(map, static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(924));
    this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBooBuddy::Reset() -> void {
    this->_aiComponent->ChangeState(__S(1090), false);
    this->_aiComponent->ChangeState(__S(1090), false);
    (this->_hitComponent->ArrowMultiplier = false);
    this->_aiStunnedState->EndStun();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBooBuddy::KeyChanged() -> void {
    bool lightOn = ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(this->_ligthKey), __S(73));
    if (lightOn)
    {
        this->_aiComponent->ChangeState(__S(1073), false);
    }
    else
    {
        if (::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(1073)))
        {
            this->_aiComponent->ChangeState(__S(1090), false);
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBooBuddy::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if ((hitType == ::ProjectZ::InGame::Things::HitType::Bow))
    {
        return this->_aiDamageState->OnHit(gameObject, direction, hitType, 1, pieceOfPower);
    }
    if ((::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(1073)) || (hitType == ::ProjectZ::InGame::Things::HitType::MagicRod)))
    {
        return this->_aiDamageState->OnHit(gameObject, direction, hitType, 4, pieceOfPower);
    }
    if (::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(1090)))
    {
        this->_aiComponent->ChangeState(__S(1063), false);
        return ::ProjectZ::InGame::Things::Values_HitCollision::Enemy;
    }
    return ::ProjectZ::InGame::Things::Values_HitCollision::None;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBooBuddy::InitAttacking() -> void {
    (this->_animatorComponent->Sprite->Color = ::Microsoft::Xna::Framework::Color::get_White());
    (this->_shadowDrawComponent->IsActive = true);
    this->_animator->Play_s(__S(236));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBooBuddy::UpdateAttacking() -> void {
    if ((this->_rangeBox).Contains_Vector2(::ProjectZ::InGame::Map::MapManager::ObjLink->get_CenterPosition()))
    {
        ::Microsoft::Xna::Framework::Vector2 playerDirection = ((::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() + this->_targetPositionOffset) - this->EntityPosition->get_Position());
        if ((playerDirection != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
        {
            (playerDirection).Normalize();
        }
        (this->_targetVelocity = (playerDirection * this->_speed));
    }
    else
    {
        (this->_directionChangeCounter -= ::ProjectZ::Game1::DeltaTime);
        if ((this->_directionChangeCounter <= 0.0f))
        {
            (this->_directionChangeCounter = static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(750, 1000)));
            ::Microsoft::Xna::Framework::Vector2 center = ((this->_rangeBox).get_Center() + ::Microsoft::Xna::Framework::Vector2(8.0f, 12.0f));
            ::Microsoft::Xna::Framework::Vector2 centerOffset = (center - this->EntityPosition->get_Position());
            int32_t offsetLength = static_cast<int32_t>((centerOffset).Length());
            double randomOffset = (static_cast<double>(((static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(0, ::System::Math::Max(1, (50 - offsetLength)))) / 50.0f) * 2.0f)) * 3.141592653589793);
            double radius = (::System::Math::Atan2(static_cast<double>((centerOffset).Y), static_cast<double>((centerOffset).X)) + randomOffset);
            (this->_targetVelocity = ((::Microsoft::Xna::Framework::Vector2(static_cast<float>(::System::Math::Cos(radius)), static_cast<float>(::System::Math::Sin(radius))) * this->_speed) * 0.5f));
        }
    }
    float percentage = static_cast<float>(::System::Math::Pow(0.9, static_cast<double>(::ProjectZ::Game1::TimeMultiplier)));
    (this->_body->VelocityTarget = ((percentage * this->_body->VelocityTarget) + ((1.0f - percentage) * this->_targetVelocity)));
    this->_animatorComponent->set_MirroredH(((this->_targetVelocity).X < 0.0f));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBooBuddy::InitCooldown() -> void {
    (this->_damageField->IsActive = false);
    this->_animator->Play_s(__S(1092));
    (this->_cooldownPosition = false);
    (this->_cooldownCounter = 0.0f);
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBooBuddy::UpdateCooldown() -> void {
    (this->_cooldownCounter += ::ProjectZ::Game1::DeltaTime);
    bool isTransparent = (::System::fmod_(this->_cooldownCounter, 133.0f) < 66.0f);
    (this->_animatorComponent->Sprite->Color = (isTransparent ? ::Microsoft::Xna::Framework::Color::get_Transparent() : ::Microsoft::Xna::Framework::Color::get_White()));
    (this->_shadowDrawComponent->IsActive = (!isTransparent));
    if (((!this->_cooldownPosition) && (this->_cooldownCounter > 500.0f)))
    {
        (this->_cooldownPosition = true);
        ::Microsoft::Xna::Framework::Vector2 center = ((this->_rangeBox).get_Center() + ::Microsoft::Xna::Framework::Vector2(8.0f, 8.0f));
        ::Microsoft::Xna::Framework::Vector2 centerOffset = (this->EntityPosition->get_Position() - center);
        this->EntityPosition->Set_Vector2((center - centerOffset));
    }
    if ((this->_cooldownCounter > 1000.0f))
    {
        this->_aiComponent->ChangeState(__S(1090), false);
        (this->_damageField->IsActive = true);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBooBuddy::InitFleeing() -> void {
    (this->_animatorComponent->Sprite->Color = ::Microsoft::Xna::Framework::Color::get_White());
    (this->_shadowDrawComponent->IsActive = true);
    (this->_hitComponent->ArrowMultiplier = true);
    this->_animator->Play_s(__S(1093));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBooBuddy::UpdateFleeing() -> void {
    ::Microsoft::Xna::Framework::Vector2 playerDirection = (this->EntityPosition->get_Position() - ::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position());
    if ((playerDirection != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
    {
        (playerDirection).Normalize();
    }
    float percentage = static_cast<float>(::System::Math::Pow(0.9, static_cast<double>(::ProjectZ::Game1::TimeMultiplier)));
    (this->_body->VelocityTarget = ((percentage * this->_body->VelocityTarget) + (((1.0f - percentage) * playerDirection) * 0.25f)));
    this->_animatorComponent->set_MirroredH(((playerDirection).X < 0.0f));
    ::Microsoft::Xna::Framework::Vector2 center = ((this->_rangeBox).get_Center() + ::Microsoft::Xna::Framework::Vector2(0.0f, 12.0f));
    ::Microsoft::Xna::Framework::Vector2 centerOffset = (this->EntityPosition->get_Position() - center);
    if (((::System::Math::Abs((centerOffset).X) > 80.0f) || (::System::Math::Abs((centerOffset).Y) > 72.0f)))
    {
        this->_aiComponent->ChangeState(__S(1091), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBooBuddy::UpdateFading(double time_) -> void {
    (this->_animatorComponent->Sprite->Color = (::Microsoft::Xna::Framework::Color::get_White() * static_cast<float>((time_ / static_cast<double>(this->_fadeTime)))));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBooBuddy::FinishedFading() -> void {
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
}

// ---- EnemyGibdo.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGibdo::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyGibdo* {
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::Gibdo;
    this->_dropIndex = 5;
    this->_offsetY = 1;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1170));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGibdo::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyGibdo* {
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::Gibdo;
    this->_dropIndex = 5;
    this->_offsetY = 1;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->ResetPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -16, 16, 16));
    (this->CanReset = true);
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)739, __t1, [__t1]() -> void { __t1->Reset(); }); }()));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1171), false));
    this->_animator->Play_s(__S(96));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition);
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, sprite, ::Microsoft::Xna::Framework::Vector2(-8.0f, -16.0f));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -6, -10, 12, 10, 8); (__t2->MoveCollision = ([&]() { auto __t3 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)740, __t3, [__t3](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t3->OnMoveCollision(__a0); }); }())); (__t2->CollisionTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(1048593)); (__t2->AvoidTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(130)); (__t2->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_i_i(posX, posY))); (__t2->IgnoreInsideCollision = false); (__t2->InsideCollisionEscape = 0.5f); (__t2->Bounciness = 0.25f); (__t2->Drag = 0.85f); return __t2; }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateWalking = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t4 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t4->Init = ([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)741, __t5, [__t5]() -> void { __t5->InitWalking(); }); }())); return __t4; }());
    stateWalking->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(232), false);
            return;
        }), 550, 850)));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->States->Add(__S(232), stateWalking);
    (this->_damageState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState* { auto __t6 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, this->_aiComponent, sprite, this->_lives, this->_dropIndex, false, true, 396); (__t6->HitMultiplierX = 1.0f); (__t6->HitMultiplierY = 1.0f); (__t6->OnDeath = ([&]() { auto __t7 = this; return ::System::Delegate<void(bool)>::Method((intptr_t)742, __t7, [__t7](bool __a0) -> void { __t7->OnDeath(__a0); }); }())); (__t6->OnBurn = ([&]() { auto __t8 = this; return ::System::Delegate<void()>::Method((intptr_t)743, __t8, [__t8]() -> void { __t8->OnBurn(); }); }())); return __t6; }()));
    (this->_aiStunnedState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiStunnedState* { auto __t9 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiStunnedState>())->__ctor(this->_body, this->_aiComponent, animationComponent, 3300, 900); (__t9->ShakeOffset = 1.0f); (__t9->SilentStateChange = false); (__t9->ReturnState = __S(232)); (__t9->OnStun = ([&]() { auto __t10 = this; return ::System::Delegate<void()>::Method((intptr_t)744, __t10, [__t10]() -> void { __t10->OnStun(); }); }())); (__t9->OnStunRelease = ([&]() { auto __t11 = this; return ::System::Delegate<void()>::Method((intptr_t)745, __t11, [__t11]() -> void { __t11->OnStunRelease(); }); }())); return __t9; }()));
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiFallState>())->__ctor(this->_aiComponent, this->_body, ([&]() { auto __t12 = this; return ::System::Delegate<void()>::Method((intptr_t)746, __t12, [__t12]() -> void { __t12->OnHoleAbsorb(); }); }()), static_cast<::System::Delegate<void()>*>(nullptr), 600);
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDeepWaterState>())->__ctor(this->_body);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -3.0f, -8.0f, 0.0f, 6.0f, 6.0f, 4.0f, false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* pushableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -6.0f, -13.0f, 0.0f, 12.0f, 13.0f, 4.0f, false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -7.0f, -15.0f, 0.0f, 14.0f, 15.0f, 8.0f, false);
    (this->_stalfos = ([&]() -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyStalfosOrange* { auto __t13 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Enemies::EnemyStalfosOrange>())->__ctor_Map_i_i_b(this->Map, posX, posY, true); __t13->set_IsActive(false); (__t13->WasSpawned = true); return __t13; }()));
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_stalfos));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    ([&]() { auto __t14 = ::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent::Index; auto __t15 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_carriableComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent* { auto __t19 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent>())->__ctor((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CRectangle>())->__ctor_CPosition_Rectangle_b(this->EntityPosition, ::Microsoft::Xna::Framework::Rectangle(-6, -12, 12, 12), false), ([&]() { auto __t16 = this; return ::System::Delegate<::Microsoft::Xna::Framework::Vector3()>::Method((intptr_t)747, __t16, [__t16]() -> ::Microsoft::Xna::Framework::Vector3 { return __t16->CarryInit(); }); }()), ([&]() { auto __t17 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector3)>::Method((intptr_t)748, __t17, [__t17](::Microsoft::Xna::Framework::Vector3 __a0) -> bool { return __t17->CarryUpdate(__a0); }); }()), ([&]() { auto __t18 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Vector2)>::Method((intptr_t)749, __t18, [__t18](::Microsoft::Xna::Framework::Vector2 __a0) -> void { __t18->CarryThrow(__a0); }); }())); (__t19->IsInstant = true); (__t19->StartGrabbing = ([&]() { auto __t20 = this; return ::System::Delegate<void()>::Method((intptr_t)750, __t20, [__t20]() -> void { __t20->StartGrabbing(); }); }())); (__t19->IsActive = false); return __t19; }()))); this->AddComponent(__t14, __t15); }());
    ([&]() { auto __t21 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t22 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageBox, ::ProjectZ::InGame::Things::HitType::Enemy, 4))); this->AddComponent(__t21, __t22); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowCSpriteComponent>())->__ctor(sprite)));
    ([&]() { auto __t23 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t24 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* { auto __t26 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableBox, ([&]() { auto __t25 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)751, __t25, [__t25](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t25->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())); (__t26->BombMultiplier = true); (__t26->StunHookshot = true); return __t26; }()))); this->AddComponent(__t23, __t24); }());
    ([&]() { auto __t27 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t28 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_pushComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(pushableBox, ([&]() { auto __t29 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)752, __t29, [__t29](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t29->OnPush(__a0, __a1); }); }())))); this->AddComponent(__t27, __t28); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t30 = this; return ::System::Delegate<void()>::Method((intptr_t)753, __t30, [__t30]() -> void { __t30->Update(); }); }()))));
    this->_aiComponent->ChangeState(__S(232), false);
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGibdo::Reset() -> void {
    if (this->_carriableComponent->IsPickedUp)
    {
        return;
    }
    this->_animator->Continue();
    (this->_damageField->IsActive = true);
    (this->_hitComponent->IsActive = true);
    (this->_pushComponent->IsActive = true);
    (this->_carriableComponent->IsActive = false);
    this->_aiComponent->ChangeState(__S(232), false);
    this->_aiComponent->ChangeState(__S(232), false);
    (this->_animator->SpeedMultiplier = 1.0f);
    (this->_isThrown = false);
    this->_aiStunnedState->EndStun();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGibdo::OnBurn() -> void {
    this->_animator->Pause();
    (this->_damageField->IsActive = false);
    (this->_hitComponent->IsActive = false);
    (this->_pushComponent->IsActive = false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGibdo::OnStun() -> void {
    (this->_carriableComponent->IsActive = true);
    (this->_damageField->IsActive = false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGibdo::OnStunRelease() -> void {
    (this->_carriableComponent->IsActive = false);
    (this->_damageField->IsActive = true);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGibdo::Update() -> void {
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

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGibdo::StartGrabbing() -> void {
    if (this->_isThrown)
    {
        (::ProjectZ::InGame::Map::MapManager::ObjLink->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGibdo::CarryInit() -> ::Microsoft::Xna::Framework::Vector3 {
    (this->_body->IsActive = false);
    (this->_body->BodyBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, -4.0f, static_cast<float>((-8 + this->_offsetY)), 8.0f, 8.0f, 12.0f));
    return ::Microsoft::Xna::Framework::Vector3(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() - static_cast<float>(this->_offsetY)), this->EntityPosition->Z);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGibdo::CarryUpdate(::Microsoft::Xna::Framework::Vector3 newPosition) -> bool {
    this->_aiStunnedState->ResetStun();
    this->EntityPosition->set_X((newPosition).X);
    this->EntityPosition->set_Y(((newPosition).Y - static_cast<float>(this->_offsetY)));
    (this->EntityPosition->Z = (newPosition).Z);
    this->EntityPosition->NotifyListeners();
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGibdo::CarryThrow(::Microsoft::Xna::Framework::Vector2 velocity) -> void {
    (this->_isThrown = true);
    (this->_carriableComponent->Thrown = true);
    (this->_body->IsGrounded = false);
    (this->_body->IsActive = true);
    (this->_body->Velocity = (::Microsoft::Xna::Framework::Vector3((velocity).X, (velocity).Y, 0.0f) * 2.0f));
    (this->_body->Level = ::ProjectZ::InGame::Map::MapStates::GetLevel(::ProjectZ::InGame::Map::MapManager::ObjLink->get_Body()->CurrentFieldState));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGibdo::OnDeath(bool pieceOfPower) -> void {
    if ((static_cast<::System::Object*>(this->Map) == static_cast<::System::Object*>(nullptr)))
    {
        return;
    }
    if (::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(679)))
    {
        this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
        this->_stalfos->EntityPosition->Set_Vector2(::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), static_cast<float>(static_cast<int32_t>(this->EntityPosition->get_Y()))));
        this->_stalfos->set_IsActive(true);
        return;
    }
    this->_damageState->BaseOnDeath(pieceOfPower);
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_stalfos));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGibdo::InitWalking() -> void {
    this->_animator->Play_s(__S(96));
    (this->_damageField->IsActive = true);
    (this->_direction = ::ProjectZ::Game1::RandomNumber->Next(0, 4));
    (this->_body->VelocityTarget = (::ProjectZ::InGame::GameObjects::Base::AnimationHelper::DirectionOffset->at(this->_direction) * 0.5f));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGibdo::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGibdo::OnHoleAbsorb() -> void {
    (this->_animator->SpeedMultiplier = 3.0f);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGibdo::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if ((hitType == ::ProjectZ::InGame::Things::HitType::MagicPowder))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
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

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGibdo::AddToEnemyTriggerGroup(::ProjectZ::InGame::GameObjects::Things::ObjEnemyTrigger* etrigger) -> void {
    etrigger->EnemyTriggerList->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_stalfos));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGibdo::OnMoveCollision(::ProjectZ::InGame::Things::Values_BodyCollision direction) -> void {
    if (((direction & ::ProjectZ::InGame::Things::Values_BodyCollision::Horizontal) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)))
    {
        ((this->_body->VelocityTarget).X = (-(this->_body->VelocityTarget).X));
    }
    if (((direction & ::ProjectZ::InGame::Things::Values_BodyCollision::Vertical) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)))
    {
        ((this->_body->VelocityTarget).Y = (-(this->_body->VelocityTarget).Y));
    }
    if ((this->_isThrown && ((direction & ::ProjectZ::InGame::Things::Values_BodyCollision::Floor) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0))))
    {
        (this->_isThrown = false);
        (this->_carriableComponent->Thrown = false);
        this->_aiStunnedState->ResetBodyState();
    }
}

// ---- EnemyPeahat.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPeahat::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyPeahat* {
    this->_dir = 1;
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::Peahat;
    this->_dropIndex = 2;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1247));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPeahat::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyPeahat* {
    this->_dir = 1;
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::Peahat;
    this->_dropIndex = 2;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->ResetPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -32, 16, 32));
    (this->CanReset = true);
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1022, __t1, [__t1]() -> void { __t1->Reset(); }); }()));
    (this->_turnSpeed = 0.02f);
    (this->_flyState = (1.5707964f * static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(0, 4))));
    (this->_dir = ((::ProjectZ::Game1::RandomNumber->Next(0, 2) * 2) - 1));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1248), false));
    (this->_animator->SpeedMultiplier = 0.0f);
    this->_animator->Play_s(__S(96));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition);
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animatorComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, sprite, ::Microsoft::Xna::Framework::Vector2(-8.0f, -16.0f));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -6, -12, 12, 10, 8); (__t2->CollisionTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(1048577)); (__t2->MoveCollision = ([&]() { auto __t3 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)1023, __t3, [__t3](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t3->OnCollision(__a0); }); }())); (__t2->IgnoresZ = true); (__t2->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_i_i(posX, posY))); (__t2->MaxJumpHeight = 4.0f); return __t2; }()));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateStart = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateStart->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(2500, ([&]() { auto __t4 = this; return ::System::Delegate<void(double)>::Method((intptr_t)1024, __t4, [__t4](double __a0) -> void { __t4->StartTick(__a0); }); }()), ([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)1025, __t5, [__t5]() -> void { __t5->ToFlying(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateFly = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)1026, __t6, [__t6]() -> void { __t6->UpdateFlying(); }); }()));
    stateFly->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(([&]() { auto __t7 = this; return ::System::Delegate<void()>::Method((intptr_t)1027, __t7, [__t7]() -> void { __t7->ChangeFlyingDirection(); }); }()), 500, 1500)));
    stateFly->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((this->_flyCounter = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(7500, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t8 = this; return ::System::Delegate<void()>::Method((intptr_t)1028, __t8, [__t8]() -> void { __t8->ToLand(); }); }()), true))));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateLand = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateLand->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(1500, ([&]() { auto __t9 = this; return ::System::Delegate<void(double)>::Method((intptr_t)1029, __t9, [__t9](double __a0) -> void { __t9->LandTick(__a0); }); }()), ([&]() { auto __t10 = this; return ::System::Delegate<void()>::Method((intptr_t)1030, __t10, [__t10]() -> void { __t10->ToIdle(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateIdle = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateIdle->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(970), false);
            return;
        }), 3000, 6000)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateStunned = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateStunned->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(200, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t11 = this; return ::System::Delegate<void()>::Method((intptr_t)1031, __t11, [__t11]() -> void { __t11->EndStunned(); }); }()), true)));
    this->_aiComponent->States->Add(__S(970), stateStart);
    this->_aiComponent->States->Add(__S(1086), stateFly);
    this->_aiComponent->States->Add(__S(1249), stateLand);
    this->_aiComponent->States->Add(__S(96), stateIdle);
    this->_aiComponent->States->Add(__S(698), stateStunned);
    (this->_damageState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState* { auto __t12 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, this->_aiComponent, sprite, this->_lives, this->_dropIndex, false, true, 396); (__t12->OnBurn = ([&]() { auto __t13 = this; return ::System::Delegate<void()>::Method((intptr_t)1032, __t13, [__t13]() -> void { __t13->OnBurn(); }); }())); return __t12; }()));
    this->_aiComponent->ChangeState(__S(970), false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -3.0f, -10.0f, 0.0f, 6.0f, 6.0f, 4.0f, true);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -6.0f, -14.0f, 0.0f, 12.0f, 14.0f, 8.0f, true);
    ([&]() { auto __t14 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t15 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageBox, ::ProjectZ::InGame::Things::HitType::Enemy, 2))); this->AddComponent(__t14, __t15); }());
    ([&]() { auto __t16 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t17 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* { auto __t19 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableBox, ([&]() { auto __t18 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)1033, __t18, [__t18](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t18->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())); (__t19->BoomerangMultiplier = true); return __t19; }()))); this->AddComponent(__t16, __t17); }());
    ([&]() { auto __t20 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t21 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_pushComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(damageBox, ([&]() { auto __t22 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)1034, __t22, [__t22](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t22->OnPush(__a0, __a1); }); }())))); this->AddComponent(__t20, __t21); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animatorComponent));
    ([&]() { auto __t23 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index; auto __t24 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent* { auto __t25 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer); (__t25->DeepWaterOutline = true); return __t25; }())); this->AddComponent(__t23, __t24); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent>())->__ctor(this->_body, sprite)));
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow>())->__ctor_Map_GameObject_i_s(map, static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(924));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPeahat::Reset() -> void {
    (this->EntityPosition->Z = 0.0f);
    this->_animator->Continue();
    (this->_damageField->IsActive = true);
    (this->_hitComponent->IsActive = true);
    (this->_pushComponent->IsActive = true);
    (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3::get_Zero());
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_animator->SpeedMultiplier = 0.0f);
    this->_aiComponent->ChangeState(__S(970), false);
    this->_aiComponent->ChangeState(__S(970), false);
    (this->_damageState->CurrentLives = ::ProjectZ::InGame::GameObjects::EnemyLives::Peahat);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPeahat::OnBurn() -> void {
    this->_animator->Pause();
    (this->_damageField->IsActive = false);
    (this->_hitComponent->IsActive = false);
    (this->_pushComponent->IsActive = false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPeahat::OnCollision(::ProjectZ::InGame::Things::Values_BodyCollision collision) -> void {
    (this->_flyState += (((static_cast<float>(((this->_dir == -1) ? -1 : 1)) * 3.1415927f) * 0.025f) * ::ProjectZ::Game1::TimeMultiplier));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPeahat::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    if ((type == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact))
    {
        (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3(((direction).X * 2.5f), ((direction).Y * 2.5f), (this->_body->Velocity).Z));
    }
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPeahat::EndStunned() -> void {
    this->_aiComponent->ChangeState(this->_aiComponent->LastStateId, true);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPeahat::StartTick(double count) -> void {
    float mult = (((2500.0f - static_cast<float>(count)) + 250.0f) / 1500.0f);
    (mult = ::System::Math::Clamp(mult, 0.0f, 1.0f));
    (this->_animator->SpeedMultiplier = mult);
    if ((count < 1250.0))
    {
        (this->EntityPosition->Z = (static_cast<float>((1.0 - (count / 1250.0))) * 16.0f));
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPeahat::ToFlying() -> void {
    this->_aiComponent->ChangeState(__S(1086), false);
    (this->EntityPosition->Z = 16.0f);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPeahat::ChangeFlyingDirection() -> void {
    (this->_dir = (::ProjectZ::Game1::RandomNumber->Next(0, 3) - 1));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPeahat::UpdateFlying() -> void {
    (this->_animator->SpeedMultiplier = 1.0f);
    (this->_flyState += ((static_cast<float>(this->_dir) * this->_turnSpeed) * ::ProjectZ::Game1::TimeMultiplier));
    ::Microsoft::Xna::Framework::Vector2 vecDirection = ::Microsoft::Xna::Framework::Vector2(static_cast<float>(::System::Math::Sin(static_cast<double>(this->_flyState))), static_cast<float>(::System::Math::Cos(static_cast<double>(this->_flyState))));
    float speedMult = float{};
    if ((this->_flyCounter->CurrentTime >= 7250.0))
    {
        (speedMult = ::System::Math::Clamp((static_cast<float>((7500.0 - this->_flyCounter->CurrentTime)) / 250.0f), 0.0f, 1.0f));
    }
    else
    {
        (speedMult = ::System::Math::Min(1.0f, (static_cast<float>(this->_flyCounter->CurrentTime) / 250.0f)));
    }
    (this->_body->VelocityTarget = ((vecDirection * 0.5f) * speedMult));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPeahat::ToLand() -> void {
    this->_aiComponent->ChangeState(__S(1249), false);
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPeahat::LandTick(double count) -> void {
    float mult = (static_cast<float>(count) / 1500.0f);
    (mult = ::System::Math::Clamp(mult, 0.0f, 1.0f));
    (this->_animator->SpeedMultiplier = mult);
    float posZ = static_cast<float>(((count - 500.0) / 1000.0));
    (posZ = ::System::Math::Clamp(posZ, 0.0f, 1.0f));
    (this->EntityPosition->Z = (posZ * 16.0f));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPeahat::ToIdle() -> void {
    this->_aiComponent->ChangeState(__S(96), false);
    (this->EntityPosition->Z = 0.0f);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPeahat::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* originObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if (::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(698)))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    if ((this->_animator->SpeedMultiplier > 0.25f))
    {
        if ((hitType == ::ProjectZ::InGame::Things::HitType::Boomerang))
        {
            return ::ProjectZ::InGame::Things::Values_HitCollision::Blocking;
        }
        if (((hitType & ::ProjectZ::InGame::Things::HitType::AnySword) != static_cast<::ProjectZ::InGame::Things::HitType>(0)))
        {
            this->_aiComponent->ChangeState(__S(698), false);
            (this->_animator->SpeedMultiplier = 0.0f);
            (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
        }
        return static_cast<::ProjectZ::InGame::Things::Values_HitCollision>(280);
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

// ---- EnemyTektite.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyTektite::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyTektite* {
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::Tektite;
    this->_dropIndex = 4;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1304));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyTektite::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyTektite* {
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::Tektite;
    this->_dropIndex = 4;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->ResetPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -32, 16, 32));
    (this->CanReset = true);
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1231, __t1, [__t1]() -> void { __t1->Reset(); }); }()));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1305), false));
    this->_animator->Play_s(__S(96));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition);
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animatorComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, sprite, ::Microsoft::Xna::Framework::Vector2(-8.0f, -16.0f));
    (this->_fieldRectangle = map->GetField_i_i(posX, posY));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -6, -10, 12, 10, 8); (__t2->Gravity = -0.05f); (__t2->DragAir = 0.85f); (__t2->CollisionTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(1048705)); (__t2->AvoidTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(130)); (__t2->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(this->_fieldRectangle)); return __t2; }()));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateIdle = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t3 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t3->Init = ([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)1232, __t4, [__t4]() -> void { __t4->InitIdle(); }); }())); return __t3; }());
    stateIdle->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(940), false);
            return;
        }), 750, 1250)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateJumping = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t6 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)1233, __t5, [__t5]() -> void { __t5->UpdateJumping(); }); }())); (__t6->Init = ([&]() { auto __t7 = this; return ::System::Delegate<void()>::Method((intptr_t)1234, __t7, [__t7]() -> void { __t7->InitJumping(); }); }())); return __t6; }());
    this->_aiComponent->States->Add(__S(96), stateIdle);
    this->_aiComponent->States->Add(__S(940), stateJumping);
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiFallState>())->__ctor(this->_aiComponent, this->_body, static_cast<::System::Delegate<void()>*>(nullptr), static_cast<::System::Delegate<void()>*>(nullptr), 300);
    (this->_damageState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState* { auto __t8 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, this->_aiComponent, sprite, this->_lives, this->_dropIndex, true, true, 396); (__t8->OnBurn = ([&]() { auto __t9 = this; return ::System::Delegate<void()>::Method((intptr_t)1235, __t9, [__t9]() -> void { __t9->OnBurn(); }); }())); return __t8; }()));
    this->_aiComponent->ChangeState(__S(96), false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -3.0f, -8.0f, 0.0f, 6.0f, 6.0f, 4.0f, false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -7.0f, -12.0f, 0.0f, 14.0f, 12.0f, 8.0f, true);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* pushableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -7.0f, -12.0f, 0.0f, 14.0f, 12.0f, 8.0f, true);
    ([&]() { auto __t10 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t11 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageBox, ::ProjectZ::InGame::Things::HitType::Enemy, 2))); this->AddComponent(__t10, __t11); }());
    ([&]() { auto __t12 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t13 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* { auto __t15 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableBox, ([&]() { auto __t14 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)1236, __t14, [__t14](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t14->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())); (__t15->ArrowMultiplier = true); (__t15->BombMultiplier = true); (__t15->BoomerangMultiplier = true); return __t15; }()))); this->AddComponent(__t12, __t13); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animatorComponent));
    ([&]() { auto __t16 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t17 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_pushComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(pushableBox, ([&]() { auto __t18 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)1237, __t18, [__t18](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t18->OnPush(__a0, __a1); }); }())))); this->AddComponent(__t16, __t17); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    ([&]() { auto __t19 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index; auto __t20 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent* { auto __t21 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent>())->__ctor(this->_body, sprite); (__t21->ShadowWidth = 10); return __t21; }())); this->AddComponent(__t19, __t20); }());
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow>())->__ctor_Map_GameObject_i_s(map, static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(924));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyTektite::Reset() -> void {
    (this->_body->Bounciness = 0.0f);
    this->_animator->Continue();
    (this->_damageField->IsActive = true);
    (this->_hitComponent->IsActive = true);
    (this->_pushComponent->IsActive = true);
    this->_aiComponent->ChangeState(__S(96), false);
    this->_aiComponent->ChangeState(__S(96), false);
    (this->_damageState->CurrentLives = ::ProjectZ::InGame::GameObjects::EnemyLives::Tektite);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyTektite::OnBurn() -> void {
    (this->_body->Bounciness = 0.45f);
    this->_animator->Pause();
    (this->_damageField->IsActive = false);
    (this->_hitComponent->IsActive = false);
    (this->_pushComponent->IsActive = false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyTektite::InitIdle() -> void {
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    this->_animator->Play_s(__S(96));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyTektite::InitJumping() -> void {
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_Vector2_f(__S(1115), true, this->EntityPosition->get_Position(), 256.0f);
    this->_animator->Play_s(__S(1087));
    ::Microsoft::Xna::Framework::Vector2 vecDirection = ::Microsoft::Xna::Framework::Vector2{};
    if (((this->_fieldRectangle).Contains(::ProjectZ::InGame::Map::MapManager::ObjLink->get_CenterPosition()) || (!(this->_fieldRectangle).Contains(this->EntityPosition->get_X(), this->EntityPosition->get_Y()))))
    {
        (vecDirection = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - this->EntityPosition->get_Position()));
        (vecDirection).Normalize();
        (vecDirection *= 1.25f);
    }
    else
    {
        float randomDir = (static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(0, 100)) / 100.0f);
        float directionRadius = static_cast<float>((6.283185307179586 * static_cast<double>(randomDir)));
        (vecDirection = ::Microsoft::Xna::Framework::Vector2(static_cast<float>(::System::Math::Cos(static_cast<double>(directionRadius))), static_cast<float>(::System::Math::Sin(static_cast<double>(directionRadius)))));
        (vecDirection *= 0.75f);
    }
    (this->_body->VelocityTarget = vecDirection);
    ((this->_body->Velocity).Z = 1.0f);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyTektite::UpdateJumping() -> void {
    if (this->_body->IsGrounded)
    {
        this->_aiComponent->ChangeState(__S(96), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyTektite::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    if ((type == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact))
    {
        (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3(((direction).X * 2.5f), ((direction).Y * 2.5f), (this->_body->Velocity).Z));
    }
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyTektite::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    ::ProjectZ::InGame::Things::Values_HitCollision hit = this->_damageState->OnHit(gameObject, direction, hitType, damage, pieceOfPower);
    if ((this->_damageState->CurrentLives <= 0))
    {
        (this->_damageField->IsActive = false);
        (this->_hitComponent->IsActive = false);
        (this->_pushComponent->IsActive = false);
    }
    return hit;
}

// ---- MBossDesertLanmolaBody.cs
auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossDesertLanmolaBody::__ctor(::ProjectZ::InGame::Map::Map* map, ::Microsoft::Xna::Framework::Vector2 position, bool isTail) -> ::ProjectZ::InGame::GameObjects::MidBoss::MBossDesertLanmolaBody* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    this->set_IsVisible(true);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f((position).X, (position).Y, 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -48, 16, 48));
    (this->CanReset = false);
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1768, __t1, [__t1]() -> void { __t1->Reset_0(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Animator* animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(2389), false);
    animator->Play_s((isTail ? __S(905) : __S(2394)));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2(0.0f, 0.0f));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -7.0f, -15.0f, 0.0f, 14.0f, 14.0f, 8.0f, true);
    ([&]() { auto __t2 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t3 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageBox, ::ProjectZ::InGame::Things::HitType::Enemy, 4))); this->AddComponent(__t2, __t3); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent>())->__ctor(this->_sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    ([&]() { auto __t4 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index; auto __t5 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_shadowComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::ShadowBodyDrawComponent>())->__ctor(this->EntityPosition))); this->AddComponent(__t4, __t5); }());
    (this->_spriteShadow = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow>())->__ctor_Map_GameObject_i_s(map, static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(924)));
    this->_spriteShadow->UpdateVisibility(false);
    return this;
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossDesertLanmolaBody::Reset_0() -> void {
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossDesertLanmolaBody::Hide() -> void {
    this->set_IsVisible(false);
    (this->_sprite->IsVisible = false);
    (this->_shadowComponent->IsActive = false);
    (this->_damageComponent->IsActive = false);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossDesertLanmolaBody::Show() -> void {
    this->set_IsVisible(true);
    (this->_sprite->IsVisible = true);
    (this->_shadowComponent->IsActive = true);
    (this->_damageComponent->IsActive = true);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossDesertLanmolaBody::Death() -> void {
    (this->_damageComponent->IsActive = false);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossDesertLanmolaBody::get_Sprite() -> ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* {
    return this->_sprite;
}

// ---- MBossRollingBones.cs
auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossRollingBones::__ctor_0() -> ::ProjectZ::InGame::GameObjects::MidBoss::MBossRollingBones* {
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::RollingBones;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(2487));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossRollingBones::__ctor_Map_i_i_s_s(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* triggerKey, ::System::String* saveKey) -> ::ProjectZ::InGame::GameObjects::MidBoss::MBossRollingBones* {
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::RollingBones;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-12, -30, 24, 32));
    (this->_triggerKey = triggerKey);
    (this->_saveKey = saveKey);
    if (((!::System::String::IsNullOrEmpty(this->_saveKey)) && ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(this->_saveKey), __S(73))))
    {
        (this->IsDead = true);
        return this;
    }
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(2488), false));
    this->_animator->Play_s(__S(232));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2(-10.0f, -23.0f));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -9, -12, 18, 12, 8); (__t1->Drag = 0.65f); (__t1->DragAir = 0.75f); (__t1->Gravity = -0.15f); (__t1->MoveCollision = ([&]() { auto __t2 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)1917, __t2, [__t2](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t2->OnMoveCollision(__a0); }); }())); (__t1->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_i_i(posX, posY))); return __t1; }()));
    (this->_roomMiddle = (((this->_body->FieldRectangle).get_Center()).Y + 4.0f));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateWaiting = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateInitJump = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t3 = this; return ::System::Delegate<void()>::Method((intptr_t)1918, __t3, [__t3]() -> void { __t3->UpdateInitJump(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateIdle = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)1919, __t4, [__t4]() -> void { __t4->UpdateIdle(); }); }()));
    stateIdle->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(300, static_cast<::System::Delegate<void(double)>*>(nullptr), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(940), false);
            return;
        }), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateJumping = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t6 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)1920, __t5, [__t5]() -> void { __t5->UpdateJumping(); }); }())); (__t6->Init = ([&]() { auto __t7 = this; return ::System::Delegate<void()>::Method((intptr_t)1921, __t7, [__t7]() -> void { __t7->InitJump(); }); }())); return __t6; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* statePushing = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    statePushing->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(500, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t8 = this; return ::System::Delegate<void()>::Method((intptr_t)1922, __t8, [__t8]() -> void { __t8->ToPushed(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* statePushed = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t9 = this; return ::System::Delegate<void()>::Method((intptr_t)1923, __t9, [__t9]() -> void { __t9->UpdatePushed(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateBlink = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateBlink->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(1000, ([&]() { auto __t10 = this; return ::System::Delegate<void(double)>::Method((intptr_t)1924, __t10, [__t10](double __a0) -> void { __t10->UpdateBlink(__a0); }); }()), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(714), false);
            return;
        }), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateDeath = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t11 = this; return ::System::Delegate<void()>::Method((intptr_t)1925, __t11, [__t11]() -> void { __t11->UpdateDeath(); }); }()));
    stateDeath->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(2000, ([&]() { auto __t12 = this; return ::System::Delegate<void(double)>::Method((intptr_t)1924, __t12, [__t12](double __a0) -> void { __t12->UpdateBlink(__a0); }); }()), ([&]() { auto __t13 = this; return ::System::Delegate<void()>::Method((intptr_t)1926, __t13, [__t13]() -> void { __t13->RemoveObject(); }); }()), true)));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->States->Add(__S(708), stateWaiting);
    this->_aiComponent->States->Add(__S(2489), stateInitJump);
    this->_aiComponent->States->Add(__S(96), stateIdle);
    this->_aiComponent->States->Add(__S(940), stateJumping);
    this->_aiComponent->States->Add(__S(2490), statePushing);
    this->_aiComponent->States->Add(__S(2491), statePushed);
    this->_aiComponent->States->Add(__S(713), stateBlink);
    this->_aiComponent->States->Add(__S(714), stateDeath);
    (this->_damageState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState* { auto __t14 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, this->_aiComponent, this->_sprite, this->_lives, 0, false, false, 396); (__t14->OnDeath = ([&]() { auto __t15 = this; return ::System::Delegate<void(bool)>::Method((intptr_t)1927, __t15, [__t15](bool __a0) -> void { __t15->OnDeath(__a0); }); }())); (__t14->BossHitSound = true); return __t14; }()));
    this->_aiComponent->ChangeState(__S(708), false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageCollider = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -7.0f, -11.0f, 0.0f, 14.0f, 11.0f, 8.0f, true);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -8.0f, -14.0f, 0.0f, 16.0f, 14.0f, 8.0f, true);
    if ((!::System::String::IsNullOrEmpty(this->_triggerKey)))
    {
        this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent>())->__ctor_KeyChangeTemplate(([&]() { auto __t16 = this; return ::System::Delegate<void()>::Method((intptr_t)1928, __t16, [__t16]() -> void { __t16->KeyChanged(); }); }()))));
    }
    ([&]() { auto __t17 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t18 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageCollider, ::ProjectZ::InGame::Things::HitType::Enemy, 4))); this->AddComponent(__t17, __t18); }());
    ([&]() { auto __t19 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t20 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* { auto __t22 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableBox, ([&]() { auto __t21 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)1929, __t21, [__t21](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t21->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())); (__t22->IsActive = false); (__t22->ArrowMultiplier = true); (__t22->BombMultiplier = true); (__t22->BoomerangMultiplier = true); (__t22->MagicRodMultiplier = true); return __t22; }()))); this->AddComponent(__t19, __t20); }());
    ([&]() { auto __t23 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t24 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_pushComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(this->_body->BodyBox, ([&]() { auto __t25 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)1930, __t25, [__t25](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t25->OnPush(__a0, __a1); }); }())))); this->AddComponent(__t23, __t24); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, this->_sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    ([&]() { auto __t26 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index; auto __t27 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent* { auto __t28 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent>())->__ctor(this->_body, this->_sprite); (__t28->ShadowWidth = 16); (__t28->ShadowHeight = 6); return __t28; }())); this->AddComponent(__t26, __t27); }());
    int32_t boneOffset = 0;
    if ((static_cast<float>(posX) > ((this->_body->FieldRectangle).X + static_cast<float>((::ProjectZ::InGame::Things::Values::FieldWidth / 2)))))
    {
        ((this->_moveDirection).X = -1.2f);
        this->_animator->Play_s(__S(890));
        (boneOffset = 80);
    }
    else
    {
        ((this->_moveDirection).X = 1.2f);
        this->_animator->Play_s(__S(240));
        (boneOffset = 32);
    }
    (this->_bone = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::MidBoss::MBossRollingBonesBone>())->__ctor(map, posX, posY, boneOffset));
    map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_bone));
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow>())->__ctor_Map_GameObject_i_s(map, static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(839));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossRollingBones::OnMoveCollision(::ProjectZ::InGame::Things::Values_BodyCollision collision) -> void {
    if (((collision & ::ProjectZ::InGame::Things::Values_BodyCollision::Floor) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)))
    {
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(841), true, 1.0f, 0.0f, false, 0.0f);
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossRollingBones::KeyChanged() -> void {
    if ((::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(708)) && ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(this->_triggerKey), __S(73))))
    {
        ::ProjectZ::Game1::AudioManager->SetMusicFadeTransition(79, 2, 350.0f);
        (this->_hitComponent->IsActive = true);
        this->_aiComponent->ChangeState(__S(2489), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossRollingBones::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    if ((type == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact))
    {
        ((this->_body->Velocity).X += ((direction).X * 0.35f));
        ((this->_body->Velocity).Y += ((direction).Y * 0.35f));
    }
    return true;
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossRollingBones::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if ((this->_damageState->IsInDamageState() || ::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(714))))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    if (pieceOfPower)
    {
        this->_aiComponent->ChangeState(__S(96), false);
    }
    (this->_body->DragAir = 0.75f);
    return this->_damageState->OnHit(gameObject, direction, hitType, damage, pieceOfPower);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossRollingBones::UpdateIdle() -> void {
    this->_animator->Play_s(::System::String::Concat(__S(1041), ::System::ToStr((((this->_moveDirection).X < 0.0f) ? 0 : 1))));
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossRollingBones::InitJump() -> void {
    if ((this->EntityPosition->get_Y() > this->_roomMiddle))
    {
        ((this->_moveDirection).Y = -0.5f);
    }
    else
    {
        ((this->_moveDirection).Y = 0.5f);
    }
    (this->_body->DragAir = 1.0f);
    (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3((this->_moveDirection).X, (this->_moveDirection).Y, 2.0f));
    (this->_body->IsGrounded = false);
    this->_animator->Play_s(::System::String::Concat(__S(2492), ::System::ToStr((((this->_moveDirection).X < 0.0f) ? 0 : 1))));
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossRollingBones::UpdateInitJump() -> void {
    if (this->_body->IsGrounded)
    {
        if ((this->_jumpCount < 3))
        {
            (this->_jumpCount++);
            if ((this->EntityPosition->get_Y() > this->_roomMiddle))
            {
                ((this->_moveDirection).Y = -0.5f);
            }
            else
            {
                ((this->_moveDirection).Y = 0.5f);
            }
            (this->_body->DragAir = 1.0f);
            (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3(((this->_moveDirection).X * 0.375f), ((this->_moveDirection).Y * 0.375f), 1.0f));
            (this->_body->IsGrounded = false);
        }
        else
        {
            this->_aiComponent->ChangeState(__S(2490), false);
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossRollingBones::UpdateJumping() -> void {
    if (this->_body->IsGrounded)
    {
        if ((((this->_body->LastVelocityCollision & ::ProjectZ::InGame::Things::Values_BodyCollision::Horizontal) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)) && (::System::Math::Sign((this->_body->Velocity).X) == ::System::Math::Sign((this->_moveDirection).X))))
        {
            this->_aiComponent->ChangeState(__S(2490), false);
            ((this->_moveDirection).X = (-(this->_moveDirection).X));
            ((this->_body->Velocity).X = ((-(this->_body->Velocity).X) * 0.125f));
            this->_animator->Play_s(::System::String::Concat(__S(1041), ::System::ToStr((((this->_moveDirection).X < 0.0f) ? 0 : 1))));
            return;
        }
        this->_aiComponent->ChangeState(__S(96), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossRollingBones::ToPushed() -> void {
    this->_bone->Push((((this->_moveDirection).X < 0.0f) ? 0 : 1));
    this->_animator->Play_s(::System::String::Concat(__S(2493), ::System::ToStr((((this->_moveDirection).X < 0.0f) ? 0 : 1))));
    this->_aiComponent->ChangeState(__S(2491), false);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossRollingBones::UpdatePushed() -> void {
    if ((!this->_animator->IsPlaying))
    {
        this->_aiComponent->ChangeState(__S(96), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossRollingBones::UpdateBlink(double time_) -> void {
    (this->_sprite->SpriteShader = ((::System::fmod_(time_, 133.0) < 66.0) ? ::ProjectZ::InGame::Graphics::Resources::DamageSpriteShader0 : static_cast<::ProjectZ::InGame::Graphics::SpriteShader*>(nullptr)));
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossRollingBones::UpdateDeath() -> void {
    (this->_burstCounter -= ::ProjectZ::Game1::DeltaTime);
    if ((this->_burstCounter < 0.0f))
    {
        (this->_burstCounter += 150.0f);
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(685), true, 1.0f, 0.0f, false, 0.0f);
    }
    (this->_deathCount += ::ProjectZ::Game1::DeltaTime);
    if ((this->_deathCount > 100.0f))
    {
        (this->_deathCount -= 100.0f);
    }
    else
    {
        return;
    }
    int32_t posX = (((static_cast<int32_t>(this->EntityPosition->get_X()) + ::ProjectZ::Game1::RandomNumber->Next(0, 32)) - 8) - 16);
    int32_t posY = ((((static_cast<int32_t>(this->EntityPosition->get_Y()) - static_cast<int32_t>(this->EntityPosition->Z)) + ::ProjectZ::Game1::RandomNumber->Next(0, 32)) - 16) - 16);
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_s_s_b(this->Map, posX, posY, ::ProjectZ::InGame::Things::Values::LayerBottom, __S(688), __S(196), true)));
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossRollingBones::RemoveObject() -> void {
    if ((!::System::String::IsNullOrEmpty(this->_saveKey)))
    {
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_saveKey, __S(73));
    }
    ::ProjectZ::Game1::AudioManager->SetMusicFadeTransition(-1, 2, 350.0f);
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(197), true, 1.0f, 0.0f, false, 0.0f);
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonFairy>())->__ctor_Map_i_i_i_s(this->Map, static_cast<int32_t>(this->EntityPosition->get_X()), static_cast<int32_t>(this->EntityPosition->get_Y()), 8, static_cast<::System::String*>(nullptr))));
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    this->_bone->Delete();
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossRollingBones::OnDeath(bool pieceOfPower) -> void {
    this->_aiComponent->ChangeState(__S(713), false);
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(689), true, 1.0f, 0.0f, false, 0.0f);
    (this->_damageField->IsActive = false);
    (this->_hitComponent->IsActive = false);
    (this->_pushComponent->IsActive = false);
    this->_bone->bossDeath();
}

// ---- ObjFairy.cs
auto ::ProjectZ::InGame::GameObjects::NPCs::ObjFairy::__ctor_0() -> ::ProjectZ::InGame::GameObjects::NPCs::ObjFairy* {
    this->_heartSpeed = 300.0f;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(2588));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjFairy::__ctor_Map_i_i_s(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* strDialogPath) -> ::ProjectZ::InGame::GameObjects::NPCs::ObjFairy* {
    this->_heartSpeed = 300.0f;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 8.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-11, -35, 22, 67));
    (this->_strDialogPath = strDialogPath);
    (this->_healMode = (::System::String::IsNullOrEmpty(strDialogPath) || strDialogPath->Contains(__S(2589))));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -5, -16, 10, 16, 8); (__t1->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_i_i(posX, posY))); (__t1->FieldLocked = false); (__t1->IgnoresZ = true); return __t1; }()));
    if ((static_cast<::System::Object*>(map) != static_cast<::System::Object*>(nullptr)))
    {
        (this->_fieldRectangle = map->GetField_i_i(posX, posY));
    }
    (this->_heartSource = ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(82)));
    ::ProjectZ::InGame::GameObjects::Base::Animator* animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(2590), false);
    animator->Play_s(__S(96));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateHidden = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t3 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t2 = this; return ::System::Delegate<void()>::Method((intptr_t)2091, __t2, [__t2]() -> void { __t2->UpdateHidden(); }); }())); (__t3->Init = ([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)2092, __t4, [__t4]() -> void { __t4->InitHidden(); }); }())); return __t3; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateIdle = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)2093, __t5, [__t5]() -> void { __t5->UpdateIdle(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateHealing = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t7 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)2094, __t6, [__t6]() -> void { __t6->UpdateHealing(); }); }())); (__t7->Init = ([&]() { auto __t8 = this; return ::System::Delegate<void()>::Method((intptr_t)2095, __t8, [__t8]() -> void { __t8->InitHealing(); }); }())); return __t7; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateDespawning = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t10 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t9 = this; return ::System::Delegate<void()>::Method((intptr_t)2096, __t9, [__t9]() -> void { __t9->UpdateDespawning(); }); }())); (__t10->Init = ([&]() { auto __t11 = this; return ::System::Delegate<void()>::Method((intptr_t)2097, __t11, [__t11]() -> void { __t11->InitDespawning(); }); }())); return __t10; }());
    this->_aiComponent->States->Add(__S(759), stateHidden);
    this->_aiComponent->States->Add(__S(96), stateIdle);
    this->_aiComponent->States->Add(__S(2591), stateHealing);
    this->_aiComponent->States->Add(__S(1027), stateDespawning);
    this->_aiComponent->ChangeState(__S(96), false);
    this->set_IsVisible(true);
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2(-11.0f, -25.0f));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::ObjectCollisionComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::ObjectCollisionComponent>())->__ctor_Rectangle_ObjectCollisionTemplate(::Microsoft::Xna::Framework::Rectangle(((posX + 8) - 3), (posY + 16), 6, 30), ([&]() { auto __t12 = this; return ::System::Delegate<void(::ProjectZ::InGame::GameObjects::Base::GameObject*)>::Method((intptr_t)2098, __t12, [__t12](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0) -> void { __t12->OnCollision(__a0); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent>())->__ctor_DrawTemplate_i_CPosition(([&]() { auto __t13 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)2099, __t13, [__t13](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t13->Draw(__a0); }); }()), ::ProjectZ::InGame::Things::Values::LayerTop, this->EntityPosition)));
    ([&]() { auto __t14 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index; auto __t15 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_shadowComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::ShadowBodyDrawComponent>())->__ctor(this->EntityPosition))); this->AddComponent(__t14, __t15); }());
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow>())->__ctor_Map_GameObject_i_s(map, static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(924));
    this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjFairy::UpdatePosition() -> void {
    (this->EntityPosition->Z = (12.0f + (::System::MathF::Sin(((static_cast<float>(::ProjectZ::Game1::TotalGameTime) / 1100.0f) * 3.1415927f)) * 4.0f)));
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjFairy::InitHidden() -> void {
    (this->_hiddenStartTime = ::ProjectZ::Game1::TotalGameTime);
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjFairy::UpdateHidden() -> void {
    (this->_spawnState = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::MoveToTarget_f_f_f(this->_spawnState, 0.0f, (0.05f * ::ProjectZ::Game1::TimeMultiplier)));
    (this->_color = (::Microsoft::Xna::Framework::Color::get_White() * this->_spawnState));
    (this->_shadowComponent->Transparency = this->_spawnState);
    if ((((this->_hiddenStartTime + 10000.0) < ::ProjectZ::Game1::TotalGameTime) && (::ProjectZ::Game1::GameManager->CurrentHealth < (::ProjectZ::Game1::GameManager->MaxHearts * 4))))
    {
        this->_aiComponent->ChangeState(__S(96), false);
        this->set_IsVisible(true);
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjFairy::UpdateIdle() -> void {
    (this->_spawnState = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::MoveToTarget_f_f_f(this->_spawnState, 1.0f, (0.05f * ::ProjectZ::Game1::TimeMultiplier)));
    (this->_color = (::Microsoft::Xna::Framework::Color::get_White() * this->_spawnState));
    (this->_shadowComponent->Transparency = this->_spawnState);
    this->UpdatePosition();
    if ((this->_healMode && (::ProjectZ::Game1::GameManager->CurrentHealth >= (::ProjectZ::Game1::GameManager->MaxHearts * 4))))
    {
        this->set_IsVisible(false);
        this->_aiComponent->ChangeState(__S(759), false);
        if (this->_musicPlaying)
        {
            ::ProjectZ::Game1::AudioManager->SetMusicFadeTransition(-1, 2, 350.0f);
            (this->_musicPlaying = false);
        }
    }
    bool _stateIdle = ::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(96));
    if (((_stateIdle && (!this->_musicPlaying)) && this->get__playerInField()))
    {
        ::ProjectZ::Game1::AudioManager->SetMusicFadeTransition(11, 2, 350.0f);
        (this->_musicPlaying = true);
    }
    else
    {
        if ((this->_musicPlaying && (!this->get__playerInField())))
        {
            ::ProjectZ::Game1::AudioManager->SetMusicFadeTransition(-1, 2, 350.0f);
            (this->_musicPlaying = false);
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjFairy::InitHealing() -> void {
    (this->_heartTimer = -1.0f);
    int32_t healingSteps = 14;
    int32_t neededSteps = ((::ProjectZ::Game1::GameManager->MaxHearts * 4) - ::ProjectZ::Game1::GameManager->CurrentHealth);
    (this->_healStepAmount = ::System::Math::Clamp(static_cast<int32_t>(::System::Math::Ceiling(static_cast<double>((static_cast<float>(neededSteps) / static_cast<float>(healingSteps))))), 1, 8));
    ::ProjectZ::Game1::GameManager->StartDialogPath(__S(473));
    (::ProjectZ::Game1::GameManager->InGameOverlay->DisableInventoryToggle = true);
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjFairy::UpdateHealing() -> void {
    this->UpdatePosition();
    if (::ProjectZ::Game1::GameManager->InGameOverlay->TextboxOverlay->IsOpen)
    {
        return;
    }
    ::ProjectZ::InGame::Map::MapManager::ObjLink->FreezePlayer();
    (this->_heartTimer += ::ProjectZ::Game1::DeltaTime);
    if ((this->_heartTimer > 500.0f))
    {
        (this->_healCounter += ::ProjectZ::Game1::DeltaTime);
    }
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(2349), false, 1.0f, 0.0f, false, 0.0f);
    if ((this->_healCounter > 250.0f))
    {
        (this->_healCounter -= 250.0f);
        if ((::ProjectZ::Game1::GameManager->CurrentHealth < (::ProjectZ::Game1::GameManager->MaxHearts * 4)))
        {
            ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(2349), true, 1.0f, 0.0f, false, 0.0f);
            ::ProjectZ::Game1::GameManager->HealPlayer(this->_healStepAmount);
        }
    }
    if ((this->_heartTimer > 4000.0f))
    {
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(2592), true, 1.0f, 0.0f, false, 0.0f);
        this->_aiComponent->ChangeState(__S(1027), false);
    }
    (::ProjectZ::Game1::GameManager->InGameOverlay->DisableInventoryToggle = true);
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjFairy::InitDespawning() -> void {
    (this->_despawnCounter = 1000.0f);
    ::ProjectZ::Game1::AudioManager->SetMusicFadeTransition(-1, 2, 350.0f);
    (this->_musicPlaying = false);
    (::ProjectZ::Game1::GameManager->InGameOverlay->DisableInventoryToggle = true);
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjFairy::UpdateDespawning() -> void {
    this->UpdatePosition();
    (this->_despawnCounter -= ::ProjectZ::Game1::DeltaTime);
    if ((this->_despawnCounter <= 0.0f))
    {
        (this->_spawnState = 0.0f);
        this->set_IsVisible(false);
        this->_aiComponent->ChangeState(__S(759), false);
    }
    float despawnState = (::Microsoft::Xna::Framework::MathHelper::Clamp((this->_despawnCounter / 500.0f), 0.0f, 1.0f) * (0.75f + (static_cast<float>(::System::Math::Cos(static_cast<double>((this->_despawnCounter / 15.0f)))) * 0.25f)));
    (this->_color = (::Microsoft::Xna::Framework::Color::get_White() * despawnState));
    (this->_shadowComponent->Transparency = despawnState);
    (::ProjectZ::Game1::GameManager->InGameOverlay->DisableInventoryToggle = true);
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjFairy::OnCollision(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject) -> void {
    if ((!::System::String::IsNullOrEmpty(this->_strDialogPath)))
    {
        if (((this->_healMode && this->get_IsVisible()) || ((!this->_healMode) && (!this->_shownDialog))))
        {
            ::ProjectZ::Game1::GameManager->StartDialogPath(this->_strDialogPath);
        }
        (this->_shownDialog = true);
        if ((!this->_healMode))
        {
            return;
        }
    }
    if ((::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(96)) && (this->_spawnState >= 1.0f)))
    {
        this->_aiComponent->ChangeState(__S(2591), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjFairy::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    (this->_sprite->Color = this->_color);
    this->_sprite->Draw(spriteBatch);
    if ((::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(2591)) || ::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(1027))))
    {
        this->DrawHearts(spriteBatch);
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjFairy::DrawHearts(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    {
        int32_t i = 0;
        for (; (i < 10); (i++))
        {
            if ((this->_heartTimer < (static_cast<float>(i) * this->_heartSpeed)))
            {
                return;
            }
            ::Microsoft::Xna::Framework::Vector2 position = ::Microsoft::Xna::Framework::Vector2(((this->EntityPosition->get_Position()).X - 3.5f), ((this->EntityPosition->get_Position()).Y + 20.0f));
            double angle = (((static_cast<double>(i) / 5.0) * 3.141592653589793) - ((static_cast<double>((this->_heartTimer / this->_heartSpeed)) * 3.141592653589793) / 5.0));
            (position += (::Microsoft::Xna::Framework::Vector2(static_cast<float>(::System::Math::Sin(angle)), (-static_cast<float>(::System::Math::Cos(angle)))) * 36.0f));
            ::ProjectZ::InGame::Graphics::DrawHelper::DrawNormalized_SpriteBatch_DictAtlasEntry_Vector2_Color(spriteBatch, this->_heartSource, position, this->_color);
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjFairy::get__playerInField() -> bool {
    return (this->_fieldRectangle).Contains(::ProjectZ::InGame::Map::MapManager::ObjLink->get_CenterPosition());
}

// ---- ObjPersonNew.cs
auto ::ProjectZ::InGame::GameObjects::NPCs::ObjPersonNew::__ctor_0() -> ::ProjectZ::InGame::GameObjects::NPCs::ObjPersonNew* {
    this->_directionMode = true;
    this->_zoraLives = ::ProjectZ::InGame::GameObjects::EnemyLives::RiverZora;
    this->_zoraDropIndex = 2;
    this->_nextMoveStep = ::System::gc_new<::System::Collections::Generic::Queue<::ProjectZ::InGame::GameObjects::NPCs::ObjPersonNew_MoveStep>>();
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(2171));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjPersonNew::__ctor_Map_i_i_s_s_s_s_Rectangle_b_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* spawnCondition, ::System::String* animationId, ::System::String* dialogId, ::System::String* animationName, ::Microsoft::Xna::Framework::Rectangle bodyRectangle, bool binaryFacing, int32_t lookrange) -> ::ProjectZ::InGame::GameObjects::NPCs::ObjPersonNew* {
    this->_directionMode = true;
    this->_zoraLives = ::ProjectZ::InGame::GameObjects::EnemyLives::RiverZora;
    this->_zoraDropIndex = 2;
    this->_nextMoveStep = ::System::gc_new<::System::Collections::Generic::Queue<::ProjectZ::InGame::GameObjects::NPCs::ObjPersonNew_MoveStep>>();
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    if (::System::String::IsNullOrEmpty(animationId))
    {
        (this->IsDead = true);
        return this;
    }
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(((bodyRectangle).X - ((bodyRectangle).Width / 2)), ((bodyRectangle).Y - (bodyRectangle).Height), (bodyRectangle).Width, (bodyRectangle).Height));
    (this->_lookRange = lookrange);
    (this->_spawnCondition = spawnCondition);
    (this->_animationId = animationId);
    (this->_dialogId = dialogId);
    (this->_animationName = animationName);
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(::System::String::Concat(__S(2594), this->_animationId), false));
    (this->_binaryFacing = binaryFacing);
    (this->_isNpcRichard = ::System::String::op_Equality(this->_animationId, __S(2749)));
    (this->_isNpcTarin = ::System::String::op_Equality(this->_animationId, __S(2750)));
    (this->_isNpcZora = ::System::String::op_Equality(this->_animationId, __S(2751)));
    if ((static_cast<::System::Object*>(this->_animator) == static_cast<::System::Object*>(nullptr)))
    {
        (this->IsDead = true);
        return this;
    }
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    int32_t bodyOffsetX = ((bodyRectangle).X - ((bodyRectangle).Width / 2));
    int32_t bodyOffsetY = ((bodyRectangle).Y - (bodyRectangle).Height);
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, bodyOffsetX, bodyOffsetY, (bodyRectangle).Width, (bodyRectangle).Height, (bodyRectangle).Height); (__t1->Gravity = -0.15f); return __t1; }()));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2::get_Zero())));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    ([&]() { auto __t2 = ::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index; auto __t3 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_collisionComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyCollisionComponent>())->__ctor(this->_body, static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(278529)))); this->AddComponent(__t2, __t3); }());
    ([&]() { auto __t4 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index; auto __t5 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_drawComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent* { auto __t6 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, this->_sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer); (__t6->WaterOutline = false); return __t6; }()))); this->AddComponent(__t4, __t5); }());
    ([&]() { auto __t7 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index; auto __t8 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_shadowComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent>())->__ctor(this->_body, this->_sprite))); this->AddComponent(__t7, __t8); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent>())->__ctor_KeyChangeTemplate(([&]() { auto __t9 = this; return ::System::Delegate<void()>::Method((intptr_t)2226, __t9, [__t9]() -> void { __t9->OnKeyChange(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t10 = this; return ::System::Delegate<void()>::Method((intptr_t)2227, __t10, [__t10]() -> void { __t10->Update(); }); }()))));
    if ((!::System::String::IsNullOrEmpty(this->_dialogId)))
    {
        ([&]() { auto __t11 = ::ProjectZ::InGame::GameObjects::Base::Components::InteractComponent::Index; auto __t12 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_interactionComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::InteractComponent>())->__ctor(this->_body->BodyBox, ([&]() { auto __t13 = this; return ::System::Delegate<bool()>::Method((intptr_t)2228, __t13, [__t13]() -> bool { return __t13->Interact(); }); }())))); this->AddComponent(__t11, __t12); }());
    }
    if ((this->_isNpcTarin && ::System::String::op_Equality(this->_animationName, __S(265))))
    {
        (this->_shadowComponent->IsActive = false);
    }
    if (this->_isNpcZora)
    {
        (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
        (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
        this->_aiComponent->States->Add(__S(2752), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0());
        this->_aiComponent->ChangeState(__S(2752), false);
        (this->_damageState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState* { auto __t14 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, this->_aiComponent, this->_sprite, this->_zoraLives, this->_zoraDropIndex, true, true, 396); (__t14->HitMultiplierX = 1.5f); (__t14->HitMultiplierY = 1.5f); (__t14->FlameOffset = ::Microsoft::Xna::Framework::Point(0, 2)); return __t14; }()));
        (this->_damageState->IsActive = true);
        ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, -8.0f, -16.0f, 16.0f, 16.0f, 4.0f);
        this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
        ([&]() { auto __t15 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t16 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hittableComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* { auto __t18 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableBox, ([&]() { auto __t17 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)2229, __t17, [__t17](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t17->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())); (__t18->BoomerangMultiplier = true); return __t18; }()))); this->AddComponent(__t15, __t16); }());
    }
    if (::System::String::op_Equality(this->_animationName, __S(2639)))
    {
        this->SetVisibility(false);
    }
    else
    {
        if ((!::System::String::IsNullOrEmpty(this->_animationName)))
        {
            (this->_directionMode = false);
            this->_animator->Play_s(this->_animationName);
        }
        else
        {
            this->_animator->Play_s(__S(1225));
        }
    }
    if ((!::System::String::IsNullOrEmpty(this->_spawnCondition)))
    {
        ::System::String* spawnValue = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(this->_spawnCondition);
        if (!::System::String::op_Equality(spawnValue, __S(73)))
        {
            this->SetActive(false);
        }
    }
    ::Microsoft::Xna::Framework::Vector2 fieldPoint = ::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() - 8.0f));
    (this->_lastFieldTime = this->Map->GetUpdateState_Vector2(fieldPoint));
    (this->_objectField = this->Map->GetField_Vector2(fieldPoint));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjPersonNew::SetActive(bool isActive) -> void {
    (this->_collisionComponent->IsActive = isActive);
    (this->_interactionComponent->IsActive = isActive);
    (this->_drawComponent->IsActive = isActive);
    (this->_shadowComponent->IsActive = isActive);
    if (this->_isNpcZora)
    {
        (this->_hittableComponent->IsActive = isActive);
        (this->_damageState->IsActive = isActive);
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjPersonNew::TrySimulateTextBoxOpen() -> bool {
    if (::ProjectZ::Game1::GameManager->InGameOverlay->TextboxOverlay->IsOpen)
    {
        if ((!this->_textboxSimulated))
        {
            this->_animator->Pause();
            (this->_textboxSimulated = true);
        }
        return true;
    }
    if (this->_textboxSimulated)
    {
        this->_animator->Continue();
        (this->_textboxSimulated = false);
    }
    return false;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjPersonNew::Update() -> void {
    if ((this->_isNpcZora && !::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(2752))))
    {
        return;
    }
    if ((this->_isNpcRichard && this->TrySimulateTextBoxOpen()))
    {
        return;
    }
    this->UpdateMoving();
    this->UpdateFade();
    this->UpdateJumpMode();
    this->UpdateLookAnimation();
    if ((!::System::String::op_Equality(this->_currentAnimation, static_cast<::System::String*>(nullptr)) && (!this->_animator->IsPlaying)))
    {
        (this->_currentAnimation = static_cast<::System::String*>(nullptr));
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(::System::String::Concat(this->_dialogId, __S(2606)), __S(73));
    }
    if ((this->_isNpcTarin && ::System::String::op_Equality(this->_dialogId, __S(2753))))
    {
        if (::ProjectZ::InGame::Map::Camera::get_ClassicMode())
        {
            if (::ProjectZ::InGame::Map::MapManager::ObjLink->FieldTransition(this->_objectField))
            {
                this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
            }
        }
        else
        {
            int32_t updateState = this->Map->GetUpdateState_Vector2(this->EntityPosition->get_Position());
            if (((!this->_despawnTarin) && (this->_lastFieldTime < updateState)))
            {
                (this->_despawnTarin = true);
                (this->_fadeCounter = (this->_fadeTime = 750.0f));
            }
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjPersonNew::UpdateLookAnimation() -> void {
    if ((this->_isMoving || (!this->_directionMode)))
    {
        return;
    }
    (this->_lookCounter -= ::ProjectZ::Game1::DeltaTime);
    if ((this->_lookCounter < 0.0f))
    {
        (this->_lookCounter += 250.0f);
        this->ApplyLookDirection();
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjPersonNew::ApplyLookDirection() -> void {
    if (this->_binaryFacing)
    {
        ::Microsoft::Xna::Framework::Vector2 playerDirection = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - this->EntityPosition->get_Position());
        float playerDistance = (playerDirection).Length();
        int32_t direction = 0;
        if ((playerDistance < static_cast<float>(this->_lookRange)))
        {
            if ((::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->get_X() > this->EntityPosition->get_X()))
            {
                (direction = 2);
            }
        }
        this->_animator->Play_s(::System::String::Concat(__S(1132), ::System::ToStr(direction)));
    }
    else
    {
        ::Microsoft::Xna::Framework::Vector2 playerDistance = ::Microsoft::Xna::Framework::Vector2((::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->get_X() - this->EntityPosition->get_X()), (::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->get_Y() - (this->EntityPosition->get_Y() - 4.0f)));
        int32_t dir = 3;
        if (((playerDistance).Length() < static_cast<float>(this->_lookRange)))
        {
            (dir = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::GetDirection(playerDistance, 3.926991f));
        }
        if (::System::String::op_Equality(this->_currentAnimation, static_cast<::System::String*>(nullptr)))
        {
            int32_t animationIndex = this->_animator->GetAnimationIndex(::System::String::Concat(__S(1132), ::System::ToStr(dir)));
            if ((animationIndex >= 0))
            {
                this->_animator->Play_i(animationIndex);
            }
            else
            {
                this->_animator->Play_s(::System::String::Concat(__S(1132), (((playerDistance).Y < 0.0f) ? __S(73) : __S(464))));
            }
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjPersonNew::Interact() -> bool {
    if (((!this->_isMoving) && this->_directionMode))
    {
        (this->_lookCounter = 250.0f);
        this->ApplyLookDirection();
    }
    ::ProjectZ::Game1::GameManager->StartDialogPath(this->_dialogId);
    return true;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjPersonNew::SetMovingString(bool state) -> void {
    ::ProjectZ::Game1::GameManager->SaveManager->SetString(::System::String::Concat(this->_dialogId, __S(221)), (state ? __S(73) : __S(7)));
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjPersonNew::UpdateMoving() -> void {
    if ((!this->_isMoving))
    {
        return;
    }
    ::Microsoft::Xna::Framework::Vector2 targetDistance = (this->_targetPosition - this->EntityPosition->get_Position());
    if (((targetDistance).Length() > (this->_moveSpeed * ::ProjectZ::Game1::TimeMultiplier)))
    {
        (targetDistance).Normalize();
        (this->_body->VelocityTarget = (targetDistance * this->_moveSpeed));
        if (::System::String::op_Equality(this->_currentAnimation, static_cast<::System::String*>(nullptr)))
        {
            int32_t dir = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::GetDirection(targetDistance, 3.926991f);
            this->_animator->Play_s(::System::String::Concat(__S(1044), ::System::ToStr(dir)));
        }
    }
    else
    {
        (this->_lookCounter = 0.0f);
        (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
        this->EntityPosition->Set_Vector2(this->_targetPosition);
        if ((this->_nextMoveStep->get_Count() > 0))
        {
            this->DequeueMove();
        }
        else
        {
            (this->_isMoving = false);
            this->SetMovingString(false);
            (this->_interactionComponent->IsActive = true);
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjPersonNew::DequeueMove() -> void {
    ::ProjectZ::InGame::GameObjects::NPCs::ObjPersonNew_MoveStep move = this->_nextMoveStep->Dequeue();
    (this->_moveSpeed = (move).MoveSpeed);
    (this->_targetPosition = (this->EntityPosition->get_Position() + (move).Offset));
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjPersonNew::UpdateFade() -> void {
    if ((this->_fadeTime < 0.0f))
    {
        (this->_fadeCounter += ::ProjectZ::Game1::DeltaTime);
        if ((this->_fadeCounter >= (-this->_fadeTime)))
        {
            (this->_fadeCounter = (-this->_fadeTime));
        }
        float percentage = (this->_fadeCounter / (-this->_fadeTime));
        (this->_sprite->Color = (::Microsoft::Xna::Framework::Color::get_White() * percentage));
        (this->_shadowComponent->Transparency = percentage);
        if ((this->_fadeCounter >= (-this->_fadeTime)))
        {
            (this->_fadeTime = 0.0f);
        }
    }
    else
    {
        if ((this->_fadeTime > 0.0f))
        {
            (this->_fadeCounter -= ::ProjectZ::Game1::DeltaTime);
            if ((this->_fadeCounter <= 0.0f))
            {
                this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
            }
            else
            {
                float percentage = (this->_fadeCounter / this->_fadeTime);
                (this->_sprite->Color = (::Microsoft::Xna::Framework::Color::get_White() * percentage));
                (this->_shadowComponent->Transparency = percentage);
            }
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjPersonNew::UpdateJumpMode() -> void {
    if ((this->_jumpTime <= 0.0f))
    {
        return;
    }
    (this->_jumpCounter -= ::ProjectZ::Game1::DeltaTime);
    if ((this->_jumpCounter < 0.0f))
    {
        (this->_jumpCounter += this->_jumpTime);
        ((this->_body->Velocity).Z = 1.125f);
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjPersonNew::DisableRotating() -> void {
    (this->_directionMode = false);
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjPersonNew::SetVisibility(bool visible) -> void {
    (this->_sprite->IsVisible = visible);
    (this->_shadowComponent->IsActive = visible);
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjPersonNew::OnKeyChange() -> void {
    if ((!::System::String::IsNullOrEmpty(this->_spawnCondition)))
    {
        ::System::String* spawnValue = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(this->_spawnCondition);
        if (::System::String::op_Equality(spawnValue, __S(73)))
        {
            this->SetActive(true);
        }
    }
    ::System::String* animationString = ::System::String::Concat(this->_dialogId, __S(2608));
    ::System::String* animationValues = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(animationString);
    if (!::System::String::op_Equality(animationValues, static_cast<::System::String*>(nullptr)))
    {
        if (::System::String::op_Equality(animationValues, __S(1155)))
        {
            (this->_currentAnimation = static_cast<::System::String*>(nullptr));
        }
        else
        {
            if (!::System::String::op_Equality(animationValues, __S(0)))
            {
                this->SetVisibility(true);
                (this->_currentAnimation = animationValues);
                this->_animator->Play_s(this->_currentAnimation);
            }
            else
            {
                this->SetVisibility(false);
                (this->_currentAnimation = static_cast<::System::String*>(nullptr));
            }
        }
        ::ProjectZ::Game1::GameManager->SaveManager->RemoveString(animationString);
    }
    ::System::String* moveString = ::System::String::Concat(this->_dialogId, __S(2748));
    ::System::String* moveValue = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(moveString);
    if (!::System::String::op_Equality(moveValue, static_cast<::System::String*>(nullptr)))
    {
        ::System::Array<::System::String*>* split = moveValue->Split((char16_t)44, static_cast<::System::StringSplitOptions>(0));
        if ((split->get_Length() == 3))
        {
            int32_t offsetX = ::System::Prim<int32_t>::Parse(split->at(0));
            int32_t offsetY = ::System::Prim<int32_t>::Parse(split->at(1));
            float moveSpeed = ::System::Prim<float>::Parse(split->at(2), static_cast<::System::IFormatProvider*>(::System::Globalization::CultureInfo::get_InvariantCulture()));
            this->_nextMoveStep->Enqueue(([&]() -> ::ProjectZ::InGame::GameObjects::NPCs::ObjPersonNew_MoveStep { auto __t1 = ::ProjectZ::InGame::GameObjects::NPCs::ObjPersonNew_MoveStep{}; (__t1.MoveSpeed = moveSpeed); (__t1.Offset = ::Microsoft::Xna::Framework::Vector2(static_cast<float>(offsetX), static_cast<float>(offsetY))); return __t1; }()));
            if ((!this->_isMoving))
            {
                (this->_isMoving = true);
                this->DequeueMove();
                this->SetMovingString(true);
                (this->_body->CollisionTypes = ::ProjectZ::InGame::Things::Values_CollisionTypes::None);
                (this->_interactionComponent->IsActive = false);
            }
        }
        ::ProjectZ::Game1::GameManager->SaveManager->RemoveString(moveString);
    }
    ::System::String* jumpString = ::System::String::Concat(this->_dialogId, __S(2754));
    ::System::String* jumpValue = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(jumpString);
    if ((!::System::String::IsNullOrEmpty(jumpValue)))
    {
        ::System::Array<::System::String*>* split = jumpValue->Split((char16_t)44, static_cast<::System::StringSplitOptions>(0));
        if ((split->get_Length() == 1))
        {
            (this->_jumpTime = static_cast<float>(::System::Prim<int32_t>::Parse(jumpValue)));
        }
        else
        {
            ((this->_body->Velocity).Z = ::System::Prim<float>::Parse(split->at(0), static_cast<::System::IFormatProvider*>(::System::Globalization::CultureInfo::get_InvariantCulture())));
            (this->_body->Gravity = ::System::Prim<float>::Parse(split->at(1), static_cast<::System::IFormatProvider*>(::System::Globalization::CultureInfo::get_InvariantCulture())));
        }
        ::ProjectZ::Game1::GameManager->SaveManager->RemoveString(jumpString);
    }
    ::System::String* rangeString = ::System::String::Concat(this->_dialogId, __S(2755));
    ::System::String* rangeValue = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(rangeString);
    if ((!::System::String::IsNullOrEmpty(rangeValue)))
    {
        (this->_lookRange = ::System::Prim<int32_t>::Parse(rangeValue));
        ::ProjectZ::Game1::GameManager->SaveManager->RemoveString(rangeString);
    }
    ::System::String* fadeString = ::System::String::Concat(this->_dialogId, __S(2756));
    ::System::String* fadeValue = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(fadeString);
    if ((!::System::String::IsNullOrEmpty(fadeValue)))
    {
        (this->_fadeTime = static_cast<float>(::System::Prim<int32_t>::Parse(fadeValue)));
        (this->_fadeCounter = this->_fadeTime);
        this->UpdateFade();
        ::ProjectZ::Game1::GameManager->SaveManager->RemoveString(fadeString);
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjPersonNew::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* originObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if (((hitType & ::ProjectZ::InGame::Things::HitType::AnySword) != static_cast<::ProjectZ::InGame::Things::HitType>(0)))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    if (((hitType & ::ProjectZ::InGame::Things::HitType::PegasusBootsPush) != static_cast<::ProjectZ::InGame::Things::HitType>(0)))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    if (this->_isMoving)
    {
        (this->_isMoving = false);
        this->SetMovingString(false);
        (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    }
    return this->_damageState->OnHit(originObject, direction, hitType, damage, pieceOfPower);
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjPersonNew::get_Body() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* {
    return this->_body;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjPersonNew::get_Animator() -> ::ProjectZ::InGame::GameObjects::Base::Animator* {
    return this->_animator;
}

// ---- ObjCrystalRespawner.cs
auto ::ProjectZ::InGame::GameObjects::Things::CrystalRespawner::__ctor(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* spriteId, ::System::String* dialogPath, bool isHardCrystal, int32_t color) -> ::ProjectZ::InGame::GameObjects::Things::CrystalRespawner* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(0, 0, 16, 16));
    (this->_spriteId = spriteId);
    (this->_dialogPath = dialogPath);
    (this->_isHardCrystal = isHardCrystal);
    (this->_color = color);
    (this->_lastFieldTime = this->Map->GetUpdateState_Vector2(this->EntityPosition->get_Position()));
    (this->_objectField = this->Map->GetField_Vector2(::Microsoft::Xna::Framework::Vector2(static_cast<float>((posX + 8)), static_cast<float>((posY + 8)))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1506, __t1, [__t1]() -> void { __t1->Update(); }); }()))));
    this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::CrystalRespawner::Update() -> void {
    if (::ProjectZ::InGame::Map::Camera::get_ClassicMode())
    {
        if (::ProjectZ::InGame::Map::MapManager::ObjLink->FieldTransition(this->_objectField))
        {
            this->SpawnCrystal();
        }
    }
    else
    {
        int32_t updateState = this->Map->GetUpdateState_Vector2(this->EntityPosition->get_Position());
        if ((this->_lastFieldTime < updateState))
        {
            this->SpawnCrystal();
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::CrystalRespawner::SpawnCrystal() -> void {
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjCrystal>())->__ctor(this->Map, static_cast<int32_t>(this->EntityPosition->get_X()), static_cast<int32_t>(this->EntityPosition->get_Y()), this->_spriteId, this->_color, this->_isHardCrystal, this->_dialogPath)));
}

// ---- ObjFinalBackgroundStairs.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackgroundStairs::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackgroundStairs* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1520));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackgroundStairs::__ctor_Map_i_i_s(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* despawnKey) -> ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackgroundStairs* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->_despawnKey = despawnKey);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_s_CPosition_Vector2(__S(1521), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>((posY + 1)), 0.0f), ::Microsoft::Xna::Framework::Vector2(0.0f, -1.0f)); (__t1->SpriteShader = ::ProjectZ::InGame::Graphics::Resources::ThanosSpriteShader0); return __t1; }());
    ::ProjectZ::InGame::Graphics::Resources::ThanosSpriteShader0->FloatParameter->set_Item(__S(282), 0.0f);
    if ((!::System::String::IsNullOrEmpty(this->_despawnKey)))
    {
        this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent>())->__ctor_KeyChangeTemplate(([&]() { auto __t2 = this; return ::System::Delegate<void()>::Method((intptr_t)1522, __t2, [__t2]() -> void { __t2->OnKeyChange(); }); }()))));
    }
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t3 = this; return ::System::Delegate<void()>::Method((intptr_t)1523, __t3, [__t3]() -> void { __t3->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent>())->__ctor(sprite, ::ProjectZ::InGame::Things::Values::LayerBackground)));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackgroundStairs::OnKeyChange() -> void {
    if (((!this->_despawning) && ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(this->_despawnKey), __S(73))))
    {
        (this->_despawning = true);
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackgroundStairs::Update() -> void {
    if ((!this->_despawning))
    {
        return;
    }
    (this->_despawnCounter += static_cast<double>(::ProjectZ::Game1::DeltaTime));
    if ((this->_despawnCounter > 500.0))
    {
        this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
        return;
    }
    float percentage = (static_cast<float>(this->_despawnCounter) / 500.0f);
    ::ProjectZ::InGame::Graphics::Resources::ThanosSpriteShader0->FloatParameter->set_Item(__S(282), percentage);
}

// ---- ObjIceBlock.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjIceBlock::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Things::ObjIceBlock* {
    this->_isActive = true;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1542));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjIceBlock::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Things::ObjIceBlock* {
    this->_isActive = true;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 8)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -8, 16, 16));
    (this->_field = map->GetField_i_i(posX, posY));
    (this->_posX = posX);
    (this->_posY = posY);
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1543), false));
    this->_animator->Play_s(__S(96));
    (this->_animationLength = this->_animator->GetAnimationTime_i_i(0, this->_animator->get_CurrentAnimation()->Frames->get_Length()));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2(-8.0f, -8.0f));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -7.0f, -7.0f, 0.0f, 14.0f, 14.0f, 8.0f, true);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* collisionBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -8.0f, -8.0f, 0.0f, 16.0f, 16.0f, 16.0f, true);
    ([&]() { auto __t1 = ::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index; auto __t2 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_collisionComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BoxCollisionComponent>())->__ctor(collisionBox, static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(131073)))); this->AddComponent(__t1, __t2); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableBox, ([&]() { auto __t3 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)1541, __t3, [__t3](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t3->OnHit(__a0, __a1, __a2, __a3, __a4); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(collisionBox, ([&]() { auto __t4 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)1542, __t4, [__t4](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t4->OnPush(__a0, __a1); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)1543, __t5, [__t5]() -> void { __t5->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent>())->__ctor(this->_sprite, ::ProjectZ::InGame::Things::Values::LayerBottom)));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjIceBlock::Update() -> void {
    this->_animator->SetFrame(0);
    this->_animator->SetTime(::System::fmod_(::ProjectZ::Game1::TotalGameTime, static_cast<double>(this->_animationLength)));
    this->_animator->Update();
    if (((!this->_isActive) && (!(this->_field).Contains(::ProjectZ::InGame::Map::MapManager::ObjLink->get_CenterPosition()))))
    {
        (this->_respawnCounter -= ::ProjectZ::Game1::DeltaTime);
        if ((this->_respawnCounter <= 0.0f))
        {
            this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_s_s_b(this->Map, (static_cast<int32_t>(this->EntityPosition->get_X()) - 8), (static_cast<int32_t>(this->EntityPosition->get_Y()) - 7), ::ProjectZ::InGame::Things::Values::LayerTop, __S(688), __S(196), true)));
            this->SetActive(true);
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjIceBlock::SetActive(bool state) -> void {
    (this->_isActive = state);
    (this->_collisionComponent->IsActive = state);
    (this->_sprite->IsVisible = state);
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjIceBlock::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType pushType) -> bool {
    if ((!this->_isActive))
    {
        return false;
    }
    if ((!::ProjectZ::InGame::Things::GameSettings::NoHelperText))
    {
        ::ProjectZ::Game1::GameManager->StartDialogPath(__S(1544));
    }
    return false;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjIceBlock::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if ((gameObject->GetType() == ::System::TypeOf<::ProjectZ::InGame::GameObjects::Effects::ObjBurningEffect>()))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    if (((!this->_isActive) || ((hitType & static_cast<::ProjectZ::InGame::Things::HitType>(259)) != static_cast<::ProjectZ::InGame::Things::HitType>(0))))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    if ((hitType != ::ProjectZ::InGame::Things::HitType::MagicRod))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::Repelling;
    }
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(685), true, 1.0f, 0.0f, false, 0.0f);
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjIceBlockRespawner>())->__ctor(this->Map, this->_posX, this->_posY, false)));
    ::ProjectZ::InGame::GameObjects::Effects::ObjAnimator* animation = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_i_i_s_s_b(this->Map, static_cast<int32_t>(this->EntityPosition->get_X()), static_cast<int32_t>(this->EntityPosition->get_Y()), 0, 0, ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(1545), __S(196), true);
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(animation));
    (this->_respawnCounter = 1000.0f);
    this->SetActive(false);
    return ::ProjectZ::InGame::Things::Values_HitCollision::None;
}

// ---- ObjLightSprite.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjLightSprite::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Things::ObjLightSprite* {
    this->light_source = true;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1581));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjLightSprite::__ctor_Map_i_i_s_i_i_i_i_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* spriteId, int32_t colorR, int32_t colorG, int32_t colorB, int32_t colorA, int32_t layer, int32_t rotation) -> ::ProjectZ::InGame::GameObjects::Things::ObjLightSprite* {
    this->light_source = true;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    ::System::String* modFile = ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::get_PathLAHDMods(), __S(1583));
    ::ProjectZ::InGame::Things::ModFile::Parse(modFile, static_cast<::System::Object*>(this));
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    if ((!::System::String::IsNullOrEmpty(spriteId)))
    {
        (this->_sprite = ::ProjectZ::InGame::Graphics::Resources::GetSprite(spriteId));
    }
    if ((static_cast<::System::Object*>(this->_sprite) == static_cast<::System::Object*>(nullptr)))
    {
        (this->IsDead = true);
        return this;
    }
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(0, 0, (this->_sprite->SourceRectangle).Width, (this->_sprite->SourceRectangle).Height));
    (this->_position = ::Microsoft::Xna::Framework::Vector2((this->EntityPosition->get_X() + (this->_sprite->Origin).X), (this->EntityPosition->get_Y() + (this->_sprite->Origin).Y)));
    (this->_lightColor = (::Microsoft::Xna::Framework::Color(colorR, colorG, colorB) * (static_cast<float>(colorA) / 255.0f)));
    (this->_rotation = ((static_cast<float>(rotation) * 3.1415927f) / 2.0f));
    ([&]() { auto __t1 = ::ProjectZ::InGame::GameObjects::Base::Components::LightDrawComponent::Index; auto __t2 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::LightDrawComponent* { auto __t4 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::LightDrawComponent>())->__ctor_DrawTemplate(([&]() { auto __t3 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)1580, __t3, [__t3](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t3->DrawLight(__a0); }); }())); (__t4->Layer = layer); return __t4; }())); this->AddComponent(__t1, __t2); }());
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjLightSprite::DrawLight(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    if ((this->light_source && ::ProjectZ::InGame::Things::GameSettings::ObjectLights))
    {
        spriteBatch->Draw(this->_sprite->Texture, this->_position, ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(this->_sprite->ScaledRectangle)), this->_lightColor, this->_rotation, this->_sprite->ScaledOrigin, this->_sprite->Scale, static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0), 0.0f);
    }
}

// ---- ObjOnHitKeySetter.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjOnHitKeySetter::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Things::ObjOnHitKeySetter* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1607));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjOnHitKeySetter::__ctor_Map_i_i_s_i_b_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* strKey, int32_t weaponType, bool reset, int32_t width, int32_t height) -> ::ProjectZ::InGame::GameObjects::Things::ObjOnHitKeySetter* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    if (::System::String::IsNullOrEmpty(strKey))
    {
        (this->IsDead = true);
        return this;
    }
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(0, 0, width, height));
    (this->_strKey = strKey);
    (this->_weaponType = static_cast<::ProjectZ::InGame::Things::HitType>(weaponType));
    if (reset)
    {
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_strKey, __S(7));
    }
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* box = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, 0.0f, 0.0f, static_cast<float>(width), static_cast<float>(height), 16.0f);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(box, ([&]() { auto __t1 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)1609, __t1, [__t1](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t1->OnHit(__a0, __a1, __a2, __a3, __a4); }); }()))));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjOnHitKeySetter::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* originObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType type, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if (((type & this->_weaponType) != static_cast<::ProjectZ::InGame::Things::HitType>(0)))
    {
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_strKey, __S(73));
        this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
        return ::ProjectZ::InGame::Things::Values_HitCollision::Blocking;
    }
    return ::ProjectZ::InGame::Things::Values_HitCollision::None;
}

// ---- ObjPullBridge.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjPullBridge::__ctor(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* strKey, bool up) -> ::ProjectZ::InGame::GameObjects::Things::ObjPullBridge* {
    this->_holeList = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->_min = 6;
    this->_max = 72;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map_s(map, __S(1613));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(0, (up ? 0 : -64), 16, 80));
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->ResetPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->CanReset = true);
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1625, __t1, [__t1]() -> void { __t1->Reset(); }); }()));
    (this->_strKey = strKey);
    (this->_up = up);
    (this->_spritePullBridge = ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(1613)));
    (this->_spriteStart = ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(1614)));
    (this->_spriteMiddle = ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(1615)));
    (this->_spriteEnd = ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(1616)));
    (this->_spriteHook = ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(1617)));
    (this->_spriteRope = ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(1618)));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* _hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_f_f_f_f_f_f(static_cast<float>((posX + 4)), static_cast<float>((posY + 2)), 0.0f, 8.0f, 12.0f, 8.0f);
    ([&]() { auto __t2 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t3 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(_hittableBox, ([&]() { auto __t4 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)1626, __t4, [__t4](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t4->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())))); this->AddComponent(__t2, __t3); }());
    ([&]() { auto __t5 = ::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index; auto __t6 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_updateComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t7 = this; return ::System::Delegate<void()>::Method((intptr_t)1627, __t7, [__t7]() -> void { __t7->Update(); }); }())))); this->AddComponent(__t5, __t6); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent>())->__ctor_DrawTemplate_i_CPosition(([&]() { auto __t8 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)1628, __t8, [__t8](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t8->Draw(__a0); }); }()), ::ProjectZ::InGame::Things::Values::LayerBottom, this->EntityPosition)));
    if (((!::System::String::IsNullOrEmpty(this->_strKey)) && ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(this->_strKey), __S(73))))
    {
        this->FinishedPull();
        (this->_hitComponent->IsActive = false);
        (this->_updateComponent->IsActive = false);
    }
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjPullBridge::Reset() -> void {
    (this->_state = 0.0f);
    (this->_startedPulling = false);
    (this->_finishedPulling = false);
    (this->_hitComponent->IsActive = true);
    (this->_updateComponent->IsActive = true);
    ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_strKey, __S(7));
    if ((this->_holeList->get_Count() > 0))
    {
        for (::ProjectZ::InGame::GameObjects::Base::GameObject* hole : ::System::iter(*(this->_holeList)))
        {
            hole->set_IsActive(true);
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjPullBridge::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* originObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType type, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    int32_t dir = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::GetDirection(direction, 3.926991f);
    if (((!this->_startedPulling) && (type == ::ProjectZ::InGame::Things::HitType::Hookshot)))
    {
        if ((!((this->_up && (dir == 1)) || ((!this->_up) && (dir == 3)))))
        {
            return ::ProjectZ::InGame::Things::Values_HitCollision::RepellingParticle;
        }
        ::ProjectZ::InGame::Map::MapManager::ObjLink->Hookshot->get_HookshotPosition()->AddPositionListener(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjPullBridge>(), ([&]() { auto __t1 = this; return ::System::Delegate<void(::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition*)>::Method((intptr_t)1629, __t1, [__t1](::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition* __a0) -> void { __t1->OnPositionChange(__a0); }); }()));
        (this->_startPosition = ::ProjectZ::InGame::Map::MapManager::ObjLink->Hookshot->get_HookshotPosition()->get_Position());
        (this->_startedPulling = true);
        return ::ProjectZ::InGame::Things::Values_HitCollision::Blocking;
    }
    return ::ProjectZ::InGame::Things::Values_HitCollision::None;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjPullBridge::OnPositionChange(::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition* newPosition) -> void {
    ::Microsoft::Xna::Framework::Vector2 distance = (this->_startPosition - newPosition->get_Position());
    (this->_state = ::System::Math::Clamp((((distance).Length() + static_cast<float>(this->_min)) / static_cast<float>(this->_max)), 0.0f, 1.0f));
    if ((this->_state >= 1.0f))
    {
        this->FinishedPull();
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjPullBridge::Update() -> void {
    if (((this->_startedPulling && (!this->_finishedPulling)) && (!::ProjectZ::InGame::Map::MapManager::ObjLink->Hookshot->IsMoving)))
    {
        this->FinishedPull();
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjPullBridge::FinishedPull() -> void {
    (this->_state = 1.0f);
    (this->_finishedPulling = true);
    ::ProjectZ::InGame::Map::MapManager::ObjLink->Hookshot->get_HookshotPosition()->PositionChangedDict->Remove(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjPullBridge>());
    this->RemoveHoles();
    (this->_hitComponent->IsActive = false);
    (this->_updateComponent->IsActive = false);
    if ((!::System::String::IsNullOrEmpty(this->_strKey)))
    {
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_strKey, __S(73));
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjPullBridge::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    int32_t state = static_cast<int32_t>(::System::Math::Floor(static_cast<double>(((this->_state * static_cast<float>(this->_max)) / 8.0f))));
    ::Microsoft::Xna::Framework::Vector2 rawStart = ::Microsoft::Xna::Framework::Vector2(((this->EntityPosition->get_Position()).X + 8.0f), ((this->EntityPosition->get_Position()).Y + static_cast<float>((this->_up ? 0 : 16))));
    ::Microsoft::Xna::Framework::Vector2 startPosition = (::ProjectZ::InGame::Things::GameSettings::PixelSnapping ? ::Microsoft::Xna::Framework::Vector2(::System::MathF::Round((rawStart).X), ::System::MathF::Round((rawStart).Y)) : rawStart);
    ::Microsoft::Xna::Framework::Vector2 position = startPosition;
    int32_t dir = (this->_up ? 1 : -1);
    if (((this->_state * static_cast<float>(this->_max)) <= static_cast<float>(this->_min)))
    {
        ::Microsoft::Xna::Framework::Vector2 p = (::ProjectZ::InGame::Things::GameSettings::PixelSnapping ? ::Microsoft::Xna::Framework::Vector2(::System::MathF::Round((position).X), ::System::MathF::Round(((position).Y + static_cast<float>((dir * 16))))) : ::Microsoft::Xna::Framework::Vector2((position).X, ((position).Y + static_cast<float>((dir * 16)))));
        spriteBatch->Draw(this->_spritePullBridge->Texture, p, ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(this->_spritePullBridge->ScaledRectangle)), ::Microsoft::Xna::Framework::Color::get_White(), (this->_up ? 3.1415927f : 0.0f), ::Microsoft::Xna::Framework::Vector2((static_cast<float>((this->_spritePullBridge->ScaledRectangle).Width) / 2.0f), 0.0f), ::Microsoft::Xna::Framework::Vector2::get_One(), static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0), 0.0f);
        return;
    }
    if ((state >= 9))
    {
        ((position).Y = ((startPosition).Y + (((6.0f + (this->_state * static_cast<float>(this->_max))) + 2.0f) * static_cast<float>(dir))));
        ::Microsoft::Xna::Framework::Vector2 p = (::ProjectZ::InGame::Things::GameSettings::PixelSnapping ? ::Microsoft::Xna::Framework::Vector2(::System::MathF::Round((position).X), ::System::MathF::Round((position).Y)) : position);
        spriteBatch->Draw(this->_spriteEnd->Texture, p, ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(this->_spriteEnd->ScaledRectangle)), ::Microsoft::Xna::Framework::Color::get_White(), (this->_up ? 3.1415927f : 0.0f), ::Microsoft::Xna::Framework::Vector2((static_cast<float>((this->_spriteEnd->ScaledRectangle).Width) / 2.0f), 0.0f), ::Microsoft::Xna::Framework::Vector2::get_One(), static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0), 0.0f);
    }
    else
    {
        ((position).Y = ((startPosition).Y + (((6.0f + (this->_state * static_cast<float>(this->_max))) - 4.0f) * static_cast<float>(dir))));
        ::Microsoft::Xna::Framework::Vector2 p = (::ProjectZ::InGame::Things::GameSettings::PixelSnapping ? ::Microsoft::Xna::Framework::Vector2(::System::MathF::Round((position).X), ::System::MathF::Round((position).Y)) : position);
        spriteBatch->Draw(this->_spriteRope->Texture, p, ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(this->_spriteRope->ScaledRectangle)), ::Microsoft::Xna::Framework::Color::get_White(), (this->_up ? 3.1415927f : 0.0f), ::Microsoft::Xna::Framework::Vector2((static_cast<float>((this->_spriteRope->ScaledRectangle).Width) / 2.0f), 0.0f), ::Microsoft::Xna::Framework::Vector2::get_One(), static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0), 0.0f);
    }
    (position = ::Microsoft::Xna::Framework::Vector2((startPosition).X, ((startPosition).Y + static_cast<float>((((state * 8) + 6) * dir)))));
    {
        int32_t y = 0;
        for (; (y < state); (y++))
        {
            ::Microsoft::Xna::Framework::Vector2 p = (::ProjectZ::InGame::Things::GameSettings::PixelSnapping ? ::Microsoft::Xna::Framework::Vector2(::System::MathF::Round((position).X), ::System::MathF::Round((position).Y)) : position);
            spriteBatch->Draw(this->_spriteMiddle->Texture, p, ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(this->_spriteMiddle->ScaledRectangle)), ::Microsoft::Xna::Framework::Color::get_White(), (this->_up ? 3.1415927f : 0.0f), ::Microsoft::Xna::Framework::Vector2((static_cast<float>((this->_spriteMiddle->ScaledRectangle).Width) / 2.0f), 0.0f), ::Microsoft::Xna::Framework::Vector2::get_One(), static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0), 0.0f);
            ((position).Y -= static_cast<float>((8 * dir)));
        }
    }
    ::Microsoft::Xna::Framework::Vector2 startP = (::ProjectZ::InGame::Things::GameSettings::PixelSnapping ? ::Microsoft::Xna::Framework::Vector2(::System::MathF::Round((position).X), ::System::MathF::Round((position).Y)) : position);
    spriteBatch->Draw(this->_spriteStart->Texture, startP, ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(this->_spriteStart->ScaledRectangle)), ::Microsoft::Xna::Framework::Color::get_White(), (this->_up ? 3.1415927f : 0.0f), ::Microsoft::Xna::Framework::Vector2((static_cast<float>((this->_spriteStart->ScaledRectangle).Width) / 2.0f), 0.0f), ::Microsoft::Xna::Framework::Vector2::get_One(), static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0), 0.0f);
    if ((state < 9))
    {
        (position = startPosition);
        ((position).Y = ((startPosition).Y + (((6.0f + (this->_state * static_cast<float>(this->_max))) + 5.0f) * static_cast<float>(dir))));
        ::Microsoft::Xna::Framework::Vector2 p = (::ProjectZ::InGame::Things::GameSettings::PixelSnapping ? ::Microsoft::Xna::Framework::Vector2(::System::MathF::Round((position).X), ::System::MathF::Round((position).Y)) : position);
        spriteBatch->Draw(this->_spriteHook->Texture, p, ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(this->_spriteHook->ScaledRectangle)), ::Microsoft::Xna::Framework::Color::get_White(), (this->_up ? 3.1415927f : 0.0f), ::Microsoft::Xna::Framework::Vector2((static_cast<float>((this->_spriteHook->ScaledRectangle).Width) / 2.0f), 0.0f), ::Microsoft::Xna::Framework::Vector2::get_One(), static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0), 0.0f);
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjPullBridge::RemoveHoles() -> void {
    this->_holeList->Clear();
    this->Map->Objects->GetGameObjectsWithTag(this->_holeList, ::ProjectZ::InGame::Things::Values_GameObjectTag::Hole, (static_cast<int32_t>(this->EntityPosition->get_X()) + (this->EntitySize).X), (static_cast<int32_t>(this->EntityPosition->get_Y()) + (this->EntitySize).Y), ((this->EntitySize).Width - 1), ((this->EntitySize).Height - 1));
    for (::ProjectZ::InGame::GameObjects::Base::GameObject* hole : ::System::iter(*(this->_holeList)))
    {
        hole->set_IsActive(false);
    }
}

// ---- InterfaceAchievement.cs
auto ::ProjectZ::InGame::Interface::InterfaceAchievement::__ctor_0() -> ::ProjectZ::InGame::Interface::InterfaceAchievement* {
    this->_achieved = true;
    this->Translate = true;
    this->TitleOverride = __S(0);
    this->DescriptionOverride = __S(0);
    this->_title = __S(0);
    this->_description = __S(0);
    this->ImageColor = ::Microsoft::Xna::Framework::Color::get_White();
    this->ShowImageFrame = true;
    this->ImageFrameColor = ::Microsoft::Xna::Framework::Color(255, 255, 255);
    this->ShowEarnedBadge = true;
    this->EarnedBadgeScale = 0.3f;
    this->TitleScale = 0.55f;
    this->DescriptionScale = 1.0f;
    this->Padding = 2;
    this->TextGap = 4;
    this->TitleSpacing = 1;
    this->ChineseLineSpacing = 4;
    this->LockedTitleColor = ::Microsoft::Xna::Framework::Color(255, 255, 255);
    this->LockedDescriptionColor = ::Microsoft::Xna::Framework::Color(255, 255, 255);
    this->LockedImageColor = ::Microsoft::Xna::Framework::Color(110, 110, 110);
    this->LockedImageFrameColor = ::Microsoft::Xna::Framework::Color(255, 255, 255);
    this->_wrapLines = ::System::gc_new<::System::Collections::Generic::List<::System::String*>>();
    this->_wrapWidth = -1.0f;
    this->_wrapScale = -1.0f;
    this->MarqueeTitle = true;
    this->MarqueeSpeed = 24.0f;
    this->MarqueeStartDelay = 1200.0f;
    this->MarqueeEndDelay = 3000.0f;
    this->MarqueeDescription = true;
    this->DescMarqueeSpeed = 18.0f;
    this->DescMarqueeStartDelay = 1200.0f;
    this->DescMarqueeEndDelay = 3000.0f;
    this->DescBottomSlack = 0.35f;
    this->custom_achievement_color_red = 40;
    this->custom_achievement_color_grn = 64;
    this->custom_achievement_color_blu = 128;
    this->custom_achievement_select_red = 90;
    this->custom_achievement_select_grn = 110;
    this->custom_achievement_select_blu = 170;
    this->custom_achievement_title_red = 255;
    this->custom_achievement_title_grn = 255;
    this->custom_achievement_title_blu = 70;
    this->custom_achievement_locked_title_red = 255;
    this->custom_achievement_locked_title_grn = 255;
    this->custom_achievement_locked_title_blu = 220;
    this->custom_achievement_locked_red = 80;
    this->custom_achievement_locked_grn = 80;
    this->custom_achievement_locked_blu = 80;
    this->custom_achievement_locked_select_red = 120;
    this->custom_achievement_locked_select_grn = 120;
    this->custom_achievement_locked_select_blu = 120;
    this->::ProjectZ::InGame::Interface::InterfaceElement::__ctor();
    ::System::String* modFile = ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::get_PathLAHDMods(), __S(3103));
    ::ProjectZ::InGame::Things::ModFile::Parse(modFile, static_cast<::System::Object*>(this));
    (this->AchievedColor = ::Microsoft::Xna::Framework::Color(this->custom_achievement_color_red, this->custom_achievement_color_grn, this->custom_achievement_color_blu));
    (this->AchievedSelectionColor = ::Microsoft::Xna::Framework::Color(this->custom_achievement_select_red, this->custom_achievement_select_grn, this->custom_achievement_select_blu));
    (this->AchievedTitleColor = ::Microsoft::Xna::Framework::Color(this->custom_achievement_title_red, this->custom_achievement_title_grn, this->custom_achievement_title_blu));
    (this->AchievedDescriptionColor = ::ProjectZ::InGame::Interface::InterfaceElement::MainTextColor);
    (this->AchievedImageColor = ::Microsoft::Xna::Framework::Color::get_White());
    (this->AchievedImageFrameColor = ::Microsoft::Xna::Framework::Color(255, 255, 255));
    (this->LockedTitleColor = ::Microsoft::Xna::Framework::Color(this->custom_achievement_locked_title_red, this->custom_achievement_locked_title_grn, this->custom_achievement_locked_title_blu));
    (this->LockedColor = ::Microsoft::Xna::Framework::Color(this->custom_achievement_locked_red, this->custom_achievement_locked_grn, this->custom_achievement_locked_blu));
    (this->LockedSelectionColor = ::Microsoft::Xna::Framework::Color(this->custom_achievement_locked_select_red, this->custom_achievement_locked_select_grn, this->custom_achievement_locked_select_blu));
    (this->TitleFont = ::ProjectZ::InGame::Graphics::Resources::GameHeaderFont);
    (this->CornerRadius = 4.0f);
    (this->Selectable = true);
    (this->_earnedImage = ::ProjectZ::InGame::Graphics::Resources::GetTexture(__S(3104)));
    this->ApplyAchievedColors();
    return this;
}

auto ::ProjectZ::InGame::Interface::InterfaceAchievement::__ctor_Point_Point_Texture2D_s_s_b_b(::Microsoft::Xna::Framework::Point size, ::Microsoft::Xna::Framework::Point margin, ::Microsoft::Xna::Framework::Graphics::Texture2D* image, ::System::String* title, ::System::String* description, bool translate, bool achieved) -> ::ProjectZ::InGame::Interface::InterfaceAchievement* {
    this->::ProjectZ::InGame::Interface::InterfaceAchievement::__ctor_0();
    (this->Size = size);
    (this->Margin = margin);
    (this->_image = image);
    (this->Translate = translate);
    if (translate)
    {
        (this->_titleKey = title);
        (this->_descKey = description);
    }
    else
    {
        (this->_title = ([&]() -> ::System::String* { auto __t1 = title; return __t1 != nullptr ? (::System::String*)__t1 : __S(0); }()));
        (this->_description = ([&]() -> ::System::String* { auto __t2 = description; return __t2 != nullptr ? (::System::String*)__t2 : __S(0); }()));
    }
    this->set_Achieved(achieved);
    return this;
}

auto ::ProjectZ::InGame::Interface::InterfaceAchievement::ApplyAchievedColors() -> void {
    (this->Color = (this->_achieved ? this->AchievedColor : this->LockedColor));
    (this->SelectionColor = (this->_achieved ? this->AchievedSelectionColor : this->LockedSelectionColor));
    (this->TitleColor = (this->_achieved ? this->AchievedTitleColor : this->LockedTitleColor));
    (this->DescriptionColor = (this->_achieved ? this->AchievedDescriptionColor : this->LockedDescriptionColor));
    (this->ImageColor = (this->_achieved ? this->AchievedImageColor : this->LockedImageColor));
    (this->ImageFrameColor = (this->_achieved ? this->AchievedImageFrameColor : this->LockedImageFrameColor));
}

auto ::ProjectZ::InGame::Interface::InterfaceAchievement::SetImage(::Microsoft::Xna::Framework::Graphics::Texture2D* image) -> void {
    (this->_image = image);
}

auto ::ProjectZ::InGame::Interface::InterfaceAchievement::SetTitle(::System::String* text) -> void {
    (this->TitleOverride = ([&]() -> ::System::String* { auto __t1 = text; return __t1 != nullptr ? (::System::String*)__t1 : __S(0); }()));
}

auto ::ProjectZ::InGame::Interface::InterfaceAchievement::SetDescription(::System::String* text) -> void {
    (this->DescriptionOverride = ([&]() -> ::System::String* { auto __t1 = text; return __t1 != nullptr ? (::System::String*)__t1 : __S(0); }()));
}

auto ::ProjectZ::InGame::Interface::InterfaceAchievement::ResolveTitle() -> ::System::String* {
    if ((!::System::String::IsNullOrEmpty(this->TitleOverride)))
    {
        return this->TitleOverride;
    }
    if ((this->Translate && !::System::String::op_Equality(this->_titleKey, static_cast<::System::String*>(nullptr))))
    {
        return ::ProjectZ::Game1::LanguageManager->GetString(this->_titleKey, __S(38), false, false);
    }
    return this->_title;
}

auto ::ProjectZ::InGame::Interface::InterfaceAchievement::ResolveDescription() -> ::System::String* {
    if ((!::System::String::IsNullOrEmpty(this->DescriptionOverride)))
    {
        return this->DescriptionOverride;
    }
    if ((this->Translate && !::System::String::op_Equality(this->_descKey, static_cast<::System::String*>(nullptr))))
    {
        return ::ProjectZ::Game1::LanguageManager->GetString(this->_descKey, __S(38), false, false);
    }
    return this->_description;
}

auto ::ProjectZ::InGame::Interface::InterfaceAchievement::PressedButton(::ProjectZ::InGame::Controls::CButtons pressedButton) -> ::ProjectZ::InGame::Interface::InterfaceElement_InputEventReturn {
    if ((pressedButton != ::ProjectZ::InGame::Controls::ControlHandler::ConfirmButton))
    {
        return ::ProjectZ::InGame::Interface::InterfaceElement_InputEventReturn::Nothing;
    }
    if ((this->ClickFunction != static_cast<::System::Delegate<void(::ProjectZ::InGame::Interface::InterfaceElement*)>*>(nullptr)))
    {
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(39), true, 1.0f, 0.0f, false, 0.0f);
        this->ClickFunction->Invoke(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this));
        return ::ProjectZ::InGame::Interface::InterfaceElement_InputEventReturn::Something;
    }
    return ::ProjectZ::InGame::Interface::InterfaceElement_InputEventReturn::Nothing;
}

auto ::ProjectZ::InGame::Interface::InterfaceAchievement::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch, ::Microsoft::Xna::Framework::Vector2 drawPosition, float scale, float transparency) -> void {
    if (((!this->get_Visible()) || this->get_Hidden()))
    {
        return;
    }
    this->::ProjectZ::InGame::Interface::InterfaceElement::Draw(spriteBatch, drawPosition, scale, transparency);
    ::System::String* title = this->ResolveTitle();
    ::System::String* desc = this->ResolveDescription();
    int32_t imageSide = ((this->Size).Y - (this->Padding * 2));
    bool hasImageArea = ((static_cast<::System::Object*>(this->_image) != static_cast<::System::Object*>(nullptr)) || this->ShowImageFrame);
    int32_t textX = (this->Padding + (hasImageArea ? (imageSide + this->TextGap) : 0));
    int32_t textWidth = (((this->Size).X - textX) - this->Padding);
    this->DrawImage(spriteBatch, drawPosition, scale, transparency, imageSide);
    ::Microsoft::Xna::Framework::Graphics::SpriteFont* titleFont = ([&]() -> ::Microsoft::Xna::Framework::Graphics::SpriteFont* { auto __t1 = this->TitleFont; return __t1 != nullptr ? (::Microsoft::Xna::Framework::Graphics::SpriteFont*)__t1 : ::ProjectZ::InGame::Graphics::Resources::GameHeaderFont; }());
    float titleLocalH = ((titleFont->MeasureString(__S(3105))).Y * this->TitleScale);
    ::System::String* safeTitle = this->FilterForFont(title, titleFont);
    float titleWinLeft = static_cast<float>(static_cast<int32_t>(((drawPosition).X + (static_cast<float>(textX) * scale))));
    float titleWinWidth = (static_cast<float>(textWidth) * scale);
    float titleY = static_cast<float>(static_cast<int32_t>(((drawPosition).Y + (static_cast<float>(this->Padding) * scale))));
    float titleGlyphScale = (scale * this->TitleScale);
    this->UpdateTitleMarquee(safeTitle, titleFont, static_cast<float>(textWidth));
    if (((!this->MarqueeTitle) || (this->_marqueeOverflow <= 0.0f)))
    {
        spriteBatch->DrawString(titleFont, safeTitle, ::Microsoft::Xna::Framework::Vector2(titleWinLeft, titleY), (this->TitleColor * transparency), 0.0f, ::Microsoft::Xna::Framework::Vector2::get_Zero(), titleGlyphScale, static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0), 0.0f);
    }
    else
    {
        float scrollScreen = (this->_marqueeScroll * scale);
        this->DrawTitleClipped(spriteBatch, titleFont, safeTitle, titleWinLeft, titleWinWidth, (titleWinLeft - scrollScreen), titleY, titleGlyphScale, (this->TitleColor * transparency));
    }
    this->EnsureWrapped(desc, static_cast<float>(textWidth));
    float lineLocalH = ((::ProjectZ::InGame::Graphics::DrawHelper::MeasureString(__S(3105))).Y * this->DescriptionScale);
    if (::System::String::op_Equality(::ProjectZ::Game1::LanguageManager->CurrentLanguageCode, __S(56)))
    {
        (lineLocalH += static_cast<float>(this->ChineseLineSpacing));
    }
    float startY = ((static_cast<float>(this->Padding) + titleLocalH) + static_cast<float>(this->TitleSpacing));
    float winBottomLocal = static_cast<float>(((this->Size).Y - this->Padding));
    float windowH = (winBottomLocal - startY);
    float contentH = (static_cast<float>(this->_wrapLines->get_Count()) * lineLocalH);
    this->UpdateDescMarquee(desc, contentH, windowH, lineLocalH);
    float winTopScreen = static_cast<float>(static_cast<int32_t>(((drawPosition).Y + (startY * scale))));
    float winBottomScreen = static_cast<float>(static_cast<int32_t>(((drawPosition).Y + (winBottomLocal * scale))));
    float descScrollScreen = (this->_descScroll * scale);
    float lineX = static_cast<float>(static_cast<int32_t>(((drawPosition).X + (static_cast<float>(textX) * scale))));
    float descScale = (scale * this->DescriptionScale);
    float lineHScreen = (lineLocalH * scale);
    bool clipping = (this->MarqueeDescription && (this->_descOverflow > 0.0f));
    {
        int32_t i = 0;
        for (; (i < this->_wrapLines->get_Count()); (i++))
        {
            float lineLocalY = (startY + (static_cast<float>(i) * lineLocalH));
            float lineYScreen = static_cast<float>(static_cast<int32_t>((((drawPosition).Y + (lineLocalY * scale)) - descScrollScreen)));
            if (((lineYScreen + lineHScreen) <= winTopScreen))
            {
                continue;
            }
            if ((lineYScreen >= winBottomScreen))
            {
                continue;
            }
            bool straddles = ((lineYScreen < winTopScreen) || ((lineYScreen + lineHScreen) > winBottomScreen));
            if ((clipping && straddles))
            {
                ::ProjectZ::InGame::Graphics::DrawHelper::DrawStringClippedV(spriteBatch, this->_wrapLines->get_Item(i), ::Microsoft::Xna::Framework::Vector2(lineX, lineYScreen), (this->DescriptionColor * transparency), descScale, winTopScreen, winBottomScreen);
            }
            else
            {
                ::ProjectZ::InGame::Graphics::DrawHelper::DrawString_SpriteBatch_s_Vector2_Color_f_Vector2_f_SpriteEffects_f(spriteBatch, this->_wrapLines->get_Item(i), ::Microsoft::Xna::Framework::Vector2(lineX, lineYScreen), (this->DescriptionColor * transparency), 0.0f, ::Microsoft::Xna::Framework::Vector2::get_Zero(), descScale, static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0), 0.0f);
            }
        }
    }
}

auto ::ProjectZ::InGame::Interface::InterfaceAchievement::DrawImage(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch, ::Microsoft::Xna::Framework::Vector2 drawPosition, float scale, float transparency, int32_t imageSide) -> void {
    float bx = ((drawPosition).X + (static_cast<float>(this->Padding) * scale));
    float by = ((drawPosition).Y + (static_cast<float>(this->Padding) * scale));
    float side = (static_cast<float>(imageSide) * scale);
    if ((static_cast<::System::Object*>(this->_image) != static_cast<::System::Object*>(nullptr)))
    {
        ::Microsoft::Xna::Framework::Rectangle src = ::Microsoft::Xna::Framework::Rectangle(0, 0, ::ProjectZ::InGame::Graphics::HdTexture::LogicalWidth(this->_image), ::ProjectZ::InGame::Graphics::HdTexture::LogicalHeight(this->_image));
        float ar = (static_cast<float>((src).Width) / static_cast<float>((src).Height));
        float dw = side;
        float dh = side;
        if ((ar >= 1.0f))
        {
            (dh = (side / ar));
        }
        else
        {
            (dw = (side * ar));
        }
        float ox = (bx + ((side - dw) / 2.0f));
        float oy = (by + ((side - dh) / 2.0f));
        spriteBatch->Draw(this->_image, ::Microsoft::Xna::Framework::Rectangle(static_cast<int32_t>(ox), static_cast<int32_t>(oy), static_cast<int32_t>(dw), static_cast<int32_t>(dh)), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(src)), (this->ImageColor * transparency));
    }
    else
    {
        if (this->ShowImageFrame)
        {
            this->DrawFrame(spriteBatch, bx, by, side, (this->ImageFrameColor * (0.6f * transparency)), ::System::Math::Max(1.0f, scale));
        }
    }
    if (((this->_achieved && this->ShowEarnedBadge) && (static_cast<::System::Object*>(this->_earnedImage) != static_cast<::System::Object*>(nullptr))))
    {
        float badgeH = (side * this->EarnedBadgeScale);
        float badgeAr = (static_cast<float>(this->_earnedImage->get_Width()) / static_cast<float>(this->_earnedImage->get_Height()));
        float badgeW = (badgeH * badgeAr);
        float badgeX = (((drawPosition).X + (static_cast<float>(((this->Size).X - this->Padding)) * scale)) - badgeW);
        float badgeY = ((by + side) - badgeH);
        spriteBatch->Draw(this->_earnedImage, ::Microsoft::Xna::Framework::Rectangle(static_cast<int32_t>(badgeX), static_cast<int32_t>(badgeY), static_cast<int32_t>(badgeW), static_cast<int32_t>(badgeH)), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>{}, (::Microsoft::Xna::Framework::Color::get_White() * transparency));
    }
}

auto ::ProjectZ::InGame::Interface::InterfaceAchievement::DrawFrame(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch, float x, float y, float side, ::Microsoft::Xna::Framework::Color color, float thickness) -> void {
    int32_t t = static_cast<int32_t>(thickness);
    int32_t s = static_cast<int32_t>(side);
    spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprWhite, ::Microsoft::Xna::Framework::Rectangle(static_cast<int32_t>(x), static_cast<int32_t>(y), s, t), color);
    spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprWhite, ::Microsoft::Xna::Framework::Rectangle(static_cast<int32_t>(x), ((static_cast<int32_t>(y) + s) - t), s, t), color);
    spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprWhite, ::Microsoft::Xna::Framework::Rectangle(static_cast<int32_t>(x), static_cast<int32_t>(y), t, s), color);
    spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprWhite, ::Microsoft::Xna::Framework::Rectangle(((static_cast<int32_t>(x) + s) - t), static_cast<int32_t>(y), t, s), color);
}

auto ::ProjectZ::InGame::Interface::InterfaceAchievement::EnsureWrapped(::System::String* text, float widthLocal) -> void {
    if (((::System::String::op_Equality(text, this->_wrapSource) && (widthLocal == this->_wrapWidth)) && (this->DescriptionScale == this->_wrapScale)))
    {
        return;
    }
    (this->_wrapSource = text);
    (this->_wrapWidth = widthLocal);
    (this->_wrapScale = this->DescriptionScale);
    this->_wrapLines->Clear();
    if (::System::String::IsNullOrEmpty(text))
    {
        return;
    }
    (text = text->Replace(__S(359), __S(18)));
    for (::System::String* paragraph : ::System::iter(*(text->Split((char16_t)10, static_cast<::System::StringSplitOptions>(0)))))
    {
        ::System::String* current = __S(0);
        if (::System::String::op_Equality(::ProjectZ::Game1::LanguageManager->CurrentLanguageCode, __S(56)))
        {
            for (char16_t c : ::System::iter(*(paragraph)))
            {
                ::System::String* test = ::System::String::Concat(current, ::System::ToStr(c));
                float testWidth = ((::ProjectZ::InGame::Graphics::DrawHelper::MeasureString(test)).X * this->DescriptionScale);
                if (((testWidth > widthLocal) && (current->get_Length() > 0)))
                {
                    this->_wrapLines->Add(current);
                    (current = ((static_cast<int32_t>(c) == 32) ? __S(0) : ::System::Prim<char16_t>::ToString(c)));
                }
                else
                {
                    (current = test);
                }
            }
        }
        else
        {
            for (::System::String* w : ::System::iter(*(paragraph->Split((char16_t)32, static_cast<::System::StringSplitOptions>(0)))))
            {
                ::System::String* test = ((current->get_Length() == 0) ? w : ::System::String::Concat(::System::String::Concat(current, __S(363)), w));
                float testWidth = ((::ProjectZ::InGame::Graphics::DrawHelper::MeasureString(test)).X * this->DescriptionScale);
                if (((testWidth > widthLocal) && (current->get_Length() > 0)))
                {
                    this->_wrapLines->Add(current);
                    (current = w);
                }
                else
                {
                    (current = test);
                }
            }
        }
        this->_wrapLines->Add(current);
    }
}

auto ::ProjectZ::InGame::Interface::InterfaceAchievement::FilterForFont(::System::String* input, ::Microsoft::Xna::Framework::Graphics::SpriteFont* font) -> ::System::String* {
    if ((::System::String::IsNullOrEmpty(input) || (static_cast<::System::Object*>(font) == static_cast<::System::Object*>(nullptr))))
    {
        return ([&]() -> ::System::String* { auto __t1 = input; return __t1 != nullptr ? (::System::String*)__t1 : __S(0); }());
    }
    ::System::Collections::ObjectModel::ReadOnlyCollection<char16_t>* supported = font->get_Characters();
    ::System::Text::StringBuilder* result = ::System::gc_new<::System::Text::StringBuilder>(input->get_Length());
    for (char16_t c : ::System::iter(*(input)))
    {
        result->Append((supported->Contains(c) ? c : (char16_t)63));
    }
    return result->ToString();
}

auto ::ProjectZ::InGame::Interface::InterfaceAchievement::UpdateTitleMarquee(::System::String* title, ::Microsoft::Xna::Framework::Graphics::SpriteFont* font, float windowWidthLocal) -> void {
    float fullWidth = ((font->MeasureString(title)).X * this->TitleScale);
    float overflow = (fullWidth - windowWidthLocal);
    if ((!::System::String::op_Equality(title, this->_marqueeSource) || (overflow != this->_marqueeOverflow)))
    {
        (this->_marqueeSource = title);
        (this->_marqueeOverflow = overflow);
        (this->_marqueeScroll = 0.0f);
        (this->_marqueeTimer = 0.0f);
        (this->_marqueePhase = 0);
    }
    if ((overflow <= 0.0f))
    {
        (this->_marqueeScroll = 0.0f);
        return;
    }
    float dt = ::ProjectZ::Game1::DeltaTime;
    switch (this->_marqueePhase)
    {
    case 0:
    {
        (this->_marqueeTimer += dt);
        if ((this->_marqueeTimer >= this->MarqueeStartDelay))
        {
            (this->_marqueeTimer = 0.0f);
            (this->_marqueePhase = 1);
        }
        break;
    }
    case 1:
    {
        (this->_marqueeScroll += (this->MarqueeSpeed * (dt / 1000.0f)));
        if ((this->_marqueeScroll >= overflow))
        {
            (this->_marqueeScroll = overflow);
            (this->_marqueeTimer = 0.0f);
            (this->_marqueePhase = 2);
        }
        break;
    }
    case 2:
    {
        (this->_marqueeTimer += dt);
        if ((this->_marqueeTimer >= this->MarqueeEndDelay))
        {
            (this->_marqueeScroll = 0.0f);
            (this->_marqueeTimer = 0.0f);
            (this->_marqueePhase = 0);
        }
        break;
    }
    }
}

auto ::ProjectZ::InGame::Interface::InterfaceAchievement::DrawTitleClipped(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch, ::Microsoft::Xna::Framework::Graphics::SpriteFont* font, ::System::String* text, float winLeftScreen, float winWidthScreen, float originScreenX, float yScreen, float glyphScale, ::Microsoft::Xna::Framework::Color color) -> void {
    ::System::Collections::Generic::Dictionary<char16_t, ::Microsoft::Xna::Framework::Graphics::SpriteFont_Glyph>* glyphs = font->GetGlyphs();
    ::Microsoft::Xna::Framework::Graphics::Texture2D* tex = font->get_Texture();
    float winRightScreen = (winLeftScreen + winWidthScreen);
    float penX = 0.0f;
    bool first = true;
    for (char16_t c : ::System::iter(*(text)))
    {
        if ((static_cast<int32_t>(c) == 13))
        {
            continue;
        }
        ::Microsoft::Xna::Framework::Graphics::SpriteFont_Glyph g{};
        if ((!glyphs->TryGetValue(c, g)))
        {
            ::Microsoft::Xna::Framework::Graphics::SpriteFont_Glyph dg{};
            if (((font->get_DefaultCharacter()).HasValue && glyphs->TryGetValue((font->get_DefaultCharacter()).get_Value(), dg)))
            {
                (g = dg);
            }
            else
            {
                continue;
            }
        }
        if (first)
        {
            (penX = ::System::Math::Max((g).LeftSideBearing, 0.0f));
            (first = false);
        }
        else
        {
            (penX += (font->get_Spacing() + (g).LeftSideBearing));
        }
        ::Microsoft::Xna::Framework::Rectangle src = (g).BoundsInTexture;
        float drawLeft = (originScreenX + ((penX + static_cast<float>(((g).Cropping).X)) * glyphScale));
        float drawTop = (yScreen + (static_cast<float>(((g).Cropping).Y) * glyphScale));
        if (((((src).Width > 0) && ((drawLeft + (static_cast<float>((src).Width) * glyphScale)) > winLeftScreen)) && (drawLeft < winRightScreen)))
        {
            float overLeft = (winLeftScreen - drawLeft);
            if ((overLeft > 0.0f))
            {
                int32_t cut = static_cast<int32_t>(::System::Math::Ceiling(static_cast<double>((overLeft / glyphScale))));
                if ((cut < (src).Width))
                {
                    ((src).X += cut);
                    ((src).Width -= cut);
                    (drawLeft += (static_cast<float>(cut) * glyphScale));
                }
                else
                {
                    ((src).Width = 0);
                }
            }
            float overRight = ((drawLeft + (static_cast<float>((src).Width) * glyphScale)) - winRightScreen);
            if ((overRight > 0.0f))
            {
                int32_t cut = static_cast<int32_t>(::System::Math::Ceiling(static_cast<double>((overRight / glyphScale))));
                ((src).Width = ::System::Math::Max(0, ((src).Width - cut)));
            }
            if (((src).Width > 0))
            {
                spriteBatch->Draw(tex, ::Microsoft::Xna::Framework::Vector2(static_cast<float>(static_cast<int32_t>(drawLeft)), static_cast<float>(static_cast<int32_t>(drawTop))), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(src)), color, 0.0f, ::Microsoft::Xna::Framework::Vector2::get_Zero(), glyphScale, static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0), 0.0f);
            }
        }
        (penX += ((g).Width + (g).RightSideBearing));
    }
}

auto ::ProjectZ::InGame::Interface::InterfaceAchievement::UpdateDescMarquee(::System::String* source, float contentHeightLocal, float windowHeightLocal, float lineHeightLocal) -> void {
    float trailingSlack = (lineHeightLocal * this->DescBottomSlack);
    float visibleOverflow = ((contentHeightLocal - windowHeightLocal) - trailingSlack);
    float overflow = ((visibleOverflow > 0.0f) ? (contentHeightLocal - windowHeightLocal) : 0.0f);
    if ((!::System::String::op_Equality(source, this->_descMarqueeSource) || (overflow != this->_descOverflow)))
    {
        (this->_descMarqueeSource = source);
        (this->_descOverflow = overflow);
        (this->_descScroll = 0.0f);
        (this->_descTimer = 0.0f);
        (this->_descPhase = 0);
    }
    if ((overflow <= 0.0f))
    {
        (this->_descScroll = 0.0f);
        return;
    }
    float dt = ::ProjectZ::Game1::DeltaTime;
    switch (this->_descPhase)
    {
    case 0:
    {
        {
            (this->_descTimer += dt);
            if ((this->_descTimer >= this->DescMarqueeStartDelay))
            {
                (this->_descTimer = 0.0f);
                (this->_descPhase = 1);
            }
            break;
        }
    }
    case 1:
    {
        {
            (this->_descScroll += (this->DescMarqueeSpeed * (dt / 1000.0f)));
            if ((this->_descScroll >= overflow))
            {
                (this->_descScroll = overflow);
                (this->_descTimer = 0.0f);
                (this->_descPhase = 2);
            }
            break;
        }
    }
    case 2:
    {
        {
            (this->_descTimer += dt);
            if ((this->_descTimer >= this->DescMarqueeEndDelay))
            {
                (this->_descScroll = 0.0f);
                (this->_descTimer = 0.0f);
                (this->_descPhase = 0);
            }
            break;
        }
    }
    }
}

auto ::ProjectZ::InGame::Interface::InterfaceAchievement::get_Achieved() -> bool {
    return this->_achieved;
}

void ::ProjectZ::InGame::Interface::InterfaceAchievement::set_Achieved(bool value) {
    (this->_achieved = value);
    this->ApplyAchievedColors();
}

// ---- ExitGamePage.cs
auto ::ProjectZ::InGame::Pages::ExitGamePage::__ctor(int32_t width, int32_t height) -> ::ProjectZ::InGame::Pages::ExitGamePage* {
    this->::ProjectZ::InGame::Interface::InterfacePage::__ctor();
    int32_t margin = 6;
    ::ProjectZ::InGame::Interface::InterfaceListLayout* hLayout = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t1->Size = ::Microsoft::Xna::Framework::Point(150, 25)); (__t1->Margin = ::Microsoft::Xna::Framework::Point(0, 2)); (__t1->Selectable = true); (__t1->HorizontalMode = true); return __t1; }());
    hLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(([&]() -> ::ProjectZ::InGame::Interface::InterfaceButton* { auto __t3 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceButton>())->__ctor_Point_Point_s_BFunction(::Microsoft::Xna::Framework::Point(74, 25), ::Microsoft::Xna::Framework::Point::get_Zero(), __S(3140), ([&]() { auto __t2 = this; return ::System::Delegate<void(::ProjectZ::InGame::Interface::InterfaceElement*)>::Method((intptr_t)2297, __t2, [__t2](::ProjectZ::InGame::Interface::InterfaceElement* __a0) -> void { __t2->OnClickYes(__a0); }); }())); (__t3->Margin = ::Microsoft::Xna::Framework::Point(2, 0)); return __t3; }())));
    hLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(([&]() -> ::ProjectZ::InGame::Interface::InterfaceButton* { auto __t5 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceButton>())->__ctor_Point_Point_s_BFunction(::Microsoft::Xna::Framework::Point(74, 25), ::Microsoft::Xna::Framework::Point::get_Zero(), __S(3141), ([&]() { auto __t4 = this; return ::System::Delegate<void(::ProjectZ::InGame::Interface::InterfaceElement*)>::Method((intptr_t)2298, __t4, [__t4](::ProjectZ::InGame::Interface::InterfaceElement* __a0) -> void { __t4->OnClickNo(__a0); }); }())); (__t5->Margin = ::Microsoft::Xna::Framework::Point(2, 0)); return __t5; }())));
    ::ProjectZ::InGame::Interface::InterfaceListLayout* yesNoLayoutInside = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t6 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t6->Size = ::Microsoft::Xna::Framework::Point((150 + (margin * 2)), 55)); (__t6->Selectable = true); return __t6; }());
    yesNoLayoutInside->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(([&]() -> ::ProjectZ::InGame::Interface::InterfaceLabel* { auto __t7 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceLabel>())->__ctor_SpriteFont_s_Point_Point(::ProjectZ::InGame::Graphics::Resources::GameHeaderFont, __S(3142), ::Microsoft::Xna::Framework::Point(150, 30), ::Microsoft::Xna::Framework::Point(1, 2)); (__t7->TextColor = ::ProjectZ::InGame::Interface::InterfaceElement::MainTextColor); return __t7; }())));
    yesNoLayoutInside->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(hLayout));
    ::ProjectZ::InGame::Interface::InterfaceListLayout* yesNoLayout = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t8 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t8->Size = ::Microsoft::Xna::Framework::Point(width, height)); (__t8->Selectable = true); return __t8; }());
    yesNoLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(yesNoLayoutInside));
    (this->PageLayout = static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(yesNoLayout));
    return this;
}

auto ::ProjectZ::InGame::Pages::ExitGamePage::Update(::ProjectZ::InGame::Controls::CButtons pressedButtons, ::Microsoft::Xna::Framework::GameTime* gameTime) -> void {
    if ((((bool)(::ProjectZ::InGame::Controls::ControlHandler::ButtonPressed(::ProjectZ::InGame::Controls::CButtons::Up, false) | ::ProjectZ::InGame::Controls::ControlHandler::ButtonDown(::ProjectZ::InGame::Controls::CButtons::Up)) || ::ProjectZ::InGame::Controls::ControlHandler::ButtonPressed(::ProjectZ::InGame::Controls::CButtons::Down, false)) || ::ProjectZ::InGame::Controls::ControlHandler::ButtonDown(::ProjectZ::InGame::Controls::CButtons::Down)))
    {
        return;
    }
    this->::ProjectZ::InGame::Interface::InterfacePage::Update(pressedButtons, gameTime);
    if (::ProjectZ::InGame::Controls::ControlHandler::ButtonPressed(::ProjectZ::InGame::Controls::ControlHandler::CancelButton, false))
    {
        ::ProjectZ::Game1::UiPageManager->PopPage(static_cast<::System::Collections::Generic::Dictionary<::System::String*, ::System::Object*>*>(nullptr), ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::RightToLeft, ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::RightToLeft, false);
    }
}

auto ::ProjectZ::InGame::Pages::ExitGamePage::OnLoad(::System::Collections::Generic::Dictionary<::System::String*, ::System::Object*>* intent) -> void {
    this->PageLayout->Deselect(false);
    this->PageLayout->Select(::ProjectZ::InGame::Interface::InterfaceElement_Directions::Right, false);
}

auto ::ProjectZ::InGame::Pages::ExitGamePage::OnClickNo(::ProjectZ::InGame::Interface::InterfaceElement* element) -> void {
    ::ProjectZ::Game1::UiPageManager->PopPage(static_cast<::System::Collections::Generic::Dictionary<::System::String*, ::System::Object*>*>(nullptr), ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::RightToLeft, ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::RightToLeft, false);
}

auto ::ProjectZ::InGame::Pages::ExitGamePage::OnClickYes(::ProjectZ::InGame::Interface::InterfaceElement* element) -> void {
    if ((::ProjectZ::Game1::SaveAndExitGame && ::ProjectZ::InGame::Things::GameSettings::Autosave))
    {
        ::ProjectZ::InGame::SaveLoad::SettingsSaveLoad::SaveSettings();
        ::ProjectZ::InGame::SaveLoad::SaveGameSaveLoad::SaveGame(::ProjectZ::Game1::GameManager, false);
        ::ProjectZ::InGame::SaveLoad::AchievementManager::Save();
    }
    ::ProjectZ::Game1::get_PlatformWindow()->Exit(static_cast<::Microsoft::Xna::Framework::Game*>(::ProjectZ::Game1::Instance));
}

// ---- CameraCustomPage.cs
auto ::ProjectZ::InGame::Pages::CameraCustomPage::__ctor(int32_t width, int32_t height) -> ::ProjectZ::InGame::Pages::CameraCustomPage* {
    this->_tooltips = ::System::gc_new<::System::Collections::Generic::List<::System::String*>>();
    this->::ProjectZ::InGame::Interface::InterfacePage::__ctor();
    (this->EnableTooltips = true);
    int32_t buttonWidth = 320;
    int32_t buttonHeight = 15;
    (this->_cameraCustomList = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t1->Size = ::Microsoft::Xna::Framework::Point(width, (height - 12))); (__t1->Selectable = true); return __t1; }()));
    this->_cameraCustomList->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>((::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceLabel>())->__ctor_SpriteFont_s_Point_Point(::ProjectZ::InGame::Graphics::Resources::GameHeaderFont, __S(3217), ::Microsoft::Xna::Framework::Point(buttonWidth, static_cast<int32_t>((static_cast<double>(height) * ::ProjectZ::InGame::Things::Values::MenuHeaderSize))), ::Microsoft::Xna::Framework::Point(0, 0))));
    (this->_contentLayout = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t2->Size = ::Microsoft::Xna::Framework::Point(width, (static_cast<int32_t>((static_cast<double>(height) * ::ProjectZ::InGame::Things::Values::MenuContentSize)) - 12))); (__t2->Selectable = true); (__t2->ContentAlignment = ::ProjectZ::InGame::Interface::InterfaceElement_Gravities::Top); return __t2; }()));
    this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>((this->_buttonOverworldCamera = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceButton>())->__ctor_Point_Point_s_s_BFunction(::Microsoft::Xna::Framework::Point(buttonWidth, buttonHeight), ::Microsoft::Xna::Framework::Point(0, 2), __S(3218), __S(3219), ([&]() { auto __t3 = this; return ::System::Delegate<void(::ProjectZ::InGame::Interface::InterfaceElement*)>::Method((intptr_t)2311, __t3, [__t3](::ProjectZ::InGame::Interface::InterfaceElement* __a0) -> void { __t3->UpdateButton(__a0); }); }())))));
    this->_tooltips->Add(__S(3220));
    this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>((this->_buttonHousesCamera = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceButton>())->__ctor_Point_Point_s_s_BFunction(::Microsoft::Xna::Framework::Point(buttonWidth, buttonHeight), ::Microsoft::Xna::Framework::Point(0, 2), __S(3221), __S(3222), ([&]() { auto __t4 = this; return ::System::Delegate<void(::ProjectZ::InGame::Interface::InterfaceElement*)>::Method((intptr_t)2311, __t4, [__t4](::ProjectZ::InGame::Interface::InterfaceElement* __a0) -> void { __t4->UpdateButton(__a0); }); }())))));
    this->_tooltips->Add(__S(3223));
    this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>((this->_buttonCavesCamera = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceButton>())->__ctor_Point_Point_s_s_BFunction(::Microsoft::Xna::Framework::Point(buttonWidth, buttonHeight), ::Microsoft::Xna::Framework::Point(0, 2), __S(3224), __S(3225), ([&]() { auto __t5 = this; return ::System::Delegate<void(::ProjectZ::InGame::Interface::InterfaceElement*)>::Method((intptr_t)2311, __t5, [__t5](::ProjectZ::InGame::Interface::InterfaceElement* __a0) -> void { __t5->UpdateButton(__a0); }); }())))));
    this->_tooltips->Add(__S(3226));
    this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>((this->_buttonDungeonsCamera = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceButton>())->__ctor_Point_Point_s_s_BFunction(::Microsoft::Xna::Framework::Point(buttonWidth, buttonHeight), ::Microsoft::Xna::Framework::Point(0, 2), __S(3227), __S(3228), ([&]() { auto __t6 = this; return ::System::Delegate<void(::ProjectZ::InGame::Interface::InterfaceElement*)>::Method((intptr_t)2311, __t6, [__t6](::ProjectZ::InGame::Interface::InterfaceElement* __a0) -> void { __t6->UpdateButton(__a0); }); }())))));
    this->_tooltips->Add(__S(3229));
    this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>((this->_buttonCastleCamera = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceButton>())->__ctor_Point_Point_s_s_BFunction(::Microsoft::Xna::Framework::Point(buttonWidth, buttonHeight), ::Microsoft::Xna::Framework::Point(0, 2), __S(3230), __S(3231), ([&]() { auto __t7 = this; return ::System::Delegate<void(::ProjectZ::InGame::Interface::InterfaceElement*)>::Method((intptr_t)2311, __t7, [__t7](::ProjectZ::InGame::Interface::InterfaceElement* __a0) -> void { __t7->UpdateButton(__a0); }); }())))));
    this->_tooltips->Add(__S(3232));
    this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>((this->_buttonEggCamera = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceButton>())->__ctor_Point_Point_s_s_BFunction(::Microsoft::Xna::Framework::Point(buttonWidth, buttonHeight), ::Microsoft::Xna::Framework::Point(0, 2), __S(3233), __S(3234), ([&]() { auto __t8 = this; return ::System::Delegate<void(::ProjectZ::InGame::Interface::InterfaceElement*)>::Method((intptr_t)2311, __t8, [__t8](::ProjectZ::InGame::Interface::InterfaceElement* __a0) -> void { __t8->UpdateButton(__a0); }); }())))));
    this->_tooltips->Add(__S(3235));
    this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>((this->_button2DMapsCamera = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceButton>())->__ctor_Point_Point_s_s_BFunction(::Microsoft::Xna::Framework::Point(buttonWidth, buttonHeight), ::Microsoft::Xna::Framework::Point(0, 2), __S(3236), __S(3237), ([&]() { auto __t9 = this; return ::System::Delegate<void(::ProjectZ::InGame::Interface::InterfaceElement*)>::Method((intptr_t)2311, __t9, [__t9](::ProjectZ::InGame::Interface::InterfaceElement* __a0) -> void { __t9->UpdateButton(__a0); }); }())))));
    this->_tooltips->Add(__S(3238));
    this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>((this->_buttonBossesCamera = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceButton>())->__ctor_Point_Point_s_s_BFunction(::Microsoft::Xna::Framework::Point(buttonWidth, buttonHeight), ::Microsoft::Xna::Framework::Point(0, 2), __S(3239), __S(3240), ([&]() { auto __t10 = this; return ::System::Delegate<void(::ProjectZ::InGame::Interface::InterfaceElement*)>::Method((intptr_t)2311, __t10, [__t10](::ProjectZ::InGame::Interface::InterfaceElement* __a0) -> void { __t10->UpdateButton(__a0); }); }())))));
    this->_tooltips->Add(__S(3241));
    this->UpdateAllButtons();
    (this->_bottomBar = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t11 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t11->Size = ::Microsoft::Xna::Framework::Point(width, static_cast<int32_t>((static_cast<double>(height) * ::ProjectZ::InGame::Things::Values::MenuFooterSize)))); (__t11->Selectable = true); (__t11->HorizontalMode = true); return __t11; }()));
    this->_bottomBar->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>((::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceButton>())->__ctor_Point_Point_s_BFunction(::Microsoft::Xna::Framework::Point(100, 18), ::Microsoft::Xna::Framework::Point(2, 4), __S(3197), ::System::Delegate<void(::ProjectZ::InGame::Interface::InterfaceElement*)>::New({}, [=](::ProjectZ::InGame::Interface::InterfaceElement* element) -> void
        {
            ::ProjectZ::Game1::UiPageManager->PopPage(static_cast<::System::Collections::Generic::Dictionary<::System::String*, ::System::Object*>*>(nullptr), ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::RightToLeft, ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::RightToLeft, false);
            return;
        }))));
    this->_cameraCustomList->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_contentLayout));
    this->_cameraCustomList->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_bottomBar));
    (this->PageLayout = static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_cameraCustomList));
    return this;
}

auto ::ProjectZ::InGame::Pages::CameraCustomPage::UpdateAllButtons() -> void {
    this->UpdateButtonText(this->_buttonOverworldCamera, ::ProjectZ::InGame::Things::GameSettings::ClassicOverworld);
    this->UpdateButtonText(this->_buttonHousesCamera, ::ProjectZ::InGame::Things::GameSettings::ClassicHouses);
    this->UpdateButtonText(this->_buttonCavesCamera, ::ProjectZ::InGame::Things::GameSettings::ClassicCaves);
    this->UpdateButtonText(this->_buttonDungeonsCamera, ::ProjectZ::InGame::Things::GameSettings::ClassicDungeons);
    this->UpdateButtonText(this->_buttonCastleCamera, ::ProjectZ::InGame::Things::GameSettings::ClassicCastle);
    this->UpdateButtonText(this->_buttonEggCamera, ::ProjectZ::InGame::Things::GameSettings::ClassicEgg);
    this->UpdateButtonText(this->_button2DMapsCamera, ::ProjectZ::InGame::Things::GameSettings::Classic2DMaps);
    this->UpdateButtonText(this->_buttonBossesCamera, ::ProjectZ::InGame::Things::GameSettings::ClassicBosses);
}

auto ::ProjectZ::InGame::Pages::CameraCustomPage::Update(::ProjectZ::InGame::Controls::CButtons pressedButtons, ::Microsoft::Xna::Framework::GameTime* gameTime) -> void {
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

auto ::ProjectZ::InGame::Pages::CameraCustomPage::OnLoad(::System::Collections::Generic::Dictionary<::System::String*, ::System::Object*>* intent) -> void {
    this->_bottomBar->Deselect(false);
    this->_bottomBar->Select(::ProjectZ::InGame::Interface::InterfaceElement_Directions::Left, false);
    this->_bottomBar->Deselect(false);
    this->PageLayout->Deselect(false);
    this->PageLayout->Select(::ProjectZ::InGame::Interface::InterfaceElement_Directions::Top, false);
}

auto ::ProjectZ::InGame::Pages::CameraCustomPage::UpdateButton(::ProjectZ::InGame::Interface::InterfaceElement* element) -> void {
    ::ProjectZ::InGame::Interface::InterfaceButton* button = ::System::cast<::ProjectZ::InGame::Interface::InterfaceButton>(element);
    bool value = ::System::unbox<bool>(::System::TypeOf<::ProjectZ::InGame::Things::GameSettings>()->GetField(button->GameSetting, static_cast<::System::Reflection::BindingFlags>(24))->GetValue(static_cast<::System::Object*>(nullptr)));
    ::System::TypeOf<::ProjectZ::InGame::Things::GameSettings>()->GetField(button->GameSetting)->SetValue(static_cast<::System::Object*>(nullptr), ::System::box<bool>((!value)));
    (::ProjectZ::Game1::ScaleChanged = true);
    this->UpdateButtonText(button, (!value));
}

auto ::ProjectZ::InGame::Pages::CameraCustomPage::UpdateButtonText(::ProjectZ::InGame::Interface::InterfaceButton* button, bool useClassic) -> void {
    ::System::String* buttonLabel = ::ProjectZ::Game1::LanguageManager->GetString(button->LabelKey, __S(0), false, false);
    ::System::String* cameraType = (useClassic ? ::ProjectZ::Game1::LanguageManager->GetString(__S(3242), __S(0), false, false) : ::ProjectZ::Game1::LanguageManager->GetString(__S(3243), __S(0), false, false));
    (button->InsideLabel->OverrideText = ::System::String::Concat(::System::String::Concat(buttonLabel, __S(61)), cameraType->ToString()));
}

auto ::ProjectZ::InGame::Pages::CameraCustomPage::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch, ::Microsoft::Xna::Framework::Vector2 position, float height, float alpha) -> void {
    this->::ProjectZ::InGame::Interface::InterfacePage::Draw(spriteBatch, position, height, alpha);
    if (this->_showTooltip)
    {
        ::System::String* tooltipText = ::ProjectZ::InGame::Interface::PageTooltip::GetTooltipIndex(this->_cameraCustomList, this->_contentLayout, this->_tooltips);
        ::ProjectZ::InGame::Interface::PageTooltip::Draw(spriteBatch, tooltipText);
    }
}

// ---- SwordInteractPage.cs
auto ::ProjectZ::InGame::Pages::SwordInteractPage::__ctor(int32_t width, int32_t height) -> ::ProjectZ::InGame::Pages::SwordInteractPage* {
    this->_tooltips = ::System::gc_new<::System::Collections::Generic::List<::System::String*>>();
    this->::ProjectZ::InGame::Interface::InterfacePage::__ctor();
    (this->EnableTooltips = true);
    int32_t buttonWidth = 320;
    int32_t buttonHeight = 13;
    (this->_swordSettingsList = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t1->Size = ::Microsoft::Xna::Framework::Point(width, (height - 12))); (__t1->Selectable = true); return __t1; }()));
    this->_swordSettingsList->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>((::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceLabel>())->__ctor_SpriteFont_s_Point_Point(::ProjectZ::InGame::Graphics::Resources::GameHeaderFont, __S(3474), ::Microsoft::Xna::Framework::Point(buttonWidth, static_cast<int32_t>((static_cast<double>(height) * ::ProjectZ::InGame::Things::Values::MenuHeaderSize))), ::Microsoft::Xna::Framework::Point(0, 0))));
    (this->_contentLayout = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t2->Size = ::Microsoft::Xna::Framework::Point(width, (static_cast<int32_t>((static_cast<double>(height) * ::ProjectZ::InGame::Things::Values::MenuContentSize)) - 12))); (__t2->Selectable = true); (__t2->ContentAlignment = ::ProjectZ::InGame::Interface::InterfaceElement_Gravities::Top); return __t2; }()));
    (this->_toggleSwordGrabNormal = ([&]() { auto __t3 = ::Microsoft::Xna::Framework::Point(buttonWidth, buttonHeight); auto __t4 = ::Microsoft::Xna::Framework::Point(5, 2); auto __t5 = __S(3475); auto __t6 = ::ProjectZ::InGame::Things::GameSettings::SwGrabNormal; auto __t7 = ::System::Delegate<void(bool)>::New({}, [=](bool newState) -> void
        {
            (::ProjectZ::InGame::Things::GameSettings::SwGrabNormal = newState);
            return;
        }); auto __t8 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); auto __t9 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); return ::ProjectZ::InGame::Interface::InterfaceToggle::GetToggleButton(__t3, __t4, __t5, __t6, __t7, __t8, __t9); }()));
    this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_toggleSwordGrabNormal));
    this->_tooltips->Add(__S(3476));
    (this->_toggleSwordGrabStatic = ([&]() { auto __t10 = ::Microsoft::Xna::Framework::Point(buttonWidth, buttonHeight); auto __t11 = ::Microsoft::Xna::Framework::Point(5, 2); auto __t12 = __S(3477); auto __t13 = ::ProjectZ::InGame::Things::GameSettings::SwGrabWorldItem; auto __t14 = ::System::Delegate<void(bool)>::New({}, [=](bool newState) -> void
        {
            (::ProjectZ::InGame::Things::GameSettings::SwGrabWorldItem = newState);
            return;
        }); auto __t15 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); auto __t16 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); return ::ProjectZ::InGame::Interface::InterfaceToggle::GetToggleButton(__t10, __t11, __t12, __t13, __t14, __t15, __t16); }()));
    this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_toggleSwordGrabStatic));
    this->_tooltips->Add(__S(3478));
    (this->_toggleSwordGrabFairy = ([&]() { auto __t17 = ::Microsoft::Xna::Framework::Point(buttonWidth, buttonHeight); auto __t18 = ::Microsoft::Xna::Framework::Point(5, 2); auto __t19 = __S(3479); auto __t20 = ::ProjectZ::InGame::Things::GameSettings::SwGrabFairy; auto __t21 = ::System::Delegate<void(bool)>::New({}, [=](bool newState) -> void
        {
            (::ProjectZ::InGame::Things::GameSettings::SwGrabFairy = newState);
            return;
        }); auto __t22 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); auto __t23 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); return ::ProjectZ::InGame::Interface::InterfaceToggle::GetToggleButton(__t17, __t18, __t19, __t20, __t21, __t22, __t23); }()));
    this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_toggleSwordGrabFairy));
    this->_tooltips->Add(__S(3480));
    (this->_toggleSwordGrabKeys = ([&]() { auto __t24 = ::Microsoft::Xna::Framework::Point(buttonWidth, buttonHeight); auto __t25 = ::Microsoft::Xna::Framework::Point(5, 2); auto __t26 = __S(3481); auto __t27 = ::ProjectZ::InGame::Things::GameSettings::SwGrabSmallKey; auto __t28 = ::System::Delegate<void(bool)>::New({}, [=](bool newState) -> void
        {
            (::ProjectZ::InGame::Things::GameSettings::SwGrabSmallKey = newState);
            return;
        }); auto __t29 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); auto __t30 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); return ::ProjectZ::InGame::Interface::InterfaceToggle::GetToggleButton(__t24, __t25, __t26, __t27, __t28, __t29, __t30); }()));
    this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_toggleSwordGrabKeys));
    this->_tooltips->Add(__S(3482));
    (this->_toggleBounceBoomerang = ([&]() { auto __t31 = ::Microsoft::Xna::Framework::Point(buttonWidth, buttonHeight); auto __t32 = ::Microsoft::Xna::Framework::Point(5, 2); auto __t33 = __S(3483); auto __t34 = ::ProjectZ::InGame::Things::GameSettings::SwBoomerang; auto __t35 = ::System::Delegate<void(bool)>::New({}, [=](bool newState) -> void
        {
            (::ProjectZ::InGame::Things::GameSettings::SwBoomerang = newState);
            return;
        }); auto __t36 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); auto __t37 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); return ::ProjectZ::InGame::Interface::InterfaceToggle::GetToggleButton(__t31, __t32, __t33, __t34, __t35, __t36, __t37); }()));
    this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_toggleBounceBoomerang));
    this->_tooltips->Add(__S(3484));
    (this->_toggleBounceBombs = ([&]() { auto __t38 = ::Microsoft::Xna::Framework::Point(buttonWidth, buttonHeight); auto __t39 = ::Microsoft::Xna::Framework::Point(5, 2); auto __t40 = __S(3485); auto __t41 = ::ProjectZ::InGame::Things::GameSettings::SwSmackBombs; auto __t42 = ::System::Delegate<void(bool)>::New({}, [=](bool newState) -> void
        {
            (::ProjectZ::InGame::Things::GameSettings::SwSmackBombs = newState);
            return;
        }); auto __t43 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); auto __t44 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); return ::ProjectZ::InGame::Interface::InterfaceToggle::GetToggleButton(__t38, __t39, __t40, __t41, __t42, __t43, __t44); }()));
    this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_toggleBounceBombs));
    this->_tooltips->Add(__S(3486));
    (this->_toggleSwordBlock = ([&]() { auto __t45 = ::Microsoft::Xna::Framework::Point(buttonWidth, buttonHeight); auto __t46 = ::Microsoft::Xna::Framework::Point(5, 2); auto __t47 = __S(3487); auto __t48 = ::ProjectZ::InGame::Things::GameSettings::SwMissileBlock; auto __t49 = ::System::Delegate<void(bool)>::New({}, [=](bool newState) -> void
        {
            (::ProjectZ::InGame::Things::GameSettings::SwMissileBlock = newState);
            return;
        }); auto __t50 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); auto __t51 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); return ::ProjectZ::InGame::Interface::InterfaceToggle::GetToggleButton(__t45, __t46, __t47, __t48, __t49, __t50, __t51); }()));
    this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_toggleSwordBlock));
    this->_tooltips->Add(__S(3488));
    (this->_toggleSwordSmashPots = ([&]() { auto __t52 = ::Microsoft::Xna::Framework::Point(buttonWidth, buttonHeight); auto __t53 = ::Microsoft::Xna::Framework::Point(5, 2); auto __t54 = __S(3489); auto __t55 = ::ProjectZ::InGame::Things::GameSettings::SwBreakPots; auto __t56 = ::System::Delegate<void(bool)>::New({}, [=](bool newState) -> void
        {
            (::ProjectZ::InGame::Things::GameSettings::SwBreakPots = newState);
            return;
        }); auto __t57 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); auto __t58 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); return ::ProjectZ::InGame::Interface::InterfaceToggle::GetToggleButton(__t52, __t53, __t54, __t55, __t56, __t57, __t58); }()));
    this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_toggleSwordSmashPots));
    this->_tooltips->Add(__S(3490));
    (this->_toggleBeamCutsShrubs = ([&]() { auto __t59 = ::Microsoft::Xna::Framework::Point(buttonWidth, buttonHeight); auto __t60 = ::Microsoft::Xna::Framework::Point(5, 2); auto __t61 = __S(3491); auto __t62 = ::ProjectZ::InGame::Things::GameSettings::SwBeamShrubs; auto __t63 = ::System::Delegate<void(bool)>::New({}, [=](bool newState) -> void
        {
            (::ProjectZ::InGame::Things::GameSettings::SwBeamShrubs = newState);
            return;
        }); auto __t64 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); auto __t65 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); return ::ProjectZ::InGame::Interface::InterfaceToggle::GetToggleButton(__t59, __t60, __t61, __t62, __t63, __t64, __t65); }()));
    this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_toggleBeamCutsShrubs));
    this->_tooltips->Add(__S(3492));
    (this->_bottomBar = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t66 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t66->Size = ::Microsoft::Xna::Framework::Point(width, static_cast<int32_t>((static_cast<double>(height) * ::ProjectZ::InGame::Things::Values::MenuFooterSize)))); (__t66->Selectable = true); (__t66->HorizontalMode = true); return __t66; }()));
    this->_bottomBar->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>((::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceButton>())->__ctor_Point_Point_s_BFunction(::Microsoft::Xna::Framework::Point(100, 18), ::Microsoft::Xna::Framework::Point(2, 4), __S(3197), ::System::Delegate<void(::ProjectZ::InGame::Interface::InterfaceElement*)>::New({static_cast<::System::Object*>(this)}, [=, this](::ProjectZ::InGame::Interface::InterfaceElement* element) -> void
        {
            this->SwordPageBackButton();
            return;
        }))));
    this->_swordSettingsList->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_contentLayout));
    this->_swordSettingsList->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_bottomBar));
    (this->PageLayout = static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_swordSettingsList));
    return this;
}

auto ::ProjectZ::InGame::Pages::SwordInteractPage::SetSwordCollectNormal(bool state) -> void {
    this->_toggleSwordGrabNormal->get_Toggle()->SetValue(state);
}

auto ::ProjectZ::InGame::Pages::SwordInteractPage::SetSwordCollectStatic(bool state) -> void {
    this->_toggleSwordGrabStatic->get_Toggle()->SetValue(state);
}

auto ::ProjectZ::InGame::Pages::SwordInteractPage::SetSwordCollectFairy(bool state) -> void {
    this->_toggleSwordGrabFairy->get_Toggle()->SetValue(state);
}

auto ::ProjectZ::InGame::Pages::SwordInteractPage::SetSwordCollectKeys(bool state) -> void {
    this->_toggleSwordGrabKeys->get_Toggle()->SetValue(state);
}

auto ::ProjectZ::InGame::Pages::SwordInteractPage::SetSwordBounceBoomerang(bool state) -> void {
    this->_toggleBounceBoomerang->get_Toggle()->SetValue(state);
}

auto ::ProjectZ::InGame::Pages::SwordInteractPage::SetSwordBounceBombs(bool state) -> void {
    this->_toggleBounceBombs->get_Toggle()->SetValue(state);
}

auto ::ProjectZ::InGame::Pages::SwordInteractPage::SetSwordBlockProjectile(bool state) -> void {
    this->_toggleSwordBlock->get_Toggle()->SetValue(state);
}

auto ::ProjectZ::InGame::Pages::SwordInteractPage::SetSwordSmashesPots(bool state) -> void {
    this->_toggleSwordSmashPots->get_Toggle()->SetValue(state);
}

auto ::ProjectZ::InGame::Pages::SwordInteractPage::SetSwordBeamCutsShrubs(bool state) -> void {
    this->_toggleBeamCutsShrubs->get_Toggle()->SetValue(state);
}

auto ::ProjectZ::InGame::Pages::SwordInteractPage::Update(::ProjectZ::InGame::Controls::CButtons pressedButtons, ::Microsoft::Xna::Framework::GameTime* gameTime) -> void {
    this->::ProjectZ::InGame::Interface::InterfacePage::Update(pressedButtons, gameTime);
    if (::ProjectZ::InGame::Controls::ControlHandler::ButtonPressed(::ProjectZ::InGame::Controls::ControlHandler::CancelButton, false))
    {
        this->SwordPageBackButton();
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

auto ::ProjectZ::InGame::Pages::SwordInteractPage::SwordPageBackButton() -> void {
    ::ProjectZ::Game1::GameManager->ItemManager->Load();
    ::ProjectZ::Game1::UiPageManager->PopPage(static_cast<::System::Collections::Generic::Dictionary<::System::String*, ::System::Object*>*>(nullptr), ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::RightToLeft, ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::RightToLeft, false);
}

auto ::ProjectZ::InGame::Pages::SwordInteractPage::OnLoad(::System::Collections::Generic::Dictionary<::System::String*, ::System::Object*>* intent) -> void {
    this->_bottomBar->Deselect(false);
    this->_bottomBar->Select(::ProjectZ::InGame::Interface::InterfaceElement_Directions::Left, false);
    this->_bottomBar->Deselect(false);
    this->PageLayout->Deselect(false);
    this->PageLayout->Select(::ProjectZ::InGame::Interface::InterfaceElement_Directions::Top, false);
}

auto ::ProjectZ::InGame::Pages::SwordInteractPage::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch, ::Microsoft::Xna::Framework::Vector2 position, float height, float alpha) -> void {
    this->::ProjectZ::InGame::Interface::InterfacePage::Draw(spriteBatch, position, height, alpha);
    if (this->_showTooltip)
    {
        ::System::String* tooltipText = ::ProjectZ::InGame::Interface::PageTooltip::GetTooltipIndex(this->_swordSettingsList, this->_contentLayout, this->_tooltips);
        ::ProjectZ::InGame::Interface::PageTooltip::Draw(spriteBatch, tooltipText);
    }
}

// ---- ScreenManager.cs
auto ::ProjectZ::InGame::Screens::ScreenManager::LoadIntro(::Microsoft::Xna::Framework::Content::ContentManager* content) -> void {
    (this->Intro = (::System::gc_alloc<::ProjectZ::InGame::Screens::IntroScreen>())->__ctor(__S(294)));
    this->Intro->Load(content);
    this->_screens->Add(static_cast<::ProjectZ::InGame::Screens::Screen*>(this->Intro));
    this->ChangeScreen(__S(294));
}

auto ::ProjectZ::InGame::Screens::ScreenManager::Load(::Microsoft::Xna::Framework::Content::ContentManager* content) -> void {
    this->_newScreens->Add(static_cast<::ProjectZ::InGame::Screens::Screen*>((::System::gc_alloc<::ProjectZ::InGame::Screens::MenuScreen>())->__ctor(__S(3152))));
    this->_newScreens->Add(static_cast<::ProjectZ::InGame::Screens::Screen*>((::System::gc_alloc<::ProjectZ::InGame::Screens::GameScreen>())->__ctor(__S(55))));
    if (::ProjectZ::Game1::EditorMode)
    {
        { auto __t1 = ::ProjectZ::Game1::EditorManager; if (__t1 != nullptr) { __t1->RegisterEditorScreens(this->_newScreens); } };
    }
    for (::ProjectZ::InGame::Screens::Screen* screen : ::System::iter(*(this->_newScreens)))
    {
        screen->Load(content);
    }
    (this->_finishedLoading = true);
}

auto ::ProjectZ::InGame::Screens::ScreenManager::Update(::Microsoft::Xna::Framework::GameTime* gameTime) -> void {
    if ((this->_finishedLoading && (this->_newScreens->get_Count() > 0)))
    {
        this->_screens->AddRange(static_cast<::System::Collections::Generic::IEnumerable<::ProjectZ::InGame::Screens::Screen*>*>(this->_newScreens));
        this->_newScreens->Clear();
    }
    if (this->_changeScreen)
    {
        (this->_changeScreen = false);
        (this->_currentScreen = this->_nextScreen);
        this->_currentScreen->OnLoad();
    }
    this->_currentScreen->Update(gameTime);
}

auto ::ProjectZ::InGame::Screens::ScreenManager::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    this->_currentScreen->Draw(spriteBatch);
}

auto ::ProjectZ::InGame::Screens::ScreenManager::DrawTop(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    this->_currentScreen->DrawTop(spriteBatch);
}

auto ::ProjectZ::InGame::Screens::ScreenManager::DrawRT(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    this->_currentScreen->DrawRenderTarget(spriteBatch);
}

auto ::ProjectZ::InGame::Screens::ScreenManager::OnResize(int32_t newWidth, int32_t newHeight) -> void {
    for (::ProjectZ::InGame::Screens::Screen* screen : ::System::iter(*(this->_screens)))
    {
        screen->OnResize(newWidth, newHeight);
    }
}

auto ::ProjectZ::InGame::Screens::ScreenManager::OnResizeEnd(int32_t newWidth, int32_t newHeight) -> void {
    for (::ProjectZ::InGame::Screens::Screen* screen : ::System::iter(*(this->_screens)))
    {
        screen->OnResizeEnd(newWidth, newHeight);
    }
}

auto ::ProjectZ::InGame::Screens::ScreenManager::ChangeScreen(::System::String* nextScreen) -> void {
    this->set_CurrentScreenId(nextScreen->ToUpper());
    if (::ProjectZ::Game1::get_PlatformInput()->get_HasTouchInput())
    {
        ::ProjectZ::InGame::Controls::VirtualController::Initialize(::ProjectZ::Game1::WindowWidth, ::ProjectZ::Game1::WindowHeight, ::System::Nullable<bool>((bool)(!::System::String::op_Equality(this->get_CurrentScreenId(), __S(55)))));
    }
    for (::ProjectZ::InGame::Screens::Screen* screen : ::System::iter(*(this->_screens)))
    {
        if (::System::String::op_Equality(screen->Id, this->get_CurrentScreenId()))
        {
            (this->_changeScreen = true);
            (this->_nextScreen = screen);
            return;
        }
    }
}

auto ::ProjectZ::InGame::Screens::ScreenManager::GetScreen(::System::String* screenId) -> ::ProjectZ::InGame::Screens::Screen* {
    auto __c_screenId = ::System::gc_new<::System::Cell<::System::String*>>(screenId);
    return ::System::Linq::Enumerable::FirstOrDefault<::ProjectZ::InGame::Screens::Screen*>(static_cast<::System::Collections::Generic::IEnumerable<::ProjectZ::InGame::Screens::Screen*>*>(this->_screens), ::System::Delegate<bool(::ProjectZ::InGame::Screens::Screen*)>::New({__c_screenId}, [=](::ProjectZ::InGame::Screens::Screen* t) -> bool
        {
            return ::System::String::op_Equality(t->Id, __c_screenId->v->ToUpper());
        }));
}

// ---- implicit
auto ::ProjectZ::Base::ObjActivator::__ctor() -> ::ProjectZ::Base::ObjActivator* {
    return this;
}

auto ::ProjectZ::Base::Basics::__ctor() -> ::ProjectZ::Base::Basics* {
    return this;
}

auto ::ProjectZ::Base::SimpleFps::__ctor() -> ::ProjectZ::Base::SimpleFps* {
    this->MsgFrequency = 1.0;
    this->Msg = __S(0);
    return this;
}

auto ::ProjectZ::Base::UI::UiManager::__ctor() -> ::ProjectZ::Base::UI::UiManager* {
    this->_elementList = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::Base::UI::UiElement*>>();
    this->_elementListNoHide = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::Base::UI::UiElement*>>();
    this->_deferredActions = ::System::gc_new<::System::Collections::Generic::Queue<::System::Delegate<void()>*>>();
    return this;
}

auto ::ProjectZ::InGame::Overlay::PhotoOverlay::__ctor() -> ::ProjectZ::InGame::Overlay::PhotoOverlay* {
    this->_textboxFontColor = ::Microsoft::Xna::Framework::Color(248, 248, 136);
    this->_unlockState = ::System::Array<bool>::New(12);
    return this;
}

auto ::ProjectZ::InGame::Overlay::DialogAction::__ctor() -> ::ProjectZ::InGame::Overlay::DialogAction* {
    return this;
}

auto ::ProjectZ::InGame::Overlay::DialogActionUpdateObjects::__ctor() -> ::ProjectZ::InGame::Overlay::DialogActionUpdateObjects* {
    this->::ProjectZ::InGame::Overlay::DialogAction::__ctor();
    return this;
}

auto ::ProjectZ::InGame::Overlay::DialogActionStopMusic::__ctor() -> ::ProjectZ::InGame::Overlay::DialogActionStopMusic* {
    this->::ProjectZ::InGame::Overlay::DialogAction::__ctor();
    return this;
}

auto ::ProjectZ::InGame::Overlay::DialogActionOpenBook::__ctor() -> ::ProjectZ::InGame::Overlay::DialogActionOpenBook* {
    this->::ProjectZ::InGame::Overlay::DialogAction::__ctor();
    return this;
}

auto ::ProjectZ::InGame::Overlay::Sequences::GameSequence::__ctor() -> ::ProjectZ::InGame::Overlay::Sequences::GameSequence* {
    this->Sprites = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>>();
    this->SpriteDict = ::System::gc_new<::System::Collections::Generic::Dictionary<::System::String*, ::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>>();
    this->_sequenceWidth = 160;
    this->_sequenceHeight = 144;
    this->_useUiScale = true;
    this->_textBoxOffset = true;
    return this;
}

auto ::ProjectZ::InGame::Overlay::Sequences::SeqDrawable::__ctor() -> ::ProjectZ::InGame::Overlay::Sequences::SeqDrawable* {
    this->Color = ::Microsoft::Xna::Framework::Color::get_White();
    return this;
}

auto ::ProjectZ::InGame::Overlay::Sequences::TowerCollapseSequence::__ctor() -> ::ProjectZ::InGame::Overlay::Sequences::TowerCollapseSequence* {
    this->::ProjectZ::InGame::Overlay::Sequences::GameSequence::__ctor();
    return this;
}

auto ::ProjectZ::InGame::Things::Values::__ctor() -> ::ProjectZ::InGame::Things::Values* {
    return this;
}

auto ::ProjectZ::InGame::Things::GameManager_MiniMap::__ctor() -> ::ProjectZ::InGame::Things::GameManager_MiniMap* {
    return this;
}

auto ::ProjectZ::InGame::Things::GameSettings::__ctor() -> ::ProjectZ::InGame::Things::GameSettings* {
    return this;
}

auto ::ProjectZ::InGame::Things::ItemDropTable::__ctor() -> ::ProjectZ::InGame::Things::ItemDropTable* {
    return this;
}

auto ::ProjectZ::InGame::Things::ItemManager::__ctor() -> ::ProjectZ::InGame::Things::ItemManager* {
    this->_items = ::System::gc_new<::System::Collections::Generic::Dictionary<::System::String*, ::ProjectZ::InGame::Things::GameItem*>>();
    return this;
}

auto ::ProjectZ::InGame::Things::Language::__ctor() -> ::ProjectZ::InGame::Things::Language* {
    this->__p_LanguageCode = ([&]() -> ::System::Collections::Generic::List<::System::String*>* { auto __t1 = ::System::gc_new<::System::Collections::Generic::List<::System::String*>>(); __t1->Add(__S(557)); return __t1; }());
    this->CurrentLanguageIndex = 0;
    this->CurrentSubLanguageIndex = 0;
    this->CurrentLanguageCode = __S(557);
    return this;
}

auto ::ProjectZ::InGame::Audio::AudioManager::__ctor() -> ::ProjectZ::InGame::Audio::AudioManager* {
    this->_musicVolumeMultiplier = 1.0f;
    this->_duckMultiplier = 1.0f;
    this->CurrentSoundEffects = ::System::gc_new<::System::Collections::Generic::Dictionary<::System::String*, ::ProjectZ::InGame::Audio::AudioManager_PlayingSoundEffect*>>();
    this->_musicArray = ::System::Array<int32_t>::New(3);
    this->_musicCounter = ::System::Array<float>::New(3);
    this->_fadeOutPriority = -1;
    this->_fadeOutTimeTick = 0.0f;
    this->_fadeOutDuration = 0.0f;
    this->_backgroundSong = -1;
    this->_backgroundPriority = -1;
    this->_curEffectVolume = ::ProjectZ::InGame::Things::GameSettings::get_EffectVolume();
    this->_musicPlayer = (::System::gc_alloc<::ProjectZ::InGame::Audio::MusicPlayer>())->__ctor();
    return this;
}

auto ::ProjectZ::InGame::Audio::AudioManager_PlayingSoundEffect::__ctor() -> ::ProjectZ::InGame::Audio::AudioManager_PlayingSoundEffect* {
    return this;
}

auto ::ProjectZ::InGame::Audio::MusicPlayer::__ctor() -> ::ProjectZ::InGame::Audio::MusicPlayer* {
    this->_currentTrack = -1;
    this->_volume = 1.0f;
    this->_volumeMultiplier = 1.0f;
    this->_playbackSpeed = 1.0f;
    this->_gain = 1.0f;
    this->_lock = ::System::gc_new<::System::Object>();
    this->_stopTime = 0.0;
    this->_wasStopped = false;
    return this;
}

auto ::ProjectZ::InGame::Controls::ControlHandler::__ctor() -> ::ProjectZ::InGame::Controls::ControlHandler* {
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Base::Frame::__ctor() -> ::ProjectZ::InGame::GameObjects::Base::Frame* {
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::__ctor() -> ::ProjectZ::InGame::GameObjects::Base::AnimationHelper* {
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Base::Animator::__ctor() -> ::ProjectZ::InGame::GameObjects::Base::Animator* {
    this->Animations = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::Animation*>>();
    this->SpeedMultiplier = 1.0f;
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Base::SheetAnimator::__ctor() -> ::ProjectZ::InGame::GameObjects::Base::SheetAnimator* {
    this->Animations = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::SheetAnimation*>>();
    this->SpeedMultiplier = 1.0f;
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger::__ctor() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger* {
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::Component::__ctor() -> ::ProjectZ::InGame::GameObjects::Base::Components::Component* {
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::__ctor() -> ::ProjectZ::InGame::GameObjects::Base::Components::AiComponent* {
    this->States = ::System::gc_new<::System::Collections::Generic::Dictionary<::System::String*, ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState*>>();
    this->Trigger = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>>();
    this->::ProjectZ::InGame::GameObjects::Base::Components::Component::__ctor();
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::__ctor() -> ::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent* {
    this->::ProjectZ::InGame::GameObjects::Base::Components::Component::__ctor();
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Base::Pools::ComponentDrawPool_DrawTile::__ctor() -> ::ProjectZ::InGame::GameObjects::Base::Pools::ComponentDrawPool_DrawTile* {
    // [perf-lazytile] the list is created by the first Add (__drawTileList): most
    // tiles of the overworld never hold a draw component (~10k empty lists).
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Base::Pools::ComponentPool_ObjectTile::__ctor() -> ::ProjectZ::InGame::GameObjects::Base::Pools::ComponentPool_ObjectTile* {
    // [perf-lazytile] list created on first Add (gen/part13.cpp __objTileList)
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Base::Systems::SystemSolids::__ctor() -> ::ProjectZ::InGame::GameObjects::Base::Systems::SystemSolids* {
    this->_solidList = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->_pushList = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    return this;
}

auto ::ProjectZ::InGame::GameObjects::EnemyLives::__ctor() -> ::ProjectZ::InGame::GameObjects::EnemyLives* {
    return this;
}

auto ::ProjectZ::InGame::GameObjects::GameObjectTemplates::__ctor() -> ::ProjectZ::InGame::GameObjects::GameObjectTemplates* {
    return this;
}

auto ::ProjectZ::InGame::GameSystems::CheatSystem::__ctor() -> ::ProjectZ::InGame::GameSystems::CheatSystem* {
    return this;
}

auto ::ProjectZ::InGame::GameSystems::GameSystem::__ctor() -> ::ProjectZ::InGame::GameSystems::GameSystem* {
    return this;
}

auto ::ProjectZ::InGame::GameSystems::GameOverSystem::__ctor() -> ::ProjectZ::InGame::GameSystems::GameOverSystem* {
    this->::ProjectZ::InGame::GameSystems::GameSystem::__ctor();
    return this;
}

auto ::ProjectZ::InGame::GameSystems::MapShowSystem::__ctor() -> ::ProjectZ::InGame::GameSystems::MapShowSystem* {
    this->TransitionColor = ::Microsoft::Xna::Framework::Color::get_White();
    this->::ProjectZ::InGame::GameSystems::GameSystem::__ctor();
    return this;
}

auto ::ProjectZ::InGame::Graphics::DrawHelper::__ctor() -> ::ProjectZ::InGame::Graphics::DrawHelper* {
    return this;
}

auto ::ProjectZ::InGame::Graphics::HdTexture_ScaleBox::__ctor() -> ::ProjectZ::InGame::Graphics::HdTexture_ScaleBox* {
    return this;
}

auto ::ProjectZ::InGame::Graphics::ItemDrawHelper::__ctor() -> ::ProjectZ::InGame::Graphics::ItemDrawHelper* {
    return this;
}

auto ::ProjectZ::InGame::Graphics::Resources::__ctor() -> ::ProjectZ::InGame::Graphics::Resources* {
    return this;
}

auto ::ProjectZ::InGame::Graphics::SpriteAtlasSerialization_SpriteAtlas::__ctor() -> ::ProjectZ::InGame::Graphics::SpriteAtlasSerialization_SpriteAtlas* {
    this->__p_Data = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::Graphics::SpriteAtlasSerialization_AtlasEntry*>>();
    this->Scale = 1;
    return this;
}

auto ::ProjectZ::InGame::Graphics::SpriteAtlasSerialization_AtlasEntry::__ctor() -> ::ProjectZ::InGame::Graphics::SpriteAtlasSerialization_AtlasEntry* {
    this->EntryId = __S(0);
    return this;
}

auto ::ProjectZ::InGame::Interface::InterfaceElement::__ctor() -> ::ProjectZ::InGame::Interface::InterfaceElement* {
    this->Gravity = ::ProjectZ::InGame::Interface::InterfaceElement_Gravities::Center;
    this->CornerRadius = 3.0f;
    this->_selectAnimationTime = 75.0f;
    this->_deselectionTime = 50.0f;
    this->_visible = true;
    return this;
}

auto ::ProjectZ::InGame::Interface::InterfaceCanvas::__ctor() -> ::ProjectZ::InGame::Interface::InterfaceCanvas* {
    this->::ProjectZ::InGame::Interface::InterfaceElement::__ctor();
    return this;
}

auto ::ProjectZ::InGame::Interface::InterfacePage::__ctor() -> ::ProjectZ::InGame::Interface::InterfacePage* {
    this->EnableTooltips = false;
    return this;
}

auto ::ProjectZ::InGame::Map::Camera::__ctor() -> ::ProjectZ::InGame::Map::Camera* {
    this->Scale = 4.0f;
    this->CameraFollowMultiplier = 1.0f;
    this->classic_transition_speed = 1.0f;
    this->classic_scroll_speed = 1.0f;
    this->classic_scroll_step = 4.0f;
    this->_lastScrollDistance = 3.4028235E+38f;
    return this;
}

auto ::ProjectZ::InGame::Map::CameraField::__ctor() -> ::ProjectZ::InGame::Map::CameraField* {
    this->CameraFieldList = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Things::ObjCameraField*>>();
    this->EndingCameraList = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Things::ObjCameraFieldEnding*>>();
    return this;
}

auto ::ProjectZ::InGame::Map::DiscoveryFog::__ctor() -> ::ProjectZ::InGame::Map::DiscoveryFog* {
    this->_maskDirty = true;
    this->_playerNodeX = (-2147483647-1);
    this->_playerNodeY = (-2147483647-1);
    this->fog_red = 0;
    this->fog_grn = 0;
    this->fog_blu = 0;
    return this;
}

auto ::ProjectZ::InGame::Map::MapStates::__ctor() -> ::ProjectZ::InGame::Map::MapStates* {
    return this;
}

auto ::ProjectZ::InGame::Map::TileMap::__ctor() -> ::ProjectZ::InGame::Map::TileMap* {
    this->BlurLayer = false;
    return this;
}

auto ::ProjectZ::InGame::Pages::PageManager::__ctor() -> ::ProjectZ::InGame::Pages::PageManager* {
    this->InsideElement = ::System::gc_new<::System::Collections::Generic::Dictionary<::System::Type*, ::ProjectZ::InGame::Interface::InterfacePage*>>();
    this->PageStack = ::System::gc_new<::System::Collections::Generic::List<::System::Type*>>();
    this->menu_scale_override = 0.0f;
    return this;
}

auto ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::__ctor() -> ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad* {
    return this;
}

auto ::ProjectZ::InGame::SaveLoad::DataMapSerializer::__ctor() -> ::ProjectZ::InGame::SaveLoad::DataMapSerializer* {
    return this;
}

auto ::ProjectZ::InGame::SaveLoad::DialogPathLoader::__ctor() -> ::ProjectZ::InGame::SaveLoad::DialogPathLoader* {
    return this;
}

auto ::ProjectZ::InGame::SaveLoad::MapData::__ctor() -> ::ProjectZ::InGame::SaveLoad::MapData* {
    return this;
}

auto ::ProjectZ::InGame::SaveLoad::SaveCondition::__ctor() -> ::ProjectZ::InGame::SaveLoad::SaveCondition* {
    return this;
}

auto ::ProjectZ::InGame::SaveLoad::ConditionNode::__ctor() -> ::ProjectZ::InGame::SaveLoad::ConditionNode* {
    return this;
}

auto ::ProjectZ::InGame::SaveLoad::SaveGameSaveLoad::__ctor() -> ::ProjectZ::InGame::SaveLoad::SaveGameSaveLoad* {
    return this;
}

auto ::ProjectZ::InGame::SaveLoad::SaveLoadMap::__ctor() -> ::ProjectZ::InGame::SaveLoad::SaveLoadMap* {
    return this;
}

auto ::ProjectZ::InGame::SaveLoad::SaveManager::__ctor() -> ::ProjectZ::InGame::SaveLoad::SaveManager* {
    this->_boolDictionary = ::System::gc_new<::System::Collections::Generic::Dictionary<::System::String*, bool>>();
    this->_intDictionary = ::System::gc_new<::System::Collections::Generic::Dictionary<::System::String*, int32_t>>();
    this->_floatDictionary = ::System::gc_new<::System::Collections::Generic::Dictionary<::System::String*, float>>();
    this->_stringDictionary = ::System::gc_new<::System::Collections::Generic::Dictionary<::System::String*, ::System::String*>>();
    this->_history = ::System::gc_new<::System::Collections::Generic::Stack<::ProjectZ::InGame::SaveLoad::SaveManager_HistoryFrame>>();
    return this;
}

auto ::ProjectZ::InGame::SaveLoad::SaveStateManager::__ctor() -> ::ProjectZ::InGame::SaveLoad::SaveStateManager* {
    return this;
}

auto ::ProjectZ::InGame::SaveLoad::SaveStateManager_SaveState::__ctor() -> ::ProjectZ::InGame::SaveLoad::SaveStateManager_SaveState* {
    this->Instruments = ::System::Array<bool>::New(8);
    return this;
}

auto ::ProjectZ::InGame::SaveLoad::SettingsSaveLoad::__ctor() -> ::ProjectZ::InGame::SaveLoad::SettingsSaveLoad* {
    return this;
}

auto ::ProjectZ::InGame::Screens::ScreenManager::__ctor() -> ::ProjectZ::InGame::Screens::ScreenManager* {
    this->_screens = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::Screens::Screen*>>();
    this->_newScreens = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::Screens::Screen*>>();
    return this;
}

auto ::ProjectZ::UnavailableSharedSaveService::__ctor() -> ::ProjectZ::UnavailableSharedSaveService* {
    return this;
}

auto ::ProjectZ::NullPlatformInput::__ctor() -> ::ProjectZ::NullPlatformInput* {
    return this;
}

auto ::ProjectZ::NullTextInputService::__ctor() -> ::ProjectZ::NullTextInputService* {
    return this;
}

auto ::ProjectZ::UnavailableFileDialogService::__ctor() -> ::ProjectZ::UnavailableFileDialogService* {
    return this;
}

auto ::ProjectZ::UnavailablePhotoPrintService::__ctor() -> ::ProjectZ::UnavailablePhotoPrintService* {
    return this;
}

auto ::GBSPlayer::Cartridge::__ctor() -> ::GBSPlayer::Cartridge* {
    this->SelectedRomBank = ((uint8_t)1);
    return this;
}

auto ::GBSPlayer::OpCycle::__ctor() -> ::GBSPlayer::OpCycle* {
    return this;
}

auto ::GBSPlayer::OpLength::__ctor() -> ::GBSPlayer::OpLength* {
    return this;
}


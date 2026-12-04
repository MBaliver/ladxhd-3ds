// Generated. Do not edit.
#include "types_impl.h"
#include <unordered_set>
// ---- ModFile.cs
auto ::ProjectZ::InGame::Things::ModFile::LoadAdvancedCache() -> void {
    (::ProjectZ::InGame::Things::ModFile::_advancedCache = static_cast<::System::Collections::Generic::Dictionary<::System::String*, ::System::Collections::Generic::List<::System::ValueTuple<::System::String*, ::System::String*>>*>*>(::System::gc_new<::System::Collections::Generic::Dictionary<::System::String*, ::System::Collections::Generic::List<::System::ValueTuple<::System::String*, ::System::String*>>*>>()));
    ::System::String* advancedFile = ::ProjectZ::InGame::SaveLoad::SaveManager::GetAdvancedFile();
    if ((!::ProjectZ::InGame::Things::GameFS::Exists(advancedFile)))
    {
        return;
    }
    ::System::String* currentClass = static_cast<::System::String*>(nullptr);
    for (::System::String* line : ::System::iter(*(::ProjectZ::InGame::Things::GameFS::ReadAllLines(advancedFile))))
    {
        if (line->TrimStart()->StartsWith(__S(364)))
        {
            (currentClass = line->TrimStart()->Substring(4)->Trim());
            if ((!::ProjectZ::InGame::Things::ModFile::_advancedCache->ContainsKey(currentClass)))
            {
                ::ProjectZ::InGame::Things::ModFile::_advancedCache->set_Item(currentClass, static_cast<::System::Collections::Generic::List<::System::ValueTuple<::System::String*, ::System::String*>>*>(::System::gc_new<::System::Collections::Generic::List<::System::ValueTuple<::System::String*, ::System::String*>>>()));
            }
            continue;
        }
        if (((::System::String::op_Equality(currentClass, static_cast<::System::String*>(nullptr)) || ::System::String::IsNullOrWhiteSpace(line)) || line->TrimStart()->StartsWith(__S(365))))
        {
            continue;
        }
        ::System::Array<::System::String*>* splitLine = line->Split(::System::Array<char16_t>::Of({(char16_t)61, (char16_t)47}));
        if ((splitLine->get_Length() < 2))
        {
            continue;
        }
        ::ProjectZ::InGame::Things::ModFile::_advancedCache->get_Item(currentClass)->Add(::System::ValueTuple<::System::String*, ::System::String*>(::System::ValueTuple<::System::String*, ::System::String*>(splitLine->at(0)->Trim(), splitLine->at(1)->Trim())));
    }
}

auto ::ProjectZ::InGame::Things::ModFile::ApplyCachedEntries(::System::String* className, ::System::Object* inputClass, ::System::Reflection::BindingFlags flags) -> void {
    ::System::Collections::Generic::List<::System::ValueTuple<::System::String*, ::System::String*>>* entries{};
    if (((static_cast<::System::Object*>(::ProjectZ::InGame::Things::ModFile::_advancedCache) == static_cast<::System::Object*>(nullptr)) || (!::ProjectZ::InGame::Things::ModFile::_advancedCache->TryGetValue(className, entries))))
    {
        return;
    }
    for (auto __t1 : ::System::iter(*(entries)))
    {
        ::System::String* key = __t1.Item1;
        ::System::String* value = __t1.Item2;
        {
            ::System::Reflection::FieldInfo* field = inputClass->GetType()->GetField(key, flags);
            if ((field == static_cast<::System::Reflection::FieldInfo*>(nullptr)))
            {
                continue;
            }
            {
                try
                {
                    field->SetValue(inputClass, ::System::Convert::ChangeType(static_cast<::System::Object*>(value), field->get_FieldType(), static_cast<::System::IFormatProvider*>(::System::Globalization::CultureInfo::get_InvariantCulture())));
                }
                catch (...)
                {
                    {
                    }
                }
            }
        }
    }
}

auto ::ProjectZ::InGame::Things::ModFile::ApplyCachedEntriesStatic(::System::String* className, ::System::Type* inputClass, ::System::Reflection::BindingFlags flags) -> void {
    ::System::Collections::Generic::List<::System::ValueTuple<::System::String*, ::System::String*>>* entries{};
    if (((static_cast<::System::Object*>(::ProjectZ::InGame::Things::ModFile::_advancedCache) == static_cast<::System::Object*>(nullptr)) || (!::ProjectZ::InGame::Things::ModFile::_advancedCache->TryGetValue(className, entries))))
    {
        return;
    }
    for (auto __t1 : ::System::iter(*(entries)))
    {
        ::System::String* key = __t1.Item1;
        ::System::String* value = __t1.Item2;
        {
            ::System::Reflection::FieldInfo* field = inputClass->GetField(key, flags);
            if ((field == static_cast<::System::Reflection::FieldInfo*>(nullptr)))
            {
                continue;
            }
            {
                try
                {
                    field->SetValue(static_cast<::System::Object*>(nullptr), ::System::Convert::ChangeType(static_cast<::System::Object*>(value), field->get_FieldType(), static_cast<::System::IFormatProvider*>(::System::Globalization::CultureInfo::get_InvariantCulture())));
                }
                catch (...)
                {
                    {
                    }
                }
            }
        }
    }
}

auto ::ProjectZ::InGame::Things::ModFile::Parse(::System::String* modFile, ::System::Object* inputClass) -> void {
    ::System::Reflection::BindingFlags flags = static_cast<::System::Reflection::BindingFlags>(52);
    if ((static_cast<::System::Object*>(::ProjectZ::InGame::Things::ModFile::_advancedCache) != static_cast<::System::Object*>(nullptr)))
    {
        ::ProjectZ::InGame::Things::ModFile::ApplyCachedEntries(inputClass->GetType()->get_Name(), inputClass, flags);
    }
    // [perf-update] Objects call this from their constructors (~1400 times per
    // overworld load) and almost no mod file exists. The mods folder does not
    // change while the game runs, so a missing file is only probed once.
    {
        static std::unordered_set<std::u16string> missingMods;
        if (modFile != nullptr) {
            if (missingMods.count(modFile->s)) return;
            if ((!::ProjectZ::InGame::Things::GameFS::Exists(modFile))) { missingMods.insert(modFile->s); return; }
        }
    }
    if ((!::ProjectZ::InGame::Things::GameFS::Exists(modFile)))
    {
        return;
    }
    for (::System::String* line : ::System::iter(*(::ProjectZ::InGame::Things::GameFS::ReadAllLines(modFile))))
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
        ::System::Reflection::FieldInfo* field = inputClass->GetType()->GetField(varName, flags);
        if ((field == static_cast<::System::Reflection::FieldInfo*>(nullptr)))
        {
            continue;
        }
        {
            try
            {
                ::System::Object* convertedValue = ::System::Convert::ChangeType(static_cast<::System::Object*>(varValue), field->get_FieldType(), static_cast<::System::IFormatProvider*>(::System::Globalization::CultureInfo::get_InvariantCulture()));
                field->SetValue(inputClass, convertedValue);
            }
            catch (...)
            {
                {
                }
            }
        }
    }
}

auto ::ProjectZ::InGame::Things::ModFile::ParseStatic(::System::String* modFile, ::System::Type* inputClass) -> void {
    ::System::Reflection::BindingFlags flags = static_cast<::System::Reflection::BindingFlags>(56);
    if ((static_cast<::System::Object*>(::ProjectZ::InGame::Things::ModFile::_advancedCache) != static_cast<::System::Object*>(nullptr)))
    {
        ::ProjectZ::InGame::Things::ModFile::ApplyCachedEntriesStatic(inputClass->get_Name(), inputClass, flags);
    }
    if ((!::ProjectZ::InGame::Things::GameFS::Exists(modFile)))
    {
        return;
    }
    for (::System::String* line : ::System::iter(*(::ProjectZ::InGame::Things::GameFS::ReadAllLines(modFile))))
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
        ::System::Reflection::FieldInfo* field = inputClass->GetField(varName, flags);
        if ((field == static_cast<::System::Reflection::FieldInfo*>(nullptr)))
        {
            continue;
        }
        {
            try
            {
                ::System::Object* convertedValue = ::System::Convert::ChangeType(static_cast<::System::Object*>(varValue), field->get_FieldType(), static_cast<::System::IFormatProvider*>(::System::Globalization::CultureInfo::get_InvariantCulture()));
                field->SetValue(static_cast<::System::Object*>(inputClass), convertedValue);
            }
            catch (...)
            {
                {
                }
            }
        }
    }
}

// ---- AnimationSheetComponent.cs
auto ::ProjectZ::InGame::GameObjects::Base::Components::AnimationSheetComponent::__ctor(::ProjectZ::InGame::GameObjects::Base::SheetAnimator* animator) -> ::ProjectZ::InGame::GameObjects::Base::Components::AnimationSheetComponent* {
    this->::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::__ctor();
    (this->Animator = animator);
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::AnimationSheetComponent::UpdateAnimation() -> void {
    this->Animator->Update();
}

// ---- BoxCollisionComponent.cs
auto ::ProjectZ::InGame::GameObjects::Base::Components::BoxCollisionComponent::__ctor(::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* collisionBox, ::ProjectZ::InGame::Things::Values_CollisionTypes collisionType) -> ::ProjectZ::InGame::GameObjects::Base::Components::BoxCollisionComponent* {
    this->DirectionFlag = 15;
    this->IsActive = true;
    this->::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::__ctor_0();
    (this->CollisionBox = collisionBox);
    (this->CollisionType = collisionType);
    (this->Collision = ([&]() { auto __t1 = this; return ::System::Delegate<bool(::ProjectZ::Base::Box, int32_t, int32_t, ::ProjectZ::Base::Box&)>::Method((intptr_t)29, __t1, [__t1](::ProjectZ::Base::Box __a0, int32_t __a1, int32_t __a2, ::ProjectZ::Base::Box& __a3) -> bool { return __t1->IsColliding(__a0, __a1, __a2, __a3); }); }()));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::BoxCollisionComponent::IsColliding(::ProjectZ::Base::Box box, int32_t dir, int32_t level, ::ProjectZ::Base::Box& collidingBox) -> bool {
    if ((((!this->IsActive) || (((1 << dir) & this->DirectionFlag) == 0)) || (!(box).Intersects(this->CollisionBox->Box))))
    {
        return false;
    }
    (collidingBox = this->CollisionBox->Box);
    return true;
}

// ---- DrawShadowComponent.cs
auto ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent* {
    this->IsActive = true;
    this->::ProjectZ::InGame::GameObjects::Base::Components::Component::__ctor();
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::__ctor_DrawTemplate(::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>* draw) -> ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent* {
    this->IsActive = true;
    this->::ProjectZ::InGame::GameObjects::Base::Components::Component::__ctor();
    (this->Draw = draw);
    return this;
}

// ---- DrawShadowCSpriteComponent.cs
auto ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowCSpriteComponent::__ctor(::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite) -> ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowCSpriteComponent* {
    this->Color = ::Microsoft::Xna::Framework::Color::get_White();
    this->::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::__ctor_0();
    (this->Sprite = sprite);
    (this->Draw = ([&]() { auto __t1 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)32, __t1, [__t1](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t1->SpriteDrawFunction(__a0); }); }()));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowCSpriteComponent::SpriteDrawFunction(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    if (((!this->IsActive) || (!this->Sprite->IsVisible)))
    {
        return;
    }
    this->Sprite->DrawShadow(spriteBatch, this->Color, -1, ([&]() -> float { auto __t1 = this->Height; return __t1.HasValue ? (float)__t1.Value : this->Owner->Map->ShadowHeight; }()), ([&]() -> float { auto __t2 = this->Rotation; return __t2.HasValue ? (float)__t2.Value : this->Owner->Map->ShadowRotation; }()));
}

// ---- ShadowBodyDrawComponent.cs
auto ::ProjectZ::InGame::GameObjects::Base::Components::ShadowBodyDrawComponent::__ctor(::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition* position) -> ::ProjectZ::InGame::GameObjects::Base::Components::ShadowBodyDrawComponent* {
    this->_offset = ::Microsoft::Xna::Framework::Vector2(0.0f, -1.5f);
    this->ShadowWidth = 8;
    this->ShadowHeight = 4;
    this->Transparency = 1.0f;
    this->::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::__ctor_0();
    (this->_position = position);
    (this->Draw = ([&]() { auto __t1 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)35, __t1, [__t1](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t1->SpriteDrawFunction(__a0); }); }()));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::ShadowBodyDrawComponent::SpriteDrawFunction(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    if ((!this->IsActive))
    {
        return;
    }
    ::ProjectZ::InGame::Graphics::DrawHelper::DrawShadow(::ProjectZ::InGame::Graphics::Resources::get_SprItem(), ::Microsoft::Xna::Framework::Vector2(((this->_position->get_X() - static_cast<float>((this->ShadowWidth / 2))) + (this->_offset).X), ((this->_position->get_Y() - static_cast<float>((this->ShadowHeight / 2))) + (this->_offset).Y)), ::Microsoft::Xna::Framework::Rectangle(1, 218, 8, 4), static_cast<float>(this->ShadowWidth), static_cast<float>(this->ShadowHeight), false, 1.0f, 0.0f, ((::Microsoft::Xna::Framework::Color::get_White() * ((this->_position->Z + 10.0f) / 20.0f)) * this->Transparency));
}

// ---- SystemSolids.cs
auto ::ProjectZ::InGame::GameObjects::Base::Systems::SystemSolids::Update() -> void {
    if (::ProjectZ::InGame::Map::MapManager::Camera->get_FieldScrolling())
    {
        return;
    }
    if ((::ProjectZ::Game1::TimeMultiplier <= 0.0f))
    {
        return;
    }
    this->_solidList->Clear();
    if ((::ProjectZ::InGame::Map::Camera::get_ClassicMode() && (!::ProjectZ::InGame::Map::Camera::LockCamera)))
    {
        this->Pool->GetComponentList(this->_solidList, (::ProjectZ::InGame::Map::ObjectManager::UpdateField).X, (::ProjectZ::InGame::Map::ObjectManager::UpdateField).Y, (::ProjectZ::InGame::Map::ObjectManager::UpdateField).Width, (::ProjectZ::InGame::Map::ObjectManager::UpdateField).Height, ::ProjectZ::InGame::GameObjects::Base::Components::MovingSolidComponent::Mask);
        ::ProjectZ::InGame::Map::ObjectManager::FilterObjectsInField(this->_solidList, ::ProjectZ::Base::RectangleF::op_Implicit(::ProjectZ::InGame::Map::ObjectManager::ActualField));
    }
    else
    {
        this->Pool->GetComponentList(this->_solidList, ::ProjectZ::InGame::Map::ObjectManager::ViewportX, ::ProjectZ::InGame::Map::ObjectManager::ViewportY, ::ProjectZ::InGame::Map::ObjectManager::ViewportW, ::ProjectZ::InGame::Map::ObjectManager::ViewportH, ::ProjectZ::InGame::GameObjects::Base::Components::MovingSolidComponent::Mask);
    }
    {
        int32_t i = 0;
        for (; (i < this->_solidList->get_Count()); (i++))
        {
            ::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject = this->_solidList->get_Item(i);
            bool skipObject = ((!gameObject->get_IsActive()) || (this->GameWorldFrozen && (!gameObject->FreezePersist)));
            ::ProjectZ::InGame::GameObjects::Base::Components::Component* __t1{};
            ::ProjectZ::InGame::GameObjects::Base::Components::MovingSolidComponent* solid{};
            if (((skipObject || (!(((solid = dynamic_cast<::ProjectZ::InGame::GameObjects::Base::Components::MovingSolidComponent*>((__t1 = gameObject->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::MovingSolidComponent::Index)))) != nullptr)))) || (!solid->IsActive)))
            {
                ::ProjectZ::InGame::GameObjects::Base::Components::Component* __t2{};
                ::ProjectZ::InGame::GameObjects::Base::Components::MovingSolidComponent* s{};
                if ((((s = dynamic_cast<::ProjectZ::InGame::GameObjects::Base::Components::MovingSolidComponent*>((__t2 = gameObject->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::MovingSolidComponent::Index)))) != nullptr)))
                {
                    (s->Initialized = false);
                }
                continue;
            }
            this->ResolveSolid(gameObject, solid);
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Base::Systems::SystemSolids::ResolveSolid(::ProjectZ::InGame::GameObjects::Base::GameObject* owner, ::ProjectZ::InGame::GameObjects::Base::Components::MovingSolidComponent* solid) -> void {
    ::ProjectZ::Base::Box oldBox = solid->LastBox;
    ::ProjectZ::Base::Box newBox = solid->SolidBox->Box;
    if ((!solid->Initialized))
    {
        (solid->LastBox = newBox);
        (solid->Initialized = true);
        return;
    }
    (solid->Delta = ::Microsoft::Xna::Framework::Vector2(((newBox).X - (oldBox).X), ((newBox).Y - (oldBox).Y)));
    (solid->LastBox = newBox);
    if ((solid->Delta == ::Microsoft::Xna::Framework::Vector2::get_Zero()))
    {
        return;
    }
    float maxStep = 6.0f;
    int32_t steps = ::System::Math::Max(1, static_cast<int32_t>(::System::MathF::Ceiling(((solid->Delta).Length() / 6.0f))));
    ::Microsoft::Xna::Framework::Vector2 stepDelta = (solid->Delta / static_cast<float>(steps));
    ::ProjectZ::Base::Box prevBox = oldBox;
    {
        int32_t s = 1;
        for (; (s <= steps); (s++))
        {
            ::ProjectZ::Base::Box stepBox = ::ProjectZ::InGame::GameObjects::Base::Systems::SystemSolids::LerpBox(oldBox, newBox, (static_cast<float>(s) / static_cast<float>(steps)));
            this->PushBodies(owner, solid, prevBox, stepBox, stepDelta);
            (prevBox = stepBox);
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Base::Systems::SystemSolids::PushBodies(::ProjectZ::InGame::GameObjects::Base::GameObject* owner, ::ProjectZ::InGame::GameObjects::Base::Components::MovingSolidComponent* solid, ::ProjectZ::Base::Box fromBox, ::ProjectZ::Base::Box toBox, ::Microsoft::Xna::Framework::Vector2 delta) -> void {
    ::ProjectZ::Base::Box sweep = ::ProjectZ::InGame::GameObjects::Base::Systems::SystemSolids::Union(fromBox, toBox);
    this->_pushList->Clear();
    this->Pool->GetComponentList(this->_pushList, (static_cast<int32_t>((sweep).X) - 16), (static_cast<int32_t>((sweep).Y) - 16), (static_cast<int32_t>((sweep).Width) + 32), (static_cast<int32_t>((sweep).Height) + 32), ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Mask);
    bool horizontal = (::System::Math::Abs((delta).X) >= ::System::Math::Abs((delta).Y));
    float epsilon = 0.05f;
    float minPenetration = 0.25f;
    {
        int32_t i = 0;
        for (; (i < this->_pushList->get_Count()); (i++))
        {
            ::ProjectZ::InGame::GameObjects::Base::GameObject* target = this->_pushList->get_Item(i);
            if (((static_cast<::System::Object*>(target) == static_cast<::System::Object*>(owner)) || (!target->get_IsActive())))
            {
                continue;
            }
            ::ProjectZ::InGame::GameObjects::Base::Components::Component* __t1{};
            ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* body{};
            if ((!(((body = dynamic_cast<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent*>((__t1 = target->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index)))) != nullptr))))
            {
                continue;
            }
            if (((!body->IsActive) || body->IgnoreCollision))
            {
                continue;
            }
            if (((body->CollisionTypes & solid->PushTypes) == static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(0)))
            {
                continue;
            }
            ::ProjectZ::Base::Box bodyBox = body->BodyBox->Box;
            if (((((toBox).Z + (toBox).Depth) <= (bodyBox).Z) || (((bodyBox).Z + (bodyBox).Depth) <= (toBox).Z)))
            {
                continue;
            }
            if ((!(toBox).Intersects(bodyBox)))
            {
                continue;
            }
            if (horizontal)
            {
                float push = (((delta).X > 0.0f) ? (((toBox).get_Right() - (bodyBox).X) + 0.05f) : (((toBox).X - (bodyBox).get_Right()) - 0.05f));
                if ((::System::Math::Sign(push) != ::System::Math::Sign((delta).X)))
                {
                    continue;
                }
                ::ProjectZ::InGame::GameObjects::Base::Systems::SystemSolids::NotifySolidCollision(body, (::ProjectZ::InGame::Things::Values_BodyCollision::Horizontal | (((delta).X > 0.0f) ? ::ProjectZ::InGame::Things::Values_BodyCollision::Left : ::ProjectZ::InGame::Things::Values_BodyCollision::Right)));
                if (((::System::Math::Abs(push) - 0.05f) < 0.25f))
                {
                    continue;
                }
                if ((!::ProjectZ::InGame::GameObjects::Base::Systems::SystemSolids::TryPush(body, ::Microsoft::Xna::Framework::Vector2(push, 0.0f), (((delta).X < 0.0f) ? 0 : 2))))
                {
                    { auto __t2 = solid->OnBlocked; if (__t2 != nullptr) { __t2->Invoke(body, ::Microsoft::Xna::Framework::Vector2(push, 0.0f)); } };
                }
            }
            else
            {
                float push = (((delta).Y > 0.0f) ? (((toBox).get_Front() - (bodyBox).Y) + 0.05f) : (((toBox).Y - (bodyBox).get_Front()) - 0.05f));
                if ((::System::Math::Sign(push) != ::System::Math::Sign((delta).Y)))
                {
                    continue;
                }
                ::ProjectZ::InGame::GameObjects::Base::Systems::SystemSolids::NotifySolidCollision(body, (::ProjectZ::InGame::Things::Values_BodyCollision::Vertical | (((delta).Y > 0.0f) ? ::ProjectZ::InGame::Things::Values_BodyCollision::Top : ::ProjectZ::InGame::Things::Values_BodyCollision::Bottom)));
                if (((::System::Math::Abs(push) - 0.05f) < 0.25f))
                {
                    continue;
                }
                if ((!::ProjectZ::InGame::GameObjects::Base::Systems::SystemSolids::TryPush(body, ::Microsoft::Xna::Framework::Vector2(0.0f, push), (((delta).Y < 0.0f) ? 1 : 3))))
                {
                    { auto __t3 = solid->OnBlocked; if (__t3 != nullptr) { __t3->Invoke(body, ::Microsoft::Xna::Framework::Vector2(0.0f, push)); } };
                }
            }
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Base::Systems::SystemSolids::NotifySolidCollision(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* body, ::ProjectZ::InGame::Things::Values_BodyCollision collision) -> void {
    { auto __t1 = body->MoveCollision; if (__t1 != nullptr) { __t1->Invoke(collision); } };
}

auto ::ProjectZ::InGame::GameObjects::Base::Systems::SystemSolids::TryPush(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* body, ::Microsoft::Xna::Framework::Vector2 push, int32_t direction) -> bool {
    ::ProjectZ::Base::Box testBox = ::ProjectZ::Base::Box::Empty;
    {
        int32_t i = 4;
        for (; (i >= 1); (i--))
        {
            ::Microsoft::Xna::Framework::Vector2 step = (push * (static_cast<float>(i) / 4.0f));
            if ((!::ProjectZ::InGame::GameObjects::Base::Systems::SystemBody::Collision(body, (body->Position->get_X() + (step).X), (body->Position->get_Y() + (step).Y), direction, body->CollisionTypes, false, testBox)))
            {
                body->Position->set_X(static_cast<float>(body->Position->get_X() + (step).X));
                body->Position->set_Y(static_cast<float>(body->Position->get_Y() + (step).Y));
                body->Position->NotifyListeners();
                return (i == 4);
            }
        }
    }
    return false;
}

auto ::ProjectZ::InGame::GameObjects::Base::Systems::SystemSolids::LerpBox(::ProjectZ::Base::Box a, ::ProjectZ::Base::Box b, float t) -> ::ProjectZ::Base::Box {
    return ::ProjectZ::Base::Box(::Microsoft::Xna::Framework::MathHelper::Lerp((a).X, (b).X, t), ::Microsoft::Xna::Framework::MathHelper::Lerp((a).Y, (b).Y, t), (b).Z, (b).Width, (b).Height, (b).Depth);
}

auto ::ProjectZ::InGame::GameObjects::Base::Systems::SystemSolids::Union(::ProjectZ::Base::Box a, ::ProjectZ::Base::Box b) -> ::ProjectZ::Base::Box {
    float x = ::System::Math::Min((a).X, (b).X);
    float y = ::System::Math::Min((a).Y, (b).Y);
    float z = ::System::Math::Min((a).Z, (b).Z);
    return ::ProjectZ::Base::Box(x, y, z, (::System::Math::Max((a).get_Right(), (b).get_Right()) - x), (::System::Math::Max((a).get_Front(), (b).get_Front()) - y), (::System::Math::Max(((a).Z + (a).Depth), ((b).Z + (b).Depth)) - z));
}

// ---- BossHardhitBeetleShot.cs
auto ::ProjectZ::InGame::GameObjects::Bosses::BossHardhitBeetleShot::__ctor(::ProjectZ::InGame::Map::Map* map, ::ProjectZ::InGame::GameObjects::Bosses::BossHardhitBeetle* owner, ::Microsoft::Xna::Framework::Vector2 position, float speed, ::ProjectZ::Base::RectangleF bossField) -> ::ProjectZ::InGame::GameObjects::Bosses::BossHardhitBeetleShot* {
    this->_liveTime = 2000.0;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f((position).X, (position).Y, 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -8, 16, 16));
    (this->_owner = owner);
    (this->_bossField = bossField);
    ::ProjectZ::InGame::GameObjects::Base::Animator* animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(935), false);
    animator->Play_s(__S(96));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -5, -5, 10, 10, 8); (__t1->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_f_f((position).X, (position).Y))); (__t1->FieldLocked = false); (__t1->IgnoresZ = true); (__t1->IgnoreHoles = true); (__t1->CollisionTypes = ::ProjectZ::InGame::Things::Values_CollisionTypes::None); return __t1; }()));
    ::Microsoft::Xna::Framework::Vector2 velocity = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - this->EntityPosition->get_Position());
    if ((velocity != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
    {
        (velocity).Normalize();
    }
    (this->_body->VelocityTarget = (velocity * speed));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -6.0f, -6.0f, 0.0f, 12.0f, 12.0f, 8.0f, false);
    ([&]() { auto __t2 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t3 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent* { auto __t4 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(hittableBox, ::ProjectZ::InGame::Things::HitType::Enemy, 2); (__t4->OnDamagedPlayer = ([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)299, __t5, [__t5]() -> void { __t5->OnDamagedPlayer(); }); }())); return __t4; }())); this->AddComponent(__t2, __t3); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(this->_body->BodyBox, ([&]() { auto __t6 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)300, __t6, [__t6](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t6->OnPush(__a0, __a1); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t7 = this; return ::System::Delegate<void()>::Method((intptr_t)301, __t7, [__t7]() -> void { __t7->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent>())->__ctor(this->_sprite, ::ProjectZ::InGame::Things::Values::LayerBottom)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableBox, ([&]() { auto __t8 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)302, __t8, [__t8](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t8->OnHit(__a0, __a1, __a2, __a3, __a4); }); }()))));
    this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossHardhitBeetleShot::Update() -> void {
    (this->_liveTime -= static_cast<double>(::ProjectZ::Game1::DeltaTime));
    if ((this->_liveTime <= 125.0))
    {
        (this->_sprite->Color = (::Microsoft::Xna::Framework::Color::get_White() * (static_cast<float>(this->_liveTime) / 125.0f)));
    }
    if (((!(this->_bossField).Contains_RectangleF((this->_body->BodyBox->Box).Rectangle())) || (this->_liveTime <= 0.0)))
    {
        this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossHardhitBeetleShot::OnDamagedPlayer() -> void {
    if ((static_cast<::System::Object*>(this->_owner) != static_cast<::System::Object*>(nullptr)))
    {
        this->_owner->OnDamagedPlayer();
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossHardhitBeetleShot::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* originObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if ((hitType == ::ProjectZ::InGame::Things::HitType::MagicRod))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::SpawnFire;
    }
    return static_cast<::ProjectZ::InGame::Things::Values_HitCollision>(56);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossHardhitBeetleShot::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    return true;
}

// ---- BossSlimeEye.cs
auto ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEye::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEye* {
    this->_zols = ::System::Array<::ProjectZ::InGame::GameObjects::Enemies::EnemyGreenZol*>::New(2);
    this->_fallHeight = 256;
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::SlimeEye;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(992));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEye::__ctor_Map_i_i_s_s_s(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* enterKey, ::System::String* triggerKey, ::System::String* saveKey) -> ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEye* {
    this->_zols = ::System::Array<::ProjectZ::InGame::GameObjects::Enemies::EnemyGreenZol*>::New(2);
    this->_fallHeight = 256;
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::SlimeEye;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    if (((!::System::String::IsNullOrWhiteSpace(saveKey)) && ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(saveKey), __S(73))))
    {
        (this->IsDead = true);
        return this;
    }
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 16)), static_cast<float>((posY + 16)), static_cast<float>(this->_fallHeight)));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-32, -32, 64, 32));
    (this->_startPosition = this->EntityPosition->get_Position());
    (this->_enterKey = enterKey);
    (this->_triggerKey = triggerKey);
    (this->_saveKey = saveKey);
    if ((!::System::String::IsNullOrEmpty(this->_saveKey)))
    {
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(::System::String::Concat(this->_saveKey, __S(993)), __S(7));
    }
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(994), false));
    this->_animator->Play_s(__S(96));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    (this->_sprite->Color = ::Microsoft::Xna::Framework::Color::get_Transparent());
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2::get_Zero());
    ::Microsoft::Xna::Framework::Rectangle fieldRectangle = map->GetField_i_i(posX, posY);
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -21, -24, 42, 24, 8); (__t1->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(fieldRectangle)); (__t1->Bounciness = 0.25f); (__t1->Drag = 0.85f); (__t1->IgnoresZ = true); (__t1->IsGrounded = false); return __t1; }()));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableRectangle = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, -8.0f, -16.0f, 16.0f, 16.0f, 8.0f);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageCollider = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, -21.0f, -24.0f, 42.0f, 24.0f, 8.0f);
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateWaiting = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateSlimes = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateSlimes->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(([&]() { auto __t2 = this; return ::System::Delegate<void()>::Method((intptr_t)378, __t2, [__t2]() -> void { __t2->TickSpawn(); }); }()), 1000, 1500)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateFalling = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t3 = this; return ::System::Delegate<void()>::Method((intptr_t)379, __t3, [__t3]() -> void { __t3->UpdateFalling(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateSpawning = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateStopped = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)380, __t4, [__t4]() -> void { __t4->UpdateStopped(); }); }()));
    stateStopped->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(1000, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)381, __t5, [__t5]() -> void { __t5->ToMoving(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateMoving = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)382, __t6, [__t6]() -> void { __t6->UpdateMoving(); }); }()));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->States->Add(__S(708), stateWaiting);
    this->_aiComponent->States->Add(__S(995), stateSlimes);
    this->_aiComponent->States->Add(__S(694), stateFalling);
    this->_aiComponent->States->Add(__S(723), stateSpawning);
    this->_aiComponent->States->Add(__S(346), stateStopped);
    this->_aiComponent->States->Add(__S(709), stateMoving);
    (this->_damageState = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, this->_aiComponent, this->_sprite, this->_lives, 0, false, true, 396));
    this->_aiComponent->ChangeState(__S(708), false);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(this->_body->BodyBox, ([&]() { auto __t7 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)383, __t7, [__t7](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t7->OnPush(__a0, __a1); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    ([&]() { auto __t8 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t9 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent* { auto __t10 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageCollider, ::ProjectZ::InGame::Things::HitType::Enemy, 4); (__t10->OnDamagedPlayer = ([&]() { auto __t11 = this; return ::System::Delegate<void()>::Method((intptr_t)384, __t11, [__t11]() -> void { __t11->OnDamagedPlayer(); }); }())); return __t10; }()))); this->AddComponent(__t8, __t9); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BoxCollisionComponent>())->__ctor(this->_body->BodyBox, ::ProjectZ::InGame::Things::Values_CollisionTypes::Enemy)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableRectangle, ([&]() { auto __t12 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)385, __t12, [__t12](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t12->OnHit(__a0, __a1, __a2, __a3, __a4); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, this->_sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    ([&]() { auto __t13 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index; auto __t14 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_shadowComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent* { auto __t15 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent>())->__ctor(this->_body, this->_sprite); (__t15->ShadowWidth = 42); (__t15->ShadowHeight = 12); (__t15->OffsetY = -1); (__t15->Height = ::System::Nullable<float>((float)((this->Map->ShadowHeight * 1.25f)))); (__t15->IsActive = false); return __t15; }()))); this->AddComponent(__t13, __t14); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent>())->__ctor_KeyChangeTemplate(([&]() { auto __t16 = this; return ::System::Delegate<void()>::Method((intptr_t)386, __t16, [__t16]() -> void { __t16->OnKeyChange(); }); }()))));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEye::OnDamagedPlayer() -> void {
    if ((!::System::String::IsNullOrEmpty(this->_saveKey)))
    {
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(::System::String::Concat(this->_saveKey, __S(993)), __S(73));
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEye::OnKeyChange() -> void {
    if ((((!::System::String::IsNullOrEmpty(this->_enterKey)) && ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(this->_enterKey), __S(73))) && ::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(708))))
    {
        ::ProjectZ::Game1::GameManager->StartDialogPath(__S(996));
        this->_aiComponent->ChangeState(__S(995), false);
    }
    if ((((!::System::String::IsNullOrEmpty(this->_triggerKey)) && ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(this->_triggerKey), __S(73))) && ::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(995))))
    {
        this->ToFalling();
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEye::TickSpawn() -> void {
    {
        int32_t i = 0;
        for (; (i < this->_zols->get_Length()); (i++))
        {
            if (((static_cast<::System::Object*>(this->_zols->at(i)) == static_cast<::System::Object*>(nullptr)) || (static_cast<::System::Object*>(this->_zols->at(i)->Map) == static_cast<::System::Object*>(nullptr))))
            {
                int32_t posX = ::ProjectZ::Game1::RandomNumber->Next(0, 8);
                int32_t posY = ::ProjectZ::Game1::RandomNumber->Next(0, 6);
                if (((posY == 0) || (posY == 5)))
                {
                    (posX = ::System::Math::Clamp(posX, 1, 6));
                }
                ::Microsoft::Xna::Framework::Vector2 position = ::Microsoft::Xna::Framework::Vector2(((this->_body->FieldRectangle).X + static_cast<float>((posX * 16))), ((this->_body->FieldRectangle).Y + static_cast<float>((posY * 16))));
                (this->_zols->at(i) = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Enemies::EnemyGreenZol>())->__ctor_Map_i_i_i_b_GameObject(this->Map, static_cast<int32_t>((position).X), static_cast<int32_t>((position).Y), 100, true, static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this)));
                if ((!::System::String::IsNullOrEmpty(this->_saveKey)))
                {
                    auto dmgKey = ::System::gc_new<::System::Cell<::System::String*>>(::System::String::Concat(this->_saveKey, __S(993)));
                    (this->_zols->at(i)->OnHitPlayer = ::System::Delegate<void()>::New({dmgKey}, [=]() -> void
                        {
                            ::ProjectZ::Game1::GameManager->SaveManager->SetString(dmgKey->v, __S(73));
                            return;
                        }));
                }
                this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_zols->at(i)));
                return;
            }
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEye::ToFalling() -> void {
    this->_aiComponent->ChangeState(__S(694), false);
    (this->_body->IgnoresZ = false);
    (this->_shadowComponent->IsActive = true);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEye::UpdateFalling() -> void {
    (this->_sprite->Color = (::Microsoft::Xna::Framework::Color::get_White() * ::System::MathF::Min(((static_cast<float>(this->_fallHeight) - this->EntityPosition->Z) / 15.0f), 1.0f)));
    if (this->_body->IsGrounded)
    {
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(333), true, 1.0f, 0.0f, false, 0.0f);
        if (::ProjectZ::InGame::Things::GameSettings::ScreenShake)
        {
            ::ProjectZ::Game1::GameManager->ShakeScreen(500, 0.0f, 2.0f, 0.0f, 12.5f, 1, 1);
        }
        ::ProjectZ::InGame::Map::MapManager::ObjLink->GroundStun(1250);
        this->_aiComponent->ChangeState(__S(346), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEye::UpdateStopped() -> void {
    this->UpdateAnimation();
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEye::ToMoving() -> void {
    this->_aiComponent->ChangeState(__S(709), false);
    ::Microsoft::Xna::Framework::Vector2 direction = (this->_startPosition - this->EntityPosition->get_Position());
    float radius = (::System::MathF::Atan2((direction).Y, (direction).X) + (static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(-25, 25)) / 100.0f));
    (this->_body->VelocityTarget = (::Microsoft::Xna::Framework::Vector2(::System::MathF::Cos(radius), ::System::MathF::Sin(radius)) * 0.1f));
    (this->_moveDistance = (static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(0, 40)) / 10.0f));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEye::UpdateMoving() -> void {
    ::Microsoft::Xna::Framework::Vector2 direction = (this->_startPosition - this->EntityPosition->get_Position());
    float distance = (direction).Length();
    if (((this->_lastStartDistance < distance) && (distance > this->_moveDistance)))
    {
        (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
        this->_aiComponent->ChangeState(__S(346), false);
    }
    (this->_lastStartDistance = distance);
    this->UpdateAnimation();
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEye::UpdateAnimation() -> void {
    (this->_damageCounter -= ::ProjectZ::Game1::DeltaTime);
    if ((this->_damageCounter < 0.0f))
    {
        (this->_damageCounter = 0.0f);
    }
    if ((this->_damageCounter > 6000.0f))
    {
        (this->_damageCounter = 6000.0f);
    }
    ::System::String* strAnimation = __S(96);
    if (((0.0f < this->_damageCounter) && (this->_damageCounter <= 1400.0f)))
    {
        (strAnimation = __S(997));
    }
    else
    {
        if (((1400.0f < this->_damageCounter) && (this->_damageCounter <= 2800.0f)))
        {
            (strAnimation = __S(998));
        }
        else
        {
            if (((2800.0f < this->_damageCounter) && (this->_damageCounter <= 4200.0f)))
            {
                (strAnimation = __S(999));
            }
            else
            {
                if ((4200.0f < this->_damageCounter))
                {
                    (strAnimation = __S(1000));
                }
            }
        }
    }
    if (!::System::String::op_Equality(this->_animator->get_CurrentAnimation()->Id, strAnimation))
    {
        this->_animator->Play_s(strAnimation);
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEye::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if ((this->_damageState->DamageTrigger->CurrentTime > 0.0))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(686), true, 1.0f, 0.0f, false, 0.0f);
    this->_damageState->SetDamageState(true);
    if (((this->_damageCounter > 4200.0f) && (hitType == ::ProjectZ::InGame::Things::HitType::PegasusBootsSword)))
    {
        ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEyeHalf* slimeHalfLeft = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEyeHalf>())->__ctor(this->Map, ::Microsoft::Xna::Framework::Vector2((this->EntityPosition->get_X() - 18.0f), this->EntityPosition->get_Y()), __S(1001), this->_saveKey);
        ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEyeHalf* slimeHalfRight = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEyeHalf>())->__ctor(this->Map, ::Microsoft::Xna::Framework::Vector2((this->EntityPosition->get_X() + 18.0f), this->EntityPosition->get_Y()), __S(1002), this->_saveKey);
        this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(slimeHalfLeft));
        this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(slimeHalfRight));
        this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
        return ::ProjectZ::InGame::Things::Values_HitCollision::RepellingParticle;
    }
    (this->_damageCounter += 1400.0f);
    return ::ProjectZ::InGame::Things::Values_HitCollision::RepellingParticle;
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEye::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    return true;
}

// ---- ObjDungeonPillar.cs
auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonPillar::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonPillar* {
    this->_sprites = ::System::Array<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite*>::New(5);
    this->_spriteIds = ::System::Array<::System::String*>::Of({__S(1365), __S(1366), __S(1366), __S(1366), __S(1367)});
    this->_pillarIndex = 5;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1365));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonPillar::__ctor_Map_i_i_s(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* saveKey) -> ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonPillar* {
    this->_sprites = ::System::Array<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite*>::New(5);
    this->_spriteIds = ::System::Array<::System::String*>::Of({__S(1365), __S(1366), __S(1366), __S(1366), __S(1367)});
    this->_pillarIndex = 5;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->_saveKey = saveKey);
    if ((!::System::String::IsNullOrEmpty(this->_saveKey)))
    {
        ::System::String* strKeyState = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(this->_saveKey);
        if ((!::System::String::op_Equality(strKeyState, static_cast<::System::String*>(nullptr)) && ::System::String::op_Equality(strKeyState, __S(73))))
        {
            (this->IsDead = true);
            return this;
        }
    }
    {
        int32_t i = 0;
        for (; (i < 5); (i++))
        {
            (this->_sprites->at(i) = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_s_CPosition_Vector2(this->_spriteIds->at(i), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>((posY - (i * 16))), 0.0f), ::Microsoft::Xna::Framework::Vector2::get_Zero()));
        }
    }
    (this->_basePosition = ::Microsoft::Xna::Framework::Vector2(static_cast<float>(posX), static_cast<float>(posY)));
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 14)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -78, 16, 80));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateIdle = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateShaking = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t1->Init = ([&]() { auto __t2 = this; return ::System::Delegate<void()>::Method((intptr_t)1381, __t2, [__t2]() -> void { __t2->InitShake(); }); }())); return __t1; }());
    stateShaking->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(1300, static_cast<::System::Delegate<void(double)>*>(nullptr), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(694), false);
            return;
        }), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateFalling = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t3 = this; return ::System::Delegate<void()>::Method((intptr_t)1382, __t3, [__t3]() -> void { __t3->UpdateFalling(); }); }()));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->States->Add(__S(96), stateIdle);
    this->_aiComponent->States->Add(__S(711), stateShaking);
    this->_aiComponent->States->Add(__S(694), stateFalling);
    this->_aiComponent->ChangeState(__S(96), false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* collisionBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_f_f_f_f_f_f(static_cast<float>((posX + 1)), static_cast<float>((posY + 4)), 0.0f, 14.0f, 12.0f, 16.0f);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hitBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_f_f_f_f_f_f(static_cast<float>(posX), static_cast<float>((posY - 10)), 0.0f, 16.0f, 26.0f, 16.0f);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hitBox, ([&]() { auto __t4 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)1383, __t4, [__t4](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t4->OnHit(__a0, __a1, __a2, __a3, __a4); }); }()))));
    ([&]() { auto __t5 = ::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index; auto __t6 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_collisionComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BoxCollisionComponent>())->__ctor(collisionBox, ::ProjectZ::InGame::Things::Values_CollisionTypes::Normal))); this->AddComponent(__t5, __t6); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent>())->__ctor_DrawTemplate_i_CPosition(([&]() { auto __t7 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)1384, __t7, [__t7](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t7->Draw(__a0); }); }()), ::ProjectZ::InGame::Things::Values::LayerPlayer, this->EntityPosition)));
    this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonPillar::InitShake() -> void {
    if (::ProjectZ::InGame::Things::GameSettings::ScreenShake)
    {
        ::ProjectZ::Game1::GameManager->ShakeScreen(3800, 3.0f, 2.0f, 5.0f, 2.5f, 1, 1);
    }
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1006), true, 1.0f, 0.0f, false, 0.0f);
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1368), true, 1.0f, 0.0f, false, 0.0f);
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonPillar::UpdateFalling() -> void {
    (this->_fallCount += ::ProjectZ::Game1::DeltaTime);
    (this->_particleCounter += ::ProjectZ::Game1::DeltaTime);
    (this->_stoneCounter -= ::ProjectZ::Game1::DeltaTime);
    if ((this->_fallCount > 500.0f))
    {
        (this->_fallCount -= 500.0f);
        (this->_pillarIndex--);
        if ((this->_pillarIndex <= 0))
        {
            ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_saveKey, __S(73));
            this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
        }
    }
    if ((this->_stoneCounter < 0.0f))
    {
        (this->_stoneCounter = 850.0f);
        int32_t stonePosX = ((static_cast<int32_t>((this->_basePosition).X) + ::ProjectZ::Game1::RandomNumber->Next(0, 48)) - 24);
        int32_t stonePosY = ((static_cast<int32_t>((this->_basePosition).Y) + ::ProjectZ::Game1::RandomNumber->Next(0, 48)) - 24);
        this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSmallStone>())->__ctor(this->Map, stonePosX, stonePosY, 64, ::Microsoft::Xna::Framework::Vector3(0.0f, 0.0f, 0.0f), true, 0)));
    }
    if ((this->_particleCounter > 100.0f))
    {
        (this->_particleCounter -= 100.0f);
        int32_t positionX = ((static_cast<int32_t>((this->_basePosition).X) + ::ProjectZ::Game1::RandomNumber->Next(0, 28)) - 14);
        int32_t positionY = ((static_cast<int32_t>((this->_basePosition).Y) + ::ProjectZ::Game1::RandomNumber->Next(0, 8)) - 2);
        this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_s_s_b(this->Map, positionX, positionY, ::ProjectZ::InGame::Things::Values::LayerTop, __S(688), __S(196), true)));
    }
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonPillar::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* originObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType type, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if (((originObject->GetType() == ::System::TypeOf<::ProjectZ::InGame::GameObjects::Dungeon::ObjBall>()) && ::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(96))))
    {
        this->_aiComponent->ChangeState(__S(711), false);
        return ::ProjectZ::InGame::Things::Values_HitCollision::Blocking;
    }
    return ::ProjectZ::InGame::Things::Values_HitCollision::None;
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonPillar::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    {
        int32_t i = 0;
        for (; (i < this->_pillarIndex); (i++))
        {
            this->_sprites->at(((5 - this->_pillarIndex) + i))->Position->Set_Vector2(::Microsoft::Xna::Framework::Vector2((this->_basePosition).X, ((this->_basePosition).Y - static_cast<float>((i * 16)))));
            this->_sprites->at(((5 - this->_pillarIndex) + i))->Draw(spriteBatch);
        }
    }
}

// ---- EnemyBombiteGreen.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBombiteGreen::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyBombiteGreen* {
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::BombiteGreen;
    this->_dropIndex = 10;
    this->_offsetY = 1;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1077));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBombiteGreen::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyBombiteGreen* {
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::BombiteGreen;
    this->_dropIndex = 10;
    this->_offsetY = 1;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->ResetPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -16, 16, 16));
    (this->CanReset = true);
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)532, __t1, [__t1]() -> void { __t1->Reset(); }); }()));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1078), false));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2(-7.0f, -16.0f));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -6, -12, 12, 11, 8); (__t2->MoveCollision = ([&]() { auto __t3 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)533, __t3, [__t3](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t3->OnMoveCollision(__a0); }); }())); (__t2->AbsorbPercentage = 0.9f); (__t2->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_i_i(posX, posY))); (__t2->CollisionTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(1048577)); (__t2->AvoidTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(130)); (__t2->IgnoreInsideCollision = false); (__t2->InsideCollisionEscape = 0.5f); (__t2->Bounciness = 0.25f); (__t2->Drag = 0.85f); return __t2; }()));
    (this->_fieldRect = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_i_i(posX, posY)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateIdle = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t5 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)534, __t4, [__t4]() -> void { __t4->UpdateIdle(); }); }())); (__t5->Init = ([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)535, __t6, [__t6]() -> void { __t6->InitIdle(); }); }())); return __t5; }());
    stateIdle->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(([&]() { auto __t7 = this; return ::System::Delegate<void()>::Method((intptr_t)536, __t7, [__t7]() -> void { __t7->ChangeDirection(); }); }()), 250, 500)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateFollow = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t8 = this; return ::System::Delegate<void()>::Method((intptr_t)537, __t8, [__t8]() -> void { __t8->UpdateFollow(); }); }()));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->States->Add(__S(96), stateIdle);
    this->_aiComponent->States->Add(__S(907), stateFollow);
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiFallState>())->__ctor(this->_aiComponent, this->_body, ([&]() { auto __t9 = this; return ::System::Delegate<void()>::Method((intptr_t)538, __t9, [__t9]() -> void { __t9->OnHoleAbsorb(); }); }()), static_cast<::System::Delegate<void()>*>(nullptr), 600);
    (this->_damageState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState* { auto __t10 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, this->_aiComponent, this->_sprite, this->_lives, this->_dropIndex, false, true, 396); (__t10->SpawnPowerups = false); return __t10; }()));
    (this->_aiStunnedState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiStunnedState* { auto __t11 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiStunnedState>())->__ctor(this->_body, this->_aiComponent, animationComponent, 3300, 900); (__t11->SilentStateChange = false); (__t11->OnStun = ([&]() { auto __t12 = this; return ::System::Delegate<void()>::Method((intptr_t)539, __t12, [__t12]() -> void { __t12->OnStun(); }); }())); (__t11->OnStunRelease = ([&]() { auto __t13 = this; return ::System::Delegate<void()>::Method((intptr_t)540, __t13, [__t13]() -> void { __t13->OnStunRelease(); }); }())); return __t11; }()));
    this->_aiComponent->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((this->_damageCooldown = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerSwitch>())->__ctor(250))));
    this->_aiComponent->ChangeState(__S(96), false);
    this->ChangeDirection();
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -3.0f, -8.0f, 0.0f, 6.0f, 6.0f, 4.0f, false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -6.0f, -12.0f, 0.0f, 12.0f, 12.0f, 8.0f, false);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    ([&]() { auto __t14 = ::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent::Index; auto __t15 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_carriableComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent* { auto __t19 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent>())->__ctor((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CRectangle>())->__ctor_CPosition_Rectangle_b(this->EntityPosition, ::Microsoft::Xna::Framework::Rectangle(-6, -12, 12, 12), false), ([&]() { auto __t16 = this; return ::System::Delegate<::Microsoft::Xna::Framework::Vector3()>::Method((intptr_t)541, __t16, [__t16]() -> ::Microsoft::Xna::Framework::Vector3 { return __t16->CarryInit(); }); }()), ([&]() { auto __t17 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector3)>::Method((intptr_t)542, __t17, [__t17](::Microsoft::Xna::Framework::Vector3 __a0) -> bool { return __t17->CarryUpdate(__a0); }); }()), ([&]() { auto __t18 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Vector2)>::Method((intptr_t)543, __t18, [__t18](::Microsoft::Xna::Framework::Vector2 __a0) -> void { __t18->CarryThrow(__a0); }); }())); (__t19->IsInstant = true); (__t19->StartGrabbing = ([&]() { auto __t20 = this; return ::System::Delegate<void()>::Method((intptr_t)544, __t20, [__t20]() -> void { __t20->StartGrabbing(); }); }())); (__t19->IsActive = false); return __t19; }()))); this->AddComponent(__t14, __t15); }());
    ([&]() { auto __t21 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t22 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageBox, ::ProjectZ::InGame::Things::HitType::Enemy, 4))); this->AddComponent(__t21, __t22); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, this->_sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    ([&]() { auto __t23 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index; auto __t24 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowCSpriteComponent* { auto __t25 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowCSpriteComponent>())->__ctor(this->_sprite); (__t25->Height = ::System::Nullable<float>((float)(1.0f))); (__t25->Rotation = ::System::Nullable<float>((float)(0.1f))); return __t25; }())); this->AddComponent(__t23, __t24); }());
    ([&]() { auto __t26 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t27 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* { auto __t29 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableBox, ([&]() { auto __t28 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)545, __t28, [__t28](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t28->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())); (__t29->StunHookshot = true); (__t29->StunBoomerang = true); (__t29->BombMultiplier = true); return __t29; }()))); this->AddComponent(__t26, __t27); }());
    ([&]() { auto __t30 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t31 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_pushComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(hittableBox, ([&]() { auto __t32 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)546, __t32, [__t32](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t32->OnPush(__a0, __a1); }); }())))); this->AddComponent(__t30, __t31); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t33 = this; return ::System::Delegate<void()>::Method((intptr_t)547, __t33, [__t33]() -> void { __t33->Update(); }); }()))));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBombiteGreen::Reset() -> void {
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
    (this->_animator->SpeedMultiplier = 1.0f);
    (this->_isThrown = false);
    this->_aiStunnedState->EndStun();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBombiteGreen::OnStun() -> void {
    (this->_carriableComponent->IsActive = true);
    (this->_damageField->IsActive = false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBombiteGreen::OnStunRelease() -> void {
    (this->_carriableComponent->IsActive = false);
    (this->_damageField->IsActive = true);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBombiteGreen::Update() -> void {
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

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBombiteGreen::StartGrabbing() -> void {
    if (this->_isThrown)
    {
        (::ProjectZ::InGame::Map::MapManager::ObjLink->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBombiteGreen::CarryInit() -> ::Microsoft::Xna::Framework::Vector3 {
    (this->_body->IsActive = false);
    (this->_body->BodyBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, -4.0f, static_cast<float>((-8 + this->_offsetY)), 8.0f, 8.0f, 12.0f));
    return ::Microsoft::Xna::Framework::Vector3(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() - static_cast<float>(this->_offsetY)), this->EntityPosition->Z);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBombiteGreen::CarryUpdate(::Microsoft::Xna::Framework::Vector3 newPosition) -> bool {
    this->_aiStunnedState->ResetStun();
    this->EntityPosition->set_X((newPosition).X);
    this->EntityPosition->set_Y(((newPosition).Y - static_cast<float>(this->_offsetY)));
    (this->EntityPosition->Z = (newPosition).Z);
    this->EntityPosition->NotifyListeners();
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBombiteGreen::CarryThrow(::Microsoft::Xna::Framework::Vector2 velocity) -> void {
    (this->_isThrown = true);
    (this->_carriableComponent->Thrown = true);
    (this->_body->IsGrounded = false);
    (this->_body->IsActive = true);
    (this->_body->Velocity = (::Microsoft::Xna::Framework::Vector3((velocity).X, (velocity).Y, 0.0f) * 2.0f));
    (this->_body->Level = ::ProjectZ::InGame::Map::MapStates::GetLevel(::ProjectZ::InGame::Map::MapManager::ObjLink->get_Body()->CurrentFieldState));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBombiteGreen::TryReleaseStun() -> void {
    if ((!this->_aiStunnedState->Active))
    {
        (this->_damageField->IsActive = true);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBombiteGreen::InitIdle() -> void {
    this->_animator->Play_s(__S(96));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBombiteGreen::UpdateIdle() -> void {
    if ((this->_follow && (!this->_damageState->IsInDamageState())))
    {
        this->_aiComponent->ChangeState(__S(907), false);
        (this->_damageField->IsActive = false);
    }
    this->TryReleaseStun();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBombiteGreen::UpdateFollow() -> void {
    if (((!this->_startedAnimation) && ((this->_body->Velocity).Length() < 0.1f)))
    {
        (this->_startedAnimation = true);
        this->_animator->Play_s(__S(1079));
    }
    if (this->_startedAnimation)
    {
        if ((!this->_animator->IsPlaying))
        {
            this->Explode();
        }
        else
        {
            if ((this->_animator->get_CurrentFrameIndex() > 2))
            {
                (this->_sprite->SpriteShader = ((::System::fmod_(::ProjectZ::Game1::TotalGameTime, 132.0) < 66.0) ? ::ProjectZ::InGame::Graphics::Resources::DamageSpriteShader0 : static_cast<::ProjectZ::InGame::Graphics::SpriteShader*>(nullptr)));
            }
        }
        ::Microsoft::Xna::Framework::Vector2 direction = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - this->EntityPosition->get_Position());
        float distance = (direction).Length();
        if ((direction != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
        {
            (direction).Normalize();
        }
        if ((distance > 20.0f))
        {
            (this->_body->VelocityTarget = direction);
        }
        else
        {
            (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
        }
    }
    this->TryReleaseStun();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBombiteGreen::ChangeDirection() -> void {
    (this->_direction = ::ProjectZ::Game1::RandomNumber->Next(0, 4));
    (this->_body->VelocityTarget = (::ProjectZ::InGame::GameObjects::Base::AnimationHelper::DirectionOffset->at(this->_direction) * 0.5f));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBombiteGreen::Explode() -> void {
    ::ProjectZ::InGame::GameObjects::Things::ObjBomb* objExplosion = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjBomb>())->__ctor(this->Map, this->EntityPosition->get_X(), this->EntityPosition->get_Y(), false, false, 1500, 1.75f);
    objExplosion->Explode();
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(objExplosion));
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Enemies::EnemyBombiteRespawner>())->__ctor(this->Map, (static_cast<int32_t>(this->ResetPosition->get_X()) - 8), (static_cast<int32_t>(this->ResetPosition->get_Y()) - 16), this->_fieldRect, true)));
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBombiteGreen::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    if ((type == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact))
    {
        (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3(((direction).X * 2.5f), ((direction).Y * 2.5f), (this->_body->Velocity).Z));
        this->_aiComponent->ChangeState(__S(907), false);
        (this->_damageField->IsActive = false);
    }
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBombiteGreen::OnHoleAbsorb() -> void {
    (this->_animator->SpeedMultiplier = 3.0f);
    this->_animator->Play_s(__S(96));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBombiteGreen::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if (this->_damageState->IsInDamageState())
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    if ((hitType == ::ProjectZ::InGame::Things::HitType::ThrownObject))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::Blocking;
    }
    if ((((hitType & ::ProjectZ::InGame::Things::HitType::Bomb) != static_cast<::ProjectZ::InGame::Things::HitType>(0)) && (!(dynamic_cast<::ProjectZ::InGame::GameObjects::Enemies::EnemyBombite*>(gameObject) != nullptr))))
    {
        return this->_damageState->OnHit(gameObject, direction, hitType, damage, pieceOfPower);
    }
    if (((((hitType == ::ProjectZ::InGame::Things::HitType::SwordShot) || (hitType == ::ProjectZ::InGame::Things::HitType::Bow)) || (hitType == ::ProjectZ::InGame::Things::HitType::MagicPowder)) || (hitType == ::ProjectZ::InGame::Things::HitType::MagicRod)))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::Blocking;
    }
    if (((hitType == ::ProjectZ::InGame::Things::HitType::Hookshot) || (hitType == ::ProjectZ::InGame::Things::HitType::Boomerang)))
    {
        return this->_damageState->OnHit(gameObject, direction, hitType, damage, pieceOfPower);
    }
    if (pieceOfPower)
    {
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(684), true, 1.0f, 0.0f, false, 0.0f);
    }
    else
    {
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(682), true, 1.0f, 0.0f, false, 0.0f);
    }
    if (pieceOfPower)
    {
        this->_damageState->HitKnockBack(gameObject, direction, hitType, pieceOfPower, false);
    }
    else
    {
        ((this->_body->Velocity).X += ((direction).X * 5.0f));
        ((this->_body->Velocity).Y += ((direction).Y * 5.0f));
        this->_damageState->SetDamageState(false);
    }
    if ((!this->_aiStunnedState->IsStunned()))
    {
        (this->_follow = true);
    }
    return ::ProjectZ::InGame::Things::Values_HitCollision::Enemy;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBombiteGreen::OnMoveCollision(::ProjectZ::InGame::Things::Values_BodyCollision direction) -> void {
    if ((this->_isThrown && ((direction & ::ProjectZ::InGame::Things::Values_BodyCollision::Floor) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0))))
    {
        (this->_isThrown = false);
        (this->_carriableComponent->Thrown = false);
        this->_aiStunnedState->ResetBodyState();
    }
}

// ---- EnemyHardhatBeetleRespawner.cs
auto ::ProjectZ::InGame::GameObjects::Things::EnemyHardhatBeetleRespawner::__ctor(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::ProjectZ::Base::RectangleF field) -> ::ProjectZ::InGame::GameObjects::Things::EnemyHardhatBeetleRespawner* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(0, 0, 16, 16));
    (this->_field = field);
    (this->_objectField = this->Map->GetField_Vector2(::Microsoft::Xna::Framework::Vector2(static_cast<float>((posX + 8)), static_cast<float>((posY + 8)))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1408, __t1, [__t1]() -> void { __t1->Update(); }); }()))));
    this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::EnemyHardhatBeetleRespawner::Update() -> void {
    if (::ProjectZ::InGame::Map::Camera::get_ClassicMode())
    {
        if (::ProjectZ::InGame::Map::MapManager::ObjLink->FieldTransition(this->_objectField))
        {
            this->SpawnBeetle();
        }
    }
    else
    {
        if ((!(this->_field).Contains_Vector2(::ProjectZ::InGame::Map::MapManager::ObjLink->get_CenterPosition())))
        {
            this->SpawnBeetle();
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::EnemyHardhatBeetleRespawner::SpawnBeetle() -> void {
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    if ((!::ProjectZ::InGame::Map::Camera::get_ClassicMode()))
    {
        ::ProjectZ::InGame::GameObjects::Effects::ObjAnimator* explosionAnimation = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_s_s_b(this->Map, static_cast<int32_t>(this->EntityPosition->get_X()), static_cast<int32_t>(this->EntityPosition->get_Y()), ::ProjectZ::InGame::Things::Values::LayerTop, __S(688), __S(196), true);
        this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(explosionAnimation));
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1080), true, 1.0f, 0.0f, false, 0.0f);
    }
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Enemies::EnemyHardhatBeetle>())->__ctor_Map_i_i(this->Map, static_cast<int32_t>(this->EntityPosition->get_X()), static_cast<int32_t>(this->EntityPosition->get_Y()))));
}

// ---- EnemyKeese.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyKeese::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyKeese* {
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::Keese;
    this->_dropIndex = 2;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1198));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyKeese::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyKeese* {
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::Keese;
    this->_dropIndex = 2;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->_turnSpeed = (static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(20, 30)) / 1000.0f));
    (this->_flyState = (1.5707964f * static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(0, 4))));
    (this->_dir = ((::ProjectZ::Game1::RandomNumber->Next(0, 2) * 2) - 1));
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 24)), 0.0f));
    (this->ResetPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 24)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -24, 16, 24));
    (this->CanReset = true);
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)840, __t1, [__t1]() -> void { __t1->Reset(); }); }()));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1199), false));
    this->_animator->Play_s(__S(96));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition);
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animatorComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, sprite, ::Microsoft::Xna::Framework::Vector2(-8.0f, -21.0f));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -6, -20, 12, 8, 8); (__t2->IgnoresZ = false); (__t2->IgnoreHoles = true); (__t2->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_i_i(posX, posY))); (__t2->CollisionTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(1048704)); (__t2->AvoidTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(1048704)); (__t2->MoveCollision = ([&]() { auto __t3 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)841, __t3, [__t3](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t3->OnCollision(__a0); }); }())); return __t2; }()));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateIdle = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)842, __t4, [__t4]() -> void { __t4->UpdateIdle(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateCooldown = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateCooldown->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)843, __t5, [__t5]() -> void { __t5->StartIdle(); }); }()), 1000, 2000)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateFlying = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)844, __t6, [__t6]() -> void { __t6->UpdateFlying(); }); }()));
    stateFlying->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(([&]() { auto __t7 = this; return ::System::Delegate<void()>::Method((intptr_t)845, __t7, [__t7]() -> void { __t7->StartCooldown(); }); }()), 1000, 2000)));
    this->_aiComponent->States->Add(__S(96), stateIdle);
    this->_aiComponent->States->Add(__S(1063), stateCooldown);
    this->_aiComponent->States->Add(__S(885), stateFlying);
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiFallState>())->__ctor(this->_aiComponent, this->_body, static_cast<::System::Delegate<void()>*>(nullptr), static_cast<::System::Delegate<void()>*>(nullptr), 0);
    (this->_damageState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState* { auto __t8 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, this->_aiComponent, sprite, this->_lives, this->_dropIndex, true, true, 396); (__t8->OnBurn = ([&]() { auto __t9 = this; return ::System::Delegate<void()>::Method((intptr_t)846, __t9, [__t9]() -> void { __t9->OnBurn(); }); }())); return __t8; }()));
    this->_aiComponent->ChangeState(__S(1063), false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -3.0f, -18.0f, 2.0f, 6.0f, 4.0f, 4.0f, false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* pushableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -4.0f, -18.0f, 0.0f, 8.0f, 6.0f, 4.0f, false);
    ([&]() { auto __t10 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t11 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageBox, ::ProjectZ::InGame::Things::HitType::Enemy, 2))); this->AddComponent(__t10, __t11); }());
    ([&]() { auto __t12 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t13 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* { auto __t15 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(this->_body->BodyBox, ([&]() { auto __t14 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)847, __t14, [__t14](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t14->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())); (__t15->BoomerangMultiplier = true); return __t15; }()))); this->AddComponent(__t12, __t13); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animatorComponent));
    ([&]() { auto __t16 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t17 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_pushComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(pushableBox, ([&]() { auto __t18 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)848, __t18, [__t18](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t18->OnPush(__a0, __a1); }); }())))); this->AddComponent(__t16, __t17); }());
    ([&]() { auto __t19 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index; auto __t20 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent* { auto __t21 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer); (__t21->WaterOutline = false); return __t21; }())); this->AddComponent(__t19, __t20); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowCSpriteComponent>())->__ctor(sprite)));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyKeese::Reset() -> void {
    (this->_body->IgnoreHoles = true);
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_damageField->IsActive = true);
    (this->_hitComponent->IsActive = true);
    (this->_pushComponent->IsActive = true);
    this->_aiComponent->ChangeState(__S(1063), false);
    this->_aiComponent->ChangeState(__S(1063), false);
    this->_animator->Play_s(__S(96));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyKeese::OnBurn() -> void {
    (this->_body->IgnoreHoles = false);
    this->_animator->Pause();
    (this->_damageField->IsActive = false);
    (this->_hitComponent->IsActive = false);
    (this->_pushComponent->IsActive = false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyKeese::StartIdle() -> void {
    this->_aiComponent->ChangeState(__S(96), false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyKeese::UpdateIdle() -> void {
    ::Microsoft::Xna::Framework::Vector2 distVec = (this->EntityPosition->get_Position() - ::Microsoft::Xna::Framework::Vector2(::ProjectZ::InGame::Map::MapManager::ObjLink->get_PosX(), (::ProjectZ::InGame::Map::MapManager::ObjLink->get_PosY() + 16.0f)));
    if (((distVec).Length() < 60.0f))
    {
        this->StartFlying();
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyKeese::StartFlying() -> void {
    this->_aiComponent->ChangeState(__S(885), false);
    (this->_dir = ((::ProjectZ::Game1::RandomNumber->Next(0, 2) * 2) - 1));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyKeese::UpdateFlying() -> void {
    this->_animator->Play_s(__S(1086));
    (this->_flyState += ((static_cast<float>(this->_dir) * this->_turnSpeed) * ::ProjectZ::Game1::TimeMultiplier));
    ::Microsoft::Xna::Framework::Vector2 vecDirection = ::Microsoft::Xna::Framework::Vector2(static_cast<float>(::System::Math::Sin(static_cast<double>(this->_flyState))), static_cast<float>(::System::Math::Cos(static_cast<double>(this->_flyState))));
    (this->_body->VelocityTarget = (vecDirection * 0.75f));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyKeese::StartCooldown() -> void {
    this->_aiComponent->ChangeState(__S(1063), false);
    this->_animator->Play_s(__S(96));
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyKeese::OnCollision(::ProjectZ::InGame::Things::Values_BodyCollision direction) -> void {
    (this->_flyState += 3.1415927f);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyKeese::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    if ((type == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact))
    {
        ((this->_body->Velocity).X = ((direction).X * 2.5f));
        ((this->_body->Velocity).Y = ((direction).Y * 2.5f));
    }
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyKeese::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    ::ProjectZ::InGame::Things::Values_HitCollision hit = this->_damageState->OnHit(gameObject, direction, hitType, damage, pieceOfPower);
    if ((this->_damageState->CurrentLives <= 0))
    {
        (this->_damageField->IsActive = false);
        (this->_hitComponent->IsActive = false);
        (this->_pushComponent->IsActive = false);
    }
    return hit;
}

// ---- EnemyOctorokShot.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyOctorokShot::__ctor(::ProjectZ::InGame::Map::Map* map, float posX, float posY, ::Microsoft::Xna::Framework::Vector2 velocity, int32_t direction) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyOctorokShot* {
    this->_lifeCounter = 950.0f;
    this->_despawnPercentage = 1.0f;
    this->_despawnTime = 750;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->ShieldDeflect = true);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(posX, posY, 2.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-5, -12, 10, 12));
    (this->CanReset = true);
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)979, __t1, [__t1]() -> void { __t1->Reset(); }); }()));
    ::ProjectZ::Base::Box box = ::ProjectZ::Base::Box::Empty;
    if (this->Map->Objects->Collision_Box_Box_CollisionTypes_i_i_BoxR(::ProjectZ::Base::Box((this->EntityPosition->get_X() - 4.0f), (this->EntityPosition->get_Y() - 8.0f), 0.0f, 8.0f, 8.0f, 8.0f), ::ProjectZ::Base::Box::Empty, ::ProjectZ::InGame::Things::Values_CollisionTypes::Normal, 0, 0, box))
    {
        (this->IsDead = true);
        return this;
    }
    ::ProjectZ::InGame::GameObjects::Base::Animator* animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1240), false);
    animator->Play_s(__S(96));
    (this->_drawComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(animator, this->_drawComponent, ::Microsoft::Xna::Framework::Vector2(-5.0f, -10.0f));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -4, -8, 8, 8, 8); (__t2->CollisionTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(1048577)); (__t2->MoveCollision = ([&]() { auto __t3 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)980, __t3, [__t3](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t3->OnCollision(__a0); }); }())); (__t2->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_f_f(posX, posY))); (__t2->VelocityTarget = velocity); (__t2->Bounciness = 0.35f); (__t2->Drag = 0.75f); (__t2->IgnoreHeight = true); (__t2->IgnoresZ = true); (__t2->IgnoreInsideCollision = false); return __t2; }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateIdle = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)981, __t4, [__t4]() -> void { __t4->UpdateIdle(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateDespawn = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t5 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t5->Init = ([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)982, __t6, [__t6]() -> void { __t6->InitDespawn(); }); }())); return __t5; }());
    stateDespawn->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(this->_despawnTime, ([&]() { auto __t7 = this; return ::System::Delegate<void(double)>::Method((intptr_t)983, __t7, [__t7](double __a0) -> void { __t7->Despawn(__a0); }); }()), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->Despawn(0.0);
            return;
        }), true)));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->States->Add(__S(96), stateIdle);
    this->_aiComponent->States->Add(__S(758), stateDespawn);
    this->_aiComponent->ChangeState(__S(96), false);
    (this->_direction = direction);
    (this->_damageCollider = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -5.0f, -10.0f, 0.0f, 10.0f, 10.0f, 4.0f, false));
    ([&]() { auto __t8 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t9 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent* { auto __t10 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(this->_damageCollider, ::ProjectZ::InGame::Things::HitType::Projectile, 2); (__t10->OnDamage = ([&]() { auto __t11 = this; return ::System::Delegate<bool()>::Method((intptr_t)984, __t11, [__t11]() -> bool { return __t11->OnDamage(); }); }())); (__t10->Direction = this->_direction); return __t10; }()))); this->AddComponent(__t8, __t9); }());
    ([&]() { auto __t12 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t13 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(this->_body->BodyBox, ([&]() { auto __t14 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)985, __t14, [__t14](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t14->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())))); this->AddComponent(__t12, __t13); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    ([&]() { auto __t15 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t16 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_pushableComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent* { auto __t18 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(this->_body->BodyBox, ([&]() { auto __t17 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)986, __t17, [__t17](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t17->OnPush(__a0, __a1); }); }())); (__t18->RepelMultiplier = 0.2f); return __t18; }()))); this->AddComponent(__t15, __t16); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, this->_drawComponent, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    ([&]() { auto __t19 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index; auto __t20 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_shadowBody = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::ShadowBodyDrawComponent>())->__ctor(this->EntityPosition))); this->AddComponent(__t19, __t20); }());
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow>())->__ctor_Map_GameObject_i_s(map, static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(1162));
    this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyOctorokShot::Reset() -> void {
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyOctorokShot::InitDespawn() -> void {
    (this->_pushableComponent->IsActive = false);
    (this->_body->IgnoresZ = false);
    (this->_damageField->IsActive = false);
    if (this->_playSound)
    {
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(238), true, 1.0f, 0.0f, false, 0.0f);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyOctorokShot::UpdateIdle() -> void {
    (this->_lifeCounter -= ::ProjectZ::Game1::DeltaTime);
    if ((this->_lifeCounter < 0.0f))
    {
        (this->_body->IsGrounded = false);
        (this->_body->IgnoresZ = false);
        (this->_body->Gravity = -0.125f);
        (this->_body->Bounciness = 0.75f);
        (this->_body->Drag = 0.9f);
        (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3((this->_body->VelocityTarget).X, (this->_body->VelocityTarget).Y, 0.0f));
        (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
        this->_aiComponent->ChangeState(__S(758), false);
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

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyOctorokShot::Despawn(double time_) -> void {
    (this->_despawnPercentage = static_cast<float>((time_ / static_cast<double>((this->_despawnTime / 3)))));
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

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyOctorokShot::OnDamage() -> bool {
    bool damaged = this->_damageField->DamagePlayer();
    if (::ProjectZ::InGame::Map::MapManager::ObjLink->Reflected(this->_direction, ::System::Array<bool>::Of({(!damaged), (!this->_reflected)})))
    {
        this->Reflect();
    }
    else
    {
        this->_aiComponent->ChangeState(__S(758), false);
        (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3(((-(this->_body->VelocityTarget).X) * 0.25f), ((-(this->_body->VelocityTarget).Y) * 0.25f), 1.5f));
        (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    }
    return damaged;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyOctorokShot::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    if (!::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(758)))
    {
        this->_aiComponent->ChangeState(__S(758), false);
    }
    else
    {
        if (this->_repelledPlayer)
        {
            return false;
        }
        else
        {
            (this->_repelledPlayer = true);
            return this->_repelledPlayer;
        }
    }
    (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3(((direction).X * 0.25f), ((direction).Y * 0.25f), 1.5f));
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyOctorokShot::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    bool swordBlock = (::ProjectZ::InGame::Things::GameSettings::SwMissileBlock ? (((hitType & ::ProjectZ::InGame::Things::HitType::Sword) != static_cast<::ProjectZ::InGame::Things::HitType>(0)) && ((hitType & ::ProjectZ::InGame::Things::HitType::SwordHold) == static_cast<::ProjectZ::InGame::Things::HitType>(0))) : false);
    if ((!::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(758)) && swordBlock))
    {
        this->_aiComponent->ChangeState(__S(758), false);
    }
    else
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3((direction).X, (direction).Y, 1.5f));
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    return ::ProjectZ::InGame::Things::Values_HitCollision::None;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyOctorokShot::Reflect() -> void {
    (this->_reflected = true);
    (this->_hitComponent->IsActive = false);
    (this->_damageField->IsActive = false);
    ::Microsoft::Xna::Framework::Vector2 newVelocity = ((-this->_body->VelocityTarget) * 1.35f);
    (this->_lifeCounter = 950.0f);
    (this->_body->VelocityTarget = newVelocity);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyOctorokShot::OnCollision(::ProjectZ::InGame::Things::Values_BodyCollision direction) -> void {
    (this->_playSound = true);
    if ((direction == ::ProjectZ::InGame::Things::Values_BodyCollision::Floor))
    {
        return;
    }
    if (!::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(758)))
    {
        this->_aiComponent->ChangeState(__S(758), false);
    }
    (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3(((-(this->_body->VelocityTarget).X) * 0.25f), ((-(this->_body->VelocityTarget).Y) * 0.25f), 1.5f));
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
}

// ---- EnemySpinyBeetle.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemySpinyBeetle::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Enemies::EnemySpinyBeetle* {
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::SpinyBeetle;
    this->_dropIndex = 2;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1289));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemySpinyBeetle::__ctor_Map_i_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, int32_t type) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemySpinyBeetle* {
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::SpinyBeetle;
    this->_dropIndex = 2;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 7)), 0.0f));
    (this->ResetPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 7)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-6, -2, 12, 10));
    (this->CanReset = true);
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1178, __t1, [__t1]() -> void { __t1->Reset(); }); }()));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1290), false));
    this->_animator->Play_s(__S(96));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2(-8.0f, -4.0f));
    (this->_fieldRectangle = map->GetField_i_i(posX, posY));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -6, -2, 12, 10, 8); (__t2->MoveCollision = ([&]() { auto __t3 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)1179, __t3, [__t3](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t3->OnCollision(__a0); }); }())); (__t2->Drag = 0.8f); (__t2->CollisionTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(1048577)); (__t2->AvoidTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(130)); (__t2->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(this->_fieldRectangle)); return __t2; }()));
    (this->_type = type);
    if ((type == 0))
    {
        (this->_carriedObject = static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(([&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjBush* { auto __t4 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjBush>())->__ctor(map, posX, posY, static_cast<::System::String*>(nullptr), __S(1291), true, true, false, ::ProjectZ::InGame::Things::Values::LayerPlayer, static_cast<::System::String*>(nullptr)); (__t4->NoRespawn = true); (__t4->OnSpinyBeetle = true); (__t4->SpinyBeetle = this); return __t4; }())));
        (::System::cast<::ProjectZ::InGame::GameObjects::Things::ObjBush>(this->_carriedObject)->get_CollideComponent()->CollisionType = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(131073));
    }
    else
    {
        if ((type == 1))
        {
            (this->_carriedObject = static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(([&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjStone* { auto __t5 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjStone>())->__ctor(map, posX, posY, __S(1292), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), false, false, false); (__t5->NoRespawn = true); (__t5->OnSpinyBeetle = true); (__t5->SpinyBeetle = this); return __t5; }())));
            (::System::cast<::ProjectZ::InGame::GameObjects::Things::ObjStone>(this->_carriedObject)->get_CollideComponent()->CollisionType = ::ProjectZ::InGame::Things::Values_CollisionTypes::Normal);
        }
        else
        {
            (this->_carriedObject = static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(([&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjStone* { auto __t6 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjStone>())->__ctor(map, posX, posY, __S(1293), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), false, false, false); (__t6->NoRespawn = true); (__t6->OnSpinyBeetle = true); (__t6->SpinyBeetle = this); return __t6; }())));
            (::System::cast<::ProjectZ::InGame::GameObjects::Things::ObjStone>(this->_carriedObject)->get_CollideComponent()->CollisionType = ::ProjectZ::InGame::Things::Values_CollisionTypes::Normal);
        }
    }
    ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* body = ::System::cast<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>(this->_carriedObject->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index));
    if ((static_cast<::System::Object*>(body) != static_cast<::System::Object*>(nullptr)))
    {
        (body->IsActive = false);
    }
    (this->_carriableComponent = ::System::cast<::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent>(this->_carriedObject->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent::Index)));
    (this->_carriableComponent->Pull = ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2)>::New({static_cast<::System::Object*>(this)}, [=, this](::Microsoft::Xna::Framework::Vector2 e) -> bool
        {
            return this->CarriableObjectPickedUp();
        }));
    (this->_carriableComponent->IsInstant = true);
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateInit = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t7 = this; return ::System::Delegate<void()>::Method((intptr_t)1180, __t7, [__t7]() -> void { __t7->UpdateInit(); }); }()));
    stateInit->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(500, static_cast<::System::Delegate<void(double)>*>(nullptr), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(1294), false);
            return;
        }), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateHiding = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t8 = this; return ::System::Delegate<void()>::Method((intptr_t)1181, __t8, [__t8]() -> void { __t8->UpdateHiding(); }); }()));
    stateHiding->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((this->_hiddenTimer = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerTimer>())->__ctor(650))));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateMoving = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t9 = this; return ::System::Delegate<void()>::Method((intptr_t)1182, __t9, [__t9]() -> void { __t9->UpdateMoving(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateRunning = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateRunning->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(([&]() { auto __t10 = this; return ::System::Delegate<void()>::Method((intptr_t)1183, __t10, [__t10]() -> void { __t10->ChangeDirection(); }); }()), 500, 650)));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->States->Add(__S(755), stateInit);
    this->_aiComponent->States->Add(__S(1294), stateHiding);
    this->_aiComponent->States->Add(__S(709), stateMoving);
    this->_aiComponent->States->Add(__S(957), stateRunning);
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiFallState>())->__ctor(this->_aiComponent, this->_body, ([&]() { auto __t11 = this; return ::System::Delegate<void()>::Method((intptr_t)1184, __t11, [__t11]() -> void { __t11->OnHoleAbsorb(); }); }()), static_cast<::System::Delegate<void()>*>(nullptr), 600);
    (this->_aiDamageState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState* { auto __t12 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, this->_aiComponent, this->_sprite, this->_lives, this->_dropIndex, true, true, 396); (__t12->OnDeath = ([&]() { auto __t13 = this; return ::System::Delegate<void(bool)>::Method((intptr_t)1185, __t13, [__t13](bool __a0) -> void { __t13->OnDeath(__a0); }); }())); (__t12->OnBurn = ([&]() { auto __t14 = this; return ::System::Delegate<void()>::Method((intptr_t)1186, __t14, [__t14]() -> void { __t14->OnBurn(); }); }())); (__t12->HitMultiplierX = 0.0f); (__t12->HitMultiplierY = 0.0f); return __t12; }()));
    this->_aiComponent->ChangeState(__S(709), false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageCollider = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -5.0f, -2.0f, 0.0f, 10.0f, 10.0f, 4.0f, false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableRectangle = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, -5.0f, -2.0f, 10.0f, 10.0f, 8.0f);
    ([&]() { auto __t15 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t16 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageCollider, ::ProjectZ::InGame::Things::HitType::Enemy, 2))); this->AddComponent(__t15, __t16); }());
    ([&]() { auto __t17 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t18 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* { auto __t20 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableRectangle, ([&]() { auto __t19 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)1187, __t19, [__t19](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t19->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())); (__t20->BoomerangMultiplier = true); return __t20; }()))); this->AddComponent(__t17, __t18); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    ([&]() { auto __t21 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t22 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_pushComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent* { auto __t24 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(this->_body->BodyBox, ([&]() { auto __t23 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)1188, __t23, [__t23](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t23->OnPush(__a0, __a1); }); }())); (__t24->RepelMultiplier = 2.25f); return __t24; }()))); this->AddComponent(__t21, __t22); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, this->_sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowCSpriteComponent>())->__ctor(this->_sprite)));
    this->EntityPosition->AddPositionListener(::System::TypeOf<::ProjectZ::InGame::GameObjects::Enemies::EnemySpinyBeetle>(), ([&]() { auto __t25 = this; return ::System::Delegate<void(::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition*)>::Method((intptr_t)1189, __t25, [__t25](::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition* __a0) -> void { __t25->UpdateObjPosition(__a0); }); }()));
    map->Objects->SpawnObject_GameObject(this->_carriedObject);
    this->UpdateObjPosition(this->EntityPosition);
    this->ToHide();
    this->_aiComponent->ChangeState(__S(755), false);
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemySpinyBeetle::Reset() -> void {
    (this->_aiDamageState->HitMultiplierX = 0.0f);
    (this->_aiDamageState->HitMultiplierY = 0.0f);
    if ((!this->_objectDestroyed))
    {
        this->Map->Objects->DeleteObjects->Add(this->_carriedObject);
    }
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Enemies::EnemySpinyBeetle>())->__ctor_Map_i_i_i(this->Map, (static_cast<int32_t>(this->ResetPosition->get_X()) - 8), (static_cast<int32_t>(this->ResetPosition->get_Y()) - 7), this->_type)));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemySpinyBeetle::CarriableObjectPickedUp() -> bool {
    (this->_objectDestroyed = true);
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemySpinyBeetle::UpdateObjPosition(::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition* newPosition) -> void {
    if ((!::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(1294)) && !::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(709))))
    {
        return;
    }
    int32_t offset = (::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(1294)) ? 0 : 4);
    int32_t offsetY = ((this->_type == 0) ? 1 : 6);
    this->_carriedObject->EntityPosition->Set_CPosition((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(newPosition->get_X(), (newPosition->get_Y() + static_cast<float>(offsetY)), (newPosition->Z + static_cast<float>(offset))));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemySpinyBeetle::PlayerDirection() -> int32_t {
    ::Microsoft::Xna::Framework::Vector2 distance = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - (this->EntityPosition->get_Position() + ::Microsoft::Xna::Framework::Vector2(0.0f, 9.0f)));
    if ((this->_fieldRectangle).Contains(::ProjectZ::InGame::Map::MapManager::ObjLink->get_CenterPosition()))
    {
        float axisTolerance = 8.0f;
        float detectionRange = 160.0f;
        if (((::System::Math::Abs((distance).Y) < 8.0f) && ((distance).Length() < 160.0f)))
        {
            return ((::System::Math::Sign((distance).X) < 0) ? 0 : 2);
        }
        if ((((::System::Math::Abs((distance).X) < 8.0f) && ((distance).Y > 0.0f)) && ((distance).Y < 160.0f)))
        {
            return 3;
        }
    }
    return -1;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemySpinyBeetle::ToHide() -> void {
    if ((this->_carriedObject->IsDead || this->_objectDestroyed))
    {
        return;
    }
    if ((!::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(709)) || ((this->PlayerDirection() >= 0) && (this->_body->LastVelocityCollision == static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)))))
    {
        return;
    }
    (this->_damageField->IsActive = false);
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_sprite->IsVisible = false);
    this->_aiComponent->ChangeState(__S(1294), false);
    this->UpdateObjPosition(this->EntityPosition);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemySpinyBeetle::CheckCarrier() -> void {
    if (this->_pendingObjectDestroyed)
    {
        (this->_objectDestroyed = true);
    }
    if ((this->_carriedObject->IsDead || this->_objectDestroyed))
    {
        (this->_aiDamageState->HitMultiplierX = 5.0f);
        (this->_aiDamageState->HitMultiplierY = 5.0f);
        this->ToRunning();
        (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemySpinyBeetle::UpdateInit() -> void {
    this->CheckCarrier();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemySpinyBeetle::UpdateMoving() -> void {
    (this->moveTimer += ::ProjectZ::Game1::DeltaTime);
    if ((this->moveTimer > 750.0f))
    {
        (this->moveTimer = 0.0f);
        this->_hiddenTimer->Reset();
        (this->_damageField->IsActive = false);
        (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
        (this->_sprite->IsVisible = false);
        this->_aiComponent->ChangeState(__S(1294), false);
        this->UpdateObjPosition(this->EntityPosition);
    }
    this->CheckCarrier();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemySpinyBeetle::UpdateHiding() -> void {
    int32_t playerDirection = this->PlayerDirection();
    if (((playerDirection >= 0) && this->_hiddenTimer->State))
    {
        this->ToWalk();
        (this->_body->VelocityTarget = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::DirectionOffset->at(playerDirection));
        (this->moveTimer = 0.0f);
    }
    this->CheckCarrier();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemySpinyBeetle::Show() -> void {
    (this->_sprite->IsVisible = true);
    (this->_damageField->IsActive = true);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemySpinyBeetle::ToWalk() -> void {
    this->Show();
    this->UpdateObjPosition(this->EntityPosition);
    this->_aiComponent->ChangeState(__S(709), false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemySpinyBeetle::ToRunning() -> void {
    this->Show();
    this->ChangeDirection();
    this->_aiComponent->ChangeState(__S(957), false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemySpinyBeetle::ChangeDirection() -> void {
    int32_t randomDir = ::ProjectZ::Game1::RandomNumber->Next(0, 100);
    float directionRadius = static_cast<float>((6.283185307179586 * static_cast<double>((static_cast<float>(randomDir) / 100.0f))));
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2(static_cast<float>(::System::Math::Cos(static_cast<double>(directionRadius))), static_cast<float>(::System::Math::Sin(static_cast<double>(directionRadius)))));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemySpinyBeetle::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    if (((type == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact) && this->_objectDestroyed))
    {
        (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3(((direction).X * 2.5f), ((direction).Y * 2.5f), (this->_body->Velocity).Z));
    }
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemySpinyBeetle::OnCollision(::ProjectZ::InGame::Things::Values_BodyCollision direction) -> void {
    if (((direction & static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(96)) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)))
    {
        this->ToHide();
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemySpinyBeetle::OnBurn() -> void {
    this->_animator->Pause();
    (this->_damageField->IsActive = false);
    (this->_hitComponent->IsActive = false);
    (this->_pushComponent->IsActive = false);
    if (((!this->_objectDestroyed) && (this->_type == 0)))
    {
        (::System::cast<::ProjectZ::InGame::GameObjects::Things::ObjBush>(this->_carriedObject)->get_HitComponent()->IsActive = false);
        (::System::cast<::ProjectZ::InGame::GameObjects::Things::ObjBush>(this->_carriedObject)->get_CarryComponent()->IsActive = false);
        (::System::cast<::ProjectZ::InGame::GameObjects::Things::ObjBush>(this->_carriedObject)->get_CollideComponent()->IsActive = false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemySpinyBeetle::OnHoleAbsorb() -> void {
    if (((!this->IsDead) && (this->_aiDamageState->CurrentLives > 0)))
    {
        this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::EnemySpinyBeetleRespawner>())->__ctor(this->Map, (static_cast<int32_t>(this->ResetPosition->get_X()) - 8), (static_cast<int32_t>(this->ResetPosition->get_Y()) - 7), this->_type, ::ProjectZ::Base::RectangleF::op_Implicit(this->_fieldRectangle))));
    }
    (this->_animator->SpeedMultiplier = 2.0f);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemySpinyBeetle::OnDeath(bool pieceOfPower) -> void {
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::EnemySpinyBeetleRespawner>())->__ctor(this->Map, (static_cast<int32_t>(this->ResetPosition->get_X()) - 8), (static_cast<int32_t>(this->ResetPosition->get_Y()) - 7), this->_type, ::ProjectZ::Base::RectangleF::op_Implicit(this->_fieldRectangle))));
    this->_aiDamageState->BaseOnDeath(pieceOfPower);
    if (((!this->_objectDestroyed) && (this->_type == 0)))
    {
        ::System::cast<::ProjectZ::InGame::GameObjects::Things::ObjBush>(this->_carriedObject)->DestroyBush(::Microsoft::Xna::Framework::Vector2(0.0f, 0.0f));
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemySpinyBeetle::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if ((!this->_objectDestroyed))
    {
        if (((this->_type > 0) && (hitType == ::ProjectZ::InGame::Things::HitType::Boomerang)))
        {
            return ::ProjectZ::InGame::Things::Values_HitCollision::Blocking;
        }
        if ((((((hitType & ::ProjectZ::InGame::Things::HitType::SwordShot) != static_cast<::ProjectZ::InGame::Things::HitType>(0)) || ((hitType & ::ProjectZ::InGame::Things::HitType::Hookshot) != static_cast<::ProjectZ::InGame::Things::HitType>(0))) || ((hitType & ::ProjectZ::InGame::Things::HitType::Bow) != static_cast<::ProjectZ::InGame::Things::HitType>(0))) || ((hitType & ::ProjectZ::InGame::Things::HitType::Boomerang) != static_cast<::ProjectZ::InGame::Things::HitType>(0))))
        {
            return ::ProjectZ::InGame::Things::Values_HitCollision::None;
        }
        else
        {
            if (((this->_type == 0) && ((hitType & ::ProjectZ::InGame::Things::HitType::Bomb) != static_cast<::ProjectZ::InGame::Things::HitType>(0))))
            {
                ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(682), true, 1.0f, 0.0f, false, 0.0f);
                ::System::cast<::ProjectZ::InGame::GameObjects::Things::ObjBush>(this->_carriedObject)->DestroyBush(direction);
                return ::ProjectZ::InGame::Things::Values_HitCollision::None;
            }
            else
            {
                if ((((hitType & ::ProjectZ::InGame::Things::HitType::MagicPowder) != static_cast<::ProjectZ::InGame::Things::HitType>(0)) || ((hitType & ::ProjectZ::InGame::Things::HitType::MagicRod) != static_cast<::ProjectZ::InGame::Things::HitType>(0))))
                {
                    if ((this->_type == 0))
                    {
                        return this->_aiDamageState->OnHit(gameObject, direction, hitType, damage, pieceOfPower);
                    }
                    return ::ProjectZ::InGame::Things::Values_HitCollision::None;
                }
            }
        }
    }
    bool lvl2SwordSkullBreak = (((this->_type == 2) && ::ProjectZ::InGame::Things::GameSettings::SwBreakPots) && (((hitType & ::ProjectZ::InGame::Things::HitType::Sword2) != static_cast<::ProjectZ::InGame::Things::HitType>(0)) || ((static_cast<::System::Object*>(::ProjectZ::Game1::GameManager->GetItem(__S(407))) != static_cast<::System::Object*>(nullptr)) && (((hitType & ::ProjectZ::InGame::Things::HitType::SwordShot) != static_cast<::ProjectZ::InGame::Things::HitType>(0)) || ((hitType & ::ProjectZ::InGame::Things::HitType::PegasusBootsSword) != static_cast<::ProjectZ::InGame::Things::HitType>(0))))));
    if (((!this->_objectDestroyed) && ((this->_type == 0) || lvl2SwordSkullBreak)))
    {
        (this->_objectDestroyed = true);
        if (((!this->_carriedObject->IsDead) && (this->_carriedObject->GetType() == ::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjBush>())))
        {
            ::System::cast<::ProjectZ::InGame::GameObjects::Things::ObjBush>(this->_carriedObject)->DestroyBush(direction);
        }
        if (((!this->_carriedObject->IsDead) && (this->_carriedObject->GetType() == ::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjStone>())))
        {
            ::System::cast<::ProjectZ::InGame::GameObjects::Things::ObjStone>(this->_carriedObject)->OnCollision_0();
        }
        if ((((hitType == ::ProjectZ::InGame::Things::HitType::Bomb) || (hitType == ::ProjectZ::InGame::Things::HitType::Bow)) || (hitType == ::ProjectZ::InGame::Things::HitType::Hookshot)))
        {
            return ::ProjectZ::InGame::Things::Values_HitCollision::Blocking;
        }
    }
    if (((this->_type > 0) && (!this->_objectDestroyed)))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::RepellingParticle;
    }
    (this->_sprite->IsVisible = true);
    return this->_aiDamageState->OnHit(gameObject, direction, hitType, damage, pieceOfPower);
}

void ::ProjectZ::InGame::GameObjects::Enemies::EnemySpinyBeetle::set_IsActive(bool value) {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::set_IsActive(value);
    this->_carriedObject->set_IsActive(value);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemySpinyBeetle::get_ObjectDestroyed() -> bool {
    return this->_objectDestroyed;
}

void ::ProjectZ::InGame::GameObjects::Enemies::EnemySpinyBeetle::set_ObjectDestroyed(bool value) {
    (this->_pendingObjectDestroyed = value);
}

// ---- MBossTurtleRock.cs
auto ::ProjectZ::InGame::GameObjects::Bosses::MBossTurtleRock::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Bosses::MBossTurtleRock* {
    this->_spriteList = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->_headParts = ::System::Array<::Microsoft::Xna::Framework::Rectangle>::New(6);
    this->_headPartOffset = ::System::Array<::Microsoft::Xna::Framework::Vector2>::New(6);
    this->_partPosition = ::System::Array<::Microsoft::Xna::Framework::Vector3>::New(6);
    this->_partVelocity = ::System::Array<::Microsoft::Xna::Framework::Vector3>::New(6);
    this->_partBreakOrder = ::System::Array<int32_t>::Of({0, 5, 3, 4, 1, 2});
    this->_partCounter = -500.0f;
    this->_attackable = false;
    this->_isDead = false;
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::TurtleRock;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1010));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Bosses::MBossTurtleRock::__ctor_Map_i_i_s(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* saveKey) -> ::ProjectZ::InGame::GameObjects::Bosses::MBossTurtleRock* {
    this->_spriteList = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->_headParts = ::System::Array<::Microsoft::Xna::Framework::Rectangle>::New(6);
    this->_headPartOffset = ::System::Array<::Microsoft::Xna::Framework::Vector2>::New(6);
    this->_partPosition = ::System::Array<::Microsoft::Xna::Framework::Vector3>::New(6);
    this->_partVelocity = ::System::Array<::Microsoft::Xna::Framework::Vector3>::New(6);
    this->_partBreakOrder = ::System::Array<int32_t>::Of({0, 5, 3, 4, 1, 2});
    this->_partCounter = -500.0f;
    this->_attackable = false;
    this->_isDead = false;
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::TurtleRock;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->_saveKey = saveKey);
    if (((!::System::String::IsNullOrEmpty(this->_saveKey)) && ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(this->_saveKey), __S(73))))
    {
        (this->IsDead = true);
        return this;
    }
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->_startPosition = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((posX + 24)), static_cast<float>((posY + 16))));
    (this->_centerPosition = ::Microsoft::Xna::Framework::Vector2((this->_startPosition).X, ((this->_startPosition).Y + 32.0f)));
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f((this->_startPosition).X, (this->_startPosition).Y, 0.0f));
    (this->ResetPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f((this->_startPosition).X, (this->_startPosition).Y, 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-16, -16, 32, 32));
    (this->CanReset = false);
    if ((static_cast<::System::Object*>(map) != static_cast<::System::Object*>(nullptr)))
    {
        (this->_fieldRectangle = map->GetField_i_i(static_cast<int32_t>((this->_startPosition).X), static_cast<int32_t>((this->_startPosition).Y)));
    }
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -8, 0, 16, 16, 8); (__t1->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(this->Map->GetField_i_i(posX, posY))); (__t1->FieldLocked = false); (__t1->CollisionTypes = ::ProjectZ::InGame::Things::Values_CollisionTypes::None); return __t1; }()));
    (this->_spriteNeck = ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(1011)));
    (this->_stoneHead = ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(1010)));
    int32_t headWidth = (((this->_stoneHead->SourceRectangle).Width - 16) / 2);
    int32_t headHeight = ((this->_stoneHead->SourceRectangle).Height / 2);
    (this->_headPartOffset->at(0) = ::Microsoft::Xna::Framework::Vector2(0.0f, 0.0f));
    (this->_headPartOffset->at(1) = ::Microsoft::Xna::Framework::Vector2(static_cast<float>(headWidth), 0.0f));
    (this->_headPartOffset->at(2) = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((headWidth + 8)), 0.0f));
    (this->_headPartOffset->at(3) = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((headWidth + 16)), 0.0f));
    (this->_headPartOffset->at(4) = ::Microsoft::Xna::Framework::Vector2(0.0f, static_cast<float>(headHeight)));
    (this->_headPartOffset->at(5) = ::Microsoft::Xna::Framework::Vector2(static_cast<float>(((this->_stoneHead->SourceRectangle).Width / 2)), static_cast<float>(headHeight)));
    (this->_headParts->at(0) = ::Microsoft::Xna::Framework::Rectangle(((this->_stoneHead->SourceRectangle).X + static_cast<int32_t>((this->_headPartOffset->at(0)).X)), ((this->_stoneHead->SourceRectangle).Y + static_cast<int32_t>((this->_headPartOffset->at(0)).Y)), headWidth, headHeight));
    (this->_headParts->at(1) = ::Microsoft::Xna::Framework::Rectangle(((this->_stoneHead->SourceRectangle).X + static_cast<int32_t>((this->_headPartOffset->at(1)).X)), ((this->_stoneHead->SourceRectangle).Y + static_cast<int32_t>((this->_headPartOffset->at(1)).Y)), 8, headHeight));
    (this->_headParts->at(2) = ::Microsoft::Xna::Framework::Rectangle(((this->_stoneHead->SourceRectangle).X + static_cast<int32_t>((this->_headPartOffset->at(2)).X)), ((this->_stoneHead->SourceRectangle).Y + static_cast<int32_t>((this->_headPartOffset->at(2)).Y)), 8, headHeight));
    (this->_headParts->at(3) = ::Microsoft::Xna::Framework::Rectangle(((this->_stoneHead->SourceRectangle).X + static_cast<int32_t>((this->_headPartOffset->at(3)).X)), ((this->_stoneHead->SourceRectangle).Y + static_cast<int32_t>((this->_headPartOffset->at(3)).Y)), headWidth, headHeight));
    (this->_headParts->at(4) = ::Microsoft::Xna::Framework::Rectangle(((this->_stoneHead->SourceRectangle).X + static_cast<int32_t>((this->_headPartOffset->at(4)).X)), ((this->_stoneHead->SourceRectangle).Y + static_cast<int32_t>((this->_headPartOffset->at(4)).Y)), ((this->_stoneHead->SourceRectangle).Width / 2), headHeight));
    (this->_headParts->at(5) = ::Microsoft::Xna::Framework::Rectangle(((this->_stoneHead->SourceRectangle).X + static_cast<int32_t>((this->_headPartOffset->at(5)).X)), ((this->_stoneHead->SourceRectangle).Y + static_cast<int32_t>((this->_headPartOffset->at(5)).Y)), ((this->_stoneHead->SourceRectangle).Width / 2), headHeight));
    {
        int32_t i = 0;
        for (; (i < this->_partPosition->get_Length()); (i++))
        {
            (this->_partPosition->at(i) = ::Microsoft::Xna::Framework::Vector3((this->EntityPosition->get_X() + (this->_headPartOffset->at(i)).X), (this->EntityPosition->get_Y() + (this->_headPartOffset->at(i)).Y), 0.0f));
        }
    }
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1012), false));
    this->_animator->Play_s(__S(1013));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    (this->_animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2(0.0f, -16.0f)));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerUpdate>())->__ctor(([&]() { auto __t2 = this; return ::System::Delegate<void()>::Method((intptr_t)397, __t2, [__t2]() -> void { __t2->UpdateDamageNeck(); }); }()))));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateStone = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateWobble = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateWobble->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(2520, ([&]() { auto __t3 = this; return ::System::Delegate<void(double)>::Method((intptr_t)398, __t3, [__t3](double __a0) -> void { __t3->TickWobble(__a0); }); }()), ([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)399, __t4, [__t4]() -> void { __t4->WobbleEnd(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateBreak = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t6 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)400, __t5, [__t5]() -> void { __t5->UpdateBreak(); }); }())); (__t6->Init = ([&]() { auto __t7 = this; return ::System::Delegate<void()>::Method((intptr_t)401, __t7, [__t7]() -> void { __t7->InitBreak(); }); }())); return __t6; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateOpenEyes = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t9 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t8 = this; return ::System::Delegate<void()>::Method((intptr_t)402, __t8, [__t8]() -> void { __t8->UpdateEyeOpening(); }); }())); (__t9->Init = ([&]() { auto __t10 = this; return ::System::Delegate<void()>::Method((intptr_t)403, __t10, [__t10]() -> void { __t10->InitOpenEyes(); }); }())); return __t9; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateCome = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t12 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t11 = this; return ::System::Delegate<void()>::Method((intptr_t)404, __t11, [__t11]() -> void { __t11->UpdateCome(); }); }())); (__t12->Init = ([&]() { auto __t13 = this; return ::System::Delegate<void()>::Method((intptr_t)405, __t13, [__t13]() -> void { __t13->InitCome(); }); }())); return __t12; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateInitWait = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateInitWait->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(1000, static_cast<::System::Delegate<void(double)>*>(nullptr), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(833), false);
            return;
        }), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateMove = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t15 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t14 = this; return ::System::Delegate<void()>::Method((intptr_t)406, __t14, [__t14]() -> void { __t14->UpdateMove(); }); }())); (__t15->Init = ([&]() { auto __t16 = this; return ::System::Delegate<void()>::Method((intptr_t)407, __t16, [__t16]() -> void { __t16->InitMove(); }); }())); return __t15; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateWait = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateWait->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(150, static_cast<::System::Delegate<void(double)>*>(nullptr), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(833), false);
            return;
        }), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* statePreAttack = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    statePreAttack->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(1000, static_cast<::System::Delegate<void(double)>*>(nullptr), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(236), false);
            return;
        }), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateAttack = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t18 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t17 = this; return ::System::Delegate<void()>::Method((intptr_t)408, __t17, [__t17]() -> void { __t17->UpdateAttack(); }); }())); (__t18->Init = ([&]() { auto __t19 = this; return ::System::Delegate<void()>::Method((intptr_t)409, __t19, [__t19]() -> void { __t19->InitAttack(); }); }())); return __t18; }());
    stateAttack->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(600, static_cast<::System::Delegate<void(double)>*>(nullptr), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(909), false);
            return;
        }), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateReturn = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t20 = this; return ::System::Delegate<void()>::Method((intptr_t)410, __t20, [__t20]() -> void { __t20->UpdateReturn(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateDead = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    this->_aiComponent->States->Add(__S(1013), stateStone);
    this->_aiComponent->States->Add(__S(803), stateWobble);
    this->_aiComponent->States->Add(__S(1014), stateBreak);
    this->_aiComponent->States->Add(__S(1015), stateOpenEyes);
    this->_aiComponent->States->Add(__S(1016), stateCome);
    this->_aiComponent->States->Add(__S(1017), stateInitWait);
    this->_aiComponent->States->Add(__S(833), stateMove);
    this->_aiComponent->States->Add(__S(1018), stateWait);
    this->_aiComponent->States->Add(__S(710), statePreAttack);
    this->_aiComponent->States->Add(__S(236), stateAttack);
    this->_aiComponent->States->Add(__S(909), stateReturn);
    this->_aiComponent->States->Add(__S(945), stateDead);
    (this->_aiDamageState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState* { auto __t21 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, this->_aiComponent, this->_sprite, this->_lives, 0, false, false, 396); (__t21->HitMultiplierX = 0.0f); (__t21->HitMultiplierY = 0.0f); (__t21->ExplosionOffsetY = 16); return __t21; }()));
    this->_aiDamageState->AddBossDamageState(([&]() { auto __t22 = this; return ::System::Delegate<void()>::Method((intptr_t)411, __t22, [__t22]() -> void { __t22->OnDeath(); }); }()));
    this->_aiComponent->ChangeState(__S(1013), false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageCollider = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -6.0f, -16.0f, 0.0f, 12.0f, 30.0f, 8.0f, false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -6.0f, -16.0f, 0.0f, 12.0f, 30.0f, 8.0f, false);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::OcarinaListenerComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::OcarinaListenerComponent>())->__ctor_OcarinaPlayedTemplate(([&]() { auto __t23 = this; return ::System::Delegate<void(int32_t)>::Method((intptr_t)412, __t23, [__t23](int32_t __a0) -> void { __t23->OnSongPlayed(__a0); }); }()))));
    ([&]() { auto __t24 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t25 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* { auto __t27 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableBox, ([&]() { auto __t26 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)413, __t26, [__t26](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t26->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())); (__t27->BoomerangMultiplier = true); return __t27; }()))); this->AddComponent(__t24, __t25); }());
    ([&]() { auto __t28 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t29 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_pushComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(this->_body->BodyBox, ([&]() { auto __t30 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)414, __t30, [__t30](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t30->OnPush(__a0, __a1); }); }())))); this->AddComponent(__t28, __t29); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent>())->__ctor_DrawTemplate_i_CPosition(([&]() { auto __t31 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)415, __t31, [__t31](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t31->Draw(__a0); }); }()), ::ProjectZ::InGame::Things::Values::LayerPlayer, this->EntityPosition)));
    ([&]() { auto __t32 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t33 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent* { auto __t34 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageCollider, ::ProjectZ::InGame::Things::HitType::Enemy, 2); (__t34->IsActive = false); return __t34; }()))); this->AddComponent(__t32, __t33); }());
    ([&]() { auto __t35 = ::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index; auto __t36 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_collisionComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BoxCollisionComponent>())->__ctor((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, -8.0f, 0.0f, 16.0f, 14.0f, 8.0f), ::ProjectZ::InGame::Things::Values_CollisionTypes::Enemy))); this->AddComponent(__t35, __t36); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t37 = this; return ::System::Delegate<void()>::Method((intptr_t)416, __t37, [__t37]() -> void { __t37->Update(); }); }()))));
    this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Bosses::MBossTurtleRock::Reset_0() -> void {
    if (this->_initialized)
    {
        ::ProjectZ::Game1::AudioManager->SetMusicFadeTransition(-1, 2, 350.0f);
    }
    if (this->_isDead)
    {
        return;
    }
    this->EntityPosition->Set_Vector2(this->_startPosition);
    (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3::get_Zero());
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_initialized = false);
    (this->_attackable = false);
    (this->_partPosition = ::System::Array<::Microsoft::Xna::Framework::Vector3>::New(6));
    (this->_partVelocity = ::System::Array<::Microsoft::Xna::Framework::Vector3>::New(6));
    (this->_partBreakOrder = ::System::Array<int32_t>::Of({0, 5, 3, 4, 1, 2}));
    (this->_partCounter = -500.0f);
    (this->_partBreakIndex = 0);
    int32_t headWidth = (((this->_stoneHead->SourceRectangle).Width - 16) / 2);
    int32_t headHeight = ((this->_stoneHead->SourceRectangle).Height / 2);
    (this->_headPartOffset->at(0) = ::Microsoft::Xna::Framework::Vector2(0.0f, 0.0f));
    (this->_headPartOffset->at(1) = ::Microsoft::Xna::Framework::Vector2(static_cast<float>(headWidth), 0.0f));
    (this->_headPartOffset->at(2) = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((headWidth + 8)), 0.0f));
    (this->_headPartOffset->at(3) = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((headWidth + 16)), 0.0f));
    (this->_headPartOffset->at(4) = ::Microsoft::Xna::Framework::Vector2(0.0f, static_cast<float>(headHeight)));
    (this->_headPartOffset->at(5) = ::Microsoft::Xna::Framework::Vector2(static_cast<float>(((this->_stoneHead->SourceRectangle).Width / 2)), static_cast<float>(headHeight)));
    (this->_headParts->at(0) = ::Microsoft::Xna::Framework::Rectangle(((this->_stoneHead->SourceRectangle).X + static_cast<int32_t>((this->_headPartOffset->at(0)).X)), ((this->_stoneHead->SourceRectangle).Y + static_cast<int32_t>((this->_headPartOffset->at(0)).Y)), headWidth, headHeight));
    (this->_headParts->at(1) = ::Microsoft::Xna::Framework::Rectangle(((this->_stoneHead->SourceRectangle).X + static_cast<int32_t>((this->_headPartOffset->at(1)).X)), ((this->_stoneHead->SourceRectangle).Y + static_cast<int32_t>((this->_headPartOffset->at(1)).Y)), 8, headHeight));
    (this->_headParts->at(2) = ::Microsoft::Xna::Framework::Rectangle(((this->_stoneHead->SourceRectangle).X + static_cast<int32_t>((this->_headPartOffset->at(2)).X)), ((this->_stoneHead->SourceRectangle).Y + static_cast<int32_t>((this->_headPartOffset->at(2)).Y)), 8, headHeight));
    (this->_headParts->at(3) = ::Microsoft::Xna::Framework::Rectangle(((this->_stoneHead->SourceRectangle).X + static_cast<int32_t>((this->_headPartOffset->at(3)).X)), ((this->_stoneHead->SourceRectangle).Y + static_cast<int32_t>((this->_headPartOffset->at(3)).Y)), headWidth, headHeight));
    (this->_headParts->at(4) = ::Microsoft::Xna::Framework::Rectangle(((this->_stoneHead->SourceRectangle).X + static_cast<int32_t>((this->_headPartOffset->at(4)).X)), ((this->_stoneHead->SourceRectangle).Y + static_cast<int32_t>((this->_headPartOffset->at(4)).Y)), ((this->_stoneHead->SourceRectangle).Width / 2), headHeight));
    (this->_headParts->at(5) = ::Microsoft::Xna::Framework::Rectangle(((this->_stoneHead->SourceRectangle).X + static_cast<int32_t>((this->_headPartOffset->at(5)).X)), ((this->_stoneHead->SourceRectangle).Y + static_cast<int32_t>((this->_headPartOffset->at(5)).Y)), ((this->_stoneHead->SourceRectangle).Width / 2), headHeight));
    (this->_collisionComponent->IsActive = true);
    (this->_damageField->IsActive = false);
    {
        int32_t i = 0;
        for (; (i < this->_partPosition->get_Length()); (i++))
        {
            (this->_partPosition->at(i) = ::Microsoft::Xna::Framework::Vector3((this->ResetPosition->get_X() + (this->_headPartOffset->at(i)).X), (this->ResetPosition->get_Y() + (this->_headPartOffset->at(i)).Y), 0.0f));
        }
    }
    this->_animator->Play_s(__S(1013));
    this->_aiComponent->ChangeState(__S(1013), false);
    (this->_aiDamageState->CurrentLives = ::ProjectZ::InGame::GameObjects::EnemyLives::TurtleRock);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::MBossTurtleRock::Update() -> void {
    if (((!this->get__playerInField()) && this->_initialized))
    {
        this->Reset_0();
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::MBossTurtleRock::Init() -> void {
    this->Map->Objects->GetComponentList(this->_spriteList, ((static_cast<int32_t>(this->EntityPosition->get_X()) - 8) - 48), (static_cast<int32_t>(this->EntityPosition->get_Y()) - 16), 112, 80, ::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Mask);
    this->UpdateSpriteLayers();
}

auto ::ProjectZ::InGame::GameObjects::Bosses::MBossTurtleRock::UpdateDamageNeck() -> void {
    ::Microsoft::Xna::Framework::Vector2 startOffset = (this->EntityPosition->get_Position() - this->_startPosition);
    int32_t partCount = static_cast<int32_t>((((startOffset).Y + 4.0f) / 16.0f));
    {
        int32_t i = 0;
        for (; (i < partCount); (i++))
        {
            float percentage = (1.0f - (((startOffset).Y - static_cast<float>((i * 16))) / ((startOffset).Y + 8.0f)));
            float offset = (1.0f - ::System::MathF::Sin(((percentage * 3.1415927f) / 2.0f)));
            ::Microsoft::Xna::Framework::Vector2 position = ::Microsoft::Xna::Framework::Vector2((((this->_startPosition).X - 8.0f) + ((startOffset).X * offset)), ((this->EntityPosition->get_Y() - static_cast<float>((i * 16))) - 32.0f));
            ::ProjectZ::Base::Box damageBox = ::ProjectZ::Base::Box((position).X, (position).Y, 0.0f, 16.0f, 16.0f, 8.0f);
            ::ProjectZ::Base::Box playerDamageBox = ::ProjectZ::InGame::Map::MapManager::ObjLink->DamageCollider->Box;
            ::Microsoft::Xna::Framework::Vector2 direction = ((playerDamageBox).get_Center() - (damageBox).get_Center());
            if ((direction != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
            {
                (direction).Normalize();
            }
            (direction *= 1.5f);
            if (((damageBox).Intersects(playerDamageBox) && (!this->_isDead)))
            {
                ::ProjectZ::InGame::Map::MapManager::ObjLink->HitPlayer_Vector2_HitType_i_b_d(direction, ::ProjectZ::InGame::Things::HitType::Sword, 2, false, static_cast<double>((::ProjectZ::InGame::GameObjects::ObjLink::CooldownTime / 4)));
            }
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::MBossTurtleRock::UpdateReturn() -> void {
    ::Microsoft::Xna::Framework::Vector2 playerDirection = (this->_centerPosition - this->EntityPosition->get_Position());
    if (((playerDirection).Length() > (0.5f * ::ProjectZ::Game1::TimeMultiplier)))
    {
        (playerDirection).Normalize();
        (this->_body->VelocityTarget = (playerDirection * 0.5f));
    }
    else
    {
        (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
        this->_aiComponent->ChangeState(__S(833), false);
    }
    this->UpdateSpriteLayers();
}

auto ::ProjectZ::InGame::GameObjects::Bosses::MBossTurtleRock::InitAttack() -> void {
    ::Microsoft::Xna::Framework::Vector2 playerDirection = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - this->EntityPosition->get_Position());
    float angle = ::System::MathF::Atan2((playerDirection).Y, (playerDirection).X);
    (angle = ::Microsoft::Xna::Framework::MathHelper::Clamp(angle, 0.0f, 3.1415927f));
    (this->_body->VelocityTarget = (::Microsoft::Xna::Framework::Vector2(::System::MathF::Cos(angle), ::System::MathF::Sin(angle)) * 1.5f));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::MBossTurtleRock::UpdateAttack() -> void {
    this->UpdateSpriteLayers();
}

auto ::ProjectZ::InGame::GameObjects::Bosses::MBossTurtleRock::InitMove() -> void {
    (this->_attackable = true);
    ((this->_body->VelocityTarget).X = 0.5f);
    if ((this->EntityPosition->get_X() > (this->_startPosition).X))
    {
        (this->_body->VelocityTarget *= -1.0f);
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::MBossTurtleRock::UpdateMove() -> void {
    if ((((this->_body->VelocityTarget).X < 0.0f) && (this->EntityPosition->get_X() <= ((this->_startPosition).X - 15.0f))))
    {
        this->EntityPosition->Set_Vector2(::Microsoft::Xna::Framework::Vector2(((this->_startPosition).X - 15.0f), this->EntityPosition->get_Y()));
        this->EndMove();
    }
    if ((((this->_body->VelocityTarget).X > 0.0f) && (this->EntityPosition->get_X() >= ((this->_startPosition).X + 15.0f))))
    {
        this->EntityPosition->Set_Vector2(::Microsoft::Xna::Framework::Vector2(((this->_startPosition).X + 15.0f), this->EntityPosition->get_Y()));
        this->EndMove();
    }
    this->UpdateSpriteLayers();
}

auto ::ProjectZ::InGame::GameObjects::Bosses::MBossTurtleRock::EndMove() -> void {
    ((this->_body->VelocityTarget).X = 0.0f);
    if ((::ProjectZ::Game1::RandomNumber->Next(0, 2) == 0))
    {
        this->_aiComponent->ChangeState(__S(1018), false);
    }
    else
    {
        this->_aiComponent->ChangeState(__S(710), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::MBossTurtleRock::InitCome() -> void {
    ((this->_body->VelocityTarget).Y = 0.25f);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::MBossTurtleRock::UpdateCome() -> void {
    this->UpdateSpriteLayers();
    if ((this->EntityPosition->get_Y() > ((this->_startPosition).Y + 32.0f)))
    {
        ((this->_body->VelocityTarget).Y = 0.0f);
        this->EntityPosition->Set_Vector2(::Microsoft::Xna::Framework::Vector2((this->_startPosition).X, ((this->_startPosition).Y + 32.0f)));
        this->_aiComponent->ChangeState(__S(1017), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::MBossTurtleRock::InitOpenEyes() -> void {
    this->_animator->Play_s(__S(1019));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::MBossTurtleRock::UpdateEyeOpening() -> void {
    if ((!this->_animator->IsPlaying))
    {
        this->_aiComponent->ChangeState(__S(1016), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::MBossTurtleRock::InitBreak() -> void {
    this->_animator->Play_s(__S(1020));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::MBossTurtleRock::UpdateBreak() -> void {
    (this->_partCounter += ::ProjectZ::Game1::DeltaTime);
    if ((this->_partCounter > static_cast<float>((this->_partBreakIndex * 500))))
    {
        if ((this->_partBreakIndex >= 6))
        {
            this->_aiComponent->ChangeState(__S(1015), false);
            return;
        }
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(685), true, 1.0f, 0.0f, false, 0.0f);
        int32_t partIndex = this->_partBreakOrder->at(this->_partBreakIndex);
        (this->_partVelocity->at(partIndex) = ::Microsoft::Xna::Framework::Vector3(0.45f, 0.0f, 1.5f));
        if ((((partIndex == 0) || (partIndex == 1)) || (partIndex == 4)))
        {
            ((this->_partVelocity->at(partIndex)).X *= -1.0f);
        }
        (this->_partBreakIndex++);
    }
    {
        int32_t i = 0;
        for (; (i < this->_partBreakIndex); (i++))
        {
            int32_t partIndex = this->_partBreakOrder->at(i);
            (this->_partPosition->at(partIndex) += (this->_partVelocity->at(partIndex) * ::ProjectZ::Game1::TimeMultiplier));
            ((this->_partVelocity->at(partIndex)).Z -= (0.25f * ::ProjectZ::Game1::TimeMultiplier));
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::MBossTurtleRock::UpdateSpriteLayers() -> void {
    ::Microsoft::Xna::Framework::Rectangle rectangle = ::Microsoft::Xna::Framework::Rectangle((static_cast<int32_t>(this->EntityPosition->get_X()) - 8), (static_cast<int32_t>(this->EntityPosition->get_Y()) - 16), 16, 32);
    for (::ProjectZ::InGame::GameObjects::Base::GameObject* sprite : ::System::iter(*(this->_spriteList)))
    {
        if ((dynamic_cast<::ProjectZ::InGame::GameObjects::Things::ObjSprite*>(sprite) != nullptr))
        {
            if ((!(rectangle).Contains(sprite->EntityPosition->get_Position())))
            {
            }
            else
            {
            }
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::MBossTurtleRock::TickWobble(double counter) -> void {
    ((this->_animationComponent->SpriteOffset).X = ::System::MathF::Sin(((static_cast<float>((counter / 140.0)) * 2.0f) * 3.1415927f)));
    this->_animationComponent->UpdateSprite();
}

auto ::ProjectZ::InGame::GameObjects::Bosses::MBossTurtleRock::WobbleEnd() -> void {
    ((this->_animationComponent->SpriteOffset).X = 0.0f);
    this->_aiComponent->ChangeState(__S(1014), false);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::MBossTurtleRock::OnDeath() -> void {
    (this->_initialized = false);
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(333), true, 1.0f, 0.0f, false, 0.0f);
    if ((!::System::String::IsNullOrEmpty(this->_saveKey)))
    {
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_saveKey, __S(73));
    }
    ::ProjectZ::Game1::AudioManager->SetMusicFadeTransition(-1, 2, 350.0f);
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::MBossTurtleRock::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    if ((static_cast<::System::Object*>(this->_sprite->SpriteShader) != static_cast<::System::Object*>(nullptr)))
    {
        spriteBatch->End();
        ::ProjectZ::InGame::Map::ObjectManager::SpriteBatchBegin(spriteBatch, this->_sprite->SpriteShader);
    }
    ::Microsoft::Xna::Framework::Vector2 startOffset = (this->EntityPosition->get_Position() - this->_startPosition);
    int32_t partCount = static_cast<int32_t>((((startOffset).Y + 4.0f) / 16.0f));
    {
        int32_t i = 0;
        for (; (i < partCount); (i++))
        {
            float percentage = (1.0f - (((startOffset).Y - static_cast<float>((i * 16))) / ((startOffset).Y + 8.0f)));
            float offset = (1.0f - ::System::MathF::Sin(((percentage * 3.1415927f) / 2.0f)));
            ::Microsoft::Xna::Framework::Vector2 position = ::Microsoft::Xna::Framework::Vector2((((this->_startPosition).X - 8.0f) + ((startOffset).X * offset)), ((this->EntityPosition->get_Y() - static_cast<float>((i * 16))) - 32.0f));
            ::ProjectZ::InGame::Graphics::DrawHelper::DrawNormalized_SpriteBatch_DictAtlasEntry_Vector2_Color(spriteBatch, this->_spriteNeck, position, ::Microsoft::Xna::Framework::Color::get_White());
        }
    }
    this->_sprite->Draw(spriteBatch);
    if (!::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(803)))
    {
        {
            int32_t i = 0;
            for (; (i < this->_partPosition->get_Length()); (i++))
            {
                if (((this->_partPosition->at(i)).Z < 0.0f))
                {
                    continue;
                }
                ::Microsoft::Xna::Framework::Vector2 position = ::Microsoft::Xna::Framework::Vector2(((this->_partPosition->at(i)).X - 14.0f), (((this->_partPosition->at(i)).Y - (this->_partPosition->at(i)).Z) - 16.0f));
                ::ProjectZ::InGame::Graphics::DrawHelper::DrawNormalized_SpriteBatch_Texture2D_Vector2_Rectangle_Color_f(spriteBatch, this->_stoneHead->Texture, position, this->_headParts->at(i), ::Microsoft::Xna::Framework::Color::get_White(), 1.0f);
            }
        }
    }
    if ((static_cast<::System::Object*>(this->_sprite->SpriteShader) != static_cast<::System::Object*>(nullptr)))
    {
        spriteBatch->End();
        ::ProjectZ::InGame::Map::ObjectManager::SpriteBatchBegin(spriteBatch, static_cast<::ProjectZ::InGame::Graphics::SpriteShader*>(nullptr));
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::MBossTurtleRock::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Bosses::MBossTurtleRock::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* originObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if ((this->_aiDamageState->CurrentLives <= 0))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    if (((!this->_attackable) || ((hitType & ::ProjectZ::InGame::Things::HitType::Sword) == static_cast<::ProjectZ::InGame::Things::HitType>(0))))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::RepellingParticle;
    }
    if ((!this->_aiDamageState->IsInDamageState()))
    {
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(686), true, 1.0f, 0.0f, false, 0.0f);
        this->_animator->Play_s(__S(729));
    }
    this->_aiDamageState->OnHit(originObject, direction, hitType, damage, false);
    if ((this->_aiDamageState->CurrentLives <= 0))
    {
        (this->_isDead = true);
        (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
        this->_aiComponent->ChangeState(__S(945), false);
        (this->_damageField->IsActive = false);
        (this->_hitComponent->IsActive = false);
        (this->_pushComponent->IsActive = false);
        ::ProjectZ::Game1::GameManager->StartDialogPath(__S(1021));
    }
    return ::ProjectZ::InGame::Things::Values_HitCollision::Enemy;
}

auto ::ProjectZ::InGame::GameObjects::Bosses::MBossTurtleRock::OnSongPlayed(int32_t songIndex) -> void {
    if (((songIndex == 2) && ::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(1013))))
    {
        ::ProjectZ::Game1::AudioManager->SetMusic(56, 2, true);
        (this->_initialized = true);
        (this->_collisionComponent->IsActive = false);
        (this->_damageField->IsActive = true);
        this->_aiComponent->ChangeState(__S(803), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::MBossTurtleRock::get__playerInField() -> bool {
    return (this->_fieldRectangle).Contains(::ProjectZ::InGame::Map::MapManager::ObjLink->get_CenterPosition());
}

// ---- ObjLinkHelper.cs
auto ::ProjectZ::InGame::GameObjects::ObjLink::IsAttackingState() -> bool {
    return ((((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Attacking) || (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::AttackBlocking)) || (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::AttackJumping)) || (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::AttackSwimming));
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::IsChargingState() -> bool {
    return ((((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Charging) || (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::ChargeBlocking)) || (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::ChargeJumping)) || (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::ChargeSwimming));
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::IsBlockingState() -> bool {
    return ((((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Blocking) || (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::AttackBlocking)) || (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::ChargeBlocking)) || (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::BlockPushing));
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::IsSwimmingState() -> bool {
    return (((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Swimming) || (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::AttackSwimming)) || (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::ChargeSwimming));
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::IsJumpingState() -> bool {
    return (((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Jumping) || (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::AttackJumping)) || (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::ChargeJumping));
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::IsPushingState() -> bool {
    return ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Pushing) || (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::BlockPushing));
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::IsShowingInstrument() -> bool {
    return ((((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::ShowInstrumentPart0) || (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::ShowInstrumentPart1)) || (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::ShowInstrumentPart2)) || (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::ShowInstrumentPart3));
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::IsShowingCloak() -> bool {
    return ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::CloakShow0) || (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::CloakShow1));
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::IsShowingSword() -> bool {
    return ((((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::SwordShow0) || (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::SwordShow1)) || (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::SwordShow2)) || (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::SwordShowLv2));
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::IsInWater2D() -> bool {
    return (this->Is2DMode && this->_inWater);
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::IsDiving() -> bool {
    return ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Swimming) && (this->_diveCounter > 0.0f));
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::IsGrounded() -> bool {
    return ((this->_body->IsGrounded && (!this->_railJump)) && (!this->_isFlying));
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::IsRailJumping() -> bool {
    return this->_railJump;
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::IsHoleAbsorb() -> bool {
    return this->_isFallingIntoHole;
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::IsDashing() -> bool {
    return this->_bootsRunning;
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::IsStunned() -> bool {
    return (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Stunned);
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::IsTrapped() -> bool {
    return this->_isTrapped;
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::IsFlying() -> bool {
    return (this->_isFlying && (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Carrying));
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::IsDying() -> bool {
    return (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Dying);
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::IsClimbing() -> bool {
    return this->_isClimbing;
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::IsCarrying() -> bool {
    return (static_cast<::System::Object*>(this->_carriedComponent) != static_cast<::System::Object*>(nullptr));
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::IsUsingHookshot() -> bool {
    return (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Hookshot);
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::DrownedInLava() -> bool {
    return this->_drownedInLava;
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::GetSwimVelocity() -> ::Microsoft::Xna::Framework::Vector2 {
    return this->_swimVelocity;
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::GetMarin() -> ::ProjectZ::InGame::GameObjects::NPCs::ObjMarin* {
    return this->_objMarin;
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::SetBowWowFollower(::ProjectZ::InGame::GameObjects::NPCs::ObjBowWow* bowWow) -> void {
    (this->_objBowWow = bowWow);
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::LinkWalking(bool walk) -> void {
    (this->_isWalking = walk);
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::ToggleBlockButton(bool toggle) -> void {
    (this->_blockButton = toggle);
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::ToggleLowHealthBeep(bool toggle) -> void {
    (this->_enableHealthBeep = toggle);
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::DisableOptions(bool disable) -> void {
    ::ProjectZ::Game1::GameManager->SaveManager->SetString(__S(93), (disable ? __S(73) : __S(7)));
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::DisableInventory(bool disable) -> void {
    ::ProjectZ::Game1::GameManager->SaveManager->SetString(__S(94), (disable ? __S(73) : __S(7)));
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::FreezeAnimations(bool freeze) -> void {
    ::ProjectZ::Game1::GameManager->SaveManager->SetString(__S(2807), (freeze ? __S(73) : __S(7)));
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::ReverseDirection(int32_t direction) -> int32_t {
    return ((direction + 2) % 4);
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::SetWalkingDirection(int32_t direction) -> void {
    (this->Direction = direction);
    this->UpdateAnimation();
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::ToDirection(::Microsoft::Xna::Framework::Vector2 direction) -> int32_t {
    if ((direction == ::Microsoft::Xna::Framework::Vector2::get_Zero()))
    {
        return this->Direction;
    }
    if (::ProjectZ::InGame::Things::GameSettings::OldMovement)
    {
        return this->ToDirectionClassic(direction);
    }
    float bias = (((this->Direction == 0) || (this->Direction == 2)) ? 1.05f : 0.95f);
    if (((::System::Math::Abs((direction).X) * bias) > ::System::Math::Abs((direction).Y)))
    {
        return (((direction).X > 0.0f) ? 2 : 0);
    }
    else
    {
        return (((direction).Y > 0.0f) ? 3 : 1);
    }
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::ToDirectionClassic(::Microsoft::Xna::Framework::Vector2 direction) -> int32_t {
    float angle = static_cast<float>(::System::Math::Atan2(static_cast<double>((direction).Y), static_cast<double>((direction).X)));
    float deg = ::Microsoft::Xna::Framework::MathHelper::ToDegrees(angle);
    if ((deg < 0.0f))
    {
        (deg += 360.0f);
    }
    return ([&]() -> int32_t {  auto __t1 = deg; {  if ((__t1 == 180.0f)) return 0; } {  if ((__t1 == 270.0f)) return 1; } {  if ((__t1 == 0.0f)) return 2; } {  if ((__t1 == 90.0f)) return 3; } {  if (true) return this->Direction; } return ::System::switch_fail<int32_t>(); }());
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::GetCorrectDirection(int32_t direction) -> int32_t {
    int32_t dir = direction;
    if (this->Map->Is2dMap)
    {
        ::Microsoft::Xna::Framework::Vector2 input = ::ProjectZ::InGame::Controls::ControlHandler::GetMoveVector2();
        if ((((input).X != 0.0f) && ((input).Y != 0.0f)))
        {
            (dir = (((input).X > 0.0f) ? 2 : 0));
        }
    }
    return dir;
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::Reflected(int32_t direction, ::System::Array<bool>* extraConditions) -> bool {
    bool extra = (static_cast<::System::Object*>(extraConditions) != static_cast<::System::Object*>(nullptr));
    int32_t arrayBase = 5;
    int32_t arraySize = (extra ? (arrayBase + extraConditions->get_Length()) : arrayBase);
    ::System::Array<bool>* reflectProjectile = ::System::Array<bool>::New(arraySize);
    (reflectProjectile->at(0) = ::ProjectZ::InGame::Things::GameSettings::MirrorReflects);
    (reflectProjectile->at(1) = (::ProjectZ::Game1::GameManager->ShieldLevel == 2));
    (reflectProjectile->at(2) = (!::ProjectZ::InGame::Map::MapManager::ObjLink->get_InDamageState()));
    (reflectProjectile->at(3) = this->IsBlockingState());
    (reflectProjectile->at(4) = ((direction == -1) ? true : (this->Direction == this->ReverseDirection(direction))));
    if (extra)
    {
        {
            int32_t i = arrayBase;
            for (; (i < arraySize); (i++))
            {
                (reflectProjectile->at(i) = extraConditions->at((i - arrayBase)));
            }
        }
    }
    {
        int32_t i = 0;
        for (; (i < arraySize); (i++))
        {
            if ((!reflectProjectile->at(i)))
            {
                return false;
            }
        }
    }
    return true;
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::SeqLockPlayer() -> void {
    (this->UpdatePlayer = false);
    if (this->Map->Is2dMap)
    {
        this->UpdateAnimation2D();
    }
    else
    {
        this->UpdateAnimation();
    }
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::LockPlayer() -> void {
    (this->_isLocked = true);
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::ShortenDive() -> void {
    (this->_diveCounter = 350.0f);
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::StartJump() -> void {
    if (((this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Dying) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::PickingUp)))
    {
        this->Jump(true, true);
    }
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::FreezeAnimationState() -> void {
    (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Frozen);
    this->Animation->Pause();
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::IsSwordThreatActive() -> bool {
    return ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Attacking) || (this->_bootsRunning && this->CarrySword));
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::ShockPlayer(int32_t time_) -> void {
    (this->_bootsHolding = false);
    (this->_bootsRunning = false);
    (this->_bootsCounter = 0.0f);
    this->ReturnToIdle();
    (::ProjectZ::Game1::GameManager->UseShockEffect = true);
    if (::ProjectZ::InGame::Things::GameSettings::ScreenShake)
    {
        ::ProjectZ::Game1::GameManager->ShakeScreen(time_, 1.5f, 0.0f, 10.0f, 0.0f, 1, 1);
    }
    ::ProjectZ::Game1::GameManager->InflictDamage(4);
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::FreeTrappedPlayer() -> void {
    (this->_isTrapped = false);
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::TrapPlayer(bool disableItems) -> void {
    (this->_isTrapped = true);
    (this->_trappedDisableItems = disableItems);
    (this->_trapInteractionCount = 8);
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::StealShield() -> bool {
    {
        int32_t i = 0;
        for (; (i < 6); (i++))
        {
            if (((static_cast<::System::Object*>(::ProjectZ::Game1::GameManager->Equipment->at(i)) != static_cast<::System::Object*>(nullptr)) && ::System::String::op_Equality(::ProjectZ::Game1::GameManager->Equipment->at(i)->Name, __S(80))))
            {
                ::ProjectZ::Game1::GameManager->RemoveItem(__S(80), 1);
                ::ProjectZ::Game1::GameManager->SaveManager->RemoveString(__S(2869));
                (this->CarryShield = false);
                return true;
            }
        }
    }
    return false;
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::RotatePlayer() -> void {
    if ((!this->_isRotating))
    {
        (this->_rotateDirection = this->Direction);
        (this->_isRotating = true);
    }
    (this->_rotationCounter += ::ProjectZ::Game1::DeltaTime);
    if ((this->_rotationCounter > 133.0f))
    {
        (this->_rotationCounter -= 133.0f);
        (this->_rotateDirection = ((this->_rotateDirection + 1) % 4));
        ::System::String* shieldString = (this->CarryShield ? ((::ProjectZ::Game1::GameManager->ShieldLevel == 2) ? __S(2795) : __S(2796)) : __S(97));
        if ((this->IsChargingState() || this->_bootsRunning))
        {
            this->Animation->Play_s(::System::String::Concat(::System::String::Concat(__S(226), shieldString), ::System::ToStr(this->_rotateDirection)));
            this->PlayWeaponAnimation(__S(226), this->_rotateDirection);
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::StopRotating() -> void {
    (this->_wasRotating = this->_isRotating);
    (this->_isRotating = false);
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::SlowDown(float speed) -> void {
    if ((!this->IsJumpingState()))
    {
        (this->_currentWalkSpeed = speed);
    }
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::GroundStun(int32_t stunTime) -> void {
    if (((!this->IsJumpingState()) && this->_body->IsGrounded))
    {
        this->Stun(stunTime, false);
    }
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::StartGrab() -> void {
    (this->_isGrabbed = true);
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::EndGrab() -> void {
    (this->_isGrabbed = false);
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::StartThrow(::Microsoft::Xna::Framework::Vector3 direction) -> void {
    (this->_body->Velocity = direction);
    (this->_body->IsGrounded = false);
    (this->_body->JumpStartHeight = 0.0f);
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::Stun(int32_t stunTime, bool particle) -> void {
    if (this->IsDying())
    {
        return;
    }
    (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::InitStunned);
    (this->_stunnedParticles = particle);
    (this->_stunnedCounter = static_cast<float>(stunTime));
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::Knockout(::Microsoft::Xna::Framework::Vector2 direction, ::System::String* resetDoor) -> void {
    if ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Knockout))
    {
        return;
    }
    if (::ProjectZ::InGame::Map::Camera::get_ClassicMode())
    {
        (::ProjectZ::InGame::Map::Camera::SnapCameraTimer = 100.0f);
    }
    (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Knockout);
    (this->MapTransitionStart = ::System::Nullable<::Microsoft::Xna::Framework::Vector2>((::Microsoft::Xna::Framework::Vector2)(::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position())));
    (this->MapTransitionEnd = ::System::Nullable<::Microsoft::Xna::Framework::Vector2>((::Microsoft::Xna::Framework::Vector2)((::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() + (direction * 80.0f)))));
    (this->TransitionOutWalking = false);
    ::ProjectZ::InGame::GameSystems::MapTransitionSystem* transitionSystem = ::System::cast<::ProjectZ::InGame::GameSystems::MapTransitionSystem>(::ProjectZ::Game1::GameManager->GameSystems->get_Item(::System::TypeOf<::ProjectZ::InGame::GameSystems::MapTransitionSystem>()));
    transitionSystem->AppendMapChange_s_s_b_b_Color_b(this->Map->MapName, resetDoor, false, false, ::Microsoft::Xna::Framework::Color::get_White(), false);
    (transitionSystem->StartKnockoutTransition = true);
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::ReturnToIdle() -> void {
    if ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::FinalStand))
    {
        return;
    }
    if (this->_isRafting)
    {
        (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Rafting);
    }
    else
    {
        (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle);
    }
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::InitEnding() -> void {
    (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Sequence);
    this->Animation->Play_s(__S(2694));
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::IsDestroyableWall(::ProjectZ::Base::Box box) -> bool {
    this->_destroyableWallList->Clear();
    this->Map->Objects->GetComponentList(this->_destroyableWallList, static_cast<int32_t>((box).X), static_cast<int32_t>((box).Y), (static_cast<int32_t>((box).Width) + 1), (static_cast<int32_t>((box).Height) + 1), ::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Mask);
    ::ProjectZ::Base::Box collidingBox = ::ProjectZ::Base::Box::Empty;
    for (::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject : ::System::iter(*(this->_destroyableWallList)))
    {
        ::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent* collisionObject = dynamic_cast<::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent*>(gameObject->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index));
        if (collisionObject->Collision->Invoke(box, 0, 0, collidingBox))
        {
            if (((collisionObject->CollisionType & ::ProjectZ::InGame::Things::Values_CollisionTypes::Destroyable) != static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(0)))
            {
                return true;
            }
            ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonDoor* door{};
            if (((((door = dynamic_cast<::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonDoor*>(gameObject)) != nullptr)) && ((door->GetMode() == 1) || (door->GetMode() == 3))))
            {
                return true;
            }
        }
    }
    return false;
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::AlterMoveSpeed(float amount) -> void {
    float walkSpeedBase = 1.0f;
    float walkSpeedPoPBase = 1.25f;
    float bootsRunningSpeed = 2.0f;
    float swimSpeed = 0.5f;
    float swimSpeedA = 1.0f;
    float bootsMaxSpeed = 2.0f;
    float climbSpeed = 0.7f;
    float maxSwimSpeed2D = 0.5f;
    float flyingSpeed = 0.5f;
    (this->WalkSpeed = (walkSpeedBase + amount));
    (this->WalkSpeedPoP = (walkSpeedPoPBase + amount));
    (this->BootsRunningSpeed = (bootsRunningSpeed + amount));
    (this->SwimSpeed = (swimSpeed + amount));
    (this->SwimSpeedA = (swimSpeedA + amount));
    (this->_bootsMaxSpeed = (bootsMaxSpeed + amount));
    (this->ClimbSpeed = (climbSpeed + amount));
    (this->MaxSwimSpeed2D = (maxSwimSpeed2D + amount));
    (this->_flyingSpeed = (flyingSpeed + amount));
}

// ---- ObjEnemyRespawner.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjEnemyRespawner::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Things::ObjEnemyRespawner* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1510));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjEnemyRespawner::__ctor_Map_i_i_s_s(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* strSpawnObjectId, ::System::String* strSpawnParameter) -> ::ProjectZ::InGame::GameObjects::Things::ObjEnemyRespawner* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(0, 0, 16, 16));
    ::System::Array<::System::String*>* parameter = static_cast<::System::Array<::System::String*>*>(nullptr);
    if (!::System::String::op_Equality(strSpawnParameter, static_cast<::System::String*>(nullptr)))
    {
        (parameter = strSpawnParameter->Split((char16_t)46, static_cast<::System::StringSplitOptions>(0)));
        {
            int32_t i = 0;
            for (; (i < parameter->get_Length()); (i++))
            {
                (parameter->at(i) = parameter->at(i)->Replace(__S(90), __S(8)));
            }
        }
    }
    (this->_strSpawnObjectId = strSpawnObjectId);
    (this->_objParameter = ::ProjectZ::InGame::SaveLoad::MapData::GetParameter(strSpawnObjectId, parameter));
    if ((static_cast<::System::Object*>(this->_objParameter) != static_cast<::System::Object*>(nullptr)))
    {
        (this->_objParameter->at(1) = ::System::box<int32_t>(posX));
        (this->_objParameter->at(2) = ::System::box<int32_t>(posY));
    }
    (this->_lastFieldTime = this->Map->GetUpdateState_Vector2(this->EntityPosition->get_Position()));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1516, __t1, [__t1]() -> void { __t1->Update(); }); }()))));
    this->SpawnObject();
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjEnemyRespawner::Update() -> void {
    int32_t updateState = this->Map->GetUpdateState_Vector2(this->EntityPosition->get_Position());
    if ((((static_cast<::System::Object*>(this->_gameObject) == static_cast<::System::Object*>(nullptr)) || (static_cast<::System::Object*>(this->_gameObject->Map) != static_cast<::System::Object*>(nullptr))) || (this->_lastFieldTime >= updateState)))
    {
        (this->_lastFieldTime = updateState);
        return;
    }
    this->SpawnObject();
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjEnemyRespawner::SpawnObject() -> void {
    (this->_gameObject = ::ProjectZ::InGame::Map::ObjectManager::GetGameObject(this->Map, this->_strSpawnObjectId, this->_objParameter));
    if ((static_cast<::System::Object*>(this->_gameObject) != static_cast<::System::Object*>(nullptr)))
    {
        this->Map->Objects->SpawnObject_GameObject(this->_gameObject);
    }
}

// ---- ObjFog.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjFog::__ctor(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, float scale, float transparency) -> ::ProjectZ::InGame::GameObjects::Things::ObjFog* {
    this->fog_effects_disable = false;
    this->fog_color_red = 255;
    this->fog_color_grn = 255;
    this->fog_color_blu = 255;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    ::System::String* modFile = ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::get_PathLAHDMods(), __S(1532));
    ::ProjectZ::InGame::Things::ModFile::Parse(modFile, static_cast<::System::Object*>(this));
    (this->SprEditorImage = ::ProjectZ::InGame::Graphics::Resources::get_SprItem());
    (this->EditorIconSource = ::Microsoft::Xna::Framework::Rectangle(64, 168, 16, 16));
    int32_t height = static_cast<int32_t>((static_cast<float>(::ProjectZ::InGame::Graphics::Resources::SprFog->get_Height()) * scale));
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>((posY + height)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(0, (-height), static_cast<int32_t>((static_cast<float>(::ProjectZ::InGame::Graphics::Resources::SprFog->get_Width()) * scale)), height));
    (this->_color = ::Microsoft::Xna::Framework::Color(this->fog_color_red, this->fog_color_grn, this->fog_color_blu));
    (this->_position = ::Microsoft::Xna::Framework::Vector2(static_cast<float>(posX), static_cast<float>(posY)));
    (this->_scale = scale);
    (this->_transparency = transparency);
    (this->_timeOffset = ::ProjectZ::Game1::RandomNumber->Next(0, 5000));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1529, __t1, [__t1]() -> void { __t1->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent>())->__ctor_DrawTemplate_i_CPosition(([&]() { auto __t2 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)1530, __t2, [__t2](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t2->Draw(__a0); }); }()), ::ProjectZ::InGame::Things::Values::LayerTop, this->EntityPosition)));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjFog::Update() -> void {
    (this->_offset0 = ::Microsoft::Xna::Framework::Vector2((::System::MathF::Sin(static_cast<float>(((::ProjectZ::Game1::TotalGameTime + static_cast<double>(this->_timeOffset)) / 2000.0))) * 16.0f), (::System::MathF::Sin(static_cast<float>(((::ProjectZ::Game1::TotalGameTime + static_cast<double>(this->_timeOffset)) / 6000.0))) * 2.0f)));
    (this->_offset1 = ::Microsoft::Xna::Framework::Vector2((::System::MathF::Sin(static_cast<float>(((::ProjectZ::Game1::TotalGameTime + static_cast<double>(this->_timeOffset)) / 3250.0))) * 16.0f), (::System::MathF::Sin(static_cast<float>(((::ProjectZ::Game1::TotalGameTime + static_cast<double>(this->_timeOffset)) / 7500.0))) * 2.0f)));
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjFog::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    if (((this->fog_effects_disable || (!::ProjectZ::InGame::Things::GameSettings::FogEffects)) || ::ProjectZ::Game1::GameManager->UseShockEffect))
    {
        return;
    }
    ::Microsoft::Xna::Framework::Rectangle sourceRectangle = ::Microsoft::Xna::Framework::Rectangle(0, 0, ::ProjectZ::InGame::Graphics::Resources::SprFog->get_Width(), ::ProjectZ::InGame::Graphics::Resources::SprFog->get_Height());
    spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprFog, (this->_position + this->_offset0), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(sourceRectangle)), (this->_color * this->_transparency), 0.0f, ::Microsoft::Xna::Framework::Vector2::get_Zero(), this->_scale, static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0), 0.0f);
    spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprFog, (this->_position + this->_offset1), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(sourceRectangle)), (this->_color * this->_transparency), 0.0f, ::Microsoft::Xna::Framework::Vector2::get_Zero(), this->_scale, static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(3), 0.0f);
}

// ---- ObjKeyhole.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjKeyhole::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Things::ObjKeyhole* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1567));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjKeyhole::__ctor_Map_i_i_s_s_s_i_f_f_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* itemName, ::System::String* outputKey, ::System::String* strDialog, int32_t shakeTime, float shakeMax, float shakeSpeed, int32_t openTime) -> ::ProjectZ::InGame::GameObjects::Things::ObjKeyhole* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->_itemName = itemName);
    (this->_outputKey = outputKey);
    (this->_strDialog = strDialog);
    (this->_shakeTime = shakeTime);
    (this->_shakeMax = shakeMax);
    (this->_shakeSpeed = shakeSpeed);
    (this->_openTime = openTime);
    if (((::System::String::op_Equality(this->_itemName, static_cast<::System::String*>(nullptr)) || ::System::String::IsNullOrEmpty(this->_outputKey)) || ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(this->_outputKey), __S(73))))
    {
        (this->IsDead = true);
    }
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1562, __t1, [__t1]() -> void { __t1->Update(); }); }()))));
    ([&]() { auto __t2 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t3 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent* { auto __t5 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_f_f_f_f_f_f(static_cast<float>((posX + 3)), static_cast<float>((posY + 8)), 0.0f, 10.0f, 8.0f, 8.0f), ([&]() { auto __t4 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)1563, __t4, [__t4](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t4->OnPush(__a0, __a1); }); }())); (__t5->InertiaTime = 75); return __t5; }())); this->AddComponent(__t2, __t3); }());
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjKeyhole::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType pushType) -> bool {
    if ((((pushType == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact) || this->_isOpening) || ((direction).Y >= 0.0f)))
    {
        return false;
    }
    (this->_isPushed = true);
    if ((static_cast<::System::Object*>(::ProjectZ::Game1::GameManager->GetItem(this->_itemName)) == static_cast<::System::Object*>(nullptr)))
    {
        if (((!this->_wasPushed) && (!::ProjectZ::InGame::Things::GameSettings::NoHelperText)))
        {
            ::ProjectZ::Game1::GameManager->StartDialogPath(this->_strDialog);
        }
        return false;
    }
    this->Open();
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjKeyhole::Open() -> void {
    (this->_isOpening = true);
    ::ProjectZ::Game1::AudioManager->PauseMusic();
    (::ProjectZ::Game1::AudioManager->MusicLocked = true);
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1197), true, 1.0f, 0.0f, false, 0.0f);
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjKeyhole::Update() -> void {
    (this->_wasPushed = this->_isPushed);
    (this->_isPushed = false);
    if ((!this->_isOpening))
    {
        return;
    }
    ::ProjectZ::InGame::Map::MapManager::ObjLink->FreezePlayer();
    (::ProjectZ::Game1::GameManager->InGameOverlay->DisableInventoryToggle = true);
    (this->_counter += ::ProjectZ::Game1::DeltaTime);
    if (((!this->_rumbling) && (this->_counter > 500.0f)))
    {
        (this->_rumbling = true);
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1568), true, 1.0f, 0.0f, false, 0.0f);
        if (::ProjectZ::InGame::Things::GameSettings::ScreenShake)
        {
            ::ProjectZ::Game1::GameManager->ShakeScreen(this->_shakeTime, this->_shakeMax, 0.0f, this->_shakeSpeed, 0.0f, 1, 1);
        }
    }
    if ((this->_counter <= static_cast<float>(this->_openTime)))
    {
        return;
    }
    ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_outputKey, __S(73));
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    (::ProjectZ::Game1::AudioManager->MusicLocked = false);
    ::ProjectZ::Game1::AudioManager->ResumeMusic();
}

// ---- ObjMarinDisabler.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjMarinDisabler::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Things::ObjMarinDisabler* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(316));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjMarinDisabler::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Things::ObjMarinDisabler* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(0, 0, 16, 16));
    ::ProjectZ::InGame::GameObjects::NPCs::ObjMarin* marin = ::ProjectZ::InGame::Map::MapManager::ObjLink->GetMarin();
    if ((static_cast<::System::Object*>(marin) != static_cast<::System::Object*>(nullptr)))
    {
        marin->set_IsVisible(false);
    }
    return this;
}

// ---- ObjMovingPlatform.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjMovingPlatform::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Things::ObjMovingPlatform* {
    this->_collidingObjects = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1593));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjMovingPlatform::__ctor_Map_i_i_i_i_f_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, int32_t offsetX, int32_t offsetY, float state, int32_t time_, int32_t mode) -> ::ProjectZ::InGame::GameObjects::Things::ObjMovingPlatform* {
    this->_collidingObjects = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->ResetPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(0, 0, 32, 16));
    (this->CanReset = true);
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1599, __t1, [__t1]() -> void { __t1->Reset(); }); }()));
    (this->_sprite = ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(1593)));
    (this->_startPosition = ::Microsoft::Xna::Framework::Vector2(static_cast<float>(posX), static_cast<float>(posY)));
    (this->_endPosition = (this->_startPosition + ::Microsoft::Xna::Framework::Vector2(static_cast<float>(offsetX), static_cast<float>(offsetY))));
    (this->_state = (this->_startState = ((state / 2.0f) * static_cast<float>(time_))));
    (this->_dir = (this->_startDir = static_cast<float>(((state > static_cast<float>(time_)) ? -1 : 1))));
    (this->_time = time_);
    (this->_mode = mode);
    (this->_newPosition = this->_startPosition);
    (this->_returnCounter = 10000.0f);
    (this->_moveBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, 0.0f, -8.0f, 0.0f, 32.0f, 16.0f, 16.0f, false));
    (this->_collisionBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, 0.0f, 0.0f, 32.0f, 16.0f, 16.0f));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BoxCollisionComponent>())->__ctor(this->_collisionBox, static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(4097))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t2 = this; return ::System::Delegate<void()>::Method((intptr_t)1600, __t2, [__t2]() -> void { __t2->Update(); }); }()))));
    ([&]() { auto __t3 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index; auto __t4 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_spriteComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawSpriteComponent>())->__ctor_Texture2D_CPosition_Rectangle_Vector2_i(::ProjectZ::InGame::Graphics::Resources::get_SprObjects(), this->EntityPosition, this->_sprite->SourceRectangle, ::Microsoft::Xna::Framework::Vector2::get_Zero(), ::ProjectZ::InGame::Things::Values::LayerBottom))); this->AddComponent(__t3, __t4); }());
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjMovingPlatform::Reset() -> void {
    (this->_state = this->_startState);
    (this->_dir = this->_startDir);
    (this->_waitCounter = 0.0f);
    (this->_returnCounter = 10000.0f);
    (this->_isStandingOnTop = false);
    (this->_wasStandingOnTop = false);
    (this->_wasSinking = false);
    ((this->_spriteComponent->Sprite->SourceRectangle).Y = (this->_sprite->SourceRectangle).Y);
    float percentage = (static_cast<float>(((-::System::Math::Cos((static_cast<double>((this->_state / static_cast<float>(this->_time))) * 3.141592653589793))) + 1.0)) * 0.5f);
    (this->_newPosition = ((this->_mode == 0) ? ::Microsoft::Xna::Framework::Vector2::Lerp(this->_startPosition, this->_endPosition, percentage) : ::Microsoft::Xna::Framework::Vector2::Lerp(this->_startPosition, this->_endPosition, (this->_state / static_cast<float>(this->_time)))));
    this->EntityPosition->Set_Vector2(this->_newPosition);
    (this->_lastBox = this->_moveBox->Box);
    (this->_lastCollisionBox = this->_collisionBox->Box);
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjMovingPlatform::Update() -> void {
    (this->_lastBox = this->_moveBox->Box);
    (this->_lastCollisionBox = this->_collisionBox->Box);
    if ((this->_mode == 0))
    {
        this->UpdateMove0();
    }
    else
    {
        if ((this->_mode == 1))
        {
            this->UpdateMode1();
        }
        else
        {
            if ((this->_mode == 2))
            {
                this->UpdateMode2();
            }
        }
    }
    ::Microsoft::Xna::Framework::Vector2 bodyDirection = (this->_newPosition - this->EntityPosition->get_Position());
    this->EntityPosition->Set_Vector2(this->_newPosition);
    this->MoveBodies(bodyDirection);
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjMovingPlatform::UpdateMove0() -> void {
    if ((this->_waitCounter <= 0.0f))
    {
        (this->_state += ((::ProjectZ::Game1::DeltaTime - this->_waitCounter) * this->_dir));
        (this->_waitCounter = 0.0f);
    }
    else
    {
        (this->_waitCounter -= ::ProjectZ::Game1::DeltaTime);
    }
    if ((this->_state < 0.0f))
    {
        (this->_dir = (-this->_dir));
        (this->_state = 0.0f);
        (this->_waitCounter = 175.0f);
    }
    else
    {
        if ((this->_state > static_cast<float>(this->_time)))
        {
            (this->_dir = (-this->_dir));
            (this->_state = static_cast<float>(this->_time));
            (this->_waitCounter = 175.0f);
        }
    }
    float percentage = (static_cast<float>(((-::System::Math::Cos((static_cast<double>((this->_state / static_cast<float>(this->_time))) * 3.141592653589793))) + 1.0)) * 0.5f);
    (this->_newPosition = ::Microsoft::Xna::Framework::Vector2::Lerp(this->_startPosition, this->_endPosition, percentage));
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjMovingPlatform::UpdateReturn(bool isOccupied) -> void {
    if (::ProjectZ::InGame::Map::Camera::get_ClassicMode())
    {
        return;
    }
    if (isOccupied)
    {
        (this->_returnCounter = 10000.0f);
        return;
    }
    if ((this->_state <= 0.0f))
    {
        return;
    }
    if ((this->_returnCounter > 0.0f))
    {
        (this->_returnCounter -= ::ProjectZ::Game1::DeltaTime);
    }
    else
    {
        (this->_state = ::System::Math::Max((this->_state - (::ProjectZ::Game1::DeltaTime * 0.5f)), 0.0f));
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjMovingPlatform::Intersection() -> bool {
    return ((::ProjectZ::InGame::Map::MapManager::ObjLink->get_Body()->BodyBox->Box).Intersects(this->_moveBox->Box) && ::ProjectZ::InGame::Map::MapManager::ObjLink->get_Body()->IsGrounded);
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjMovingPlatform::IsStandingOnTop() -> bool {
    if ((!this->Intersection()))
    {
        return false;
    }
    return ((this->_state >= static_cast<float>(this->_time)) || (((::ProjectZ::InGame::Map::MapManager::ObjLink->get_Body()->BodyBox->Box).get_Left() >= (this->_moveBox->Box).get_Left()) && ((::ProjectZ::InGame::Map::MapManager::ObjLink->get_Body()->BodyBox->Box).get_Right() < (this->_moveBox->Box).get_Right())));
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjMovingPlatform::UpdateMode1() -> void {
    (this->_isStandingOnTop = this->IsStandingOnTop());
    if ((this->_isStandingOnTop && (this->_state < static_cast<float>(this->_time))))
    {
        if ((!this->_wasStandingOnTop))
        {
            ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1590), true, 1.0f, 0.0f, false, 0.0f);
        }
        (this->_state = ::System::Math::Min((this->_state + (::ProjectZ::Game1::DeltaTime * 0.5f)), static_cast<float>(this->_time)));
    }
    this->UpdateReturn(this->_isStandingOnTop);
    (this->_newPosition = ::Microsoft::Xna::Framework::Vector2::Lerp(this->_startPosition, this->_endPosition, (this->_state / static_cast<float>(this->_time))));
    (this->_wasStandingOnTop = this->_isStandingOnTop);
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjMovingPlatform::UpdateMode2() -> void {
    bool intersection = this->Intersection();
    (this->_isStandingOnTop = this->IsStandingOnTop());
    ((this->_spriteComponent->Sprite->SourceRectangle).Y = ((this->_sprite->SourceRectangle).Y + (intersection ? 16 : 0)));
    bool isSinking = (this->_isStandingOnTop && (::ProjectZ::InGame::Map::MapManager::ObjLink->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Carrying));
    if ((isSinking && (this->_state < static_cast<float>(this->_time))))
    {
        if ((!this->_wasSinking))
        {
            ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1590), true, 1.0f, 0.0f, false, 0.0f);
        }
        (this->_state = ::System::Math::Min((this->_state + (::ProjectZ::Game1::DeltaTime * 0.5f)), static_cast<float>(this->_time)));
    }
    this->UpdateReturn(this->_isStandingOnTop);
    (this->_newPosition = ::Microsoft::Xna::Framework::Vector2::Lerp(this->_startPosition, this->_endPosition, (this->_state / static_cast<float>(this->_time))));
    (this->_wasSinking = isSinking);
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjMovingPlatform::MoveBodies(::Microsoft::Xna::Framework::Vector2 direction) -> void {
    this->_collidingObjects->Clear();
    this->Map->Objects->GetComponentList(this->_collidingObjects, static_cast<int32_t>((this->_lastBox).get_Left()), (static_cast<int32_t>((this->_lastBox).get_Back()) - 8), static_cast<int32_t>((this->_lastBox).Width), static_cast<int32_t>((this->_lastBox).Height), ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Mask);
    for (::ProjectZ::InGame::GameObjects::Base::GameObject* collidingObject : ::System::iter(*(this->_collidingObjects)))
    {
        ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* body = ::System::cast<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>(collidingObject->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index));
        if ((((body->BodyBox->Box).get_Front() <= (this->_lastCollisionBox).get_Back()) && (body->BodyBox->Box).Intersects(this->_lastBox)))
        {
            ::Microsoft::Xna::Framework::Vector2 offset = ::Microsoft::Xna::Framework::Vector2::get_Zero();
            if (body->IsGrounded)
            {
                ::Microsoft::Xna::Framework::Vector2 add = ::Microsoft::Xna::Framework::Vector2::get_Zero();
                if (((::System::Math::Abs((body->VelocityTarget).X) < 0.1f) && (::System::Math::Abs((body->Velocity).X) < 0.1f)))
                {
                    float distance = ((body->Position->get_X() + (direction).X) - this->EntityPosition->get_X());
                    float distanceNormal = (static_cast<float>(static_cast<int32_t>(::System::Math::Round(static_cast<double>((distance * ::ProjectZ::InGame::Map::MapManager::Camera->Scale)), static_cast<::System::MidpointRounding>(1)))) / ::ProjectZ::InGame::Map::MapManager::Camera->Scale);
                    float dir = (distanceNormal - distance);
                    if ((static_cast<double>(::System::Math::Abs(dir)) > 0.005))
                    {
                        ((add).X += dir);
                    }
                }
                (offset = (direction + add));
                if (((direction).Y != 0.0f))
                {
                    ((offset).Y = ((this->_collisionBox->Box).get_Back() - (body->BodyBox->Box).get_Front()));
                }
            }
            else
            {
                if ((body->BodyBox->Box).Intersects(this->_collisionBox->Box))
                {
                    if (((direction).Y < 0.0f))
                    {
                        ((offset).Y = (((this->_collisionBox->Box).get_Back() - (body->BodyBox->Box).get_Front()) - 0.05f));
                    }
                    else
                    {
                        if (((direction).Y > 0.0f))
                        {
                            ((offset).Y = (((this->_collisionBox->Box).get_Back() - (body->BodyBox->Box).get_Front()) + 0.05f));
                        }
                    }
                }
            }
            if ((offset != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
            {
                ::ProjectZ::InGame::GameObjects::Base::Systems::SystemBody::MoveBody(body, offset, body->CollisionTypes, false, false, false);
                body->Position->NotifyListeners();
            }
        }
    }
}

// ---- ObjUpperLevel.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjUpperLevel::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Things::ObjUpperLevel* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1665));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjUpperLevel::__ctor_Map_i_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, int32_t level) -> ::ProjectZ::InGame::GameObjects::Things::ObjUpperLevel* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    this->Map->AddFieldState((posX / 16), (posY / 16), ((level == 1) ? ::ProjectZ::InGame::Map::MapStates_FieldStates::Level1 : ::ProjectZ::InGame::Map::MapStates_FieldStates::Level2));
    (this->IsDead = true);
    return this;
}

// ---- ObjWaterfallSound.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjWaterfallSound::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Things::ObjWaterfallSound* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1631));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjWaterfallSound::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Things::ObjWaterfallSound* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1684, __t1, [__t1]() -> void { __t1->Update(); }); }()))));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjWaterfallSound::Update() -> void {
    float distance = ((this->EntityPosition->get_Position() - ::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position())).Length();
    if ((distance < ::ProjectZ::InGame::GameObjects::Things::ObjWaterfallSound::_maxDistance))
    {
        (::ProjectZ::InGame::GameObjects::Things::ObjWaterfallSound::_maxDistance = distance);
        (::ProjectZ::InGame::GameObjects::Things::ObjWaterfallSound::_maxPosition = this->EntityPosition->get_Position());
    }
    if ((::ProjectZ::InGame::GameObjects::Things::ObjWaterfallSound::_lastTime == ::ProjectZ::Game1::TotalGameTime))
    {
        return;
    }
    (::ProjectZ::InGame::GameObjects::Things::ObjWaterfallSound::_lastTime = ::ProjectZ::Game1::TotalGameTime);
    (::ProjectZ::InGame::GameObjects::Things::ObjWaterfallSound::_soundTimer -= ::ProjectZ::Game1::DeltaTime);
    if ((::ProjectZ::InGame::GameObjects::Things::ObjWaterfallSound::_soundTimer < 0.0f))
    {
        (::ProjectZ::InGame::GameObjects::Things::ObjWaterfallSound::_soundTimer += static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(64, 80)));
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_Vector2_f(__S(1672), true, ::ProjectZ::InGame::GameObjects::Things::ObjWaterfallSound::_maxPosition, 128.0f);
        (::ProjectZ::InGame::GameObjects::Things::ObjWaterfallSound::_maxDistance = 3.4028235E+38f);
    }
}

// ---- CubicBezier.cs
auto ::ProjectZ::InGame::Graphics::CubicBezier::__ctor(int32_t dataCount, ::Microsoft::Xna::Framework::Vector2 firstPoint, ::Microsoft::Xna::Framework::Vector2 secondPoint) -> ::ProjectZ::InGame::Graphics::CubicBezier* {
    (this->_dataCount = dataCount);
    (this->Data = ::System::Array<float>::New(this->_dataCount));
    this->SetData(firstPoint, secondPoint);
    return this;
}

auto ::ProjectZ::InGame::Graphics::CubicBezier::SetData(::Microsoft::Xna::Framework::Vector2 firstPoint, ::Microsoft::Xna::Framework::Vector2 secondPoint) -> void {
    (this->_firstPoint = firstPoint);
    (this->_secondPoint = secondPoint);
    this->FillData();
}

auto ::ProjectZ::InGame::Graphics::CubicBezier::FillData() -> void {
    ::Microsoft::Xna::Framework::Vector2 lastValue = this->EvaluatePosition(0.0f);
    float dataSize = (1.0f / static_cast<float>((this->Data->get_Length() - 1)));
    float stepSize = ((1.0f / static_cast<float>(this->_dataCount)) / 2.0f);
    float position = stepSize;
    int32_t dataIndex = 0;
    {
        int32_t i = 0;
        for (; (i < this->Data->get_Length()); (i++))
        {
            (this->Data->at(i) = 0.0f);
        }
    }
    (this->Data->at((this->_dataCount - 1)) = 1.0f);
    while (true)
    {
        ::Microsoft::Xna::Framework::Vector2 newValue = this->EvaluatePosition(position);
        (position += stepSize);
        while (((newValue).X >= (static_cast<float>(dataIndex) * dataSize)))
        {
            float distance = ((newValue).X - (lastValue).X);
            float indexDistance = ((static_cast<float>(dataIndex) * dataSize) - (lastValue).X);
            float percentage = (indexDistance / distance);
            (this->Data->at(dataIndex) = (::Microsoft::Xna::Framework::Vector2::Lerp(lastValue, newValue, percentage)).Y);
            (dataIndex++);
        }
        (lastValue = newValue);
        if (((position >= 1.0f) || (dataIndex >= (this->Data->get_Length() - 1))))
        {
            break;
        }
    }
}

auto ::ProjectZ::InGame::Graphics::CubicBezier::EvaluateX(float x) -> float {
    (x = ::Microsoft::Xna::Framework::MathHelper::Clamp(x, 0.0f, 1.0f));
    int32_t index_ = static_cast<int32_t>((x * static_cast<float>((this->_dataCount - 1))));
    float dataSize = (1.0f / (static_cast<float>(this->_dataCount) - 1.0f));
    float percentage = (::System::fmod_(x, dataSize) / dataSize);
    float value = (this->Data->at(index_) * (1.0f - percentage));
    if ((index_ < (this->_dataCount - 1)))
    {
        (value += (this->Data->at((index_ + 1)) * percentage));
    }
    return value;
}

auto ::ProjectZ::InGame::Graphics::CubicBezier::EvaluatePosition(float time_) -> ::Microsoft::Xna::Framework::Vector2 {
    (time_ = ::Microsoft::Xna::Framework::MathHelper::Clamp(time_, 0.0f, 1.0f));
    ::Microsoft::Xna::Framework::Vector2 point = (((static_cast<float>(((3.0 * ::System::Math::Pow(static_cast<double>((1.0f - time_)), 2.0)) * static_cast<double>(time_))) * this->_firstPoint) + ((((3.0f * (1.0f - time_)) * time_) * time_) * this->_secondPoint)) + (static_cast<float>(::System::Math::Pow(static_cast<double>(time_), 3.0)) * ::Microsoft::Xna::Framework::Vector2::get_One()));
    return point;
}

// ---- SpriteShader.cs
auto ::ProjectZ::InGame::Graphics::SpriteShader::__ctor(::Microsoft::Xna::Framework::Graphics::Effect* effect) -> ::ProjectZ::InGame::Graphics::SpriteShader* {
    this->FloatParameter = ::System::gc_new<::System::Collections::Generic::Dictionary<::System::String*, float>>();
    this->Vector4Parameter = ::System::gc_new<::System::Collections::Generic::Dictionary<::System::String*, ::Microsoft::Xna::Framework::Vector4>>();
    (this->Effect = effect);
    return this;
}

auto ::ProjectZ::InGame::Graphics::SpriteShader::get_Item(::System::String* key) -> ::Microsoft::Xna::Framework::Vector4 {
    return this->Vector4Parameter->get_Item(key);
}

void ::ProjectZ::InGame::Graphics::SpriteShader::set_Item(::System::String* key, ::Microsoft::Xna::Framework::Vector4 value) {
    ([&]() { auto __v = value; this->Vector4Parameter->set_Item(key, __v); return __v; }());
}

// ---- InterfaceCanvas.cs
auto ::ProjectZ::InGame::Interface::InterfaceCanvas::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch, ::Microsoft::Xna::Framework::Vector2 drawPosition, float scale, float transparency) -> void {
    this->::ProjectZ::InGame::Interface::InterfaceElement::Draw(spriteBatch, drawPosition, scale, transparency);
    { auto __t1 = this->InsideElement; if (__t1 != nullptr) { __t1->Draw(spriteBatch, drawPosition, scale, transparency); } };
}

// ---- InterfaceGravityLayout.cs
auto ::ProjectZ::InGame::Interface::InterfaceGravityLayout::__ctor() -> ::ProjectZ::InGame::Interface::InterfaceGravityLayout* {
    this->Elements = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::Interface::InterfaceElement*>>();
    this->::ProjectZ::InGame::Interface::InterfaceElement::__ctor();
    (this->Selectable = true);
    return this;
}

auto ::ProjectZ::InGame::Interface::InterfaceGravityLayout::Update() -> void {
    this->::ProjectZ::InGame::Interface::InterfaceElement::Update();
    for (::ProjectZ::InGame::Interface::InterfaceElement* element : ::System::iter(*(this->Elements)))
    {
        element->Update();
    }
}

auto ::ProjectZ::InGame::Interface::InterfaceGravityLayout::Deselect(bool animate) -> void {
    for (::ProjectZ::InGame::Interface::InterfaceElement* element : ::System::iter(*(this->Elements)))
    {
        if (element->Selectable)
        {
            element->Deselect(animate);
        }
    }
    this->::ProjectZ::InGame::Interface::InterfaceElement::Deselect(animate);
}

auto ::ProjectZ::InGame::Interface::InterfaceGravityLayout::AddElement(::ProjectZ::InGame::Interface::InterfaceElement* element) -> ::ProjectZ::InGame::Interface::InterfaceElement* {
    (this->Recalculate = true);
    this->Elements->Add(element);
    return element;
}

auto ::ProjectZ::InGame::Interface::InterfaceGravityLayout::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch, ::Microsoft::Xna::Framework::Vector2 drawPosition, float scale, float transparency) -> void {
    if (this->Recalculate)
    {
        this->CalculatePosition();
    }
    this->::ProjectZ::InGame::Interface::InterfaceElement::Draw(spriteBatch, drawPosition, scale, transparency);
    for (::ProjectZ::InGame::Interface::InterfaceElement* element : ::System::iter(*(this->Elements)))
    {
        element->Draw(spriteBatch, (((element->Position).ToVector2() * scale) + drawPosition), scale, transparency);
    }
}

auto ::ProjectZ::InGame::Interface::InterfaceGravityLayout::CalculatePosition() -> void {
    (this->Recalculate = false);
    int32_t centerX = ((this->Size).X / 2);
    int32_t centerY = ((this->Size).Y / 2);
    int32_t left = 0;
    int32_t right = (this->Size).X;
    for (::ProjectZ::InGame::Interface::InterfaceElement* element : ::System::iter(*(this->Elements)))
    {
        if (element->ChangeUp)
        {
            element->CalculatePosition();
        }
        ::Microsoft::Xna::Framework::Point elementPosition = ::Microsoft::Xna::Framework::Point::get_Zero();
        if ((element->Gravity == ::ProjectZ::InGame::Interface::InterfaceElement_Gravities::Center))
        {
            (elementPosition = ::Microsoft::Xna::Framework::Point((centerX - ((element->Size).X / 2)), (centerY - ((element->Size).Y / 2))));
        }
        else
        {
            if ((element->Gravity == ::ProjectZ::InGame::Interface::InterfaceElement_Gravities::Left))
            {
                (elementPosition = ::Microsoft::Xna::Framework::Point((left + (element->Margin).X), (centerY - ((element->Size).Y / 2))));
                (left += ((element->Size).X + ((element->Margin).X * 2)));
            }
            else
            {
                if ((element->Gravity == ::ProjectZ::InGame::Interface::InterfaceElement_Gravities::Right))
                {
                    (elementPosition = ::Microsoft::Xna::Framework::Point(((right - (element->Size).X) - (element->Margin).X), (centerY - ((element->Size).Y / 2))));
                    (left += ((element->Size).X + ((element->Margin).X * 2)));
                }
            }
        }
        (element->Position = elementPosition);
    }
}

// ---- InterfacePage.cs
auto ::ProjectZ::InGame::Interface::InterfacePage::OnLoad(::System::Collections::Generic::Dictionary<::System::String*, ::System::Object*>* intent) -> void {
}

auto ::ProjectZ::InGame::Interface::InterfacePage::OnPop(::System::Collections::Generic::Dictionary<::System::String*, ::System::Object*>* intent) -> void {
}

auto ::ProjectZ::InGame::Interface::InterfacePage::OnReturn(::System::Collections::Generic::Dictionary<::System::String*, ::System::Object*>* intent) -> void {
}

auto ::ProjectZ::InGame::Interface::InterfacePage::Update(::ProjectZ::InGame::Controls::CButtons pressedButtons, ::Microsoft::Xna::Framework::GameTime* gameTime) -> void {
    { auto __t1 = this->PageLayout; if (__t1 != nullptr) { __t1->PressedButton(pressedButtons); } };
    { auto __t2 = this->PageLayout; if (__t2 != nullptr) { __t2->Update(); } };
}

auto ::ProjectZ::InGame::Interface::InterfacePage::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch, ::Microsoft::Xna::Framework::Vector2 position, float scale, float transparency) -> void {
    { auto __t1 = this->PageLayout; if (__t1 != nullptr) { __t1->Draw(spriteBatch, position, scale, transparency); } };
}

auto ::ProjectZ::InGame::Interface::InterfacePage::OnResize_0() -> void {
}

auto ::ProjectZ::InGame::Interface::InterfacePage::OnResize_i_i(int32_t newWidth, int32_t newHeight) -> void {
}

// ---- TileMap.cs
auto ::ProjectZ::InGame::Map::TileMap::SetTileset(::Microsoft::Xna::Framework::Graphics::Texture2D* sprTileset, int32_t tileSize) -> void {
    (this->SprTileset = sprTileset);
    (this->SprTilesetBlur = ::ProjectZ::InGame::Graphics::Resources::SprBlurTileset);
    (this->TileSize = tileSize);
    (this->AtlasTileSize = (tileSize + 2));
    (this->TileCountX = (::ProjectZ::InGame::Graphics::HdTexture::LogicalWidth(this->SprTileset) / this->AtlasTileSize));
    (this->TileCountY = (::ProjectZ::InGame::Graphics::HdTexture::LogicalHeight(this->SprTileset) / this->AtlasTileSize));
}

auto ::ProjectZ::InGame::Map::TileMap::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    if ((static_cast<::System::Object*>(this->ArrayTileMap) == static_cast<::System::Object*>(nullptr)))
    {
        return;
    }
    spriteBatch->Begin(static_cast<::Microsoft::Xna::Framework::Graphics::SpriteSortMode>(0), static_cast<::Microsoft::Xna::Framework::Graphics::BlendState*>(nullptr), ((::ProjectZ::InGame::Map::MapManager::Camera->Scale >= 1.0f) ? ::Microsoft::Xna::Framework::Graphics::SamplerState::PointClamp : ::Microsoft::Xna::Framework::Graphics::SamplerState::AnisotropicWrap), static_cast<::Microsoft::Xna::Framework::Graphics::DepthStencilState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::RasterizerState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::Effect*>(nullptr), ::System::Nullable<::Microsoft::Xna::Framework::Matrix>((::Microsoft::Xna::Framework::Matrix)(::ProjectZ::InGame::Map::MapManager::Camera->get_TransformMatrix())));
    {
        int32_t i = 0;
        for (; (i < (this->ArrayTileMap->GetLength(2) - (this->BlurLayer ? 1 : 0))); (i++))
        {
            this->DrawTileLayer(spriteBatch, this->SprTileset, i, 0);
        }
    }
    spriteBatch->End();
}

auto ::ProjectZ::InGame::Map::TileMap::DrawTileLayer(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch, ::Microsoft::Xna::Framework::Graphics::Texture2D* tileset, int32_t layer, int32_t padding) -> void {
    int32_t halfWidth = (::ProjectZ::Game1::RenderWidth / 2);
    int32_t halfHeight = (::ProjectZ::Game1::RenderHeight / 2);
    int32_t tileSize = ::ProjectZ::InGame::Things::Values::TileSize;
    ::ProjectZ::InGame::Map::Camera* camera = ::ProjectZ::InGame::Map::MapManager::Camera;
    int32_t startX = ::System::Math::Max(0, (static_cast<int32_t>((static_cast<float>((camera->get_X() - halfWidth)) / (camera->Scale * static_cast<float>(tileSize)))) - padding));
    int32_t startY = ::System::Math::Max(0, (static_cast<int32_t>((static_cast<float>((camera->get_Y() - halfHeight)) / (camera->Scale * static_cast<float>(tileSize)))) - padding));
    int32_t endX = ::System::Math::Min(this->ArrayTileMap->GetLength(0), ((static_cast<int32_t>((static_cast<float>((camera->get_X() + halfWidth)) / (camera->Scale * static_cast<float>(tileSize)))) + 1) + padding));
    int32_t endY = ::System::Math::Min(this->ArrayTileMap->GetLength(1), ((static_cast<int32_t>((static_cast<float>((camera->get_Y() + halfHeight)) / (camera->Scale * static_cast<float>(tileSize)))) + 1) + padding));
    int32_t tilesPerRow = (::ProjectZ::InGame::Graphics::HdTexture::LogicalWidth(tileset) / this->AtlasTileSize);
    // Hand-optimized on top of the transpiled loop (same tiles, same order): the tile array
    // is range-checked once for the visible window instead of twice per tile, and the
    // sprite goes straight to SpriteBatch::quad, which is what
    // Draw(tileset, Rectangle, Rectangle?, Color) ends up calling for an unrotated sprite.
    if (((startX >= endX) || (startY >= endY) || (tilesPerRow <= 0)))
    {
        return;
    }
    auto* tileMap = this->ArrayTileMap;
    (void)tileMap->at(startX, startY, layer);
    (void)tileMap->at((endX - 1), (endY - 1), layer);
    const int32_t* tiles = tileMap->data.data();
    const size_t dimY = (size_t)tileMap->GetLength(1);
    const size_t dimZ = (size_t)tileMap->GetLength(2);
    const int32_t atlasTileSize = this->AtlasTileSize;
    const float size = static_cast<float>(tileSize);
    const ::Microsoft::Xna::Framework::Color white = ::Microsoft::Xna::Framework::Color::get_White();
    for (int32_t y = startY; (y < endY); (y++))
    {
        const float dstY = static_cast<float>((y * tileSize));
        for (int32_t x = startX; (x < endX); (x++))
        {
            int32_t tileIndex = tiles[((((size_t)x * dimY) + (size_t)y) * dimZ) + (size_t)layer];
            if ((tileIndex >= 0))
            {
                int32_t srcX = (((tileIndex % tilesPerRow) * atlasTileSize) + 1);
                int32_t srcY = (((tileIndex / tilesPerRow) * atlasTileSize) + 1);
                spriteBatch->quad(tileset, static_cast<float>(srcX), static_cast<float>(srcY), size, size, static_cast<float>((x * tileSize)), dstY, size, size, 0.0f, 0.0f, 0.0f, white, 0);
            }
        }
    }
}

auto ::ProjectZ::InGame::Map::TileMap::DrawBlurLayer(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    if ((static_cast<::System::Object*>(this->ArrayTileMap) == static_cast<::System::Object*>(nullptr)))
    {
        return;
    }
    this->DrawTileLayer(spriteBatch, this->SprTilesetBlur, (this->ArrayTileMap->GetLength(2) - 1), 1);
}

// ---- InventoryOverlay.cs
auto ::ProjectZ::InGame::Overlay::InventoryOverlay::__ctor(int32_t width, int32_t height) -> ::ProjectZ::InGame::Overlay::InventoryOverlay* {
    this->_background0 = ::Microsoft::Xna::Framework::Rectangle(0, 0, 268, 24);
    this->_background1 = ::Microsoft::Xna::Framework::Rectangle(0, 26, 268, 182);
    this->_keyRectangle = ::Microsoft::Xna::Framework::Rectangle(94, 6, 20, 114);
    this->_keyPositions = ::System::Array<::Microsoft::Xna::Framework::Rectangle>::New(5);
    this->_relictsRectangle = ::Microsoft::Xna::Framework::Rectangle(118, 6, 144, 22);
    this->_relictPosition = ::Microsoft::Xna::Framework::Point(123, 9);
    this->_relicOffsets = ::System::Array<::Microsoft::Xna::Framework::Rectangle>::New(8);
    this->_ocarinaFaces = ::System::Array<::ProjectZ::InGame::Graphics::DictAtlasEntry*>::New(3);
    this->_heartsPosition = ::Microsoft::Xna::Framework::Point(6, 5);
    this->_tradeStuffRectangle = ::Microsoft::Xna::Framework::Rectangle(6, 6, 84, 22);
    this->_tunicRectangle = ::Microsoft::Xna::Framework::Rectangle(180, 31, 16, 15);
    this->_tunicColorRectangle = ::Microsoft::Xna::Framework::Rectangle(198, 37, 14, 10);
    this->_heartPiecesRectangle = ::Microsoft::Xna::Framework::Rectangle(4, 72, 16, 14);
    this->_itemRecMargin = ::Microsoft::Xna::Framework::Point(0, 0);
    this->_itemsRectangle = ::Microsoft::Xna::Framework::Rectangle(6, 124, 108, 52);
    (this->_width = static_cast<int32_t>((static_cast<float>(width) * this->get__scale())));
    (this->_height = static_cast<int32_t>((static_cast<float>(height) * this->get__scale())));
    (this->_rubeePosition = ::Microsoft::Xna::Framework::Point(((width - (::ProjectZ::InGame::Graphics::ItemDrawHelper::RubeeSize).X) - 6), 10));
    int32_t blockPosition = 97;
    (this->_tunicPosition = ::Microsoft::Xna::Framework::Point(blockPosition, 5));
    (this->_heartPiecePosition = ([&]() { auto __t1 = (blockPosition += 34); auto __t2 = 6; return ::Microsoft::Xna::Framework::Point(__t1, __t2); }()));
    (this->_flipperRectangle = ([&]() { auto __t3 = (blockPosition += 18); auto __t4 = 0; auto __t5 = 12; auto __t6 = (this->_background0).Height; return ::Microsoft::Xna::Framework::Rectangle(__t3, __t4, __t5, __t6); }()));
    (this->_potionRectangle = ([&]() { auto __t7 = (blockPosition += 12); auto __t8 = 0; auto __t9 = 12; auto __t10 = (this->_background0).Height; return ::Microsoft::Xna::Framework::Rectangle(__t7, __t8, __t9, __t10); }()));
    {
        int32_t i = 0;
        for (; (i < 5); (i++))
        {
            (this->_keyPositions->at(i) = ::Microsoft::Xna::Framework::Rectangle(96, (12 + (i * 21)), 16, 16));
        }
    }
    {
        int32_t i = 0;
        for (; (i < 8); (i++))
        {
            (this->_relicOffsets->at(i) = ::Microsoft::Xna::Framework::Rectangle((i * 17), 0, 16, 16));
        }
    }
    (this->_ocarinaFaces->at(0) = ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(108)));
    (this->_ocarinaFaces->at(1) = ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(109)));
    (this->_ocarinaFaces->at(2) = ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(110)));
    this->UpdateButtonLayout(::ProjectZ::InGame::Things::GameSettings::SixButtons);
    return this;
}

auto ::ProjectZ::InGame::Overlay::InventoryOverlay::UpdateButtonLayout(bool sixButtons) -> void {
    if (sixButtons)
    {
        ::Microsoft::Xna::Framework::Point pos = ::Microsoft::Xna::Framework::Point(8, 2);
        (this->_itemSlots = ::System::Array<::Microsoft::Xna::Framework::Rectangle>::Of({::Microsoft::Xna::Framework::Rectangle((((::ProjectZ::InGame::Overlay::InventoryOverlay::RecItemselection).Width + ((pos).X / 2)) - ((::ProjectZ::InGame::Overlay::InventoryOverlay::RecItemselection).Width / 2)), (((::ProjectZ::InGame::Overlay::InventoryOverlay::RecItemselection).Height * 2) + ((pos).Y * 2)), (::ProjectZ::InGame::Overlay::InventoryOverlay::RecItemselection).Width, (::ProjectZ::InGame::Overlay::InventoryOverlay::RecItemselection).Height), ::Microsoft::Xna::Framework::Rectangle(((::ProjectZ::InGame::Overlay::InventoryOverlay::RecItemselection).Width + (pos).X), ((::ProjectZ::InGame::Overlay::InventoryOverlay::RecItemselection).Height + (pos).Y), (::ProjectZ::InGame::Overlay::InventoryOverlay::RecItemselection).Width, (::ProjectZ::InGame::Overlay::InventoryOverlay::RecItemselection).Height), ::Microsoft::Xna::Framework::Rectangle(0, ((::ProjectZ::InGame::Overlay::InventoryOverlay::RecItemselection).Height + (pos).Y), (::ProjectZ::InGame::Overlay::InventoryOverlay::RecItemselection).Width, (::ProjectZ::InGame::Overlay::InventoryOverlay::RecItemselection).Height), ::Microsoft::Xna::Framework::Rectangle((((::ProjectZ::InGame::Overlay::InventoryOverlay::RecItemselection).Width + ((pos).X / 2)) - ((::ProjectZ::InGame::Overlay::InventoryOverlay::RecItemselection).Width / 2)), 0, (::ProjectZ::InGame::Overlay::InventoryOverlay::RecItemselection).Width, (::ProjectZ::InGame::Overlay::InventoryOverlay::RecItemselection).Height), ::Microsoft::Xna::Framework::Rectangle(0, ((-(::ProjectZ::InGame::Overlay::InventoryOverlay::RecItemselection).Height) - (pos).Y), (::ProjectZ::InGame::Overlay::InventoryOverlay::RecItemselection).Width, (::ProjectZ::InGame::Overlay::InventoryOverlay::RecItemselection).Height), ::Microsoft::Xna::Framework::Rectangle(((::ProjectZ::InGame::Overlay::InventoryOverlay::RecItemselection).Width + (pos).X), ((-(::ProjectZ::InGame::Overlay::InventoryOverlay::RecItemselection).Height) - (pos).Y), (::ProjectZ::InGame::Overlay::InventoryOverlay::RecItemselection).Width, (::ProjectZ::InGame::Overlay::InventoryOverlay::RecItemselection).Height)}));
        { auto* __s = this->_itemSlots; std::swap(__s->at(0), __s->at(1)); std::swap(__s->at(2), __s->at(3)); }   // 3DS port (hand edit) [abxy]: Nintendo diamond (X top, Y left, A right, B bottom); slots stay A,B,X,Y
        (this->_itemSlotWidth = 3);
        (this->_itemSlotsPosition = ::Microsoft::Xna::Framework::Point(14, 55));
        (this->_itemRectangleSize = ::Microsoft::Xna::Framework::Point(36, 26));
        (this->_equipmentPosition = ::Microsoft::Xna::Framework::Point(6, 124));
    }
    else
    {
        ::Microsoft::Xna::Framework::Point pos = ::Microsoft::Xna::Framework::Point(8, 5);
        (this->_itemSlots = ::System::Array<::Microsoft::Xna::Framework::Rectangle>::Of({::Microsoft::Xna::Framework::Rectangle((((::ProjectZ::InGame::Overlay::InventoryOverlay::RecItemselection).Width + ((pos).X / 2)) - ((::ProjectZ::InGame::Overlay::InventoryOverlay::RecItemselection).Width / 2)), (((::ProjectZ::InGame::Overlay::InventoryOverlay::RecItemselection).Height * 2) + ((pos).Y * 2)), (::ProjectZ::InGame::Overlay::InventoryOverlay::RecItemselection).Width, (::ProjectZ::InGame::Overlay::InventoryOverlay::RecItemselection).Height), ::Microsoft::Xna::Framework::Rectangle(((::ProjectZ::InGame::Overlay::InventoryOverlay::RecItemselection).Width + (pos).X), ((::ProjectZ::InGame::Overlay::InventoryOverlay::RecItemselection).Height + (pos).Y), (::ProjectZ::InGame::Overlay::InventoryOverlay::RecItemselection).Width, (::ProjectZ::InGame::Overlay::InventoryOverlay::RecItemselection).Height), ::Microsoft::Xna::Framework::Rectangle(0, ((::ProjectZ::InGame::Overlay::InventoryOverlay::RecItemselection).Height + (pos).Y), (::ProjectZ::InGame::Overlay::InventoryOverlay::RecItemselection).Width, (::ProjectZ::InGame::Overlay::InventoryOverlay::RecItemselection).Height), ::Microsoft::Xna::Framework::Rectangle((((::ProjectZ::InGame::Overlay::InventoryOverlay::RecItemselection).Width + ((pos).X / 2)) - ((::ProjectZ::InGame::Overlay::InventoryOverlay::RecItemselection).Width / 2)), 0, (::ProjectZ::InGame::Overlay::InventoryOverlay::RecItemselection).Width, (::ProjectZ::InGame::Overlay::InventoryOverlay::RecItemselection).Height)}));
        { auto* __s = this->_itemSlots; std::swap(__s->at(0), __s->at(1)); std::swap(__s->at(2), __s->at(3)); }   // 3DS port (hand edit) [abxy]: Nintendo diamond (X top, Y left, A right, B bottom); slots stay A,B,X,Y
        (this->_itemSlotWidth = 4);
        (this->_itemSlotsPosition = ::Microsoft::Xna::Framework::Point(14, 41));
        (this->_itemRectangleSize = ::Microsoft::Xna::Framework::Point(27, 26));
        (this->_equipmentPosition = ::Microsoft::Xna::Framework::Point(6, 123));
    }
    (this->_itemSlotString = ::System::Array<::System::String*>::New(this->_itemSlots->get_Length()));
    (::ProjectZ::InGame::Things::Values::HandItemSlots = this->_itemSlots->get_Length());
}

auto ::ProjectZ::InGame::Overlay::InventoryOverlay::ResolutionChanged() -> void {
    (this->_width = ::ProjectZ::Game1::WindowWidth);
    (this->_height = ::ProjectZ::Game1::WindowHeight);
    this->UpdateRenderTarget();
}

auto ::ProjectZ::InGame::Overlay::InventoryOverlay::UpdateRenderTarget() -> void {
    if ((((static_cast<::System::Object*>(this->_renderTarget) == static_cast<::System::Object*>(nullptr)) || (this->_renderTarget->get_Width() != this->_width)) || (this->_renderTarget->get_Height() != this->_height)))
    {
        { auto __t1 = this->_renderTarget; if (__t1 != nullptr) { __t1->Dispose(); } };
        (this->_renderTarget = ::System::gc_new<::Microsoft::Xna::Framework::Graphics::RenderTarget2D>(::ProjectZ::Game1::Graphics->get_GraphicsDevice(), this->_width, this->_height));
    }
}

auto ::ProjectZ::InGame::Overlay::InventoryOverlay::DisposeRenderTargets() -> void {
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

auto ::ProjectZ::InGame::Overlay::InventoryOverlay::UpdateMenu() -> void {
    {
        int32_t i = 0;
        for (; (i < this->_itemSlots->get_Length()); (i++))
        {
            if (::ProjectZ::InGame::Controls::ControlHandler::ButtonPressed(static_cast<::ProjectZ::InGame::Controls::CButtons>((16.0 * ::System::Math::Pow(2.0, static_cast<double>(i)))), false))
            {
                ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(39), true, 1.0f, 0.0f, false, 0.0f);
                ::ProjectZ::Game1::GameManager->ChangeItem(i, (this->_selectedItemSlot + ::ProjectZ::InGame::Things::Values::HandItemSlots));
            }
        }
    }
    int32_t selectionOffset = 0;
    ::Microsoft::Xna::Framework::Vector2 direction = ::ProjectZ::InGame::Controls::ControlHandler::GetMoveVector2();
    if (((direction).Length() > 0.0f))
    {
        (this->_selectionCounter -= ::ProjectZ::Game1::DeltaTime);
        if (((this->_selectionCounter <= 0.0f) || (!this->_selectionButtonPressed)))
        {
            (this->_selectionCounter += 125.0f);
            int32_t dir = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::GetDirection(direction, 3.926991f);
            if ((dir == 0))
            {
                (selectionOffset -= 1);
            }
            else
            {
                if ((dir == 1))
                {
                    (selectionOffset -= this->_itemSlotWidth);
                }
                else
                {
                    if ((dir == 2))
                    {
                        (selectionOffset += 1);
                    }
                    else
                    {
                        if ((dir == 3))
                        {
                            (selectionOffset += this->_itemSlotWidth);
                        }
                    }
                }
            }
            ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(41), true, 1.0f, 0.0f, false, 0.0f);
        }
        (this->_selectionButtonPressed = true);
    }
    else
    {
        (this->_selectionButtonPressed = false);
        (this->_selectionCounter = 125.0f);
    }
    ::ProjectZ::InGame::Things::GameItemCollected* selectedItem = ::ProjectZ::Game1::GameManager->Equipment->at((::ProjectZ::InGame::Things::Values::HandItemSlots + this->_selectedItemSlot));
    if (((static_cast<::System::Object*>(selectedItem) != static_cast<::System::Object*>(nullptr)) && ::System::String::op_Equality(selectedItem->Name, __S(111))))
    {
        if ((((selectionOffset == -1) || (selectionOffset == 1)) && this->MoveOcarinaSelection(selectionOffset)))
        {
            (selectionOffset = 0);
        }
    }
    (this->_selectedItemSlot += selectionOffset);
    int32_t slots = (12 - this->_itemSlots->get_Length());
    if ((this->_selectedItemSlot < 0))
    {
        (this->_selectedItemSlot += slots);
    }
    if ((this->_selectedItemSlot >= slots))
    {
        (this->_selectedItemSlot = (this->_selectedItemSlot % slots));
    }
}

auto ::ProjectZ::InGame::Overlay::InventoryOverlay::MoveOcarinaSelection(int32_t direction) -> bool {
    int32_t previousSong = ::ProjectZ::Game1::GameManager->SelectedOcarinaSong;
    {
        int32_t i = 0;
        for (; (i < ::ProjectZ::Game1::GameManager->Equipment->get_Length()); (i++))
        {
            (::ProjectZ::Game1::GameManager->SelectedOcarinaSong += direction);
            if (((::ProjectZ::Game1::GameManager->SelectedOcarinaSong < 0) || (::ProjectZ::Game1::GameManager->SelectedOcarinaSong >= this->_ocarinaFaces->get_Length())))
            {
                (::ProjectZ::Game1::GameManager->SelectedOcarinaSong = previousSong);
                return false;
            }
            if (((::ProjectZ::Game1::GameManager->SelectedOcarinaSong != -1) && (::ProjectZ::Game1::GameManager->OcarinaSongs->at(::ProjectZ::Game1::GameManager->SelectedOcarinaSong) == 1)))
            {
                return (::ProjectZ::Game1::GameManager->SelectedOcarinaSong != previousSong);
            }
        }
    }
    (::ProjectZ::Game1::GameManager->SelectedOcarinaSong = -1);
    return false;
}

auto ::ProjectZ::InGame::Overlay::InventoryOverlay::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch, ::Microsoft::Xna::Framework::Rectangle drawPosition, ::Microsoft::Xna::Framework::Color color) -> void {
    if ((static_cast<::System::Object*>(this->_renderTarget) == static_cast<::System::Object*>(nullptr)))
    {
        return;
    }
    ::Microsoft::Xna::Framework::Rectangle destRect = ::Microsoft::Xna::Framework::Rectangle((drawPosition).X, (drawPosition).Y, this->_renderTarget->get_Width(), this->_renderTarget->get_Height());
    spriteBatch->Draw(static_cast<::Microsoft::Xna::Framework::Graphics::Texture2D*>(this->_renderTarget), destRect, color);
}

auto ::ProjectZ::InGame::Overlay::InventoryOverlay::DrawRT(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    ::Microsoft::Xna::Framework::Graphics::GraphicsDevice* device = ::ProjectZ::Game1::Graphics->get_GraphicsDevice();
    device->SetRenderTarget(this->_renderTarget);
    device->Clear(::Microsoft::Xna::Framework::Color::get_Transparent());
    ::ProjectZ::InGame::Graphics::Resources::RoundedCornerEffect->get_Parameters()->get_Item(__S(13))->SetValue((1.0f * this->get__scale()));
    ::ProjectZ::InGame::Graphics::Resources::RoundedCornerEffect->get_Parameters()->get_Item(__S(14))->SetValue(3.0f);
    spriteBatch->Begin(static_cast<::Microsoft::Xna::Framework::Graphics::SpriteSortMode>(1), static_cast<::Microsoft::Xna::Framework::Graphics::BlendState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::SamplerState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::DepthStencilState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::RasterizerState*>(nullptr), ::ProjectZ::InGame::Graphics::Resources::RoundedCornerEffect, ::System::Nullable<::Microsoft::Xna::Framework::Matrix>((::Microsoft::Xna::Framework::Matrix)(::Microsoft::Xna::Framework::Matrix::CreateScale(this->get__scale()))));
    bool skipCustomAlpha = ((!::ProjectZ::Game1::GameManager->InGameOverlay->get_UserCustomAlpha()) || ::ProjectZ::InGame::Things::GameSettings::DisableUiBlur);
    ::Microsoft::Xna::Framework::Color backColorTop = (skipCustomAlpha ? ::Microsoft::Xna::Framework::Color(::ProjectZ::Game1::GameManager->InGameOverlay->InventoryBackgroundColorTop, 1.0f) : ::ProjectZ::Game1::GameManager->InGameOverlay->InventoryBackgroundColorTop);
    ::Microsoft::Xna::Framework::Color backColorBot = (skipCustomAlpha ? ::Microsoft::Xna::Framework::Color(::ProjectZ::Game1::GameManager->InGameOverlay->InventoryBackgroundColorBot, 1.0f) : ::ProjectZ::Game1::GameManager->InGameOverlay->InventoryBackgroundColorBot);
    ::ProjectZ::InGame::Graphics::Resources::RoundedCornerEffect->get_Parameters()->get_Item(__S(11))->SetValue((this->_background0).Width);
    ::ProjectZ::InGame::Graphics::Resources::RoundedCornerEffect->get_Parameters()->get_Item(__S(12))->SetValue((this->_background0).Height);
    spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprWhite, this->_background0, backColorTop);
    ::ProjectZ::InGame::Graphics::Resources::RoundedCornerEffect->get_Parameters()->get_Item(__S(11))->SetValue((this->_background1).Width);
    ::ProjectZ::InGame::Graphics::Resources::RoundedCornerEffect->get_Parameters()->get_Item(__S(12))->SetValue((this->_background1).Height);
    spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprWhite, this->_background1, backColorBot);
    spriteBatch->End();
    spriteBatch->Begin(static_cast<::Microsoft::Xna::Framework::Graphics::SpriteSortMode>(1), static_cast<::Microsoft::Xna::Framework::Graphics::BlendState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::SamplerState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::DepthStencilState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::RasterizerState*>(nullptr), ::ProjectZ::InGame::Graphics::Resources::RoundedCornerEffect, ::System::Nullable<::Microsoft::Xna::Framework::Matrix>((::Microsoft::Xna::Framework::Matrix)(::Microsoft::Xna::Framework::Matrix::CreateScale(this->get__scale()))));
    ::Microsoft::Xna::Framework::Point offset = ::Microsoft::Xna::Framework::Point((this->_background1).X, (this->_background1).Y);
    {
        int32_t i = 0;
        for (; (i < this->_itemSlots->get_Length()); (i++))
        {
            this->DrawBackground(spriteBatch, (offset + this->_itemSlotsPosition), this->_itemSlots->at(i), 3.0f);
        }
    }
    this->DrawBackground(spriteBatch, offset, this->_keyRectangle, 3.0f);
    this->DrawBackground(spriteBatch, offset, this->_relictsRectangle, 3.0f);
    this->DrawBackground(spriteBatch, offset, this->_itemsRectangle, 3.0f);
    this->DrawBackground(spriteBatch, offset, this->_tradeStuffRectangle, 3.0f);
    ::Microsoft::Xna::Framework::Point selectionPosition = ::Microsoft::Xna::Framework::Point(((this->_itemsRectangle).X + ((this->_selectedItemSlot % this->_itemSlotWidth) * ((this->_itemRectangleSize).X + (this->_itemRecMargin).X))), ((this->_itemsRectangle).Y + ((this->_selectedItemSlot / this->_itemSlotWidth) * ((this->_itemRectangleSize).Y + (this->_itemRecMargin).Y))));
    this->DrawBackground(spriteBatch, (offset + selectionPosition), ::Microsoft::Xna::Framework::Rectangle(0, 0, (this->_itemRectangleSize).X, (this->_itemRectangleSize).Y), 3.0f);
    {
        int32_t i = 0;
        for (; (i < (::ProjectZ::Game1::GameManager->Equipment->get_Length() - ::ProjectZ::InGame::Things::Values::HandItemSlots)); (i++))
        {
            ::Microsoft::Xna::Framework::Rectangle slotRectangle = ::Microsoft::Xna::Framework::Rectangle(((((i % this->_itemSlotWidth) * ((this->_itemRectangleSize).X + (this->_itemRecMargin).X)) + ((this->_itemRectangleSize).X / 2)) - 2), ((((i / this->_itemSlotWidth) * ((this->_itemRectangleSize).Y + (this->_itemRecMargin).Y)) + (this->_itemRectangleSize).Y) - 8), 4, 2);
            if ((static_cast<::System::Object*>(::ProjectZ::Game1::GameManager->Equipment->at((::ProjectZ::InGame::Things::Values::HandItemSlots + i))) == static_cast<::System::Object*>(nullptr)))
            {
                this->DrawBackground(spriteBatch, (offset + this->_equipmentPosition), slotRectangle, 1.0f);
            }
        }
    }
    {
        int32_t i = 0;
        for (; (i < 5); (i++))
        {
            ::Microsoft::Xna::Framework::Rectangle slotRectangle = ::Microsoft::Xna::Framework::Rectangle((((this->_keyPositions->at(i)).X + ((this->_keyPositions->at(i)).Width / 2)) - 2), (((this->_keyPositions->at(i)).Y + (this->_keyPositions->at(i)).Height) - 2), 4, 2);
            ::ProjectZ::InGame::Things::GameItemCollected* itemKey = ::ProjectZ::Game1::GameManager->GetItem(::System::String::Concat(__S(112), ::System::ToStr((i + 1))));
            if ((static_cast<::System::Object*>(itemKey) == static_cast<::System::Object*>(nullptr)))
            {
                this->DrawBackground(spriteBatch, offset, slotRectangle, 1.0f);
            }
        }
    }
    {
        int32_t i = 0;
        for (; (i < this->_relicOffsets->get_Length()); (i++))
        {
            ::System::String* name = ::System::String::Concat(__S(113), ::System::ToStr(i));
            bool hasItem = (static_cast<::System::Object*>(::ProjectZ::Game1::GameManager->GetItem(name)) != static_cast<::System::Object*>(nullptr));
            if ((!hasItem))
            {
                ::Microsoft::Xna::Framework::Point position = ::Microsoft::Xna::Framework::Point(((((this->_relictPosition).X + (this->_relicOffsets->at(i)).X) + ((this->_relicOffsets->at(i)).Width / 2)) - 2), (((this->_relictPosition).Y + (this->_relicOffsets->at(i)).get_Bottom()) - 2));
                this->DrawBackground(spriteBatch, (offset + position), ::Microsoft::Xna::Framework::Rectangle(0, 0, 4, 2), 1.0f);
            }
        }
    }
    spriteBatch->End();
    spriteBatch->Begin(static_cast<::Microsoft::Xna::Framework::Graphics::SpriteSortMode>(0), static_cast<::Microsoft::Xna::Framework::Graphics::BlendState*>(nullptr), ::Microsoft::Xna::Framework::Graphics::SamplerState::PointClamp, static_cast<::Microsoft::Xna::Framework::Graphics::DepthStencilState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::RasterizerState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::Effect*>(nullptr), ::System::Nullable<::Microsoft::Xna::Framework::Matrix>((::Microsoft::Xna::Framework::Matrix)(::Microsoft::Xna::Framework::Matrix::CreateScale(this->get__scale()))));
    ::Microsoft::Xna::Framework::Point heartOffset = ::Microsoft::Xna::Framework::Point(0, ((::ProjectZ::Game1::GameManager->MaxHearts > 7) ? 0 : 4));
    ::ProjectZ::InGame::Graphics::ItemDrawHelper::DrawHearts(spriteBatch, (this->_heartsPosition + heartOffset), 1, ::Microsoft::Xna::Framework::Color::get_White());
    this->DrawTunic(spriteBatch, this->_tunicPosition);
    this->DrawHeartContainer(spriteBatch, this->_heartPiecePosition);
    ::ProjectZ::InGame::Graphics::ItemDrawHelper::DrawItemWithInfo(spriteBatch, ::ProjectZ::Game1::GameManager->GetItem(__S(114)), ::Microsoft::Xna::Framework::Point::get_Zero(), this->_flipperRectangle, 1, ::Microsoft::Xna::Framework::Color::get_White(), false);
    ::ProjectZ::InGame::Graphics::ItemDrawHelper::DrawItemWithInfo(spriteBatch, ::ProjectZ::Game1::GameManager->GetItem(__S(115)), ::Microsoft::Xna::Framework::Point::get_Zero(), this->_potionRectangle, 1, ::Microsoft::Xna::Framework::Color::get_White(), false);
    ::ProjectZ::InGame::Graphics::ItemDrawHelper::DrawRubee(spriteBatch, this->_rubeePosition, 1, ::Microsoft::Xna::Framework::Color::get_Black());
    ::Microsoft::Xna::Framework::Point offsetBottom = ::Microsoft::Xna::Framework::Point((this->_background1).X, (this->_background1).Y);
    {
        int32_t width = 0;
        bool hasTradeItem = false;
        {
            int32_t i = 0;
            for (; (i < 15); (i++))
            {
                (hasTradeItem = (static_cast<::System::Object*>(::ProjectZ::Game1::GameManager->GetItem(::System::String::Concat(__S(116), ::System::ToStr(i)))) != static_cast<::System::Object*>(nullptr)));
                if (hasTradeItem)
                {
                    (width += 28);
                    break;
                }
            }
        }
        ::ProjectZ::InGame::Things::GameItemCollected* itemShell = ::ProjectZ::Game1::GameManager->GetItem(__S(117));
        ::ProjectZ::InGame::Things::GameItemCollected* itemLeaf = ::ProjectZ::Game1::GameManager->GetItem(__S(118));
        if ((static_cast<::System::Object*>(itemShell) != static_cast<::System::Object*>(nullptr)))
        {
            (width += 28);
        }
        if ((static_cast<::System::Object*>(itemLeaf) != static_cast<::System::Object*>(nullptr)))
        {
            (width += 28);
        }
        int32_t posX = (((this->_tradeStuffRectangle).Width / 2) - (width / 2));
        (this->_tradeRectangle = ::Microsoft::Xna::Framework::Rectangle((6 + posX), 6, 28, 22));
        if (hasTradeItem)
        {
            (posX += 28);
        }
        (this->_shellRectangle = ::Microsoft::Xna::Framework::Rectangle((6 + posX), 6, 28, 22));
        if ((static_cast<::System::Object*>(itemShell) != static_cast<::System::Object*>(nullptr)))
        {
            (posX += 28);
        }
        (this->_leafRectangle = ::Microsoft::Xna::Framework::Rectangle((6 + posX), 6, 28, 22));
        this->DrawTradeItem(spriteBatch, offsetBottom, 1);
        ::ProjectZ::InGame::Graphics::ItemDrawHelper::DrawItemWithInfo(spriteBatch, ::ProjectZ::Game1::GameManager->GetItem(__S(117)), offsetBottom, this->_shellRectangle, 1, ::Microsoft::Xna::Framework::Color::get_White(), false);
        ::ProjectZ::InGame::Graphics::ItemDrawHelper::DrawItemWithInfo(spriteBatch, ::ProjectZ::Game1::GameManager->GetItem(__S(118)), offsetBottom, this->_leafRectangle, 1, ::Microsoft::Xna::Framework::Color::get_White(), (!::ProjectZ::InGame::Things::GameSettings::ClassicSprites));
    }
    this->DrawEquipment(spriteBatch, (offsetBottom + this->_equipmentPosition));
    {
        int32_t y = 0;
        for (; (y < this->_itemSlots->get_Length()); (y++))
        {
            (this->_itemSlotString->at(y) = ::ProjectZ::InGame::Controls::ControlHandler::ControllerLabels->at(::ProjectZ::InGame::Controls::ControlHandler::ControllerIndex, y));
        }
    }
    {
        int32_t i = 0;
        for (; (i < this->_itemSlots->get_Length()); (i++))
        {
            ::ProjectZ::InGame::Graphics::ItemDrawHelper::DrawItemWithInfo(spriteBatch, ::ProjectZ::Game1::GameManager->Equipment->at(i), (offsetBottom + this->_itemSlotsPosition), this->_itemSlots->at(i), 1, ::Microsoft::Xna::Framework::Color::get_White(), false);
            ::ProjectZ::InGame::Graphics::DrawHelper::DrawString_SpriteBatch_s_Vector2_Color(spriteBatch, this->_itemSlotString->at(i), ::Microsoft::Xna::Framework::Vector2(static_cast<float>(((((offsetBottom).X + (this->_itemSlotsPosition).X) + (this->_itemSlots->at(i)).get_Right()) - 4)), static_cast<float>(((((offsetBottom).Y + (this->_itemSlotsPosition).Y) + (this->_itemSlots->at(i)).get_Bottom()) - 5))), ::Microsoft::Xna::Framework::Color::get_Black());
        }
    }
    {
        int32_t i = 0;
        for (; (i < 5); (i++))
        {
            ::ProjectZ::InGame::Graphics::ItemDrawHelper::DrawItemWithInfo(spriteBatch, ::ProjectZ::Game1::GameManager->GetItem(::System::String::Concat(__S(112), ::System::ToStr((i + 1)))), offsetBottom, this->_keyPositions->at(i), 1, ::Microsoft::Xna::Framework::Color::get_White(), false);
        }
    }
    this->DrawRelicts(spriteBatch, (offsetBottom + this->_relictPosition));
    spriteBatch->End();
    device->SetRenderTarget(static_cast<::Microsoft::Xna::Framework::Graphics::RenderTarget2D*>(nullptr));
}

auto ::ProjectZ::InGame::Overlay::InventoryOverlay::DrawBackground(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch, ::Microsoft::Xna::Framework::Point offset, ::Microsoft::Xna::Framework::Rectangle rectangle, float radius) -> void {
    ::ProjectZ::InGame::Graphics::Resources::RoundedCornerEffect->get_Parameters()->get_Item(__S(14))->SetValue(radius);
    ::ProjectZ::InGame::Graphics::Resources::RoundedCornerEffect->get_Parameters()->get_Item(__S(11))->SetValue((rectangle).Width);
    ::ProjectZ::InGame::Graphics::Resources::RoundedCornerEffect->get_Parameters()->get_Item(__S(12))->SetValue((rectangle).Height);
    spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprWhite, ::Microsoft::Xna::Framework::Rectangle(((offset).X + (rectangle).X), ((offset).Y + (rectangle).Y), (rectangle).Width, (rectangle).Height), (::Microsoft::Xna::Framework::Color::get_Black() * 0.15f));
}

auto ::ProjectZ::InGame::Overlay::InventoryOverlay::DrawEquipment(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch, ::Microsoft::Xna::Framework::Point drawPosition) -> void {
    {
        int32_t i = 0;
        for (; (i < (::ProjectZ::Game1::GameManager->Equipment->get_Length() - ::ProjectZ::InGame::Things::Values::HandItemSlots)); (i++))
        {
            ::Microsoft::Xna::Framework::Rectangle slotRectangle = ::Microsoft::Xna::Framework::Rectangle(((i % this->_itemSlotWidth) * ((this->_itemRectangleSize).X + (this->_itemRecMargin).X)), ((i / this->_itemSlotWidth) * ((this->_itemRectangleSize).Y + (this->_itemRecMargin).Y)), (this->_itemRectangleSize).X, (this->_itemRectangleSize).Y);
            int32_t itemIndex = (i + ::ProjectZ::InGame::Things::Values::HandItemSlots);
            int32_t offsetY = ((this->_selectedItemSlot == i) ? -1 : 0);
            if ((((this->_selectedItemSlot == i) && (static_cast<::System::Object*>(::ProjectZ::Game1::GameManager->Equipment->at(itemIndex)) != static_cast<::System::Object*>(nullptr))) && ::System::String::op_Equality(::ProjectZ::Game1::GameManager->Equipment->at(itemIndex)->Name, __S(111))))
            {
                bool hasSong = false;
                {
                    int32_t j = 0;
                    for (; (j < ::ProjectZ::Game1::GameManager->OcarinaSongs->get_Length()); (j++))
                    {
                        if ((::ProjectZ::Game1::GameManager->OcarinaSongs->at(j) != 0))
                        {
                            (hasSong = true);
                            break;
                        }
                    }
                }
                if (hasSong)
                {
                    continue;
                }
            }
            ::ProjectZ::InGame::Graphics::ItemDrawHelper::DrawItemWithInfo(spriteBatch, ::ProjectZ::Game1::GameManager->Equipment->at(itemIndex), ::Microsoft::Xna::Framework::Point((drawPosition).X, (((drawPosition).Y + offsetY) + 1)), slotRectangle, 1, ::Microsoft::Xna::Framework::Color::get_White(), false);
        }
    }
    ::ProjectZ::InGame::Things::GameItemCollected* selectedItem = ::ProjectZ::Game1::GameManager->Equipment->at((::ProjectZ::InGame::Things::Values::HandItemSlots + this->_selectedItemSlot));
    if (((static_cast<::System::Object*>(selectedItem) != static_cast<::System::Object*>(nullptr)) && ::System::String::op_Equality(selectedItem->Name, __S(111))))
    {
        int32_t selectedSong = ::ProjectZ::Game1::GameManager->SelectedOcarinaSong;
        if ((selectedSong != -1))
        {
            bool hasSong = (::ProjectZ::Game1::GameManager->OcarinaSongs->at(selectedSong) == 1);
            ::Microsoft::Xna::Framework::Vector2 position = ::Microsoft::Xna::Framework::Vector2(static_cast<float>(((((drawPosition).X + ((this->_selectedItemSlot % this->_itemSlotWidth) * ((this->_itemRectangleSize).X + (this->_itemRecMargin).X))) + ((this->_itemRectangleSize).X / 2)) - ((this->_ocarinaFaces->at(selectedSong)->ScaledRectangle).Width / 2))), static_cast<float>(((((drawPosition).Y + ((this->_selectedItemSlot / this->_itemSlotWidth) * ((this->_itemRectangleSize).Y + (this->_itemRecMargin).Y))) + ((this->_itemRectangleSize).Y / 2)) - ((this->_ocarinaFaces->at(selectedSong)->ScaledRectangle).Height / 2))));
            ::ProjectZ::InGame::Graphics::DrawHelper::DrawNormalized_SpriteBatch_DictAtlasEntry_Vector2_Color(spriteBatch, this->_ocarinaFaces->at(selectedSong), position, (hasSong ? ::Microsoft::Xna::Framework::Color::get_White() : ::Microsoft::Xna::Framework::Color::get_Gray()));
        }
    }
}

auto ::ProjectZ::InGame::Overlay::InventoryOverlay::DrawRelicts(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch, ::Microsoft::Xna::Framework::Point drawPosition) -> void {
    {
        int32_t i = 0;
        for (; (i < this->_relicOffsets->get_Length()); (i++))
        {
            ::System::String* name = ::System::String::Concat(__S(113), ::System::ToStr(i));
            bool hasItem = (static_cast<::System::Object*>(::ProjectZ::Game1::GameManager->GetItem(name)) != static_cast<::System::Object*>(nullptr));
            ::ProjectZ::InGame::Things::GameItem* item = ::ProjectZ::Game1::GameManager->ItemManager->get_Item(name);
            if (hasItem)
            {
                ::ProjectZ::InGame::Graphics::ItemDrawHelper::DrawInstrument_SpriteBatch_DictAtlasEntry_Vector2(spriteBatch, item->Sprite, ::Microsoft::Xna::Framework::Vector2(static_cast<float>(((drawPosition).X + (this->_relicOffsets->at(i)).X)), static_cast<float>(((drawPosition).Y + (this->_relicOffsets->at(i)).Y))));
            }
        }
    }
}

auto ::ProjectZ::InGame::Overlay::InventoryOverlay::DrawHeartContainer(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch, ::Microsoft::Xna::Framework::Point drawPosition) -> void {
    ::ProjectZ::InGame::Things::GameItemCollected* item = ::ProjectZ::Game1::GameManager->GetItem(__S(119));
    int32_t count = 0;
    if ((static_cast<::System::Object*>(item) != static_cast<::System::Object*>(nullptr)))
    {
        (count = item->Count);
    }
    spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::get_SprItem(), ::Microsoft::Xna::Framework::Rectangle((drawPosition).X, (drawPosition).Y, (this->_heartPiecesRectangle).Width, (this->_heartPiecesRectangle).Height), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(::Microsoft::Xna::Framework::Rectangle(((this->_heartPiecesRectangle).X + (((this->_heartPiecesRectangle).Width + 2) * count)), (this->_heartPiecesRectangle).Y, (this->_heartPiecesRectangle).Width, (this->_heartPiecesRectangle).Height))), ::Microsoft::Xna::Framework::Color::get_White());
}

auto ::ProjectZ::InGame::Overlay::InventoryOverlay::DrawTradeItem(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch, ::Microsoft::Xna::Framework::Point drawPosition, int32_t scale) -> void {
    {
        int32_t i = 0;
        for (; (i < 15); (i++))
        {
            bool hasItem = (static_cast<::System::Object*>(::ProjectZ::Game1::GameManager->GetItem(::System::String::Concat(__S(116), ::System::ToStr(i)))) != static_cast<::System::Object*>(nullptr));
            if ((!hasItem))
            {
                continue;
            }
            ::ProjectZ::InGame::Graphics::DrawHelper::DrawCenter(spriteBatch, ::ProjectZ::InGame::Graphics::Resources::get_SprItem(), drawPosition, this->_tradeRectangle, (::ProjectZ::Game1::GameManager->ItemManager->get_Item(::System::String::Concat(__S(116), ::System::ToStr(i)))->SourceRectangle).get_Value(), scale);
            break;
        }
    }
}

auto ::ProjectZ::InGame::Overlay::InventoryOverlay::DrawTunic(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch, ::Microsoft::Xna::Framework::Point drawPosition) -> void {
    spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::get_SprItem(), ::Microsoft::Xna::Framework::Rectangle((drawPosition).X, ((drawPosition).Y + 2), (this->_tunicColorRectangle).Width, (this->_tunicColorRectangle).Height), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(::Microsoft::Xna::Framework::Rectangle((this->_tunicColorRectangle).X, ((this->_tunicColorRectangle).Y + (::ProjectZ::Game1::GameManager->CloakType * ((this->_tunicColorRectangle).Height + 1))), (this->_tunicColorRectangle).Width, (this->_tunicColorRectangle).Height))), ::Microsoft::Xna::Framework::Color::get_White());
    ::Microsoft::Xna::Framework::Point skirtPosition = ::Microsoft::Xna::Framework::Point((((drawPosition).X + (this->_tunicColorRectangle).Width) + 1), (drawPosition).Y);
    spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::get_SprItem(), ::Microsoft::Xna::Framework::Rectangle((skirtPosition).X, (skirtPosition).Y, (this->_tunicRectangle).Width, (this->_tunicRectangle).Height), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(this->_tunicRectangle)), ::Microsoft::Xna::Framework::Color::get_White());
    spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::get_SprItem(), ::Microsoft::Xna::Framework::Rectangle((skirtPosition).X, (skirtPosition).Y, (this->_tunicRectangle).Width, (this->_tunicRectangle).Height), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(::Microsoft::Xna::Framework::Rectangle((this->_tunicRectangle).X, ((this->_tunicRectangle).Y + (this->_tunicRectangle).Height), (this->_tunicRectangle).Width, (this->_tunicRectangle).Height))), ::ProjectZ::Game1::GameManager->InGameOverlay->InventoryTunicColors->at(::ProjectZ::Game1::GameManager->CloakType));
}

auto ::ProjectZ::InGame::Overlay::InventoryOverlay::get__scale() -> float {
    return ::ProjectZ::Game1::GameManager->InGameOverlay->get_Scale();
}

// ---- SettingsPage.cs
auto ::ProjectZ::InGame::Pages::SettingsPage::__ctor(int32_t width, int32_t height) -> ::ProjectZ::InGame::Pages::SettingsPage* {
    this->_rows = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::Interface::InterfaceListLayout*>>();
    this->::ProjectZ::InGame::Interface::InterfacePage::__ctor();
    (this->EnableTooltips = true);
#ifdef __3DS__ // [mods] gameplay modifiers removed on 3DS (user, 2026-12-04)
    (this->_entries = reinterpret_cast<::System::Array<::System::ValueTuple<::System::String*, ::System::String*, ::System::Type*>>*>(::System::Array<::System::ValueTuple<::System::String*, ::System::String*, ::System::Type*>>::Of({::System::ValueTuple<::System::String*, ::System::String*, ::System::Type*>(__S(3451), __S(3452), ::System::TypeOf<::ProjectZ::InGame::Pages::GameSettingsPage>()), ::System::ValueTuple<::System::String*, ::System::String*, ::System::Type*>(__S(3453), __S(3454), ::System::TypeOf<::ProjectZ::InGame::Pages::ReduxSettingsPage>()), ::System::ValueTuple<::System::String*, ::System::String*, ::System::Type*>(__S(3455), __S(3456), ::System::TypeOf<::ProjectZ::InGame::Pages::VideoSettingsPage>()), ::System::ValueTuple<::System::String*, ::System::String*, ::System::Type*>(__S(3457), __S(3458), ::System::TypeOf<::ProjectZ::InGame::Pages::AudioSettingsPage>()), ::System::ValueTuple<::System::String*, ::System::String*, ::System::Type*>(__S(3459), __S(3460), ::System::TypeOf<::ProjectZ::InGame::Pages::GraphicsSettingsPage>()), ::System::ValueTuple<::System::String*, ::System::String*, ::System::Type*>(__S(3461), __S(3462), ::System::TypeOf<::ProjectZ::InGame::Pages::CameraSettingsPage>()), ::System::ValueTuple<::System::String*, ::System::String*, ::System::Type*>(__S(3463), __S(3464), ::System::TypeOf<::ProjectZ::InGame::Pages::ControlSettingsPage>()), ::System::ValueTuple<::System::String*, ::System::String*, ::System::Type*>(__S(3467), __S(3468), ::System::TypeOf<::ProjectZ::InGame::Pages::CheatsSettingsPage>()), ::System::ValueTuple<::System::String*, ::System::String*, ::System::Type*>(__S(3469), __S(3470), ::System::TypeOf<::ProjectZ::InGame::Pages::PresetOptionsPage>()), ::System::ValueTuple<::System::String*, ::System::String*, ::System::Type*>(__S(3471), __S(3472), ::System::TypeOf<::ProjectZ::InGame::Pages::AchievementsPage>())})));
#else
    (this->_entries = reinterpret_cast<::System::Array<::System::ValueTuple<::System::String*, ::System::String*, ::System::Type*>>*>(::System::Array<::System::ValueTuple<::System::String*, ::System::String*, ::System::Type*>>::Of({::System::ValueTuple<::System::String*, ::System::String*, ::System::Type*>(__S(3451), __S(3452), ::System::TypeOf<::ProjectZ::InGame::Pages::GameSettingsPage>()), ::System::ValueTuple<::System::String*, ::System::String*, ::System::Type*>(__S(3453), __S(3454), ::System::TypeOf<::ProjectZ::InGame::Pages::ReduxSettingsPage>()), ::System::ValueTuple<::System::String*, ::System::String*, ::System::Type*>(__S(3455), __S(3456), ::System::TypeOf<::ProjectZ::InGame::Pages::VideoSettingsPage>()), ::System::ValueTuple<::System::String*, ::System::String*, ::System::Type*>(__S(3457), __S(3458), ::System::TypeOf<::ProjectZ::InGame::Pages::AudioSettingsPage>()), ::System::ValueTuple<::System::String*, ::System::String*, ::System::Type*>(__S(3459), __S(3460), ::System::TypeOf<::ProjectZ::InGame::Pages::GraphicsSettingsPage>()), ::System::ValueTuple<::System::String*, ::System::String*, ::System::Type*>(__S(3461), __S(3462), ::System::TypeOf<::ProjectZ::InGame::Pages::CameraSettingsPage>()), ::System::ValueTuple<::System::String*, ::System::String*, ::System::Type*>(__S(3463), __S(3464), ::System::TypeOf<::ProjectZ::InGame::Pages::ControlSettingsPage>()), ::System::ValueTuple<::System::String*, ::System::String*, ::System::Type*>(__S(3465), __S(3466), ::System::TypeOf<::ProjectZ::InGame::Pages::ModifierSettingsPage>()), ::System::ValueTuple<::System::String*, ::System::String*, ::System::Type*>(__S(3467), __S(3468), ::System::TypeOf<::ProjectZ::InGame::Pages::CheatsSettingsPage>()), ::System::ValueTuple<::System::String*, ::System::String*, ::System::Type*>(__S(3469), __S(3470), ::System::TypeOf<::ProjectZ::InGame::Pages::PresetOptionsPage>()), ::System::ValueTuple<::System::String*, ::System::String*, ::System::Type*>(__S(3471), __S(3472), ::System::TypeOf<::ProjectZ::InGame::Pages::AchievementsPage>())})));
#endif
    (this->_settingsLayout = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t1->Size = ::Microsoft::Xna::Framework::Point(width, (height - 12))); (__t1->Selectable = true); return __t1; }()));
    ::ProjectZ::InGame::Interface::InterfaceListLayout* headerLayout = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t2->Size = ::Microsoft::Xna::Framework::Point(width, static_cast<int32_t>((static_cast<double>(height) * ::ProjectZ::InGame::Things::Values::MenuHeaderSize)))); (__t2->ContentAlignment = ::ProjectZ::InGame::Interface::InterfaceElement_Gravities::Left); (__t2->HorizontalMode = true); return __t2; }());
    {
        (this->_versionLabel = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceLabel* { auto __t3 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceLabel>())->__ctor_s_Point_Point(__S(0), ::Microsoft::Xna::Framework::Point((((width - 150) / 2) - 2), ((headerLayout->Size).Y - 22)), ::Microsoft::Xna::Framework::Point(5, 0)); (__t3->Translate = false); __t3->set_TextAlignment(static_cast<::ProjectZ::InGame::Interface::InterfaceElement_Gravities>(10)); return __t3; }()));
        this->_versionLabel->SetText(::ProjectZ::InGame::Things::Values::VersionString);
        headerLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_versionLabel));
        headerLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>((::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceLabel>())->__ctor_SpriteFont_s_Point_Point(::ProjectZ::InGame::Graphics::Resources::GameHeaderFont, __S(3473), ::Microsoft::Xna::Framework::Point(150, static_cast<int32_t>((static_cast<double>(height) * ::ProjectZ::InGame::Things::Values::MenuHeaderSize))), ::Microsoft::Xna::Framework::Point(-8, 0))));
    }
    this->_settingsLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(headerLayout));
    (this->_contentLayout = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t4 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t4->Size = ::Microsoft::Xna::Framework::Point(width, (static_cast<int32_t>((static_cast<double>(height) * ::ProjectZ::InGame::Things::Values::MenuContentSize)) - 12))); (__t4->Selectable = true); return __t4; }()));
    ::Microsoft::Xna::Framework::Point buttonSize = ::Microsoft::Xna::Framework::Point(120, 20);
    {
        int32_t i = 0;
        for (; (i < this->_entries->get_Length()); (i += 2))
        {
            ::ProjectZ::InGame::Interface::InterfaceListLayout* row = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t5 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t5->Size = ::Microsoft::Xna::Framework::Point(width, 25)); (__t5->Selectable = true); (__t5->HorizontalMode = true); return __t5; }());
            this->AddSettingsButton(row, buttonSize, this->_entries->at(i));
            if (((i + 1) < this->_entries->get_Length()))
            {
                this->AddSettingsButton(row, buttonSize, this->_entries->at((i + 1)));
            }
            this->_rows->Add(row);
            this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(row));
        }
    }
    (this->_bottomBar = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t6 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t6->Size = ::Microsoft::Xna::Framework::Point(width, static_cast<int32_t>((static_cast<double>(height) * ::ProjectZ::InGame::Things::Values::MenuFooterSize)))); (__t6->Selectable = true); return __t6; }()));
    this->_bottomBar->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>((::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceButton>())->__ctor_Point_Point_s_BFunction(::Microsoft::Xna::Framework::Point(100, 18), ::Microsoft::Xna::Framework::Point(2, 4), __S(3197), ::System::Delegate<void(::ProjectZ::InGame::Interface::InterfaceElement*)>::New({static_cast<::System::Object*>(this)}, [=, this](::ProjectZ::InGame::Interface::InterfaceElement* element) -> void
        {
            this->ExitPage();
            return;
        }))));
    this->_settingsLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_contentLayout));
    this->_settingsLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_bottomBar));
    (this->PageLayout = static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_settingsLayout));
    return this;
}

auto ::ProjectZ::InGame::Pages::SettingsPage::AddSettingsButton(::ProjectZ::InGame::Interface::InterfaceListLayout* row, ::Microsoft::Xna::Framework::Point size, ::System::ValueTuple<::System::String*, ::System::String*, ::System::Type*> entry) -> void {
    auto __c_entry = ::System::gc_new<::System::Cell<::System::ValueTuple<::System::String*, ::System::String*, ::System::Type*>>>(entry);
    row->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>((::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceButton>())->__ctor_Point_Point_s_BFunction(size, ::Microsoft::Xna::Framework::Point(2, 2), (__c_entry->v).Item1, ::System::Delegate<void(::ProjectZ::InGame::Interface::InterfaceElement*)>::New({__c_entry}, [=](::ProjectZ::InGame::Interface::InterfaceElement* element) -> void
        {
            ::ProjectZ::Game1::UiPageManager->ChangePage_Type((__c_entry->v).Item3);
            return;
        }))));
}

auto ::ProjectZ::InGame::Pages::SettingsPage::Update(::ProjectZ::InGame::Controls::CButtons pressedButtons, ::Microsoft::Xna::Framework::GameTime* gameTime) -> void {
    bool contentBefore = (this->_settingsLayout->get_SelectionIndex() == 1);
    int32_t oldRow = this->_contentLayout->get_SelectionIndex();
    int32_t oldCol = (((oldRow >= 0) && (oldRow < this->_rows->get_Count())) ? this->_rows->get_Item(oldRow)->get_SelectionIndex() : this->_desiredColumn);
    this->::ProjectZ::InGame::Interface::InterfacePage::Update(pressedButtons, gameTime);
    bool contentAfter = (this->_settingsLayout->get_SelectionIndex() == 1);
    int32_t newRow = this->_contentLayout->get_SelectionIndex();
    if (((contentAfter && (newRow >= 0)) && (newRow < this->_rows->get_Count())))
    {
        if ((contentBefore && (newRow == oldRow)))
        {
            int32_t newCol = this->_rows->get_Item(newRow)->get_SelectionIndex();
            if ((newCol != oldCol))
            {
                (this->_desiredColumn = newCol);
            }
        }
        else
        {
            this->ForceColumn(newRow, this->_desiredColumn);
        }
    }
    if (::ProjectZ::InGame::Controls::ControlHandler::ButtonPressed(::ProjectZ::InGame::Controls::ControlHandler::CancelButton, false))
    {
        this->ExitPage();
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

auto ::ProjectZ::InGame::Pages::SettingsPage::ForceColumn(int32_t rowIndex, int32_t column) -> void {
    ::ProjectZ::InGame::Interface::InterfaceListLayout* row = this->_rows->get_Item(rowIndex);
    int32_t target = ::Microsoft::Xna::Framework::MathHelper::Clamp(column, 0, (row->Elements->get_Count() - 1));
    if ((row->get_SelectionIndex() == target))
    {
        return;
    }
    row->Deselect(false);
    row->Select_i_b(target, true);
}

auto ::ProjectZ::InGame::Pages::SettingsPage::OnLoad(::System::Collections::Generic::Dictionary<::System::String*, ::System::Object*>* intent) -> void {
    this->PageLayout->Deselect(false);
    for (::ProjectZ::InGame::Interface::InterfaceListLayout* row : ::System::iter(*(this->_rows)))
    {
        row->SetSelectionIndex(0);
    }
    this->PageLayout->Select(::ProjectZ::InGame::Interface::InterfaceElement_Directions::Top, false);
    (this->_desiredColumn = 0);
    if (::System::String::op_Equality(::ProjectZ::Game1::ScreenManager->get_CurrentScreenId(), __S(55)))
    {
        (this->_versionLabel->TextColor = ::Microsoft::Xna::Framework::Color::get_Transparent());
    }
    else
    {
        (this->_versionLabel->TextColor = ::ProjectZ::InGame::Interface::InterfaceElement::MainTextColor);
    }
}

auto ::ProjectZ::InGame::Pages::SettingsPage::ExitPage() -> void {
    ::ProjectZ::InGame::SaveLoad::SettingsSaveLoad::SaveSettings();
    ::ProjectZ::Game1::UiPageManager->PopPage(static_cast<::System::Collections::Generic::Dictionary<::System::String*, ::System::Object*>*>(nullptr), ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::RightToLeft, ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::RightToLeft, false);
}

auto ::ProjectZ::InGame::Pages::SettingsPage::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch, ::Microsoft::Xna::Framework::Vector2 position, float height, float alpha) -> void {
    this->::ProjectZ::InGame::Interface::InterfacePage::Draw(spriteBatch, position, height, alpha);
    if (this->_showTooltip)
    {
        ::System::String* tooltipText = this->GetOptionToolip();
        ::ProjectZ::InGame::Interface::PageTooltip::Draw(spriteBatch, tooltipText);
    }
}

auto ::ProjectZ::InGame::Pages::SettingsPage::GetOptionToolip() -> ::System::String* {
    if ((this->_settingsLayout->get_SelectionIndex() == 2))
    {
        return ::ProjectZ::Game1::LanguageManager->GetString(__S(3112), __S(38), false, false);
    }
    int32_t row = this->_contentLayout->get_SelectionIndex();
    if (((row < 0) || (row >= this->_rows->get_Count())))
    {
        return __S(3113);
    }
    int32_t col = this->_rows->get_Item(row)->get_SelectionIndex();
    int32_t index_ = ((row * 2) + col);
    if (((index_ < 0) || (index_ >= this->_entries->get_Length())))
    {
        return __S(3113);
    }
    return ::ProjectZ::Game1::LanguageManager->GetString((this->_entries->at(index_)).Item2, __S(38), false, false);
}

// ---- GameScreen.cs
auto ::ProjectZ::InGame::Screens::GameScreen::__ctor(::System::String* screenId) -> ::ProjectZ::InGame::Screens::GameScreen* {
    this->::ProjectZ::InGame::Screens::Screen::__ctor(screenId);
    return this;
}

auto ::ProjectZ::InGame::Screens::GameScreen::Load(::Microsoft::Xna::Framework::Content::ContentManager* content) -> void {
}

auto ::ProjectZ::InGame::Screens::GameScreen::OnLoad() -> void {
    ::ProjectZ::Game1::GameManager->OnLoad();
}

auto ::ProjectZ::InGame::Screens::GameScreen::Update(::Microsoft::Xna::Framework::GameTime* gameTime) -> void {
    ::ProjectZ::Game1::UiManager->set_CurrentScreen(__S(55));
    ::ProjectZ::Game1::GameManager->UpdateGame();
}

auto ::ProjectZ::InGame::Screens::GameScreen::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    ::ProjectZ::Game1::GameManager->DrawGame(spriteBatch);
}

auto ::ProjectZ::InGame::Screens::GameScreen::DrawTop(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    ::ProjectZ::Game1::GameManager->DrawTop(spriteBatch);
}

auto ::ProjectZ::InGame::Screens::GameScreen::DrawRenderTarget(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    ::ProjectZ::Game1::GameManager->DrawRenderTarget(spriteBatch);
}

auto ::ProjectZ::InGame::Screens::GameScreen::OnResize(int32_t newWidth, int32_t newHeight) -> void {
    ::ProjectZ::Game1::GameManager->OnResize();
}

auto ::ProjectZ::InGame::Screens::GameScreen::OnResizeEnd(int32_t newWidth, int32_t newHeight) -> void {
    ::ProjectZ::Game1::GameManager->OnResizeEnd();
}

// ---- Screen.cs
auto ::ProjectZ::InGame::Screens::Screen::__ctor(::System::String* screenId) -> ::ProjectZ::InGame::Screens::Screen* {
    (this->Id = screenId->ToUpper());
    return this;
}

auto ::ProjectZ::InGame::Screens::Screen::Load(::Microsoft::Xna::Framework::Content::ContentManager* content) -> void {
}

auto ::ProjectZ::InGame::Screens::Screen::Update(::Microsoft::Xna::Framework::GameTime* gameTime) -> void {
}

auto ::ProjectZ::InGame::Screens::Screen::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
}

auto ::ProjectZ::InGame::Screens::Screen::DrawTop(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
}

auto ::ProjectZ::InGame::Screens::Screen::DrawRenderTarget(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
}

auto ::ProjectZ::InGame::Screens::Screen::OnResize(int32_t newWidth, int32_t newHeight) -> void {
}

auto ::ProjectZ::InGame::Screens::Screen::OnResizeEnd(int32_t newWidth, int32_t newHeight) -> void {
}

auto ::ProjectZ::InGame::Screens::Screen::OnLoad() -> void {
}

// ---- GameFS.cs
auto ::ProjectZ::InGame::Things::GameFS::NormalizePath(::System::String* path) -> ::System::String* {
    if (::System::String::IsNullOrEmpty(path))
    {
        return ::System::String::Empty;
    }
    return path->Replace((char16_t)92, (char16_t)47);
}

auto ::ProjectZ::InGame::Things::GameFS::IsPackagedAssetPath(::System::String* path) -> bool {
    (path = ::ProjectZ::InGame::Things::GameFS::NormalizePath(path)->TrimStart((char16_t)47));
    return ((((path->Equals(__S(367), static_cast<::System::StringComparison>(5)) || path->StartsWith(__S(376), static_cast<::System::StringComparison>(5))) || path->Equals(__S(377), static_cast<::System::StringComparison>(5))) || path->StartsWith(__S(378), static_cast<::System::StringComparison>(5))) || ((!::System::String::IsNullOrEmpty(::ProjectZ::Game1::get_UserDataPaths()->get_InternalModsRoot())) && (path->Equals(::ProjectZ::Game1::get_UserDataPaths()->get_InternalModsRoot(), static_cast<::System::StringComparison>(5)) || path->StartsWith(::System::String::Concat(::ProjectZ::Game1::get_UserDataPaths()->get_InternalModsRoot(), __S(379)), static_cast<::System::StringComparison>(5)))));
}

auto ::ProjectZ::InGame::Things::GameFS::IsRealFileSystemPath(::System::String* path) -> bool {
    return (((!::System::String::IsNullOrWhiteSpace(path)) && (!::ProjectZ::InGame::Things::GameFS::IsPackagedAssetPath(path))) && ::System::IO::Path::IsPathRooted(path));
}

auto ::ProjectZ::InGame::Things::GameFS::ToAssetPath(::System::String* path) -> ::System::String* {
    (path = ::ProjectZ::InGame::Things::GameFS::NormalizePath(path));
    if ((::System::String::IsNullOrEmpty(path) || (!::ProjectZ::InGame::Things::GameFS::IsRealFileSystemPath(path))))
    {
        return path->TrimStart((char16_t)47);
    }
    for (::System::String* assetRoot : ::System::iter(*(::System::Array<::System::String*>::Of({__S(380), __S(381)}))))
    {
        int32_t index_ = path->IndexOf(assetRoot, static_cast<::System::StringComparison>(5));
        if ((index_ >= 0))
        {
            return path->Substring(::System::Index((index_ + 1)));
        }
    }
    return path;
}

auto ::ProjectZ::InGame::Things::GameFS::ReadAllText(::System::String* path) -> ::System::String* {
    ::System::IO::Stream* stream = ::ProjectZ::InGame::Things::GameFS::OpenRead(path);
    ::System::Finally __dispose_stream([&]{ if (stream) stream->Dispose(); });
    ::System::IO::StreamReader* reader = ::System::gc_new<::System::IO::StreamReader>(stream, ::System::Text::Encoding::get_UTF8(), true);
    ::System::Finally __dispose_reader([&]{ if (reader) reader->Dispose(); });
    return reader->ReadToEnd();
}

auto ::ProjectZ::InGame::Things::GameFS::ReadAllLines(::System::String* path) -> ::System::Array<::System::String*>* {
    return ::ProjectZ::InGame::Things::GameFS::ReadAllText(path)->Replace(__S(382), __S(18))->Replace((char16_t)13, (char16_t)10)->Split((char16_t)10, static_cast<::System::StringSplitOptions>(0));
}

auto ::ProjectZ::InGame::Things::GameFS::Exists(::System::String* path) -> bool {
    if (::System::String::IsNullOrWhiteSpace(path))
    {
        return false;
    }
    (path = ::ProjectZ::InGame::Things::GameFS::NormalizePath(path));
    return (::ProjectZ::InGame::Things::GameFS::IsRealFileSystemPath(path) ? ::System::IO::File::Exists(path) : ::ProjectZ::InGame::Things::GameFS::get_PlatformFileSystem()->PackagedAssetExists(::ProjectZ::InGame::Things::GameFS::ToAssetPath(path)));
}

auto ::ProjectZ::InGame::Things::GameFS::OpenRead(::System::String* path) -> ::System::IO::Stream* {
    if (::System::String::IsNullOrWhiteSpace(path))
    {
        throw static_cast<::System::Exception*>(::System::gc_new<::System::ArgumentException>(__S(383), __S(384)));
    }
    (path = ::ProjectZ::InGame::Things::GameFS::NormalizePath(path));
    return (::ProjectZ::InGame::Things::GameFS::IsRealFileSystemPath(path) ? static_cast<::System::IO::Stream*>(::System::IO::File::Open(path, static_cast<::System::IO::FileMode>(3), static_cast<::System::IO::FileAccess>(1), static_cast<::System::IO::FileShare>(1))) : ::ProjectZ::InGame::Things::GameFS::get_PlatformFileSystem()->OpenPackagedAsset(::ProjectZ::InGame::Things::GameFS::ToAssetPath(path)));
}

auto ::ProjectZ::InGame::Things::GameFS::OpenReadAny(::System::String* path) -> ::System::IO::Stream* {
    return ::ProjectZ::InGame::Things::GameFS::OpenRead(path);
}

auto ::ProjectZ::InGame::Things::GameFS::List(::System::String* directory) -> ::System::Array<::System::String*>* {
    if (::System::String::IsNullOrWhiteSpace(directory))
    {
        return ::System::Array<::System::String*>::Of({});
    }
    (directory = ::ProjectZ::InGame::Things::GameFS::NormalizePath(directory));
    if (::ProjectZ::InGame::Things::GameFS::IsRealFileSystemPath(directory))
    {
        return (::System::IO::Directory::Exists(directory) ? ::System::Linq::Enumerable::ToArray<::System::String*>(::System::Linq::Enumerable::Where<::System::String*>(::System::Linq::Enumerable::Select<::System::String*, ::System::String*>(::System::IO::Directory::EnumerateFileSystemEntries(directory), ::System::Delegate<::System::String*(::System::String*)>::Method((intptr_t)1, nullptr, [](::System::String* __a0) -> ::System::String* { return ::System::IO::Path::GetFileName(__a0); })), ::System::Delegate<bool(::System::String*)>::New({}, [=](::System::String* name) -> bool
            {
                return (!::System::String::IsNullOrEmpty(name));
            }))) : ::System::Array<::System::String*>::Of({}));
    }
    return ::ProjectZ::InGame::Things::GameFS::get_PlatformFileSystem()->ListPackagedAssets(::ProjectZ::InGame::Things::GameFS::ToAssetPath(directory));
}

auto ::ProjectZ::InGame::Things::GameFS::IsDirectory(::System::String* directory) -> bool {
    if (::System::String::IsNullOrWhiteSpace(directory))
    {
        return false;
    }
    (directory = ::ProjectZ::InGame::Things::GameFS::NormalizePath(directory));
    return (::ProjectZ::InGame::Things::GameFS::IsRealFileSystemPath(directory) ? ::System::IO::Directory::Exists(directory) : ::ProjectZ::InGame::Things::GameFS::get_PlatformFileSystem()->PackagedAssetDirectoryExists(::ProjectZ::InGame::Things::GameFS::ToAssetPath(directory)));
}

auto ::ProjectZ::InGame::Things::GameFS::EnumerateFiles(::System::String* directory, bool recursive, ::System::Delegate<bool(::System::String*)>* acceptFile, ::System::Delegate<bool(::System::String*)>* skipDirectory) -> ::System::Collections::Generic::IEnumerable<::System::String*>* {
    auto __yield = ::System::gc_new<::System::Collections::Generic::List<::System::String*>>();
    if (::System::String::IsNullOrWhiteSpace(directory))
    {
        return __yield;
    }
    (directory = ::ProjectZ::InGame::Things::GameFS::NormalizePath(directory));
    if (::ProjectZ::InGame::Things::GameFS::IsRealFileSystemPath(directory))
    {
        for (::System::String* file : ::System::iter(*(::ProjectZ::InGame::Things::GameFS::EnumerateRealFiles(directory, recursive, acceptFile, skipDirectory))))
        {
            __yield->Add(file);
        }
        return __yield;
    }
    for (::System::String* file : ::System::iter(*(::ProjectZ::InGame::Things::GameFS::EnumeratePackagedFiles(::ProjectZ::InGame::Things::GameFS::ToAssetPath(directory), recursive, acceptFile, skipDirectory))))
    {
        __yield->Add(file);
    }
    return __yield;
}

auto ::ProjectZ::InGame::Things::GameFS::EnumerateDirectories(::System::String* directory, bool recursive, ::System::Delegate<bool(::System::String*)>* acceptDirectory, ::System::Delegate<bool(::System::String*)>* skipDirectory) -> ::System::Collections::Generic::IEnumerable<::System::String*>* {
    auto __yield = ::System::gc_new<::System::Collections::Generic::List<::System::String*>>();
    if (::System::String::IsNullOrWhiteSpace(directory))
    {
        return __yield;
    }
    (directory = ::ProjectZ::InGame::Things::GameFS::NormalizePath(directory));
    if (::ProjectZ::InGame::Things::GameFS::IsRealFileSystemPath(directory))
    {
        for (::System::String* subDirectory : ::System::iter(*(::ProjectZ::InGame::Things::GameFS::EnumerateRealDirectories(directory, recursive, acceptDirectory, skipDirectory))))
        {
            __yield->Add(subDirectory);
        }
        return __yield;
    }
    for (::System::String* subDirectory : ::System::iter(*(::ProjectZ::InGame::Things::GameFS::EnumeratePackagedDirectories(::ProjectZ::InGame::Things::GameFS::ToAssetPath(directory), recursive, acceptDirectory, skipDirectory))))
    {
        __yield->Add(subDirectory);
    }
    return __yield;
}

auto ::ProjectZ::InGame::Things::GameFS::EnumerateRealFiles(::System::String* directory, bool recursive, ::System::Delegate<bool(::System::String*)>* acceptFile, ::System::Delegate<bool(::System::String*)>* skipDirectory) -> ::System::Collections::Generic::IEnumerable<::System::String*>* {
    auto __yield = ::System::gc_new<::System::Collections::Generic::List<::System::String*>>();
    if ((!::System::IO::Directory::Exists(directory)))
    {
        return __yield;
    }
    for (::System::String* entry : ::System::iter(*(::System::IO::Directory::EnumerateFileSystemEntries(directory))))
    {
        ::System::String* name = ::System::IO::Path::GetFileName(entry);
        if (::System::IO::Directory::Exists(entry))
        {
            if ((recursive && ((skipDirectory == static_cast<::System::Delegate<bool(::System::String*)>*>(nullptr)) || (!skipDirectory->Invoke(name)))))
            {
                for (::System::String* file : ::System::iter(*(::ProjectZ::InGame::Things::GameFS::EnumerateRealFiles(entry, true, acceptFile, skipDirectory))))
                {
                    __yield->Add(file);
                }
            }
            continue;
        }
        if (((acceptFile == static_cast<::System::Delegate<bool(::System::String*)>*>(nullptr)) || acceptFile->Invoke(name)))
        {
            __yield->Add(::ProjectZ::InGame::Things::GameFS::NormalizePath(entry));
        }
    }
    return __yield;
}

auto ::ProjectZ::InGame::Things::GameFS::EnumerateRealDirectories(::System::String* directory, bool recursive, ::System::Delegate<bool(::System::String*)>* acceptDirectory, ::System::Delegate<bool(::System::String*)>* skipDirectory) -> ::System::Collections::Generic::IEnumerable<::System::String*>* {
    auto __yield = ::System::gc_new<::System::Collections::Generic::List<::System::String*>>();
    if ((!::System::IO::Directory::Exists(directory)))
    {
        return __yield;
    }
    for (::System::String* subDirectory : ::System::iter(*(::System::IO::Directory::EnumerateDirectories(directory))))
    {
        ::System::String* name = ::System::IO::Path::GetFileName(subDirectory);
        if (((skipDirectory != static_cast<::System::Delegate<bool(::System::String*)>*>(nullptr)) && skipDirectory->Invoke(name)))
        {
            continue;
        }
        if (((acceptDirectory == static_cast<::System::Delegate<bool(::System::String*)>*>(nullptr)) || acceptDirectory->Invoke(name)))
        {
            __yield->Add(::ProjectZ::InGame::Things::GameFS::NormalizePath(subDirectory));
        }
        if (recursive)
        {
            for (::System::String* sub : ::System::iter(*(::ProjectZ::InGame::Things::GameFS::EnumerateRealDirectories(subDirectory, true, acceptDirectory, skipDirectory))))
            {
                __yield->Add(sub);
            }
        }
    }
    return __yield;
}

auto ::ProjectZ::InGame::Things::GameFS::EnumeratePackagedFiles(::System::String* directory, bool recursive, ::System::Delegate<bool(::System::String*)>* acceptFile, ::System::Delegate<bool(::System::String*)>* skipDirectory) -> ::System::Collections::Generic::IEnumerable<::System::String*>* {
    auto __yield = ::System::gc_new<::System::Collections::Generic::List<::System::String*>>();
    for (::System::String* name : ::System::iter(*(::ProjectZ::InGame::Things::GameFS::List(directory))))
    {
        ::System::String* path = (::System::String::IsNullOrEmpty(directory) ? name : ::System::String::Concat({directory, __S(379), name}));
        if (::ProjectZ::InGame::Things::GameFS::IsDirectory(path))
        {
            if ((recursive && ((skipDirectory == static_cast<::System::Delegate<bool(::System::String*)>*>(nullptr)) || (!skipDirectory->Invoke(name)))))
            {
                for (::System::String* file : ::System::iter(*(::ProjectZ::InGame::Things::GameFS::EnumeratePackagedFiles(path, true, acceptFile, skipDirectory))))
                {
                    __yield->Add(file);
                }
            }
            continue;
        }
        if (((acceptFile == static_cast<::System::Delegate<bool(::System::String*)>*>(nullptr)) || acceptFile->Invoke(name)))
        {
            __yield->Add(path);
        }
    }
    return __yield;
}

auto ::ProjectZ::InGame::Things::GameFS::EnumeratePackagedDirectories(::System::String* directory, bool recursive, ::System::Delegate<bool(::System::String*)>* acceptDirectory, ::System::Delegate<bool(::System::String*)>* skipDirectory) -> ::System::Collections::Generic::IEnumerable<::System::String*>* {
    auto __yield = ::System::gc_new<::System::Collections::Generic::List<::System::String*>>();
    for (::System::String* name : ::System::iter(*(::ProjectZ::InGame::Things::GameFS::List(directory))))
    {
        ::System::String* path = (::System::String::IsNullOrEmpty(directory) ? name : ::System::String::Concat({directory, __S(379), name}));
        if ((!::ProjectZ::InGame::Things::GameFS::IsDirectory(path)))
        {
            continue;
        }
        if (((skipDirectory != static_cast<::System::Delegate<bool(::System::String*)>*>(nullptr)) && skipDirectory->Invoke(name)))
        {
            continue;
        }
        if (((acceptDirectory == static_cast<::System::Delegate<bool(::System::String*)>*>(nullptr)) || acceptDirectory->Invoke(name)))
        {
            __yield->Add(path);
        }
        if (recursive)
        {
            for (::System::String* subDirectory : ::System::iter(*(::ProjectZ::InGame::Things::GameFS::EnumeratePackagedDirectories(path, true, acceptDirectory, skipDirectory))))
            {
                __yield->Add(subDirectory);
            }
        }
    }
    return __yield;
}

auto ::ProjectZ::InGame::Things::GameFS::ReadAllBytes_Stream(::System::IO::Stream* stream) -> ::System::Array<uint8_t>* {
    ::System::IO::MemoryStream* memoryStream = ::System::gc_new<::System::IO::MemoryStream>();
    ::System::Finally __dispose_memoryStream([&]{ if (memoryStream) memoryStream->Dispose(); });
    stream->CopyTo(static_cast<::System::IO::Stream*>(memoryStream));
    return memoryStream->ToArray();
}

auto ::ProjectZ::InGame::Things::GameFS::ReadAllBytes_s(::System::String* path) -> ::System::Array<uint8_t>* {
    ::System::IO::Stream* stream = ::ProjectZ::InGame::Things::GameFS::OpenRead(path);
    ::System::Finally __dispose_stream([&]{ if (stream) stream->Dispose(); });
    return ::ProjectZ::InGame::Things::GameFS::ReadAllBytes_Stream(stream);
}

auto ::ProjectZ::InGame::Things::GameFS::get_PlatformFileSystem() -> ::ProjectZ::IPlatformFileSystem* {
    return ::ProjectZ::Game1::get_PlatformFileSystem();
}


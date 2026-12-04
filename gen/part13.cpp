// Generated. Do not edit.
#include "types_impl.h"
// ---- UiLabel.cs
auto ::ProjectZ::Base::UI::UiLabel::__ctor_Rectangle_SpriteFont_s_s_s_UiFunction_Color(::Microsoft::Xna::Framework::Rectangle rectangle, ::Microsoft::Xna::Framework::Graphics::SpriteFont* font, ::System::String* text, ::System::String* elementId, ::System::String* screen, ::System::Delegate<void(::ProjectZ::Base::UI::UiElement*)>* update, ::Microsoft::Xna::Framework::Color backgroundColor) -> ::ProjectZ::Base::UI::UiLabel* {
    this->::ProjectZ::Base::UI::UiElement::__ctor(elementId, screen);
    (this->Rectangle = rectangle);
    (this->UpdateFunction = update);
    (this->BackgroundColor = backgroundColor);
    (this->Font = font);
    this->set_Label(text);
    return this;
}

auto ::ProjectZ::Base::UI::UiLabel::__ctor_Rectangle_SpriteFont_s_s_s_UiFunction(::Microsoft::Xna::Framework::Rectangle rectangle, ::Microsoft::Xna::Framework::Graphics::SpriteFont* font, ::System::String* text, ::System::String* elementId, ::System::String* screen, ::System::Delegate<void(::ProjectZ::Base::UI::UiElement*)>* update) -> ::ProjectZ::Base::UI::UiLabel* {
    this->::ProjectZ::Base::UI::UiLabel::__ctor_Rectangle_SpriteFont_s_s_s_UiFunction_Color(rectangle, font, text, elementId, screen, update, ::Microsoft::Xna::Framework::Color::get_Transparent());
    return this;
}

auto ::ProjectZ::Base::UI::UiLabel::__ctor_Rectangle_s_s(::Microsoft::Xna::Framework::Rectangle rectangle, ::System::String* text, ::System::String* screen) -> ::ProjectZ::Base::UI::UiLabel* {
    this->::ProjectZ::Base::UI::UiElement::__ctor(__S(0), screen);
    (this->BackgroundColor = ::Microsoft::Xna::Framework::Color::get_Transparent());
    (this->Rectangle = rectangle);
    this->set_Label(text);
    return this;
}

auto ::ProjectZ::Base::UI::UiLabel::UpdateLabelPosition() -> void {
    (this->_textPosition = ::Microsoft::Xna::Framework::Vector2(static_cast<float>(static_cast<int32_t>((static_cast<float>(((this->Rectangle).X + ((this->Rectangle).Width / 2))) - ((this->Font->MeasureString(this->_label)).X / 2.0f)))), static_cast<float>(static_cast<int32_t>((static_cast<float>(((this->Rectangle).Y + ((this->Rectangle).Height / 2))) - ((this->Font->MeasureString(this->_label)).Y / 2.0f))))));
}

auto ::ProjectZ::Base::UI::UiLabel::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprWhite, this->Rectangle, this->BackgroundColor);
    spriteBatch->DrawString(this->Font, this->_label, this->_textPosition, this->FontColor);
}

auto ::ProjectZ::Base::UI::UiLabel::get_Label() -> ::System::String* {
    return this->_label;
}

void ::ProjectZ::Base::UI::UiLabel::set_Label(::System::String* value) {
    (this->_label = value);
    this->UpdateLabelPosition();
}

// ---- VirtualStick.cs
auto ::ProjectZ::InGame::Controls::VirtualStick::__ctor(::System::String* sprite, ::Microsoft::Xna::Framework::Vector2 center, float radius) -> ::ProjectZ::InGame::Controls::VirtualStick* {
    this->DisplayAlpha = (static_cast<float>(::ProjectZ::InGame::Things::GameSettings::TouchOpacity) * 0.01f);
    this->ShadowAlpha = (static_cast<float>(::ProjectZ::InGame::Things::GameSettings::ShadowOpacity) * 0.01f);
    (this->BaseSprite = ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(676)));
    (this->HeadSprite = ::ProjectZ::InGame::Graphics::Resources::GetSprite(sprite));
    (this->Center = center);
    (this->DefaultCenter = center);
    (this->AnchorCenter = center);
    (this->Radius = radius);
    (this->IsDown = false);
    (this->WasDown = false);
    (this->TouchId = ::System::Nullable<int32_t>{});
    (this->KnobPosition = center);
    (this->Output = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    return this;
}

auto ::ProjectZ::InGame::Controls::VirtualStick::BeginUpdate() -> void {
    (this->WasDown = this->IsDown);
    (this->IsDown = false);
    (this->Output = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->KnobPosition = this->Center);
}

auto ::ProjectZ::InGame::Controls::VirtualStick::Pressed() -> bool {
    return (this->IsDown && (!this->WasDown));
}

auto ::ProjectZ::InGame::Controls::VirtualStick::Released() -> bool {
    return ((!this->IsDown) && this->WasDown);
}

auto ::ProjectZ::InGame::Controls::VirtualStick::Contains(::Microsoft::Xna::Framework::Point point) -> bool {
    return (::Microsoft::Xna::Framework::Vector2::Distance(this->Center, (point).ToVector2()) <= this->Radius);
}

auto ::ProjectZ::InGame::Controls::VirtualStick::ContainsExpanded(::Microsoft::Xna::Framework::Point point, float padding) -> bool {
    return (::Microsoft::Xna::Framework::Vector2::Distance(this->Center, (point).ToVector2()) <= (this->Radius + padding));
}

auto ::ProjectZ::InGame::Controls::VirtualStick::SetTouchPosition(::Microsoft::Xna::Framework::Vector2 position) -> void {
    ::Microsoft::Xna::Framework::Vector2 offset = (position - this->Center);
    float length = (offset).Length();
    if (((length > this->Radius) && (length > 0.0f)))
    {
        (offset = ((offset / length) * this->Radius));
    }
    (this->KnobPosition = (this->Center + offset));
    if ((this->Radius <= 0.0f))
    {
        (this->Output = ::Microsoft::Xna::Framework::Vector2::get_Zero());
        return;
    }
    ::Microsoft::Xna::Framework::Vector2 rawOutput = (offset / this->Radius);
    float rawLength = (rawOutput).Length();
    float deadZone = ::ProjectZ::InGame::Things::GameSettings::DeadZone;
    if ((rawLength <= deadZone))
    {
        (this->Output = ::Microsoft::Xna::Framework::Vector2::get_Zero());
        return;
    }
    float scaledLength = ((rawLength - deadZone) / (1.0f - deadZone));
    (scaledLength = ::Microsoft::Xna::Framework::MathHelper::Clamp(scaledLength, 0.0f, 1.0f));
    if ((rawLength > 0.0f))
    {
        (this->Output = (::Microsoft::Xna::Framework::Vector2::Normalize(rawOutput) * scaledLength));
    }
    else
    {
        (this->Output = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    }
}

// ---- AiDeepWaterState.cs
auto ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDeepWaterState::__ctor(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* body) -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDeepWaterState* {
    this->FallTime = 100;
    (this->_body = body);
    (this->_body->OnDeepWaterFunction = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)19, __t1, [__t1]() -> void { __t1->OnDeepWaterCollision(); }); }()));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDeepWaterState::OnDeepWaterCollision() -> void {
    if ((this->_lastDeepWaterCollision != ::ProjectZ::Game1::TotalGameTimeLast))
    {
        (this->_deepWaterCounter = static_cast<float>(this->FallTime));
    }
    (this->_deepWaterCounter -= ::ProjectZ::Game1::DeltaTime);
    (this->_lastDeepWaterCollision = ::ProjectZ::Game1::TotalGameTime);
    if ((this->_deepWaterCounter < 0.0f))
    {
        this->FallDeath();
    }
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDeepWaterState::FallDeath() -> void {
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(692), true, 1.0f, 0.0f, false, 0.0f);
    ::ProjectZ::InGame::GameObjects::Effects::ObjAnimator* fallAnimation = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_s_s_b(this->_body->Owner->Map, static_cast<int32_t>(((this->_body->Position->get_X() + this->_body->get_OffsetX()) + (this->_body->get_Width() / 2.0f))), static_cast<int32_t>(((this->_body->Position->get_Y() + this->_body->get_OffsetY()) + (this->_body->get_Height() / 2.0f))), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(693), __S(96), true);
    this->_body->Owner->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(fallAnimation));
    this->_body->Owner->Map->Objects->DeleteObjects->Add(this->_body->Owner);
    { auto __t1 = this->OnDrown; if (__t1 != nullptr) { __t1->Invoke(); } };
}

// ---- AiTriggerTimer.cs
auto ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerTimer::__ctor(int32_t startTime) -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerTimer* {
    this->::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger::__ctor();
    (this->StartTime = startTime);
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerTimer::OnInit() -> void {
    (this->State = false);
    (this->CurrentTime = static_cast<double>(this->StartTime));
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerTimer::Update() -> void {
    if ((this->CurrentTime > 0.0))
    {
        (this->CurrentTime -= static_cast<double>(::ProjectZ::Game1::DeltaTime));
    }
    if ((this->CurrentTime <= 0.0))
    {
        (this->State = true);
    }
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerTimer::Reset() -> void {
    (this->CurrentTime = static_cast<double>(this->StartTime));
    (this->State = false);
}

// ---- BodyComponent.cs
auto ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::__ctor(::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition* position, int32_t offsetX, int32_t offsetY, int32_t width, int32_t height, int32_t depth) -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* {
    this->FieldRectangle = ::ProjectZ::Base::RectangleF::Empty;
    this->CurrentFieldState = ::ProjectZ::InGame::Map::MapStates_FieldStates::Init;
    this->CollisionTypes = ::ProjectZ::InGame::Things::Values_CollisionTypes::Normal;
    this->CornerCorrection = false;
    this->CornerCorrectionThreshold = 2.0f;
    this->MaxStepHeight = 1;
    this->MaxJumpHeight = 4.0f;
    this->Drag = 0.8f;
    this->DragAir = 0.9f;
    this->DragWater = 0.95f;
    this->Gravity = -0.25f;
    this->Gravity2D = 0.1f;
    this->Gravity2DWater = 0.025f;
    this->Bounciness = 0.0f;
    this->Bounciness2D = 0.0f;
    this->SpeedMultiply = 1.0f;
    this->AbsorbPercentage = 0.85f;
    this->AbsorbStop = 0.15f;
    this->MaxSlideDistance = 6.0f;
    this->InsideCollisionEscape = 0.0f;
    this->DeepWaterOffset = -3;
    this->Level = 0;
    this->SimpleMovement = false;
    this->IgnoreCollision = false;
    this->IgnoreInsideCollision = true;
    this->IsActive = true;
    this->IsGrounded = true;
    this->WasGrounded = true;
    this->RestAdditionalMovement = true;
    this->SplashEffect = true;
    this->UpdateFieldState = true;
    this->FieldLocked = true;
    this->::ProjectZ::InGame::GameObjects::Base::Components::Component::__ctor();
    (this->Position = position);
    (this->BodyBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(position, static_cast<float>(offsetX), static_cast<float>(offsetY), static_cast<float>(width), static_cast<float>(height), static_cast<float>(depth)));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::get_Width() -> float {
    return (this->BodyBox->Box).Width;
}

void ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::set_Width(float value) {
    ((this->BodyBox->Box).Width = value);
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::get_Height() -> float {
    return (this->BodyBox->Box).Height;
}

void ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::set_Height(float value) {
    ((this->BodyBox->Box).Height = value);
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::get_Depth() -> float {
    return (this->BodyBox->Box).Depth;
}

void ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::set_Depth(float value) {
    ((this->BodyBox->Box).Depth = value);
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::get_OffsetX() -> float {
    return this->BodyBox->OffsetX;
}

void ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::set_OffsetX(float value) {
    (this->BodyBox->OffsetX = value);
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::get_OffsetY() -> float {
    return this->BodyBox->OffsetY;
}

void ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::set_OffsetY(float value) {
    (this->BodyBox->OffsetY = value);
}

// ---- MovingSolidComponent.cs
auto ::ProjectZ::InGame::GameObjects::Base::Components::MovingSolidComponent::__ctor(::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* solidBox) -> ::ProjectZ::InGame::GameObjects::Base::Components::MovingSolidComponent* {
    this->PushTypes = ::ProjectZ::InGame::Things::Values_CollisionTypes::Normal;
    this->IsActive = true;
    this->::ProjectZ::InGame::GameObjects::Base::Components::Component::__ctor();
    (this->SolidBox = solidBox);
    return this;
}

// ---- UpdateComponent.cs
auto ::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent* {
    this->IsActive = true;
    this->::ProjectZ::InGame::GameObjects::Base::Components::Component::__ctor();
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::__ctor_UpdateTemplate(::System::Delegate<void()>* updateFunction) -> ::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent* {
    this->IsActive = true;
    this->::ProjectZ::InGame::GameObjects::Base::Components::Component::__ctor();
    (this->UpdateFunction = updateFunction);
    return this;
}

// ---- ComponentPool.cs
auto ::ProjectZ::InGame::GameObjects::Base::Pools::ComponentPool::__ctor(::ProjectZ::InGame::Map::Map* map, int32_t width, int32_t height, int32_t tileWidth, int32_t tileHeight) -> ::ProjectZ::InGame::GameObjects::Base::Pools::ComponentPool* {
    this->NoneTiledObjects = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    (this->Map = map);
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
    (this->ComponentTiles = ::System::Array2<::ProjectZ::InGame::GameObjects::Base::Pools::ComponentPool_ObjectTile*>::New(static_cast<int32_t>(::System::Math::Ceiling(static_cast<double>((static_cast<float>(tWidth) / static_cast<float>(this->TileWidth))))), static_cast<int32_t>(::System::Math::Ceiling(static_cast<double>((static_cast<float>(tHeight) / static_cast<float>(this->TileHeight)))))));
    {
        int32_t y = 0;
        for (; (y < this->ComponentTiles->GetLength(1)); (y++))
        {
            {
                int32_t x = 0;
                for (; (x < this->ComponentTiles->GetLength(0)); (x++))
                {
                    (this->ComponentTiles->at(x, y) = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Pools::ComponentPool_ObjectTile>())->__ctor());
                }
            }
        }
    }
    return this;
}

// [perf-lazytile] ObjectTile lists are created by the first Add; reads of a tile
// without one see a shared empty list (never written: Add goes through __objTileList).
static inline ::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>* __objTileList(::ProjectZ::InGame::GameObjects::Base::Pools::ComponentPool_ObjectTile* t) {
    if (!t->GameObjects) t->GameObjects = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    return t->GameObjects;
}
static inline ::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>* __objTileRead(::ProjectZ::InGame::GameObjects::Base::Pools::ComponentPool_ObjectTile* t) {
    static ::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>* s_empty = nullptr;
    if (t->GameObjects) return t->GameObjects;
    if (!s_empty) { s_empty = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>(); ::System::gc::pin(s_empty); }
    return s_empty;
}
auto ::ProjectZ::InGame::GameObjects::Base::Pools::ComponentPool::AddEntity(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject) -> void {
    auto __c_gameObject = ::System::gc_new<::System::Cell<::ProjectZ::InGame::GameObjects::Base::GameObject*>>(gameObject);
    if ((static_cast<::System::Object*>(__c_gameObject->v->EntityPosition) == static_cast<::System::Object*>(nullptr)))
    {
        this->NoneTiledObjects->Add(__c_gameObject->v);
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
                    __objTileList(this->ComponentTiles->at(x, y))->Add(__c_gameObject->v);
                }
            }
        }
    }
    (__c_gameObject->v->EntityPoolPosition = ::Microsoft::Xna::Framework::Point(left, top));
    __c_gameObject->v->EntityPosition->set_LastPosition(__c_gameObject->v->EntityPosition->get_Position());
    __c_gameObject->v->EntityPosition->AddPositionListener(::System::TypeOf<::ProjectZ::InGame::GameObjects::Base::Pools::ComponentPool>(), ::System::Delegate<void(::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition*)>::New({static_cast<::System::Object*>(this), __c_gameObject}, [=, this](::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition* position) -> void
        {
            this->UpdatePartition(__c_gameObject->v);
            return;
        }));
}

auto ::ProjectZ::InGame::GameObjects::Base::Pools::ComponentPool::RemoveEntity(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject) -> void {
    if ((static_cast<::System::Object*>(gameObject->EntityPosition) == static_cast<::System::Object*>(nullptr)))
    {
        this->NoneTiledObjects->Remove(gameObject);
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
                    if (auto* __l = this->ComponentTiles->at(x, y)->GameObjects) __l->Remove(gameObject);
                }
            }
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Base::Pools::ComponentPool::UpdatePartition(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject) -> void {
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
                        if (auto* __l = this->ComponentTiles->at(x, y)->GameObjects) __l->Remove(gameObject);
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
                        __objTileList(this->ComponentTiles->at(x, y))->Add(gameObject);
                    }
                }
            }
        }
    }
    (gameObject->EntityPoolPosition = ::Microsoft::Xna::Framework::Point(leftNew, topNew));
}

auto ::ProjectZ::InGame::GameObjects::Base::Pools::ComponentPool::GetObjectList(::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>* gameObjectList, int32_t recLeft, int32_t recTop, int32_t recWidth, int32_t recHeight) -> void {
    int32_t left = (recLeft / this->TileWidth);
    int32_t right = ((recLeft + recWidth) / this->TileWidth);
    int32_t top = (recTop / this->TileHeight);
    int32_t bottom = ((recTop + recHeight) / this->TileHeight);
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
                    for (::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject : ::System::iter(*(__objTileRead(this->ComponentTiles->at(x, y)))))
                    {
                        if (((((((gameObject->EntityPoolPosition).X == x) && ((gameObject->EntityPoolPosition).Y == y)) || ((x == left) && (y == top))) || (((gameObject->EntityPoolPosition).X == x) && (y == top))) || ((x == left) && ((gameObject->EntityPoolPosition).Y == y))))
                        {
                            gameObjectList->Add(gameObject);
                        }
                    }
                }
            }
        }
    }
    for (::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject : ::System::iter(*(this->NoneTiledObjects)))
    {
        gameObjectList->Add(gameObject);
    }
}

auto ::ProjectZ::InGame::GameObjects::Base::Pools::ComponentPool::GetObjectOfType(int32_t recLeft, int32_t recTop, int32_t recWidth, int32_t recHeight, ::System::Type* type) -> ::ProjectZ::InGame::GameObjects::Base::GameObject* {
    int32_t left = (recLeft / this->TileWidth);
    int32_t right = ((recLeft + recWidth) / this->TileWidth);
    int32_t top = (recTop / this->TileHeight);
    int32_t bottom = ((recTop + recHeight) / this->TileHeight);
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
                    for (::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject : ::System::iter(*(__objTileRead(this->ComponentTiles->at(x, y)))))
                    {
                        if ((((((((gameObject->EntityPoolPosition).X == x) && ((gameObject->EntityPoolPosition).Y == y)) || ((x == left) && (y == top))) || (((gameObject->EntityPoolPosition).X == x) && (y == top))) || ((x == left) && ((gameObject->EntityPoolPosition).Y == y))) && (gameObject->GetType() == type)))
                        {
                            return gameObject;
                        }
                    }
                }
            }
        }
    }
    for (::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject : ::System::iter(*(this->NoneTiledObjects)))
    {
        if ((gameObject->GetType() == type))
        {
            return gameObject;
        }
    }
    return static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(nullptr);
}

auto ::ProjectZ::InGame::GameObjects::Base::Pools::ComponentPool::GetComponentList(::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>* gameObjectList, int32_t recLeft, int32_t recTop, int32_t recWidth, int32_t recHeight, int32_t componentMask) -> void {
    int32_t left = (recLeft / this->TileWidth);
    int32_t right = ((recLeft + recWidth) / this->TileWidth);
    int32_t top = (recTop / this->TileHeight);
    int32_t bottom = ((recTop + recHeight) / this->TileHeight);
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
                    for (::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject : ::System::iter(*(__objTileRead(this->ComponentTiles->at(x, y)))))
                    {
                        if ((((gameObject->ComponentsMask & componentMask) != 0) && ((((((gameObject->EntityPoolPosition).X == x) && ((gameObject->EntityPoolPosition).Y == y)) || ((x == left) && (y == top))) || (((gameObject->EntityPoolPosition).X == x) && (y == top))) || ((x == left) && ((gameObject->EntityPoolPosition).Y == y)))))
                        {
                            gameObjectList->Add(gameObject);
                        }
                    }
                }
            }
        }
    }
    for (::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject : ::System::iter(*(this->NoneTiledObjects)))
    {
        if (((gameObject->ComponentsMask & componentMask) != 0))
        {
            gameObjectList->Add(gameObject);
        }
    }
}

// ---- BossHotHeadSplash.cs
auto ::ProjectZ::InGame::GameObjects::Bosses::BossHotHeadSplash::__ctor(::ProjectZ::InGame::Map::Map* map, ::ProjectZ::InGame::GameObjects::Bosses::BossHotHead* owner, ::Microsoft::Xna::Framework::Vector2 position, ::Microsoft::Xna::Framework::Vector2 velocity) -> ::ProjectZ::InGame::GameObjects::Bosses::BossHotHeadSplash* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f((position).X, (position).Y, 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -16, 16, 16));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(937), false));
    this->_animator->Play_s(__S(928));
    (this->_owner = owner);
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    (this->_animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2::get_Zero()));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -5, -10, 10, 10, 8); (__t1->Gravity = -0.1f); (__t1->CollisionTypes = ::ProjectZ::InGame::Things::Values_CollisionTypes::None); (__t1->Velocity = ::Microsoft::Xna::Framework::Vector3(0.0f, 0.0f, 2.25f)); (__t1->VelocityTarget = ::Microsoft::Xna::Framework::Vector2((velocity).X, (velocity).Y)); (__t1->IsGrounded = false); return __t1; }()));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateFlying = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t2 = this; return ::System::Delegate<void()>::Method((intptr_t)326, __t2, [__t2]() -> void { __t2->UpdateFlying(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateSplash = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t3 = this; return ::System::Delegate<void()>::Method((intptr_t)327, __t3, [__t3]() -> void { __t3->UpdateSplash(); }); }()));
    this->_aiComponent->States->Add(__S(885), stateFlying);
    this->_aiComponent->States->Add(__S(953), stateSplash);
    this->_aiComponent->ChangeState(__S(885), false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageCollider = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -5.0f, -10.0f, 0.0f, 10.0f, 10.0f, 8.0f, true);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_animationComponent));
    ([&]() { auto __t4 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t5 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent* { auto __t6 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageCollider, ::ProjectZ::InGame::Things::HitType::Enemy, 16); (__t6->OnDamagedPlayer = ([&]() { auto __t7 = this; return ::System::Delegate<void()>::Method((intptr_t)328, __t7, [__t7]() -> void { __t7->OnDamagedPlayer(); }); }())); return __t6; }())); this->AddComponent(__t4, __t5); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent>())->__ctor(this->_sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossHotHeadSplash::OnDamagedPlayer() -> void {
    if ((static_cast<::System::Object*>(this->_owner) != static_cast<::System::Object*>(nullptr)))
    {
        this->_owner->OnDamagedPlayer();
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossHotHeadSplash::UpdateFlying() -> void {
    if (this->_body->IsGrounded)
    {
        (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
        this->_animator->Play_s(__S(956));
        this->_aiComponent->ChangeState(__S(953), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossHotHeadSplash::UpdateSplash() -> void {
    if ((!this->_animator->IsPlaying))
    {
        this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    }
}

// ---- ObjBall.cs
auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjBall::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Dungeon::ObjBall* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1192));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjBall::__ctor_Map_i_i_s(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* saveKey) -> ::ProjectZ::InGame::GameObjects::Dungeon::ObjBall* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -32, 16, 32));
    (this->_saveStringPosX = ::System::String::Concat(saveKey, __S(1331)));
    (this->_saveStringPosY = ::System::String::Concat(saveKey, __S(1332)));
    (this->_spawnPosition = this->EntityPosition->get_Position());
    this->LoadPosition();
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -4, -10, 8, 10, 14); (__t1->CollisionTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(1572865)); (__t1->MoveCollision = ([&]() { auto __t2 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)1328, __t2, [__t2](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t2->Collision(__a0); }); }())); (__t1->DragAir = 1.0f); (__t1->Gravity = -0.125f); (__t1->Bounciness = 0.6f); (__t1->HoleAbsorb = ([&]() { auto __t3 = this; return ::System::Delegate<void()>::Method((intptr_t)1329, __t3, [__t3]() -> void { __t3->OnHoleAbsorb(); }); }())); return __t1; }()));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_s_CPosition_Vector2(__S(1192), this->EntityPosition, ::Microsoft::Xna::Framework::Vector2(-7.0f, -15.0f)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateIdle = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)1330, __t4, [__t4]() -> void { __t4->UpdateIdle(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateAbsorb = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateAbsorb->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(100, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)1331, __t5, [__t5]() -> void { __t5->EndAbsorb(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateWaiting = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateWaiting->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(650, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)1332, __t6, [__t6]() -> void { __t6->EndWait(); }); }()), true)));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((this->_repelSwitch = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerSwitch>())->__ctor(250))));
    this->_aiComponent->States->Add(__S(96), stateIdle);
    this->_aiComponent->States->Add(__S(1333), stateAbsorb);
    this->_aiComponent->States->Add(__S(1018), stateWaiting);
    this->_aiComponent->ChangeState(__S(96), false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* bodyBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, -7.0f, -12.0f, 14.0f, 12.0f, 14.0f);
    (this->_damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -7.0f, -14.0f, 0.0f, 14.0f, 14.0f, 14.0f, true));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    ([&]() { auto __t7 = ::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent::Index; auto __t8 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_carriableComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent* { auto __t12 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent>())->__ctor((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CRectangle>())->__ctor_CPosition_Rectangle_b(this->EntityPosition, ::Microsoft::Xna::Framework::Rectangle(-7, -14, 14, 14), false), ([&]() { auto __t9 = this; return ::System::Delegate<::Microsoft::Xna::Framework::Vector3()>::Method((intptr_t)1333, __t9, [__t9]() -> ::Microsoft::Xna::Framework::Vector3 { return __t9->CarryInit(); }); }()), ([&]() { auto __t10 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector3)>::Method((intptr_t)1334, __t10, [__t10](::Microsoft::Xna::Framework::Vector3 __a0) -> bool { return __t10->CarryUpdate(__a0); }); }()), ([&]() { auto __t11 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Vector2)>::Method((intptr_t)1335, __t11, [__t11](::Microsoft::Xna::Framework::Vector2 __a0) -> void { __t11->CarryThrow(__a0); }); }())); (__t12->IsInstant = true); (__t12->StartGrabbing = ([&]() { auto __t13 = this; return ::System::Delegate<void()>::Method((intptr_t)1336, __t13, [__t13]() -> void { __t13->StartGrabbing(); }); }())); return __t12; }()))); this->AddComponent(__t7, __t8); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(bodyBox, ([&]() { auto __t14 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)1337, __t14, [__t14](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t14->OnPush(__a0, __a1); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(bodyBox, ([&]() { auto __t15 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)1338, __t15, [__t15](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t15->OnHit(__a0, __a1, __a2, __a3, __a4); }); }()))));
    ([&]() { auto __t16 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t17 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent* { auto __t18 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(this->_damageBox, ::ProjectZ::InGame::Things::HitType::ThrownObject, 2); (__t18->IsActive = false); return __t18; }()))); this->AddComponent(__t16, __t17); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t19 = this; return ::System::Delegate<void()>::Method((intptr_t)1339, __t19, [__t19]() -> void { __t19->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent>())->__ctor_KeyChangeTemplate(([&]() { auto __t20 = this; return ::System::Delegate<void()>::Method((intptr_t)1340, __t20, [__t20]() -> void { __t20->OnKeyChange(); }); }()))));
    ([&]() { auto __t21 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index; auto __t22 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_drawComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent>())->__ctor(this->_sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer))); this->AddComponent(__t21, __t22); }());
    ([&]() { auto __t23 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index; auto __t24 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_shadowComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent>())->__ctor(this->_body, this->_sprite))); this->AddComponent(__t23, __t24); }());
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow>())->__ctor_Map_GameObject_i_s(map, static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(924));
    this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjBall::OnKeyChange() -> void {
    if (::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s_s(__S(1334), __S(7)), __S(73)))
    {
        ::Microsoft::Xna::Framework::Rectangle fieldRect = this->Map->GetField_CPosition(::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition);
        if ((!(fieldRect).Contains(this->EntityPosition->get_Position())))
        {
            this->ResetStartPosition();
        }
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(__S(1334), __S(7));
    }
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjBall::UpdateIdle() -> void {
    if ((::ProjectZ::InGame::Map::MapManager::ObjLink->IsTransitioning || ((this->_body->IsGrounded && (this->_body->Velocity == ::Microsoft::Xna::Framework::Vector3::get_Zero())) && this->_hasMoved)))
    {
        this->SavePosition();
    }
    (this->_hasMoved = (this->_body->Velocity != ::Microsoft::Xna::Framework::Vector3::get_Zero()));
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjBall::OnHoleAbsorb() -> void {
    if (this->_absorbed)
    {
        return;
    }
    (this->_absorbed = true);
    this->_aiComponent->ChangeState(__S(1333), false);
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjBall::ResetStartPosition() -> void {
    ((this->_body->Velocity).Z = -0.5f);
    this->EntityPosition->Set_Vector3(::Microsoft::Xna::Framework::Vector3((this->_spawnPosition).X, (this->_spawnPosition).Y, 32.0f));
    this->SavePosition();
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjBall::EndAbsorb() -> void {
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(695), true, 1.0f, 0.0f, false, 0.0f);
    ::ProjectZ::InGame::GameObjects::Effects::ObjAnimator* fallAnimation = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_s_s_b(this->Map, 0, 0, ::ProjectZ::InGame::Things::Values::LayerBottom, __S(696), __S(96), true);
    fallAnimation->EntityPosition->Set_Vector2(::Microsoft::Xna::Framework::Vector2((((this->_body->Position->get_X() + this->_body->get_OffsetX()) + (this->_body->get_Width() / 2.0f)) - 5.0f), (((this->_body->Position->get_Y() + this->_body->get_OffsetY()) + (this->_body->get_Height() / 2.0f)) - 5.0f)));
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(fallAnimation));
    this->ToWait();
    this->ResetStartPosition();
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjBall::ToWait() -> void {
    this->_aiComponent->ChangeState(__S(1018), false);
    (this->_drawComponent->IsActive = false);
    (this->_shadowComponent->IsActive = false);
    (this->_body->IsActive = false);
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjBall::EndWait() -> void {
    (this->_absorbed = false);
    (this->_drawComponent->IsActive = true);
    (this->_shadowComponent->IsActive = true);
    (this->_body->IsActive = true);
    this->_aiComponent->ChangeState(__S(96), false);
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjBall::Update() -> void {
    if (this->_hitEnemies)
    {
        ::ProjectZ::InGame::Things::Values_HitCollision collision = this->Map->Objects->Hit_GameObject_Vector2_Box_HitType_i_b_b(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->EntityPosition->get_Position(), this->_damageBox->Box, ::ProjectZ::InGame::Things::HitType::ThrownObject, 2, false, true);
        if ((collision != ::ProjectZ::InGame::Things::Values_HitCollision::None))
        {
            ((this->_body->Velocity).X = ((-(this->_body->Velocity).X) * 0.45f));
            ((this->_body->Velocity).Y = ((-(this->_body->Velocity).Y) * 0.45f));
        }
    }
    if ((this->EntityPosition->Z > 4.0f))
    {
        (this->_body->CollisionTypesIgnore = ::ProjectZ::InGame::Things::Values_CollisionTypes::ThrowIgnore);
    }
    else
    {
        (this->_body->CollisionTypesIgnore = ::ProjectZ::InGame::Things::Values_CollisionTypes::None);
    }
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjBall::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* originObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if ((static_cast<::System::Object*>(originObject) == static_cast<::System::Object*>(this)))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    if (((hitType == ::ProjectZ::InGame::Things::HitType::MagicRod) || (hitType == ::ProjectZ::InGame::Things::HitType::Boomerang)))
    {
        return static_cast<::ProjectZ::InGame::Things::Values_HitCollision>(258);
    }
    if (this->_repelSwitch->State)
    {
        this->_repelSwitch->Reset();
        ((this->_body->Velocity).X = ((direction).X * 0.5f));
        ((this->_body->Velocity).Y = ((direction).Y * 0.5f));
        return ::ProjectZ::InGame::Things::Values_HitCollision::RepellingParticle;
    }
    return ::ProjectZ::InGame::Things::Values_HitCollision::None;
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjBall::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType pushType) -> bool {
    if ((pushType == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact))
    {
        return true;
    }
    return false;
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjBall::StartGrabbing() -> void {
    if (this->_isThrown)
    {
        (::ProjectZ::InGame::Map::MapManager::ObjLink->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle);
    }
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjBall::CarryInit() -> ::Microsoft::Xna::Framework::Vector3 {
    (this->_body->IsActive = false);
    return ::Microsoft::Xna::Framework::Vector3(this->EntityPosition->get_X(), this->EntityPosition->get_Y(), this->EntityPosition->Z);
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjBall::CarryUpdate(::Microsoft::Xna::Framework::Vector3 newPosition) -> bool {
    this->EntityPosition->Set_Vector3(::Microsoft::Xna::Framework::Vector3((newPosition).X, (newPosition).Y, (newPosition).Z));
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjBall::CarryThrow(::Microsoft::Xna::Framework::Vector2 velocity) -> void {
    this->Release();
    (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3((velocity * 0.825f), 0.5f));
    (this->_body->Level = ::ProjectZ::InGame::Map::MapStates::GetLevel(::ProjectZ::InGame::Map::MapManager::ObjLink->get_Body()->CurrentFieldState));
    (this->_body->DragAir = 1.0f);
    (this->_hitEnemies = true);
    (this->_isThrown = true);
    (this->_carriableComponent->Thrown = true);
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjBall::Release() -> void {
    (this->_body->JumpStartHeight = 0.0f);
    (this->_body->IsGrounded = false);
    (this->_body->IsActive = true);
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjBall::Collision(::ProjectZ::InGame::Things::Values_BodyCollision direction) -> void {
    if (((direction & ::ProjectZ::InGame::Things::Values_BodyCollision::Floor) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)))
    {
        (this->_damageField->IsActive = false);
        (this->_hitEnemies = false);
        (this->_isThrown = false);
        (this->_carriableComponent->Thrown = false);
        (this->_body->Level = 0);
        (this->_body->DragAir *= 0.965f);
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1335), true, 1.0f, 0.0f, false, 0.0f);
    }
    if (((direction & ::ProjectZ::InGame::Things::Values_BodyCollision::Horizontal) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)))
    {
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(238), true, 1.0f, 0.0f, false, 0.0f);
        ((this->_body->Velocity).X = ((-(this->_body->Velocity).X) * 0.45f));
    }
    if (((direction & ::ProjectZ::InGame::Things::Values_BodyCollision::Vertical) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)))
    {
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(238), true, 1.0f, 0.0f, false, 0.0f);
        ((this->_body->Velocity).Y = ((-(this->_body->Velocity).Y) * 0.45f));
    }
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjBall::LoadPosition() -> void {
    if (::System::String::IsNullOrEmpty(this->_saveStringPosX))
    {
        return;
    }
    int32_t posX = ::ProjectZ::Game1::GameManager->SaveManager->GetInt_s_i(this->_saveStringPosX, static_cast<int32_t>(this->EntityPosition->get_X()));
    int32_t posY = ::ProjectZ::Game1::GameManager->SaveManager->GetInt_s_i(this->_saveStringPosY, static_cast<int32_t>(this->EntityPosition->get_Y()));
    this->EntityPosition->Set_Vector2(::Microsoft::Xna::Framework::Vector2(static_cast<float>(posX), static_cast<float>(posY)));
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjBall::SavePosition() -> void {
    if (::System::String::IsNullOrEmpty(this->_saveStringPosX))
    {
        return;
    }
    ::ProjectZ::Game1::GameManager->SaveManager->SetInt(this->_saveStringPosX, static_cast<int32_t>(this->EntityPosition->get_X()));
    ::ProjectZ::Game1::GameManager->SaveManager->SetInt(this->_saveStringPosY, static_cast<int32_t>(this->EntityPosition->get_Y()));
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjBall::get_Sprite() -> ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* {
    return this->_sprite;
}

// ---- ObjEggTeleporter.cs
auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjEggTeleporter::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Dungeon::ObjEggTeleporter* {
    this->_mapObjects = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->RoomStates = ::System::Array2<::ProjectZ::InGame::GameObjects::Dungeon::ObjEggTeleporter_RoomState>::New(4, 5);
    this->tempRoomStates = ::System::Array2<::ProjectZ::InGame::GameObjects::Dungeon::ObjEggTeleporter_RoomState>::New(4, 5);
    this->lastRoomX = 1;
    this->lastRoomY = 2;
    this->lightSpeed = 0.065f;
    this->darknessSpeed = 0.08f;
    this->tLit = 0.0f;
    this->tDark = 1.0f;
    this->tLightBleed = 0.845f;
    this->_movedPath = ::System::Array<int32_t>::New(7);
    this->_targetPath = ::System::Array<int32_t>::New(7);
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1376));
    (this->EditorColor = (::Microsoft::Xna::Framework::Color::get_Green() * 0.5f));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjEggTeleporter::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Dungeon::ObjEggTeleporter* {
    this->_mapObjects = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->RoomStates = ::System::Array2<::ProjectZ::InGame::GameObjects::Dungeon::ObjEggTeleporter_RoomState>::New(4, 5);
    this->tempRoomStates = ::System::Array2<::ProjectZ::InGame::GameObjects::Dungeon::ObjEggTeleporter_RoomState>::New(4, 5);
    this->lastRoomX = 1;
    this->lastRoomY = 2;
    this->lightSpeed = 0.065f;
    this->darknessSpeed = 0.08f;
    this->tLit = 0.0f;
    this->tDark = 1.0f;
    this->tLightBleed = 0.845f;
    this->_movedPath = ::System::Array<int32_t>::New(7);
    this->_targetPath = ::System::Array<int32_t>::New(7);
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    {
        int32_t y = 0;
        for (; (y < this->RoomStates->GetLength(1)); (y++))
        {
            {
                int32_t x = 0;
                for (; (x < this->RoomStates->GetLength(0)); (x++))
                {
                    (this->RoomStates->at(x, y) = ::ProjectZ::InGame::GameObjects::Dungeon::ObjEggTeleporter_RoomState{});
                    ((this->RoomStates->at(x, y)).Light = this->tDark);
                    ((this->RoomStates->at(x, y)).LightTarget = this->tDark);
                }
            }
        }
    }
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1392, __t1, [__t1]() -> void { __t1->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::LightDrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::LightDrawComponent>())->__ctor_DrawTemplate(([&]() { auto __t2 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)1393, __t2, [__t2](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t2->DrawLight(__a0); }); }()))));
    ::System::String* book_read = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(__S(1377));
    ::System::String* eggDirections = __S(7);
    if (((!::System::String::IsNullOrEmpty(book_read)) && ::System::String::op_Equality(book_read, __S(73))))
    {
        (eggDirections = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(__S(453)));
    }
    (this->_targetPath = ([&]() -> ::System::Array<int32_t>* {  auto __t3 = eggDirections; {  if (::System::String::op_Equality(__t3, __S(7))) return ::System::Array<int32_t>::Of({0, 0, 1, 2, 2, 1, 0}); } {  if (::System::String::op_Equality(__t3, __S(73))) return ::System::Array<int32_t>::Of({2, 1, 1, 2, 1, 1, 2}); } {  if (::System::String::op_Equality(__t3, __S(88))) return ::System::Array<int32_t>::Of({0, 1, 2, 1, 0, 1, 2}); } {  if (::System::String::op_Equality(__t3, __S(464))) return ::System::Array<int32_t>::Of({2, 2, 2, 2, 1, 1, 1}); } {  if (true) return ::System::Array<int32_t>::Of({0, 0, 1, 2, 2, 1, 0}); } return ::System::switch_fail<::System::Array<int32_t>*>(); }()));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjEggTeleporter::LeaveEggTeleportHack() -> void {
    if ((!::ProjectZ::InGame::Map::Camera::get_ClassicMode()))
    {
        return;
    }
    ::Microsoft::Xna::Framework::Vector2 pos = ::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position();
    int32_t dir = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::GetDirection(::ProjectZ::InGame::Map::MapManager::ObjLink->LastMoveVector, 3.926991f);
    if (((((this->roomY == 1) && ((pos).Y > 240.0f)) && ((pos).Y < 256.0f)) && (dir == 3)))
    {
        ::Microsoft::Xna::Framework::Vector2 offset = ::Microsoft::Xna::Framework::Vector2(0.0f, static_cast<float>(::ProjectZ::InGame::Things::Values::FieldHeight));
        ::Microsoft::Xna::Framework::Vector2 newpos = (::Microsoft::Xna::Framework::Vector2(::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->get_X(), ::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->get_Y()) + offset);
        (::ProjectZ::InGame::Map::Camera::SnapCameraTimer = 50.0f);
        ::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->Set_Vector2(newpos);
        this->_mapObjects->Clear();
        this->Map->Objects->GetComponentList(this->_mapObjects, (static_cast<int32_t>(::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->get_X()) - 200), (static_cast<int32_t>(::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->get_Y()) - 200), 400, 400, ::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Mask);
        for (::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject : ::System::iter(*(this->_mapObjects)))
        {
            if ((dynamic_cast<::ProjectZ::InGame::GameObjects::Things::ObjBoomerang*>(gameObject) != nullptr))
            {
                gameObject->EntityPosition->Offset(offset);
            }
            else
            {
                if ((dynamic_cast<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator*>(gameObject) != nullptr))
                {
                    this->Map->Objects->DeleteObjects->Add(gameObject);
                }
            }
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjEggTeleporter::Update() -> void {
    this->LeaveEggTeleportHack();
    if ((!this->_initLight))
    {
        this->InitLight();
    }
    this->UpdateRoom();
    float posX = ::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->get_X();
    float posY = (::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->get_Y() - 4.0f);
    (this->roomX = static_cast<int32_t>(((posX + 80.0f) / static_cast<float>(::ProjectZ::InGame::Things::Values::FieldWidth))));
    (this->roomY = static_cast<int32_t>((posY / static_cast<float>(::ProjectZ::InGame::Things::Values::FieldHeight))));
    {
        int32_t y = 0;
        for (; (y < this->RoomStates->GetLength(1)); (y++))
        {
            {
                int32_t x = 0;
                for (; (x < this->RoomStates->GetLength(0)); (x++))
                {
                    ::Microsoft::Xna::Framework::Vector2 center = (::Microsoft::Xna::Framework::Vector2((-80.0f + ((static_cast<float>(x) + 0.5f) * static_cast<float>(::ProjectZ::InGame::Things::Values::FieldWidth))), ((static_cast<float>(y) + 0.5f) * static_cast<float>(::ProjectZ::InGame::Things::Values::FieldHeight))) - ::Microsoft::Xna::Framework::Vector2(::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->get_X(), (::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->get_Y() - 4.0f)));
                    if (((((x == this->roomX) && (y == this->roomY)) || (((static_cast<float>(((::ProjectZ::InGame::Things::Values::FieldWidth / 2) - 8)) < ::System::Math::Abs((center).X)) && (::System::Math::Abs((center).X) < static_cast<float>(((::ProjectZ::InGame::Things::Values::FieldWidth / 2) + 8)))) && (::System::Math::Abs((center).Y) < 16.0f))) || (((static_cast<float>(((::ProjectZ::InGame::Things::Values::FieldHeight / 2) - 8)) < ::System::Math::Abs((center).Y)) && (::System::Math::Abs((center).Y) < static_cast<float>(((::ProjectZ::InGame::Things::Values::FieldHeight / 2) + 8)))) && (::System::Math::Abs((center).X) < 16.0f))))
                    {
                        if ((!(this->RoomStates->at(x, y)).Lit))
                        {
                            ((this->RoomStates->at(x, y)).Lit = true);
                            ((this->RoomStates->at(x, y)).LightTarget = this->tLit);
                            ((this->RoomStates->at(x, y)).Direction = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::GetDirection((-::Microsoft::Xna::Framework::Vector2((center).X, (center).Y)), 3.926991f));
                        }
                    }
                    else
                    {
                        if ((this->RoomStates->at(x, y)).Lit)
                        {
                            ((this->RoomStates->at(x, y)).Lit = false);
                            ((this->RoomStates->at(x, y)).LightTarget = this->tLightBleed);
                            ((this->RoomStates->at(x, y)).Direction = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::GetDirection((-::Microsoft::Xna::Framework::Vector2((center).X, (center).Y)), 3.926991f));
                        }
                    }
                    float tSpeed = (((this->RoomStates->at(x, y)).Light < (this->RoomStates->at(x, y)).LightTarget) ? this->darknessSpeed : this->lightSpeed);
                    float newLightValue = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::MoveToTarget_f_f_f((this->RoomStates->at(x, y)).Light, (this->RoomStates->at(x, y)).LightTarget, (tSpeed * ::ProjectZ::Game1::TimeMultiplier));
                    if ((this->RoomStates->at(x, y)).Lit)
                    {
                        if ((((this->RoomStates->at(x, y)).Direction % 2) == 0))
                        {
                            if ((((this->RoomStates->at(x, y)).Light > 0.45f) && (newLightValue <= 0.45f)))
                            {
                                this->SetRoomState(x, (y - 1), this->tLightBleed, 3);
                                this->SetRoomState(x, (y + 1), this->tLightBleed, 1);
                            }
                            if ((((this->RoomStates->at(x, y)).Light > 0.125f) && (newLightValue <= 0.125f)))
                            {
                                this->SetRoomState((x + (((this->RoomStates->at(x, y)).Direction == 0) ? 1 : -1)), y, this->tLightBleed, (this->RoomStates->at(x, y)).Direction);
                            }
                        }
                        else
                        {
                            if ((((this->RoomStates->at(x, y)).Direction % 2) == 1))
                            {
                                if ((((this->RoomStates->at(x, y)).Light > 0.385f) && (newLightValue <= 0.385f)))
                                {
                                    this->SetRoomState((x - 1), y, this->tLightBleed, 2);
                                    this->SetRoomState((x + 1), y, this->tLightBleed, 0);
                                }
                                if ((((this->RoomStates->at(x, y)).Light > 0.175f) && (newLightValue <= 0.175f)))
                                {
                                    this->SetRoomState(x, (y + (((this->RoomStates->at(x, y)).Direction == 1) ? 1 : -1)), this->tLightBleed, (this->RoomStates->at(x, y)).Direction);
                                }
                            }
                        }
                    }
                    else
                    {
                        if ((((this->RoomStates->at(x, y)).Direction % 2) == 0))
                        {
                            if ((((this->RoomStates->at(x, y)).Light < 0.35f) && (newLightValue >= 0.35f)))
                            {
                                this->SetRoomState(x, (y - 1), this->tDark, 3);
                                this->SetRoomState(x, (y + 1), this->tDark, 1);
                            }
                            if ((((this->RoomStates->at(x, y)).Light <= 0.0f) && (newLightValue > 0.0f)))
                            {
                                this->SetRoomState((x + (((this->RoomStates->at(x, y)).Direction == 0) ? 1 : -1)), y, this->tDark, (this->RoomStates->at(x, y)).Direction);
                            }
                        }
                        else
                        {
                            if ((((this->RoomStates->at(x, y)).Direction % 2) == 1))
                            {
                                if ((((this->RoomStates->at(x, y)).Light < 0.275f) && (newLightValue >= 0.275f)))
                                {
                                    this->SetRoomState((x - 1), y, this->tDark, 2);
                                    this->SetRoomState((x + 1), y, this->tDark, 0);
                                }
                                if ((((this->RoomStates->at(x, y)).Light < 0.1f) && (newLightValue >= 0.1f)))
                                {
                                    this->SetRoomState(x, (y + (((this->RoomStates->at(x, y)).Direction == 1) ? 1 : -1)), this->tDark, (this->RoomStates->at(x, y)).Direction);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    {
        int32_t y = 0;
        for (; (y < this->RoomStates->GetLength(1)); (y++))
        {
            {
                int32_t x = 0;
                for (; (x < this->RoomStates->GetLength(0)); (x++))
                {
                    float tSpeed = (((this->RoomStates->at(x, y)).Light < (this->RoomStates->at(x, y)).LightTarget) ? this->darknessSpeed : this->lightSpeed);
                    float newLightValue = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::MoveToTarget_f_f_f((this->RoomStates->at(x, y)).Light, (this->RoomStates->at(x, y)).LightTarget, (tSpeed * ::ProjectZ::Game1::TimeMultiplier));
                    ((this->RoomStates->at(x, y)).Light = newLightValue);
                }
            }
        }
    }
    (this->lastRoomX = this->roomX);
    (this->lastRoomY = this->roomY);
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjEggTeleporter::InitLight() -> void {
    (this->_initLight = true);
    float posX = ::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->get_X();
    float posY = (::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->get_Y() - 4.0f);
    (this->roomX = static_cast<int32_t>(((posX + 80.0f) / static_cast<float>(::ProjectZ::InGame::Things::Values::FieldWidth))));
    (this->roomY = static_cast<int32_t>((posY / static_cast<float>(::ProjectZ::InGame::Things::Values::FieldHeight))));
    this->SetRoomState(this->roomX, this->roomY, this->tLit, 0);
    this->SetRoomState((this->roomX - 1), this->roomY, this->tLightBleed, 2);
    this->SetRoomState((this->roomX + 1), this->roomY, this->tLightBleed, 0);
    this->SetRoomState(this->roomX, (this->roomY - 1), this->tLightBleed, 3);
    this->SetRoomState(this->roomX, (this->roomY + 1), this->tLightBleed, 1);
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjEggTeleporter::SetRoomState(int32_t xIndex, int32_t yIndex, float light, int32_t direction) -> void {
    if (((((0 <= xIndex) && (xIndex < this->RoomStates->GetLength(0))) && (0 <= yIndex)) && (yIndex < this->RoomStates->GetLength(1))))
    {
        ((this->RoomStates->at(xIndex, yIndex)).LightTarget = light);
        ((this->RoomStates->at(xIndex, yIndex)).Direction = direction);
    }
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjEggTeleporter::UpdateRoom() -> void {
    float posX = ::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->get_X();
    float posY = (::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->get_Y() - 4.0f);
    (this->roomX = static_cast<int32_t>(((posX + 80.0f) / static_cast<float>(::ProjectZ::InGame::Things::Values::FieldWidth))));
    (this->roomY = static_cast<int32_t>((posY / static_cast<float>(::ProjectZ::InGame::Things::Values::FieldHeight))));
    if (((this->roomX != this->lastRoomX) || (this->roomY != this->lastRoomY)))
    {
        ::Microsoft::Xna::Framework::Vector2 direction = (::Microsoft::Xna::Framework::Vector2(static_cast<float>(this->roomX), static_cast<float>(this->roomY)) - ::Microsoft::Xna::Framework::Vector2(static_cast<float>(this->lastRoomX), static_cast<float>(this->lastRoomY)));
        int32_t dir = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::GetDirection(direction, 3.926991f);
        (this->_movedPath->at(this->_pathIndex) = dir);
        (this->_foundPath = true);
        {
            int32_t i = 0;
            for (; (i < this->_movedPath->get_Length()); (i++))
            {
                if ((this->_movedPath->at((((this->_pathIndex + i) + 1) % 7)) != this->_targetPath->at(i)))
                {
                    (this->_foundPath = false);
                    break;
                }
            }
        }
        (this->_pathIndex = ((this->_pathIndex + 1) % 7));
    }
    int32_t dist = 16;
    if ((((this->_foundPath && (posY < static_cast<float>(((this->roomY * ::ProjectZ::InGame::Things::Values::FieldHeight) + dist)))) && ((this->roomX == 1) || (this->roomX == 2))) && (this->roomY == 1)))
    {
        if ((this->roomX == 2))
        {
            this->OffsetPlayer(-1, 0);
        }
    }
    else
    {
        if ((((this->_foundPath && (posY < static_cast<float>(((this->roomY * ::ProjectZ::InGame::Things::Values::FieldHeight) + dist)))) && ((this->roomX == 1) || (this->roomX == 2))) && (this->roomY == 2)))
        {
            this->OffsetPlayer(((this->roomX == 1) ? 0 : -1), -1);
        }
        else
        {
            if ((((posX < static_cast<float>((80 + dist))) && (this->roomX == 1)) && ((this->roomY == 1) || (this->roomY == 2))))
            {
                this->OffsetPlayer(1, 0);
            }
            else
            {
                if ((((posX > static_cast<float>(((80 + (::ProjectZ::InGame::Things::Values::FieldWidth * 2)) - dist))) && (this->roomX == 2)) && ((this->roomY == 1) || (this->roomY == 2))))
                {
                    this->OffsetPlayer(-1, 0);
                }
                else
                {
                    if ((((posY > static_cast<float>((((this->roomY + 1) * ::ProjectZ::InGame::Things::Values::FieldHeight) - dist))) && (this->roomX == 2)) && (this->roomY == 2)))
                    {
                        this->OffsetPlayer(-1, 0);
                    }
                    else
                    {
                        if (((((((((!::ProjectZ::InGame::Map::Camera::get_ClassicMode()) && (!this->_foundPath)) && ((this->roomX == 1) || (this->roomX == 2))) && (this->roomY == 1)) && (!(this->RoomStates->at(this->roomX, (this->roomY - 1))).Lit)) && ((this->RoomStates->at(this->roomX, (this->roomY - 1))).Light == (this->RoomStates->at(this->roomX, (this->roomY - 1))).LightTarget)) && (!(this->RoomStates->at(this->roomX, (this->roomY + 1))).Lit)) && ((this->RoomStates->at(this->roomX, (this->roomY + 1))).Light == (this->RoomStates->at(this->roomX, (this->roomY + 1))).LightTarget)))
                        {
                            this->OffsetPlayer(((this->roomX == 2) ? -1 : 0), 1);
                        }
                        else
                        {
                            if ((((((::ProjectZ::InGame::Map::Camera::get_ClassicMode() && (!this->_foundPath)) && ((this->roomX == 1) || (this->roomX == 2))) && (this->roomY == 1)) && (posY < static_cast<float>(((this->roomY * ::ProjectZ::InGame::Things::Values::FieldHeight) + dist)))) && (::ProjectZ::InGame::GameObjects::Base::AnimationHelper::GetDirection(::ProjectZ::InGame::Map::MapManager::ObjLink->LastMoveVector, 3.926991f) == 1)))
                            {
                                this->OffsetPlayer(((this->roomX == 2) ? -1 : 0), 1);
                            }
                        }
                    }
                }
            }
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjEggTeleporter::OffsetPlayer(int32_t offsetX, int32_t offsetY) -> void {
    {
        int32_t y = 0;
        for (; (y < this->RoomStates->GetLength(1)); (y++))
        {
            {
                int32_t x = 0;
                for (; (x < this->RoomStates->GetLength(0)); (x++))
                {
                    (this->tempRoomStates->at(x, y) = this->RoomStates->at(x, y));
                }
            }
        }
    }
    {
        int32_t y = 0;
        for (; (y < this->RoomStates->GetLength(1)); (y++))
        {
            {
                int32_t x = 0;
                for (; (x < this->RoomStates->GetLength(0)); (x++))
                {
                    (this->RoomStates->at((((x + offsetX) + this->RoomStates->GetLength(0)) % this->RoomStates->GetLength(0)), (((y + offsetY) + this->RoomStates->GetLength(1)) % this->RoomStates->GetLength(1))) = this->tempRoomStates->at(x, y));
                }
            }
        }
    }
    ::Microsoft::Xna::Framework::Vector2 offset = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((offsetX * ::ProjectZ::InGame::Things::Values::FieldWidth)), static_cast<float>((offsetY * ::ProjectZ::InGame::Things::Values::FieldHeight)));
    ::Microsoft::Xna::Framework::Vector2 newpos = (::Microsoft::Xna::Framework::Vector2(::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->get_X(), ::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->get_Y()) + offset);
    ::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->Set_Vector2(newpos);
    if (::ProjectZ::InGame::Map::Camera::get_ClassicMode())
    {
        (::ProjectZ::InGame::Map::Camera::SnapCameraTimer = 25.0f);
    }
    else
    {
        ::Microsoft::Xna::Framework::Vector2 goalPosition = ::ProjectZ::Game1::GameManager->MapManager->GetCameraTarget();
        ::ProjectZ::InGame::Map::MapManager::Camera->SoftUpdate(goalPosition);
    }
    this->_mapObjects->Clear();
    this->Map->Objects->GetComponentList(this->_mapObjects, (static_cast<int32_t>(::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->get_X()) - 200), (static_cast<int32_t>(::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->get_Y()) - 200), 400, 400, ::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Mask);
    for (::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject : ::System::iter(*(this->_mapObjects)))
    {
        if ((dynamic_cast<::ProjectZ::InGame::GameObjects::Things::ObjBoomerang*>(gameObject) != nullptr))
        {
            gameObject->EntityPosition->Offset(offset);
        }
        else
        {
            if ((dynamic_cast<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator*>(gameObject) != nullptr))
            {
                this->Map->Objects->DeleteObjects->Add(gameObject);
            }
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjEggTeleporter::DrawLight(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    if (::ProjectZ::InGame::Map::Camera::get_ClassicMode())
    {
        return;
    }
    spriteBatch->End();
    spriteBatch->Begin(static_cast<::Microsoft::Xna::Framework::Graphics::SpriteSortMode>(0), static_cast<::Microsoft::Xna::Framework::Graphics::BlendState*>(nullptr), ::Microsoft::Xna::Framework::Graphics::SamplerState::PointClamp, static_cast<::Microsoft::Xna::Framework::Graphics::DepthStencilState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::RasterizerState*>(nullptr), ::ProjectZ::InGame::Graphics::Resources::LightFadeShader, ::System::Nullable<::Microsoft::Xna::Framework::Matrix>((::Microsoft::Xna::Framework::Matrix)(::ProjectZ::InGame::Map::MapManager::Camera->get_TransformMatrix())));
    {
        int32_t y = 0;
        for (; (y < this->RoomStates->GetLength(1)); (y++))
        {
            {
                int32_t x = 0;
                for (; (x < this->RoomStates->GetLength(0)); (x++))
                {
                    float lightValue = (this->RoomStates->at(x, y)).Light;
                    if (((this->RoomStates->at(x, y)).Direction == 0))
                    {
                        spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprLightRoomH, ::Microsoft::Xna::Framework::Vector2(static_cast<float>((-80 + (x * ::ProjectZ::InGame::Things::Values::FieldWidth))), static_cast<float>((0 + (y * ::ProjectZ::InGame::Things::Values::FieldHeight)))), (::Microsoft::Xna::Framework::Color::get_Black() * lightValue));
                    }
                    else
                    {
                        if (((this->RoomStates->at(x, y)).Direction == 2))
                        {
                            spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprLightRoomH, ::Microsoft::Xna::Framework::Vector2(static_cast<float>((-80 + (x * ::ProjectZ::InGame::Things::Values::FieldWidth))), static_cast<float>((0 + (y * ::ProjectZ::InGame::Things::Values::FieldHeight)))), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(::Microsoft::Xna::Framework::Rectangle(0, 0, ::ProjectZ::InGame::Graphics::Resources::SprLightRoomH->get_Width(), ::ProjectZ::InGame::Graphics::Resources::SprLightRoomH->get_Height()))), (::Microsoft::Xna::Framework::Color::get_Black() * lightValue), 0.0f, ::Microsoft::Xna::Framework::Vector2::get_Zero(), 1.0f, static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(1), 0.0f);
                        }
                        else
                        {
                            if (((this->RoomStates->at(x, y)).Direction == 1))
                            {
                                spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprLightRoomV, ::Microsoft::Xna::Framework::Vector2(static_cast<float>((-80 + (x * ::ProjectZ::InGame::Things::Values::FieldWidth))), static_cast<float>((0 + (y * ::ProjectZ::InGame::Things::Values::FieldHeight)))), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(::Microsoft::Xna::Framework::Rectangle(0, 0, ::ProjectZ::InGame::Graphics::Resources::SprLightRoomH->get_Width(), ::ProjectZ::InGame::Graphics::Resources::SprLightRoomH->get_Height()))), (::Microsoft::Xna::Framework::Color::get_Black() * lightValue), 0.0f, ::Microsoft::Xna::Framework::Vector2::get_Zero(), 1.0f, static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(2), 0.0f);
                            }
                            else
                            {
                                spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprLightRoomV, ::Microsoft::Xna::Framework::Vector2(static_cast<float>((-80 + (x * ::ProjectZ::InGame::Things::Values::FieldWidth))), static_cast<float>((0 + (y * ::ProjectZ::InGame::Things::Values::FieldHeight)))), (::Microsoft::Xna::Framework::Color::get_Black() * lightValue));
                            }
                        }
                    }
                }
            }
        }
    }
    spriteBatch->End();
    spriteBatch->Begin(static_cast<::Microsoft::Xna::Framework::Graphics::SpriteSortMode>(0), ::ProjectZ::InGame::Map::MapManager::LightBlendState, ((::ProjectZ::InGame::Map::MapManager::Camera->Scale >= 1.0f) ? ::Microsoft::Xna::Framework::Graphics::SamplerState::PointWrap : ::Microsoft::Xna::Framework::Graphics::SamplerState::AnisotropicWrap), static_cast<::Microsoft::Xna::Framework::Graphics::DepthStencilState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::RasterizerState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::Effect*>(nullptr), ::System::Nullable<::Microsoft::Xna::Framework::Matrix>((::Microsoft::Xna::Framework::Matrix)(::ProjectZ::InGame::Map::MapManager::Camera->get_TransformMatrix())));
}

// ---- EnemyFlyingTileRespawner.cs
auto ::ProjectZ::InGame::GameObjects::Things::EnemyFlyingTileRespawner::__ctor(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* strKey, int32_t index_, int32_t mode) -> ::ProjectZ::InGame::GameObjects::Things::EnemyFlyingTileRespawner* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(0, 0, 16, 16));
    (this->_strKey = strKey);
    (this->_index = index_);
    (this->_mode = mode);
    (this->_fieldRect = this->Map->GetField_Vector2(::Microsoft::Xna::Framework::Vector2(static_cast<float>((posX + 8)), static_cast<float>((posY + 8)))));
    (this->_lastFieldTime = this->Map->GetUpdateState_Vector2(::Microsoft::Xna::Framework::Vector2(static_cast<float>((posX + 8)), static_cast<float>((posY + 8)))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1407, __t1, [__t1]() -> void { __t1->Update(); }); }()))));
    this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::EnemyFlyingTileRespawner::Update() -> void {
    if (::ProjectZ::InGame::Map::Camera::get_ClassicMode())
    {
        if (::ProjectZ::InGame::Map::MapManager::ObjLink->FieldTransition(this->_fieldRect))
        {
            this->SpawnTile();
        }
    }
    else
    {
        int32_t updateState = this->Map->GetUpdateState_Vector2(this->EntityPosition->get_Position());
        if ((this->_lastFieldTime < updateState))
        {
            this->SpawnTile();
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::EnemyFlyingTileRespawner::SpawnTile() -> void {
    ::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>* enemyTriggers = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    ::ProjectZ::InGame::GameObjects::Enemies::EnemyFlyingTile* flyingTile = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Enemies::EnemyFlyingTile>())->__ctor_Map_i_i_s_i_i(this->Map, static_cast<int32_t>(this->EntityPosition->get_X()), static_cast<int32_t>(this->EntityPosition->get_Y()), this->_strKey, this->_index, this->_mode);
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(flyingTile));
    this->Map->Objects->GetGameObjectsWithTag(enemyTriggers, ::ProjectZ::InGame::Things::Values_GameObjectTag::Utility, (this->_fieldRect).X, (this->_fieldRect).Y, (this->_fieldRect).Width, (this->_fieldRect).Height);
    for (::ProjectZ::InGame::GameObjects::Base::GameObject* trigger : ::System::iter(*(enemyTriggers)))
    {
        ::ProjectZ::InGame::GameObjects::Things::ObjEnemyTrigger* etrig{};
        if ((((etrig = dynamic_cast<::ProjectZ::InGame::GameObjects::Things::ObjEnemyTrigger*>(trigger)) != nullptr)))
        {
            etrig->EnemyTriggerList->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(flyingTile));
        }
    }
}

// ---- EnemyIronMask.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyIronMask::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyIronMask* {
    this->_moveSpeed = 0.5f;
    this->_moveSpeedUnprotected = 0.75f;
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::IronMask;
    this->_dropIndex = 4;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1186));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyIronMask::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyIronMask* {
    this->_moveSpeed = 0.5f;
    this->_moveSpeedUnprotected = 0.75f;
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::IronMask;
    this->_dropIndex = 4;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->ResetPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -16, 16, 16));
    (this->CanReset = true);
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)807, __t1, [__t1]() -> void { __t1->Reset(); }); }()));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1187), false));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition);
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, sprite, ::Microsoft::Xna::Framework::Vector2(-8.0f, -15.0f));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -6, -10, 12, 10, 8); (__t2->MoveCollision = ([&]() { auto __t3 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)808, __t3, [__t3](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t3->OnCollision(__a0); }); }())); (__t2->CollisionTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(1048593)); (__t2->AvoidTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(130)); (__t2->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_i_i(posX, posY))); (__t2->Bounciness = 0.25f); (__t2->Drag = 0.75f); return __t2; }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateIdle = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t4 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t4->Init = ([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)809, __t5, [__t5]() -> void { __t5->InitIdle(); }); }())); return __t4; }());
    stateIdle->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(1049), false);
            return;
        }), 350, 750)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateWalking = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t6 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t6->Init = ([&]() { auto __t7 = this; return ::System::Delegate<void()>::Method((intptr_t)810, __t7, [__t7]() -> void { __t7->InitWalking(); }); }())); return __t6; }());
    stateWalking->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(96), false);
            return;
        }), 750, 1000)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateStunned = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t8 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t8->Init = ([&]() { auto __t9 = this; return ::System::Delegate<void()>::Method((intptr_t)811, __t9, [__t9]() -> void { __t9->InitStunned(); }); }())); return __t8; }());
    stateStunned->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(1049), false);
            return;
        }), 1000, 1200)));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->States->Add(__S(96), stateIdle);
    this->_aiComponent->States->Add(__S(1049), stateWalking);
    this->_aiComponent->States->Add(__S(698), stateStunned);
    (this->_damageState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState* { auto __t10 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, this->_aiComponent, sprite, this->_lives, this->_dropIndex, true, true, 396); (__t10->OnBurn = ([&]() { auto __t11 = this; return ::System::Delegate<void()>::Method((intptr_t)812, __t11, [__t11]() -> void { __t11->OnBurn(); }); }())); return __t10; }()));
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiFallState>())->__ctor(this->_aiComponent, this->_body, ([&]() { auto __t12 = this; return ::System::Delegate<void()>::Method((intptr_t)813, __t12, [__t12]() -> void { __t12->OnHoleAbsorb(); }); }()), static_cast<::System::Delegate<void()>*>(nullptr), 600);
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDeepWaterState>())->__ctor(this->_body);
    this->_aiComponent->ChangeState(__S(96), false);
    (this->_direction = ::ProjectZ::Game1::RandomNumber->Next(0, 4));
    this->_animator->Play_s(::System::String::Concat(__S(1044), ::System::ToStr(this->_direction)));
    (this->_animator->IsPlaying = false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -4.0f, -8.0f, 0.0f, 8.0f, 6.0f, 16.0f, false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -7.0f, -14.0f, 0.0f, 14.0f, 14.0f, 8.0f, false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* pushableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -7.0f, -12.0f, 0.0f, 14.0f, 12.0f, 8.0f, false);
    ([&]() { auto __t13 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t14 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageBox, ::ProjectZ::InGame::Things::HitType::Enemy, 2))); this->AddComponent(__t13, __t14); }());
    ([&]() { auto __t15 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t16 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* { auto __t18 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableBox, ([&]() { auto __t17 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)814, __t17, [__t17](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t17->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())); (__t18->ArrowMultiplier = true); (__t18->BombMultiplier = true); (__t18->BoomerangMultiplier = true); return __t18; }()))); this->AddComponent(__t15, __t16); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    ([&]() { auto __t19 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t20 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_pushComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(pushableBox, ([&]() { auto __t21 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)815, __t21, [__t21](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t21->OnPush(__a0, __a1); }); }())))); this->AddComponent(__t19, __t20); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowCSpriteComponent>())->__ctor(sprite)));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyIronMask::Reset() -> void {
    (this->_isUnprotected = false);
    this->_animator->Play_s(::System::String::Concat(__S(1044), ::System::ToStr(this->_direction)));
    (this->_damageField->IsActive = true);
    (this->_hitComponent->IsActive = true);
    (this->_pushComponent->IsActive = true);
    this->_aiComponent->ChangeState(__S(96), false);
    this->_aiComponent->ChangeState(__S(96), false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyIronMask::OnBurn() -> void {
    this->_animator->Pause();
    (this->_damageField->IsActive = false);
    (this->_hitComponent->IsActive = false);
    (this->_pushComponent->IsActive = false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyIronMask::InitStunned() -> void {
    if ((!this->_isUnprotected))
    {
        (this->_animator->IsPlaying = false);
    }
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyIronMask::InitIdle() -> void {
    if ((!this->_isUnprotected))
    {
        (this->_animator->IsPlaying = false);
    }
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyIronMask::InitWalking() -> void {
    this->ChangeDirection();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyIronMask::ChangeDirection() -> void {
    (this->_direction = ::ProjectZ::Game1::RandomNumber->Next(0, 4));
    if ((!this->_isUnprotected))
    {
        this->_animator->Play_s(::System::String::Concat(__S(1044), ::System::ToStr(this->_direction)));
    }
    (this->_body->VelocityTarget = (::ProjectZ::InGame::GameObjects::Base::AnimationHelper::DirectionOffset->at(this->_direction) * (this->_isUnprotected ? this->_moveSpeedUnprotected : this->_moveSpeed)));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyIronMask::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    if ((type == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact))
    {
        (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3(((direction).X * 2.5f), ((direction).Y * 2.5f), (this->_body->Velocity).Z));
    }
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyIronMask::OnCollision(::ProjectZ::InGame::Things::Values_BodyCollision direction) -> void {
    if (!::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(1049)))
    {
        return;
    }
    this->_aiComponent->ChangeState(__S(96), false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyIronMask::OnHoleAbsorb() -> void {
    (this->_animator->SpeedMultiplier = 3.0f);
    if ((!this->_isUnprotected))
    {
        this->_animator->Play_s(::System::String::Concat(__S(1044), ::System::ToStr(this->_direction)));
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyIronMask::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* originObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if ((!this->_isUnprotected))
    {
        int32_t dir = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::GetDirection(direction, 3.926991f);
        bool isHitFront = (dir == ((this->_direction + 2) % 4));
        bool isHitBack = (dir == this->_direction);
        if ((isHitFront && (hitType == ::ProjectZ::InGame::Things::HitType::Hookshot)))
        {
            ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(478), true, 1.0f, 0.0f, false, 0.0f);
            (this->_isUnprotected = true);
            this->_animator->Play_s(__S(1188));
            this->_damageState->SetDamageState(false);
            return ::ProjectZ::InGame::Things::Values_HitCollision::Blocking;
        }
        else
        {
            if (((!isHitBack) && ((hitType & ::ProjectZ::InGame::Things::HitType::AnySword) != static_cast<::ProjectZ::InGame::Things::HitType>(0))))
            {
                (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3((direction * 0.75f), 0.0f));
                this->_aiComponent->ChangeState(__S(698), false);
                return ::ProjectZ::InGame::Things::Values_HitCollision::RepellingParticle;
            }
            else
            {
                if ((isHitFront && (hitType == ::ProjectZ::InGame::Things::HitType::Boomerang)))
                {
                    return ::ProjectZ::InGame::Things::Values_HitCollision::Blocking;
                }
                else
                {
                    if (((isHitFront && ((hitType & ::ProjectZ::InGame::Things::HitType::Bomb) == static_cast<::ProjectZ::InGame::Things::HitType>(0))) && ((hitType & ::ProjectZ::InGame::Things::HitType::ThrownObject) == static_cast<::ProjectZ::InGame::Things::HitType>(0))))
                    {
                        return static_cast<::ProjectZ::InGame::Things::Values_HitCollision>(280);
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
        (this->_pushComponent->IsActive = false);
    }
    return hit;
}

// ---- EnemyOctorokWinged.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyOctorokWinged::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyOctorokWinged* {
    this->_wingRectangle = ::Microsoft::Xna::Framework::Rectangle(160, 67, 8, 18);
    this->_shotOffset = ::System::Array<::Microsoft::Xna::Framework::Vector2>::Of({::Microsoft::Xna::Framework::Vector2(-8.0f, -1.0f), ::Microsoft::Xna::Framework::Vector2(0.0f, -6.0f), ::Microsoft::Xna::Framework::Vector2(8.0f, -1.0f), ::Microsoft::Xna::Framework::Vector2(0.0f, 11.0f)});
    this->_walkSpeed = 0.5f;
    this->_shotCooldown = 2000.0f;
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::OctorokWinged;
    this->_dropIndex = 2;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1241));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyOctorokWinged::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyOctorokWinged* {
    this->_wingRectangle = ::Microsoft::Xna::Framework::Rectangle(160, 67, 8, 18);
    this->_shotOffset = ::System::Array<::Microsoft::Xna::Framework::Vector2>::Of({::Microsoft::Xna::Framework::Vector2(-8.0f, -1.0f), ::Microsoft::Xna::Framework::Vector2(0.0f, -6.0f), ::Microsoft::Xna::Framework::Vector2(8.0f, -1.0f), ::Microsoft::Xna::Framework::Vector2(0.0f, 11.0f)});
    this->_walkSpeed = 0.5f;
    this->_shotCooldown = 2000.0f;
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::OctorokWinged;
    this->_dropIndex = 2;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 15)), 0.0f));
    (this->ResetPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 15)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -31, 16, 32));
    (this->CanReset = true);
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)987, __t1, [__t1]() -> void { __t1->Reset(); }); }()));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1239), false));
    (this->_fieldRectangle = map->GetField_i_i(posX, posY));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition);
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, sprite, ::Microsoft::Xna::Framework::Vector2(-8.0f, -15.0f));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -7, -12, 14, 12, 8); (__t2->MoveCollision = ([&]() { auto __t3 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)988, __t3, [__t3](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t3->OnCollision(__a0); }); }())); (__t2->AbsorbPercentage = 0.85f); (__t2->CollisionTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(1048593)); (__t2->AvoidTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(130)); (__t2->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(this->_fieldRectangle)); (__t2->Bounciness = 0.25f); (__t2->Drag = 0.85f); (__t2->Gravity = -0.04f); return __t2; }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateIdle = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t4 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t4->Init = ([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)989, __t5, [__t5]() -> void { __t5->InitIdle(); }); }())); return __t4; }());
    stateIdle->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(1049), false);
            return;
        }), 250, 500)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateWalking = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t6 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t6->Init = ([&]() { auto __t7 = this; return ::System::Delegate<void()>::Method((intptr_t)990, __t7, [__t7]() -> void { __t7->InitWalking(); }); }())); return __t6; }());
    stateWalking->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(96), false);
            return;
        }), 750, 1000)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateFlying = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t9 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t8 = this; return ::System::Delegate<void()>::Method((intptr_t)991, __t8, [__t8]() -> void { __t8->UpdateFlying(); }); }())); (__t9->Init = ([&]() { auto __t10 = this; return ::System::Delegate<void()>::Method((intptr_t)992, __t10, [__t10]() -> void { __t10->InitFlying(); }); }())); return __t9; }());
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->States->Add(__S(96), stateIdle);
    this->_aiComponent->States->Add(__S(1049), stateWalking);
    this->_aiComponent->States->Add(__S(885), stateFlying);
    (this->_damageState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState* { auto __t11 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, this->_aiComponent, sprite, this->_lives, this->_dropIndex, true, true, 396); (__t11->OnBurn = ([&]() { auto __t12 = this; return ::System::Delegate<void()>::Method((intptr_t)993, __t12, [__t12]() -> void { __t12->OnBurn(); }); }())); return __t11; }()));
    this->_aiComponent->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((this->_damageSwitch = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerSwitch>())->__ctor(350))));
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiFallState>())->__ctor(this->_aiComponent, this->_body, ([&]() { auto __t13 = this; return ::System::Delegate<void()>::Method((intptr_t)994, __t13, [__t13]() -> void { __t13->OnHoleAbsorb(); }); }()), static_cast<::System::Delegate<void()>*>(nullptr), 600);
    (this->_direction = ::ProjectZ::Game1::RandomNumber->Next(0, 4));
    this->_animator->Play_s(::System::String::Concat(__S(1044), ::System::ToStr(this->_direction)));
    this->_aiComponent->ChangeState(((::ProjectZ::Game1::RandomNumber->Next(0, 2) == 0) ? __S(96) : __S(1049)), false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -3.0f, -8.0f, 0.0f, 6.0f, 6.0f, 4.0f, false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -7.0f, -15.0f, 0.0f, 14.0f, 15.0f, 8.0f, true);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* pushableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -7.0f, -13.0f, 0.0f, 14.0f, 13.0f, 4.0f, true);
    (this->_bodyDrawComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer));
    ([&]() { auto __t14 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t15 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageBox, ::ProjectZ::InGame::Things::HitType::Enemy, 2))); this->AddComponent(__t14, __t15); }());
    ([&]() { auto __t16 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t17 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* { auto __t19 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableBox, ([&]() { auto __t18 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)995, __t18, [__t18](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t18->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())); (__t19->BoomerangMultiplier = true); return __t19; }()))); this->AddComponent(__t16, __t17); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    ([&]() { auto __t20 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t21 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_pushComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(pushableBox, ([&]() { auto __t22 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)996, __t22, [__t22](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t22->OnPush(__a0, __a1); }); }())))); this->AddComponent(__t20, __t21); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent>())->__ctor_DrawTemplate_i_CPosition(([&]() { auto __t23 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)997, __t23, [__t23](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t23->Draw(__a0); }); }()), ::ProjectZ::InGame::Things::Values::LayerPlayer, this->EntityPosition)));
    ([&]() { auto __t24 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index; auto __t25 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent* { auto __t26 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent>())->__ctor(this->_body, sprite); (__t26->Height = ::System::Nullable<float>((float)(1.0f))); (__t26->Rotation = ::System::Nullable<float>((float)(0.1f))); (__t26->ShadowWidth = 10); (__t26->ShadowHeight = 5); return __t26; }())); this->AddComponent(__t24, __t25); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t27 = this; return ::System::Delegate<void()>::Method((intptr_t)998, __t27, [__t27]() -> void { __t27->Update(); }); }()))));
    ::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow* spriteShadow = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow>())->__ctor_Map_GameObject_i_s(map, static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(924));
    this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(spriteShadow));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyOctorokWinged::Update() -> void {
    if ((this->_shotCooldown > 0.0f))
    {
        (this->_shotCooldown -= ::ProjectZ::Game1::DeltaTime);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyOctorokWinged::Reset() -> void {
    this->_animator->Continue();
    (this->_damageField->IsActive = true);
    (this->_hitComponent->IsActive = true);
    (this->_pushComponent->IsActive = true);
    this->_aiComponent->ChangeState(__S(96), false);
    this->_aiComponent->ChangeState(__S(96), false);
    (this->_animator->SpeedMultiplier = 1.0f);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyOctorokWinged::OnBurn() -> void {
    this->_animator->Pause();
    (this->_damageField->IsActive = false);
    (this->_hitComponent->IsActive = false);
    (this->_pushComponent->IsActive = false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyOctorokWinged::InitIdle() -> void {
    this->_animator->Play_s(::System::String::Concat(__S(1132), ::System::ToStr(this->_direction)));
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2(0.0f, 0.0f));
    ::Microsoft::Xna::Framework::Vector2 playerDirection = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - this->EntityPosition->get_Position());
    if (((playerDirection).Length() < 80.0f))
    {
        if ((playerDirection != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
        {
            (playerDirection).Normalize();
        }
        int32_t direction = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::GetDirection(playerDirection, 3.926991f);
        if (((direction == this->_direction) && (this->_shotCooldown <= 0.0f)))
        {
            (this->_shotCooldown = 2000.0f);
            ::ProjectZ::InGame::GameObjects::Enemies::EnemyOctorokShot* shot = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Enemies::EnemyOctorokShot>())->__ctor(this->Map, (this->EntityPosition->get_X() + (this->_shotOffset->at(this->_direction)).X), (this->EntityPosition->get_Y() + (this->_shotOffset->at(this->_direction)).Y), (::ProjectZ::InGame::GameObjects::Base::AnimationHelper::DirectionOffset->at(this->_direction) * 2.0f), this->_direction);
            this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(shot));
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyOctorokWinged::InitWalking() -> void {
    (this->_direction = ::ProjectZ::Game1::RandomNumber->Next(0, 4));
    this->_animator->Play_s(::System::String::Concat(__S(1044), ::System::ToStr(this->_direction)));
    (this->_body->VelocityTarget = (::ProjectZ::InGame::GameObjects::Base::AnimationHelper::DirectionOffset->at(this->_direction) * this->_walkSpeed));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyOctorokWinged::InitFlying() -> void {
    ::Microsoft::Xna::Framework::Vector2 vecDirection = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - this->EntityPosition->get_Position());
    (vecDirection).Normalize();
    (this->_pushComponent->IsActive = false);
    (this->_body->VelocityTarget = vecDirection);
    ((this->_body->Velocity).Z = 1.25f);
    (this->_body->AvoidTypes = ::ProjectZ::InGame::Things::Values_CollisionTypes::NPCWall);
    (this->_body->FieldRectangle = ::ProjectZ::Base::RectangleF::Empty);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyOctorokWinged::UpdateFlying() -> void {
    (this->_flyCounter += ::ProjectZ::Game1::DeltaTime);
    ::Microsoft::Xna::Framework::Vector2 vecDirection = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - this->EntityPosition->get_Position());
    (this->_direction = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::GetDirection(vecDirection, 3.926991f));
    this->_animator->Play_s(::System::String::Concat(__S(1044), ::System::ToStr(this->_direction)));
    if ((this->_body->IsGrounded && ((this->_body->Velocity).Z <= 0.0f)))
    {
        (this->_pushComponent->IsActive = true);
        (this->_shotCooldown = 0.0f);
        (this->_flyCounter = 0.0f);
        this->_aiComponent->ChangeState(__S(96), false);
        this->_damageSwitch->Reset();
        (this->_body->AvoidTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(130));
        (this->_body->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(this->_fieldRectangle));
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyOctorokWinged::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    float baseX = (::ProjectZ::InGame::Things::GameSettings::PixelSnapping ? ::System::MathF::Round(this->EntityPosition->get_X()) : this->EntityPosition->get_X());
    float baseY = (::ProjectZ::InGame::Things::GameSettings::PixelSnapping ? ::System::MathF::Round(((this->EntityPosition->get_Y() - 8.0f) - this->EntityPosition->Z)) : ((this->EntityPosition->get_Y() - 8.0f) - this->EntityPosition->Z));
    spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprEnemies, ::Microsoft::Xna::Framework::Vector2(((baseX - static_cast<float>((this->_wingRectangle).Width)) - 5.0f), baseY), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(this->_wingRectangle)), ::Microsoft::Xna::Framework::Color::get_White(), 0.0f, ::Microsoft::Xna::Framework::Vector2(0.0f, 9.0f), ::Microsoft::Xna::Framework::Vector2::get_One(), (((static_cast<int32_t>(this->_flyCounter) % 132) < 66) ? static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(2) : static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0)), 0.0f);
    spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprEnemies, ::Microsoft::Xna::Framework::Vector2((baseX + 5.0f), baseY), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(this->_wingRectangle)), ::Microsoft::Xna::Framework::Color::get_White(), 0.0f, ::Microsoft::Xna::Framework::Vector2(0.0f, 9.0f), ::Microsoft::Xna::Framework::Vector2::get_One(), ((((static_cast<int32_t>(this->_flyCounter) % 132) < 66) ? static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(2) : static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0)) | static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(1)), 0.0f);
    this->_bodyDrawComponent->Draw->Invoke(spriteBatch);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyOctorokWinged::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    if ((type == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact))
    {
        (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3(((direction).X * 2.5f), ((direction).Y * 2.5f), (this->_body->Velocity).Z));
    }
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyOctorokWinged::OnCollision(::ProjectZ::InGame::Things::Values_BodyCollision direction) -> void {
    if (::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(1049)))
    {
        this->_aiComponent->ChangeState(__S(96), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyOctorokWinged::OnHoleAbsorb() -> void {
    (this->_animator->SpeedMultiplier = 3.0f);
    this->_animator->Play_s(::System::String::Concat(__S(1044), ::System::ToStr(this->_direction)));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyOctorokWinged::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if ((((hitType & ::ProjectZ::InGame::Things::HitType::SwordSpin) != static_cast<::ProjectZ::InGame::Things::HitType>(0)) || ((hitType & ::ProjectZ::InGame::Things::HitType::BowWow) != static_cast<::ProjectZ::InGame::Things::HitType>(0))))
    {
        return this->_damageState->OnHit(gameObject, direction, hitType, damage, pieceOfPower);
    }
    if ((((hitType & ::ProjectZ::InGame::Things::HitType::Sword) != static_cast<::ProjectZ::InGame::Things::HitType>(0)) && (!this->_body->IsGrounded)))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    int32_t playerDirection = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::GetDirection((::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - this->EntityPosition->get_Position()), 3.926991f);
    if ((((((((((this->_direction != ((playerDirection + 2) % 4)) && this->_damageSwitch->State) && (::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(1049)) || ::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(96)))) && (hitType != ::ProjectZ::InGame::Things::HitType::PegasusBootsSword)) && (hitType != ::ProjectZ::InGame::Things::HitType::Bow)) && (hitType != ::ProjectZ::InGame::Things::HitType::Hookshot)) && (hitType != ::ProjectZ::InGame::Things::HitType::MagicRod)) && (hitType != ::ProjectZ::InGame::Things::HitType::MagicPowder)) && (hitType != ::ProjectZ::InGame::Things::HitType::Boomerang)))
    {
        this->_aiComponent->ChangeState(__S(885), false);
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

// ---- EnemyVire.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyVire::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyVire* {
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::Vire;
    this->_dropIndex = 2;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1314));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyVire::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyVire* {
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::Vire;
    this->_dropIndex = 2;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->ResetPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-12, -64, 24, 64));
    (this->CanReset = true);
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1258, __t1, [__t1]() -> void { __t1->Reset(); }); }()));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1315), false));
    this->_animator->Play_s(__S(96));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition);
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animatorComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, sprite, ::Microsoft::Xna::Framework::Vector2::get_Zero());
    ::Microsoft::Xna::Framework::Rectangle fieldRectangle = map->GetField_i_i_i(posX, posY, 8);
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -8, -15, 16, 15, 8); (__t2->IgnoresZ = true); (__t2->IgnoreHoles = true); (__t2->Gravity = -0.125f); (__t2->DragAir = 0.975f); (__t2->Bounciness = 0.25f); (__t2->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(this->Map->GetField_i_i(posX, posY))); (__t2->FieldLocked = false); (__t2->CollisionTypes = ::ProjectZ::InGame::Things::Values_CollisionTypes::None); (__t2->AbsorbPercentage = 0.75f); return __t2; }()));
    (this->_roomRectangle = this->Map->GetField_i_i(posX, posY));
    (this->_roomCenter = ::Microsoft::Xna::Framework::Vector2(static_cast<float>(((fieldRectangle).get_Center()).X), static_cast<float>(((fieldRectangle).get_Center()).Y)));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateDebug = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateIdle = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t3 = this; return ::System::Delegate<void()>::Method((intptr_t)1259, __t3, [__t3]() -> void { __t3->UpdateIdle(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateFlying = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t5 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)1260, __t4, [__t4]() -> void { __t4->UpdateFlying(); }); }())); (__t5->Init = ([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)1261, __t6, [__t6]() -> void { __t6->InitFlying(); }); }())); return __t5; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateCircling = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t8 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t7 = this; return ::System::Delegate<void()>::Method((intptr_t)1262, __t7, [__t7]() -> void { __t7->UpdateCircling(); }); }())); (__t8->Init = ([&]() { auto __t9 = this; return ::System::Delegate<void()>::Method((intptr_t)1263, __t9, [__t9]() -> void { __t9->InitCircling(); }); }())); return __t8; }());
    stateCircling->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(2000, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t10 = this; return ::System::Delegate<void()>::Method((intptr_t)1264, __t10, [__t10]() -> void { __t10->RandomAttack(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* statePreAttack = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t11 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t11->Init = ([&]() { auto __t12 = this; return ::System::Delegate<void()>::Method((intptr_t)1265, __t12, [__t12]() -> void { __t12->InitPreAttack(); }); }())); return __t11; }());
    statePreAttack->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(100, static_cast<::System::Delegate<void(double)>*>(nullptr), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(236), false);
            return;
        }), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateAttack = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t14 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t13 = this; return ::System::Delegate<void()>::Method((intptr_t)1266, __t13, [__t13]() -> void { __t13->UpdateAttack(); }); }())); (__t14->Init = ([&]() { auto __t15 = this; return ::System::Delegate<void()>::Method((intptr_t)1267, __t15, [__t15]() -> void { __t15->InitAttack(); }); }())); return __t14; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* statePreDash = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t16 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t16->Init = ([&]() { auto __t17 = this; return ::System::Delegate<void()>::Method((intptr_t)1268, __t17, [__t17]() -> void { __t17->InitPreDash(); }); }())); return __t16; }());
    statePreDash->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(500, static_cast<::System::Delegate<void(double)>*>(nullptr), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(1316), false);
            return;
        }), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateDash = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t19 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t18 = this; return ::System::Delegate<void()>::Method((intptr_t)1269, __t18, [__t18]() -> void { __t18->UpdateDash(); }); }())); (__t19->Init = ([&]() { auto __t20 = this; return ::System::Delegate<void()>::Method((intptr_t)1270, __t20, [__t20]() -> void { __t20->InitDash(); }); }())); return __t19; }());
    stateDash->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(750, static_cast<::System::Delegate<void(double)>*>(nullptr), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(1317), false);
            return;
        }), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateRepelled = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t21 = this; return ::System::Delegate<void()>::Method((intptr_t)1271, __t21, [__t21]() -> void { __t21->UpdateRepelled(); }); }()));
    stateRepelled->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(750, static_cast<::System::Delegate<void(double)>*>(nullptr), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(1318), false);
            return;
        }), true)));
    this->_aiComponent->States->Add(__S(1319), stateDebug);
    this->_aiComponent->States->Add(__S(96), stateIdle);
    this->_aiComponent->States->Add(__S(885), stateFlying);
    this->_aiComponent->States->Add(__S(1318), stateCircling);
    this->_aiComponent->States->Add(__S(710), statePreAttack);
    this->_aiComponent->States->Add(__S(236), stateAttack);
    this->_aiComponent->States->Add(__S(1320), statePreDash);
    this->_aiComponent->States->Add(__S(1316), stateDash);
    this->_aiComponent->States->Add(__S(1317), stateRepelled);
    (this->_damageState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState* { auto __t22 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, this->_aiComponent, sprite, this->_lives, this->_dropIndex, true, true, 396); (__t22->OnBurn = ([&]() { auto __t23 = this; return ::System::Delegate<void()>::Method((intptr_t)1272, __t23, [__t23]() -> void { __t23->OnBurn(); }); }())); return __t22; }()));
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiFallState>())->__ctor(this->_aiComponent, this->_body, static_cast<::System::Delegate<void()>*>(nullptr), static_cast<::System::Delegate<void()>*>(nullptr), 600);
    ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDeepWaterState* { auto __t24 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDeepWaterState>())->__ctor(this->_body); (__t24->FallTime = 0); (__t24->OnDrown = ([&]() { auto __t25 = this; return ::System::Delegate<void()>::Method((intptr_t)1273, __t25, [__t25]() -> void { __t25->OnDrown(); }); }())); return __t24; }());
    this->_aiComponent->ChangeState(__S(96), false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -8.0f, -15.0f, 0.0f, 16.0f, 15.0f, 8.0f, true);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -10.0f, -15.0f, 0.0f, 20.0f, 15.0f, 8.0f, true);
    ([&]() { auto __t26 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t27 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageBox, ::ProjectZ::InGame::Things::HitType::Enemy, 2))); this->AddComponent(__t26, __t27); }());
    ([&]() { auto __t28 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t29 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* { auto __t31 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableBox, ([&]() { auto __t30 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)1274, __t30, [__t30](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t30->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())); (__t31->BoomerangMultiplier = true); return __t31; }()))); this->AddComponent(__t28, __t29); }());
    ([&]() { auto __t32 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t33 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_pushComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(damageBox, ([&]() { auto __t34 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)1275, __t34, [__t34](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t34->OnPush(__a0, __a1); }); }())))); this->AddComponent(__t32, __t33); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animatorComponent));
    ([&]() { auto __t35 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index; auto __t36 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent* { auto __t37 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer); (__t37->WaterOutline = false); return __t37; }())); this->AddComponent(__t35, __t36); }());
    ([&]() { auto __t38 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index; auto __t39 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent* { auto __t40 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent>())->__ctor(this->_body, sprite); (__t40->ShadowWidth = 10); (__t40->ShadowHeight = 5); return __t40; }())); this->AddComponent(__t38, __t39); }());
    (this->_batLeft = ([&]() -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyVireBat* { auto __t41 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Enemies::EnemyVireBat>())->__ctor(this->Map, this->EntityPosition->ToVector3(), ::Microsoft::Xna::Framework::Vector2(-0.75f, 0.0f)); __t41->set_IsActive(false); return __t41; }()));
    (this->_batRight = ([&]() -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyVireBat* { auto __t42 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Enemies::EnemyVireBat>())->__ctor(this->Map, this->EntityPosition->ToVector3(), ::Microsoft::Xna::Framework::Vector2(0.75f, 0.0f)); __t42->set_IsActive(false); return __t42; }()));
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_batLeft));
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_batRight));
    ::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow* spriteShadow = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow>())->__ctor_Map_GameObject_i_s(map, static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(924));
    this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(spriteShadow));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyVire::Reset() -> void {
    this->_animator->Continue();
    (this->_damageField->IsActive = true);
    (this->_hitComponent->IsActive = true);
    (this->_pushComponent->IsActive = true);
    (this->EntityPosition->Z = 0.0f);
    this->_animator->Play_s(__S(96));
    this->_aiComponent->ChangeState(__S(96), false);
    this->_aiComponent->ChangeState(__S(96), false);
    (this->_body->IgnoresZ = true);
    (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3::get_Zero());
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_damageState->CurrentLives = ::ProjectZ::InGame::GameObjects::EnemyLives::Vire);
    if (((static_cast<::System::Object*>(this->_batLeft) == static_cast<::System::Object*>(nullptr)) || this->_batLeft->IsDead))
    {
        (this->_batLeft = ([&]() -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyVireBat* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Enemies::EnemyVireBat>())->__ctor(this->Map, this->EntityPosition->ToVector3(), ::Microsoft::Xna::Framework::Vector2(-0.75f, 0.0f)); __t1->set_IsActive(false); return __t1; }()));
    }
    if (((static_cast<::System::Object*>(this->_batRight) == static_cast<::System::Object*>(nullptr)) || this->_batRight->IsDead))
    {
        (this->_batRight = ([&]() -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyVireBat* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Enemies::EnemyVireBat>())->__ctor(this->Map, this->EntityPosition->ToVector3(), ::Microsoft::Xna::Framework::Vector2(0.75f, 0.0f)); __t2->set_IsActive(false); return __t2; }()));
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyVire::OnDrown() -> void {
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_batLeft));
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_batRight));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyVire::OnBurn() -> void {
    (this->_body->IgnoresZ = false);
    this->_animator->Pause();
    (this->_damageField->IsActive = false);
    (this->_hitComponent->IsActive = false);
    (this->_pushComponent->IsActive = false);
    (this->_batLeft->IsDead = true);
    (this->_batRight->IsDead = true);
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_batLeft));
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_batRight));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyVire::UpdateIdle() -> void {
    ::Microsoft::Xna::Framework::Vector2 distVec = (this->EntityPosition->get_Position() - ::Microsoft::Xna::Framework::Vector2(::ProjectZ::InGame::Map::MapManager::ObjLink->get_PosX(), (::ProjectZ::InGame::Map::MapManager::ObjLink->get_PosY() + 16.0f)));
    if ((!(this->_roomRectangle).Contains(::ProjectZ::InGame::Map::MapManager::ObjLink->get_CenterPosition())))
    {
        return;
    }
    if (((distVec).Length() < 60.0f))
    {
        this->_aiComponent->ChangeState(__S(885), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyVire::RandomAttack() -> void {
    if ((!(this->_roomRectangle).Contains(::ProjectZ::InGame::Map::MapManager::ObjLink->get_CenterPosition())))
    {
        return;
    }
    if ((::ProjectZ::Game1::RandomNumber->Next(0, 3) == 0))
    {
        this->_aiComponent->ChangeState(__S(1320), false);
    }
    else
    {
        this->_aiComponent->ChangeState(__S(710), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyVire::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* originObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if (::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(96)))
    {
        this->_aiComponent->ChangeState(__S(885), false);
    }
    ::ProjectZ::InGame::Things::Values_HitCollision hitReturn = this->_damageState->OnHit(originObject, direction, hitType, damage, pieceOfPower);
    if ((this->_damageState->CurrentLives <= 0))
    {
        this->SpawnBats();
    }
    return hitReturn;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyVire::SpawnBats() -> void {
    ::Microsoft::Xna::Framework::Vector3 spawnPosition = ::Microsoft::Xna::Framework::Vector3(this->EntityPosition->get_X(), this->EntityPosition->get_Y(), this->EntityPosition->Z);
    ::ProjectZ::InGame::GameObjects::Effects::ObjAnimator* splashAnimator = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_i_i_s_s_b(this->Map, (static_cast<int32_t>((spawnPosition).X) - 8), ((static_cast<int32_t>((spawnPosition).Y) - static_cast<int32_t>((spawnPosition).Z)) - 16), 0, 0, ::ProjectZ::InGame::Things::Values::LayerTop, __S(688), __S(196), true);
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(splashAnimator));
    this->_batLeft->set_IsActive(([&]() { auto __v = true; this->_batLeft->set_IsVisible(__v); return __v; }()));
    this->_batLeft->EntityPosition->Set_Vector3(spawnPosition);
    this->_batRight->set_IsActive(([&]() { auto __v = true; this->_batRight->set_IsVisible(__v); return __v; }()));
    this->_batRight->EntityPosition->Set_Vector3(spawnPosition);
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyVire::UpdateRepelled() -> void {
    ::Microsoft::Xna::Framework::Vector2 playerDirection = (::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() - this->EntityPosition->Z)) - ::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position());
    if (((playerDirection != ::Microsoft::Xna::Framework::Vector2::get_Zero()) && ((playerDirection).Length() < 64.0f)))
    {
        (playerDirection).Normalize();
        ::Microsoft::Xna::Framework::Vector2 centerDirection = (this->_roomCenter - ::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() - this->EntityPosition->Z)));
        if ((centerDirection != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
        {
            (centerDirection).Normalize();
        }
        ::Microsoft::Xna::Framework::Vector2 moveDirection = (::Microsoft::Xna::Framework::Vector2((centerDirection).Y, (-(centerDirection).X)) * static_cast<float>(this->_circleDirection));
        (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::Lerp(this->_body->VelocityTarget, ((moveDirection * 2.0f) + (playerDirection * 1.5f)), (0.025f * ::ProjectZ::Game1::TimeMultiplier)));
    }
    else
    {
        (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::Lerp(this->_body->VelocityTarget, ::Microsoft::Xna::Framework::Vector2::get_Zero(), (0.05f * ::ProjectZ::Game1::TimeMultiplier)));
    }
    if (((this->EntityPosition->Z + (1.0f * ::ProjectZ::Game1::TimeMultiplier)) < 41.0f))
    {
        (this->EntityPosition->Z += (1.0f * ::ProjectZ::Game1::TimeMultiplier));
    }
    else
    {
        (this->EntityPosition->Z = 41.0f);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyVire::InitPreDash() -> void {
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    this->_animator->Play_s(__S(236));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyVire::InitDash() -> void {
    this->_animator->Play_s(__S(1086));
    ::Microsoft::Xna::Framework::Vector2 playerDirection = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - ::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() - 12.0f)));
    if ((playerDirection != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
    {
        (playerDirection).Normalize();
        (this->_body->VelocityTarget = (playerDirection * 2.0f));
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyVire::UpdateDash() -> void {
    if (((this->EntityPosition->Z - (1.0f * ::ProjectZ::Game1::TimeMultiplier)) > 12.0f))
    {
        (this->EntityPosition->Z -= (1.0f * ::ProjectZ::Game1::TimeMultiplier));
    }
    else
    {
        (this->EntityPosition->Z = 12.0f);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyVire::InitPreAttack() -> void {
    this->_animator->Play_s(__S(236));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyVire::InitAttack() -> void {
    ::Microsoft::Xna::Framework::Vector2 startPosition = ::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), ((this->EntityPosition->get_Y() - this->EntityPosition->Z) - 8.0f));
    ::Microsoft::Xna::Framework::Vector2 direction = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - startPosition);
    float radiant = ::System::MathF::Atan2((direction).Y, (direction).X);
    float dist = 0.125f;
    ::ProjectZ::InGame::GameObjects::Enemies::EnemyVireball* vireball0 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Enemies::EnemyVireball>())->__ctor(this->Map, startPosition, ::Microsoft::Xna::Framework::Vector2(::System::MathF::Cos((radiant - dist)), (::System::MathF::Sin((radiant - dist)) * 1.5f)));
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(vireball0));
    ::ProjectZ::InGame::GameObjects::Enemies::EnemyVireball* vireball1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Enemies::EnemyVireball>())->__ctor(this->Map, startPosition, ::Microsoft::Xna::Framework::Vector2(::System::MathF::Cos((radiant + dist)), (::System::MathF::Sin((radiant + dist)) * 1.5f)));
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(vireball1));
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(949), true, 1.0f, 0.0f, false, 0.0f);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyVire::UpdateAttack() -> void {
    if ((!this->_animator->IsPlaying))
    {
        this->_animator->Play_s(__S(1086));
        this->_aiComponent->ChangeState(__S(1318), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyVire::InitFlying() -> void {
    ::Microsoft::Xna::Framework::Vector2 playerDirection = (this->_roomCenter - ::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position());
    if ((playerDirection != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
    {
        (playerDirection).Normalize();
    }
    (this->_targetPosition = (this->_roomCenter + ::Microsoft::Xna::Framework::Vector2(((playerDirection).X * 80.0f), ((((playerDirection).Y * 60.0f) + 41.0f) + 16.0f))));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyVire::UpdateFlying() -> void {
    this->_animator->Play_s(__S(1086));
    bool reachedTarget = true;
    ::Microsoft::Xna::Framework::Vector2 distVec = (this->_targetPosition - this->EntityPosition->get_Position());
    if (((distVec).Length() > (0.5f * ::ProjectZ::Game1::TimeMultiplier)))
    {
        (distVec).Normalize();
        (this->_body->VelocityTarget = (distVec * 0.5f));
        (reachedTarget = false);
    }
    else
    {
        (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
        this->EntityPosition->Set_Vector2(this->_targetPosition);
    }
    if (((this->EntityPosition->Z + (0.5f * ::ProjectZ::Game1::TimeMultiplier)) < 41.0f))
    {
        (this->EntityPosition->Z += (0.5f * ::ProjectZ::Game1::TimeMultiplier));
        (reachedTarget = false);
    }
    else
    {
        (this->EntityPosition->Z = 41.0f);
    }
    if (reachedTarget)
    {
        this->_aiComponent->ChangeState(__S(1318), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyVire::InitCircling() -> void {
    (this->_circleDirection = ((::ProjectZ::Game1::RandomNumber->Next(0, 1) * 2) - 1));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyVire::UpdateCircling() -> void {
    ::Microsoft::Xna::Framework::Vector2 playerDirection = (::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() - this->EntityPosition->Z)) - ::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position());
    if (((playerDirection).Length() < 40.0f))
    {
        this->_aiComponent->ChangeState(__S(1317), false);
    }
    ::Microsoft::Xna::Framework::Vector2 centerDirection = (this->_roomCenter - ::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() - this->EntityPosition->Z)));
    if ((centerDirection != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
    {
        (centerDirection).Normalize();
    }
    ::Microsoft::Xna::Framework::Vector2 moveDirection = (::Microsoft::Xna::Framework::Vector2((centerDirection).Y, (-(centerDirection).X)) * static_cast<float>(this->_circleDirection));
    float angle = ::System::MathF::Atan2((centerDirection).Y, (centerDirection).X);
    float e = ::System::MathF::Sqrt(0.4375f);
    float distance = (60.0f / ::System::MathF::Sqrt((1.0f - ::System::MathF::Pow((e * ::System::MathF::Cos(angle)), 2.0f))));
    ::Microsoft::Xna::Framework::Vector2 circleVector = ((-centerDirection) * distance);
    ::Microsoft::Xna::Framework::Vector2 targetPosition = (this->_roomCenter + circleVector);
    ::Microsoft::Xna::Framework::Vector2 entityPosition = ::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() - this->EntityPosition->Z));
    ::Microsoft::Xna::Framework::Vector2 circleDirection = (targetPosition - entityPosition);
    if (((circleDirection).Length() > 16.0f))
    {
        (circleDirection).Normalize();
    }
    else
    {
        (circleDirection /= 16.0f);
    }
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::Lerp(this->_body->VelocityTarget, ((moveDirection * 0.5f) + circleDirection), (0.1f * ::ProjectZ::Game1::TimeMultiplier)));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyVire::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    if ((type == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact))
    {
        (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3(((direction).X * 2.5f), ((direction).Y * 2.5f), (this->_body->Velocity).Z));
    }
    return true;
}

// ---- ObjBowWowWater.cs
auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBowWowWater::__ctor_0() -> ::ProjectZ::InGame::GameObjects::NPCs::ObjBowWowWater* {
    this->::ProjectZ::InGame::GameObjects::NPCs::ObjBowWowWater::__ctor_s(__S(2560));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBowWowWater::__ctor_s(::System::String* spriteName) -> ::ProjectZ::InGame::GameObjects::NPCs::ObjBowWowWater* {
    this->_offset = ::Microsoft::Xna::Framework::Vector2(-3.0f, 11.0f);
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(spriteName);
    return this;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBowWowWater::__ctor_Map_f_f_ObjBowWow(::ProjectZ::InGame::Map::Map* map, float posX, float posY, ::ProjectZ::InGame::GameObjects::NPCs::ObjBowWow* host) -> ::ProjectZ::InGame::GameObjects::NPCs::ObjBowWowWater* {
    this->_offset = ::Microsoft::Xna::Framework::Vector2(-3.0f, 11.0f);
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f((posX + (this->_offset).X), (posY + (this->_offset).Y), 0.0f));
    (this->_host = host);
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(2561), false));
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2(-8.0f, -15.0f));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent>())->__ctor_DrawTemplate_i_CPosition(([&]() { auto __t1 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)2046, __t1, [__t1](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t1->Draw(__a0); }); }()), ::ProjectZ::InGame::Things::Values::LayerBottom, this->EntityPosition)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t2 = this; return ::System::Delegate<void()>::Method((intptr_t)2047, __t2, [__t2]() -> void { __t2->Update(); }); }()))));
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    this->_animator->Play_s(__S(226));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBowWowWater::Update() -> void {
    if (((static_cast<::System::Object*>(this->Map) == static_cast<::System::Object*>(nullptr)) || (static_cast<::System::Object*>(this->_host->Map) == static_cast<::System::Object*>(nullptr))))
    {
        this->Map->Objects->RemoveObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
        return;
    }
    (this->_drawCircle = ::System::Obj_HasFlag(::ProjectZ::InGame::GameObjects::Base::Systems::SystemBody::GetFieldState(this->_host->get_Body()), ::ProjectZ::InGame::Map::MapStates_FieldStates::DeepWater));
    if ((!this->_drawCircle))
    {
        return;
    }
    (this->_position = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(((this->_host->EntityPosition->get_Position()).X + (this->_offset).X), ((this->_host->EntityPosition->get_Position()).Y + (this->_offset).Y), 0.0f));
    this->EntityPosition->Set_Vector2(this->_position->get_Position());
    if ((this->_host->EntityPosition->Z <= 2.5f))
    {
        this->EnableAndSplash();
    }
    else
    {
        (this->_effectPlayed = false);
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBowWowWater::EnableAndSplash() -> void {
    if ((!this->_effectPlayed))
    {
        ::ProjectZ::InGame::GameObjects::Effects::ObjAnimator* splashAnimator = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_i_i_s_s_b(this->_host->get_Body()->Owner->Map, 0, 0, 0, 3, ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(702), __S(96), true);
        splashAnimator->EntityPosition->Set_Vector2(::Microsoft::Xna::Framework::Vector2(((this->_host->get_Body()->Position->get_X() + this->_host->get_Body()->get_OffsetX()) + (this->_host->get_Body()->get_Width() / 2.0f)), ((((this->_host->get_Body()->Position->get_Y() + this->_host->get_Body()->get_OffsetY()) + this->_host->get_Body()->get_Height()) - this->_host->get_Body()->Position->Z) - 3.0f)));
        ::ProjectZ::Game1::GameManager->MapManager->CurrentMap->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(splashAnimator));
        (this->_effectPlayed = true);
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBowWowWater::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    if (this->_drawCircle)
    {
        this->_sprite->Draw(spriteBatch);
    }
}

// ---- ObjFisherman.cs
auto ::ProjectZ::InGame::GameObjects::NPCs::ObjFisherman::__ctor_0() -> ::ProjectZ::InGame::GameObjects::NPCs::ObjFisherman* {
    this->_personId = __S(1428);
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(2179));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjFisherman::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::NPCs::ObjFisherman* {
    this->_personId = __S(1428);
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(::System::String::Concat(__S(2594), this->_personId), false));
    this->_animator->Play_s(__S(226));
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -16, 16, 16));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition);
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, sprite, ::Microsoft::Xna::Framework::Vector2(0.0f, 0.0f));
    ::ProjectZ::Game1::GameManager->SaveManager->SetString(__S(2597), __S(2598));
    (this->_body = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -8, -11, 15, 11, 8));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyCollisionComponent>())->__ctor(this->_body, static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(262145))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::InteractComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::InteractComponent>())->__ctor(this->_body->BodyBox, ([&]() { auto __t1 = this; return ::System::Delegate<bool()>::Method((intptr_t)2106, __t1, [__t1]() -> bool { return __t1->Interact(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t2 = this; return ::System::Delegate<void()>::Method((intptr_t)2107, __t2, [__t2]() -> void { __t2->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowCSpriteComponent>())->__ctor(sprite)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent>())->__ctor_KeyChangeTemplate(([&]() { auto __t3 = this; return ::System::Delegate<void()>::Method((intptr_t)2108, __t3, [__t3]() -> void { __t3->KeyChanged(); }); }()))));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjFisherman::Update() -> void {
    if ((this->_talkCount > 0.0f))
    {
        (this->_talkCount -= ::ProjectZ::Game1::DeltaTime);
    }
    else
    {
        this->_animator->Play_s(__S(226));
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjFisherman::Interact() -> bool {
    this->_animator->Play_s(__S(2599));
    (this->_talkCount = 250.0f);
    ::ProjectZ::Game1::GameManager->StartDialogPath(this->_personId);
    return true;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjFisherman::KeyChanged() -> void {
    ::ProjectZ::InGame::GameObjects::ObjLink* Link = ::ProjectZ::InGame::Map::MapManager::ObjLink;
    if ((this->_isTransitioning || !::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(__S(2597)), __S(2600))))
    {
        return;
    }
    (this->_isTransitioning = true);
    (Link->MapTransitionStart = ::System::Nullable<::Microsoft::Xna::Framework::Vector2>((::Microsoft::Xna::Framework::Vector2)(Link->get_Position())));
    (Link->MapTransitionEnd = ::System::Nullable<::Microsoft::Xna::Framework::Vector2>((::Microsoft::Xna::Framework::Vector2)(Link->get_Position())));
    (Link->TransitionOutWalking = false);
    ::System::cast<::ProjectZ::InGame::GameSystems::MapTransitionSystem>(::ProjectZ::Game1::GameManager->GameSystems->get_Item(::System::TypeOf<::ProjectZ::InGame::GameSystems::MapTransitionSystem>()))->AppendMapChange_s_s_b_b_Color_b(__S(2601), __S(2602), true, false, ::ProjectZ::InGame::Things::Values::MapTransitionColor, false);
}

// ---- ObjLetterBoy.cs
auto ::ProjectZ::InGame::GameObjects::NPCs::ObjLetterBoy::__ctor_0() -> ::ProjectZ::InGame::GameObjects::NPCs::ObjLetterBoy* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(2649));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjLetterBoy::__ctor_Map_i_i_s(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* dialogId) -> ::ProjectZ::InGame::GameObjects::NPCs::ObjLetterBoy* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-12, -24, 24, 40));
    (this->_dialogId = dialogId);
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(2650), false));
    this->_animator->Play_s(__S(96));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition);
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, sprite, ::Microsoft::Xna::Framework::Vector2::get_Zero());
    ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* body = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -8, -13, 16, 12, 8);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyCollisionComponent>())->__ctor(body, static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(278529))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::InteractComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::InteractComponent>())->__ctor((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, -7.0f, -10.0f, 14.0f, 24.0f, 8.0f), ([&]() { auto __t1 = this; return ::System::Delegate<bool()>::Method((intptr_t)2137, __t1, [__t1]() -> bool { return __t1->Interact(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t2 = this; return ::System::Delegate<void()>::Method((intptr_t)2138, __t2, [__t2]() -> void { __t2->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(body, sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent>())->__ctor(body, sprite)));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjLetterBoy::Update() -> void {
    ::ProjectZ::Base::RectangleF box = ::ProjectZ::Base::RectangleF((this->EntityPosition->get_X() - 14.0f), (this->EntityPosition->get_Y() - 8.0f), 28.0f, 16.0f);
    if ((::ProjectZ::InGame::Map::MapManager::ObjLink->get_BodyRectangle()).Intersects(box))
    {
        if ((!this->_look))
        {
            (this->_lookCounter = 250.0f);
            (this->_look = true);
            int32_t _direction = ((this->EntityPosition->get_X() < ::ProjectZ::InGame::Map::MapManager::ObjLink->get_PosX()) ? 1 : -1);
            this->_animator->Play_s(::System::String::Concat(__S(2460), ::System::ToStr(_direction)));
        }
    }
    else
    {
        if (this->_look)
        {
            if ((this->_lookCounter > 0.0f))
            {
                (this->_lookCounter -= ::ProjectZ::Game1::DeltaTime);
            }
            else
            {
                (this->_look = false);
                this->_animator->Play_s(__S(96));
            }
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjLetterBoy::Interact() -> bool {
    ::ProjectZ::Game1::GameManager->StartDialogPath(this->_dialogId);
    return true;
}

// ---- ObjMonkeyWorker.cs
auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMonkeyWorker::__ctor(::ProjectZ::InGame::Map::Map* map, ::Microsoft::Xna::Framework::Rectangle fieldRect, ::Microsoft::Xna::Framework::Vector2 startPosition, ::Microsoft::Xna::Framework::Vector2 workPosition, ::Microsoft::Xna::Framework::Vector2 endPosition) -> ::ProjectZ::InGame::GameObjects::NPCs::ObjMonkeyWorker* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->_monkeyPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(((startPosition).X + 8.0f), ((startPosition).Y + 16.0f), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -16, 16, 16));
    (this->_workPosition = workPosition);
    (this->_endPosition = endPosition);
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->_monkeyPosition, -6, -8, 12, 8, 8); (__t1->MaxJumpHeight = 4.0f); (__t1->DragAir = 0.99f); (__t1->CollisionTypes = ::ProjectZ::InGame::Things::Values_CollisionTypes::None); (__t1->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(fieldRect)); (__t1->FieldLocked = false); (__t1->Drag = 0.85f); (__t1->Gravity = -0.15f); (__t1->MoveCollision = ([&]() { auto __t2 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)2191, __t2, [__t2](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t2->OnCollision(__a0); }); }())); return __t1; }()));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(2726), false));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->_monkeyPosition));
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2(-8.0f, -16.0f));
    (this->_waitTimer = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerSwitch>())->__ctor(150));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateInit = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateInit->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(::ProjectZ::Game1::RandomNumber->Next(0, 1000), static_cast<::System::Delegate<void(double)>*>(nullptr), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(1016), false);
            return;
        }), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateCome = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t3 = this; return ::System::Delegate<void()>::Method((intptr_t)2192, __t3, [__t3]() -> void { __t3->UpdateCome(); }); }()));
    stateCome->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>(this->_waitTimer));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateWork = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)2193, __t4, [__t4]() -> void { __t4->UpdateWork(); }); }()));
    stateWork->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>(this->_waitTimer));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateLeave = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)2194, __t5, [__t5]() -> void { __t5->UpdateLeave(); }); }()));
    stateLeave->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>(this->_waitTimer));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateFade = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateFade->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(150, ([&]() { auto __t6 = this; return ::System::Delegate<void(double)>::Method((intptr_t)2195, __t6, [__t6](double __a0) -> void { __t6->TickFade(__a0); }); }()), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->TickFade(0.0);
            return;
        }), true)));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->States->Add(__S(755), stateInit);
    this->_aiComponent->States->Add(__S(1016), stateCome);
    this->_aiComponent->States->Add(__S(2731), stateWork);
    this->_aiComponent->States->Add(__S(733), stateLeave);
    this->_aiComponent->States->Add(__S(1174), stateFade);
    this->_aiComponent->ChangeState(__S(755), false);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, this->_sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent>())->__ctor(this->_body, this->_sprite)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t7 = this; return ::System::Delegate<void()>::Method((intptr_t)2196, __t7, [__t7]() -> void { __t7->UpdateSpriteShadow(); }); }()))));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMonkeyWorker::OnCollision(::ProjectZ::InGame::Things::Values_BodyCollision moveCollision) -> void {
    if (::System::Obj_HasFlag(moveCollision, ::ProjectZ::InGame::Things::Values_BodyCollision::Floor))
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
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMonkeyWorker::UpdateSpriteShadow() -> void {
    if ((static_cast<::System::Object*>(this->_spriteShadow) == static_cast<::System::Object*>(nullptr)))
    {
        (this->_spriteShadow = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow>())->__ctor_Map_f_f_i_s(this->Map, ((this->_monkeyPosition->get_Position()).X - 8.0f), ((this->_monkeyPosition->get_Position()).Y - 14.0f), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(924)));
    }
    this->_spriteShadow->UpdateVisibility((!::ProjectZ::InGame::Things::GameSettings::EnableShadows));
    if (((!::ProjectZ::InGame::Things::GameSettings::EnableShadows) && (static_cast<::System::Object*>(this->_spriteShadow) != static_cast<::System::Object*>(nullptr))))
    {
        this->_spriteShadow->EntityPosition->Set_CPosition((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(((this->_monkeyPosition->get_Position()).X - 8.0f), ((this->_monkeyPosition->get_Position()).Y - 14.0f), 0.0f));
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMonkeyWorker::UpdateCome() -> void {
    if (((!this->_body->IsGrounded) || (!this->_waitTimer->State)))
    {
        return;
    }
    ::Microsoft::Xna::Framework::Vector2 direction = (this->_workPosition - this->_monkeyPosition->get_Position());
    float distance = (direction).Length();
    if ((distance > 16.0f))
    {
        (direction).Normalize();
        float strength = (static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(150, 200)) / 100.0f);
        if ((distance < 64.0f))
        {
            (strength -= 0.5f);
        }
        (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3(((direction).X * strength), ((direction).Y * strength), 1.75f));
        (this->_direction = (((direction).X < 0.0f) ? 0 : 1));
        this->_animator->Play_s(::System::String::Concat(__S(2492), ::System::ToStr(this->_direction)));
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1115), false, 1.0f, 0.0f, false, 0.0f);
    }
    else
    {
        this->_aiComponent->ChangeState(__S(2731), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMonkeyWorker::UpdateWork() -> void {
    if (((!this->_body->IsGrounded) || (!this->_waitTimer->State)))
    {
        return;
    }
    ::Microsoft::Xna::Framework::Vector2 direction = (this->_workPosition - this->_monkeyPosition->get_Position());
    (direction).Normalize();
    float strength = (static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(20, 40)) / 100.0f);
    (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3(((direction).X * strength), ((direction).Y * strength), 1.25f));
    (this->_direction = (((direction).X < 0.0f) ? 0 : 1));
    this->_animator->Play_s(::System::String::Concat(__S(2492), ::System::ToStr(this->_direction)));
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMonkeyWorker::ToLeave() -> void {
    this->_aiComponent->ChangeState(__S(733), false);
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMonkeyWorker::UpdateLeave() -> void {
    if (((!this->_body->IsGrounded) || (!this->_waitTimer->State)))
    {
        return;
    }
    ::Microsoft::Xna::Framework::Vector2 direction = (this->_endPosition - this->_monkeyPosition->get_Position());
    float distance = (direction).Length();
    (direction).Normalize();
    float strength = (static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(150, 200)) / 100.0f);
    (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3(((direction).X * strength), ((direction).Y * strength), 1.75f));
    (this->_direction = (((direction).X < 0.0f) ? 0 : 1));
    this->_animator->Play_s(::System::String::Concat(__S(2492), ::System::ToStr(this->_direction)));
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1115), false, 1.0f, 0.0f, false, 0.0f);
    if ((distance < 48.0f))
    {
        this->_aiComponent->ChangeState(__S(1174), false);
        this->_spriteShadow->Destroy();
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMonkeyWorker::TickFade(double time_) -> void {
    (this->_sprite->Color = (::Microsoft::Xna::Framework::Color::get_White() * static_cast<float>((time_ / 150.0))));
    if ((time_ <= 0.0))
    {
        this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    }
}

// ---- ObjArrow.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjArrow::__ctor(::ProjectZ::InGame::Map::Map* map, ::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition* linkPos, ::Microsoft::Xna::Framework::Vector2 offsetpos, int32_t direction) -> ::ProjectZ::InGame::GameObjects::Things::ObjArrow* {
    this->_despawnPercentage = 1.0f;
    this->_bombOffset = ::System::Array<::Microsoft::Xna::Framework::Vector2>::Of({::Microsoft::Xna::Framework::Vector2(-4.0f, 0.0f), ::Microsoft::Xna::Framework::Vector2(0.0f, -4.0f), ::Microsoft::Xna::Framework::Vector2(4.0f, 0.0f), ::Microsoft::Xna::Framework::Vector2(0.0f, 6.0f)});
    this->_bombOffset2D = ::System::Array<::Microsoft::Xna::Framework::Vector2>::Of({::Microsoft::Xna::Framework::Vector2(-4.0f, 4.0f), ::Microsoft::Xna::Framework::Vector2(0.0f, 0.0f), ::Microsoft::Xna::Framework::Vector2(4.0f, 4.0f), ::Microsoft::Xna::Framework::Vector2(0.0f, 10.0f)});
    this->_hitType = ::ProjectZ::InGame::Things::HitType::Bow;
    this->_collisionBoxSize = ::System::Array<::Microsoft::Xna::Framework::Point>::Of({::Microsoft::Xna::Framework::Point(2, 2), ::Microsoft::Xna::Framework::Point(2, 2), ::Microsoft::Xna::Framework::Point(2, 2), ::Microsoft::Xna::Framework::Point(2, 2)});
    this->arrows_damage = 1;
    this->arrows_distance = 112;
    this->arrows_speed = 3.0f;
    this->arrows_cast2d = false;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->CanReset = true);
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1423, __t1, [__t1]() -> void { __t1->Reset(); }); }()));
    ::System::String* modFile = ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::get_PathLAHDMods(), __S(1423));
    ::ProjectZ::InGame::Things::ModFile::Parse(modFile, static_cast<::System::Object*>(this));
    ::Microsoft::Xna::Framework::Vector3 spawnPosition = ::Microsoft::Xna::Framework::Vector3((linkPos->get_X() + (offsetpos).X), ((linkPos->get_Y() + (offsetpos).Y) + static_cast<float>((this->Map->Is2dMap ? -4 : 0))), (linkPos->Z + static_cast<float>((this->Map->Is2dMap ? 0 : 4))));
    if (this->arrows_cast2d)
    {
        (spawnPosition = ::Microsoft::Xna::Framework::Vector3((linkPos->get_X() + (offsetpos).X), (((linkPos->get_Y() + (offsetpos).Y) + static_cast<float>((this->Map->Is2dMap ? -4 : 0))) - (linkPos->Z + static_cast<float>((this->Map->Is2dMap ? 0 : 4)))), 0.0f));
    }
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f((spawnPosition).X, (spawnPosition).Y, (spawnPosition).Z));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -12, 16, 16));
    (this->_startPosition = ::Microsoft::Xna::Framework::Vector2((spawnPosition).X, (spawnPosition).Y));
    (this->_dir = direction);
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1285), false));
    this->_animator->Play_s(::System::Prim<int32_t>::ToString(direction));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, ((-(this->_collisionBoxSize->at(direction)).X) / 2), ((-(this->_collisionBoxSize->at(direction)).Y) / 2), (this->_collisionBoxSize->at(direction)).X, (this->_collisionBoxSize->at(direction)).Y, 8); (__t2->CollisionTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(5242881)); (__t2->CollisionTypesIgnore = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(16908288)); (__t2->MoveCollision = ([&]() { auto __t3 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)1424, __t3, [__t3](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t3->OnCollision(__a0); }); }())); (__t2->VelocityTarget = (::ProjectZ::InGame::GameObjects::Base::AnimationHelper::DirectionOffset->at(direction) * (::ProjectZ::Game1::GameManager->PieceOfPowerIsActive ? (this->arrows_speed + 1.0f) : this->arrows_speed))); (__t2->Bounciness = 0.35f); (__t2->Drag = 0.75f); (__t2->DragAir = 0.95f); (__t2->Gravity = -0.025f); (__t2->IgnoreHeight = true); (__t2->IgnoresZ = true); (__t2->IgnoreInsideCollision = false); (__t2->IgnoreHoles = true); (__t2->Level = ::ProjectZ::InGame::Map::MapStates::GetLevel(::ProjectZ::InGame::Map::MapManager::ObjLink->get_Body()->CurrentFieldState)); return __t2; }()));
    (this->_damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, static_cast<float>((((-(this->_collisionBoxSize->at(direction)).X) / 2) - 1)), static_cast<float>(((-(this->_collisionBoxSize->at(direction)).Y) - 1)), 0.0f, static_cast<float>(((this->_collisionBoxSize->at(direction)).X + 2)), static_cast<float>(((this->_collisionBoxSize->at(direction)).Y + 2)), 8.0f, true));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateIdle = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)1425, __t4, [__t4]() -> void { __t4->UpdateIdle(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateDespawn = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t5 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t5->Init = ([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)1426, __t6, [__t6]() -> void { __t6->InitDespawn(); }); }())); return __t5; }());
    stateDespawn->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(375, ([&]() { auto __t7 = this; return ::System::Delegate<void(double)>::Method((intptr_t)1427, __t7, [__t7](double __a0) -> void { __t7->TickDespawn(__a0); }); }()), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->TickDespawn(0.0);
            return;
        }), true)));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->States->Add(__S(96), stateIdle);
    this->_aiComponent->States->Add(__S(758), stateDespawn);
    this->_aiComponent->ChangeState(__S(96), false);
    (this->_drawComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, this->_sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent>())->__ctor_DrawTemplate_i_CPosition(([&]() { auto __t8 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)1428, __t8, [__t8](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t8->Draw(__a0); }); }()), ::ProjectZ::InGame::Things::Values::LayerPlayer, this->EntityPosition)));
    ([&]() { auto __t9 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index; auto __t10 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_shadowBody = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::ShadowBodyDrawComponent>())->__ctor(this->EntityPosition))); this->AddComponent(__t9, __t10); }());
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjArrow::Reset() -> void {
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjArrow::UpdateIdle() -> void {
    if (((!::ProjectZ::InGame::Map::Camera::get_ClassicMode()) && (!(::ProjectZ::InGame::Map::MapManager::Camera->GetGameView()).Contains(this->EntityPosition->get_Position()))))
    {
        this->OnCollision(::ProjectZ::InGame::Things::Values_BodyCollision::None);
        return;
    }
    if ((::ProjectZ::InGame::Map::Camera::get_ClassicMode() && (!(::ProjectZ::InGame::Map::MapManager::ObjLink->CurrentField).Contains(this->EntityPosition->get_Position()))))
    {
        this->OnCollision(::ProjectZ::InGame::Things::Values_BodyCollision::None);
        return;
    }
    ::Microsoft::Xna::Framework::Vector2 distance = (this->_startPosition - this->EntityPosition->get_Position());
    if (((::System::Math::Abs((distance).X) > static_cast<float>(this->arrows_distance)) || (::System::Math::Abs((distance).Y) > static_cast<float>(this->arrows_distance))))
    {
        (this->_isFalling = true);
        (this->_body->IgnoresZ = false);
        this->ExplodeBomb();
    }
    this->DealDamage();
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjArrow::ExplodeBomb() -> void {
    if ((!this->_bombMode))
    {
        return;
    }
    (this->_bombMode = false);
    this->_objBomb->Explode();
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjArrow::InitDespawn() -> void {
    (this->_body->Gravity = -0.1f);
    (this->_body->IgnoresZ = false);
    if ((!this->_isFalling))
    {
        (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3(((-(this->_body->VelocityTarget).X) * 0.35f), ((-(this->_body->VelocityTarget).Y) * 0.35f), 1.0f));
    }
    else
    {
        (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3(((this->_body->VelocityTarget).X * 0.35f), ((this->_body->VelocityTarget).Y * 0.35f), 1.0f));
    }
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    this->_animator->Play_s(((this->_dir == 2) ? __S(1424) : __S(908)));
    this->_animator->SetFrame(((this->_dir + 1) % 4));
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(238), true, 1.0f, 0.0f, false, 0.0f);
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjArrow::TickDespawn(double time_) -> void {
    if ((this->_animator->get_CurrentFrameIndex() == ((this->_dir + 2) % 4)))
    {
        this->_animator->Pause();
    }
    (this->_despawnPercentage = static_cast<float>((time_ / 75.0)));
    if ((this->_despawnPercentage > 1.0f))
    {
        (this->_despawnPercentage = 1.0f);
    }
    (this->_sprite->Color = (::Microsoft::Xna::Framework::Color::get_White() * this->_despawnPercentage));
    (this->_shadowBody->Transparency = this->_despawnPercentage);
    if ((time_ <= 0.0))
    {
        this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjArrow::OnCollision(::ProjectZ::InGame::Things::Values_BodyCollision collision) -> void {
    if (::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(758)))
    {
        return;
    }
    this->_aiComponent->ChangeState(__S(758), false);
    this->DealDamage();
    this->ExplodeBomb();
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjArrow::DealDamage() -> void {
    if (this->_bombMode)
    {
        (this->_hitType = ::ProjectZ::InGame::Things::HitType::BombArrow);
    }
    ::ProjectZ::InGame::Things::Values_HitCollision collision = this->Map->Objects->Hit_GameObject_Vector2_Box_HitType_i_b_b(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->EntityPosition->get_Position(), this->_damageBox->Box, this->_hitType, this->arrows_damage, false, false);
    if (((collision & static_cast<::ProjectZ::InGame::Things::Values_HitCollision>(3)) != static_cast<::ProjectZ::InGame::Things::Values_HitCollision>(0)))
    {
        this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
        this->ExplodeBomb();
    }
    if (((collision & ::ProjectZ::InGame::Things::Values_HitCollision::Repelling) != static_cast<::ProjectZ::InGame::Things::Values_HitCollision>(0)))
    {
        this->_aiComponent->ChangeState(__S(758), false);
        this->ExplodeBomb();
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjArrow::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    this->_drawComponent->Draw->Invoke(spriteBatch);
    if ((static_cast<::System::Object*>(this->_objBomb) != static_cast<::System::Object*>(nullptr)))
    {
        this->_objBomb->Draw(spriteBatch);
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjArrow::InitBombMode(::ProjectZ::InGame::GameObjects::Things::ObjBomb* bomb) -> void {
    auto __c_bomb = ::System::gc_new<::System::Cell<::ProjectZ::InGame::GameObjects::Things::ObjBomb*>>(bomb);
    (this->_bombMode = true);
    (this->_objBomb = __c_bomb->v);
    (this->_body->CollisionTypesIgnore = ::ProjectZ::InGame::Things::Values_CollisionTypes::None);
    auto bombOffset = ::System::gc_new<::System::Cell<::Microsoft::Xna::Framework::Vector2>>(this->_bombOffset->at(this->_dir));
    if (this->arrows_cast2d)
    {
        (bombOffset->v = this->_bombOffset2D->at(this->_dir));
    }
    this->EntityPosition->AddPositionListener(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjBomb>(), ::System::Delegate<void(::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition*)>::New({__c_bomb, bombOffset}, [=](::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition* position) -> void
        {
            __c_bomb->v->EntityPosition->Set_Vector2((position->get_Position() + bombOffset->v));
            return;
        }));
}

// ---- ObjCompassSound.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjCompassSound::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Things::ObjCompassSound* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1495));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjCompassSound::__ctor_Map_i_i_s(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* key) -> ::ProjectZ::InGame::GameObjects::Things::ObjCompassSound* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->_roomRectangle = map->GetField_i_i(posX, posY));
    ::Microsoft::Xna::Framework::Point center = (this->_roomRectangle).get_Center();
    (this->_position = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((center).X), static_cast<float>((center).Y)));
    (this->_key = key);
    if ((::System::String::IsNullOrEmpty(key) || ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s_s(this->_key, __S(7)), __S(73))))
    {
        (this->IsDead = true);
        return this;
    }
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1501, __t1, [__t1]() -> void { __t1->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent>())->__ctor_KeyChangeTemplate(([&]() { auto __t2 = this; return ::System::Delegate<void()>::Method((intptr_t)1502, __t2, [__t2]() -> void { __t2->KeyChanged(); }); }()))));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjCompassSound::Update() -> void {
    if ((!this->_isTriggered))
    {
        if ((this->_roomRectangle).Contains(::ProjectZ::InGame::Map::MapManager::ObjLink->get_CenterPosition()))
        {
            (this->_isTriggered = true);
            bool hasCompass = (static_cast<::System::Object*>(::ProjectZ::Game1::GameManager->GetItem(__S(99))) != static_cast<::System::Object*>(nullptr));
            if (hasCompass)
            {
                ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1496), true, 1.0f, 0.0f, false, 0.0f);
            }
        }
    }
    else
    {
        if (::ProjectZ::InGame::Map::Camera::get_ClassicMode())
        {
            if (::ProjectZ::InGame::Map::MapManager::ObjLink->FieldTransition(this->_roomRectangle))
            {
                (this->_isTriggered = false);
            }
        }
        else
        {
            ::Microsoft::Xna::Framework::Vector2 distance = (this->_position - ::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position());
            if (((::System::MathF::Abs((distance).X) > (static_cast<float>(::ProjectZ::InGame::Things::Values::FieldWidth) * 0.8f)) || (::System::MathF::Abs((distance).Y) > 102.4f)))
            {
                (this->_isTriggered = false);
            }
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjCompassSound::KeyChanged() -> void {
    ::System::String* keyState = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s_s(this->_key, __S(7));
    if (::System::String::op_Equality(keyState, __S(73)))
    {
        this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    }
}

// ---- ObjFence.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjFence::__ctor(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, int32_t placement) -> ::ProjectZ::InGame::GameObjects::Things::ObjFence* {
    this->_positionList = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition*>>();
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->_sprite = ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(1512)));
    (this->EditorIconSource = ::Microsoft::Xna::Framework::Rectangle(0, 0, 16, 16));
    {
        int32_t i = 0;
        for (; (i < 4); (i++))
        {
            if (((placement & 8) > 1))
            {
                int32_t fX = ((posX + 4) + ((i % 2) * 8));
                int32_t fY = ((posY + 5) + ((i / 2) * 8));
                ::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition* position = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(fX), static_cast<float>(fY), 0.0f);
                this->_positionList->Add(position);
                ::ProjectZ::InGame::GameObjects::Things::ObjSprite* fencePart = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSprite>())->__ctor_Map_i_i_s_Vector2_i_s_Rectangle_CollisionTypes(this->Map, static_cast<int32_t>(position->get_X()), static_cast<int32_t>(position->get_Y()), __S(1512), ::Microsoft::Xna::Framework::Vector2::get_Zero(), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(1513), ::Microsoft::Xna::Framework::Rectangle(-3, -5, 6, 6), ::ProjectZ::InGame::Things::Values_CollisionTypes::Normal);
                map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(fencePart));
            }
            (placement <<= 1);
        }
    }
    (this->IsDead = true);
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjFence::DrawEditor(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch, ::Microsoft::Xna::Framework::Vector2 drawPosition) -> void {
    for (::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition* position : ::System::iter(*(this->_positionList)))
    {
        spriteBatch->Draw(this->_sprite->Texture, ::Microsoft::Xna::Framework::Vector2(((position->get_X() + (drawPosition).X) - (this->_sprite->Origin).X), ((position->get_Y() + (drawPosition).Y) - (this->_sprite->Origin).Y)), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(this->_sprite->ScaledRectangle)), ::Microsoft::Xna::Framework::Color::get_White(), 0.0f, ::Microsoft::Xna::Framework::Vector2::get_Zero(), this->_sprite->Scale, static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0), 0.0f);
    }
}

// ---- ObjFinalStairs.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjFinalStairs::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Things::ObjFinalStairs* {
    this->_spawnTime = 133.33334f;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1529));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjFinalStairs::__ctor_Map_i_i_s(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* spawnKey) -> ::ProjectZ::InGame::GameObjects::Things::ObjFinalStairs* {
    this->_spawnTime = 133.33334f;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(0, 0, 16, 16));
    (this->_spawnKey = spawnKey);
    (this->_collisionBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_f_f_f_f_f_f(static_cast<float>((posX + 7)), static_cast<float>((posY + 5)), 0.0f, 2.0f, 2.0f, 2.0f));
    if ((!::System::String::IsNullOrEmpty(this->_spawnKey)))
    {
        this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent>())->__ctor_KeyChangeTemplate(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1527, __t1, [__t1]() -> void { __t1->OnKeyChange(); }); }()))));
    }
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t2 = this; return ::System::Delegate<void()>::Method((intptr_t)1528, __t2, [__t2]() -> void { __t2->Update(); }); }()))));
    ([&]() { auto __t3 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index; auto __t4 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_drawComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::DrawSpriteComponent* { auto __t5 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawSpriteComponent>())->__ctor_s_CPosition_i(__S(1529), this->EntityPosition, ::ProjectZ::InGame::Things::Values::LayerBottom); (__t5->IsActive = false); return __t5; }()))); this->AddComponent(__t3, __t4); }());
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjFinalStairs::OnKeyChange() -> void {
    if (((!this->_spawned) && ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(this->_spawnKey), __S(73))))
    {
        (this->_spawned = true);
        (this->_drawComponent->IsActive = true);
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1080), true, 1.0f, 0.0f, false, 0.0f);
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjFinalStairs::Update() -> void {
    if ((!this->_spawned))
    {
        return;
    }
    if ((this->_collided && (this->_spawnIndex < 2)))
    {
        (this->_spawnCounter += ::ProjectZ::Game1::DeltaTime);
        if ((this->_spawnCounter > this->_spawnTime))
        {
            (this->_spawnCounter -= this->_spawnTime);
            (this->_spawnIndex++);
            ::ProjectZ::InGame::GameObjects::Things::ObjSprite* objSprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSprite>())->__ctor_Map_i_i_s_Vector2_i_s(this->Map, static_cast<int32_t>(this->EntityPosition->get_X()), (static_cast<int32_t>(this->EntityPosition->get_Y()) - (this->_spawnIndex * 16)), __S(1529), ::Microsoft::Xna::Framework::Vector2::get_Zero(), ::ProjectZ::InGame::Things::Values::LayerBottom, static_cast<::System::String*>(nullptr));
            this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(objSprite));
        }
    }
    if (((!this->_collided) && (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Body()->BodyBox->Box).Contains_Box(this->_collisionBox->Box)))
    {
        (this->_collided = true);
        (::ProjectZ::InGame::Map::MapManager::ObjLink->CarryShield = false);
        ::ProjectZ::Game1::GameManager->StartDialogPath(__S(1529));
        ::ProjectZ::InGame::Map::MapManager::ObjLink->Animation->Play_s(__S(1530));
        ::ProjectZ::InGame::Map::MapManager::ObjLink->SetPosition(::Microsoft::Xna::Framework::Vector2((this->EntityPosition->get_X() + 8.0f), (this->EntityPosition->get_Y() + 12.0f)));
    }
}

// ---- ObjItemTester.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjItemTester::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Things::ObjItemTester* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1557));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjItemTester::__ctor_Map_i_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, int32_t width) -> ::ProjectZ::InGame::GameObjects::Things::ObjItemTester* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->IsDead = true);
    int32_t index_ = 0;
    for (::System::Collections::Generic::KeyValuePair<::System::String*, ::ProjectZ::InGame::Things::GameItem*> items : ::System::iter(*(::ProjectZ::Game1::GameManager->ItemManager->get_Items())))
    {
        int32_t objPosX = (posX + ((index_ % width) * 32));
        int32_t objPosY = (posY + ((index_ / width) * 32));
        ::ProjectZ::InGame::GameObjects::Things::ObjItem* objItem = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjItem>())->__ctor_Map_i_i_s_s_s_s_b(map, objPosX, objPosY, __S(0), __S(0), (items).get_Key(), __S(0), false);
        this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(objItem));
        (index_++);
    }
    return this;
}

// ---- ObjKeySetter.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjKeySetter::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Things::ObjKeySetter* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1570));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjKeySetter::__ctor_Map_i_i_s_s(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* key, ::System::String* value) -> ::ProjectZ::InGame::GameObjects::Things::ObjKeySetter* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    if ((!::System::String::IsNullOrEmpty(key)))
    {
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(key, value);
        this->Map->Objects->TriggerKeyChange();
    }
    (this->IsDead = true);
    return this;
}

// ---- ObjLamp.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjLamp::__ctor(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* animationName, int32_t rotation, bool hasCollision, bool powderLamp, ::System::String* lampKey, bool emitslight) -> ::ProjectZ::InGame::GameObjects::Things::ObjLamp* {
    this->_lampState = 1.0f;
    this->_lampKeyState = true;
    this->_emitsLight = true;
    this->powder_time = 9000;
    this->light_source = true;
    this->light_red = 255;
    this->light_grn = 200;
    this->light_blu = 200;
    this->light_bright = 1.0f;
    this->light_size = 160;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    ::System::String* modFile = ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::get_PathLAHDMods(), __S(1573));
    ::ProjectZ::InGame::Things::ModFile::Parse(modFile, static_cast<::System::Object*>(this));
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>((posY + 8)), 0.0f));
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Lamp);
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle((8 - (this->light_size / 2)), (-8 - (this->light_size / 2)), this->light_size, this->light_size));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(animationName, false));
    if ((static_cast<::System::Object*>(this->_animator) == static_cast<::System::Object*>(nullptr)))
    {
        (this->IsDead = true);
        return this;
    }
    this->_animator->Play_s(__S(96));
    (this->SprEditorImage = this->_animator->SprTexture);
    (this->EditorIconSource = this->_animator->get_CurrentFrame()->SourceRectangle);
    for (::ProjectZ::InGame::GameObjects::Base::Frame* frame : ::System::iter(*(this->_animator->get_CurrentAnimation()->Frames)))
    {
        (this->_animationLength += frame->get_FrameTime());
    }
    (this->EditorIconSource = this->_animator->get_CurrentFrame()->SourceRectangle);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition); (__t1->Rotation = (1.5707964f * static_cast<float>(rotation))); (__t1->Center = ::Microsoft::Xna::Framework::Vector2(8.0f, 8.0f)); return __t1; }());
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, sprite, ::Microsoft::Xna::Framework::Vector2(8.0f, 0.0f));
    if (hasCollision)
    {
        ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* collisionBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_f_f_f_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f, 16.0f, 16.0f, 16.0f);
        this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BoxCollisionComponent>())->__ctor(collisionBox, static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(131073))));
        ([&]() { auto __t2 = ::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent::Index; auto __t3 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent* { auto __t4 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent>())->__ctor((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CRectangle>())->__ctor_CPosition_Rectangle_b(this->EntityPosition, ::Microsoft::Xna::Framework::Rectangle(1, -7, 14, 15), false), static_cast<::System::Delegate<::Microsoft::Xna::Framework::Vector3()>*>(nullptr), static_cast<::System::Delegate<bool(::Microsoft::Xna::Framework::Vector3)>*>(nullptr), static_cast<::System::Delegate<void(::Microsoft::Xna::Framework::Vector2)>*>(nullptr)); (__t4->IsCollision = true); return __t4; }())); this->AddComponent(__t2, __t3); }());
    }
    (this->_emitsLight = emitslight);
    (this->_powderLamp = powderLamp);
    if (this->_powderLamp)
    {
        ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* collisionBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_f_f_f_f_f_f(static_cast<float>((posX + 1)), static_cast<float>((posY + 2)), 0.0f, 14.0f, 14.0f, 16.0f);
        this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(collisionBox, ([&]() { auto __t5 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)1566, __t5, [__t5](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t5->OnHit(__a0, __a1, __a2, __a3, __a4); }); }()))));
        if ((!::System::String::IsNullOrEmpty(lampKey)))
        {
            (this->_lampKey = lampKey);
            ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_lampKey, __S(7));
        }
    }
    else
    {
        if ((!::System::String::IsNullOrEmpty(lampKey)))
        {
            (this->_lampKey = lampKey);
            this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent>())->__ctor_KeyChangeTemplate(([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)1567, __t6, [__t6]() -> void { __t6->OnKeyChange(); }); }()))));
        }
    }
    if (powderLamp)
    {
        (this->_lampState = 0.0f);
    }
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t7 = this; return ::System::Delegate<void()>::Method((intptr_t)1568, __t7, [__t7]() -> void { __t7->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent>())->__ctor(sprite, (hasCollision ? ::ProjectZ::InGame::Things::Values::LayerPlayer : ::ProjectZ::InGame::Things::Values::LayerBottom))));
    if (emitslight)
    {
        this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::LightDrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::LightDrawComponent>())->__ctor_DrawTemplate(([&]() { auto __t8 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)1569, __t8, [__t8](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t8->DrawLight(__a0); }); }()))));
    }
    if (::System::nullable_eq(([&]() -> ::System::Nullable<bool> { auto __t9 = lampKey; return __t9 != nullptr ? (::System::Nullable<bool>)::System::Nullable<bool>(__t9->Contains(__S(1574))) : ::System::Nullable<bool>{}; }()), ::System::Nullable<bool>((bool)(true))))
    {
        this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    }
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjLamp::IsOn() -> bool {
    return (this->_liveTime > 0.0f);
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjLamp::OnKeyChange() -> void {
    ::System::String* keyState = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(this->_lampKey);
    bool newKeyState = ::System::String::op_Equality(keyState, __S(73));
    if (((!this->_lampKeyState) && newKeyState))
    {
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(683), true, 1.0f, 0.0f, false, 0.0f);
    }
    (this->_lampKeyState = newKeyState);
    this->_animator->Play_s((this->_lampKeyState ? __S(96) : __S(945)));
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjLamp::Update() -> void {
    this->_animator->SetFrame(0);
    this->_animator->SetTime(::System::fmod_(::ProjectZ::Game1::TotalGameTime, static_cast<double>(this->_animationLength)));
    this->_animator->Update();
    if (this->_powderLamp)
    {
        this->UpdatePowderedLamp();
    }
    else
    {
        this->UpdateKeyLamp();
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjLamp::UpdatePowderedLamp() -> void {
    if ((this->powder_time == 0))
    {
        this->_animator->Play_s(__S(96));
        return;
    }
    (this->_liveTime -= ::ProjectZ::Game1::DeltaTime);
    if ((this->_liveTime < 0.0f))
    {
        if (this->_lampKeyState)
        {
            (this->_lampKeyState = false);
            if ((!::System::String::IsNullOrEmpty(this->_lampKey)))
            {
                ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_lampKey, __S(7));
            }
        }
        this->_animator->Play_s(__S(945));
    }
    else
    {
        this->_animator->Play_s(__S(96));
    }
    (this->_lampState = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::MoveToTarget_f_f_f(this->_lampState, (this->_lampKeyState ? this->light_bright : 0.0f), (0.1f * ::ProjectZ::Game1::TimeMultiplier)));
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjLamp::SetBrightness(float bright) -> void {
    (this->_lampState = bright);
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjLamp::UpdateKeyLamp() -> void {
    (this->_lampState = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::MoveToTarget_f_f_f(this->_lampState, (this->_lampKeyState ? this->light_bright : 0.0f), (0.075f * ::ProjectZ::Game1::TimeMultiplier)));
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjLamp::DrawLight(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    if ((this->light_source && ::ProjectZ::InGame::Things::GameSettings::ObjectLights))
    {
        ::Microsoft::Xna::Framework::Rectangle _lightRectangle = ::Microsoft::Xna::Framework::Rectangle(((static_cast<int32_t>(this->EntityPosition->get_X()) + 8) - (this->light_size / 2)), ((static_cast<int32_t>(this->EntityPosition->get_Y()) + 8) - (this->light_size / 2)), this->light_size, this->light_size);
        spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprLight, _lightRectangle, (::Microsoft::Xna::Framework::Color(this->light_red, this->light_grn, this->light_blu) * this->_lampState));
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjLamp::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if (((hitType == ::ProjectZ::InGame::Things::HitType::MagicPowder) || (hitType == ::ProjectZ::InGame::Things::HitType::MagicRod)))
    {
        (this->_liveTime = static_cast<float>(this->powder_time));
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(683), true, 1.0f, 0.0f, false, 0.0f);
        (this->_lampKeyState = true);
        if ((!::System::String::IsNullOrEmpty(this->_lampKey)))
        {
            ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_lampKey, __S(73));
        }
        return ::ProjectZ::InGame::Things::Values_HitCollision::Blocking;
    }
    if (((hitType & ::ProjectZ::InGame::Things::HitType::Sword) != static_cast<::ProjectZ::InGame::Things::HitType>(0)))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    return ::ProjectZ::InGame::Things::Values_HitCollision::NoneBlocking;
}

// ---- ObjScriptOnTouch.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjScriptOnTouch::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Things::ObjScriptOnTouch* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1628));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjScriptOnTouch::__ctor_Map_i_i_i_i_s(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, int32_t width, int32_t height, ::System::String* scriptName) -> ::ProjectZ::InGame::GameObjects::Things::ObjScriptOnTouch* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(0, 0, width, height));
    (this->_collisionBox = ::ProjectZ::Base::Box(static_cast<float>(posX), static_cast<float>(posY), 0.0f, static_cast<float>(width), static_cast<float>(height), 32.0f));
    (this->_scriptName = scriptName);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1648, __t1, [__t1]() -> void { __t1->Update(); }); }()))));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjScriptOnTouch::Update() -> void {
    bool colliding = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Body()->BodyBox->Box).Intersects(this->_collisionBox);
    if (((!this->_wasColliding) && colliding))
    {
        ::ProjectZ::Game1::GameManager->StartDialogPath(this->_scriptName);
    }
    (this->_wasColliding = colliding);
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjScriptOnTouch::get_IsActive() -> bool {
    return this->::ProjectZ::InGame::GameObjects::Base::GameObject::get_IsActive();
}

void ::ProjectZ::InGame::GameObjects::Things::ObjScriptOnTouch::set_IsActive(bool value) {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::set_IsActive(value);
    if ((!value))
    {
        (this->_wasColliding = false);
    }
}

// ---- ObjSpriteShadow.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow* {
    this->::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow::__ctor_s(__S(1162));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow::__ctor_s(::System::String* spriteName) -> ::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow* {
    this->_offset = ::Microsoft::Xna::Framework::Vector2(-8.0f, -14.0f);
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(spriteName);
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow::__ctor_Map_f_f_i_s(::ProjectZ::InGame::Map::Map* map, float posX, float posY, int32_t layer, ::System::String* spriteName) -> ::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow* {
    this->_offset = ::Microsoft::Xna::Framework::Vector2(-8.0f, -14.0f);
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->_currentMap = map);
    map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    (this->_layer = layer);
    (this->_position = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(posX, posY, 0.0f));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_s_CPosition(spriteName, this->_position));
    (this->EntityPosition = this->_position);
    ([&]() { auto __t1 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index; auto __t2 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_drawComponent = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent>())->__ctor(this->_sprite, this->_layer)))); this->AddComponent(__t1, __t2); }());
    this->UpdateVisibility((!::ProjectZ::InGame::Things::GameSettings::EnableShadows));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow::__ctor_Map_GameObject_f_f_i_s(::ProjectZ::InGame::Map::Map* map, ::ProjectZ::InGame::GameObjects::Base::GameObject* host, float offsetX, float offsetY, int32_t layer, ::System::String* spriteName) -> ::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow* {
    this->::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow::__ctor_Map_GameObject_i_s(map, host, layer, spriteName);
    (this->_currentMap = map);
    (this->_offset = ::Microsoft::Xna::Framework::Vector2(offsetX, offsetY));
    (this->_drawComponent->IsActive = (!::ProjectZ::InGame::Things::GameSettings::EnableShadows));
    this->UpdatePosition();
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow::__ctor_Map_GameObject_i_s(::ProjectZ::InGame::Map::Map* map, ::ProjectZ::InGame::GameObjects::Base::GameObject* host, int32_t layer, ::System::String* spriteName) -> ::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow* {
    this->_offset = ::Microsoft::Xna::Framework::Vector2(-8.0f, -14.0f);
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->_currentMap = map);
    if (((static_cast<::System::Object*>(host) == static_cast<::System::Object*>(nullptr)) || (static_cast<::System::Object*>(map) == static_cast<::System::Object*>(nullptr))))
    {
        return this;
    }
    map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    (this->_host = host);
    (this->_layer = layer);
    (this->_position = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(((this->_host->EntityPosition->get_Position()).X + (this->_offset).X), ((this->_host->EntityPosition->get_Position()).Y + (this->_offset).Y), 0.0f));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_s_CPosition(spriteName, this->_position));
    (this->EntityPosition = this->_position);
    ([&]() { auto __t1 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index; auto __t2 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_drawComponent = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent>())->__ctor(this->_sprite, this->_layer)))); this->AddComponent(__t1, __t2); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t3 = this; return ::System::Delegate<void()>::Method((intptr_t)1657, __t3, [__t3]() -> void { __t3->Update(); }); }()))));
    (this->_sprite->IsVisible = false);
    (this->_drawComponent->IsActive = (!::ProjectZ::InGame::Things::GameSettings::EnableShadows));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow::Update() -> void {
    if (((static_cast<::System::Object*>(this->_host) == static_cast<::System::Object*>(nullptr)) || (static_cast<::System::Object*>(this->_host->Map) == static_cast<::System::Object*>(nullptr))))
    {
        this->Destroy();
        return;
    }
    (this->_drawComponent->IsActive = (!::ProjectZ::InGame::Things::GameSettings::EnableShadows));
    if ((!::ProjectZ::InGame::Things::GameSettings::EnableShadows))
    {
        this->UpdatePosition();
    }
    bool posZcheck = ((this->_host->EntityPosition->Z > 0.0f) || ([&]() -> bool { auto __t1 = ([&]() -> ::System::Nullable<bool> { auto __t2 = this->ForceDrawCheck; return __t2 != nullptr ? (::System::Nullable<bool>)::System::Nullable<bool>(__t2->Invoke()) : ::System::Nullable<bool>{}; }()); return __t1.HasValue ? (bool)__t1.Value : false; }()));
    ::ProjectZ::InGame::GameObjects::Base::IHasVisibility* hostVisibility{};
    bool hostCheck = ((!(((hostVisibility = dynamic_cast<::ProjectZ::InGame::GameObjects::Base::IHasVisibility*>(this->_host)) != nullptr))) || hostVisibility->get_IsVisible());
    (this->_sprite->IsVisible = (this->ForceDraw || ((posZcheck && hostCheck) && this->_host->get_IsActive())));
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow::UpdatePosition() -> void {
    ::Microsoft::Xna::Framework::Vector2 newPostion = (this->_host->EntityPosition->get_Position() + this->_offset);
    (this->_position = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f((newPostion).X, (newPostion).Y, 0.0f));
    this->EntityPosition->Set_Vector2(this->_position->get_Position());
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow::Destroy() -> void {
    (this->_drawComponent->IsActive = false);
    this->_currentMap->Objects->RemoveObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow::UpdateVisibility(bool visible) -> void {
    (this->_sprite->IsVisible = visible);
    (this->_drawComponent->IsActive = visible);
}

// ---- DrawHelper.cs
auto ::ProjectZ::InGame::Graphics::DrawHelper::StartShadowDrawing() -> void {
    (::ProjectZ::InGame::Graphics::DrawHelper::LastShadowTexture = static_cast<::Microsoft::Xna::Framework::Graphics::Texture2D*>(nullptr));
    (::ProjectZ::InGame::Graphics::DrawHelper::CurrentShadowIndex = 0);
}

auto ::ProjectZ::InGame::Graphics::DrawHelper::EndShadowDrawing() -> void {
    if ((::ProjectZ::InGame::Graphics::DrawHelper::CurrentShadowIndex > 0))
    {
        ::ProjectZ::InGame::Graphics::DrawHelper::DrawIndexedDataNew();
    }
}

auto ::ProjectZ::InGame::Graphics::DrawHelper::DrawShadow(::Microsoft::Xna::Framework::Graphics::Texture2D* sprImage, ::Microsoft::Xna::Framework::Vector2 drawPosition, ::Microsoft::Xna::Framework::Rectangle sourceRectangle, float drawWidth, float drawHeight, bool mirror, float height, float rotation, ::Microsoft::Xna::Framework::Color color) -> void {
    if (((static_cast<::System::Object*>(::ProjectZ::InGame::Graphics::DrawHelper::LastShadowTexture) != static_cast<::System::Object*>(nullptr)) && ((((static_cast<::System::Object*>(::ProjectZ::InGame::Graphics::DrawHelper::LastShadowTexture) != static_cast<::System::Object*>(sprImage)) || (::ProjectZ::InGame::Graphics::DrawHelper::CurrentShadowIndex >= 1000)) || (::ProjectZ::InGame::Graphics::DrawHelper::ShadowHeight != height)) || (::ProjectZ::InGame::Graphics::DrawHelper::ShadowOffset != rotation))))
    {
        ::ProjectZ::InGame::Graphics::DrawHelper::DrawIndexedDataNew();
        (::ProjectZ::InGame::Graphics::DrawHelper::CurrentShadowIndex = 0);
    }
    ::ProjectZ::InGame::Graphics::DrawHelper::SetVertexPtIndexed(::ProjectZ::InGame::Graphics::DrawHelper::ShadowVertexArray, (::ProjectZ::InGame::Graphics::DrawHelper::CurrentShadowIndex * 4), drawPosition, sourceRectangle, drawWidth, drawHeight, ::ProjectZ::InGame::Graphics::HdTexture::LogicalWidth(sprImage), ::ProjectZ::InGame::Graphics::HdTexture::LogicalHeight(sprImage), mirror, color);
    ::ProjectZ::InGame::Graphics::DrawHelper::SetIndexBuffer(::ProjectZ::InGame::Graphics::DrawHelper::IndexDataShadow, (::ProjectZ::InGame::Graphics::DrawHelper::CurrentShadowIndex * 6), (::ProjectZ::InGame::Graphics::DrawHelper::CurrentShadowIndex * 4));
    (::ProjectZ::InGame::Graphics::DrawHelper::CurrentShadowIndex++);
    (::ProjectZ::InGame::Graphics::DrawHelper::ShadowHeight = height);
    (::ProjectZ::InGame::Graphics::DrawHelper::ShadowOffset = rotation);
    (::ProjectZ::InGame::Graphics::DrawHelper::LastShadowTexture = sprImage);
}

auto ::ProjectZ::InGame::Graphics::DrawHelper::SetVertexPtIndexed(::System::Array<::ProjectZ::InGame::Graphics::DrawHelper_VertexPositionPositionColorTexture>* buffer, int32_t index_, ::Microsoft::Xna::Framework::Vector2 position, ::Microsoft::Xna::Framework::Rectangle sourceRectangle, float drawWidth, float drawHeight, int32_t textureWidth, int32_t textureHeight, bool mirror, ::Microsoft::Xna::Framework::Color color) -> void {
    float posLeft = (position).X;
    float posRight = ((position).X + drawWidth);
    float posTop = (position).Y;
    float posBottom = ((position).Y + drawHeight);
    float left = (static_cast<float>(((!mirror) ? (sourceRectangle).X : (sourceRectangle).get_Right())) / static_cast<float>(textureWidth));
    float right = (static_cast<float>(((!mirror) ? (sourceRectangle).get_Right() : (sourceRectangle).X)) / static_cast<float>(textureWidth));
    float top = (static_cast<float>((sourceRectangle).Y) / static_cast<float>(textureHeight));
    float bottom = (static_cast<float>((sourceRectangle).get_Bottom()) / static_cast<float>(textureHeight));
    (buffer->at((index_ + 0)) = ::ProjectZ::InGame::Graphics::DrawHelper_VertexPositionPositionColorTexture(::Microsoft::Xna::Framework::Vector2(posLeft, posTop), ::Microsoft::Xna::Framework::Vector2(left, top), position, ::Microsoft::Xna::Framework::Vector2(static_cast<float>((sourceRectangle).Width), static_cast<float>((sourceRectangle).Height)), color));
    (buffer->at((index_ + 1)) = ::ProjectZ::InGame::Graphics::DrawHelper_VertexPositionPositionColorTexture(::Microsoft::Xna::Framework::Vector2(posRight, posTop), ::Microsoft::Xna::Framework::Vector2(right, top), position, ::Microsoft::Xna::Framework::Vector2(static_cast<float>((sourceRectangle).Width), static_cast<float>((sourceRectangle).Height)), color));
    (buffer->at((index_ + 2)) = ::ProjectZ::InGame::Graphics::DrawHelper_VertexPositionPositionColorTexture(::Microsoft::Xna::Framework::Vector2(posLeft, posBottom), ::Microsoft::Xna::Framework::Vector2(left, bottom), position, ::Microsoft::Xna::Framework::Vector2(static_cast<float>((sourceRectangle).Width), static_cast<float>((sourceRectangle).Height)), color));
    (buffer->at((index_ + 3)) = ::ProjectZ::InGame::Graphics::DrawHelper_VertexPositionPositionColorTexture(::Microsoft::Xna::Framework::Vector2(posRight, posBottom), ::Microsoft::Xna::Framework::Vector2(right, bottom), position, ::Microsoft::Xna::Framework::Vector2(static_cast<float>((sourceRectangle).Width), static_cast<float>((sourceRectangle).Height)), color));
}

auto ::ProjectZ::InGame::Graphics::DrawHelper::DrawIndexedDataNew() -> void {
    (::ProjectZ::InGame::Graphics::DrawHelper::projectionMatrix = ::Microsoft::Xna::Framework::Matrix::CreateOrthographicOffCenter(0.0f, static_cast<float>(::ProjectZ::Game1::GameManager->CurrentRenderWidth), static_cast<float>(::ProjectZ::Game1::GameManager->CurrentRenderHeight), 0.0f, 0.0f, -1.0f));
    (::ProjectZ::InGame::Graphics::DrawHelper::outMatrix = (::ProjectZ::InGame::Map::MapManager::Camera->get_TransformMatrix() * ::ProjectZ::InGame::Graphics::DrawHelper::projectionMatrix));
    ::ProjectZ::InGame::Graphics::Resources::FullShadowEffect->get_Parameters()->get_Item(__S(2908))->SetValue(::ProjectZ::InGame::Graphics::DrawHelper::outMatrix);
    ::ProjectZ::InGame::Graphics::Resources::FullShadowEffect->get_Parameters()->get_Item(__S(12))->SetValue(::ProjectZ::InGame::Graphics::DrawHelper::ShadowHeight);
    ::ProjectZ::InGame::Graphics::Resources::FullShadowEffect->get_Parameters()->get_Item(__S(2909))->SetValue(::ProjectZ::InGame::Graphics::DrawHelper::ShadowOffset);
    for (::Microsoft::Xna::Framework::Graphics::EffectPass* pass : ::System::iter(*(::ProjectZ::InGame::Graphics::Resources::FullShadowEffect->get_CurrentTechnique()->get_Passes())))
    {
        pass->Apply();
        ::ProjectZ::Game1::Graphics->get_GraphicsDevice()->get_Textures()->set_Item(0, static_cast<::Microsoft::Xna::Framework::Graphics::Texture*>(::ProjectZ::InGame::Graphics::DrawHelper::LastShadowTexture));
        ::ProjectZ::Game1::Graphics->get_GraphicsDevice()->DrawUserIndexedPrimitives<::ProjectZ::InGame::Graphics::DrawHelper_VertexPositionPositionColorTexture>(static_cast<::Microsoft::Xna::Framework::Graphics::PrimitiveType>(0), ::ProjectZ::InGame::Graphics::DrawHelper::ShadowVertexArray, 0, (::ProjectZ::InGame::Graphics::DrawHelper::CurrentShadowIndex * 4), ::ProjectZ::InGame::Graphics::DrawHelper::IndexDataShadow, 0, (::ProjectZ::InGame::Graphics::DrawHelper::CurrentShadowIndex * 2));
    }
}

auto ::ProjectZ::InGame::Graphics::DrawHelper::SetIndexBuffer(::System::Array<int16_t>* buffer, int32_t position, int32_t offset) -> void {
    (buffer->at((position + 0)) = static_cast<int16_t>((offset + 0)));
    (buffer->at((position + 1)) = static_cast<int16_t>((offset + 1)));
    (buffer->at((position + 2)) = static_cast<int16_t>((offset + 2)));
    (buffer->at((position + 3)) = static_cast<int16_t>((offset + 2)));
    (buffer->at((position + 4)) = static_cast<int16_t>((offset + 1)));
    (buffer->at((position + 5)) = static_cast<int16_t>((offset + 3)));
}

auto ::ProjectZ::InGame::Graphics::DrawHelper::DrawLight(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch, ::Microsoft::Xna::Framework::Rectangle lightRectangle, ::Microsoft::Xna::Framework::Color lightColor) -> void {
    spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprLight, lightRectangle, lightColor);
}

auto ::ProjectZ::InGame::Graphics::DrawHelper::DrawCenter(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch, ::Microsoft::Xna::Framework::Graphics::Texture2D* sprTexture, ::Microsoft::Xna::Framework::Point offset, ::Microsoft::Xna::Framework::Rectangle centerRectangle, ::Microsoft::Xna::Framework::Rectangle sourceRectangle, int32_t scale) -> void {
    spriteBatch->Draw(sprTexture, ::Microsoft::Xna::Framework::Rectangle(((offset).X + ((((centerRectangle).X + ((centerRectangle).Width / 2)) - ((sourceRectangle).Width / 2)) * scale)), ((offset).Y + ((((centerRectangle).Y + ((centerRectangle).Height / 2)) - ((sourceRectangle).Height / 2)) * scale)), ((sourceRectangle).Width * scale), ((sourceRectangle).Height * scale)), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(sourceRectangle)), ::Microsoft::Xna::Framework::Color::get_White());
}

auto ::ProjectZ::InGame::Graphics::DrawHelper::DrawNormalized_SpriteBatch_Texture2D_Vector2_Rectangle_Color_f(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch, ::Microsoft::Xna::Framework::Graphics::Texture2D* texture, ::Microsoft::Xna::Framework::Vector2 position, ::Microsoft::Xna::Framework::Rectangle sourceRectangle, ::Microsoft::Xna::Framework::Color color, float scale) -> void {
    float vecX = (::ProjectZ::InGame::Things::GameSettings::PixelSnapping ? ::System::MathF::Round((position).X) : (static_cast<float>(::System::Math::Round(static_cast<double>(((position).X * ::ProjectZ::InGame::Map::MapManager::Camera->Scale)))) / ::ProjectZ::InGame::Map::MapManager::Camera->Scale));
    float vecY = (::ProjectZ::InGame::Things::GameSettings::PixelSnapping ? ::System::MathF::Round((position).Y) : (static_cast<float>(::System::Math::Round(static_cast<double>(((position).Y * ::ProjectZ::InGame::Map::MapManager::Camera->Scale)))) / ::ProjectZ::InGame::Map::MapManager::Camera->Scale));
    ::Microsoft::Xna::Framework::Vector2 normalizedPosition = ::Microsoft::Xna::Framework::Vector2(vecX, vecY);
    spriteBatch->Draw(texture, normalizedPosition, ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(sourceRectangle)), color, 0.0f, ::Microsoft::Xna::Framework::Vector2::get_Zero(), ::Microsoft::Xna::Framework::Vector2(scale), static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0), 0.0f);
}

auto ::ProjectZ::InGame::Graphics::DrawHelper::DrawNormalized_SpriteBatch_DictAtlasEntry_Vector2_Color(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch, ::ProjectZ::InGame::Graphics::DictAtlasEntry* sprite, ::Microsoft::Xna::Framework::Vector2 position, ::Microsoft::Xna::Framework::Color color) -> void {
    float vecX = (::ProjectZ::InGame::Things::GameSettings::PixelSnapping ? ::System::MathF::Round((position).X) : (static_cast<float>(::System::Math::Round(static_cast<double>(((position).X * ::ProjectZ::InGame::Map::MapManager::Camera->Scale)))) / ::ProjectZ::InGame::Map::MapManager::Camera->Scale));
    float vecY = (::ProjectZ::InGame::Things::GameSettings::PixelSnapping ? ::System::MathF::Round((position).Y) : (static_cast<float>(::System::Math::Round(static_cast<double>(((position).Y * ::ProjectZ::InGame::Map::MapManager::Camera->Scale)))) / ::ProjectZ::InGame::Map::MapManager::Camera->Scale));
    ::Microsoft::Xna::Framework::Vector2 normalizedPosition = ::Microsoft::Xna::Framework::Vector2(vecX, vecY);
    spriteBatch->Draw(sprite->Texture, normalizedPosition, ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(sprite->SourceRectangle)), color, 0.0f, sprite->Origin, ::Microsoft::Xna::Framework::Vector2::get_One(), static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0), 0.0f);
}

auto ::ProjectZ::InGame::Graphics::DrawHelper::DrawString_SpriteBatch_s_Vector2_Color(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch, ::System::String* text, ::Microsoft::Xna::Framework::Vector2 position, ::Microsoft::Xna::Framework::Color color) -> void {
    if (::System::String::op_Equality(::ProjectZ::Game1::LanguageManager->CurrentLanguageCode, __S(56)))
    {
        ::MonoGame::Extended::BitmapFonts::BitmapFontExtensions::DrawString(spriteBatch, ::ProjectZ::InGame::Graphics::Resources::get_ChinaFont(), text, position, color, ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>());
    }
    else
    {
        spriteBatch->DrawString(::ProjectZ::InGame::Graphics::Resources::get_GameFont(), text, position, color);
    }
}

auto ::ProjectZ::InGame::Graphics::DrawHelper::DrawString_SpriteBatch_s_Vector2_Color_f_Vector2_f_SpriteEffects_f(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch, ::System::String* text, ::Microsoft::Xna::Framework::Vector2 position, ::Microsoft::Xna::Framework::Color color, float rotation, ::Microsoft::Xna::Framework::Vector2 origin, float scale, ::Microsoft::Xna::Framework::Graphics::SpriteEffects effects, float layerDepth) -> void {
    if (::System::String::op_Equality(::ProjectZ::Game1::LanguageManager->CurrentLanguageCode, __S(56)))
    {
        ::MonoGame::Extended::BitmapFonts::BitmapFontExtensions::DrawString(spriteBatch, ::ProjectZ::InGame::Graphics::Resources::get_ChinaFont(), text, position, color, rotation, origin, ::Microsoft::Xna::Framework::Vector2(scale, scale), effects, layerDepth, ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>());
    }
    else
    {
        spriteBatch->DrawString(::ProjectZ::InGame::Graphics::Resources::get_GameFont(), text, position, color, rotation, origin, scale, effects, layerDepth);
    }
}

auto ::ProjectZ::InGame::Graphics::DrawHelper::MeasureString(::System::String* text) -> ::Microsoft::Xna::Framework::Vector2 {
    if (::System::String::op_Equality(::ProjectZ::Game1::LanguageManager->CurrentLanguageCode, __S(56)))
    {
        return ::Microsoft::Xna::Framework::Vector2(::ProjectZ::InGame::Graphics::Resources::get_ChinaFont()->MeasureString(text));
    }
    {
        try
        {
            return ::ProjectZ::InGame::Graphics::Resources::get_GameFont()->MeasureString(text);
        }
        catch (...)
        {
            {
                return ::Microsoft::Xna::Framework::Vector2(0.0f, 0.0f);
            }
        }
    }
}

auto ::ProjectZ::InGame::Graphics::DrawHelper::DrawStringClippedV(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch, ::System::String* text, ::Microsoft::Xna::Framework::Vector2 position, ::Microsoft::Xna::Framework::Color color, float scale, float clipTop, float clipBottom) -> void {
    if (::System::String::op_Equality(::ProjectZ::Game1::LanguageManager->CurrentLanguageCode, __S(56)))
    {
        ::ProjectZ::InGame::Graphics::DrawHelper::DrawBitmapFontClippedV(spriteBatch, ::ProjectZ::InGame::Graphics::Resources::get_ChinaFont(), text, position, scale, color, clipTop, clipBottom);
    }
    else
    {
        ::ProjectZ::InGame::Graphics::DrawHelper::DrawSpriteFontClippedV(spriteBatch, ::ProjectZ::InGame::Graphics::Resources::get_GameFont(), text, position, scale, color, clipTop, clipBottom);
    }
}

auto ::ProjectZ::InGame::Graphics::DrawHelper::DrawSpriteFontClippedV(::Microsoft::Xna::Framework::Graphics::SpriteBatch* sb, ::Microsoft::Xna::Framework::Graphics::SpriteFont* font, ::System::String* text, ::Microsoft::Xna::Framework::Vector2 position, float scale, ::Microsoft::Xna::Framework::Color color, float clipTop, float clipBottom) -> void {
    ::System::Collections::Generic::Dictionary<char16_t, ::Microsoft::Xna::Framework::Graphics::SpriteFont_Glyph>* glyphs = font->GetGlyphs();
    ::Microsoft::Xna::Framework::Graphics::Texture2D* tex = font->get_Texture();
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
        float drawLeft = ((position).X + ((penX + static_cast<float>(((g).Cropping).X)) * scale));
        float drawTop = ((position).Y + (static_cast<float>(((g).Cropping).Y) * scale));
        float overTop = (clipTop - drawTop);
        if ((overTop > 0.0f))
        {
            int32_t cut = static_cast<int32_t>(::System::Math::Ceiling(static_cast<double>((overTop / scale))));
            if ((cut < (src).Height))
            {
                ((src).Y += cut);
                ((src).Height -= cut);
                (drawTop += (static_cast<float>(cut) * scale));
            }
            else
            {
                ((src).Height = 0);
            }
        }
        float overBot = ((drawTop + (static_cast<float>((src).Height) * scale)) - clipBottom);
        if ((overBot > 0.0f))
        {
            int32_t cut = static_cast<int32_t>(::System::Math::Ceiling(static_cast<double>((overBot / scale))));
            ((src).Height = ::System::Math::Max(0, ((src).Height - cut)));
        }
        if ((((src).Width > 0) && ((src).Height > 0)))
        {
            sb->Draw(tex, ::Microsoft::Xna::Framework::Vector2(static_cast<float>(static_cast<int32_t>(drawLeft)), static_cast<float>(static_cast<int32_t>(drawTop))), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(src)), color, 0.0f, ::Microsoft::Xna::Framework::Vector2::get_Zero(), scale, static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0), 0.0f);
        }
        (penX += ((g).Width + (g).RightSideBearing));
    }
}

auto ::ProjectZ::InGame::Graphics::DrawHelper::DrawBitmapFontClippedV(::Microsoft::Xna::Framework::Graphics::SpriteBatch* sb, ::MonoGame::Extended::BitmapFonts::BitmapFont* font, ::System::String* text, ::Microsoft::Xna::Framework::Vector2 position, float scale, ::Microsoft::Xna::Framework::Color color, float clipTop, float clipBottom) -> void {
    float h = ((font->MeasureString(text)).Height * scale);
    if ((((position).Y >= (clipTop - 0.5f)) && (((position).Y + h) <= (clipBottom + 0.5f))))
    {
        ::MonoGame::Extended::BitmapFonts::BitmapFontExtensions::DrawString(sb, font, text, position, color, 0.0f, ::Microsoft::Xna::Framework::Vector2::get_Zero(), ::Microsoft::Xna::Framework::Vector2(scale, scale), static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0), 0.0f, ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>());
    }
}

auto ::ProjectZ::InGame::Graphics::DrawHelper::get_LineSpacing() -> int32_t {
    return (::System::String::op_Equality(::ProjectZ::Game1::LanguageManager->CurrentLanguageCode, __S(56)) ? ::ProjectZ::InGame::Graphics::Resources::get_ChinaFont()->get_LineHeight() : ::ProjectZ::InGame::Graphics::Resources::get_GameFont()->get_LineSpacing());
}

::ProjectZ::InGame::Graphics::DrawHelper_VertexPositionPositionColorTexture::DrawHelper_VertexPositionPositionColorTexture(::Microsoft::Xna::Framework::Vector2 position, ::Microsoft::Xna::Framework::Vector2 textureCoordinate, ::Microsoft::Xna::Framework::Vector2 upperLeftPosition, ::Microsoft::Xna::Framework::Vector2 sourceSize, ::Microsoft::Xna::Framework::Color color) {
    (this->Position = position);
    (this->TextureCoordinate = textureCoordinate);
    (this->UpperLeftPosition = upperLeftPosition);
    (this->SourceSize = sourceSize);
    (this->Color = color);
}

auto ::ProjectZ::InGame::Graphics::DrawHelper_VertexPositionPositionColorTexture::get_VertexDeclaration() -> ::Microsoft::Xna::Framework::Graphics::VertexDeclaration* {
    return ::ProjectZ::InGame::Graphics::DrawHelper_VertexPositionPositionColorTexture::VertexDeclaration;
}

// ---- OverlayManager.cs
auto ::ProjectZ::InGame::Overlay::OverlayManager::__ctor() -> ::ProjectZ::InGame::Overlay::OverlayManager* {
    this->HudTransparency = 1.0f;
    this->_currentMenuState = ::ProjectZ::InGame::Overlay::OverlayManager_MenuState::None;
    this->_lastMenuState = ::ProjectZ::InGame::Overlay::OverlayManager_MenuState::None;
    this->_gameSequences = ::System::gc_new<::System::Collections::Generic::Dictionary<::System::String*, ::ProjectZ::InGame::Overlay::Sequences::GameSequence*>>();
    this->_overlayFadeColor = ::Microsoft::Xna::Framework::Color(255, 255, 255, 255);
    this->_hudState = 1.0f;
    this->_marginMap = 0;
    this->_margin = 2;
    this->_fadeTime = 200;
    this->_updateInventory = true;
    this->TeleportMap = ([&]() -> ::System::Collections::Generic::Dictionary<::Microsoft::Xna::Framework::Point, ::System::ValueTuple<int32_t, ::Microsoft::Xna::Framework::Vector2>>* { auto __t1 = ::System::gc_new<::System::Collections::Generic::Dictionary<::Microsoft::Xna::Framework::Point, ::System::ValueTuple<int32_t, ::Microsoft::Xna::Framework::Vector2>>>(); __t1->set_Item(::Microsoft::Xna::Framework::Point(5, 4), ::System::ValueTuple<int32_t, ::Microsoft::Xna::Framework::Vector2>(::System::ValueTuple<int32_t, ::Microsoft::Xna::Framework::Vector2>(0, ::Microsoft::Xna::Framework::Vector2(872.0f, 606.0f)))); __t1->set_Item(::Microsoft::Xna::Framework::Point(3, 13), ::System::ValueTuple<int32_t, ::Microsoft::Xna::Framework::Vector2>(::System::ValueTuple<int32_t, ::Microsoft::Xna::Framework::Vector2>(1, ::Microsoft::Xna::Framework::Vector2(600.0f, 1720.0f)))); __t1->set_Item(::Microsoft::Xna::Framework::Point(4, 2), ::System::ValueTuple<int32_t, ::Microsoft::Xna::Framework::Vector2>(::System::ValueTuple<int32_t, ::Microsoft::Xna::Framework::Vector2>(2, ::Microsoft::Xna::Framework::Vector2(736.0f, 340.0f)))); __t1->set_Item(::Microsoft::Xna::Framework::Point(5, 11), ::System::ValueTuple<int32_t, ::Microsoft::Xna::Framework::Vector2>(::System::ValueTuple<int32_t, ::Microsoft::Xna::Framework::Vector2>(3, ::Microsoft::Xna::Framework::Vector2(920.0f, 1472.0f)))); __t1->set_Item(::Microsoft::Xna::Framework::Point(11, 2), ::System::ValueTuple<int32_t, ::Microsoft::Xna::Framework::Vector2>(::System::ValueTuple<int32_t, ::Microsoft::Xna::Framework::Vector2>(4, ::Microsoft::Xna::Framework::Vector2(1848.0f, 320.0f)))); __t1->set_Item(::Microsoft::Xna::Framework::Point(9, 13), ::System::ValueTuple<int32_t, ::Microsoft::Xna::Framework::Vector2>(::System::ValueTuple<int32_t, ::Microsoft::Xna::Framework::Vector2>(5, ::Microsoft::Xna::Framework::Vector2(1544.0f, 1728.0f)))); __t1->set_Item(::Microsoft::Xna::Framework::Point(12, 8), ::System::ValueTuple<int32_t, ::Microsoft::Xna::Framework::Vector2>(::System::ValueTuple<int32_t, ::Microsoft::Xna::Framework::Vector2>(6, ::Microsoft::Xna::Framework::Vector2(1992.0f, 1120.0f)))); __t1->set_Item(::Microsoft::Xna::Framework::Point(14, 0), ::System::ValueTuple<int32_t, ::Microsoft::Xna::Framework::Vector2>(::System::ValueTuple<int32_t, ::Microsoft::Xna::Framework::Vector2>(7, ::Microsoft::Xna::Framework::Vector2(2344.0f, 96.0f)))); __t1->set_Item(::Microsoft::Xna::Framework::Point(0, 1), ::System::ValueTuple<int32_t, ::Microsoft::Xna::Framework::Vector2>(::System::ValueTuple<int32_t, ::Microsoft::Xna::Framework::Vector2>(8, ::Microsoft::Xna::Framework::Vector2(104.0f, 192.0f)))); __t1->set_Item(::Microsoft::Xna::Framework::Point(5, 9), ::System::ValueTuple<int32_t, ::Microsoft::Xna::Framework::Vector2>(::System::ValueTuple<int32_t, ::Microsoft::Xna::Framework::Vector2>(100, ::Microsoft::Xna::Framework::Vector2(920.5f, 1248.0f)))); __t1->set_Item(::Microsoft::Xna::Framework::Point(1, 0), ::System::ValueTuple<int32_t, ::Microsoft::Xna::Framework::Vector2>(::System::ValueTuple<int32_t, ::Microsoft::Xna::Framework::Vector2>(101, ::Microsoft::Xna::Framework::Vector2(280.5f, 96.0f)))); __t1->set_Item(::Microsoft::Xna::Framework::Point(12, 2), ::System::ValueTuple<int32_t, ::Microsoft::Xna::Framework::Vector2>(::System::ValueTuple<int32_t, ::Microsoft::Xna::Framework::Vector2>(102, ::Microsoft::Xna::Framework::Vector2(2040.5f, 350.0f)))); __t1->set_Item(::Microsoft::Xna::Framework::Point(12, 14), ::System::ValueTuple<int32_t, ::Microsoft::Xna::Framework::Vector2>(::System::ValueTuple<int32_t, ::Microsoft::Xna::Framework::Vector2>(103, ::Microsoft::Xna::Framework::Vector2(2040.5f, 1888.0f)))); return __t1; }());
    this->map_free_navigation = false;
    this->inventory_scale_override = 0.0f;
    this->inv_background_color_top_red = 255;
    this->inv_background_color_top_grn = 255;
    this->inv_background_color_top_blu = 220;
    this->inv_background_color_top_alpha = 0.0f;
    this->inv_background_color_bot_red = 255;
    this->inv_background_color_bot_grn = 255;
    this->inv_background_color_bot_blu = 220;
    this->inv_background_color_bot_alpha = 0.0f;
    this->inv_override_opaque_alpha = false;
    this->inv_tunic_green_color_red = 16;
    this->inv_tunic_green_color_grn = 168;
    this->inv_tunic_green_color_blu = 64;
    this->inv_tunic_blue_color_red = 0;
    this->inv_tunic_blue_color_grn = 38;
    this->inv_tunic_blue_color_blu = 255;
    this->inv_tunic_red_color_red = 255;
    this->inv_tunic_red_color_grn = 0;
    this->inv_tunic_red_color_blu = 0;
    (this->_blurRectangle = ::System::cast<::ProjectZ::Base::UI::UiRectangle>(::ProjectZ::Game1::UiManager->AddElement(static_cast<::ProjectZ::Base::UI::UiElement*>((::System::gc_alloc<::ProjectZ::Base::UI::UiRectangle>())->__ctor(::Microsoft::Xna::Framework::Rectangle::get_Empty(), __S(199), __S(55), ::Microsoft::Xna::Framework::Color::get_Transparent(), ::Microsoft::Xna::Framework::Color::get_Transparent(), static_cast<::System::Delegate<void(::ProjectZ::Base::UI::UiElement*)>*>(nullptr))), true)));
    ::System::String* modFile = ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::get_PathLAHDMods(), __S(200));
    ::ProjectZ::InGame::Things::ModFile::Parse(modFile, static_cast<::System::Object*>(this));
    float topAlpha = ((static_cast<double>(this->inv_background_color_top_alpha) == 0.0) ? 0.75f : this->inv_background_color_top_alpha);
    float botAlpha = ((static_cast<double>(this->inv_background_color_bot_alpha) == 0.0) ? 0.75f : this->inv_background_color_bot_alpha);
    (this->InventoryBackgroundColorTop = (::Microsoft::Xna::Framework::Color(this->inv_background_color_top_red, this->inv_background_color_top_grn, this->inv_background_color_top_blu) * topAlpha));
    (this->InventoryBackgroundColorBot = (::Microsoft::Xna::Framework::Color(this->inv_background_color_bot_red, this->inv_background_color_bot_grn, this->inv_background_color_bot_blu) * botAlpha));
    ::Microsoft::Xna::Framework::Color redTunic = ::Microsoft::Xna::Framework::Color(this->inv_tunic_red_color_red, this->inv_tunic_red_color_grn, this->inv_tunic_red_color_blu);
    ::Microsoft::Xna::Framework::Color grnTunic = ::Microsoft::Xna::Framework::Color(this->inv_tunic_green_color_red, this->inv_tunic_green_color_grn, this->inv_tunic_green_color_blu);
    ::Microsoft::Xna::Framework::Color bluTunic = ::Microsoft::Xna::Framework::Color(this->inv_tunic_blue_color_red, this->inv_tunic_blue_color_grn, this->inv_tunic_blue_color_blu);
    (this->InventoryTunicColors = ::System::Array<::Microsoft::Xna::Framework::Color>::Of({grnTunic, bluTunic, redTunic}));
    return this;
}

auto ::ProjectZ::InGame::Overlay::OverlayManager::Load(::Microsoft::Xna::Framework::Content::ContentManager* content) -> void {
    this->_gameSequences->set_Item(__S(201), static_cast<::ProjectZ::InGame::Overlay::Sequences::GameSequence*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::MapOverlaySequence>())->__ctor()));
    this->_gameSequences->set_Item(__S(202), static_cast<::ProjectZ::InGame::Overlay::Sequences::GameSequence*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::MarinBeachSequence>())->__ctor()));
    this->_gameSequences->set_Item(__S(203), static_cast<::ProjectZ::InGame::Overlay::Sequences::GameSequence*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::MarinCliffSequence>())->__ctor()));
    this->_gameSequences->set_Item(__S(204), static_cast<::ProjectZ::InGame::Overlay::Sequences::GameSequence*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::TowerCollapseSequence>())->__ctor()));
    this->_gameSequences->set_Item(__S(205), static_cast<::ProjectZ::InGame::Overlay::Sequences::GameSequence*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::ShrineSequence>())->__ctor()));
    this->_gameSequences->set_Item(__S(206), static_cast<::ProjectZ::InGame::Overlay::Sequences::GameSequence*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::PictureSequence>())->__ctor()));
    this->_gameSequences->set_Item(__S(207), static_cast<::ProjectZ::InGame::Overlay::Sequences::GameSequence*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::PhotoSequence>())->__ctor()));
    this->_gameSequences->set_Item(__S(208), static_cast<::ProjectZ::InGame::Overlay::Sequences::GameSequence*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::BowWowSequence>())->__ctor()));
    this->_gameSequences->set_Item(__S(209), static_cast<::ProjectZ::InGame::Overlay::Sequences::GameSequence*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::CastleSequence>())->__ctor()));
    this->_gameSequences->set_Item(__S(210), static_cast<::ProjectZ::InGame::Overlay::Sequences::GameSequence*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::GravestoneSequence>())->__ctor()));
    this->_gameSequences->set_Item(__S(211), static_cast<::ProjectZ::InGame::Overlay::Sequences::GameSequence*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::WeatherBirdSequence>())->__ctor()));
    this->_gameSequences->set_Item(__S(212), static_cast<::ProjectZ::InGame::Overlay::Sequences::GameSequence*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::FinalSequence>())->__ctor()));
    this->_gameSequences->set_Item(__S(213), static_cast<::ProjectZ::InGame::Overlay::Sequences::GameSequence*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::PaintingSequence>())->__ctor()));
    (this->_mapSize = ::Microsoft::Xna::Framework::Point((144 + (2 * this->_marginMap)), (144 + (2 * this->_marginMap))));
    (this->_dungeonSize = ::Microsoft::Xna::Framework::Point(80, 106));
    (this->_inventorySize = ::Microsoft::Xna::Framework::Point(268, 208));
    (this->_overlaySize = ::Microsoft::Xna::Framework::Point((((this->_inventorySize).X + this->_margin) + (this->_dungeonSize).X), (this->_inventorySize).Y));
    (this->AchievementOverlay = (::System::gc_alloc<::ProjectZ::InGame::Overlay::AchievementOverlay>())->__ctor());
    (this->TextboxOverlay = (::System::gc_alloc<::ProjectZ::InGame::Overlay::TextboxOverlay>())->__ctor());
    (this->InGameHud = (::System::gc_alloc<::ProjectZ::InGame::Overlay::HUDOverlay>())->__ctor());
    (this->_mapOverlay = (::System::gc_alloc<::ProjectZ::InGame::Overlay::MapOverlay>())->__ctor((this->_mapSize).X, (this->_mapSize).Y, this->_marginMap, false));
    (this->_inventoryOverlay = (::System::gc_alloc<::ProjectZ::InGame::Overlay::InventoryOverlay>())->__ctor((this->_inventorySize).X, (this->_inventorySize).Y));
    (this->_dungeonOverlay = (::System::gc_alloc<::ProjectZ::InGame::Overlay::DungeonOverlay>())->__ctor((this->_dungeonSize).X, (this->_dungeonSize).Y));
    (this->_photoOverlay = (::System::gc_alloc<::ProjectZ::InGame::Overlay::PhotoOverlay>())->__ctor());
    this->_mapOverlay->Load();
    this->_dungeonOverlay->Load();
    this->_photoOverlay->Load();
}

auto ::ProjectZ::InGame::Overlay::OverlayManager::RefreshPhotoOverlay() -> void {
    this->_photoOverlay->Reload();
}

auto ::ProjectZ::InGame::Overlay::OverlayManager::OnLoad() -> void {
    this->CloseOverlay();
    (this->_hideHud = false);
    (this->_fadeCount = 0.0);
    this->TextboxOverlay->Init();
    ::ProjectZ::Game1::UiPageManager->ClearSavedMenuStack();
}

auto ::ProjectZ::InGame::Overlay::OverlayManager::Update() -> void {
    this->UpdateFade();
    this->InGameHud->Update(this->_hudPercentage, ((1.0f - this->_hudPercentage) * this->HudTransparency));
    this->AchievementOverlay->Update();
    if (::System::nullable_eq(([&]() -> ::System::Nullable<bool> { auto __t1 = ::ProjectZ::InGame::Map::MapManager::ObjLink; return __t1 != nullptr ? (::System::Nullable<bool>)::System::Nullable<bool>(__t1->IsTransitioning) : ::System::Nullable<bool>{}; }()), ::System::Nullable<bool>((bool)(true))))
    {
        (this->_currentMenuState = ::ProjectZ::InGame::Overlay::OverlayManager_MenuState::None);
        return;
    }
    bool disableOptions = ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s_s(__S(93), __S(7)), __S(73));
    bool disableInventory = ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s_s(__S(94), __S(7)), __S(73));
    if (((((this->_currentMenuState == ::ProjectZ::InGame::Overlay::OverlayManager_MenuState::None) || (this->_currentMenuState == ::ProjectZ::InGame::Overlay::OverlayManager_MenuState::Menu)) && ::ProjectZ::InGame::Controls::ControlHandler::ButtonPressed(::ProjectZ::InGame::Controls::CButtons::Select, false)) && (!disableOptions)))
    {
        this->ToggleState(::ProjectZ::InGame::Overlay::OverlayManager_MenuState::Menu);
    }
    if ((((((((this->_currentMenuState == ::ProjectZ::InGame::Overlay::OverlayManager_MenuState::None) || (this->_currentMenuState == ::ProjectZ::InGame::Overlay::OverlayManager_MenuState::Inventory)) && ::ProjectZ::InGame::Controls::ControlHandler::ButtonPressed(::ProjectZ::InGame::Controls::CButtons::Start, false)) && (!disableInventory)) && (!this->DisableInventoryToggle)) && (!this->_hideHud)) && (!this->TextboxOverlay->IsOpen)))
    {
        this->ToggleState(::ProjectZ::InGame::Overlay::OverlayManager_MenuState::Inventory);
    }
    if (((!::ProjectZ::InGame::Map::Camera::get_ClassicMode()) && (((this->_currentMenuState == ::ProjectZ::InGame::Overlay::OverlayManager_MenuState::GameSequence) || disableInventory) || this->DisableInventoryToggle)))
    {
        (::ProjectZ::InGame::Map::MapManager::CameraOffset = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    }
    if ((this->_currentMenuState == ::ProjectZ::InGame::Overlay::OverlayManager_MenuState::None))
    {
        this->TextboxOverlay->Update();
        if (::ProjectZ::InGame::Things::GameSettings::TriggersScale)
        {
            this->ButtonScaleChange();
        }
    }
    else
    {
        if ((this->_currentMenuState == ::ProjectZ::InGame::Overlay::OverlayManager_MenuState::Menu))
        {
            (::ProjectZ::Game1::UpdateGame = false);
        }
        else
        {
            if ((this->_currentMenuState == ::ProjectZ::InGame::Overlay::OverlayManager_MenuState::Inventory))
            {
                (::ProjectZ::Game1::UpdateGame = false);
                if (this->_isChanging)
                {
                    (this->_changeCount += (static_cast<float>((this->_updateInventory ? 1 : -1)) * ::ProjectZ::Game1::DeltaTime));
                    if (((this->_changeCount >= 125.0f) || (this->_changeCount < 0.0f)))
                    {
                        (this->_isChanging = false);
                        (this->_changeCount = static_cast<float>((this->_updateInventory ? 125 : 0)));
                        (this->_updateInventory = (!this->_updateInventory));
                    }
                }
                else
                {
                    if ((::ProjectZ::InGame::Controls::ControlHandler::ButtonPressed(::ProjectZ::InGame::Controls::CButtons::Select, false) && (!this->TextboxOverlay->IsOpen)))
                    {
                        this->ToggleInventoryMap();
                    }
                    if (this->_updateInventory)
                    {
                        this->_inventoryOverlay->UpdateMenu();
                    }
                    (this->_mapOverlay->IsSelected = (!this->_updateInventory));
                    this->_mapOverlay->Update();
                    this->TextboxOverlay->Update();
                    this->_dungeonOverlay->Update();
                }
            }
            else
            {
                if ((this->_currentMenuState == ::ProjectZ::InGame::Overlay::OverlayManager_MenuState::PhotoBook))
                {
                    (::ProjectZ::Game1::UpdateGame = false);
                    this->TextboxOverlay->Update();
                    if ((!this->TextboxOverlay->IsOpen))
                    {
                        this->_photoOverlay->Update();
                    }
                }
                else
                {
                    if ((this->_currentMenuState == ::ProjectZ::InGame::Overlay::OverlayManager_MenuState::GameSequence))
                    {
                        (::ProjectZ::Game1::ForceDialogUpdate = true);
                        (::ProjectZ::Game1::UpdateGame = false);
                        this->TextboxOverlay->Update();
                        this->_gameSequences->get_Item(this->_currentSequenceName)->Update();
                    }
                }
            }
        }
    }
    (this->DisableOverlayToggle = false);
    (this->DisableInventoryToggle = false);
}

auto ::ProjectZ::InGame::Overlay::OverlayManager::ResetGameScale() -> void {
    int32_t maxScale = (::ProjectZ::Game1::MaxGameScale + 1);
    (::ProjectZ::InGame::Things::GameSettings::GameScale = maxScale);
    (::ProjectZ::Game1::ScaleChanged = true);
}

auto ::ProjectZ::InGame::Overlay::OverlayManager::ChangeGameScale(::ProjectZ::InGame::Overlay::OverlayManager_GameScaleDirection scaleDirection) -> void {
    int32_t maxScale = (::ProjectZ::Game1::MaxGameScale + 1);
    int32_t curScale = ::ProjectZ::InGame::Things::GameSettings::GameScale;
    if ((::ProjectZ::InGame::Map::Camera::get_ClassicMode() && ::ProjectZ::InGame::Things::GameSettings::ClassicScaling))
    {
        return;
    }
    if ((::ProjectZ::InGame::Things::GameSettings::GameScale >= maxScale))
    {
        float gameScale = static_cast<float>(::Microsoft::Xna::Framework::MathHelper::Clamp(::System::Math::Min((::ProjectZ::Game1::WindowWidth / 160), (::ProjectZ::Game1::WindowHeight / 128)), 1, maxScale));
        (gameScale = (gameScale / 2.0f));
        (::ProjectZ::InGame::Things::GameSettings::GameScale = static_cast<int32_t>(::System::MathF::Ceiling(gameScale)));
    }
    int32_t newScale = (::ProjectZ::InGame::Things::GameSettings::GameScale + static_cast<int32_t>(scaleDirection));
#ifdef __3DS__
    // 3DS: no zooming out past 1x (400x240 game pixels on the top screen). The PC
    // version goes down to 1/5x, which would draw most of the island per frame.
    const int32_t minScale = 1;
#else
    const int32_t minScale = -3;
#endif
    if (((newScale >= minScale) && (newScale < maxScale)))
    {
        (::ProjectZ::InGame::Things::GameSettings::GameScale = newScale);
        (::ProjectZ::Game1::ScaleChanged = true);
    }
    else
    {
        (::ProjectZ::InGame::Things::GameSettings::GameScale = curScale);
    }
}

auto ::ProjectZ::InGame::Overlay::OverlayManager::ButtonScaleChange() -> void {
    if (this->_scaleButtonDown)
    {
        (this->_scaleButtonTimer += ::ProjectZ::Game1::DeltaTime);
    }
    if ((::ProjectZ::InGame::Things::GameSettings::SixButtons ? ::ProjectZ::InGame::Controls::ControlHandler::ButtonPressed(::ProjectZ::InGame::Controls::CButtons::LT, false) : ::ProjectZ::InGame::Controls::ControlHandler::ButtonPressed(::ProjectZ::InGame::Controls::CButtons::LB, false)))
    {
        this->ChangeGameScale(::ProjectZ::InGame::Overlay::OverlayManager_GameScaleDirection::Decrease);
        (this->_scaleButtonDown = true);
        (this->_scaleButtonTimer = -425.0f);
        (this->_scaleButtonPeriod = 75.0f);
    }
    if ((::ProjectZ::InGame::Things::GameSettings::SixButtons ? ::ProjectZ::InGame::Controls::ControlHandler::ButtonPressed(::ProjectZ::InGame::Controls::CButtons::RT, false) : ::ProjectZ::InGame::Controls::ControlHandler::ButtonPressed(::ProjectZ::InGame::Controls::CButtons::RB, false)))
    {
        this->ChangeGameScale(::ProjectZ::InGame::Overlay::OverlayManager_GameScaleDirection::Increase);
        (this->_scaleButtonDown = true);
        (this->_scaleButtonTimer = -425.0f);
        (this->_scaleButtonPeriod = 75.0f);
    }
    bool heldLeft = (::ProjectZ::InGame::Things::GameSettings::SixButtons ? ::ProjectZ::InGame::Controls::ControlHandler::ButtonDown(::ProjectZ::InGame::Controls::CButtons::LT) : ::ProjectZ::InGame::Controls::ControlHandler::ButtonDown(::ProjectZ::InGame::Controls::CButtons::LB));
    if (((this->_scaleButtonDown && (this->_scaleButtonTimer > this->_scaleButtonPeriod)) && heldLeft))
    {
        this->ChangeGameScale(::ProjectZ::InGame::Overlay::OverlayManager_GameScaleDirection::Decrease);
        (this->_scaleButtonTimer = 0.0f);
        (this->_scaleButtonCount++);
    }
    bool heldRight = (::ProjectZ::InGame::Things::GameSettings::SixButtons ? ::ProjectZ::InGame::Controls::ControlHandler::ButtonDown(::ProjectZ::InGame::Controls::CButtons::RT) : ::ProjectZ::InGame::Controls::ControlHandler::ButtonDown(::ProjectZ::InGame::Controls::CButtons::RB));
    if (((this->_scaleButtonDown && (this->_scaleButtonTimer > this->_scaleButtonPeriod)) && heldRight))
    {
        this->ChangeGameScale(::ProjectZ::InGame::Overlay::OverlayManager_GameScaleDirection::Increase);
        (this->_scaleButtonTimer = 0.0f);
        (this->_scaleButtonCount++);
    }
    if ((::ProjectZ::InGame::Things::GameSettings::SixButtons ? (::ProjectZ::InGame::Controls::ControlHandler::ButtonDown(::ProjectZ::InGame::Controls::CButtons::RT) && ::ProjectZ::InGame::Controls::ControlHandler::ButtonDown(::ProjectZ::InGame::Controls::CButtons::LT)) : (::ProjectZ::InGame::Controls::ControlHandler::ButtonDown(::ProjectZ::InGame::Controls::CButtons::RB) && ::ProjectZ::InGame::Controls::ControlHandler::ButtonDown(::ProjectZ::InGame::Controls::CButtons::LB))))
    {
        this->ResetGameScale();
    }
    (this->_scaleButtonPeriod = ([&]() -> float {  auto __t1 = this->_scaleButtonCount; {  if ((__t1 < 5)) return 75.0f; } {  if ((__t1 < 8)) return 60.0f; } {  if ((__t1 < 12)) return 55.0f; } {  if ((__t1 < 15)) return 40.0f; } {  if ((__t1 < 18)) return 25.0f; } {  if ((__t1 < 21)) return 10.0f; } {  if ((__t1 >= 24)) return 5.0f; } {  if (true) return this->_scaleButtonPeriod; } return ::System::switch_fail<float>(); }()));
    if ((::ProjectZ::InGame::Things::GameSettings::SixButtons ? (::ProjectZ::InGame::Controls::ControlHandler::ButtonReleased(::ProjectZ::InGame::Controls::CButtons::LT) || ::ProjectZ::InGame::Controls::ControlHandler::ButtonReleased(::ProjectZ::InGame::Controls::CButtons::RT)) : (::ProjectZ::InGame::Controls::ControlHandler::ButtonReleased(::ProjectZ::InGame::Controls::CButtons::LB) || ::ProjectZ::InGame::Controls::ControlHandler::ButtonReleased(::ProjectZ::InGame::Controls::CButtons::RB))))
    {
        (this->_scaleButtonDown = false);
        (this->_scaleButtonTimer = 0.0f);
        (this->_scaleButtonCount = 0);
    }
}

auto ::ProjectZ::InGame::Overlay::OverlayManager::TryGetMapTeleportTarget(::Microsoft::Xna::Framework::Point node, ::Microsoft::Xna::Framework::Vector2& target) -> bool {
    (target = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    if (((!::ProjectZ::InGame::Map::MapManager::ObjLink->Map->IsOverworld) || (::ProjectZ::InGame::Things::GameSettings::MapTeleport == 0)))
    {
        return false;
    }
    ::System::ValueTuple<int32_t, ::Microsoft::Xna::Framework::Vector2> data{};
    if ((!this->TeleportMap->TryGetValue(node, data)))
    {
        return false;
    }
    int32_t level = (data).Item1;
    if ((level == 0))
    {
        if (((!::ProjectZ::InGame::Map::MapManager::ObjLink->ManboTeleport) || (::ProjectZ::InGame::Things::GameSettings::MapTeleport < 2)))
        {
            return false;
        }
        (target = (data).Item2);
        return true;
    }
    if (((level >= 1) && (level <= 8)))
    {
        bool dungeonsEnabled = (((::ProjectZ::InGame::Things::GameSettings::MapTeleport == 1) || (::ProjectZ::InGame::Things::GameSettings::MapTeleport == 3)) || ((::ProjectZ::InGame::Things::GameSettings::MapTeleport == 2) && ::ProjectZ::InGame::Map::MapManager::ObjLink->ManboTeleport));
        if ((!dungeonsEnabled))
        {
            return false;
        }
        ::ProjectZ::InGame::Things::GameItemCollected* instrument = ::ProjectZ::Game1::GameManager->GetItem(::System::String::Concat(__S(113), ::System::ToStr((level - 1))));
        if (((static_cast<::System::Object*>(instrument) == static_cast<::System::Object*>(nullptr)) || (instrument->Count < 1)))
        {
            return false;
        }
        (target = (data).Item2);
        return true;
    }
    if (((level >= 100) && (level <= 103)))
    {
        int32_t id = (level - 100);
        bool teleportersEnabled = (((::ProjectZ::InGame::Things::GameSettings::MapTeleport == 1) || (::ProjectZ::InGame::Things::GameSettings::MapTeleport == 3)) || ((::ProjectZ::InGame::Things::GameSettings::MapTeleport == 2) && ::ProjectZ::InGame::Map::MapManager::ObjLink->ManboTeleport));
        if ((!teleportersEnabled))
        {
            return false;
        }
        if (!::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(::System::String::Concat(__S(198), ::System::ToStr(id))), __S(73)))
        {
            return false;
        }
        (target = (data).Item2);
        return true;
    }
    return false;
}

auto ::ProjectZ::InGame::Overlay::OverlayManager::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    this->InGameHud->DrawTop(spriteBatch, this->_hudPercentage, ((1.0f - this->_hudPercentage) * this->HudTransparency));
    this->AchievementOverlay->Draw(spriteBatch);
    this->TextboxOverlay->DrawTop(spriteBatch);
    if ((this->_fadeAnimationPercentage > 0.0f))
    {
        if (((this->_currentMenuState == ::ProjectZ::InGame::Overlay::OverlayManager_MenuState::Inventory) || (this->_lastMenuState == ::ProjectZ::InGame::Overlay::OverlayManager_MenuState::Inventory)))
        {
            float menuY = ((25.0f * this->_scale) * (1.0f - this->_fadeAnimationPercentage));
            ::Microsoft::Xna::Framework::Color menuColor = (::Microsoft::Xna::Framework::Color::get_White() * this->_fadeAnimationPercentage);
            int32_t dungeonOffset = int32_t{};
            if ((!::ProjectZ::Game1::GameManager->MapManager->CurrentMap->IsDungeon))
            {
                (dungeonOffset = static_cast<int32_t>(((static_cast<float>((this->_margin + (this->_dungeonSize).X)) * this->_scale) / 2.0f)));
            }
            else
            {
                (dungeonOffset = static_cast<int32_t>(::System::Math::Clamp(((static_cast<float>((this->_margin + (this->_dungeonSize).X)) * this->_scale) / 2.0f), -16.0f, static_cast<float>(::System::Math::Max(-16, (((::ProjectZ::Game1::WindowWidth - this->_overlayWidth) / 2) - 8))))));
            }
            spriteBatch->Draw(static_cast<::Microsoft::Xna::Framework::Graphics::Texture2D*>(this->_menuRenderTarget2D), ::Microsoft::Xna::Framework::Rectangle((static_cast<int32_t>((this->_menuPosition).X) + dungeonOffset), static_cast<int32_t>(((this->_menuPosition).Y - menuY)), this->_overlayWidth, this->_overlayHeight), menuColor);
        }
        else
        {
            if (((this->_currentMenuState == ::ProjectZ::InGame::Overlay::OverlayManager_MenuState::PhotoBook) || (this->_lastMenuState == ::ProjectZ::InGame::Overlay::OverlayManager_MenuState::PhotoBook)))
            {
                this->_photoOverlay->Draw(spriteBatch, this->_fadeAnimationPercentage);
            }
            else
            {
                if (((this->_currentMenuState == ::ProjectZ::InGame::Overlay::OverlayManager_MenuState::GameSequence) || (this->_lastMenuState == ::ProjectZ::InGame::Overlay::OverlayManager_MenuState::GameSequence)))
                {
                    this->_gameSequences->get_Item(this->_currentSequenceName)->Draw(spriteBatch, this->_fadeAnimationPercentage);
                }
            }
        }
        if ((this->_currentMenuState == ::ProjectZ::InGame::Overlay::OverlayManager_MenuState::Inventory))
        {
            ::System::String* mapStart = __S(0);
            if ((::ProjectZ::InGame::Controls::ControlHandler::LastKeyboardDown && (::ProjectZ::InGame::Controls::ControlHandler::ButtonDictionary->get_Item(::ProjectZ::InGame::Controls::CButtons::Select)->Keys->get_Length() > 0)))
            {
                (mapStart = ::System::Obj_ToString(::ProjectZ::InGame::Controls::ControlHandler::ButtonDictionary->get_Item(::ProjectZ::InGame::Controls::CButtons::Select)->Keys->at(0)));
            }
            if (((!::ProjectZ::InGame::Controls::ControlHandler::LastKeyboardDown) && (::ProjectZ::InGame::Controls::ControlHandler::ButtonDictionary->get_Item(::ProjectZ::InGame::Controls::CButtons::Select)->Buttons->get_Length() > 0)))
            {
                (mapStart = ::ProjectZ::InGame::Controls::ControlHandler::GetButtonName(::ProjectZ::InGame::Controls::ControlHandler::ButtonDictionary->get_Item(::ProjectZ::InGame::Controls::CButtons::Select)->Buttons->at(0)));
            }
            ::System::String* mapString = ::System::String::Concat(::System::String::Concat(mapStart, __S(61)), ::ProjectZ::Game1::LanguageManager->GetString((this->_updateInventory ? __S(214) : __S(215)), __S(38), false, false));
            ::Microsoft::Xna::Framework::Vector2 mapDrawPos = ::Microsoft::Xna::Framework::Vector2((8.0f * this->_scale), (static_cast<float>(::ProjectZ::Game1::WindowHeight) - (16.0f * this->_scale)));
            ::ProjectZ::InGame::Graphics::DrawHelper::DrawString_SpriteBatch_s_Vector2_Color_f_Vector2_f_SpriteEffects_f(spriteBatch, mapString, mapDrawPos, (::ProjectZ::InGame::Interface::InterfaceElement::MainTextColor * this->_fadeAnimationPercentage), 0.0f, ::Microsoft::Xna::Framework::Vector2::get_Zero(), this->_scale, static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0), 0.0f);
            ::Microsoft::Xna::Framework::Point nodeSelected = this->_mapOverlay->get_SelectionPosition();
            ::Microsoft::Xna::Framework::Vector2 __t1{};
            if (((!this->_updateInventory) && this->TryGetMapTeleportTarget(nodeSelected, __t1)))
            {
                int32_t dungeonLevel = ((this->TeleportMap->get_Item(nodeSelected)).Item1 - 1);
                ::ProjectZ::InGame::Things::GameItemCollected* hasInstrument = ::ProjectZ::Game1::GameManager->GetItem(::System::String::Concat(__S(113), ::System::ToStr(dungeonLevel)));
                if (((dungeonLevel < 99) && ((static_cast<::System::Object*>(hasInstrument) == static_cast<::System::Object*>(nullptr)) || (hasInstrument->Count < 1))))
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
                ::Microsoft::Xna::Framework::Vector2 teleDrawPos = ::Microsoft::Xna::Framework::Vector2((static_cast<float>(::ProjectZ::Game1::WindowWidth) - (((teleTextSize).X + 6.0f) * this->_scale)), (static_cast<float>(::ProjectZ::Game1::WindowHeight) - (16.0f * this->_scale)));
                ::ProjectZ::InGame::Graphics::DrawHelper::DrawString_SpriteBatch_s_Vector2_Color_f_Vector2_f_SpriteEffects_f(spriteBatch, teleString, teleDrawPos, (::ProjectZ::InGame::Interface::InterfaceElement::MainTextColor * this->_fadeAnimationPercentage), 0.0f, ::Microsoft::Xna::Framework::Vector2::get_Zero(), this->_scale, static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0), 0.0f);
            }
        }
    }
}

auto ::ProjectZ::InGame::Overlay::OverlayManager::EnsureMenuRenderTarget() -> void {
    if (((this->_overlayWidth <= 0) || (this->_overlayHeight <= 0)))
    {
        return;
    }
    if (((((static_cast<::System::Object*>(this->_menuRenderTarget2D) == static_cast<::System::Object*>(nullptr)) || this->_menuRenderTarget2D->get_IsDisposed()) || (this->_menuRenderTarget2D->get_Width() != this->_overlayWidth)) || (this->_menuRenderTarget2D->get_Height() != this->_overlayHeight)))
    {
        {
            try
            {
                { auto __t1 = this->_menuRenderTarget2D; if (__t1 != nullptr) { __t1->Dispose(); } };
                (this->_menuRenderTarget2D = ::System::gc_new<::Microsoft::Xna::Framework::Graphics::RenderTarget2D>(::ProjectZ::Game1::Graphics->get_GraphicsDevice(), ::System::Math::Max(1, this->_overlayWidth), ::System::Math::Max(1, this->_overlayHeight)));
            }
            catch (::System::Exception* ex)
            {
                {
                    ::System::Diagnostics::Debug::WriteLine(::System::String::Concat({__S(217), ex->get_Message()}));
                    (this->_menuRenderTarget2D = static_cast<::Microsoft::Xna::Framework::Graphics::RenderTarget2D*>(nullptr));
                }
            }
        }
    }
}

auto ::ProjectZ::InGame::Overlay::OverlayManager::DrawRenderTarget(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    if (((this->_fadeAnimationPercentage > 0.0f) && ((this->_currentMenuState == ::ProjectZ::InGame::Overlay::OverlayManager_MenuState::GameSequence) || (this->_lastMenuState == ::ProjectZ::InGame::Overlay::OverlayManager_MenuState::GameSequence))))
    {
        this->_gameSequences->get_Item(this->_currentSequenceName)->DrawRT(spriteBatch);
    }
    if ((this->_currentMenuState == ::ProjectZ::InGame::Overlay::OverlayManager_MenuState::Inventory))
    {
        this->EnsureMenuRenderTarget();
        if ((static_cast<::System::Object*>(this->_menuRenderTarget2D) == static_cast<::System::Object*>(nullptr)))
        {
            return;
        }
        this->_mapOverlay->DrawRenderTarget(spriteBatch);
        this->_inventoryOverlay->DrawRT(spriteBatch);
        this->_dungeonOverlay->DrawOnRenderTarget(spriteBatch);
        ::ProjectZ::Game1::Graphics->get_GraphicsDevice()->SetRenderTarget(this->_menuRenderTarget2D);
        ::ProjectZ::Game1::Graphics->get_GraphicsDevice()->Clear(::Microsoft::Xna::Framework::Color::get_Transparent());
        this->DrawInventory(spriteBatch);
    }
}

auto ::ProjectZ::InGame::Overlay::OverlayManager::UpdateRenderTarget() -> void {
    this->EnsureMenuRenderTarget();
    this->_inventoryOverlay->UpdateRenderTarget();
    this->_mapOverlay->UpdateRenderTarget();
    this->_dungeonOverlay->UpdateRenderTarget();
    this->UpdateOverlayDimensions();
}

auto ::ProjectZ::InGame::Overlay::OverlayManager::DisposeRenderTargets() -> void {
    {
        try
        {
            { auto __t1 = this->_inventoryOverlay; if (__t1 != nullptr) { __t1->DisposeRenderTargets(); } };
            { auto __t2 = this->_mapOverlay; if (__t2 != nullptr) { __t2->DisposeRenderTargets(); } };
            { auto __t3 = this->_dungeonOverlay; if (__t3 != nullptr) { __t3->DisposeRenderTargets(); } };
            { auto __t4 = this->_menuRenderTarget2D; if (__t4 != nullptr) { __t4->Dispose(); } };
            (this->_menuRenderTarget2D = static_cast<::Microsoft::Xna::Framework::Graphics::RenderTarget2D*>(nullptr));
        }
        catch (...)
        {
            {
            }
        }
    }
}

auto ::ProjectZ::InGame::Overlay::OverlayManager::UpdateOverlayDimensions() -> void {
    if ((this->inventory_scale_override > 0.0f))
    {
        (this->_scale = this->inventory_scale_override);
    }
    else
    {
        (this->_scale = static_cast<float>(::ProjectZ::Game1::UiScale));
    }
    (this->_recInventory = ::Microsoft::Xna::Framework::Rectangle(0, 0, static_cast<int32_t>((static_cast<float>((this->_inventorySize).X) * this->_scale)), static_cast<int32_t>((static_cast<float>((this->_inventorySize).Y) * this->_scale))));
    (this->_recMap = ::Microsoft::Xna::Framework::Rectangle(static_cast<int32_t>(((static_cast<float>((this->_recInventory).get_Right()) - (6.0f * this->_scale)) - (static_cast<float>((this->_mapSize).X) * this->_scale))), static_cast<int32_t>(((static_cast<float>((this->_recInventory).get_Bottom()) - (6.0f * this->_scale)) - (static_cast<float>((this->_mapSize).Y) * this->_scale))), static_cast<int32_t>((static_cast<float>((this->_mapSize).X) * this->_scale)), static_cast<int32_t>((static_cast<float>((this->_mapSize).Y) * this->_scale))));
    (this->_recMapCenter = ::Microsoft::Xna::Framework::Rectangle(static_cast<int32_t>((static_cast<float>(((this->_recInventory).Width / 2)) - (static_cast<float>(((this->_mapSize).X / 2)) * this->_scale))), static_cast<int32_t>((static_cast<float>(((this->_recInventory).Height / 2)) - (static_cast<float>(((this->_mapSize).Y / 2)) * this->_scale))), static_cast<int32_t>((static_cast<float>((this->_mapSize).X) * this->_scale)), static_cast<int32_t>((static_cast<float>((this->_mapSize).Y) * this->_scale))));
    (this->_recDungeon = ::Microsoft::Xna::Framework::Rectangle(static_cast<int32_t>((static_cast<float>((this->_recInventory).get_Right()) + (static_cast<float>(this->_margin) * this->_scale))), static_cast<int32_t>((static_cast<float>((this->_recInventory).get_Bottom()) - (static_cast<float>((this->_dungeonSize).Y) * this->_scale))), static_cast<int32_t>((static_cast<float>((this->_dungeonSize).X) * this->_scale)), static_cast<int32_t>((static_cast<float>((this->_dungeonSize).Y) * this->_scale))));
}

auto ::ProjectZ::InGame::Overlay::OverlayManager::DrawInventory(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    this->UpdateOverlayDimensions();
    spriteBatch->Begin(static_cast<::Microsoft::Xna::Framework::Graphics::SpriteSortMode>(1), static_cast<::Microsoft::Xna::Framework::Graphics::BlendState*>(nullptr), ::Microsoft::Xna::Framework::Graphics::SamplerState::PointClamp, static_cast<::Microsoft::Xna::Framework::Graphics::DepthStencilState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::RasterizerState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::Effect*>(nullptr), ::System::Nullable<::Microsoft::Xna::Framework::Matrix>{});
    float percentage = ((::System::MathF::Sin((-1.5707964f + ((this->_changeCount / 125.0f) * 3.1415927f))) * 0.5f) + 0.5f);
    this->_inventoryOverlay->Draw(spriteBatch, this->_recInventory, (::Microsoft::Xna::Framework::Color::get_White() * (1.0f - percentage)));
    spriteBatch->End();
    ::Microsoft::Xna::Framework::Rectangle mapRectangle = ::Microsoft::Xna::Framework::Rectangle(static_cast<int32_t>(::Microsoft::Xna::Framework::MathHelper::Lerp(static_cast<float>((this->_recMap).X), static_cast<float>((this->_recMapCenter).X), percentage)), static_cast<int32_t>(::Microsoft::Xna::Framework::MathHelper::Lerp(static_cast<float>((this->_recMap).Y), static_cast<float>((this->_recMapCenter).Y), percentage)), (this->_recMap).Width, (this->_recMap).Height);
    this->_mapOverlay->Draw(spriteBatch, mapRectangle, ::Microsoft::Xna::Framework::Color::get_White(), ::System::Nullable<::Microsoft::Xna::Framework::Matrix>());
    spriteBatch->Begin(static_cast<::Microsoft::Xna::Framework::Graphics::SpriteSortMode>(1), static_cast<::Microsoft::Xna::Framework::Graphics::BlendState*>(nullptr), ::Microsoft::Xna::Framework::Graphics::SamplerState::PointClamp, static_cast<::Microsoft::Xna::Framework::Graphics::DepthStencilState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::RasterizerState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::Effect*>(nullptr), ::System::Nullable<::Microsoft::Xna::Framework::Matrix>());
    this->_dungeonOverlay->Draw(spriteBatch, this->_recDungeon, (::Microsoft::Xna::Framework::Color::get_White() * (1.0f - percentage)));
    spriteBatch->End();
}

auto ::ProjectZ::InGame::Overlay::OverlayManager::UpdateInventoryButtons(bool sixButtons) -> void {
    this->_inventoryOverlay->UpdateButtonLayout(sixButtons);
}

auto ::ProjectZ::InGame::Overlay::OverlayManager::ResolutionChanged() -> void {
    { auto __t1 = this->TextboxOverlay; if (__t1 != nullptr) { __t1->ResolutionChange(); } };
    { auto __t2 = this->InGameHud; if (__t2 != nullptr) { __t2->ResolutionChange(); } };
    { auto __t3 = this->_inventoryOverlay; if (__t3 != nullptr) { __t3->ResolutionChanged(); } };
    { auto __t4 = this->_dungeonOverlay; if (__t4 != nullptr) { __t4->ResolutionChanged(); } };
    ((this->_blurRectangle->Rectangle).Width = ::ProjectZ::Game1::WindowWidth);
    ((this->_blurRectangle->Rectangle).Height = ::ProjectZ::Game1::WindowHeight);
    if ((this->inventory_scale_override > 0.0f))
    {
        (this->_scale = this->inventory_scale_override);
    }
    else
    {
        (this->_scale = static_cast<float>(::ProjectZ::Game1::UiScale));
    }
    (this->_overlayWidth = static_cast<int32_t>((static_cast<float>((this->_overlaySize).X) * this->_scale)));
    (this->_overlayHeight = static_cast<int32_t>((static_cast<float>((this->_overlaySize).Y) * this->_scale)));
    (this->_menuPosition = ::Microsoft::Xna::Framework::Vector2(static_cast<float>(((::ProjectZ::Game1::WindowWidth / 2) - (this->_overlayWidth / 2))), static_cast<float>(((::ProjectZ::Game1::WindowHeight / 2) - (this->_overlayHeight / 2)))));
    this->EnsureMenuRenderTarget();
}

auto ::ProjectZ::InGame::Overlay::OverlayManager::OpenPhotoOverlay() -> void {
    this->_photoOverlay->OnOpen();
    ::ProjectZ::Game1::GameManager->StartDialogPath(__S(218));
    this->SetState(::ProjectZ::InGame::Overlay::OverlayManager_MenuState::PhotoBook);
}

auto ::ProjectZ::InGame::Overlay::OverlayManager::StartSequence(::System::String* name) -> void {
    if ((!this->_gameSequences->ContainsKey(name)))
    {
        return;
    }
    (this->_currentSequenceName = name);
    this->_gameSequences->get_Item(this->_currentSequenceName)->OnStart();
    this->SetState(::ProjectZ::InGame::Overlay::OverlayManager_MenuState::GameSequence);
}

auto ::ProjectZ::InGame::Overlay::OverlayManager::GetCurrentGameSequence() -> ::ProjectZ::InGame::Overlay::Sequences::GameSequence* {
    if ((!::System::String::op_Equality(this->_currentSequenceName, static_cast<::System::String*>(nullptr)) && this->_gameSequences->ContainsKey(this->_currentSequenceName)))
    {
        return this->_gameSequences->get_Item(this->_currentSequenceName);
    }
    return static_cast<::ProjectZ::InGame::Overlay::Sequences::GameSequence*>(nullptr);
}

auto ::ProjectZ::InGame::Overlay::OverlayManager::ToggleInventoryMap() -> void {
    (this->_isChanging = true);
    if ((!this->_mapOpened))
    {
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(39), true, 1.0f, 0.0f, false, 0.0f);
    }
    (this->_mapOpened = (!this->_mapOpened));
}

auto ::ProjectZ::InGame::Overlay::OverlayManager::UpdateCameraAndAnimation() -> bool {
    return (((this->_currentMenuState != ::ProjectZ::InGame::Overlay::OverlayManager_MenuState::Inventory) && this->TextboxOverlay->IsOpen) || (this->_currentMenuState == ::ProjectZ::InGame::Overlay::OverlayManager_MenuState::GameSequence));
}

auto ::ProjectZ::InGame::Overlay::OverlayManager::HideHud(bool hidden) -> void {
    (this->_hideHud = hidden);
}

auto ::ProjectZ::InGame::Overlay::OverlayManager::UpdateFade() -> void {
    if (this->_fading)
    {
        (this->_fadeCount += static_cast<double>((::ProjectZ::Game1::DeltaTime * static_cast<float>(this->_fadeDir))));
        if (((this->_fadeCount <= 0.0) || (this->_fadeCount >= static_cast<double>(this->_fadeTime))))
        {
            (this->_fading = false);
            (this->_fadeCount = static_cast<double>(::Microsoft::Xna::Framework::MathHelper::Clamp(static_cast<float>(this->_fadeCount), 0.0f, static_cast<float>(this->_fadeTime))));
        }
    }
    float darkness = (::ProjectZ::InGame::Things::GameSettings::DisableUiBlur ? 0.65f : 0.5f);
    float fadePercentage = (static_cast<float>(this->_fadeCount) / static_cast<float>(this->_fadeTime));
    (this->_fadeAnimationPercentage = static_cast<float>(::System::Math::Sin((1.5707963267948966 * static_cast<double>(fadePercentage)))));
    (this->_blurRectangle->BackgroundColor = ((::Microsoft::Xna::Framework::Color::get_Black() * darkness) * this->_fadeAnimationPercentage));
    (this->_blurRectangle->BlurColor = (this->_overlayFadeColor * this->_fadeAnimationPercentage));
    if ((((this->_fadeAnimationPercentage <= 0.0f) && !::System::String::op_Equality(this->_currentSequenceName, static_cast<::System::String*>(nullptr))) && (this->_currentMenuState == ::ProjectZ::InGame::Overlay::OverlayManager_MenuState::None)))
    {
        (this->_currentSequenceName = static_cast<::System::String*>(nullptr));
    }
    if (((this->TextboxOverlay->IsOpen || (this->_currentMenuState != ::ProjectZ::InGame::Overlay::OverlayManager_MenuState::None)) || this->_hideHud))
    {
        (this->_hudState = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::MoveToTarget_f_f_f(this->_hudState, 1.0f, (0.1f * ::ProjectZ::Game1::TimeMultiplier)));
    }
    else
    {
        if (((!::ProjectZ::Game1::GameManager->DialogIsRunning()) && (::ProjectZ::Game1::UpdateGame || ::ProjectZ::Game1::ForceDialogUpdate)))
        {
            (this->_hudState = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::MoveToTarget_f_f_f(this->_hudState, 0.0f, (0.1f * ::ProjectZ::Game1::TimeMultiplier)));
        }
    }
    (this->_hudPercentage = static_cast<float>(::System::Math::Sin((1.5707963267948966 * static_cast<double>(this->_hudState)))));
}

auto ::ProjectZ::InGame::Overlay::OverlayManager::ToggleState(::ProjectZ::InGame::Overlay::OverlayManager_MenuState newState) -> void {
    if ((this->_currentMenuState == ::ProjectZ::InGame::Overlay::OverlayManager_MenuState::None))
    {
        this->SetState(newState);
    }
    else
    {
        (this->_mapOpened = false);
        this->CloseOverlay();
    }
}

auto ::ProjectZ::InGame::Overlay::OverlayManager::AndroidDpadSwapState(::ProjectZ::InGame::Overlay::OverlayManager_MenuState state) -> bool {
    if ((((state == ::ProjectZ::InGame::Overlay::OverlayManager_MenuState::Menu) || (state == ::ProjectZ::InGame::Overlay::OverlayManager_MenuState::Inventory)) || (state == ::ProjectZ::InGame::Overlay::OverlayManager_MenuState::PhotoBook)))
    {
        return true;
    }
    if (((state == ::ProjectZ::InGame::Overlay::OverlayManager_MenuState::GameSequence) && ::System::String::op_Equality(this->_currentSequenceName, __S(201))))
    {
        return true;
    }
    return false;
}

auto ::ProjectZ::InGame::Overlay::OverlayManager::SetState(::ProjectZ::InGame::Overlay::OverlayManager_MenuState newState) -> void {
    if ((this->TextboxOverlay->IsOpen || this->DisableOverlayToggle))
    {
        return;
    }
    if (((newState == ::ProjectZ::InGame::Overlay::OverlayManager_MenuState::Inventory) || (newState == ::ProjectZ::InGame::Overlay::OverlayManager_MenuState::Menu)))
    {
        ::ProjectZ::Game1::AudioManager->PauseSoundEffects();
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(219), true, 1.0f, 0.0f, false, 0.0f);
    }
    if ((newState == ::ProjectZ::InGame::Overlay::OverlayManager_MenuState::Inventory))
    {
        (this->_isChanging = false);
        (this->_changeCount = 0.0f);
        (this->_updateInventory = true);
        this->_mapOverlay->OnFocus();
        this->_dungeonOverlay->OnFocus();
    }
    else
    {
        if ((newState == ::ProjectZ::InGame::Overlay::OverlayManager_MenuState::Menu))
        {
            if ((!::ProjectZ::Game1::UiPageManager->RestoreMenuStack(static_cast<::System::Collections::Generic::Dictionary<::System::String*, ::System::Object*>*>(nullptr), ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::TopToBottom, ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::TopToBottom)))
            {
                ::ProjectZ::Game1::UiPageManager->ChangePage_Type_Dictionaryso_TransitionAnimation_TransitionAnimation(::System::TypeOf<::ProjectZ::InGame::Pages::GameMenuPage>(), static_cast<::System::Collections::Generic::Dictionary<::System::String*, ::System::Object*>*>(nullptr), ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::TopToBottom, ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::TopToBottom);
            }
            ::ProjectZ::InGame::Interface::InterfacePage* achievementsPage{};
            if (::ProjectZ::Game1::UiPageManager->InsideElement->TryGetValue(::System::TypeOf<::ProjectZ::InGame::Pages::AchievementsPage>(), achievementsPage))
            {
                ::ProjectZ::InGame::Pages::AchievementsPage* AchievementsPage = ::System::cast<::ProjectZ::InGame::Pages::AchievementsPage>(achievementsPage);
                AchievementsPage->RefreshAchievedStates();
            }
        }
    }
    (this->_fading = true);
    (this->_fadeDir = 1);
    (this->_lastMenuState = this->_currentMenuState);
    (this->_currentMenuState = newState);
    if ((::ProjectZ::Game1::get_PlatformInput()->get_HasTouchInput() && this->AndroidDpadSwapState(newState)))
    {
        ::ProjectZ::InGame::Controls::VirtualController::Initialize(::ProjectZ::Game1::WindowWidth, ::ProjectZ::Game1::WindowHeight, ::System::Nullable<bool>((bool)(true)));
    }
}

auto ::ProjectZ::InGame::Overlay::OverlayManager::CloseOverlay() -> void {
    if ((this->_currentMenuState == ::ProjectZ::InGame::Overlay::OverlayManager_MenuState::Menu))
    {
        ::ProjectZ::Game1::UiPageManager->SaveMenuStack();
    }
    if (((this->_currentMenuState == ::ProjectZ::InGame::Overlay::OverlayManager_MenuState::Inventory) || (this->_currentMenuState == ::ProjectZ::InGame::Overlay::OverlayManager_MenuState::Menu)))
    {
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(220), true, 1.0f, 0.0f, false, 0.0f);
    }
    if ((::ProjectZ::Game1::get_PlatformInput()->get_HasTouchInput() && this->AndroidDpadSwapState(this->_currentMenuState)))
    {
        ::ProjectZ::InGame::Controls::VirtualController::Initialize(::ProjectZ::Game1::WindowWidth, ::ProjectZ::Game1::WindowHeight, ::System::Nullable<bool>((bool)(false)));
    }
    (this->_fading = true);
    (this->_fadeDir = -1);
    (this->_lastMenuState = this->_currentMenuState);
    (this->_currentMenuState = ::ProjectZ::InGame::Overlay::OverlayManager_MenuState::None);
    ::ProjectZ::Base::InputHandler::ResetInputState();
    ::ProjectZ::Game1::UiPageManager->PopAllPages(::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::TopToBottom, ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::TopToBottom);
    ::ProjectZ::Game1::AudioManager->ContinueSoundEffects();
}

auto ::ProjectZ::InGame::Overlay::OverlayManager::MenuIsOpen() -> bool {
    return (this->_currentMenuState == ::ProjectZ::InGame::Overlay::OverlayManager_MenuState::Menu);
}

auto ::ProjectZ::InGame::Overlay::OverlayManager::get_InventoryState() -> bool {
    return (this->_currentMenuState == ::ProjectZ::InGame::Overlay::OverlayManager_MenuState::Inventory);
}

auto ::ProjectZ::InGame::Overlay::OverlayManager::get_Scale() -> float {
    return this->_scale;
}

auto ::ProjectZ::InGame::Overlay::OverlayManager::get_UserCustomAlpha() -> bool {
    return this->inv_override_opaque_alpha;
}

auto ::ProjectZ::InGame::Overlay::OverlayManager::get_MapFreeNavigation() -> bool {
    return this->map_free_navigation;
}


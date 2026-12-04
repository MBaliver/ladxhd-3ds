// Generated. Do not edit.
#include "types_impl.h"
// ---- UiTextInput.cs
auto ::ProjectZ::Base::UI::UiTextInput::__ctor(::Microsoft::Xna::Framework::Rectangle rectangle, ::Microsoft::Xna::Framework::Graphics::SpriteFont* font, float maxLength, ::System::String* elementId, ::System::String* screen, ::System::Delegate<void(::ProjectZ::Base::UI::UiElement*)>* update, ::System::Delegate<void(::ProjectZ::Base::UI::UiElement*)>* onTextUpdate) -> ::ProjectZ::Base::UI::UiTextInput* {
    this->_strValue = __S(0);
    this->_selectionStart = -1;
    this->_selectionEnd = -1;
    this->_buttonResetTime = 35;
    this->_buttonResetInitTime = 250;
    this->::ProjectZ::Base::UI::UiElement::__ctor(elementId, screen);
    (this->Rectangle = rectangle);
    (this->UpdateFunction = update);
    (this->_onTextUpdate = onTextUpdate);
    (this->MaxLength = maxLength);
    (this->Font = font);
    (this->_fontSize = font->MeasureString(__S(17)));
    (this->_maxCharacterCount = static_cast<int32_t>((static_cast<float>(((rectangle).Width - 10)) / (this->_fontSize).X)));
    return this;
}

auto ::ProjectZ::Base::UI::UiTextInput::Update() -> void {
    this->::ProjectZ::Base::UI::UiElement::Update();
    (this->_cursorCounter += ::ProjectZ::Game1::DeltaTime);
    if ((((((::ProjectZ::Base::InputHandler::KeyDown(static_cast<::Microsoft::Xna::Framework::Input::Keys>(37)) || ::ProjectZ::Base::InputHandler::KeyDown(static_cast<::Microsoft::Xna::Framework::Input::Keys>(39))) || ::ProjectZ::Base::InputHandler::KeyDown(static_cast<::Microsoft::Xna::Framework::Input::Keys>(38))) || ::ProjectZ::Base::InputHandler::KeyDown(static_cast<::Microsoft::Xna::Framework::Input::Keys>(40))) || ::ProjectZ::Base::InputHandler::KeyDown(static_cast<::Microsoft::Xna::Framework::Input::Keys>(8))) || ::ProjectZ::Base::InputHandler::KeyDown(static_cast<::Microsoft::Xna::Framework::Input::Keys>(46))))
    {
        (this->_buttonDownCounter -= ::ProjectZ::Game1::DeltaTime);
    }
    else
    {
        (this->_buttonDownCounter = static_cast<float>(this->_buttonResetInitTime));
    }
    if ((!this->Selected))
    {
        return;
    }
    ::Microsoft::Xna::Framework::Vector2 mousePosition = (::ProjectZ::Base::InputHandler::MousePosition()).ToVector2();
    int32_t newCursorIndex = this->SetCursor(mousePosition);
    bool mouseReleased = ::ProjectZ::Base::InputHandler::MouseLeftReleased();
    if (::ProjectZ::Base::InputHandler::MouseLeftPressed_0())
    {
        if (((this->_lastMouseClick < (::ProjectZ::Game1::TotalGameTime - 550.0)) || (newCursorIndex != this->_cursorIndex)))
        {
            (this->_mouseSelecting = false);
            (this->_lastMouseClick = ::ProjectZ::Game1::TotalGameTime);
            (this->_cursorIndex = newCursorIndex);
            (this->_selectionStart = -1);
        }
        else
        {
            (this->_selectionStart = this->CursorPositionSkip(-1));
            (this->_selectionEnd = this->CursorPositionSkip(1));
            (this->_cursorIndex = this->_selectionEnd);
        }
    }
    else
    {
        if ((::ProjectZ::Base::InputHandler::MouseLeftDown_0() && (this->_mouseSelecting || ((this->_selectionStart == -1) && (newCursorIndex != this->_cursorIndex)))))
        {
            (this->_mouseSelecting = true);
            (this->_selectionStart = ::System::Math::Min(this->_cursorIndex, newCursorIndex));
            (this->_selectionEnd = ::System::Math::Max(this->_cursorIndex, newCursorIndex));
        }
    }
    if ((this->_mouseSelecting && ::ProjectZ::Base::InputHandler::MouseLeftReleased()))
    {
        (this->_mouseSelecting = false);
        (this->_cursorIndex = newCursorIndex);
    }
    ::System::String* inputString = ::ProjectZ::Base::InputHandler::ReturnCharacter();
    if (((static_cast<float>(this->_strValue->get_Length()) < this->MaxLength) && !::System::String::op_Equality(inputString, __S(0))))
    {
        if ((this->_selectionStart != -1))
        {
            this->DeleteSelection();
        }
        (this->_strValue = ::System::String::Concat(::System::String::Concat(this->_strValue->Substring(0, this->_cursorIndex), inputString), this->_strValue->Substring(this->_cursorIndex, (this->_strValue->get_Length() - this->_cursorIndex))));
        (this->_cursorIndex++);
    }
    if ((((::ProjectZ::Base::InputHandler::KeyPressed(static_cast<::Microsoft::Xna::Framework::Input::Keys>(8)) || (::ProjectZ::Base::InputHandler::KeyDown(static_cast<::Microsoft::Xna::Framework::Input::Keys>(8)) && (this->_buttonDownCounter <= 0.0f))) && (this->_strValue->get_Length() > 0)) && (this->_cursorIndex > 0)))
    {
        if ((this->_selectionStart != -1))
        {
            this->DeleteSelection();
        }
        else
        {
            (this->_strValue = this->_strValue->Remove((this->_cursorIndex - 1), 1));
            (this->_cursorIndex--);
        }
        (this->_buttonDownCounter += static_cast<float>(this->_buttonResetTime));
        (this->_cursorCounter = 0.0f);
    }
    if (((::ProjectZ::Base::InputHandler::KeyPressed(static_cast<::Microsoft::Xna::Framework::Input::Keys>(46)) || (::ProjectZ::Base::InputHandler::KeyDown(static_cast<::Microsoft::Xna::Framework::Input::Keys>(46)) && (this->_buttonDownCounter <= 0.0f))) && (this->_strValue->get_Length() > 0)))
    {
        if ((this->_selectionStart != -1))
        {
            this->DeleteSelection();
        }
        else
        {
            if ((this->_cursorIndex < this->_strValue->get_Length()))
            {
                (this->_strValue = this->_strValue->Remove(this->_cursorIndex, 1));
            }
        }
        (this->_buttonDownCounter += static_cast<float>(this->_buttonResetTime));
        (this->_cursorCounter = 0.0f);
    }
    if (::ProjectZ::Base::InputHandler::KeyPressed(static_cast<::Microsoft::Xna::Framework::Input::Keys>(38)))
    {
        (this->_cursorIndex = 0);
        (this->_cursorCounter = 0.0f);
    }
    if (::ProjectZ::Base::InputHandler::KeyDown(static_cast<::Microsoft::Xna::Framework::Input::Keys>(40)))
    {
        (this->_cursorIndex = this->_strValue->get_Length());
        (this->_cursorCounter = 0.0f);
    }
    if ((::ProjectZ::Base::InputHandler::KeyPressed(static_cast<::Microsoft::Xna::Framework::Input::Keys>(37)) || (::ProjectZ::Base::InputHandler::KeyDown(static_cast<::Microsoft::Xna::Framework::Input::Keys>(37)) && (this->_buttonDownCounter <= 0.0f))))
    {
        if (::ProjectZ::Base::InputHandler::KeyDown(static_cast<::Microsoft::Xna::Framework::Input::Keys>(162)))
        {
            (this->_cursorIndex = this->CursorPositionSkip(-1));
        }
        else
        {
            this->MoveCursor(-1);
        }
        if ((!::ProjectZ::Base::InputHandler::KeyDown(static_cast<::Microsoft::Xna::Framework::Input::Keys>(160))))
        {
            (this->_selectionStart = -1);
        }
        this->ResetCursorTimer();
    }
    if ((::ProjectZ::Base::InputHandler::KeyPressed(static_cast<::Microsoft::Xna::Framework::Input::Keys>(39)) || (::ProjectZ::Base::InputHandler::KeyDown(static_cast<::Microsoft::Xna::Framework::Input::Keys>(39)) && (this->_buttonDownCounter <= 0.0f))))
    {
        if (::ProjectZ::Base::InputHandler::KeyDown(static_cast<::Microsoft::Xna::Framework::Input::Keys>(162)))
        {
            (this->_cursorIndex = this->CursorPositionSkip(1));
        }
        else
        {
            this->MoveCursor(1);
        }
        if ((!::ProjectZ::Base::InputHandler::KeyDown(static_cast<::Microsoft::Xna::Framework::Input::Keys>(160))))
        {
            (this->_selectionStart = -1);
        }
        this->ResetCursorTimer();
    }
    if ((this->InputType == ::System::TypeOf<int32_t>()))
    {
        if (::ProjectZ::Base::InputHandler::MouseWheelDown())
        {
            this->AddValue(-1);
        }
        if (::ProjectZ::Base::InputHandler::MouseWheelUp())
        {
            this->AddValue(1);
        }
    }
    if ((this->InputType == ::System::TypeOf<bool>()))
    {
        if ((::ProjectZ::Base::InputHandler::MouseWheelDown() || ::ProjectZ::Base::InputHandler::MouseWheelUp()))
        {
            this->ToggleBool();
        }
    }
    (this->_cursorIndex = ::Microsoft::Xna::Framework::MathHelper::Clamp(this->_cursorIndex, 0, this->_strValue->get_Length()));
    ::ProjectZ::Base::InputHandler::ResetInputState();
    { auto __t1 = this->_onTextUpdate; if (__t1 != nullptr) { __t1->Invoke(static_cast<::ProjectZ::Base::UI::UiElement*>(this)); } };
}

auto ::ProjectZ::Base::UI::UiTextInput::DeleteSelection() -> void {
    (this->_strValue = this->_strValue->Remove(this->_selectionStart, (this->_selectionEnd - this->_selectionStart)));
    if ((this->_cursorIndex > this->_selectionStart))
    {
        (this->_cursorIndex -= (this->_selectionEnd - this->_selectionStart));
    }
    (this->_selectionStart = -1);
}

auto ::ProjectZ::Base::UI::UiTextInput::SetCursor(::Microsoft::Xna::Framework::Vector2 position) -> int32_t {
    ::Microsoft::Xna::Framework::Vector2 textPosition = this->GetTextPosition();
    int32_t posX = static_cast<int32_t>(((((position).X - (textPosition).X) + ((this->_fontSize).X / 2.0f)) / (this->_fontSize).X));
    int32_t posY = (static_cast<int32_t>(((position).Y - (textPosition).Y)) / static_cast<int32_t>((this->_fontSize).Y));
    int32_t xIndex = ::Microsoft::Xna::Framework::MathHelper::Clamp(posX, 0, this->_maxCharacterCount);
    int32_t yIndex = ::Microsoft::Xna::Framework::MathHelper::Clamp(posY, 0, this->_maxCharacterCount);
    int32_t positionIndex = (xIndex + (yIndex * this->_maxCharacterCount));
    (this->_cursorCounter = 0.0f);
    return ::Microsoft::Xna::Framework::MathHelper::Clamp(positionIndex, 0, this->_strValue->get_Length());
}

auto ::ProjectZ::Base::UI::UiTextInput::MoveCursor(int32_t offset) -> void {
    (this->_cursorIndex += offset);
}

auto ::ProjectZ::Base::UI::UiTextInput::ResetCursorTimer() -> void {
    (this->_buttonDownCounter += static_cast<float>(this->_buttonResetTime));
    (this->_cursorCounter = 0.0f);
}

auto ::ProjectZ::Base::UI::UiTextInput::CursorPositionSkip(int32_t direction) -> int32_t {
    if ((this->_strValue->get_Length() == 0))
    {
        return 0;
    }
    int32_t offset = ((direction < 0) ? -1 : 0);
    int32_t characterIndex = (this->_cursorIndex + offset);
    int32_t lastCharacter = -1;
    while (((0 <= characterIndex) && (characterIndex < this->_strValue->get_Length())))
    {
        int32_t characterType = this->GetCharacterType(this->_strValue->get_Chars(characterIndex));
        if ((((lastCharacter != -1) && (characterType != 0)) && (lastCharacter != characterType)))
        {
            (characterIndex -= offset);
            return characterIndex;
        }
        (lastCharacter = characterType);
        (characterIndex += direction);
    }
    return ((direction < 0) ? 0 : this->_strValue->get_Length());
}

auto ::ProjectZ::Base::UI::UiTextInput::GetCharacterType(char16_t character) -> int32_t {
    if ((static_cast<int32_t>(character) == 32))
    {
        return 0;
    }
    if ((((((97 <= static_cast<int32_t>(character)) && (static_cast<int32_t>(character) <= 122)) || ((65 <= static_cast<int32_t>(character)) && (static_cast<int32_t>(character) <= 90))) || ((48 <= static_cast<int32_t>(character)) && (static_cast<int32_t>(character) <= 57))) || (static_cast<int32_t>(character) == 95)))
    {
        return 1;
    }
    return 2;
}

auto ::ProjectZ::Base::UI::UiTextInput::AddValue(int32_t diff) -> void {
    ::System::Object* converted = this->ConvertToType();
    if ((converted == static_cast<::System::Object*>(nullptr)))
    {
        return;
    }
    int32_t intValue = (::System::unbox<int32_t>(converted) + diff);
    (this->_strValue = ::System::Prim<int32_t>::ToString(intValue));
}

auto ::ProjectZ::Base::UI::UiTextInput::ToggleBool() -> void {
    ::System::Object* converted = this->ConvertToType();
    if ((converted == static_cast<::System::Object*>(nullptr)))
    {
        return;
    }
    bool boolValue = (!::System::unbox<bool>(converted));
    (this->_strValue = ::System::Prim<bool>::ToString(boolValue));
}

auto ::ProjectZ::Base::UI::UiTextInput::ConvertToType() -> ::System::Object* {
    ::System::Object* output = static_cast<::System::Object*>(nullptr);
    if ((this->InputType == ::System::TypeOf<int32_t>()))
    {
        int32_t intResult{};
        ::System::Prim<int32_t>::TryParse(this->_strValue, intResult);
        (output = ::System::box<int32_t>(intResult));
    }
    else
    {
        if ((this->InputType == ::System::TypeOf<bool>()))
        {
            bool boolResult{};
            ::System::Prim<bool>::TryParse(this->_strValue, boolResult);
            (output = ::System::box<bool>(boolResult));
        }
    }
    return output;
}

auto ::ProjectZ::Base::UI::UiTextInput::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprWhite, this->Rectangle, this->BackgroundColor);
    this->set_Label(this->get_StrValue());
    if ((this->_maxCharacterCount >= 1))
    {
        int32_t breakCount = 1;
        int32_t length = this->get_Label()->get_Length();
        while ((length > this->_maxCharacterCount))
        {
            (length -= this->_maxCharacterCount);
            this->set_Label(this->get_Label()->Insert((((breakCount * this->_maxCharacterCount) + breakCount) - 1), __S(18)));
            (breakCount++);
        }
    }
    ::Microsoft::Xna::Framework::Vector2 textPosition = this->GetTextPosition();
    if ((this->Selected && (this->_selectionStart != -1)))
    {
        int32_t drawIndex = this->_selectionStart;
        while ((drawIndex < this->_selectionEnd))
        {
            int32_t drawIndexEnd = ::Microsoft::Xna::Framework::MathHelper::Min(((drawIndex + this->_maxCharacterCount) - (drawIndex % this->_maxCharacterCount)), this->_selectionEnd);
            ::Microsoft::Xna::Framework::Vector2 drawPosition = ::Microsoft::Xna::Framework::Vector2((static_cast<float>((drawIndex % this->_maxCharacterCount)) * (this->_fontSize).X), (static_cast<float>((drawIndex / this->_maxCharacterCount)) * (this->_fontSize).Y));
            spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprWhite, ::Microsoft::Xna::Framework::Rectangle(static_cast<int32_t>(((textPosition).X + (drawPosition).X)), static_cast<int32_t>(((textPosition).Y + (drawPosition).Y)), ((drawIndexEnd - drawIndex) * static_cast<int32_t>((this->_fontSize).X)), static_cast<int32_t>((this->_fontSize).Y)), ::Microsoft::Xna::Framework::Color::get_Blue());
            (drawIndex = drawIndexEnd);
        }
    }
    spriteBatch->DrawString(this->Font, this->get_Label(), textPosition, this->FontColor);
    if (((this->Selected && (::System::fmod_(this->_cursorCounter, 700.0f) < 350.0f)) && (this->_maxCharacterCount > 0)))
    {
        int32_t offset = (((this->_cursorIndex != 0) && ((this->_cursorIndex % this->_maxCharacterCount) == 0)) ? 1 : 0);
        ::Microsoft::Xna::Framework::Vector2 cursorPosition = ::Microsoft::Xna::Framework::Vector2((((textPosition).X + (static_cast<float>(((this->_cursorIndex % this->_maxCharacterCount) + (offset * this->_maxCharacterCount))) * (this->_fontSize).X)) - 3.0f), ((textPosition).Y + (static_cast<float>(((this->_cursorIndex / this->_maxCharacterCount) - offset)) * (this->_fontSize).Y)));
        spriteBatch->DrawString(this->Font, __S(9), cursorPosition, this->FontColor);
    }
}

auto ::ProjectZ::Base::UI::UiTextInput::GetTextPosition() -> ::Microsoft::Xna::Framework::Vector2 {
    ::System::String* label = ((this->get_Label()->get_Length() > 0) ? this->get_Label() : __S(7));
    return ::Microsoft::Xna::Framework::Vector2(static_cast<float>(((this->Rectangle).X + 5)), static_cast<float>(static_cast<int32_t>((static_cast<float>(((this->Rectangle).Y + ((this->Rectangle).Height / 2))) - ((this->Font->MeasureString(label)).Y / 2.0f)))));
}

auto ::ProjectZ::Base::UI::UiTextInput::get_StrValue() -> ::System::String* {
    return this->_strValue;
}

void ::ProjectZ::Base::UI::UiTextInput::set_StrValue(::System::String* value) {
    (this->_strValue = value);
    (this->_cursorIndex = this->get_StrValue()->get_Length());
    (this->_selectionStart = -1);
}

// ---- BossAnglerStone.cs
auto ::ProjectZ::InGame::GameObjects::Bosses::BossAnglerFishStone::__ctor(::ProjectZ::InGame::Map::Map* map, ::ProjectZ::InGame::GameObjects::Bosses::BossAnglerFish* owner, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Bosses::BossAnglerFishStone* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->_position = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->_owner = owner);
    ::ProjectZ::InGame::GameObjects::Base::Animator* animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(719), false);
    animator->Play_s(__S(196));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->_position, -8, -14, 16, 14, 8); (__t1->FieldRectangle = owner->get_Body()->FieldRectangle); (__t1->FieldLocked = false); (__t1->CollisionTypes = ::ProjectZ::InGame::Things::Values_CollisionTypes::None); return __t1; }()));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->_position);
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(animator, sprite, ::Microsoft::Xna::Framework::Vector2(-8.0f, -14.0f));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->_position, -6.0f, -12.0f, 12.0f, 12.0f, 8.0f);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->_position, -8.0f, -14.0f, 16.0f, 14.0f, 8.0f);
    ([&]() { auto __t2 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t3 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent* { auto __t4 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageBox, ::ProjectZ::InGame::Things::HitType::Enemy, 6); (__t4->OnDamagedPlayer = ([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)56, __t5, [__t5]() -> void { __t5->OnDamagedPlayer(); }); }())); return __t4; }())); this->AddComponent(__t2, __t3); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableBox, ([&]() { auto __t6 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)57, __t6, [__t6](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t6->OnHit(__a0, __a1, __a2, __a3, __a4); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t7 = this; return ::System::Delegate<void()>::Method((intptr_t)58, __t7, [__t7]() -> void { __t7->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent>())->__ctor(sprite, ::ProjectZ::InGame::Things::Values::LayerBottom)));
    this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossAnglerFishStone::Update() -> void {
    if (((this->_position->get_Y() + 6.0f) > static_cast<float>((this->Map->get_MapHeight() * 16))))
    {
        this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossAnglerFishStone::OnDamagedPlayer() -> void {
    if ((static_cast<::System::Object*>(this->_owner) != static_cast<::System::Object*>(nullptr)))
    {
        this->_owner->OnDamagedPlayer();
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossAnglerFishStone::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* originObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    return ::ProjectZ::InGame::Things::Values_HitCollision::RepellingParticle;
}

// ---- BossFinalBossWeapon.cs
auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBossWeapon::__ctor(::ProjectZ::InGame::Map::Map* map, ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss* owner, int32_t posX, int32_t posY, int32_t dir) -> ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBossWeapon* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-28, -28, 56, 56));
    (this->_owner = owner);
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(785), false));
    this->_animator->Play_s(::System::String::Concat(__S(899), ::System::ToStr(dir)));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animatorComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -5, -4, 10, 8, 8); (__t1->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_i_i(posX, posY))); (__t1->FieldLocked = false); (__t1->IgnoresZ = true); (__t1->IgnoreHoles = true); (__t1->CollisionTypes = ::ProjectZ::InGame::Things::Values_CollisionTypes::None); return __t1; }()));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateForward = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t3 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t2 = this; return ::System::Delegate<void()>::Method((intptr_t)233, __t2, [__t2]() -> void { __t2->UpdateForward(); }); }())); (__t3->Init = ([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)234, __t4, [__t4]() -> void { __t4->InitForward(); }); }())); return __t3; }());
    stateForward->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(1000, static_cast<::System::Delegate<void(double)>*>(nullptr), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(900), false);
            return;
        }), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateBackward = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t6 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)235, __t5, [__t5]() -> void { __t5->UpdateBackward(); }); }())); (__t6->Init = ([&]() { auto __t7 = this; return ::System::Delegate<void()>::Method((intptr_t)236, __t7, [__t7]() -> void { __t7->InitBackward(); }); }())); return __t6; }());
    this->_aiComponent->States->Add(__S(901), stateForward);
    this->_aiComponent->States->Add(__S(900), stateBackward);
    this->_aiComponent->ChangeState(__S(901), false);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t8 = this; return ::System::Delegate<void()>::Method((intptr_t)237, __t8, [__t8]() -> void { __t8->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animatorComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent>())->__ctor_DrawTemplate_i_CPosition(([&]() { auto __t9 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)238, __t9, [__t9](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t9->Draw(__a0); }); }()), ::ProjectZ::InGame::Things::Values::LayerBottom, this->EntityPosition)));
    this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBossWeapon::InitForward() -> void {
    ::Microsoft::Xna::Framework::Vector2 direction = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - this->EntityPosition->get_Position());
    if ((direction != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
    {
        (direction).Normalize();
        (this->_body->VelocityTarget = (direction * 1.25f));
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBossWeapon::UpdateForward() -> void {
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBossWeapon::InitBackward() -> void {
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBossWeapon::UpdateBackward() -> void {
    ::Microsoft::Xna::Framework::Vector2 direction = (::Microsoft::Xna::Framework::Vector2(this->_owner->EntityPosition->get_X(), (this->_owner->EntityPosition->get_Y() - 24.0f)) - this->EntityPosition->get_Position());
    if (((direction).Length() < 4.0f))
    {
        this->_owner->CatchWeapon();
        this->Despawn();
        return;
    }
    if ((direction != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
    {
        (direction).Normalize();
    }
    (this->_body->VelocityTarget = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::MoveToTarget_Vector2_Vector2_f(this->_body->VelocityTarget, (direction * 1.25f), (0.075f * ::ProjectZ::Game1::TimeMultiplier)));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBossWeapon::Update() -> void {
    (this->_soundCounter -= ::ProjectZ::Game1::DeltaTime);
    if ((this->_soundCounter < 0.0f))
    {
        (this->_soundCounter += 250.0f);
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(902), true, 1.0f, 0.0f, false, 0.0f);
    }
    ::Microsoft::Xna::Framework::Rectangle rectangle = this->_animator->CollisionRectangle;
    ::ProjectZ::Base::Box collisionBox0 = ::ProjectZ::Base::Box((this->EntityPosition->get_X() + static_cast<float>((rectangle).X)), (this->EntityPosition->get_Y() + static_cast<float>((rectangle).Y)), 0.0f, static_cast<float>((rectangle).Width), static_cast<float>((rectangle).Height), 8.0f);
    ::ProjectZ::Base::Box collisionBox1 = ::ProjectZ::Base::Box(((this->EntityPosition->get_X() - static_cast<float>((rectangle).X)) - static_cast<float>((rectangle).Width)), ((this->EntityPosition->get_Y() - static_cast<float>((rectangle).Y)) - static_cast<float>((rectangle).Height)), 0.0f, static_cast<float>((rectangle).Width), static_cast<float>((rectangle).Height), 8.0f);
    ::ProjectZ::Base::Box bodyBox = ::ProjectZ::InGame::Map::MapManager::ObjLink->get_Body()->BodyBox->Box;
    if (((collisionBox0).Intersects(bodyBox) || (collisionBox1).Intersects(bodyBox)))
    {
        if (::ProjectZ::InGame::Map::MapManager::ObjLink->HitPlayer_Box_HitType_i_f_i_d_b_b(collisionBox0, ::ProjectZ::InGame::Things::HitType::Enemy, 2, 1.75f, -1, 0.0, false, false))
        {
            (this->_owner->DealtPlayerDamage = true);
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBossWeapon::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    this->_sprite->Draw(spriteBatch);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBossWeapon::Despawn() -> void {
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
}

// ---- BossSlimeEelSpawn.cs
auto ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEelSpawn::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEelSpawn* {
    this->_sprite = ::System::Array<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite*>::New(20);
    this->_tailParts = ::System::Array<::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEelTail*>::New(5);
    this->_rotationDirection = 1;
    this->_tailIsMoving = true;
    this->_tailComeOut = true;
    this->_isVisible = false;
    this->DealtPlayerDamage = false;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(983));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEelSpawn::__ctor_Map_i_i_s(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* saveKey) -> ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEelSpawn* {
    this->_sprite = ::System::Array<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite*>::New(20);
    this->_tailParts = ::System::Array<::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEelTail*>::New(5);
    this->_rotationDirection = 1;
    this->_tailIsMoving = true;
    this->_tailComeOut = true;
    this->_isVisible = false;
    this->DealtPlayerDamage = false;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->_centerPosition = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((posX + 8)), static_cast<float>((posY + 8))));
    if (((!::System::String::IsNullOrWhiteSpace(saveKey)) && ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(saveKey), __S(73))))
    {
        this->SpawnHeart();
        this->SpawnHoles();
        (this->IsDead = true);
        return this;
    }
    (this->_sprite->at(0) = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_s_CPosition_Vector2(__S(984), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX - 8)), static_cast<float>((posY - 8)), 0.0f), ::Microsoft::Xna::Framework::Vector2::get_Zero()));
    (this->_sprite->at(1) = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_s_CPosition_Vector2(__S(984), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY - 8)), 0.0f), ::Microsoft::Xna::Framework::Vector2::get_Zero()));
    (this->_sprite->at(2) = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_s_CPosition_Vector2(__S(984), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX - 8)), static_cast<float>((posY + 8)), 0.0f), ::Microsoft::Xna::Framework::Vector2::get_Zero()));
    (this->_sprite->at(3) = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_s_CPosition_Vector2(__S(984), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 8)), 0.0f), ::Microsoft::Xna::Framework::Vector2::get_Zero()));
    (this->_sprite->at(4) = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_s_CPosition_Vector2(__S(985), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX - 8)), static_cast<float>((posY - 8)), 0.0f), ::Microsoft::Xna::Framework::Vector2::get_Zero()));
    (this->_sprite->at(5) = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_s_CPosition_Vector2(__S(985), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY - 8)), 0.0f), ::Microsoft::Xna::Framework::Vector2::get_Zero()));
    (this->_sprite->at(6) = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_s_CPosition_Vector2(__S(985), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX - 8)), static_cast<float>((posY + 8)), 0.0f), ::Microsoft::Xna::Framework::Vector2::get_Zero()));
    (this->_sprite->at(7) = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_s_CPosition_Vector2(__S(985), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 8)), 0.0f), ::Microsoft::Xna::Framework::Vector2::get_Zero()));
    (this->_sprite->at(8) = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_s_CPosition_Vector2(__S(986), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX - 40)), static_cast<float>((posY - 56)), 0.0f), ::Microsoft::Xna::Framework::Vector2::get_Zero()));
    (this->_sprite->at(9) = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_s_CPosition_Vector2(__S(986), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 24)), static_cast<float>((posY - 56)), 0.0f), ::Microsoft::Xna::Framework::Vector2::get_Zero()));
    (this->_sprite->at(10) = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_s_CPosition_Vector2(__S(986), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX - 40)), static_cast<float>((posY + 56)), 0.0f), ::Microsoft::Xna::Framework::Vector2::get_Zero()); (__t1->SpriteEffect = static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(2)); return __t1; }()));
    (this->_sprite->at(11) = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_s_CPosition_Vector2(__S(986), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 24)), static_cast<float>((posY + 56)), 0.0f), ::Microsoft::Xna::Framework::Vector2::get_Zero()); (__t2->SpriteEffect = static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(2)); return __t2; }()));
    (this->_sprite->at(12) = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* { auto __t3 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_s_CPosition_Vector2(__S(987), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX - 40)), static_cast<float>((posY - 72)), 0.0f), ::Microsoft::Xna::Framework::Vector2::get_Zero()); (__t3->SpriteEffect = static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(2)); return __t3; }()));
    (this->_sprite->at(13) = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* { auto __t4 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_s_CPosition_Vector2(__S(987), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 24)), static_cast<float>((posY - 72)), 0.0f), ::Microsoft::Xna::Framework::Vector2::get_Zero()); (__t4->SpriteEffect = static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(2)); return __t4; }()));
    (this->_sprite->at(14) = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_s_CPosition_Vector2(__S(987), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX - 40)), static_cast<float>((posY + 72)), 0.0f), ::Microsoft::Xna::Framework::Vector2::get_Zero()));
    (this->_sprite->at(15) = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_s_CPosition_Vector2(__S(987), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 24)), static_cast<float>((posY + 72)), 0.0f), ::Microsoft::Xna::Framework::Vector2::get_Zero()));
    (this->_sprite->at(16) = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_s_CPosition_Vector2(__S(987), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX - 40)), static_cast<float>((posY - 56)), 0.0f), ::Microsoft::Xna::Framework::Vector2::get_Zero()));
    (this->_sprite->at(17) = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_s_CPosition_Vector2(__S(987), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 24)), static_cast<float>((posY - 56)), 0.0f), ::Microsoft::Xna::Framework::Vector2::get_Zero()));
    (this->_sprite->at(18) = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* { auto __t5 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_s_CPosition_Vector2(__S(987), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX - 40)), static_cast<float>((posY + 56)), 0.0f), ::Microsoft::Xna::Framework::Vector2::get_Zero()); (__t5->SpriteEffect = static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(2)); return __t5; }()));
    (this->_sprite->at(19) = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* { auto __t6 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_s_CPosition_Vector2(__S(987), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 24)), static_cast<float>((posY + 56)), 0.0f), ::Microsoft::Xna::Framework::Vector2::get_Zero()); (__t6->SpriteEffect = static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(2)); return __t6; }()));
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 64)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-80, -120, 160, 128));
    (this->_fieldRectangle = this->Map->GetField_i_i_i(posX, posY, 16));
    (this->_rotationSpeed = 0.02617994f);
    (this->_slimeEel = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEel>())->__ctor(map, this->_centerPosition, this, saveKey));
    map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_slimeEel));
    {
        int32_t i = 0;
        for (; (i < this->_tailParts->get_Length()); (i++))
        {
            int32_t spriteIndex = ((i < 4) ? 1 : 2);
            if ((i == 0))
            {
                (spriteIndex = 0);
            }
            (this->_tailParts->at(i) = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEelTail>())->__ctor_Map_BossSlimeEelSpawn_Vector2_i_HitTemplate(map, this, this->_centerPosition, spriteIndex, static_cast<::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>*>(nullptr)));
            map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_tailParts->at(i)));
        }
    }
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateHidden = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t7 = this; return ::System::Delegate<void()>::Method((intptr_t)371, __t7, [__t7]() -> void { __t7->UpdateHidden(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateSpawn = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t8 = this; return ::System::Delegate<void()>::Method((intptr_t)372, __t8, [__t8]() -> void { __t8->UpdateSpawn(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateIdle = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t9 = this; return ::System::Delegate<void()>::Method((intptr_t)373, __t9, [__t9]() -> void { __t9->UpdateIdle(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateDespawn = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t10 = this; return ::System::Delegate<void()>::Method((intptr_t)374, __t10, [__t10]() -> void { __t10->UpdateDespawn(); }); }()));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->States->Add(__S(759), stateHidden);
    this->_aiComponent->States->Add(__S(752), stateSpawn);
    this->_aiComponent->States->Add(__S(96), stateIdle);
    this->_aiComponent->States->Add(__S(758), stateDespawn);
    this->_aiComponent->ChangeState(__S(759), false);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t11 = this; return ::System::Delegate<void()>::Method((intptr_t)375, __t11, [__t11]() -> void { __t11->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent>())->__ctor_DrawTemplate_i_CPosition(([&]() { auto __t12 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)376, __t12, [__t12](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t12->Draw(__a0); }); }()), ::ProjectZ::InGame::Things::Values::LayerBottom, this->EntityPosition)));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEelSpawn::Update() -> void {
    if (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Body()->IsAbsorbed)
    {
        (this->DealtPlayerDamage = true);
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEelSpawn::SetTailState(float tailState) -> void {
    (this->_tailComeOut = false);
    (this->_tailState = tailState);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEelSpawn::ToDespawn() -> void {
    this->_aiComponent->ChangeState(__S(758), false);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEelSpawn::ChangeRotation() -> void {
    (this->_rotationDirection = (-this->_rotationDirection));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEelSpawn::SetTailIsMoving(bool isMoving) -> void {
    (this->_tailComeOut = true);
    (this->_tailIsMoving = isMoving);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEelSpawn::UpdateHidden() -> void {
    if ((this->_fieldRectangle).Contains(::ProjectZ::InGame::Map::MapManager::ObjLink->get_CenterPosition()))
    {
        ::ProjectZ::Game1::GameManager->StartDialogPath(__S(988));
        this->_aiComponent->ChangeState(__S(752), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEelSpawn::UpdateSpawn() -> void {
    (this->_spawnCounter += ::ProjectZ::Game1::DeltaTime);
    int32_t spawnTime = 900;
    int32_t endTime = (5500 + (spawnTime * 4));
    if (((this->_spawnState == ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEelSpawn_SpawnState::Shake) || (this->_spawnState == ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEelSpawn_SpawnState::FloorBreak)))
    {
        (this->_shakeSoundCounter -= ::ProjectZ::Game1::DeltaTime);
        if ((this->_shakeSoundCounter < 0.0f))
        {
            (this->_shakeSoundCounter += 2000.0f);
            if ((this->_spawnState == ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEelSpawn_SpawnState::Shake))
            {
                ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(989), true, 1.0f, 0.0f, false, 0.0f);
            }
            if ((this->_spawnState == ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEelSpawn_SpawnState::FloorBreak))
            {
                ::ProjectZ::Game1::AudioManager->StopSoundEffect(__S(989));
                ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(990), true, 1.0f, 0.0f, false, 0.0f);
            }
        }
    }
    if (((this->_spawnState == ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEelSpawn_SpawnState::Init) && (this->_spawnCounter > 1000.0f)))
    {
        (this->_spawnState = ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEelSpawn_SpawnState::Shake);
        if (::ProjectZ::InGame::Things::GameSettings::ScreenShake)
        {
            ::ProjectZ::Game1::GameManager->ShakeScreen(2000, 0.0f, 2.0f, 0.0f, 12.5f, 1, 1);
        }
    }
    else
    {
        if (((this->_spawnState == ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEelSpawn_SpawnState::Shake) && (this->_spawnCounter > 2000.0f)))
        {
            (this->_spawnState = ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEelSpawn_SpawnState::FloorBreak);
            {
                int32_t i = 0;
                for (; (i < 4); (i++))
                {
                    (this->_sprite->at((4 + i))->IsVisible = false);
                }
            }
        }
        else
        {
            if (((this->_spawnState == ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEelSpawn_SpawnState::FloorBreak) && (this->_spawnCounter > 3000.0f)))
            {
                (this->_spawnState = ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEelSpawn_SpawnState::FloorGone);
                {
                    int32_t i = 0;
                    for (; (i < 4); (i++))
                    {
                        (this->_sprite->at(i)->IsVisible = false);
                    }
                }
                (this->_isVisible = true);
                this->SpawnStonesCenter();
                this->SpawnHoles();
            }
            else
            {
                if (((this->_spawnState == ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEelSpawn_SpawnState::FloorGone) && (this->_spawnCounter > 5500.0f)))
                {
                    (this->_spawnState = ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEelSpawn_SpawnState::Wall0);
                    (this->_sprite->at(16)->IsVisible = false);
                    this->_slimeEel->SpawnAttack(0);
                    this->SpawnStonesWall((static_cast<int32_t>((this->_centerPosition).X) - 32), (static_cast<int32_t>((this->_centerPosition).Y) - 56), 1);
                }
                else
                {
                    if (((this->_spawnState == ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEelSpawn_SpawnState::Wall0) && (this->_spawnCounter > 6000.0f)))
                    {
                        (this->_spawnState = ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEelSpawn_SpawnState::ShakeEnd);
                    }
                    else
                    {
                        if (((this->_spawnState == ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEelSpawn_SpawnState::ShakeEnd) && (this->_spawnCounter > static_cast<float>((5500 + spawnTime)))))
                        {
                            (this->_spawnState = ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEelSpawn_SpawnState::Wall1);
                            (this->_sprite->at(17)->IsVisible = false);
                            this->_slimeEel->SpawnAttack(1);
                            this->SpawnStonesWall((static_cast<int32_t>((this->_centerPosition).X) + 32), (static_cast<int32_t>((this->_centerPosition).Y) - 56), 1);
                        }
                        else
                        {
                            if (((this->_spawnState == ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEelSpawn_SpawnState::Wall1) && (this->_spawnCounter > static_cast<float>((5500 + (spawnTime * 2))))))
                            {
                                (this->_spawnState = ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEelSpawn_SpawnState::Wall2);
                                (this->_sprite->at(18)->IsVisible = false);
                                this->_slimeEel->SpawnAttack(2);
                                this->SpawnStonesWall((static_cast<int32_t>((this->_centerPosition).X) - 32), (static_cast<int32_t>((this->_centerPosition).Y) + 48), -1);
                            }
                            else
                            {
                                if (((this->_spawnState == ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEelSpawn_SpawnState::Wall2) && (this->_spawnCounter > static_cast<float>((5500 + (spawnTime * 3))))))
                                {
                                    (this->_spawnState = ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEelSpawn_SpawnState::Wall3);
                                    (this->_sprite->at(19)->IsVisible = false);
                                    this->_slimeEel->SpawnAttack(3);
                                    this->SpawnStonesWall((static_cast<int32_t>((this->_centerPosition).X) + 32), (static_cast<int32_t>((this->_centerPosition).Y) + 48), -1);
                                }
                                else
                                {
                                    if (((this->_spawnState == ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEelSpawn_SpawnState::Wall3) && (this->_spawnCounter > static_cast<float>(endTime))))
                                    {
                                        this->_aiComponent->ChangeState(__S(96), false);
                                        this->_slimeEel->ToSpawned();
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    if (this->_isVisible)
    {
        (this->_tailState += (::ProjectZ::Game1::TimeMultiplier * 0.025f));
        if ((this->_tailState > 1.0f))
        {
            (this->_tailState = 1.0f);
        }
        (this->_rotation = ((-::System::MathF::Sin(((((this->_spawnCounter - 3000.0f) / static_cast<float>((endTime - 3000))) * 3.1415927f) * 7.0f))) * 0.35f));
    }
    this->UpdateTail();
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEelSpawn::SpawnStonesCenter() -> void {
    this->SpawnStoneLine((static_cast<int32_t>((this->_centerPosition).X) - 10), (static_cast<int32_t>((this->_centerPosition).Y) - 12), -1.0f);
    this->SpawnStoneLine((static_cast<int32_t>((this->_centerPosition).X) - 4), (static_cast<int32_t>((this->_centerPosition).Y) - 12), -0.25f);
    this->SpawnStoneLine((static_cast<int32_t>((this->_centerPosition).X) + 4), (static_cast<int32_t>((this->_centerPosition).Y) - 12), 0.25f);
    this->SpawnStoneLine((static_cast<int32_t>((this->_centerPosition).X) + 10), (static_cast<int32_t>((this->_centerPosition).Y) - 12), 1.0f);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEelSpawn::SpawnStoneLine(int32_t posX, int32_t posY, float dir) -> void {
    float randomOffset0 = (static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(80, 120)) / 100.0f);
    float randomOffset1 = (static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(80, 120)) / 100.0f);
    float randomOffset2 = (static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(80, 120)) / 100.0f);
    ::ProjectZ::InGame::GameObjects::Things::ObjSmallStone* stone0 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSmallStone>())->__ctor(this->Map, posX, posY, 0, (::Microsoft::Xna::Framework::Vector3((dir * 0.35f), -0.25f, 1.25f) * randomOffset0), true, 0);
    ::ProjectZ::InGame::GameObjects::Things::ObjSmallStone* stone1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSmallStone>())->__ctor(this->Map, posX, (posY + 6), 0, (::Microsoft::Xna::Framework::Vector3((dir * 0.35f), 0.0f, 1.25f) * randomOffset1), true, 0);
    ::ProjectZ::InGame::GameObjects::Things::ObjSmallStone* stone2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSmallStone>())->__ctor(this->Map, posX, (posY + 12), 0, (::Microsoft::Xna::Framework::Vector3((dir * 0.35f), 0.25f, 1.25f) * randomOffset2), true, 0);
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(stone0));
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(stone1));
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(stone2));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEelSpawn::SpawnStonesWall(int32_t posX, int32_t posY, int32_t dir) -> void {
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(333), true, 1.0f, 0.0f, false, 0.0f);
    float randomOffset0 = (static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(90, 110)) / 100.0f);
    float randomOffset1 = (static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(90, 110)) / 100.0f);
    float randomOffset2 = (static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(90, 110)) / 100.0f);
    float randomOffset3 = (static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(90, 110)) / 100.0f);
    ::ProjectZ::InGame::GameObjects::Things::ObjSmallStone* stone0 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSmallStone>())->__ctor(this->Map, (posX - 5), (posY + (2 * dir)), 0, (::Microsoft::Xna::Framework::Vector3(-0.15f, (0.95f * static_cast<float>(dir)), 0.85f) * randomOffset0), true, 0);
    ::ProjectZ::InGame::GameObjects::Things::ObjSmallStone* stone1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSmallStone>())->__ctor(this->Map, (posX - 7), posY, 0, (::Microsoft::Xna::Framework::Vector3(-0.45f, (0.75f * static_cast<float>(dir)), 0.85f) * randomOffset1), true, 0);
    ::ProjectZ::InGame::GameObjects::Things::ObjSmallStone* stone2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSmallStone>())->__ctor(this->Map, (posX + 5), (posY + (2 * dir)), 0, (::Microsoft::Xna::Framework::Vector3(0.15f, (0.95f * static_cast<float>(dir)), 0.85f) * randomOffset2), true, 0);
    ::ProjectZ::InGame::GameObjects::Things::ObjSmallStone* stone3 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSmallStone>())->__ctor(this->Map, (posX + 7), posY, 0, (::Microsoft::Xna::Framework::Vector3(0.45f, (0.75f * static_cast<float>(dir)), 0.85f) * randomOffset3), true, 0);
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(stone0));
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(stone1));
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(stone2));
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(stone3));
    if (::ProjectZ::InGame::Things::GameSettings::ExScreenShake)
    {
        ::ProjectZ::Game1::GameManager->ShakeScreen(250, 0.0f, 1.0f, 0.0f, 8.0f, 1, 1);
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEelSpawn::SpawnHoles() -> void {
    {
        int32_t i = 0;
        for (; (i < 4); (i++))
        {
            ::ProjectZ::InGame::GameObjects::Things::ObjHole* hole = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjHole>())->__ctor_Map_i_i_i_i_Rectangle_i_i_i(this->Map, ((static_cast<int32_t>((this->_centerPosition).X) - 16) + ((i % 2) * 16)), ((static_cast<int32_t>((this->_centerPosition).Y) - 16) + ((i / 2) * 16)), 16, 16, ::Microsoft::Xna::Framework::Rectangle::get_Empty(), 0, 0, 0);
            this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(hole));
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEelSpawn::UpdateDespawn() -> void {
    (this->_tailState -= (::ProjectZ::Game1::TimeMultiplier * 0.025f));
    if ((this->_tailState <= 0.0f))
    {
        (this->_tailState = 0.0f);
        (this->_isVisible = false);
    }
    this->UpdateTail();
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEelSpawn::UpdateIdle() -> void {
    if (this->_tailIsMoving)
    {
        (this->_rotation += ((::ProjectZ::Game1::TimeMultiplier * this->_rotationSpeed) * static_cast<float>(this->_rotationDirection)));
    }
    if (this->_tailComeOut)
    {
        (this->_tailState += (::ProjectZ::Game1::TimeMultiplier * 0.025f));
        if ((this->_tailState > 1.0f))
        {
            (this->_tailState = 1.0f);
        }
    }
    this->UpdateTail();
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEelSpawn::UpdateTail() -> void {
    float tailLength = (this->_tailState * 47.0f);
    int32_t parts = (static_cast<int32_t>((tailLength / 10.0f)) + 1);
    if ((!this->_isVisible))
    {
        (parts = 0);
    }
    (this->_tailIndex = (5 - parts));
    {
        int32_t i = 0;
        for (; (i < (5 - parts)); (i++))
        {
            this->_tailParts->at(i)->SetActive(false);
        }
    }
    ::Microsoft::Xna::Framework::Vector2 lastPosition = ::Microsoft::Xna::Framework::Vector2::get_Zero();
    {
        int32_t i = 0;
        for (; (i < parts); (i++))
        {
            int32_t index_ = ((5 - parts) + i);
            this->_tailParts->at(index_)->SetActive(true);
            float dist = ((tailLength - static_cast<float>((((parts - 1) - i) * 10))) / 47.0f);
            float mult = (dist * dist);
            float rotation = (this->_rotation - ((::System::MathF::Sin((3.1415927f + (this->_rotation * 2.0f))) * 0.75f) * mult));
            ::Microsoft::Xna::Framework::Vector2 newPosition = (::Microsoft::Xna::Framework::Vector2(::System::MathF::Sin(rotation), (-::System::MathF::Cos(rotation))) * (tailLength - static_cast<float>((((parts - 1) - i) * 10))));
            if ((i > 0))
            {
                ::Microsoft::Xna::Framework::Vector2 direction = (newPosition - lastPosition);
                (direction).Normalize();
                (newPosition = (lastPosition + (direction * 10.0f)));
            }
            (lastPosition = newPosition);
            this->_tailParts->at(index_)->EntityPosition->Set_Vector2((this->_centerPosition + newPosition));
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEelSpawn::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    {
        int32_t i = 0;
        for (; (i < this->_sprite->get_Length()); (i++))
        {
            this->_sprite->at(i)->Draw(spriteBatch);
        }
    }
    if (this->_isVisible)
    {
        {
            int32_t i = this->_tailIndex;
            for (; (i < this->_tailParts->get_Length()); (i++))
            {
                this->_tailParts->at(i)->get_Sprite()->Draw(spriteBatch);
            }
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEelSpawn::SpawnHeart() -> void {
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjItem>())->__ctor_Map_i_i_s_s_s_s_b(this->Map, (static_cast<int32_t>((this->_centerPosition).X) - 8), (static_cast<int32_t>((this->_centerPosition).Y) - 32), __S(691), __S(979), __S(438), static_cast<::System::String*>(nullptr), false)));
}

// ---- EnemyBloober.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBloober::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyBloober* {
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::Bloober;
    this->_dropIndex = 2;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1065));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBloober::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyBloober* {
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::Bloober;
    this->_dropIndex = 2;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->ResetPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -16, 16, 16));
    (this->CanReset = true);
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)507, __t1, [__t1]() -> void { __t1->Reset(); }); }()));
    (this->_startPosition = this->EntityPosition->get_Position());
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1066), false));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition);
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, sprite, ::Microsoft::Xna::Framework::Vector2(-8.0f, -16.0f));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -6, -13, 12, 10, 8); (__t2->MoveCollision = ([&]() { auto __t3 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)508, __t3, [__t3](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t3->OnCollision(__a0); }); }())); (__t2->CollisionTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(1048577)); (__t2->AvoidTypes = ::ProjectZ::InGame::Things::Values_CollisionTypes::NPCWall); (__t2->Gravity2DWater = 0.035f); (__t2->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_i_i(posX, posY))); (__t2->DeepWaterOffset = -9); return __t2; }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateUp = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)509, __t4, [__t4]() -> void { __t4->UpdateUp(); }); }()));
    stateUp->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)510, __t5, [__t5]() -> void { __t5->ToMoveDown(); }); }()), 650, 750)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateDown = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)511, __t6, [__t6]() -> void { __t6->UpdateDown(); }); }()));
    stateDown->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(([&]() { auto __t7 = this; return ::System::Delegate<void()>::Method((intptr_t)512, __t7, [__t7]() -> void { __t7->ToMoveUp(); }); }()), 550, 650)));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->States->Add(__S(1067), stateUp);
    this->_aiComponent->States->Add(__S(1068), stateDown);
    (this->_damageState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState* { auto __t8 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, this->_aiComponent, sprite, this->_lives, this->_dropIndex, true, true, 396); (__t8->HitMultiplierX = 2.0f); (__t8->HitMultiplierY = 2.0f); (__t8->FlameOffset = ::Microsoft::Xna::Framework::Point(0, 3)); (__t8->OnBurn = ([&]() { auto __t9 = this; return ::System::Delegate<void()>::Method((intptr_t)513, __t9, [__t9]() -> void { __t9->OnBurn(); }); }())); return __t8; }()));
    this->ToMoveUp();
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -3.0f, -8.0f, 0.0f, 6.0f, 6.0f, 4.0f, false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -7.0f, -14.0f, 0.0f, 14.0f, 12.0f, 8.0f, false);
    ([&]() { auto __t10 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t11 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* { auto __t13 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableBox, ([&]() { auto __t12 = this->_damageState; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)514, __t12, [__t12](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t12->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())); (__t13->BoomerangMultiplier = true); return __t13; }()))); this->AddComponent(__t10, __t11); }());
    ([&]() { auto __t14 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t15 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageBox, ::ProjectZ::InGame::Things::HitType::Enemy, 2))); this->AddComponent(__t14, __t15); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBloober::Reset() -> void {
    this->_animator->Continue();
    (this->_damageField->IsActive = true);
    (this->_hitComponent->IsActive = true);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBloober::ToMoveUp() -> void {
    ::Microsoft::Xna::Framework::Vector2 playerDistance = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - this->EntityPosition->get_Position());
    if (((playerDistance).Length() < 80.0f))
    {
        this->MoveTowardPosition(::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position(), 0.45f);
    }
    else
    {
        this->MoveTowardPosition(this->_startPosition, 0.25f);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBloober::MoveTowardPosition(::Microsoft::Xna::Framework::Vector2 position, float speed) -> void {
    if ((((this->EntityPosition->get_Y() - 6.0f) < (position).Y) && ((this->_body->LastVelocityCollision & ::ProjectZ::InGame::Things::Values_BodyCollision::Bottom) == static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0))))
    {
        this->_aiComponent->ChangeState(__S(1068), false);
        return;
    }
    this->_aiComponent->ChangeState(__S(1067), false);
    this->_animator->Play_s(__S(1069));
    int32_t dir = (((position).X < this->EntityPosition->get_X()) ? -1 : 1);
    ((this->_body->VelocityTarget).X = (static_cast<float>(dir) * speed));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBloober::UpdateUp() -> void {
    (this->_body->DisableVelocityTargetMultiplier = true);
    if (::System::Obj_HasFlag(this->_body->CurrentFieldState, ::ProjectZ::InGame::Map::MapStates_FieldStates::DeepWater))
    {
        ((this->_body->Velocity).Y = -0.65f);
    }
    else
    {
        this->ToMoveDown();
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBloober::ToMoveDown() -> void {
    this->_aiComponent->ChangeState(__S(1068), false);
    this->_animator->Play_s(__S(1070));
    ((this->_body->Velocity).X = (this->_body->VelocityTarget).X);
    ((this->_body->VelocityTarget).X = 0.0f);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBloober::OnBurn() -> void {
    this->_animator->Pause();
    (this->_damageField->IsActive = false);
    (this->_hitComponent->IsActive = false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBloober::UpdateDown() -> void {
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBloober::OnCollision(::ProjectZ::InGame::Things::Values_BodyCollision collision) -> void {
}

// ---- EnemyDarknutSpear.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyDarknutSpear::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyDarknutSpear* {
    this->_shotOffset = ::System::Array<::Microsoft::Xna::Framework::Vector2>::Of({::Microsoft::Xna::Framework::Vector2(-8.0f, -3.0f), ::Microsoft::Xna::Framework::Vector2(0.0f, -3.0f), ::Microsoft::Xna::Framework::Vector2(8.0f, -3.0f), ::Microsoft::Xna::Framework::Vector2(0.0f, 2.0f)});
    this->_moveSpeed = 0.5f;
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::DarknutSpear;
    this->_dropIndex = 4;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1134));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyDarknutSpear::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyDarknutSpear* {
    this->_shotOffset = ::System::Array<::Microsoft::Xna::Framework::Vector2>::Of({::Microsoft::Xna::Framework::Vector2(-8.0f, -3.0f), ::Microsoft::Xna::Framework::Vector2(0.0f, -3.0f), ::Microsoft::Xna::Framework::Vector2(8.0f, -3.0f), ::Microsoft::Xna::Framework::Vector2(0.0f, 2.0f)});
    this->_moveSpeed = 0.5f;
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::DarknutSpear;
    this->_dropIndex = 4;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->ResetPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -16, 16, 16));
    (this->CanReset = true);
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)658, __t1, [__t1]() -> void { __t1->Reset(); }); }()));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1135), false));
    this->_animator->Play_s(__S(1131));
    (this->_spearCooldown = 2000.0f);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition);
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, sprite, ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -7, -10, 14, 10, 8); (__t2->MoveCollision = ([&]() { auto __t3 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)659, __t3, [__t3](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t3->OnCollision(__a0); }); }())); (__t2->CollisionTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(1048593)); (__t2->AvoidTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(130)); (__t2->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_i_i(posX, posY))); (__t2->Bounciness = 0.25f); (__t2->Drag = 0.85f); return __t2; }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* walkingState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t4 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t4->Init = ([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)660, __t5, [__t5]() -> void { __t5->InitWalking(); }); }())); return __t4; }());
    walkingState->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(96), false);
            return;
        }), 550, 850)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* idleState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t6 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t6->Init = ([&]() { auto __t7 = this; return ::System::Delegate<void()>::Method((intptr_t)661, __t7, [__t7]() -> void { __t7->InitIdle(); }); }())); return __t6; }());
    idleState->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(1049), false);
            return;
        }), 300, 500)));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->States->Add(__S(1049), walkingState);
    this->_aiComponent->States->Add(__S(96), idleState);
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiFallState>())->__ctor(this->_aiComponent, this->_body, ([&]() { auto __t8 = this; return ::System::Delegate<void()>::Method((intptr_t)662, __t8, [__t8]() -> void { __t8->OnHoleAbsorb(); }); }()), static_cast<::System::Delegate<void()>*>(nullptr), 600);
    (this->_damageState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState* { auto __t9 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, this->_aiComponent, sprite, this->_lives, this->_dropIndex, true, true, 396); (__t9->OnBurn = ([&]() { auto __t10 = this; return ::System::Delegate<void()>::Method((intptr_t)663, __t10, [__t10]() -> void { __t10->OnBurn(); }); }())); return __t9; }()));
    (this->_direction = ::ProjectZ::Game1::RandomNumber->Next(0, 4));
    this->_aiComponent->ChangeState(((::ProjectZ::Game1::RandomNumber->Next(0, 2) == 0) ? __S(1049) : __S(96)), false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -4.0f, -10.0f, 0.0f, 8.0f, 8.0f, 4.0f, false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, -7.0f, -15.0f, 14.0f, 15.0f, 8.0f);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* pushableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -7.0f, -11.0f, 0.0f, 14.0f, 11.0f, 4.0f, false);
    ([&]() { auto __t11 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t12 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageBox, ::ProjectZ::InGame::Things::HitType::Enemy, 2))); this->AddComponent(__t11, __t12); }());
    ([&]() { auto __t13 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t14 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* { auto __t16 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableBox, ([&]() { auto __t15 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)664, __t15, [__t15](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t15->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())); (__t16->ArrowMultiplier = true); (__t16->BombMultiplier = true); (__t16->BoomerangMultiplier = true); return __t16; }()))); this->AddComponent(__t13, __t14); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    ([&]() { auto __t17 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t18 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_pushComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(pushableBox, ([&]() { auto __t19 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)665, __t19, [__t19](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t19->OnPush(__a0, __a1); }); }())))); this->AddComponent(__t17, __t18); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowCSpriteComponent>())->__ctor(sprite)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t20 = this; return ::System::Delegate<void()>::Method((intptr_t)666, __t20, [__t20]() -> void { __t20->Update(); }); }()))));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyDarknutSpear::Reset() -> void {
    this->_animator->Continue();
    (this->_damageField->IsActive = true);
    (this->_hitComponent->IsActive = true);
    (this->_pushComponent->IsActive = true);
    (this->_direction = ::ProjectZ::Game1::RandomNumber->Next(0, 4));
    this->_aiComponent->ChangeState(__S(96), false);
    this->_aiComponent->ChangeState(__S(96), false);
    this->_animator->Play_s(__S(96));
    (this->_damageState->CurrentLives = ::ProjectZ::InGame::GameObjects::EnemyLives::DarknutSpear);
    (this->_animator->SpeedMultiplier = 1.0f);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyDarknutSpear::Update() -> void {
    if ((this->_spearCooldown > 0.0f))
    {
        (this->_spearCooldown -= ::ProjectZ::Game1::DeltaTime);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyDarknutSpear::OnBurn() -> void {
    this->_animator->Pause();
    (this->_damageField->IsActive = false);
    (this->_hitComponent->IsActive = false);
    (this->_pushComponent->IsActive = false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyDarknutSpear::InitIdle() -> void {
    this->_animator->Play_s(::System::String::Concat(__S(1132), ::System::ToStr(this->_direction)));
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    this->ThrowSpear();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyDarknutSpear::InitWalking() -> void {
    this->ChangeDirection();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyDarknutSpear::ChangeDirection() -> void {
    (this->_direction = ::ProjectZ::Game1::RandomNumber->Next(0, 4));
    this->_animator->Play_s(::System::String::Concat(__S(1044), ::System::ToStr(this->_direction)));
    (this->_body->VelocityTarget = (::ProjectZ::InGame::GameObjects::Base::AnimationHelper::DirectionOffset->at(this->_direction) * this->_moveSpeed));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyDarknutSpear::ThrowSpear() -> void {
    if ((this->_spearCooldown > 0.0f))
    {
        return;
    }
    if (((::ProjectZ::Game1::RandomNumber->Next(0, 2) == 0) || (!(this->_body->FieldRectangle).Contains_Vector2(::ProjectZ::InGame::Map::MapManager::ObjLink->get_CenterPosition()))))
    {
        return;
    }
    ::Microsoft::Xna::Framework::Vector2 playerDistance = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - this->EntityPosition->get_Position());
    if (((playerDistance).Length() < 160.0f))
    {
        if ((playerDistance != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
        {
            (playerDistance).Normalize();
        }
        int32_t direction = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::GetDirection(playerDistance, 3.926991f);
        if ((direction == this->_direction))
        {
            float boxX = ((this->EntityPosition->get_X() + (this->_shotOffset->at(this->_direction)).X) - 4.0f);
            float boxY = ((this->EntityPosition->get_Y() + (this->_shotOffset->at(this->_direction)).Y) - 4.0f);
            ::ProjectZ::Base::Box colBox = ::ProjectZ::Base::Box(boxX, boxY, 0.0f, 8.0f, 8.0f, 8.0f);
            ::ProjectZ::Base::Box refBox = ::ProjectZ::Base::Box::Empty;
            if ((!this->Map->Objects->Collision_Box_Box_CollisionTypes_i_i_BoxR(colBox, ::ProjectZ::Base::Box::Empty, ::ProjectZ::InGame::Things::Values_CollisionTypes::Normal, 0, this->_body->Level, refBox)))
            {
                float x = (this->EntityPosition->get_X() + (this->_shotOffset->at(this->_direction)).X);
                float y = (this->EntityPosition->get_Y() + (this->_shotOffset->at(this->_direction)).Y);
                ::Microsoft::Xna::Framework::Vector2 v = (::ProjectZ::InGame::GameObjects::Base::AnimationHelper::DirectionOffset->at(this->_direction) * 2.0f);
                ::Microsoft::Xna::Framework::Vector3 position = ::Microsoft::Xna::Framework::Vector3(x, y, 3.0f);
                ::ProjectZ::InGame::GameObjects::Enemies::EnemySpear* shot = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Enemies::EnemySpear>())->__ctor(this->Map, position, v, this->_direction);
                this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(shot));
                (this->_spearCooldown = 2000.0f);
            }
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyDarknutSpear::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    if ((type == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact))
    {
        (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3(((direction).X * 2.5f), ((direction).Y * 2.5f), (this->_body->Velocity).Z));
    }
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyDarknutSpear::OnCollision(::ProjectZ::InGame::Things::Values_BodyCollision direction) -> void {
    if (!::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(1049)))
    {
        return;
    }
    this->_aiComponent->ChangeState(__S(96), false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyDarknutSpear::OnHoleAbsorb() -> void {
    (this->_animator->SpeedMultiplier = 3.0f);
    this->_animator->Play_s(::System::String::Concat(__S(1044), ::System::ToStr(this->_direction)));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyDarknutSpear::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    ::ProjectZ::InGame::Things::Values_HitCollision hit = this->_damageState->OnHit(gameObject, direction, hitType, damage, pieceOfPower);
    if ((this->_damageState->CurrentLives <= 0))
    {
        (this->_damageField->IsActive = false);
        (this->_hitComponent->IsActive = false);
        (this->_pushComponent->IsActive = false);
    }
    return hit;
}

// ---- EnemyLeever.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyLeever::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyLeever* {
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::Leever;
    this->_dropIndex = 4;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1200));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyLeever::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyLeever* {
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::Leever;
    this->_dropIndex = 4;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->ResetPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-50, -58, 100, 100));
    (this->CanReset = true);
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)849, __t1, [__t1]() -> void { __t1->Reset(); }); }()));
    (this->_fieldPosition = map->GetField_i_i(posX, posY));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1201), false));
    this->_animator->Play_s(__S(833));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    (this->_sprite->IsVisible = false);
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2(-8.0f, -16.0f));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -7, -12, 14, 12, 8); (__t2->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_i_i(posX, posY))); (__t2->CollisionTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(1048593)); (__t2->AvoidTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(130)); (__t2->Bounciness = 0.25f); (__t2->Drag = 0.85f); return __t2; }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateInit = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateInit->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(759), false);
            return;
        }), 750, 1500)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateHidden = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateSpawning = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t3 = this; return ::System::Delegate<void()>::Method((intptr_t)850, __t3, [__t3]() -> void { __t3->UpdateSpawning(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateMoving = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)851, __t4, [__t4]() -> void { __t4->UpdateMoving(); }); }()));
    stateMoving->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)852, __t5, [__t5]() -> void { __t5->ToLeaving(); }); }()), 2000, 3000)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateLeaving = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)853, __t6, [__t6]() -> void { __t6->UpdateLeaving(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateWaiting = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateWaiting->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(([&]() { auto __t7 = this; return ::System::Delegate<void()>::Method((intptr_t)854, __t7, [__t7]() -> void { __t7->Spawn(); }); }()), 1000, 2000)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateRespawn = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateRespawn->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(([&]() { auto __t8 = this; return ::System::Delegate<void()>::Method((intptr_t)854, __t8, [__t8]() -> void { __t8->Spawn(); }); }()), 5, 10)));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->States->Add(__S(755), stateInit);
    this->_aiComponent->States->Add(__S(759), stateHidden);
    this->_aiComponent->States->Add(__S(723), stateSpawning);
    this->_aiComponent->States->Add(__S(709), stateMoving);
    this->_aiComponent->States->Add(__S(1202), stateLeaving);
    this->_aiComponent->States->Add(__S(708), stateWaiting);
    this->_aiComponent->States->Add(__S(754), stateRespawn);
    (this->_damageState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState* { auto __t9 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, this->_aiComponent, this->_sprite, this->_lives, this->_dropIndex, true, true, 396); (__t9->OnBurn = ([&]() { auto __t10 = this; return ::System::Delegate<void()>::Method((intptr_t)855, __t10, [__t10]() -> void { __t10->OnBurn(); }); }())); return __t9; }()));
    this->_aiComponent->ChangeState(__S(755), false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -3.0f, -8.0f, 0.0f, 6.0f, 6.0f, 4.0f, true);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -7.0f, -14.0f, 0.0f, 14.0f, 14.0f, 8.0f, false);
    ::Microsoft::Xna::Framework::Rectangle spawnRectangle = ::Microsoft::Xna::Framework::Rectangle(((posX + 8) + (this->EntitySize).X), ((posY + 16) + (this->EntitySize).Y), (this->EntitySize).Width, (this->EntitySize).Height);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::ObjectCollisionComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::ObjectCollisionComponent>())->__ctor_Rectangle_ObjectCollisionTemplate(spawnRectangle, ([&]() { auto __t11 = this; return ::System::Delegate<void(::ProjectZ::InGame::GameObjects::Base::GameObject*)>::Method((intptr_t)856, __t11, [__t11](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0) -> void { __t11->OnEnterSpawnArea(__a0); }); }()))));
    ([&]() { auto __t12 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t13 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageBox, ::ProjectZ::InGame::Things::HitType::Enemy, 2))); this->AddComponent(__t12, __t13); }());
    ([&]() { auto __t14 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t15 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* { auto __t17 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableBox, ([&]() { auto __t16 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)857, __t16, [__t16](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t16->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())); (__t17->ArrowMultiplier = true); (__t17->BombMultiplier = true); (__t17->BoomerangMultiplier = true); return __t17; }()))); this->AddComponent(__t14, __t15); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    ([&]() { auto __t18 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t19 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_pushComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(this->_body->BodyBox, ([&]() { auto __t20 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)858, __t20, [__t20](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t20->OnPush(__a0, __a1); }); }())))); this->AddComponent(__t18, __t19); }());
    ([&]() { auto __t21 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index; auto __t22 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_bodyDrawComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent* { auto __t23 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, this->_sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer); (__t23->IsActive = false); return __t23; }()))); this->AddComponent(__t21, __t22); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowCSpriteComponent>())->__ctor(this->_sprite)));
    this->Deactivate();
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyLeever::Reset() -> void {
    this->Deactivate();
    (this->_bodyDrawComponent->IsActive = false);
    (this->_sprite->IsVisible = false);
    this->_animator->Continue();
    (this->_damageField->IsActive = false);
    (this->_hitComponent->IsActive = true);
    (this->_pushComponent->IsActive = true);
    this->_aiComponent->ChangeState(__S(755), false);
    this->_aiComponent->ChangeState(__S(755), false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyLeever::OnBurn() -> void {
    this->_animator->Pause();
    (this->_damageField->IsActive = false);
    (this->_hitComponent->IsActive = false);
    (this->_pushComponent->IsActive = false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyLeever::OnEnterSpawnArea(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject) -> void {
    if (::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(759)))
    {
        this->Spawn();
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyLeever::Activate() -> void {
    (this->_damageField->IsActive = true);
    (this->_body->IsActive = true);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyLeever::Deactivate() -> void {
    (this->_damageState->IsActive = false);
    (this->_damageField->IsActive = false);
    (this->_body->IsActive = false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyLeever::Spawn() -> void {
    ::Microsoft::Xna::Framework::Vector2 newPosition = ::Microsoft::Xna::Framework::Vector2(static_cast<float>(((this->_fieldPosition).X + (::ProjectZ::Game1::RandomNumber->Next(0, 10) * 16))), static_cast<float>(((this->_fieldPosition).Y + (::ProjectZ::Game1::RandomNumber->Next(0, 8) * 16))));
    ::Microsoft::Xna::Framework::Vector2 playerDistance = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - ::Microsoft::Xna::Framework::Vector2(((newPosition).X + 8.0f), ((newPosition).Y + 16.0f)));
    if (((playerDistance).Length() < 16.0f))
    {
        return;
    }
    ::ProjectZ::InGame::Map::MapStates_FieldStates fieldState = this->Map->GetFieldState_Vector2(newPosition);
    bool fieldStateCheck = ((fieldState & static_cast<::ProjectZ::InGame::Map::MapStates_FieldStates>(12)) == static_cast<::ProjectZ::InGame::Map::MapStates_FieldStates>(0));
    ::ProjectZ::Base::Box posBox = ::ProjectZ::Base::Box((newPosition).X, (newPosition).Y, 0.0f, 16.0f, 16.0f, 16.0f);
    ::ProjectZ::Base::Box refBox = ::ProjectZ::Base::Box::Empty;
    ::ProjectZ::InGame::Things::Values_CollisionTypes colTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(153);
    bool collisionCheck = (!this->Map->Objects->Collision_Box_Box_CollisionTypes_i_i_BoxR(posBox, ::ProjectZ::Base::Box::Empty, colTypes, 0, 0, refBox));
    if ((fieldStateCheck && collisionCheck))
    {
        this->EntityPosition->Set_Vector2((newPosition + ::Microsoft::Xna::Framework::Vector2(8.0f, 16.0f)));
        this->ToSpawning();
    }
    else
    {
        this->_aiComponent->ChangeState(__S(754), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyLeever::ToSpawning() -> void {
    this->_aiComponent->ChangeState(__S(723), false);
    (this->_bodyDrawComponent->IsActive = true);
    (this->_sprite->IsVisible = true);
    this->_animator->Play_s(__S(752));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyLeever::UpdateSpawning() -> void {
    if ((this->_animator->get_CurrentFrameIndex() > 0))
    {
        (this->_damageState->IsActive = true);
    }
    if ((!this->_animator->IsPlaying))
    {
        this->ToMoving();
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyLeever::ToMoving() -> void {
    this->_aiComponent->ChangeState(__S(709), false);
    this->Activate();
    this->_animator->Play_s(__S(833));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyLeever::UpdateMoving() -> void {
    ::Microsoft::Xna::Framework::Vector2 direction = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - this->EntityPosition->get_Position());
    (direction).Normalize();
    (this->_body->VelocityTarget = (direction * 0.5f));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyLeever::ToLeaving() -> void {
    this->_aiComponent->ChangeState(__S(1202), false);
    this->Deactivate();
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    this->_animator->Play_s(__S(733));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyLeever::UpdateLeaving() -> void {
    if ((this->_animator->get_CurrentFrameIndex() > 1))
    {
        (this->_damageState->IsActive = false);
    }
    if ((!this->_animator->IsPlaying))
    {
        this->ToWaiting();
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyLeever::ToWaiting() -> void {
    this->_aiComponent->ChangeState(__S(708), false);
    (this->_bodyDrawComponent->IsActive = false);
    (this->_sprite->IsVisible = false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyLeever::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    if ((!this->_body->IsActive))
    {
        return false;
    }
    if ((type == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact))
    {
        (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3(((direction).X * 2.5f), ((direction).Y * 2.5f), (this->_body->Velocity).Z));
    }
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyLeever::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    ::ProjectZ::InGame::Things::Values_HitCollision hit = this->_damageState->OnHit(gameObject, direction, hitType, damage, pieceOfPower);
    if ((this->_damageState->CurrentLives <= 0))
    {
        (this->_damageField->IsActive = false);
        (this->_hitComponent->IsActive = false);
        (this->_pushComponent->IsActive = false);
    }
    return hit;
}

// ---- EnemyPodobooParticle.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPodobooParticle::__ctor(::ProjectZ::InGame::Map::Map* map, ::Microsoft::Xna::Framework::Vector2 position, bool mirrored) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyPodobooParticle* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f((position).X, ((position).Y - 5.0f), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-5, 0, 10, 10));
    (this->CanReset = false);
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1259), false));
    this->_animator->Play_s(__S(1260));
    (this->_sprite = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition); (__t1->Color = (::Microsoft::Xna::Framework::Color::get_White() * 0.85f)); return __t1; }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2(0.0f, 5.0f));
    animationComponent->set_MirroredV(mirrored);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t2 = this; return ::System::Delegate<void()>::Method((intptr_t)1063, __t2, [__t2]() -> void { __t2->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent>())->__ctor(this->_sprite, ::ProjectZ::InGame::Things::Values::LayerBottom)));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPodobooParticle::Update() -> void {
    (this->_sprite->SpriteShader = ((::System::fmod_(::ProjectZ::Game1::TotalGameTime, 133.3333282470703) >= 66.66666412353516) ? ::ProjectZ::InGame::Graphics::Resources::DamageSpriteShader0 : static_cast<::ProjectZ::InGame::Graphics::SpriteShader*>(nullptr)));
    if ((!this->_animator->IsPlaying))
    {
        this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    }
}

// ---- EnemyRockSpawner.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyRockSpawner::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyRockSpawner* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1275));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyRockSpawner::__ctor_Map_i_i_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, int32_t width, int32_t height) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyRockSpawner* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(0, 0, width, height));
    (this->CanReset = false);
    (this->_field = ::Microsoft::Xna::Framework::Rectangle(posX, posY, width, height));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1128, __t1, [__t1]() -> void { __t1->Update(); }); }()))));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyRockSpawner::Update() -> void {
    if (((this->_field).Contains(::ProjectZ::InGame::Map::MapManager::ObjLink->get_CenterPosition()) && (!::ProjectZ::InGame::Map::MapManager::ObjLink->FreezeWorldForEvents)))
    {
        (this->_spawnCounter -= ::ProjectZ::Game1::DeltaTime);
        if ((this->_spawnCounter < 0.0f))
        {
            (this->_spawnCounter += static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(750, 1500)));
            float playerPosition = ::Microsoft::Xna::Framework::MathHelper::Clamp(::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->get_X(), static_cast<float>(((this->_field).get_Left() + 80)), static_cast<float>(((this->_field).get_Right() - 80)));
            float posX = ((playerPosition - 80.0f) + static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(0, 160)));
            int32_t posY = ((this->_field).Y - ::ProjectZ::Game1::RandomNumber->Next(0, 16));
            ::ProjectZ::InGame::GameObjects::Enemies::EnemyRock* objRock = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Enemies::EnemyRock>())->__ctor(this->Map, ::Microsoft::Xna::Framework::Vector2(posX, static_cast<float>(posY)), this->Map->GetField_Point((this->_field).get_Center()));
            this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(objRock));
        }
    }
}

// ---- EnemySpark.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemySpark::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Enemies::EnemySpark* {
    this->_dropIndex = 9;
    this->light_source = true;
    this->light_red = 255;
    this->light_grn = 255;
    this->light_blu = 255;
    this->light_bright = 0.25f;
    this->light_size = 64;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1282));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemySpark::__ctor_Map_i_i_i_b_s(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, int32_t direction, bool clockwise, ::System::String* destructionKey) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemySpark* {
    this->_dropIndex = 9;
    this->light_source = true;
    this->light_red = 255;
    this->light_grn = 255;
    this->light_blu = 255;
    this->light_bright = 0.25f;
    this->light_size = 64;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    ::System::String* modFile = ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::get_PathLAHDMods(), __S(1283));
    ::ProjectZ::InGame::Things::ModFile::Parse(modFile, static_cast<::System::Object*>(this));
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Damage);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 8)), 0.0f));
    (this->ResetPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 8)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-32, -32, 64, 64));
    (this->CanReset = true);
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1152, __t1, [__t1]() -> void { __t1->Reset(); }); }()));
    (this->_lastPosition = this->EntityPosition->get_Position());
    (this->_moveDir = direction);
    (this->_resetDir = direction);
    (this->_goingClockwise = clockwise);
    (this->_resetClockwise = clockwise);
    (this->_destructionKey = destructionKey);
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1284), false));
    this->_animator->Play_s(__S(96));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition);
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, sprite, ::Microsoft::Xna::Framework::Vector2(-8.0f, -8.0f));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -4, -4, 8, 8, 8); (__t2->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_i_i(posX, posY))); (__t2->MoveCollision = ([&]() { auto __t3 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)1153, __t3, [__t3](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t3->OnCollision(__a0); }); }())); (__t2->IgnoreHeight = true); (__t2->IgnoresZ = true); (__t2->CollisionTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(1048707)); return __t2; }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AiComponent* aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor();
    (this->_damageState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState* { auto __t4 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, aiComponent, sprite, 1, this->_dropIndex, false, false, 396); (__t4->HitMultiplierY = 1.0f); return __t4; }()));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -2.0f, -2.0f, 0.0f, 4.0f, 4.0f, 4.0f, false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, -6.0f, -6.0f, 12.0f, 12.0f, 8.0f);
    if ((!::System::String::IsNullOrEmpty(destructionKey)))
    {
        this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent>())->__ctor_KeyChangeTemplate(([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)1154, __t5, [__t5]() -> void { __t5->OnKeyChanged(); }); }()))));
    }
    ([&]() { auto __t6 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t7 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* { auto __t9 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableBox, ([&]() { auto __t8 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)1155, __t8, [__t8](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t8->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())); (__t9->BoomerangMultiplier = true); return __t9; }()))); this->AddComponent(__t6, __t7); }());
    ([&]() { auto __t10 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t11 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageBox, ::ProjectZ::InGame::Things::HitType::Enemy, 2))); this->AddComponent(__t10, __t11); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t12 = this; return ::System::Delegate<void()>::Method((intptr_t)1156, __t12, [__t12]() -> void { __t12->Update(); }); }()))));
    ([&]() { auto __t13 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index; auto __t14 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent* { auto __t15 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer); (__t15->WaterOutline = false); return __t15; }())); this->AddComponent(__t13, __t14); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowCSpriteComponent>())->__ctor(sprite)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::LightDrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::LightDrawComponent>())->__ctor_DrawTemplate(([&]() { auto __t16 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)1157, __t16, [__t16](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t16->DrawLight(__a0); }); }()))));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemySpark::Reset() -> void {
    this->_animator->Continue();
    (this->_damageField->IsActive = true);
    (this->_hitComponent->IsActive = true);
    (this->_lastPosition = this->ResetPosition->get_Position());
    (this->_moveDir = this->_resetDir);
    (this->_goingClockwise = this->_resetClockwise);
    (this->_directionChangeTime = 0.0);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemySpark::Init() -> void {
    (this->_init = true);
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::Init();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemySpark::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if ((hitType == ::ProjectZ::InGame::Things::HitType::Boomerang))
    {
        this->Destroy();
    }
    return ::ProjectZ::InGame::Things::Values_HitCollision::Blocking;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemySpark::OnKeyChanged() -> void {
    if ((this->_gettingDestroyed || (!this->_init)))
    {
        return;
    }
    if (::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(this->_destructionKey), __S(73)))
    {
        this->Destroy();
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemySpark::Destroy() -> void {
    (this->_gettingDestroyed = true);
    this->_damageState->NullifyDeathEffects(false);
    (this->_damageState->DropTableIndex = 9);
    this->_damageState->BaseOnDeath(false);
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(682), true, 1.0f, 0.0f, false, 0.0f);
    ::ProjectZ::InGame::GameObjects::Effects::ObjAnimator* explosionAnimation = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_s_s_b(this->Map, (static_cast<int32_t>(this->EntityPosition->get_X()) - 8), (static_cast<int32_t>(this->EntityPosition->get_Y()) - 8), ::ProjectZ::InGame::Things::Values::LayerTop, __S(688), __S(196), true);
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(explosionAnimation));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemySpark::OnCollision(::ProjectZ::InGame::Things::Values_BodyCollision collider) -> void {
    if (((((collider & ::ProjectZ::InGame::Things::Values_BodyCollision::Vertical) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)) && ((::ProjectZ::InGame::GameObjects::Base::AnimationHelper::DirectionOffset->at(this->_moveDir)).Y != 0.0f)) || (((collider & ::ProjectZ::InGame::Things::Values_BodyCollision::Horizontal) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)) && ((::ProjectZ::InGame::GameObjects::Base::AnimationHelper::DirectionOffset->at(this->_moveDir)).X != 0.0f))))
    {
        (this->_moveDir = ((this->_moveDir + (this->_goingClockwise ? 3 : 1)) % 4));
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemySpark::Update() -> void {
    (this->_lightCount += ::ProjectZ::Game1::DeltaTime);
    (this->_lightState = static_cast<float>((::ProjectZ::InGame::Things::GameSettings::EpilepsySafe ? 2 : static_cast<int32_t>((::System::Math::Sin(static_cast<double>((this->_lightCount / 10.0f))) + 1.5)))));
    ::Microsoft::Xna::Framework::Vector2 positionChange = ((this->EntityPosition->get_Position() - this->_lastPosition) * ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::DirectionOffset->at(((this->_moveDir + 1) % 4)));
    if ((((positionChange).Length() > 0.0f) && (((this->_directionChangeTime + 250.0) <= ::ProjectZ::Game1::TotalGameTime) || this->_wasTouchingWall)))
    {
        (this->_directionChangeTime = ::ProjectZ::Game1::TotalGameTime);
        (this->_moveDir = ((this->_moveDir + (this->_goingClockwise ? 1 : 3)) % 4));
    }
    (this->_wasTouchingWall = ((positionChange).Length() == 0.0f));
    ::Microsoft::Xna::Framework::Vector2 moveVelocity = ::Microsoft::Xna::Framework::Vector2(((::ProjectZ::InGame::GameObjects::Base::AnimationHelper::DirectionOffset->at(this->_moveDir)).X + ((::ProjectZ::InGame::GameObjects::Base::AnimationHelper::DirectionOffset->at(((this->_moveDir + (this->_goingClockwise ? 1 : 3)) % 4))).X * 0.25f)), ((::ProjectZ::InGame::GameObjects::Base::AnimationHelper::DirectionOffset->at(this->_moveDir)).Y + ((::ProjectZ::InGame::GameObjects::Base::AnimationHelper::DirectionOffset->at(((this->_moveDir + (this->_goingClockwise ? 1 : 3)) % 4))).Y * 0.25f)));
    (this->_body->VelocityTarget = moveVelocity);
    (this->_lastPosition = this->EntityPosition->get_Position());
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemySpark::DrawLight(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    if ((this->_lastEpSafe != ::ProjectZ::InGame::Things::GameSettings::EpilepsySafe))
    {
        (this->_animator->SpeedMultiplier = (::ProjectZ::InGame::Things::GameSettings::EpilepsySafe ? 0.1f : 1.0f));
        (this->_lastEpSafe = ::ProjectZ::InGame::Things::GameSettings::EpilepsySafe);
    }
    if ((this->light_source && ::ProjectZ::InGame::Things::GameSettings::ObjectLights))
    {
        ::Microsoft::Xna::Framework::Rectangle _lightRectangle = ::Microsoft::Xna::Framework::Rectangle((static_cast<int32_t>(this->EntityPosition->get_X()) - (this->light_size / 2)), (static_cast<int32_t>(this->EntityPosition->get_Y()) - (this->light_size / 2)), this->light_size, this->light_size);
        ::ProjectZ::InGame::Graphics::DrawHelper::DrawLight(spriteBatch, _lightRectangle, (::Microsoft::Xna::Framework::Color(this->light_red, this->light_grn, this->light_blu) * (0.125f + (this->_lightState * this->light_bright))));
    }
}

// ---- EnemyWizzrobe.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyWizzrobe::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyWizzrobe* {
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::Wizzrobe;
    this->_dropIndex = 0;
    this->_offsetY = 1;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1325));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyWizzrobe::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyWizzrobe* {
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::Wizzrobe;
    this->_dropIndex = 0;
    this->_offsetY = 1;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->ResetPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -16, 16, 16));
    (this->CanReset = true);
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1293, __t1, [__t1]() -> void { __t1->Reset(); }); }()));
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->_fieldRectangle = map->GetField_i_i(posX, posY));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1326), false));
    this->_animator->Play_s(__S(784));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2(-8.0f, 0.0f));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -6, -12, 12, 12, 8); (__t2->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_i_i(posX, posY))); (__t2->MoveCollision = ([&]() { auto __t3 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)1294, __t3, [__t3](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t3->OnMoveCollision(__a0); }); }())); (__t2->CollisionTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(1048705)); (__t2->IgnoreInsideCollision = false); (__t2->InsideCollisionEscape = 0.5f); return __t2; }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateHidden = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t5 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)1295, __t4, [__t4]() -> void { __t4->UpdateHidden(); }); }())); (__t5->Init = ([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)1296, __t6, [__t6]() -> void { __t6->InitHidden(); }); }())); return __t5; }());
    stateHidden->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((this->_hiddenTimer = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerTimer>())->__ctor(1000))));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateSpawn = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t7 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t7->Init = ([&]() { auto __t8 = this; return ::System::Delegate<void()>::Method((intptr_t)1297, __t8, [__t8]() -> void { __t8->InitSpawn(); }); }())); return __t7; }());
    stateSpawn->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(600, ([&]() { auto __t9 = this; return ::System::Delegate<void(double)>::Method((intptr_t)1298, __t9, [__t9](double __a0) -> void { __t9->BlinkTick(__a0); }); }()), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(784), false);
            return;
        }), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateHead = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t10 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t10->Init = ([&]() { auto __t11 = this; return ::System::Delegate<void()>::Method((intptr_t)1299, __t11, [__t11]() -> void { __t11->InitHead(); }); }())); return __t10; }());
    stateHead->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(400, static_cast<::System::Delegate<void(double)>*>(nullptr), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(226), false);
            return;
        }), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateStand = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t12 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t12->Init = ([&]() { auto __t13 = this; return ::System::Delegate<void()>::Method((intptr_t)1300, __t13, [__t13]() -> void { __t13->InitStand(); }); }())); return __t12; }());
    stateStand->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(300, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t14 = this; return ::System::Delegate<void()>::Method((intptr_t)1301, __t14, [__t14]() -> void { __t14->Shoot(); }); }()), true)));
    stateStand->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(1000, static_cast<::System::Delegate<void(double)>*>(nullptr), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(1327), false);
            return;
        }), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateDespawnHead = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t15 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t15->Init = ([&]() { auto __t16 = this; return ::System::Delegate<void()>::Method((intptr_t)1299, __t16, [__t16]() -> void { __t16->InitHead(); }); }())); return __t15; }());
    stateDespawnHead->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(400, static_cast<::System::Delegate<void(double)>*>(nullptr), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(758), false);
            return;
        }), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateDespawn = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateDespawn->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(600, ([&]() { auto __t17 = this; return ::System::Delegate<void(double)>::Method((intptr_t)1298, __t17, [__t17](double __a0) -> void { __t17->BlinkTick(__a0); }); }()), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(759), false);
            return;
        }), true)));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->States->Add(__S(759), stateHidden);
    this->_aiComponent->States->Add(__S(752), stateSpawn);
    this->_aiComponent->States->Add(__S(784), stateHead);
    this->_aiComponent->States->Add(__S(226), stateStand);
    this->_aiComponent->States->Add(__S(758), stateDespawn);
    this->_aiComponent->States->Add(__S(1327), stateDespawnHead);
    (this->_aiStunnedState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiStunnedState* { auto __t18 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiStunnedState>())->__ctor(this->_body, this->_aiComponent, animationComponent, 3300, 900); (__t18->OnStun = ([&]() { auto __t19 = this; return ::System::Delegate<void()>::Method((intptr_t)1302, __t19, [__t19]() -> void { __t19->OnStun(); }); }())); (__t18->OnStunRelease = ([&]() { auto __t20 = this; return ::System::Delegate<void()>::Method((intptr_t)1303, __t20, [__t20]() -> void { __t20->OnStunRelease(); }); }())); return __t18; }()));
    (this->_damageState = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, this->_aiComponent, this->_sprite, this->_lives, this->_dropIndex, false, false, 396));
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiFallState>())->__ctor(this->_aiComponent, this->_body, static_cast<::System::Delegate<void()>*>(nullptr), static_cast<::System::Delegate<void()>*>(nullptr), 100);
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDeepWaterState>())->__ctor(this->_body);
    this->_aiComponent->ChangeState(__S(759), false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -3.0f, -8.0f, 0.0f, 6.0f, 6.0f, 4.0f, false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -7.0f, -15.0f, 0.0f, 14.0f, 15.0f, 8.0f, false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* pushableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -6.0f, -14.0f, 0.0f, 12.0f, 14.0f, 8.0f, false);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    ([&]() { auto __t21 = ::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent::Index; auto __t22 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_carriableComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent* { auto __t26 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent>())->__ctor((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CRectangle>())->__ctor_CPosition_Rectangle_b(this->EntityPosition, ::Microsoft::Xna::Framework::Rectangle(-6, -12, 12, 12), false), ([&]() { auto __t23 = this; return ::System::Delegate<::Microsoft::Xna::Framework::Vector3()>::Method((intptr_t)1304, __t23, [__t23]() -> ::Microsoft::Xna::Framework::Vector3 { return __t23->CarryInit(); }); }()), ([&]() { auto __t24 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector3)>::Method((intptr_t)1305, __t24, [__t24](::Microsoft::Xna::Framework::Vector3 __a0) -> bool { return __t24->CarryUpdate(__a0); }); }()), ([&]() { auto __t25 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Vector2)>::Method((intptr_t)1306, __t25, [__t25](::Microsoft::Xna::Framework::Vector2 __a0) -> void { __t25->CarryThrow(__a0); }); }())); (__t26->IsInstant = true); (__t26->StartGrabbing = ([&]() { auto __t27 = this; return ::System::Delegate<void()>::Method((intptr_t)1307, __t27, [__t27]() -> void { __t27->StartGrabbing(); }); }())); (__t26->IsActive = false); return __t26; }()))); this->AddComponent(__t21, __t22); }());
    ([&]() { auto __t28 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t29 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent* { auto __t30 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageBox, ::ProjectZ::InGame::Things::HitType::Enemy, 4); (__t30->IsActive = false); return __t30; }()))); this->AddComponent(__t28, __t29); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, this->_sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowCSpriteComponent>())->__ctor(this->_sprite)));
    ([&]() { auto __t31 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t32 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* { auto __t34 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableBox, ([&]() { auto __t33 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)1308, __t33, [__t33](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t33->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())); (__t34->StunHookshot = true); (__t34->StunPowder = true); (__t34->StunBoomerang = true); (__t34->BombMultiplier = true); (__t34->ThrownMultiplier = true); return __t34; }()))); this->AddComponent(__t31, __t32); }());
    ([&]() { auto __t35 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t36 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_pushComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent* { auto __t38 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(pushableBox, ([&]() { auto __t37 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)1309, __t37, [__t37](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t37->OnPush(__a0, __a1); }); }())); (__t38->IsActive = false); return __t38; }()))); this->AddComponent(__t35, __t36); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t39 = this; return ::System::Delegate<void()>::Method((intptr_t)1310, __t39, [__t39]() -> void { __t39->Update(); }); }()))));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyWizzrobe::Reset() -> void {
    if (this->_carriableComponent->IsPickedUp)
    {
        return;
    }
    this->_aiStunnedState->EndStun();
    (this->_sprite->IsVisible = false);
    (this->_damageField->IsActive = false);
    (this->_pushComponent->IsActive = false);
    (this->_carriableComponent->IsActive = false);
    this->_aiComponent->ChangeState(__S(759), false);
    this->_aiComponent->ChangeState(__S(759), false);
    (this->_damageState->CurrentLives = ::ProjectZ::InGame::GameObjects::EnemyLives::Wizzrobe);
    (this->_isThrown = false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyWizzrobe::OnStun() -> void {
    (this->_carriableComponent->IsActive = true);
    (this->_damageField->IsActive = false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyWizzrobe::OnStunRelease() -> void {
    (this->_carriableComponent->IsActive = false);
    (this->_damageField->IsActive = true);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyWizzrobe::Update() -> void {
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

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyWizzrobe::StartGrabbing() -> void {
    if (this->_isThrown)
    {
        (::ProjectZ::InGame::Map::MapManager::ObjLink->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyWizzrobe::CarryInit() -> ::Microsoft::Xna::Framework::Vector3 {
    (this->_body->IsActive = false);
    (this->_body->BodyBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, -4.0f, static_cast<float>((-8 + this->_offsetY)), 8.0f, 8.0f, 12.0f));
    return ::Microsoft::Xna::Framework::Vector3(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() - static_cast<float>(this->_offsetY)), this->EntityPosition->Z);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyWizzrobe::CarryUpdate(::Microsoft::Xna::Framework::Vector3 newPosition) -> bool {
    this->_aiStunnedState->ResetStun();
    this->EntityPosition->set_X((newPosition).X);
    this->EntityPosition->set_Y(((newPosition).Y - static_cast<float>(this->_offsetY)));
    (this->EntityPosition->Z = (newPosition).Z);
    this->EntityPosition->NotifyListeners();
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyWizzrobe::CarryThrow(::Microsoft::Xna::Framework::Vector2 velocity) -> void {
    (this->_isThrown = true);
    (this->_carriableComponent->Thrown = true);
    (this->_body->IsGrounded = false);
    (this->_body->IsActive = true);
    (this->_body->Velocity = (::Microsoft::Xna::Framework::Vector3((velocity).X, (velocity).Y, 0.0f) * 2.0f));
    (this->_body->Level = ::ProjectZ::InGame::Map::MapStates::GetLevel(::ProjectZ::InGame::Map::MapManager::ObjLink->get_Body()->CurrentFieldState));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyWizzrobe::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType pushType) -> bool {
    if ((pushType == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact))
    {
        (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3(((direction).X * 2.5f), ((direction).Y * 2.5f), (this->_body->Velocity).Z));
    }
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyWizzrobe::InitSpawn() -> void {
    this->_animator->Play_s(__S(784));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyWizzrobe::BlinkTick(double timer) -> void {
    float sinState = static_cast<float>(((600.0 - timer) / 600.0));
    float state = ::System::MathF::Sin((((sinState * 9.0f) * 3.1415927f) * 2.0f));
    (this->_sprite->IsVisible = (state >= 0.0f));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyWizzrobe::InitHead() -> void {
    this->_animator->Play_s(__S(784));
    (this->_sprite->IsVisible = true);
    (this->_damageField->IsActive = false);
    (this->_pushComponent->IsActive = false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyWizzrobe::InitHidden() -> void {
    (this->_sprite->IsVisible = false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyWizzrobe::UpdateHidden() -> void {
    if ((this->_hiddenTimer->State && (this->_fieldRectangle).Contains(::ProjectZ::InGame::Map::MapManager::ObjLink->get_CenterPosition())))
    {
        this->_aiComponent->ChangeState(__S(752), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyWizzrobe::InitStand() -> void {
    ::Microsoft::Xna::Framework::Vector2 playerDirection = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - this->EntityPosition->get_Position());
    (this->_direction = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::GetDirection(playerDirection, 3.926991f));
    (this->_damageField->IsActive = true);
    (this->_pushComponent->IsActive = true);
    this->_animator->Play_s(::System::String::Concat(__S(1132), ::System::ToStr(this->_direction)));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyWizzrobe::Shoot() -> void {
    ::ProjectZ::InGame::GameObjects::Enemies::EnemyWizzrobeProjectile* projectile = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Enemies::EnemyWizzrobeProjectile>())->__ctor(this->Map, ::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() - 7.0f)), this->_direction, 2.0f);
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(projectile));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyWizzrobe::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* originObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if ((((this->_damageState->CurrentLives <= 0) || this->_damageState->IsInDamageState()) || (!::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(226)) && (!this->_aiStunnedState->IsStunned()))))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    if (((hitType & ::ProjectZ::InGame::Things::HitType::AnySword) != static_cast<::ProjectZ::InGame::Things::HitType>(0)))
    {
        (damage = 0);
    }
    if ((hitType == ::ProjectZ::InGame::Things::HitType::MagicPowder))
    {
        (this->_aiStunnedState->StunKnockbackSpeed = 0.0f);
    }
    else
    {
        if (((hitType == ::ProjectZ::InGame::Things::HitType::Hookshot) || (hitType == ::ProjectZ::InGame::Things::HitType::Boomerang)))
        {
            (this->_aiStunnedState->StunKnockbackSpeed = 4.0f);
        }
    }
    ::ProjectZ::InGame::Things::Values_HitCollision hit = this->_damageState->OnHit(originObject, direction, hitType, damage, pieceOfPower);
    if ((this->_damageState->CurrentLives <= 0))
    {
        (this->_damageField->IsActive = false);
        (this->_hitComponent->IsActive = false);
        (this->_pushComponent->IsActive = false);
        (this->_carriableComponent->IsActive = false);
    }
    return hit;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyWizzrobe::OnMoveCollision(::ProjectZ::InGame::Things::Values_BodyCollision direction) -> void {
    if ((this->_isThrown && ((direction & ::ProjectZ::InGame::Things::Values_BodyCollision::Floor) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0))))
    {
        (this->_isThrown = false);
        (this->_carriableComponent->Thrown = false);
        this->_aiStunnedState->ResetBodyState();
    }
}

// ---- ObjBees.cs
auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBees::__ctor(::ProjectZ::InGame::Map::Map* map, ::Microsoft::Xna::Framework::Vector2 position, ::ProjectZ::InGame::GameObjects::Base::GameObject* targetObject, bool playSound) -> ::ProjectZ::InGame::GameObjects::NPCs::ObjBees* {
    this->_acceleration = 0.065f;
    this->_moveSpeed = 1.0f;
    this->_offsetSpeed = 0.025f;
    this->_targetDist = 12.0f;
    this->_offsetDist = 4;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f((position).X, (position).Y, 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-3, -5, 7, 7));
    (this->_targetObject = targetObject);
    (this->_playSound = playSound);
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(2532), false));
    this->_animator->Play_s(__S(96));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -3, -5, 7, 7, 8); (__t1->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_f_f((position).X, (position).Y))); (__t1->FieldLocked = false); (__t1->CollisionTypes = ::ProjectZ::InGame::Things::Values_CollisionTypes::None); (__t1->VelocityTarget = ::Microsoft::Xna::Framework::Vector2(-0.75f, 0.65f)); return __t1; }()));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2(0.0f, 0.0f));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t2 = this; return ::System::Delegate<void()>::Method((intptr_t)2002, __t2, [__t2]() -> void { __t2->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent>())->__ctor(this->_sprite, ::ProjectZ::InGame::Things::Values::LayerTop)));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBees::FadeAway(float fadeTime) -> void {
    (this->_fadeTime = fadeTime);
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBees::SetAngryMode() -> void {
    (this->_angryMode = true);
    (this->_acceleration = 0.22749999f);
    (this->_moveSpeed = 3.0f);
    (this->_targetDist = 8.0f);
    (this->_offsetSpeed = 0.05f);
    (this->_offsetDist = 1);
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBees::SetFollowMode(::Microsoft::Xna::Framework::Vector2 offset) -> void {
    (this->_followMode = true);
    (this->_targetOffset = offset);
    (this->_acceleration = (0.35f + (static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(0, 11)) / 200.0f)));
    (this->_moveSpeed = (2.1f + (static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(0, 21)) / 100.0f)));
    (this->_targetDist = 8.0f);
    (this->_offsetSpeed = 0.05f);
    (this->_offsetDist = 1);
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBees::Update() -> void {
    this->UpdateFade();
    if ((this->_angryMode && this->_playSound))
    {
        (this->_soundCounter -= ::ProjectZ::Game1::DeltaTime);
        if ((this->_soundCounter < 0.0f))
        {
            (this->_soundCounter += 25.0f);
            ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(2533), true, ((::System::MathF::Sin(static_cast<float>((::ProjectZ::Game1::TotalGameTime / 65.0))) * 0.125f) + 0.875f), (((-::System::MathF::Sin(static_cast<float>((::ProjectZ::Game1::TotalGameTime / 65.0)))) * 0.25f) - 0.125f), false, 0.0f);
        }
    }
    ::Microsoft::Xna::Framework::Vector2 targetDirection = ((this->_targetObject->EntityPosition->get_Position() + this->_targetOffset) - this->EntityPosition->get_Position());
    float targetDistance = (targetDirection).Length();
    if ((targetDistance > this->_targetDist))
    {
        (targetDirection).Normalize();
        if ((!this->_nearTarget))
        {
            (this->_nearTarget = true);
            (this->_directionOffset = ::Microsoft::Xna::Framework::Vector2((-(targetDirection).Y), (targetDirection).X));
        }
        (this->_directionOffset = ::Microsoft::Xna::Framework::Vector2((-(targetDirection).Y), (targetDirection).X));
        (this->_body->VelocityTarget = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::MoveToTarget_Vector2_Vector2_f(this->_body->VelocityTarget, (targetDirection * this->_moveSpeed), (this->_acceleration * ::ProjectZ::Game1::TimeMultiplier)));
        (this->_body->VelocityTarget += ((this->_directionOffset * this->_offsetSpeed) * ::ProjectZ::Game1::TimeMultiplier));
    }
    else
    {
        if ((targetDirection != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
        {
            if (this->_nearTarget)
            {
                (this->_nearTarget = false);
                if ((!this->_followMode))
                {
                    (this->_targetOffset = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((::ProjectZ::Game1::RandomNumber->Next(0, ((this->_offsetDist * 2) + 1)) - this->_offsetDist)), static_cast<float>((::ProjectZ::Game1::RandomNumber->Next(0, ((this->_offsetDist * 2) + 1)) - this->_offsetDist))));
                }
            }
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBees::UpdateFade() -> void {
    if ((this->_fadeTime > 0.0f))
    {
        (this->_fadeCounter += ::ProjectZ::Game1::DeltaTime);
        if ((this->_fadeCounter >= this->_fadeTime))
        {
            this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
        }
        float percentage = (this->_fadeCounter / this->_fadeTime);
        (this->_sprite->Color = (::Microsoft::Xna::Framework::Color::get_White() * (1.0f - percentage)));
    }
}

// ---- ObjColorDungeonNPC.cs
auto ::ProjectZ::InGame::GameObjects::NPCs::ObjColorDungeonNPC::__ctor_0() -> ::ProjectZ::InGame::GameObjects::NPCs::ObjColorDungeonNPC* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(2576));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjColorDungeonNPC::__ctor_Map_i_i_s_b(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* personId, bool isRed) -> ::ProjectZ::InGame::GameObjects::NPCs::ObjColorDungeonNPC* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -16, 16, 16));
    (this->_personId = personId);
    (this->_isRed = isRed);
    (this->_centerPosition = ::Microsoft::Xna::Framework::Vector2((this->EntityPosition->get_X() + static_cast<float>((this->_isRed ? -8 : 8))), this->EntityPosition->get_Y()));
    (this->_sidePosition = ::Microsoft::Xna::Framework::Vector2((this->EntityPosition->get_X() + static_cast<float>((this->_isRed ? 11 : -11))), this->EntityPosition->get_Y()));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(::System::String::Concat(__S(2577), (isRed ? __S(950) : __S(1102))), false));
    this->_animator->Play_s(__S(96));
    (this->_npcState = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(::System::String::Concat(this->_personId, __S(2578))));
    if (::System::String::op_Equality(this->_npcState, __S(73)))
    {
        this->EntityPosition->Set_Vector2(this->_centerPosition);
    }
    else
    {
        if (::System::String::op_Equality(this->_npcState, __S(88)))
        {
            this->EntityPosition->Set_Vector2(this->_sidePosition);
        }
    }
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition);
    (this->_animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, sprite, ::Microsoft::Xna::Framework::Vector2::get_Zero()));
    ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* body = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -8, -16, 16, 16, 8);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent>())->__ctor_KeyChangeTemplate(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)2074, __t1, [__t1]() -> void { __t1->KeyChanged(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyCollisionComponent>())->__ctor(body, ::ProjectZ::InGame::Things::Values_CollisionTypes::Normal)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::InteractComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::InteractComponent>())->__ctor(body->BodyBox, ([&]() { auto __t2 = this; return ::System::Delegate<bool()>::Method((intptr_t)2075, __t2, [__t2]() -> bool { return __t2->Interact(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t3 = this; return ::System::Delegate<void()>::Method((intptr_t)2076, __t3, [__t3]() -> void { __t3->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(body, sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowCSpriteComponent>())->__ctor(sprite)));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjColorDungeonNPC::Update() -> void {
    if (this->_isMoving)
    {
        ::ProjectZ::InGame::Map::MapManager::ObjLink->FreezePlayer();
        (this->_movementCounter += ::ProjectZ::Game1::DeltaTime);
        float movePercentage = ::Microsoft::Xna::Framework::MathHelper::Clamp((this->_movementCounter / this->_moveTime), 0.0f, 1.0f);
        ::Microsoft::Xna::Framework::Vector2 newPosition = ::Microsoft::Xna::Framework::Vector2::Lerp(this->_startPosition, this->_endPosition, movePercentage);
        this->EntityPosition->Set_Vector2(newPosition);
        if ((movePercentage >= 1.0f))
        {
            (this->_isMoving = false);
            this->_animator->Play_s(__S(96));
            if (::System::String::op_Equality(this->_npcState, __S(88)))
            {
                ::ProjectZ::Game1::GameManager->StartDialogPath((this->_isRed ? __S(2579) : __S(2580)));
            }
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjColorDungeonNPC::Interact() -> bool {
    ::ProjectZ::Game1::GameManager->StartDialogPath(this->_personId);
    return true;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjColorDungeonNPC::KeyChanged() -> void {
    (this->_npcState = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(::System::String::Concat(this->_personId, __S(2578))));
    ::System::String* moveString = ::System::String::Concat(this->_personId, __S(2581));
    ::System::String* moveValue = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(moveString);
    if (!::System::String::op_Equality(moveValue, static_cast<::System::String*>(nullptr)))
    {
        this->_animator->Play_s(__S(232));
        (this->_startPosition = this->EntityPosition->get_Position());
        if (::System::String::op_Equality(this->_npcState, __S(73)))
        {
            (this->_endPosition = this->_centerPosition);
        }
        else
        {
            (this->_endPosition = this->_sidePosition);
        }
        this->_animationComponent->set_MirroredH(((this->_startPosition).X < (this->_endPosition).X));
        (this->_moveTime = (((::System::Math::Abs(((this->_startPosition).X - (this->_endPosition).X)) / 0.375f) / 60.0f) * 1000.0f));
        (this->_isMoving = true);
        (this->_movementCounter = 0.0f);
        ::ProjectZ::Game1::GameManager->SaveManager->RemoveString(moveString);
    }
}

// ---- ObjLetterBird.cs
auto ::ProjectZ::InGame::GameObjects::NPCs::ObjLetterBird::__ctor_0() -> ::ProjectZ::InGame::GameObjects::NPCs::ObjLetterBird* {
    this->_flyTime = 850;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(2648));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjLetterBird::__ctor_Map_i_i_s(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* animationId) -> ::ProjectZ::InGame::GameObjects::NPCs::ObjLetterBird* {
    this->_flyTime = 850;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -16, 16, 16));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -6, -8, 12, 8, 8); (__t1->MoveCollision = ([&]() { auto __t2 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)2130, __t2, [__t2](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t2->OnCollision(__a0); }); }())); (__t1->CollisionTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(129)); (__t1->Bounciness = 0.25f); (__t1->Drag = 0.9f); (__t1->Gravity = -0.15f); return __t1; }()));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(animationId, false));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition);
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, sprite, ::Microsoft::Xna::Framework::Vector2(-8.0f, -16.0f));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateIdle = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t3 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t3->Init = ([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)2131, __t4, [__t4]() -> void { __t4->InitIdle(); }); }())); return __t3; }());
    stateIdle->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(1049), false);
            return;
        }), 500, 1500)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateWalking = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t6 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)2132, __t5, [__t5]() -> void { __t5->UpdateWalking(); }); }())); (__t6->Init = ([&]() { auto __t7 = this; return ::System::Delegate<void()>::Method((intptr_t)2133, __t7, [__t7]() -> void { __t7->InitWalking(); }); }())); return __t6; }());
    stateWalking->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(96), false);
            return;
        }), 750, 1500)));
    stateWalking->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((this->_changeDirectionSwitch = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerSwitch>())->__ctor(250))));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateFly = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t8 = this; return ::System::Delegate<void()>::Method((intptr_t)2134, __t8, [__t8]() -> void { __t8->UpdateFlying(); }); }()));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->States->Add(__S(96), stateIdle);
    this->_aiComponent->States->Add(__S(1049), stateWalking);
    this->_aiComponent->States->Add(__S(885), stateFly);
    this->_aiComponent->ChangeState(__S(96), false);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    ([&]() { auto __t9 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t10 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent* { auto __t12 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(this->_body->BodyBox, ([&]() { auto __t11 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)2135, __t11, [__t11](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t11->OnPush(__a0, __a1); }); }())); (__t12->RepelMultiplier = 0.5f); return __t12; }())); this->AddComponent(__t9, __t10); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(this->_body->BodyBox, ([&]() { auto __t13 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)2136, __t13, [__t13](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t13->OnHit(__a0, __a1, __a2, __a3, __a4); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent>())->__ctor(this->_body, sprite)));
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow>())->__ctor_Map_GameObject_i_s(map, static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(924));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjLetterBird::InitIdle() -> void {
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    this->_animator->Play_s(::System::String::Concat(__S(1041), ::System::ToStr(this->_direction)));
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjLetterBird::InitWalking() -> void {
    float rotation = (static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(0, 628)) / 100.0f);
    (this->_body->VelocityTarget = ((::Microsoft::Xna::Framework::Vector2(static_cast<float>(::System::Math::Sin(static_cast<double>(rotation))), static_cast<float>(::System::Math::Cos(static_cast<double>(rotation)))) * static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(35, 55))) / 100.0f));
    (this->_direction = (((this->_body->VelocityTarget).X < 0.0f) ? 0 : 1));
    this->_animator->Play_s(::System::String::Concat(__S(1041), ::System::ToStr(this->_direction)));
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjLetterBird::UpdateWalking() -> void {
    if (this->_body->IsGrounded)
    {
        ((this->_body->Velocity).Z = 1.0f);
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjLetterBird::ToFlying() -> void {
    (this->_body->IgnoresZ = true);
    (this->_direction = (((this->_body->VelocityTarget).X < 0.0f) ? 0 : 1));
    this->_animator->Play_s(::System::String::Concat(__S(1128), ::System::ToStr(this->_direction)));
    this->_aiComponent->ChangeState(__S(885), false);
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjLetterBird::UpdateFlying() -> void {
    (this->_flyCounter += ::ProjectZ::Game1::DeltaTime);
    (this->EntityPosition->Z = (static_cast<float>(::System::Math::Sin((static_cast<double>((this->_flyCounter / static_cast<float>(this->_flyTime))) * 3.141592653589793))) * 8.0f));
    if ((this->_flyCounter >= static_cast<float>(this->_flyTime)))
    {
        (this->_flyCounter = 0.0f);
        (this->_body->IgnoresZ = false);
        this->_aiComponent->ChangeState(__S(1049), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjLetterBird::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    ::Microsoft::Xna::Framework::Vector2 playerDir = (this->EntityPosition->get_Position() - ::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position());
    if ((playerDir != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
    {
        (playerDir).Normalize();
    }
    (this->_body->VelocityTarget = (playerDir * 0.75f));
    this->ToFlying();
    return ::ProjectZ::InGame::Things::Values_HitCollision::Blocking;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjLetterBird::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    if ((type == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Continues))
    {
        (this->_body->Velocity = (::Microsoft::Xna::Framework::Vector3((direction).X, (direction).Y, 0.0f) * 0.65f));
    }
    else
    {
        if ((type == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact))
        {
            (this->_body->Velocity = (::Microsoft::Xna::Framework::Vector3((direction).X, (direction).Y, (this->_body->Velocity).Z) * 1.5f));
        }
    }
    return true;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjLetterBird::OnCollision(::ProjectZ::InGame::Things::Values_BodyCollision moveCollision) -> void {
    if (((!this->_changeDirectionSwitch->State) || !::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(1049))))
    {
        return;
    }
    this->_changeDirectionSwitch->Reset();
    if (((moveCollision & ::ProjectZ::InGame::Things::Values_BodyCollision::Horizontal) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)))
    {
        ((this->_body->VelocityTarget).X = ((-(this->_body->VelocityTarget).X) * 0.5f));
    }
    else
    {
        if (((moveCollision & ::ProjectZ::InGame::Things::Values_BodyCollision::Vertical) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)))
        {
            ((this->_body->VelocityTarget).Y = ((-(this->_body->VelocityTarget).Y) * 0.5f));
        }
    }
    if (((moveCollision & static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(96)) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)))
    {
        (this->_direction = (((this->_body->VelocityTarget).X < 0.0f) ? 0 : 1));
        this->_animator->Play_s(::System::String::Concat(__S(1041), ::System::ToStr(this->_direction)));
    }
}

// ---- ObjTrendy.cs
auto ::ProjectZ::InGame::GameObjects::NPCs::ObjTrendy::__ctor_0() -> ::ProjectZ::InGame::GameObjects::NPCs::ObjTrendy* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(2171));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjTrendy::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::NPCs::ObjTrendy* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -16, 16, 16));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(2776), false));
    this->_animator->Play_s(__S(246));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -4, -8, 8, 8, 8); (__t1->RestAdditionalMovement = false); (__t1->Gravity = -0.15f); (__t1->Bounciness = 0.5f); (__t1->MoveCollision = ([&]() { auto __t2 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)2244, __t2, [__t2](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t2->OnMoveCollision(__a0); }); }())); return __t1; }()));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* box = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, -7.0f, -14.0f, 14.0f, 14.0f, 8.0f);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BoxCollisionComponent>())->__ctor(box, static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(278544))));
    ([&]() { auto __t3 = ::ProjectZ::InGame::GameObjects::Base::Components::InteractComponent::Index; auto __t4 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_interactComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::InteractComponent>())->__ctor(box, ([&]() { auto __t5 = this; return ::System::Delegate<bool()>::Method((intptr_t)2245, __t5, [__t5]() -> bool { return __t5->Interact(); }); }())))); this->AddComponent(__t3, __t4); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)2246, __t6, [__t6]() -> void { __t6->Update(); }); }()))));
    ([&]() { auto __t7 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index; auto __t8 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent* { auto __t9 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, this->_sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer); (__t9->WaterOutline = false); return __t9; }())); this->AddComponent(__t7, __t8); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent>())->__ctor(this->_body, this->_sprite)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent>())->__ctor_KeyChangeTemplate(([&]() { auto __t10 = this; return ::System::Delegate<void()>::Method((intptr_t)2247, __t10, [__t10]() -> void { __t10->OnKeyChange(); }); }()))));
    ::ProjectZ::Game1::GameManager->SaveManager->SetString(__S(1464), __S(7));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjTrendy::Update() -> void {
    if (((!this->_grabbed) && this->_body->IgnoresZ))
    {
        (this->_grabbed = true);
        this->_animator->Play_s(__S(922));
    }
    if ((this->_grabbed && (!this->_body->IgnoresZ)))
    {
        (this->_fallen = true);
        this->_animator->Play_s(__S(1183));
    }
    if (((((this->_fallen && (!this->_endDialog)) && (this->_body->AdditionalMovementVT == ::Microsoft::Xna::Framework::Vector2::get_Zero())) && (this->EntityPosition->Z == 0.0f)) && ((this->_body->Velocity).Z == 0.0f)))
    {
        (this->_endDialog = true);
        ::ProjectZ::Game1::GameManager->StartDialogPath(__S(2777));
    }
    if (this->_grabbed)
    {
        ::ProjectZ::InGame::Map::MapManager::ObjLink->FreezePlayer();
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjTrendy::OnKeyChange() -> void {
    bool npcActive = ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s_s(__S(1464), __S(7)), __S(7));
    (this->_interactComponent->IsActive = npcActive);
    if (npcActive)
    {
        ::ProjectZ::Game1::GameManager->SaveManager->RemoveString(__S(1464));
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjTrendy::OnMoveCollision(::ProjectZ::InGame::Things::Values_BodyCollision collision) -> void {
    if (((collision & ::ProjectZ::InGame::Things::Values_BodyCollision::Floor) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)))
    {
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(194), true, 1.0f, 0.0f, false, 0.0f);
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjTrendy::Interact() -> bool {
    ::ProjectZ::Game1::GameManager->StartDialogPath(__S(2778));
    return true;
}

// ---- ObjBed.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjBed::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Things::ObjBed* {
    this->_transitionCounter = 2750.0f;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1425));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjBed::__ctor_Map_i_i_s_s(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* nextMap, ::System::String* lampKey) -> ::ProjectZ::InGame::GameObjects::Things::ObjBed* {
    this->_transitionCounter = 2750.0f;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(0, 0, 16, 32));
    (this->_nextMap = nextMap);
    (this->_lampKey = lampKey);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* boxPushable = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, 0.0f, 0.0f, 16.0f, (32.0f - (::ProjectZ::InGame::Map::MapManager::ObjLink->get_BodyRectangle()).Height), 8.0f);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(boxPushable, ([&]() { auto __t1 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)1430, __t1, [__t1](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t1->OnPush(__a0, __a1); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t2 = this; return ::System::Delegate<void()>::Method((intptr_t)1431, __t2, [__t2]() -> void { __t2->Update(); }); }()))));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjBed::IsStateValid() -> bool {
    return (!(((::ProjectZ::InGame::Map::MapManager::ObjLink->IsAttackingState() || ::ProjectZ::InGame::Map::MapManager::ObjLink->IsChargingState()) || ::ProjectZ::InGame::Map::MapManager::ObjLink->IsBlockingState()) || ::ProjectZ::InGame::Map::MapManager::ObjLink->IsJumpingState()));
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjBed::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType pushType) -> bool {
    if ((bool)(this->IsStateValid() & (!this->_startBed)))
    {
        (this->_startBed = true);
        ::ProjectZ::Game1::AudioManager->SetMusic(29, 1, true);
        ::ProjectZ::InGame::Map::MapManager::ObjLink->StartRailJump(::Microsoft::Xna::Framework::Vector2((this->EntityPosition->get_X() + 8.0f), (this->EntityPosition->get_Y() + 21.0f)), 1.0f, 1.0f, 0.0f);
        ::ProjectZ::InGame::Map::MapManager::ObjLink->StartBedTransition();
    }
    return false;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjBed::Update() -> void {
    if (((!this->_startBed) || this->_startTransition))
    {
        return;
    }
    (::ProjectZ::Game1::GameManager->InGameOverlay->DisableInventoryToggle = true);
    (this->_transitionCounter -= ::ProjectZ::Game1::DeltaTime);
    if (((this->_lightState < 4) && (this->_transitionCounter < static_cast<float>((1750 - (this->_lightState * 250))))))
    {
        (this->_lightState++);
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(::System::String::Concat(this->_lampKey, ::System::ToStr(this->_lightState)), __S(7));
    }
    if ((this->_transitionCounter < 0.0f))
    {
        (this->_startTransition = true);
        (::ProjectZ::InGame::Map::MapManager::ObjLink->MapTransitionStart = ::System::Nullable<::Microsoft::Xna::Framework::Vector2>((::Microsoft::Xna::Framework::Vector2)(::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position())));
        (::ProjectZ::InGame::Map::MapManager::ObjLink->MapTransitionEnd = ::System::Nullable<::Microsoft::Xna::Framework::Vector2>((::Microsoft::Xna::Framework::Vector2)(::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position())));
        ::ProjectZ::InGame::GameSystems::MapTransitionSystem* transitionSystem = ::System::cast<::ProjectZ::InGame::GameSystems::MapTransitionSystem>(::ProjectZ::Game1::GameManager->GameSystems->get_Item(::System::TypeOf<::ProjectZ::InGame::GameSystems::MapTransitionSystem>()));
        transitionSystem->AppendMapChange_s_s(this->_nextMap, __S(1426));
        (transitionSystem->StartDreamTransition = true);
    }
}

// ---- ObjButtonLeave.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjButtonLeave::__ctor(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* strKey, int32_t direction, int32_t buttonWidth, int32_t buttonHeight, bool negate, bool oneUsage) -> ::ProjectZ::InGame::GameObjects::Things::ObjButtonLeave* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->SprEditorImage = ::ProjectZ::InGame::Graphics::Resources::SprWhite);
    (this->EditorIconSource = ::Microsoft::Xna::Framework::Rectangle(0, 0, 16, 16));
    (this->EditorColor = (::Microsoft::Xna::Framework::Color::get_Yellow() * 0.5f));
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(0, 0, buttonWidth, buttonHeight));
    (this->_strKey = strKey);
    (this->_buttonDir = direction);
    (this->_negate = negate);
    (this->_oneUsage = oneUsage);
    if (::System::String::IsNullOrEmpty(this->_strKey))
    {
        (this->IsDead = true);
        return this;
    }
    (this->_collisionRectangle = ::Microsoft::Xna::Framework::Rectangle(posX, posY, buttonWidth, buttonHeight));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1470, __t1, [__t1]() -> void { __t1->Update(); }); }()))));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjButtonLeave::Update() -> void {
    (this->_isColliding = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_BodyRectangle()).Intersects(::ProjectZ::Base::RectangleF::op_Implicit(this->_collisionRectangle)));
    if (((this->_wasColliding && (!this->_isColliding)) && (((((this->_buttonDir == 0) && (static_cast<float>((this->_collisionRectangle).X) >= (::ProjectZ::InGame::Map::MapManager::ObjLink->get_BodyRectangle()).get_Right())) || ((this->_buttonDir == 2) && (static_cast<float>(((this->_collisionRectangle).X + (this->_collisionRectangle).Width)) <= (::ProjectZ::InGame::Map::MapManager::ObjLink->get_BodyRectangle()).get_Left()))) || ((this->_buttonDir == 1) && (static_cast<float>((this->_collisionRectangle).Y) >= (::ProjectZ::InGame::Map::MapManager::ObjLink->get_BodyRectangle()).get_Bottom()))) || ((this->_buttonDir == 3) && (static_cast<float>(((this->_collisionRectangle).Y + (this->_collisionRectangle).Height)) <= (::ProjectZ::InGame::Map::MapManager::ObjLink->get_BodyRectangle()).get_Top())))))
    {
        this->Activate();
    }
    (this->_wasColliding = this->_isColliding);
    (this->_isColliding = false);
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjButtonLeave::Activate() -> void {
    ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_strKey, (this->_negate ? __S(7) : __S(73)));
    if (this->_oneUsage)
    {
        this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    }
}

// ---- ObjCameraField.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjCameraField::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Things::ObjCameraField* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1448));
    (this->EditorColor = (::Microsoft::Xna::Framework::Color::get_Yellow() * 1.0f));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjCameraField::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Things::ObjCameraField* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(0, 0, 16, 16));
    return this;
}

// ---- ObjCameraFieldEnding.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjCameraFieldEnding::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Things::ObjCameraFieldEnding* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1448));
    (this->EditorColor = (::Microsoft::Xna::Framework::Color::get_Green() * 1.0f));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjCameraFieldEnding::__ctor_Map_i_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, int32_t index_) -> ::ProjectZ::InGame::GameObjects::Things::ObjCameraFieldEnding* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(0, 0, 16, 16));
    (this->Index = index_);
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjCameraFieldEnding::get_Position() -> ::Microsoft::Xna::Framework::Vector2 {
    return ([&]() -> ::Microsoft::Xna::Framework::Vector2 { auto __t1 = ([&]() -> ::System::Nullable<::Microsoft::Xna::Framework::Vector2> { auto __t2 = this->EntityPosition; return __t2 != nullptr ? (::System::Nullable<::Microsoft::Xna::Framework::Vector2>)::System::Nullable<::Microsoft::Xna::Framework::Vector2>(__t2->get_Position()) : ::System::Nullable<::Microsoft::Xna::Framework::Vector2>{}; }()); return __t1.HasValue ? (::Microsoft::Xna::Framework::Vector2)__t1.Value : ::Microsoft::Xna::Framework::Vector2::get_Zero(); }());
}

// ---- ObjCastleDoor.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjCastleDoor::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Things::ObjCastleDoor* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1471));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjCastleDoor::__ctor_Map_i_i_s(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* saveKey) -> ::ProjectZ::InGame::GameObjects::Things::ObjCastleDoor* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    ::ProjectZ::InGame::Graphics::DictAtlasEntry* sprite = ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(1471));
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f((static_cast<float>(posX) + (sprite->Origin).X), (static_cast<float>(posY) + (sprite->Origin).Y), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle((-static_cast<int32_t>((sprite->Origin).X)), (-static_cast<int32_t>((sprite->Origin).Y)), (sprite->SourceRectangle).Width, (sprite->SourceRectangle).Height));
    if ((!::System::String::op_Equality(saveKey, static_cast<::System::String*>(nullptr)) && ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(saveKey), __S(73))))
    {
        (this->IsDead = true);
        return this;
    }
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* cSprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_DictAtlasEntry_CPosition(sprite, this->EntityPosition);
    ::Microsoft::Xna::Framework::Rectangle collisionRect = ::Microsoft::Xna::Framework::Rectangle((-static_cast<int32_t>((sprite->Origin).X)), ((-static_cast<int32_t>((sprite->Origin).Y)) + 16), 48, 16);
    ::Microsoft::Xna::Framework::Rectangle carriableRect = ::Microsoft::Xna::Framework::Rectangle(((collisionRect).X + 1), ((collisionRect).Y + 1), ((collisionRect).Width - 2), ((collisionRect).Height - 2));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* collisionBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, static_cast<float>((collisionRect).X), static_cast<float>((collisionRect).Y), 0.0f, static_cast<float>((collisionRect).Width), static_cast<float>((collisionRect).Height), 16.0f, false);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BoxCollisionComponent>())->__ctor(collisionBox, ::ProjectZ::InGame::Things::Values_CollisionTypes::Normal)));
    ([&]() { auto __t1 = ::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent::Index; auto __t2 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent* { auto __t3 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent>())->__ctor((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CRectangle>())->__ctor_CPosition_Rectangle_b(this->EntityPosition, carriableRect, false), static_cast<::System::Delegate<::Microsoft::Xna::Framework::Vector3()>*>(nullptr), static_cast<::System::Delegate<bool(::Microsoft::Xna::Framework::Vector3)>*>(nullptr), static_cast<::System::Delegate<void(::Microsoft::Xna::Framework::Vector2)>*>(nullptr)); (__t3->IsCollision = true); return __t3; }())); this->AddComponent(__t1, __t2); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent>())->__ctor(cSprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    return this;
}

// ---- ObjCrystal.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjCrystal::__ctor(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* spriteId, int32_t color, bool hardCrystal, ::System::String* dialogPath) -> ::ProjectZ::InGame::GameObjects::Things::ObjCrystal* {
    this->light_source = true;
    this->light_size = 80;
    this->light_red_1 = 240;
    this->light_grn_1 = 100;
    this->light_blu_1 = 255;
    this->light_bright_1 = 1.0f;
    this->light_red_2 = 255;
    this->light_grn_2 = 255;
    this->light_blu_2 = 255;
    this->light_bright_2 = 0.25f;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map_s(map, spriteId);
    ::System::String* modFile = ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::get_PathLAHDMods(), __S(1497));
    ::ProjectZ::InGame::Things::ModFile::Parse(modFile, static_cast<::System::Object*>(this));
    ::ProjectZ::InGame::Graphics::DictAtlasEntry* sprite = ::ProjectZ::InGame::Graphics::Resources::GetSprite(spriteId);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-40, -48, 80, 80));
    (this->_spriteId = spriteId);
    (this->_colorIndex = color);
    (this->_isHardCrystal = hardCrystal);
    (this->_dialogPath = dialogPath);
    (this->_lightColor = ((color == 0) ? (::Microsoft::Xna::Framework::Color(this->light_red_1, this->light_grn_1, this->light_blu_1) * this->light_bright_1) : (::Microsoft::Xna::Framework::Color(this->light_red_2, this->light_grn_2, this->light_blu_2) * this->light_bright_2)));
    (this->_hardCollideBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_f_f_f_f_f_f(static_cast<float>(posX), static_cast<float>((posY + 4)), 0.0f, 16.0f, 12.0f, 16.0f));
    (this->_softCollideBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -7.0f, -14.0f, 0.0f, 14.0f, 14.0f, 8.0f, false));
    (this->_softHittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -8.0f, -16.0f, 0.0f, 16.0f, 16.0f, 8.0f, false));
    if (this->_isHardCrystal)
    {
        ([&]() { auto __t1 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t2 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent* { auto __t4 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(this->_hardCollideBox, ([&]() { auto __t3 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)1503, __t3, [__t3](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t3->OnPush(__a0, __a1); }); }())); (__t4->InertiaTime = 50); return __t4; }())); this->AddComponent(__t1, __t2); }());
    }
    ([&]() { auto __t5 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t6 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* { auto __t8 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor((this->_isHardCrystal ? this->_hardCollideBox : this->_softHittableBox), ([&]() { auto __t7 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)1504, __t7, [__t7](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t7->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())); (__t8->RespondCrystalSmash = true); (__t8->RespondClassicSword = (!this->_isHardCrystal)); return __t8; }())); this->AddComponent(__t5, __t6); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BoxCollisionComponent>())->__ctor((this->_isHardCrystal ? this->_hardCollideBox : this->_softCollideBox), ::ProjectZ::InGame::Things::Values_CollisionTypes::Normal)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawSpriteComponent>())->__ctor_s_CPosition_Vector2_i(spriteId, this->EntityPosition, ::Microsoft::Xna::Framework::Vector2(-8.0f, -16.0f), ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::LightDrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::LightDrawComponent>())->__ctor_DrawTemplate(([&]() { auto __t9 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)1505, __t9, [__t9](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t9->DrawLight(__a0); }); }()))));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjCrystal::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType pushType) -> bool {
    if ((pushType == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact))
    {
        return false;
    }
    if (((!::ProjectZ::InGame::Things::GameSettings::NoHelperText) && ::System::String::op_Equality(this->_dialogPath, __S(1498))))
    {
        ::ProjectZ::Game1::GameManager->StartDialogPath(this->_dialogPath);
    }
    return false;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjCrystal::DrawLight(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    if ((this->light_source && ::ProjectZ::InGame::Things::GameSettings::ObjectLights))
    {
        ::Microsoft::Xna::Framework::Rectangle _lightRectangle = ::Microsoft::Xna::Framework::Rectangle((static_cast<int32_t>(this->EntityPosition->get_X()) - (this->light_size / 2)), ((static_cast<int32_t>(this->EntityPosition->get_Y()) - 8) - (this->light_size / 2)), this->light_size, this->light_size);
        ::ProjectZ::InGame::Graphics::DrawHelper::DrawLight(spriteBatch, _lightRectangle, this->_lightColor);
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjCrystal::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if ((((((((hitType == ::ProjectZ::InGame::Things::HitType::Bow) || (hitType == ::ProjectZ::InGame::Things::HitType::Bomb)) || (hitType == ::ProjectZ::InGame::Things::HitType::BombArrow)) || (hitType == ::ProjectZ::InGame::Things::HitType::Boomerang)) || (hitType == ::ProjectZ::InGame::Things::HitType::Hookshot)) || (hitType == ::ProjectZ::InGame::Things::HitType::MagicRod)) || (hitType == ::ProjectZ::InGame::Things::HitType::MagicPowder)))
    {
        return static_cast<::ProjectZ::InGame::Things::Values_HitCollision>(280);
    }
    bool classicSword = ((((!this->_isHardCrystal) && ::ProjectZ::InGame::Map::MapManager::ObjLink->get_ClassicSword()) && ((hitType & ::ProjectZ::InGame::Things::HitType::Sword) != static_cast<::ProjectZ::InGame::Things::HitType>(0))) && (!::ProjectZ::InGame::Map::MapManager::ObjLink->IsPoking));
    bool swordShotHit = (((!this->_isHardCrystal) && (hitType == ::ProjectZ::InGame::Things::HitType::SwordShot)) && ((!::ProjectZ::InGame::Things::GameSettings::SwBeamShrubs) || (static_cast<::System::Object*>(::ProjectZ::Game1::GameManager->GetItem(__S(407))) == static_cast<::System::Object*>(nullptr))));
    bool dashClusters = ((!this->_isHardCrystal) && ((((hitType & ::ProjectZ::InGame::Things::HitType::SwordHold) != static_cast<::ProjectZ::InGame::Things::HitType>(0)) || (hitType == ::ProjectZ::InGame::Things::HitType::CrystalSmash)) || (hitType == ::ProjectZ::InGame::Things::HitType::PegasusBootsPush)));
    bool crystalSmash = ((this->_isHardCrystal && (hitType != ::ProjectZ::InGame::Things::HitType::CrystalSmash)) && (hitType != ::ProjectZ::InGame::Things::HitType::PegasusBootsSword));
    if ((((classicSword || swordShotHit) || dashClusters) || crystalSmash))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    ::ProjectZ::InGame::GameObjects::ObjLink* player{};
    if (((((player = dynamic_cast<::ProjectZ::InGame::GameObjects::ObjLink*>(gameObject)) != nullptr)) && (((hitType & ::ProjectZ::InGame::Things::HitType::Sword) != static_cast<::ProjectZ::InGame::Things::HitType>(0)) || ((hitType & ::ProjectZ::InGame::Things::HitType::SwordPoke) != static_cast<::ProjectZ::InGame::Things::HitType>(0)))))
    {
        ::ProjectZ::Base::RectangleF collidingRec = ((player->SwordDamageBox).Rectangle()).GetIntersection((this->_softHittableBox->Box).Rectangle());
        float collidingArea = ((collidingRec).Width * (collidingRec).Height);
        if ((collidingArea < 24.0f))
        {
            return ::ProjectZ::InGame::Things::Values_HitCollision::None;
        }
    }
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1157), true, 1.0f, 0.0f, false, 0.0f);
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::CrystalRespawner>())->__ctor(this->Map, (static_cast<int32_t>(this->EntityPosition->get_X()) - 8), (static_cast<int32_t>(this->EntityPosition->get_Y()) - 16), this->_spriteId, this->_dialogPath, this->_isHardCrystal, this->_colorIndex)));
    float mult = (((hitType == ::ProjectZ::InGame::Things::HitType::PegasusBootsSword) || (hitType == ::ProjectZ::InGame::Things::HitType::CrystalSmash)) ? 1.0f : 0.25f);
    float velZ = 0.5f;
    float diff = 200.0f;
    ::Microsoft::Xna::Framework::Vector3 vector0 = (((::Microsoft::Xna::Framework::Vector3(-1.0f, -1.0f, 0.0f) * static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(50, 75))) / diff) + ::Microsoft::Xna::Framework::Vector3((direction * mult), velZ));
    ::Microsoft::Xna::Framework::Vector3 vector1 = (((::Microsoft::Xna::Framework::Vector3(-1.0f, 0.0f, 0.0f) * static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(50, 75))) / diff) + ::Microsoft::Xna::Framework::Vector3((direction * mult), velZ));
    ::Microsoft::Xna::Framework::Vector3 vector2 = (((::Microsoft::Xna::Framework::Vector3(1.0f, -1.0f, 0.0f) * static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(50, 75))) / diff) + ::Microsoft::Xna::Framework::Vector3((direction * mult), velZ));
    ::Microsoft::Xna::Framework::Vector3 vector3 = (((::Microsoft::Xna::Framework::Vector3(1.0f, 0.0f, 0.0f) * static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(50, 75))) / diff) + ::Microsoft::Xna::Framework::Vector3((direction * mult), velZ));
    ::ProjectZ::InGame::GameObjects::Things::ObjSmallStone* stone0 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSmallStone>())->__ctor(this->Map, (static_cast<int32_t>(this->EntityPosition->get_X()) + 2), (static_cast<int32_t>(this->EntityPosition->get_Y()) - 10), ::ProjectZ::Game1::RandomNumber->Next(4, 8), vector0, false, 0);
    ::ProjectZ::InGame::GameObjects::Things::ObjSmallStone* stone1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSmallStone>())->__ctor(this->Map, (static_cast<int32_t>(this->EntityPosition->get_X()) + 2), (static_cast<int32_t>(this->EntityPosition->get_Y()) - 6), ::ProjectZ::Game1::RandomNumber->Next(4, 8), vector1, false, 0);
    ::ProjectZ::InGame::GameObjects::Things::ObjSmallStone* stone2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSmallStone>())->__ctor(this->Map, (static_cast<int32_t>(this->EntityPosition->get_X()) + 6), (static_cast<int32_t>(this->EntityPosition->get_Y()) - 10), ::ProjectZ::Game1::RandomNumber->Next(4, 8), vector2, false, 0);
    ::ProjectZ::InGame::GameObjects::Things::ObjSmallStone* stone3 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSmallStone>())->__ctor(this->Map, (static_cast<int32_t>(this->EntityPosition->get_X()) + 6), (static_cast<int32_t>(this->EntityPosition->get_Y()) - 6), ::ProjectZ::Game1::RandomNumber->Next(4, 8), vector3, false, 0);
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(stone0));
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(stone1));
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(stone2));
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(stone3));
    if (((hitType & ::ProjectZ::InGame::Things::HitType::Sword) != static_cast<::ProjectZ::InGame::Things::HitType>(0)))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::NoneBlocking;
    }
    return ::ProjectZ::InGame::Things::Values_HitCollision::Blocking;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjCrystal::get_IsHardCrystal() -> bool {
    return this->_isHardCrystal;
}

// ---- ObjLeverStone.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjLeverStone::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Things::ObjLeverStone* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1580));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjLeverStone::__ctor_Map_i_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, int32_t direction) -> ::ProjectZ::InGame::GameObjects::Things::ObjLeverStone* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(0, 0, 16, 16));
    (this->_startPosition = ::Microsoft::Xna::Framework::Vector2(static_cast<float>(posX), static_cast<float>(posY)));
    (this->_endPosition = (::Microsoft::Xna::Framework::Vector2(static_cast<float>(posX), static_cast<float>(posY)) + (::ProjectZ::InGame::GameObjects::Base::AnimationHelper::DirectionOffset->at(direction) * 16.0f)));
    (this->_box = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, 0.0f, 0.0f, 0.0f, 16.0f, 16.0f, 32.0f, false));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, 1.0f, 1.0f, 0.0f, 14.0f, 14.0f, 30.0f, false);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageBox, ::ProjectZ::InGame::Things::HitType::Object, 2)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BoxCollisionComponent>())->__ctor(this->_box, ::ProjectZ::InGame::Things::Values_CollisionTypes::Normal)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::MovingSolidComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::MovingSolidComponent>())->__ctor(this->_box)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1578, __t1, [__t1]() -> void { __t1->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawSpriteComponent>())->__ctor_s_CPosition_Vector2_i(__S(1580), this->EntityPosition, ::Microsoft::Xna::Framework::Vector2::get_Zero(), ::ProjectZ::InGame::Things::Values::LayerBottom)));
    this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjLeverStone::Update() -> void {
    this->EntityPosition->Set_Vector2(::Microsoft::Xna::Framework::Vector2::Lerp(this->_startPosition, this->_endPosition, ::ProjectZ::InGame::GameObjects::Things::ObjPullLever::LeverState));
}

// ---- ObjObjectHider.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjObjectHider::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Things::ObjObjectHider* {
    this->_objectList = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1603));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjObjectHider::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Things::ObjObjectHider* {
    this->_objectList = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    if (::ProjectZ::Game1::GameManager->HasMagnifyingLens)
    {
        (this->IsDead = true);
        return this;
    }
    (this->_hiddenField = map->GetField_i_i(posX, posY));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1604, __t1, [__t1]() -> void { __t1->Update(); }); }()))));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjObjectHider::Update() -> void {
    if ((!this->_init))
    {
        (this->_init = true);
        this->Map->Objects->GetComponentList(this->_objectList, (this->_hiddenField).X, (this->_hiddenField).Y, (this->_hiddenField).Width, (this->_hiddenField).Height, ::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Mask);
        this->SetVisibility(false);
    }
    if (::ProjectZ::Game1::GameManager->HasMagnifyingLens)
    {
        this->SetVisibility(true);
        this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjObjectHider::SetVisibility(bool visibility) -> void {
    for (::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject : ::System::iter(*(this->_objectList)))
    {
        if ((dynamic_cast<::ProjectZ::InGame::GameObjects::Things::ObjSprite*>(gameObject) != nullptr))
        {
            continue;
        }
        if (((((gameObject->Tags != ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy) && (!(dynamic_cast<::ProjectZ::InGame::GameObjects::Things::ObjSprite*>(gameObject) != nullptr))) && (!(dynamic_cast<::ProjectZ::InGame::GameObjects::NPCs::ObjPersonNew*>(gameObject) != nullptr))) && (!(dynamic_cast<::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow*>(gameObject) != nullptr))))
        {
            continue;
        }
        if ((((dynamic_cast<::ProjectZ::InGame::GameObjects::NPCs::ObjPersonNew*>(gameObject) != nullptr) || (dynamic_cast<::ProjectZ::InGame::GameObjects::Things::ObjSprite*>(gameObject) != nullptr)) || (dynamic_cast<::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow*>(gameObject) != nullptr)))
        {
            gameObject->set_IsActive(visibility);
            continue;
        }
        if ((static_cast<::System::Object*>(gameObject->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index)) != static_cast<::System::Object*>(nullptr)))
        {
            (::System::cast<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent>(gameObject->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index))->IsActive = visibility);
        }
        if ((static_cast<::System::Object*>(gameObject->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index)) != static_cast<::System::Object*>(nullptr)))
        {
            (::System::cast<::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent>(gameObject->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index))->IsActive = visibility);
        }
    }
}

// ---- ObjPowder.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjPowder::__ctor(::ProjectZ::InGame::Map::Map* map, float posX, float posY, float posZ, bool playerPowder) -> ::ProjectZ::InGame::GameObjects::Things::ObjPowder* {
    this->_sourceRectangle = ::Microsoft::Xna::Framework::Rectangle(1, 145, 4, 4);
    this->_points = ::System::Array<::Microsoft::Xna::Framework::Vector3>::New(3);
    this->_velocity = ::System::Array<::Microsoft::Xna::Framework::Vector3>::New(3);
    this->_live = ::System::Array<float>::New(3);
    this->powder_damage = 2;
    this->powder_gravity = 5.0f;
    this->light_source = true;
    this->light_red = 230;
    this->light_grn = 230;
    this->light_blu = 255;
    this->light_bright = 0.35f;
    this->light_size = 20;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    ::System::String* modFile = ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::get_PathLAHDMods(), __S(1611));
    ::ProjectZ::InGame::Things::ModFile::Parse(modFile, static_cast<::System::Object*>(this));
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(posX, posY, posZ));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -16, 16, 16));
    (this->_points->at(0) = ::Microsoft::Xna::Framework::Vector3(posX, posY, (posZ + 7.0f)));
    (this->_points->at(1) = ::Microsoft::Xna::Framework::Vector3((posX - 1.0f), posY, (posZ + 6.0f)));
    (this->_points->at(2) = ::Microsoft::Xna::Framework::Vector3((posX + 1.0f), posY, (posZ + 6.0f)));
    (this->_velocity->at(0) = ::Microsoft::Xna::Framework::Vector3(0.0f, 0.0f, 0.0f));
    (this->_velocity->at(1) = ::Microsoft::Xna::Framework::Vector3((static_cast<float>((-::ProjectZ::Game1::RandomNumber->Next(50, 150))) / 1000.0f), 0.0f, 0.0f));
    (this->_velocity->at(2) = ::Microsoft::Xna::Framework::Vector3((static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(50, 150)) / 1000.0f), 0.0f, 0.0f));
    (this->_live->at(0) = 1.0f);
    (this->_live->at(1) = 1.0f);
    (this->_live->at(2) = 1.0f);
    if (playerPowder)
    {
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1612), true, 1.0f, 0.0f, false, 0.0f);
    }
    else
    {
        (this->_damage = true);
    }
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1622, __t1, [__t1]() -> void { __t1->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent>())->__ctor_DrawTemplate_i_CPosition(([&]() { auto __t2 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)1623, __t2, [__t2](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t2->Draw(__a0); }); }()), ::ProjectZ::InGame::Things::Values::LayerPlayer, this->EntityPosition)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::LightDrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::LightDrawComponent>())->__ctor_DrawTemplate(([&]() { auto __t3 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)1624, __t3, [__t3](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t3->DrawLight(__a0); }); }()))));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjPowder::GetPowderAttackBox() -> ::ProjectZ::Base::Box {
    int32_t key = ::ProjectZ::InGame::Map::MapManager::ObjLink->Direction;
    ::System::ValueTuple<int32_t, int32_t, int32_t, int32_t> offsets = ([&]() -> ::System::ValueTuple<int32_t, int32_t, int32_t, int32_t> {  auto __t1 = key; {  if ((__t1 == 1)) return ::System::ValueTuple<int32_t, int32_t, int32_t, int32_t>(-3, -13, 10, 16); } {  if ((__t1 == 2)) return ::System::ValueTuple<int32_t, int32_t, int32_t, int32_t>(-8, -10, 16, 10); } {  if ((__t1 == 3)) return ::System::ValueTuple<int32_t, int32_t, int32_t, int32_t>(-7, -10, 10, 16); } {  if (true) return ::System::ValueTuple<int32_t, int32_t, int32_t, int32_t>(-8, -10, 16, 10); } return ::System::switch_fail<::System::ValueTuple<int32_t, int32_t, int32_t, int32_t>>(); }());
    int32_t xOff{};
    int32_t yOff{};
    int32_t wOff{};
    int32_t hOff{};
    ([&]() { auto __t2 = offsets; xOff = __t2.Item1; yOff = __t2.Item2; wOff = __t2.Item3; hOff = __t2.Item4; }());
    return ::ProjectZ::Base::Box((this->EntityPosition->get_X() + static_cast<float>(xOff)), (this->EntityPosition->get_Y() + static_cast<float>(yOff)), 0.0f, static_cast<float>(wOff), static_cast<float>(hOff), 8.0f);
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjPowder::Update() -> void {
    bool finishedFalling = true;
    {
        int32_t i = 0;
        for (; (i < this->_points->get_Length()); (i++))
        {
            if (((static_cast<double>((this->_points->at(i)).Z) <= 4.5) && (!this->_damage)))
            {
                (this->_damage = true);
                (this->_hitBox = this->GetPowderAttackBox());
                this->Map->Objects->Hit_GameObject_Vector2_Box_HitType_i_b_b(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), ::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), this->EntityPosition->get_Y()), this->_hitBox, ::ProjectZ::InGame::Things::HitType::MagicPowder, this->powder_damage, false, false);
            }
            if (((this->_points->at(i)).Z <= 0.0f))
            {
                ((this->_points->at(i)).Z = 0.0f);
                (this->_live->at(i) -= (0.1f * ::ProjectZ::Game1::TimeMultiplier));
            }
            else
            {
                (this->_points->at(i) += (this->_velocity->at(i) * ::ProjectZ::Game1::TimeMultiplier));
                ((this->_velocity->at(i)).Z += (((this->powder_gravity / 100.0f) * ::ProjectZ::Game1::TimeMultiplier) * -1.0f));
            }
            if ((this->_live->at(i) > 0.0f))
            {
                (finishedFalling = false);
            }
            else
            {
                (this->_live->at(i) = 0.0f);
            }
        }
    }
    if (finishedFalling)
    {
        this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjPowder::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    {
        int32_t i = 0;
        for (; (i < this->_points->get_Length()); (i++))
        {
            ::Microsoft::Xna::Framework::Vector2 rawPosition = ::Microsoft::Xna::Framework::Vector2(((this->_points->at(i)).X - static_cast<float>(((this->_sourceRectangle).Width / 2))), (((this->_points->at(i)).Y - static_cast<float>((this->_sourceRectangle).Height)) - (this->_points->at(i)).Z));
            ::Microsoft::Xna::Framework::Vector2 position = (::ProjectZ::InGame::Things::GameSettings::PixelSnapping ? ::Microsoft::Xna::Framework::Vector2(::System::MathF::Round((rawPosition).X), ::System::MathF::Round((rawPosition).Y)) : rawPosition);
            spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::get_SprItem(), position, ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(this->_sourceRectangle)), (::Microsoft::Xna::Framework::Color::get_White() * this->_live->at(i)));
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjPowder::DrawLight(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    if ((this->light_source && ::ProjectZ::InGame::Things::GameSettings::ObjectLights))
    {
        {
            int32_t i = 0;
            for (; (i < this->_points->get_Length()); (i++))
            {
                ::ProjectZ::InGame::Graphics::DrawHelper::DrawLight(spriteBatch, ::Microsoft::Xna::Framework::Rectangle((static_cast<int32_t>((this->_points->at(i)).X) - (this->light_size / 2)), ((static_cast<int32_t>(((this->_points->at(i)).Y - (this->_points->at(i)).Z)) - 2) - (this->light_size / 2)), this->light_size, this->light_size), ((::Microsoft::Xna::Framework::Color(this->light_red, this->light_grn, this->light_blu) * this->light_bright) * this->_live->at(i)));
            }
        }
    }
}

// ---- ObjWater.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjWater::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Things::ObjWater* {
    this->_isActive = true;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1666));
    (this->EditorColor = (::Microsoft::Xna::Framework::Color::get_AliceBlue() * 0.65f));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjWater::__ctor_Map_i_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, int32_t depth) -> ::ProjectZ::InGame::GameObjects::Things::ObjWater* {
    this->_isActive = true;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(0, 0, 16, 16));
    (this->fieldX = (posX / 16));
    (this->fieldY = (posY / 16));
    this->UpdateFieldState();
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BoxCollisionComponent>())->__ctor((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_f_f_f_f_f_f(static_cast<float>(posX), static_cast<float>(posY), static_cast<float>((-10 + depth)), 16.0f, 16.0f, 10.0f), ::ProjectZ::InGame::Things::Values_CollisionTypes::Normal)));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjWater::UpdateFieldState() -> void {
    if (this->_isActive)
    {
        this->Map->AddFieldState(this->fieldX, this->fieldY, ::ProjectZ::InGame::Map::MapStates_FieldStates::Water);
    }
    else
    {
        ::ProjectZ::InGame::Map::MapStates_FieldStates fieldState = this->Map->GetFieldState_i_i(this->fieldX, this->fieldY);
        this->Map->SetFieldState(this->fieldX, this->fieldY, (fieldState ^ ::ProjectZ::InGame::Map::MapStates_FieldStates::Water));
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjWater::get_IsActive() -> bool {
    return this->_isActive;
}

void ::ProjectZ::InGame::GameObjects::Things::ObjWater::set_IsActive(bool value) {
    (this->_isActive = value);
    this->UpdateFieldState();
}

// ---- GameSystem.cs
auto ::ProjectZ::InGame::GameSystems::GameSystem::OnLoad() -> void {
}

auto ::ProjectZ::InGame::GameSystems::GameSystem::Update() -> void {
}

auto ::ProjectZ::InGame::GameSystems::GameSystem::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
}

// ---- MapShowSystem.cs
auto ::ProjectZ::InGame::GameSystems::MapShowSystem::ResetState() -> void {
    (this->_counter = 0.0f);
    (this->_targetIndex = 0);
    (this->_isActive = false);
    (this->_init = false);
    (this->_finished = false);
    (this->_finishedLoading = false);
    (this->_objectsLoadedInThread = false);
    (this->_loadingException = static_cast<::System::Exception*>(nullptr));
    (::ProjectZ::InGame::Map::Camera::LockCamera = false);
}

auto ::ProjectZ::InGame::GameSystems::MapShowSystem::OnLoad() -> void {
    if (((static_cast<::System::Object*>(this->_loadingThread) != static_cast<::System::Object*>(nullptr)) && this->_loadingThread->get_IsAlive()))
    {
        this->_loadingThread->Join();
    }
    this->ResetState();
    ::ProjectZ::Game1::CameraObjects->ClearEndingCameraList();
}

auto ::ProjectZ::InGame::GameSystems::MapShowSystem::Update() -> void {
    if ((!this->_isActive))
    {
        return;
    }
    if ((!this->_init))
    {
        if ((this->_finishedLoading && (this->_counter <= 0.0f)))
        {
            (this->_counter = 5350.0f);
            (this->_finishedLoading = false);
            (this->_init = true);
            this->FinishLoading();
        }
        else
        {
            (this->_counter -= ::ProjectZ::Game1::DeltaTime);
        }
        return;
    }
    (this->_counter -= ::ProjectZ::Game1::DeltaTime);
    if ((this->_finished && (this->_counter < 4850.0f)))
    {
        (this->_isActive = false);
        (::ProjectZ::InGame::Map::Camera::LockCamera = false);
        return;
    }
    if ((this->_counter < 0.0f))
    {
        (this->_counter += 5350.0f);
        (this->_targetIndex++);
        if ((this->_targetIndex < ::ProjectZ::Game1::CameraObjects->EndingCameraList->get_Count()))
        {
            (::ProjectZ::Game1::GameManager->MapManager->CurrentMap->CameraTarget = ::System::Nullable<::Microsoft::Xna::Framework::Vector2>((::Microsoft::Xna::Framework::Vector2)(::ProjectZ::Game1::CameraObjects->EndingCameraList->get_Item(this->_targetIndex)->get_Position())));
            ::ProjectZ::InGame::Map::MapManager::Camera->ForceUpdate(::ProjectZ::Game1::GameManager->MapManager->GetCameraTarget());
        }
        else
        {
            (this->_finished = true);
            (::ProjectZ::InGame::Map::Camera::LockCamera = false);
            ::ProjectZ::InGame::Map::Map* oldMap = ::ProjectZ::Game1::GameManager->MapManager->CurrentMap;
            (::ProjectZ::Game1::GameManager->MapManager->CurrentMap = ::ProjectZ::Game1::GameManager->MapManager->NextMap);
            (::ProjectZ::Game1::GameManager->MapManager->NextMap = oldMap);
            ::ProjectZ::Game1::GameManager->InGameOverlay->StartSequence(__S(212));
        }
    }
}

auto ::ProjectZ::InGame::GameSystems::MapShowSystem::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    if ((!this->_isActive))
    {
        return;
    }
    spriteBatch->Begin(static_cast<::Microsoft::Xna::Framework::Graphics::SpriteSortMode>(0), static_cast<::Microsoft::Xna::Framework::Graphics::BlendState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::SamplerState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::DepthStencilState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::RasterizerState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::Effect*>(nullptr), ::System::Nullable<::Microsoft::Xna::Framework::Matrix>());
    float fadePercentage = 0.0f;
    if ((this->_counter < 2750.0f))
    {
        (fadePercentage = (1.0f - ::System::MathF::Sin(((::Microsoft::Xna::Framework::MathHelper::Clamp(((this->_counter - 250.0f) / 2500.0f), 0.0f, 1.0f) * 3.1415927f) * 0.5f))));
    }
    else
    {
        if ((4850.0f < this->_counter))
        {
            (fadePercentage = ::System::MathF::Sin((((1.0f - ::Microsoft::Xna::Framework::MathHelper::Clamp(((5100.0f - this->_counter) / 250.0f), 0.0f, 1.0f)) * 3.1415927f) * 0.5f)));
        }
    }
    spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprWhite, ::Microsoft::Xna::Framework::Rectangle(0, 0, ::ProjectZ::Game1::RenderWidth, ::ProjectZ::Game1::RenderHeight), (this->TransitionColor * fadePercentage));
    spriteBatch->End();
}

auto ::ProjectZ::InGame::GameSystems::MapShowSystem::StartEnding() -> void {
    if (this->_isActive)
    {
        return;
    }
    this->ResetState();
    (this->_counter = 2750.0f);
    (this->_isActive = true);
    (::ProjectZ::InGame::Map::Camera::LockCamera = true);
    ::ProjectZ::Game1::GameManager->SaveManager->SetString(__S(2556), __S(73));
    ::ProjectZ::Game1::GameManager->SaveManager->SetString(__S(2902), __S(73));
    (this->_loadingThread = ::System::gc_new<::System::Threading::Thread>(::System::Delegate<void(::System::Object*)>::New({static_cast<::System::Object*>(this)}, [=, this](::System::Object* o) -> void
        {
            this->ThreadLoading(__S(2663));
            return;
        })));
    this->_loadingThread->set_IsBackground(true);
    this->_loadingThread->Start();
}

auto ::ProjectZ::InGame::GameSystems::MapShowSystem::ThreadLoading(::System::String* mapFileName) -> void {
    {
        ::System::Finally __finally([&] {
            (this->_finishedLoading = true);
        });
        try
        {
            ::ProjectZ::InGame::Map::Map* nextMap = ([&]() -> ::ProjectZ::InGame::Map::Map* { auto __t1 = ::ProjectZ::Game1::GameManager->MapManager; return __t1 != nullptr ? (::ProjectZ::InGame::Map::Map*)__t1->NextMap : static_cast<::ProjectZ::InGame::Map::Map*>(nullptr); }());
            if ((static_cast<::System::Object*>(nextMap) == static_cast<::System::Object*>(nullptr)))
            {
                throw static_cast<::System::Exception*>(::System::gc_new<::System::NullReferenceException>(__S(2903)));
            }
            ::ProjectZ::InGame::SaveLoad::SaveLoadMap::LoadMap_s_Map(mapFileName, nextMap);
            (nextMap->Objects != nullptr ? nextMap->Objects : (nextMap->Objects = (::System::gc_alloc<::ProjectZ::InGame::Map::ObjectManager>())->__ctor(nextMap)));
            (this->_objectsLoadedInThread = ::ProjectZ::InGame::Things::GameSettings::ThreadMapLoad);
            if (this->_objectsLoadedInThread)
            {
                this->SetUpMapObjects(nextMap->Objects);
            }
            (this->_loadingException = static_cast<::System::Exception*>(nullptr));
        }
        catch (::System::Exception* ex)
        {
            {
                (this->_loadingException = ex);
                (this->_objectsLoadedInThread = false);
                ::ProjectZ::Game1::CameraObjects->ClearEndingCameraList();
            }
        }
    }
}

auto ::ProjectZ::InGame::GameSystems::MapShowSystem::SetUpMapObjects(::ProjectZ::InGame::Map::ObjectManager* objects) -> void {
    objects->LoadObjects();
    ::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>* ravenList = objects->GetObjectsOfType_Type(::System::TypeOf<::ProjectZ::InGame::GameObjects::Enemies::EnemyRaven>());
    for (auto __e_raven : ::System::iter(*(ravenList)))
    {
        ::ProjectZ::InGame::GameObjects::Enemies::EnemyRaven* raven = ::System::cast<::ProjectZ::InGame::GameObjects::Enemies::EnemyRaven>(__e_raven);
        {
            raven->set_IsActive(false);
        }
    }
    ::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>* cameraObjects = objects->GetObjectsOfType_Type(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjCameraFieldEnding>());
    ::ProjectZ::Game1::CameraObjects->SetEndingCameraList(static_cast<::System::Collections::IEnumerable*>(cameraObjects));
}

auto ::ProjectZ::InGame::GameSystems::MapShowSystem::FinishLoading() -> void {
    if ((static_cast<::System::Object*>(this->_loadingException) != static_cast<::System::Object*>(nullptr)))
    {
        ::System::Diagnostics::Debug::WriteLine(::System::String::Concat({__S(2904), ::System::ToStr(this->_loadingException)}));
    }
    else
    {
        if ((!this->_objectsLoadedInThread))
        {
            this->SetUpMapObjects(::ProjectZ::Game1::GameManager->MapManager->NextMap->Objects);
        }
    }
    if ((::ProjectZ::Game1::CameraObjects->EndingCameraList->get_Count() == 0))
    {
        (this->_isActive = false);
        (this->_finished = true);
        (::ProjectZ::InGame::Map::Camera::LockCamera = false);
        ::ProjectZ::Game1::GameManager->InGameOverlay->StartSequence(__S(212));
        return;
    }
    ::ProjectZ::InGame::Map::Map* oldMap = ::ProjectZ::Game1::GameManager->MapManager->CurrentMap;
    (::ProjectZ::Game1::GameManager->MapManager->CurrentMap = ::ProjectZ::Game1::GameManager->MapManager->NextMap);
    (::ProjectZ::Game1::GameManager->MapManager->NextMap = oldMap);
    (::ProjectZ::Game1::GameManager->MapManager->CurrentMap->CameraTarget = ::System::Nullable<::Microsoft::Xna::Framework::Vector2>((::Microsoft::Xna::Framework::Vector2)(::ProjectZ::Game1::CameraObjects->EndingCameraList->get_Item(this->_targetIndex)->get_Position())));
    ::ProjectZ::InGame::Map::MapManager::Camera->ForceUpdate(::ProjectZ::Game1::GameManager->MapManager->GetCameraTarget());
    ::ProjectZ::Game1::GameManager->StartDialogPath(__S(2905));
}

// ---- Camera.cs
auto ::ProjectZ::InGame::Map::Camera::LoadLAHDModFile() -> void {
    ::System::String* modFile = ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::get_PathLAHDMods(), __S(3114));
    ::ProjectZ::InGame::Things::ModFile::Parse(modFile, static_cast<::System::Object*>(this));
}

auto ::ProjectZ::InGame::Map::Camera::ForceClassicCamera(bool force) -> void {
    (::ProjectZ::InGame::Map::Camera::SnapCameraTimer = 50.0f);
    (::ProjectZ::InGame::Map::Camera::ForceClassic = force);
    (::ProjectZ::Game1::ScaleChanged = true);
}

auto ::ProjectZ::InGame::Map::Camera::GetClassicBiasOffset() -> float {
    if ((((::ProjectZ::InGame::Things::GameSettings::ClassicBias == 0) || (this->_viewportHeight <= 0)) || (::ProjectZ::InGame::Things::GameSettings::ClassicBorder == 2)))
    {
        return 0.0f;
    }
    float fieldHalfHeight = ((static_cast<float>((this->fieldRect).Height) * this->Scale) / 2.0f);
    float screenHalfHeight = (static_cast<float>(this->_viewportHeight) / 2.0f);
    float room = (screenHalfHeight - fieldHalfHeight);
    if ((room <= 0.0f))
    {
        return 0.0f;
    }
    (room = ::System::MathF::Floor(room));
    return ((::ProjectZ::InGame::Things::GameSettings::ClassicBias == 1) ? (-room) : room);
}

auto ::ProjectZ::InGame::Map::Camera::QueueClassicReset(::ProjectZ::InGame::GameObjects::Base::GameObject* camField) -> void {
    (this->ClassicReset = true);
    if ((static_cast<::System::Object*>(camField) != static_cast<::System::Object*>(nullptr)))
    {
        (this->_bossField = camField);
    }
}

auto ::ProjectZ::InGame::Map::Camera::StartOffset(::Microsoft::Xna::Framework::Vector2 targetOffset, float duration) -> void {
    (this->_offsetTarget = targetOffset);
    (this->_offsetCurrent = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_offsetDuration = duration);
    (this->_offsetElapsed = 0.0f);
    (this->_offsetActive = true);
}

auto ::ProjectZ::InGame::Map::Camera::StopOffset() -> void {
    (this->_offsetActive = false);
    (this->_offsetCurrent = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_offsetTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
}

auto ::ProjectZ::InGame::Map::Camera::UpdateOffset() -> void {
    (this->_offsetElapsed += ::ProjectZ::Game1::DeltaTime);
    float t = ::Microsoft::Xna::Framework::MathHelper::Clamp((this->_offsetElapsed / this->_offsetDuration), 0.0f, 1.0f);
    (t = ((t * t) * (3.0f - (2.0f * t))));
    (this->_offsetCurrent = ::Microsoft::Xna::Framework::Vector2::Lerp(::Microsoft::Xna::Framework::Vector2::get_Zero(), this->_offsetTarget, t));
}

auto ::ProjectZ::InGame::Map::Camera::CameraSpeedCurve(float x) -> float {
    float y = ::System::MathF::Atan(x);
    if ((x > 2.0f))
    {
        (y += ((x - 2.0f) / 2.0f));
    }
    return (y + 0.1f);
}

auto ::ProjectZ::InGame::Map::Camera::ForceUpdate(::Microsoft::Xna::Framework::Vector2 lockPosition) -> void {
    (this->MoveLocation = lockPosition);
    (this->Location = lockPosition);
    (this->_lastFieldTarget = lockPosition);
    (this->_scrollStartDistance = 0.0f);
    (this->_scrollingToField = false);
}

auto ::ProjectZ::InGame::Map::Camera::SoftUpdate(::Microsoft::Xna::Framework::Vector2 position) -> void {
    if ((::ProjectZ::InGame::Map::Camera::get_ClassicMode() && ::ProjectZ::InGame::Things::GameSettings::SmoothCamera))
    {
        return;
    }
    (this->MoveLocation = (position - this->_cameraDistance));
    (this->Location = position);
    (this->_lastFieldTarget = position);
    (this->_scrollStartDistance = 0.0f);
    (this->_scrollingToField = false);
}

auto ::ProjectZ::InGame::Map::Camera::OffsetCameraDistance(::Microsoft::Xna::Framework::Vector2 offset) -> void {
    (this->_cameraDistance += offset);
}

auto ::ProjectZ::InGame::Map::Camera::StartPan(::Microsoft::Xna::Framework::Vector2 from, ::Microsoft::Xna::Framework::Vector2 to, float duration) -> void {
    (this->_panFrom = (from * this->Scale));
    (this->_panTo = (to * this->Scale));
    (this->_panDuration = duration);
    (this->_panElapsed = 0.0f);
    this->set_IsPanning(true);
    (::ProjectZ::InGame::Map::Camera::LockCamera = true);
    this->ForceUpdate(this->_panFrom);
}

auto ::ProjectZ::InGame::Map::Camera::StopPan() -> void {
    this->set_IsPanning(false);
    (::ProjectZ::InGame::Map::Camera::LockCamera = false);
}

auto ::ProjectZ::InGame::Map::Camera::UpdatePan() -> void {
    (this->_panElapsed += ::ProjectZ::Game1::DeltaTime);
    float t = ::Microsoft::Xna::Framework::MathHelper::Clamp((this->_panElapsed / this->_panDuration), 0.0f, 1.0f);
    (t = ((t * t) * (3.0f - (2.0f * t))));
    ::Microsoft::Xna::Framework::Vector2 pos = ::Microsoft::Xna::Framework::Vector2::Lerp(this->_panFrom, this->_panTo, t);
    (this->Location = pos);
    (this->MoveLocation = pos);
    if ((this->_panElapsed >= this->_panDuration))
    {
        this->StopPan();
    }
}

auto ::ProjectZ::InGame::Map::Camera::SetBounds(int32_t viewportWidth, int32_t viewportHeight) -> void {
    (this->_viewportWidth = viewportWidth);
    (this->_viewportHeight = viewportHeight);
}

auto ::ProjectZ::InGame::Map::Camera::GetCameraRectangle() -> ::Microsoft::Xna::Framework::Rectangle {
    ::Microsoft::Xna::Framework::Rectangle rectangle = ::Microsoft::Xna::Framework::Rectangle((static_cast<int32_t>(this->get_RoundX()) - (this->_viewportWidth / 2)), (static_cast<int32_t>(this->get_RoundY()) - (this->_viewportHeight / 2)), this->_viewportWidth, this->_viewportHeight);
    return rectangle;
}

auto ::ProjectZ::InGame::Map::Camera::GetGameView() -> ::Microsoft::Xna::Framework::Rectangle {
    ::Microsoft::Xna::Framework::Rectangle rectangle = ::Microsoft::Xna::Framework::Rectangle((static_cast<int32_t>((this->get_RoundX() / this->Scale)) - static_cast<int32_t>((static_cast<float>((this->_viewportWidth / 2)) / this->Scale))), (static_cast<int32_t>((this->get_RoundY() / this->Scale)) - static_cast<int32_t>((static_cast<float>((this->_viewportHeight / 2)) / this->Scale))), static_cast<int32_t>((static_cast<float>(this->_viewportWidth) / this->Scale)), static_cast<int32_t>((static_cast<float>(this->_viewportHeight) / this->Scale)));
    return rectangle;
}

auto ::ProjectZ::InGame::Map::Camera::GetFieldCenter() -> ::Microsoft::Xna::Framework::Vector2 {
    bool useOverride = ((::ProjectZ::Game1::CameraObjects->CameraFieldCoords != ::Microsoft::Xna::Framework::Vector2::get_Zero()) && (!::ProjectZ::InGame::Map::MapManager::ObjLink->Map->IsOverworld));
    (this->fieldRect = (useOverride ? ::ProjectZ::InGame::Map::MapManager::ObjLink->Map->GetField_Vector2(::ProjectZ::Game1::CameraObjects->CameraFieldCoords) : (((::ProjectZ::InGame::Map::MapManager::ObjLink->CurrentField).Width > 0) ? ::ProjectZ::InGame::Map::MapManager::ObjLink->CurrentField : ::ProjectZ::InGame::Map::MapManager::ObjLink->Map->GetField_Vector2(::ProjectZ::InGame::Map::MapManager::ObjLink->get_FieldScrollPoint()))));
    // 3DS port (hand edit, also on the host): the classic scale can be fractional (1.875), see Game1::UpdateScale.
    int32_t rectCenterX = static_cast<int32_t>(::System::MathF::Round((static_cast<float>(((this->fieldRect).X + ((this->fieldRect).Width / 2))) * this->Scale)));
    int32_t rectCenterY = static_cast<int32_t>(::System::MathF::Round((static_cast<float>(((this->fieldRect).Y + ((this->fieldRect).Height / 2))) * this->Scale)));
    return ::Microsoft::Xna::Framework::Vector2(static_cast<float>(rectCenterX), static_cast<float>(rectCenterY));
}

auto ::ProjectZ::InGame::Map::Camera::Center(::Microsoft::Xna::Framework::Vector2 position, bool moveX, bool moveY) -> void {
    if ((this->ClassicReset && (::ProjectZ::InGame::Map::MapManager::ObjLink->TransitioningIn || ::ProjectZ::InGame::Map::MapManager::ObjLink->FieldChange)))
    {
        (::ProjectZ::InGame::Map::Camera::ForceClassic = false);
        (this->ClassicReset = false);
        (::ProjectZ::Game1::ScaleChanged = true);
        if (((static_cast<::System::Object*>(this->_bossField) != static_cast<::System::Object*>(nullptr)) && (static_cast<::System::Object*>(this->_bossField->Map) != static_cast<::System::Object*>(nullptr))))
        {
            this->_bossField->Map->Objects->DeleteObjects->Add(this->_bossField);
        }
    }
    if (this->get_IsPanning())
    {
        this->UpdatePan();
    }
    if (::ProjectZ::InGame::Map::Camera::LockCamera)
    {
        (this->_scrollingToField = false);
        return;
    }
    if ((::ProjectZ::InGame::Map::Camera::SnapCameraTimer > 0.0f))
    {
        (::ProjectZ::InGame::Map::Camera::SnapCameraTimer -= ::ProjectZ::Game1::DeltaTime);
        if ((::ProjectZ::InGame::Map::Camera::SnapCameraTimer < 0.0f))
        {
            (::ProjectZ::InGame::Map::Camera::SnapCameraTimer = 0.0f);
        }
    }
    if (::ProjectZ::InGame::Map::Camera::get_ClassicMode())
    {
        this->CenterClassicCamera(moveX, moveY);
    }
    else
    {
        this->CenterModernCamera(position, moveX, moveY);
    }
}

auto ::ProjectZ::InGame::Map::Camera::CenterModernCamera(::Microsoft::Xna::Framework::Vector2 position, bool moveX, bool moveY) -> void {
    if (this->_offsetActive)
    {
        this->UpdateOffset();
    }
    if (this->_offsetActive)
    {
        (position += (this->_offsetCurrent * this->Scale));
    }
    if ((::ProjectZ::InGame::Map::Camera::SnapCamera || (::ProjectZ::InGame::Map::Camera::SnapCameraTimer > 0.0f)))
    {
        (this->Location = ::ProjectZ::InGame::Map::MapManager::GetCameraTargetLink());
        (this->MoveLocation = ::ProjectZ::InGame::Map::MapManager::GetCameraTargetLink());
    }
    if ((!::ProjectZ::InGame::Things::GameSettings::SmoothCamera))
    {
        (this->Location = position);
        return;
    }
    ::Microsoft::Xna::Framework::Vector2 direction = (position - this->MoveLocation);
    if ((direction != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
    {
        float distance = (((direction).Length() / this->Scale) * this->CameraFollowMultiplier);
        float speedMult = this->CameraSpeedCurve((distance / 12.5f));
        (direction).Normalize();
        ::Microsoft::Xna::Framework::Vector2 cameraSpeed = (((direction * speedMult) * this->Scale) * ::ProjectZ::Game1::TimeMultiplier);
        if (moveX)
        {
            ((this->MoveLocation).X += (cameraSpeed).X);
        }
        if (moveY)
        {
            ((this->MoveLocation).Y += (cameraSpeed).Y);
        }
        if ((distance <= (0.1f * ::ProjectZ::Game1::TimeMultiplier)))
        {
            (this->MoveLocation = position);
        }
    }
    if (moveX)
    {
        ((this->_cameraDistance).X = ((position).X - (this->MoveLocation).X));
    }
    if (moveY)
    {
        ((this->_cameraDistance).Y = ((position).Y - (this->MoveLocation).Y));
    }
    (this->Location = (::Microsoft::Xna::Framework::Vector2(static_cast<float>(static_cast<int32_t>(::System::Math::Round(static_cast<double>((position).X)))), static_cast<float>(static_cast<int32_t>(::System::Math::Round(static_cast<double>((position).Y))))) - this->_cameraDistance));
}

auto ::ProjectZ::InGame::Map::Camera::CenterClassicCamera(bool moveX, bool moveY) -> void {
    ::Microsoft::Xna::Framework::Vector2 rectCenter = this->GetFieldCenter();
    ((rectCenter).Y -= this->GetClassicBiasOffset());
    if (this->_scrollingToField)
    {
        float remaining = ((this->MoveLocation - this->Location)).Length();
        if ((remaining < (this->_lastScrollDistance - 0.01f)))
        {
            (this->_scrollStallTime = 0.0f);
        }
        else
        {
            (this->_scrollStallTime += ::ProjectZ::Game1::DeltaTime);
        }
        (this->_lastScrollDistance = remaining);
        if ((this->_scrollStallTime > 100.0f))
        {
            (this->_scrollingToField = false);
        }
    }
    else
    {
        (this->_scrollStallTime = 0.0f);
        (this->_lastScrollDistance = 3.4028235E+38f);
    }
    if (((((!::ProjectZ::InGame::Things::GameSettings::SmoothCamera) || ::ProjectZ::InGame::Map::Camera::SnapCamera) || ::ProjectZ::InGame::Map::Camera::SnapCameraOnce) || (::ProjectZ::InGame::Map::Camera::SnapCameraTimer > 0.0f)))
    {
        (this->Location = rectCenter);
        (this->MoveLocation = rectCenter);
        (this->_lastFieldTarget = rectCenter);
        (this->_scrollingToField = false);
        (::ProjectZ::InGame::Map::Camera::SnapCameraOnce = false);
        return;
    }
    if ((rectCenter != this->_lastFieldTarget))
    {
        float jump = ((rectCenter - this->_lastFieldTarget)).Length();
        (this->_lastFieldTarget = rectCenter);
        (this->_scrollStartDistance = ((rectCenter - this->Location)).Length());
        (this->_scrollingToField = ((this->_scrollStartDistance > 0.0f) && (jump <= (160.0f * this->Scale))));
    }
    if ((this->MoveLocation != rectCenter))
    {
        (this->MoveLocation = rectCenter);
    }
    ::Microsoft::Xna::Framework::Vector2 direction = (this->MoveLocation - this->Location);
    if ((direction != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
    {
        float remaining = (direction).Length();
        float distance = ((remaining / this->Scale) * this->CameraFollowMultiplier);
        (direction).Normalize();
        if (this->get_FieldScrolling())
        {
            float speed = this->classic_scroll_speed;
            float step = (((this->classic_scroll_step * this->Scale) * ::ProjectZ::Game1::TimeMultiplier) * speed);
            if ((step >= remaining))
            {
                (this->Location = this->MoveLocation);
                (this->_scrollingToField = false);
            }
            else
            {
                ::Microsoft::Xna::Framework::Vector2 cameraSpeed = (direction * step);
                if (moveX)
                {
                    ((this->Location).X += (cameraSpeed).X);
                }
                if (moveY)
                {
                    ((this->Location).Y += (cameraSpeed).Y);
                }
            }
        }
        else
        {
            float speedMult = this->CameraSpeedCurve((distance / 3.5f));
            ::Microsoft::Xna::Framework::Vector2 cameraSpeed = ((((direction * speedMult) * this->Scale) * ::ProjectZ::Game1::TimeMultiplier) * this->classic_transition_speed);
            if (moveX)
            {
                ((this->Location).X += (cameraSpeed).X);
            }
            if (moveY)
            {
                ((this->Location).Y += (cameraSpeed).Y);
            }
            if ((distance <= (0.1f * ::ProjectZ::Game1::TimeMultiplier)))
            {
                (this->Location = this->MoveLocation);
                (this->_scrollingToField = false);
            }
        }
    }
    else
    {
        (this->_scrollingToField = false);
    }
}

auto ::ProjectZ::InGame::Map::Camera::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    if (::ProjectZ::InGame::Map::Camera::get_ClassicMode())
    {
        if ((::ProjectZ::InGame::Things::GameSettings::ClassicBorder > 0))
        {
            int32_t thickness = 4;
            float scale = this->Scale; // 3DS port (hand edit, also on the host): fractional classic scale
            ::Microsoft::Xna::Framework::Graphics::Viewport viewport = spriteBatch->get_GraphicsDevice()->get_Viewport();
            ::Microsoft::Xna::Framework::Vector2 screenCenter = ::Microsoft::Xna::Framework::Vector2((static_cast<float>((viewport).get_Width()) / 2.0f), (static_cast<float>((viewport).get_Height()) / 2.0f));
            float fieldX = ((static_cast<float>((this->fieldRect).X) * scale) - static_cast<float>(thickness));
            float fieldY = ((static_cast<float>((this->fieldRect).Y) * scale) - static_cast<float>(thickness));
            float fieldW = ((static_cast<float>((this->fieldRect).Width) * scale) + static_cast<float>((thickness * 2)));
            float fieldH = ((static_cast<float>((this->fieldRect).Height) * scale) + static_cast<float>((thickness * 2)));
            ::Microsoft::Xna::Framework::Vector2 fieldCenter = ::Microsoft::Xna::Framework::Vector2(((static_cast<float>((this->fieldRect).X) + (static_cast<float>((this->fieldRect).Width) / 2.0f)) * scale), ((static_cast<float>((this->fieldRect).Y) + (static_cast<float>((this->fieldRect).Height) / 2.0f)) * scale));
            ::Microsoft::Xna::Framework::Vector2 drawOffset = (screenCenter - (fieldCenter - this->Location));
            ((drawOffset).Y += this->GetClassicBiasOffset());
            ::Microsoft::Xna::Framework::Graphics::Texture2D* tex = ::ProjectZ::InGame::Graphics::Resources::SprWhite;
            ::Microsoft::Xna::Framework::Color borderColor = (::Microsoft::Xna::Framework::Color::get_Black() * ::ProjectZ::InGame::Things::GameSettings::ClassicAlpha);
            spriteBatch->Draw(tex, ::Microsoft::Xna::Framework::Rectangle(static_cast<int32_t>((((drawOffset).X + fieldX) - (this->Location).X)), static_cast<int32_t>((((drawOffset).Y + fieldY) - (this->Location).Y)), static_cast<int32_t>(fieldW), thickness), borderColor);
            spriteBatch->Draw(tex, ::Microsoft::Xna::Framework::Rectangle(static_cast<int32_t>((((drawOffset).X + fieldX) - (this->Location).X)), static_cast<int32_t>((((((drawOffset).Y + fieldY) - (this->Location).Y) + fieldH) - static_cast<float>(thickness))), static_cast<int32_t>(fieldW), thickness), borderColor);
            spriteBatch->Draw(tex, ::Microsoft::Xna::Framework::Rectangle(static_cast<int32_t>((((drawOffset).X + fieldX) - (this->Location).X)), static_cast<int32_t>(((((drawOffset).Y + fieldY) - (this->Location).Y) - 1.0f)), thickness, (static_cast<int32_t>(fieldH) + 2)), borderColor);
            spriteBatch->Draw(tex, ::Microsoft::Xna::Framework::Rectangle(static_cast<int32_t>((((((drawOffset).X + fieldX) - (this->Location).X) + fieldW) - static_cast<float>(thickness))), static_cast<int32_t>(((((drawOffset).Y + fieldY) - (this->Location).Y) - 1.0f)), thickness, (static_cast<int32_t>(fieldH) + 2)), borderColor);
            int32_t screenW = ((viewport).get_Width() + 1);
            int32_t screenH = ((viewport).get_Height() + 1);
            float rectScreenX = (((drawOffset).X + fieldX) - (this->Location).X);
            float rectScreenY = (((drawOffset).Y + fieldY) - (this->Location).Y);
            ::Microsoft::Xna::Framework::Color blackoutColor = (::Microsoft::Xna::Framework::Color::get_Black() * ::ProjectZ::InGame::Things::GameSettings::ClassicAlpha);
            int32_t topFillH = static_cast<int32_t>(rectScreenY);
            int32_t bottomFillY = static_cast<int32_t>((rectScreenY + fieldH));
            spriteBatch->Draw(tex, ::Microsoft::Xna::Framework::Rectangle(0, 0, screenW, ::System::Math::Max(0, topFillH)), blackoutColor);
            spriteBatch->Draw(tex, ::Microsoft::Xna::Framework::Rectangle(0, bottomFillY, screenW, ::System::Math::Max(0, (screenH - bottomFillY))), blackoutColor);
            spriteBatch->Draw(tex, ::Microsoft::Xna::Framework::Rectangle(0, (static_cast<int32_t>(rectScreenY) - 1), static_cast<int32_t>(rectScreenX), (static_cast<int32_t>(fieldH) + 2)), blackoutColor);
            spriteBatch->Draw(tex, ::Microsoft::Xna::Framework::Rectangle(static_cast<int32_t>((rectScreenX + fieldW)), (static_cast<int32_t>(rectScreenY) - 1), static_cast<int32_t>((static_cast<float>(screenW) - (rectScreenX + fieldW))), (static_cast<int32_t>(fieldH) + 2)), blackoutColor);
            if ((::ProjectZ::InGame::Things::GameSettings::ClassicBorder == 2))
            {
                int32_t borderW = 256;
                int32_t borderH = 224;
                int32_t scaledW = static_cast<int32_t>((256.0f * ::ProjectZ::InGame::Map::MapManager::Camera->Scale));
                int32_t scaledH = static_cast<int32_t>((224.0f * ::ProjectZ::InGame::Map::MapManager::Camera->Scale));
                ::Microsoft::Xna::Framework::Vector2 pos = ::Microsoft::Xna::Framework::Vector2((static_cast<float>(((viewport).get_Width() - scaledW)) / 2.0f), (static_cast<float>(((viewport).get_Height() - scaledH)) / 2.0f));
                spriteBatch->End();
                spriteBatch->Begin(static_cast<::Microsoft::Xna::Framework::Graphics::SpriteSortMode>(0), ::Microsoft::Xna::Framework::Graphics::BlendState::AlphaBlend, ::Microsoft::Xna::Framework::Graphics::SamplerState::PointClamp, ::Microsoft::Xna::Framework::Graphics::DepthStencilState::None, ::Microsoft::Xna::Framework::Graphics::RasterizerState::CullNone, static_cast<::Microsoft::Xna::Framework::Graphics::Effect*>(nullptr), ::System::Nullable<::Microsoft::Xna::Framework::Matrix>());
                spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::sgbBorder, pos, ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>{}, ::Microsoft::Xna::Framework::Color::get_White(), 0.0f, ::Microsoft::Xna::Framework::Vector2::get_Zero(), ::ProjectZ::InGame::Map::MapManager::Camera->Scale, static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0), 0.0f);
            }
        }
    }
}

auto ::ProjectZ::InGame::Map::Camera::get_RoundedShakeX() -> float {
    return ::System::MathF::Round(this->ShakeOffsetX);
}

auto ::ProjectZ::InGame::Map::Camera::get_RoundedShakeY() -> float {
    return ::System::MathF::Round(this->ShakeOffsetY);
}

auto ::ProjectZ::InGame::Map::Camera::get_RoundX() -> float {
    return (this->CameraPixelSnapping ? (::System::MathF::Round((((this->Location).X + (this->get_RoundedShakeX() * this->Scale)) / this->Scale)) * this->Scale) : static_cast<float>(static_cast<int32_t>(::System::Math::Round(static_cast<double>(((this->Location).X + (this->get_RoundedShakeX() * this->Scale))), static_cast<::System::MidpointRounding>(1)))));
}

auto ::ProjectZ::InGame::Map::Camera::get_RoundY() -> float {
    return (this->CameraPixelSnapping ? (::System::MathF::Round((((this->Location).Y + (this->get_RoundedShakeY() * this->Scale)) / this->Scale)) * this->Scale) : static_cast<float>(static_cast<int32_t>(::System::Math::Round(static_cast<double>(((this->Location).Y + (this->get_RoundedShakeY() * this->Scale))), static_cast<::System::MidpointRounding>(1)))));
}

auto ::ProjectZ::InGame::Map::Camera::get_TransformMatrix() -> ::Microsoft::Xna::Framework::Matrix {
    if ((((this->_viewportWidth <= 0) || (this->_viewportHeight <= 0)) || (this->Scale <= 0.0f)))
    {
        return ::Microsoft::Xna::Framework::Matrix::get_Identity();
    }
    int32_t centerX = (this->_viewportWidth / 2);
    int32_t centerY = (this->_viewportHeight / 2);
    float tx = (static_cast<float>(centerX) - this->get_RoundX());
    float ty = (static_cast<float>(centerY) - this->get_RoundY());
    return ((::Microsoft::Xna::Framework::Matrix::CreateScale(this->Scale, this->Scale, 1.0f) * ::Microsoft::Xna::Framework::Matrix::CreateTranslation(tx, ty, 0.0f)) * ::ProjectZ::Game1::GameManager->get_GetMatrix());
}

auto ::ProjectZ::InGame::Map::Camera::get_X() -> int32_t {
    return static_cast<int32_t>(::System::Math::Round(static_cast<double>(((this->Location).X + (this->ShakeOffsetX * this->Scale)))));
}

auto ::ProjectZ::InGame::Map::Camera::get_Y() -> int32_t {
    return static_cast<int32_t>(::System::Math::Round(static_cast<double>(((this->Location).Y + (this->ShakeOffsetY * this->Scale)))));
}

auto ::ProjectZ::InGame::Map::Camera::get_ScaleValue() -> int32_t {
    return static_cast<int32_t>(this->Scale);
}

auto ::ProjectZ::InGame::Map::Camera::get_PixelGridOffset() -> ::Microsoft::Xna::Framework::Vector2 {
    int32_t centerX = (this->_viewportWidth / 2);
    int32_t centerY = (this->_viewportHeight / 2);
    float tx = (static_cast<float>(centerX) - this->get_RoundX());
    float ty = (static_cast<float>(centerY) - this->get_RoundY());
    float offsetX = (::System::fmod_((-tx), this->Scale) / this->Scale);
    float offsetY = (::System::fmod_((-ty), this->Scale) / this->Scale);
    return ::Microsoft::Xna::Framework::Vector2(offsetX, offsetY);
}

auto ::ProjectZ::InGame::Map::Camera::get_ClassicMode() -> bool {
    return ((::ProjectZ::InGame::Map::Camera::ForceClassic || (::ProjectZ::InGame::Things::GameSettings::CameraMode == 1)) || ((::ProjectZ::InGame::Things::GameSettings::CameraMode == 2) && (((((((::ProjectZ::InGame::Things::GameSettings::ClassicOverworld && ::System::nullable_eq(([&]() -> ::System::Nullable<bool> { auto __t1 = ::ProjectZ::InGame::Map::MapManager::ObjLink; return __t1 != nullptr ? (::System::Nullable<bool>)([&]() -> ::System::Nullable<bool> { auto __t2 = __t1->Map; return __t2 != nullptr ? (::System::Nullable<bool>)::System::Nullable<bool>(__t2->IsOverworld) : ::System::Nullable<bool>{}; }()) : ::System::Nullable<bool>{}; }()), ::System::Nullable<bool>((bool)(true)))) || (::ProjectZ::InGame::Things::GameSettings::ClassicHouses && ::System::nullable_eq(([&]() -> ::System::Nullable<bool> { auto __t3 = ::ProjectZ::InGame::Map::MapManager::ObjLink; return __t3 != nullptr ? (::System::Nullable<bool>)([&]() -> ::System::Nullable<bool> { auto __t4 = __t3->Map; return __t4 != nullptr ? (::System::Nullable<bool>)::System::Nullable<bool>(__t4->IsHouse) : ::System::Nullable<bool>{}; }()) : ::System::Nullable<bool>{}; }()), ::System::Nullable<bool>((bool)(true))))) || (::ProjectZ::InGame::Things::GameSettings::ClassicCaves && ::System::nullable_eq(([&]() -> ::System::Nullable<bool> { auto __t5 = ::ProjectZ::InGame::Map::MapManager::ObjLink; return __t5 != nullptr ? (::System::Nullable<bool>)([&]() -> ::System::Nullable<bool> { auto __t6 = __t5->Map; return __t6 != nullptr ? (::System::Nullable<bool>)::System::Nullable<bool>(__t6->IsCave) : ::System::Nullable<bool>{}; }()) : ::System::Nullable<bool>{}; }()), ::System::Nullable<bool>((bool)(true))))) || (::ProjectZ::InGame::Things::GameSettings::ClassicDungeons && ::System::nullable_eq(([&]() -> ::System::Nullable<bool> { auto __t7 = ::ProjectZ::InGame::Map::MapManager::ObjLink; return __t7 != nullptr ? (::System::Nullable<bool>)([&]() -> ::System::Nullable<bool> { auto __t8 = __t7->Map; return __t8 != nullptr ? (::System::Nullable<bool>)::System::Nullable<bool>(__t8->IsDungeon) : ::System::Nullable<bool>{}; }()) : ::System::Nullable<bool>{}; }()), ::System::Nullable<bool>((bool)(true))))) || (::ProjectZ::InGame::Things::GameSettings::ClassicCastle && ::System::nullable_eq(([&]() -> ::System::Nullable<bool> { auto __t9 = ::ProjectZ::InGame::Map::MapManager::ObjLink; return __t9 != nullptr ? (::System::Nullable<bool>)([&]() -> ::System::Nullable<bool> { auto __t10 = __t9->Map; return __t10 != nullptr ? (::System::Nullable<bool>)::System::Nullable<bool>(__t10->IsCastle) : ::System::Nullable<bool>{}; }()) : ::System::Nullable<bool>{}; }()), ::System::Nullable<bool>((bool)(true))))) || (::ProjectZ::InGame::Things::GameSettings::ClassicEgg && ::System::nullable_eq(([&]() -> ::System::Nullable<bool> { auto __t11 = ::ProjectZ::InGame::Map::MapManager::ObjLink; return __t11 != nullptr ? (::System::Nullable<bool>)([&]() -> ::System::Nullable<bool> { auto __t12 = __t11->Map; return __t12 != nullptr ? (::System::Nullable<bool>)::System::Nullable<bool>(__t12->IsEgg) : ::System::Nullable<bool>{}; }()) : ::System::Nullable<bool>{}; }()), ::System::Nullable<bool>((bool)(true))))) || (::ProjectZ::InGame::Things::GameSettings::Classic2DMaps && ::System::nullable_eq(([&]() -> ::System::Nullable<bool> { auto __t13 = ::ProjectZ::InGame::Map::MapManager::ObjLink; return __t13 != nullptr ? (::System::Nullable<bool>)([&]() -> ::System::Nullable<bool> { auto __t14 = __t13->Map; return __t14 != nullptr ? (::System::Nullable<bool>)::System::Nullable<bool>(__t14->Is2dMap) : ::System::Nullable<bool>{}; }()) : ::System::Nullable<bool>{}; }()), ::System::Nullable<bool>((bool)(true)))))));
}

auto ::ProjectZ::InGame::Map::Camera::get_FieldScrollActive() -> bool {
    return ((::ProjectZ::InGame::Map::Camera::get_ClassicMode() && this->_scrollingToField) && !::System::nullable_eq(([&]() -> ::System::Nullable<bool> { auto __t1 = ::ProjectZ::InGame::Map::MapManager::ObjLink; return __t1 != nullptr ? (::System::Nullable<bool>)::System::Nullable<bool>(__t1->IsTransitioning) : ::System::Nullable<bool>{}; }()), ::System::Nullable<bool>((bool)(true))));
}

auto ::ProjectZ::InGame::Map::Camera::get_FieldScrolling() -> bool {
    return (::ProjectZ::InGame::Things::GameSettings::ClassicScrolling && this->get_FieldScrollActive());
}

auto ::ProjectZ::InGame::Map::Camera::get_FieldScrollProgress() -> float {
    return ((this->_scrollStartDistance <= 0.0f) ? 1.0f : ::Microsoft::Xna::Framework::MathHelper::Clamp((1.0f - (((this->MoveLocation - this->Location)).Length() / this->_scrollStartDistance)), 0.0f, 1.0f));
}

// ---- AudioSettingsPage.cs
auto ::ProjectZ::InGame::Pages::AudioSettingsPage::__ctor(int32_t width, int32_t height) -> ::ProjectZ::InGame::Pages::AudioSettingsPage* {
    this->_tooltips = ::System::gc_new<::System::Collections::Generic::List<::System::String*>>();
    this->::ProjectZ::InGame::Interface::InterfacePage::__ctor();
    (this->EnableTooltips = true);
    int32_t buttonWidth = 320;
    int32_t buttonHeight = 14;
    (this->_audioSettingsLayout = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t1->Size = ::Microsoft::Xna::Framework::Point(width, (height - 12))); (__t1->Selectable = true); return __t1; }()));
    this->_audioSettingsLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>((::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceLabel>())->__ctor_SpriteFont_s_Point_Point(::ProjectZ::InGame::Graphics::Resources::GameHeaderFont, __S(3201), ::Microsoft::Xna::Framework::Point(buttonWidth, static_cast<int32_t>((static_cast<double>(height) * ::ProjectZ::InGame::Things::Values::MenuHeaderSize))), ::Microsoft::Xna::Framework::Point(0, 0))));
    (this->_contentLayout = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t2->Size = ::Microsoft::Xna::Framework::Point(width, static_cast<int32_t>(((static_cast<double>(height) * ::ProjectZ::InGame::Things::Values::MenuContentSize) - 12.0)))); (__t2->Selectable = true); (__t2->ContentAlignment = ::ProjectZ::InGame::Interface::InterfaceElement_Gravities::Top); (__t2->Scrollable = false); return __t2; }()));
    (this->_sliderMusicVolume = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceSlider* { auto __t12 = ([&]() { auto __t3 = __S(3202); auto __t4 = buttonWidth; auto __t5 = 11; auto __t6 = ::Microsoft::Xna::Framework::Point(1, 2); auto __t7 = 0; auto __t8 = 100; auto __t9 = 5; auto __t10 = ::ProjectZ::InGame::Things::GameSettings::get_MusicVolume(); auto __t11 = ::System::Delegate<void(int32_t)>::New({}, [=](int32_t number) -> void
        {
            ::ProjectZ::InGame::Things::GameSettings::set_MusicVolume(number);
            return;
        }); return (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceSlider>())->__ctor_s_i_i_Point_i_i_i_i_BFunction(__t3, __t4, __t5, __t6, __t7, __t8, __t9, __t10, __t11); }()); (__t12->SetString = ::System::Delegate<::System::String*(int32_t)>::New({}, [=](int32_t number) -> ::System::String*
        {
            return ::System::String::Concat(::System::String::Concat(__S(363), ::System::ToStr(number)), __S(3203));
        })); return __t12; }()));
    this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_sliderMusicVolume));
    this->_tooltips->Add(__S(3204));
    (this->_sliderSoundVolume = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceSlider* { auto __t22 = ([&]() { auto __t13 = __S(3205); auto __t14 = buttonWidth; auto __t15 = 11; auto __t16 = ::Microsoft::Xna::Framework::Point(1, 2); auto __t17 = 0; auto __t18 = 100; auto __t19 = 5; auto __t20 = ::ProjectZ::InGame::Things::GameSettings::get_EffectVolume(); auto __t21 = ::System::Delegate<void(int32_t)>::New({}, [=](int32_t number) -> void
        {
            ::ProjectZ::Game1::AudioManager->UpdateSoundEffects();
            ::ProjectZ::InGame::Things::GameSettings::set_EffectVolume(number);
            return;
        }); return (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceSlider>())->__ctor_s_i_i_Point_i_i_i_i_BFunction(__t13, __t14, __t15, __t16, __t17, __t18, __t19, __t20, __t21); }()); (__t22->SetString = ::System::Delegate<::System::String*(int32_t)>::New({}, [=](int32_t number) -> ::System::String*
        {
            return ::System::String::Concat(::System::String::Concat(__S(363), ::System::ToStr(number)), __S(3203));
        })); return __t22; }()));
    this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_sliderSoundVolume));
    this->_tooltips->Add(__S(3206));
    (this->_toggleAudioClassic = ::ProjectZ::InGame::Interface::InterfaceToggle::GetToggleButton(::Microsoft::Xna::Framework::Point(buttonWidth, buttonHeight), ::Microsoft::Xna::Framework::Point(5, 2), __S(3207), ::ProjectZ::InGame::Things::GameSettings::ClassicMusic, ::System::Delegate<void(bool)>::New({static_cast<::System::Object*>(this)}, [=, this](bool newState) -> void
        {
            this->ToggleMusicCues(newState);
            return;
        }), ::System::Nullable<::Microsoft::Xna::Framework::Color>(), ::System::Nullable<::Microsoft::Xna::Framework::Color>()));
    this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_toggleAudioClassic));
    this->_tooltips->Add(__S(3208));
    if (::ProjectZ::Game1::get_PlatformWindow()->get_SupportsInactiveWindowInput())
    {
        (this->_toggleMuteInactive = ([&]() { auto __t23 = ::Microsoft::Xna::Framework::Point(buttonWidth, buttonHeight); auto __t24 = ::Microsoft::Xna::Framework::Point(5, 2); auto __t25 = __S(3209); auto __t26 = ::ProjectZ::InGame::Things::GameSettings::MuteInactive; auto __t27 = ::System::Delegate<void(bool)>::New({}, [=](bool newState) -> void
            {
                (::ProjectZ::InGame::Things::GameSettings::MuteInactive = newState);
                return;
            }); auto __t28 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); auto __t29 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); return ::ProjectZ::InGame::Interface::InterfaceToggle::GetToggleButton(__t23, __t24, __t25, __t26, __t27, __t28, __t29); }()));
        this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_toggleMuteInactive));
        this->_tooltips->Add(__S(3210));
    }
    (this->_toggleHealthAlarm = ([&]() { auto __t30 = ::Microsoft::Xna::Framework::Point(buttonWidth, buttonHeight); auto __t31 = ::Microsoft::Xna::Framework::Point(5, 2); auto __t32 = __S(3211); auto __t33 = ::ProjectZ::InGame::Things::GameSettings::HeartBeep; auto __t34 = ::System::Delegate<void(bool)>::New({}, [=](bool newState) -> void
        {
            (::ProjectZ::InGame::Things::GameSettings::HeartBeep = newState);
            return;
        }); auto __t35 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); auto __t36 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); return ::ProjectZ::InGame::Interface::InterfaceToggle::GetToggleButton(__t30, __t31, __t32, __t33, __t34, __t35, __t36); }()));
    this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_toggleHealthAlarm));
    this->_tooltips->Add(__S(3212));
    (this->_togglePowerupMusic = ([&]() { auto __t37 = ::Microsoft::Xna::Framework::Point(buttonWidth, buttonHeight); auto __t38 = ::Microsoft::Xna::Framework::Point(5, 2); auto __t39 = __S(3213); auto __t40 = ::ProjectZ::InGame::Things::GameSettings::MutePowerups; auto __t41 = ::System::Delegate<void(bool)>::New({}, [=](bool newState) -> void
        {
            (::ProjectZ::InGame::Things::GameSettings::MutePowerups = newState);
            return;
        }); auto __t42 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); auto __t43 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); return ::ProjectZ::InGame::Interface::InterfaceToggle::GetToggleButton(__t37, __t38, __t39, __t40, __t41, __t42, __t43); }()));
    this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_togglePowerupMusic));
    this->_tooltips->Add(__S(3214));
    (this->_toggleMuteAchievements = ([&]() { auto __t44 = ::Microsoft::Xna::Framework::Point(buttonWidth, buttonHeight); auto __t45 = ::Microsoft::Xna::Framework::Point(5, 2); auto __t46 = __S(3215); auto __t47 = ::ProjectZ::InGame::Things::GameSettings::MuteAchievement; auto __t48 = ::System::Delegate<void(bool)>::New({}, [=](bool newState) -> void
        {
            (::ProjectZ::InGame::Things::GameSettings::MuteAchievement = newState);
            return;
        }); auto __t49 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); auto __t50 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); return ::ProjectZ::InGame::Interface::InterfaceToggle::GetToggleButton(__t44, __t45, __t46, __t47, __t48, __t49, __t50); }()));
    this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_toggleMuteAchievements));
    this->_tooltips->Add(__S(3216));
    (this->_bottomBar = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t51 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t51->Size = ::Microsoft::Xna::Framework::Point(width, static_cast<int32_t>((static_cast<double>(height) * ::ProjectZ::InGame::Things::Values::MenuFooterSize)))); (__t51->Selectable = true); (__t51->HorizontalMode = true); return __t51; }()));
    this->_bottomBar->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>((::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceButton>())->__ctor_Point_Point_s_BFunction(::Microsoft::Xna::Framework::Point(100, 18), ::Microsoft::Xna::Framework::Point(2, 4), __S(3197), ::System::Delegate<void(::ProjectZ::InGame::Interface::InterfaceElement*)>::New({}, [=](::ProjectZ::InGame::Interface::InterfaceElement* element) -> void
        {
            ::ProjectZ::Game1::UiPageManager->PopPage(static_cast<::System::Collections::Generic::Dictionary<::System::String*, ::System::Object*>*>(nullptr), ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::RightToLeft, ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::RightToLeft, false);
            return;
        }))));
    this->_audioSettingsLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_contentLayout));
    this->_audioSettingsLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_bottomBar));
    (this->PageLayout = static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_audioSettingsLayout));
    return this;
}

auto ::ProjectZ::InGame::Pages::AudioSettingsPage::SetMusicVolume(int32_t value) -> void {
    this->_sliderMusicVolume->SetValue(value);
}

auto ::ProjectZ::InGame::Pages::AudioSettingsPage::SetSoundVolume(int32_t value) -> void {
    this->_sliderSoundVolume->SetValue(value);
}

auto ::ProjectZ::InGame::Pages::AudioSettingsPage::SetClassicAudio(bool state) -> void {
    this->_toggleAudioClassic->get_Toggle()->SetValue(state);
}

auto ::ProjectZ::InGame::Pages::AudioSettingsPage::SetMuteInactive(bool state) -> void {
    this->_toggleMuteInactive->get_Toggle()->SetValue(state);
}

auto ::ProjectZ::InGame::Pages::AudioSettingsPage::SetHealthAlarm(bool state) -> void {
    this->_toggleHealthAlarm->get_Toggle()->SetValue(state);
}

auto ::ProjectZ::InGame::Pages::AudioSettingsPage::SetPowerupMusic(bool state) -> void {
    this->_togglePowerupMusic->get_Toggle()->SetValue(state);
}

auto ::ProjectZ::InGame::Pages::AudioSettingsPage::SetMuteAchieves(bool state) -> void {
    this->_toggleMuteAchievements->get_Toggle()->SetValue(state);
}

auto ::ProjectZ::InGame::Pages::AudioSettingsPage::ToggleMusicCues(bool newState) -> void {
    (::ProjectZ::InGame::Things::GameSettings::ClassicMusic = newState);
    ::ProjectZ::InGame::Map::Map* currentMap = ([&]() -> ::ProjectZ::InGame::Map::Map* { auto __t1 = ::ProjectZ::InGame::Map::MapManager::ObjLink; return __t1 != nullptr ? (::ProjectZ::InGame::Map::Map*)__t1->Map : static_cast<::ProjectZ::InGame::Map::Map*>(nullptr); }());
    if ((static_cast<::System::Object*>(currentMap) != static_cast<::System::Object*>(nullptr)))
    {
        ::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>* objects = currentMap->Objects->GetObjectsOfType_Type(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjMusicTile>());
        for (::ProjectZ::InGame::GameObjects::Things::ObjMusicTile* musicTile : ::System::iter(*(::System::Linq::Enumerable::OfType<::ProjectZ::InGame::GameObjects::Things::ObjMusicTile*>(static_cast<::System::Collections::IEnumerable*>(objects)))))
        {
            musicTile->UpdateMusicData();
        }
    }
}

auto ::ProjectZ::InGame::Pages::AudioSettingsPage::Update(::ProjectZ::InGame::Controls::CButtons pressedButtons, ::Microsoft::Xna::Framework::GameTime* gameTime) -> void {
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

auto ::ProjectZ::InGame::Pages::AudioSettingsPage::OnLoad(::System::Collections::Generic::Dictionary<::System::String*, ::System::Object*>* intent) -> void {
    this->_bottomBar->Deselect(false);
    this->_bottomBar->Select(::ProjectZ::InGame::Interface::InterfaceElement_Directions::Left, false);
    this->_bottomBar->Deselect(false);
    this->PageLayout->Deselect(false);
    this->PageLayout->Select(::ProjectZ::InGame::Interface::InterfaceElement_Directions::Top, false);
}

auto ::ProjectZ::InGame::Pages::AudioSettingsPage::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch, ::Microsoft::Xna::Framework::Vector2 position, float height, float alpha) -> void {
    this->::ProjectZ::InGame::Interface::InterfacePage::Draw(spriteBatch, position, height, alpha);
    if (this->_showTooltip)
    {
        ::System::String* tooltipText = ::ProjectZ::InGame::Interface::PageTooltip::GetTooltipIndex(this->_audioSettingsLayout, this->_contentLayout, this->_tooltips);
        ::ProjectZ::InGame::Interface::PageTooltip::Draw(spriteBatch, tooltipText);
    }
}

// ---- VideoSettingsPage.cs
auto ::ProjectZ::InGame::Pages::VideoSettingsPage::__ctor(int32_t width, int32_t height) -> ::ProjectZ::InGame::Pages::VideoSettingsPage* {
    this->_tooltips = ::System::gc_new<::System::Collections::Generic::List<::System::String*>>();
    this->::ProjectZ::InGame::Interface::InterfacePage::__ctor();
    (this->EnableTooltips = true);
    int32_t buttonWidth = 320;
    int32_t buttonHeight = 14;
    int32_t sliderHeight = 12;
    (this->_videoSettingsLayout = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t1->Size = ::Microsoft::Xna::Framework::Point(width, (height - 12))); (__t1->Selectable = true); return __t1; }()));
    this->_videoSettingsLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>((::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceLabel>())->__ctor_SpriteFont_s_Point_Point(::ProjectZ::InGame::Graphics::Resources::GameHeaderFont, __S(3493), ::Microsoft::Xna::Framework::Point(buttonWidth, static_cast<int32_t>((static_cast<double>(height) * ::ProjectZ::InGame::Things::Values::MenuHeaderSize))), ::Microsoft::Xna::Framework::Point(0, 0))));
    (this->_contentLayout = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t2->Size = ::Microsoft::Xna::Framework::Point(width, (static_cast<int32_t>((static_cast<double>(height) * ::ProjectZ::InGame::Things::Values::MenuContentSize)) - 12))); (__t2->Selectable = true); (__t2->ContentAlignment = ::ProjectZ::InGame::Interface::InterfaceElement_Gravities::Top); (__t2->Scrollable = true); return __t2; }()));
    (this->_sliderGameScale = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceSlider* { auto __t12 = ([&]() { auto __t3 = __S(3494); auto __t4 = buttonWidth; auto __t5 = sliderHeight; auto __t6 = ::Microsoft::Xna::Framework::Point(1, 2); auto __t7 = -3; auto __t8 = (::ProjectZ::Game1::MaxGameScale + 1); auto __t9 = 1; auto __t10 = ::ProjectZ::InGame::Things::GameSettings::GameScale; auto __t11 = ::System::Delegate<void(int32_t)>::New({}, [=](int32_t number) -> void
        {
            (::ProjectZ::InGame::Things::GameSettings::GameScale = number);
            (::ProjectZ::Game1::ScaleChanged = true);
            return;
        }); return (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceSlider>())->__ctor_s_i_i_Point_i_i_i_i_BFunction(__t3, __t4, __t5, __t6, __t7, __t8, __t9, __t10, __t11); }()); (__t12->SetString = ::System::Delegate<::System::String*(int32_t)>::New({static_cast<::System::Object*>(this)}, [=, this](int32_t number) -> ::System::String*
        {
            return this->GameScaleSliderAdjustmentString(number);
        })); return __t12; }()));
    this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_sliderGameScale));
    this->_tooltips->Add(__S(3495));
    (this->_sliderUIScale = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceSlider* { auto __t22 = ([&]() { auto __t13 = __S(3496); auto __t14 = buttonWidth; auto __t15 = sliderHeight; auto __t16 = ::Microsoft::Xna::Framework::Point(1, 2); auto __t17 = 1; auto __t18 = 11; auto __t19 = 1; auto __t20 = (::ProjectZ::InGame::Things::GameSettings::UiScale - 1); auto __t21 = ::System::Delegate<void(int32_t)>::New({}, [=](int32_t number) -> void
        {
            (::ProjectZ::InGame::Things::GameSettings::UiScale = number);
            (::ProjectZ::Game1::ScaleChanged = true);
            return;
        }); return (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceSlider>())->__ctor_s_i_i_Point_i_i_i_i_BFunction(__t13, __t14, __t15, __t16, __t17, __t18, __t19, __t20, __t21); }()); (__t22->SetString = ::System::Delegate<::System::String*(int32_t)>::New({static_cast<::System::Object*>(this)}, [=, this](int32_t number) -> ::System::String*
        {
            return this->UIScaleSliderAdjustmentString(number);
        })); return __t22; }()));
#ifndef __3DS__   // 3DS port (hand edit) [menus]: option without effect or PC-only on the 3DS
    this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_sliderUIScale));
    this->_tooltips->Add(__S(3497));
#endif
    if (::ProjectZ::Game1::get_PlatformWindow()->get_SupportsFullscreenConfiguration())
    {
        (this->_sliderFullscreen = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceSlider* { auto __t23 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceSlider>())->__ctor_s_i_i_Point_i_i_i_i_BFunction(__S(3498), buttonWidth, sliderHeight, ::Microsoft::Xna::Framework::Point(1, 2), 0, 2, 1, ::ProjectZ::InGame::Things::GameSettings::ScreenMode, ::System::Delegate<void(int32_t)>::New({static_cast<::System::Object*>(this)}, [=, this](int32_t number) -> void
            {
                this->FullscreenSliderAdjustment(number);
                return;
            })); (__t23->SetString = ::System::Delegate<::System::String*(int32_t)>::New({static_cast<::System::Object*>(this)}, [=, this](int32_t number) -> ::System::String*
            {
                return this->FullscreenSliderText(number);
            })); return __t23; }()));
#ifndef __3DS__   // 3DS port (hand edit) [menus]: option without effect or PC-only on the 3DS
        this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_sliderFullscreen));
        this->_tooltips->Add(__S(3499));
#endif
    }
    (this->_toggleVerticalSync = ([&]() { auto __t24 = ::Microsoft::Xna::Framework::Point(buttonWidth, buttonHeight); auto __t25 = ::Microsoft::Xna::Framework::Point(5, 2); auto __t26 = __S(3500); auto __t27 = ::ProjectZ::InGame::Things::GameSettings::VerticalSync; auto __t28 = ::System::Delegate<void(bool)>::New({}, [=](bool newState) -> void
        {
            (::ProjectZ::InGame::Things::GameSettings::VerticalSync = newState);
            (::ProjectZ::Game1::FpsSettingChanged = true);
            return;
        }); auto __t29 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); auto __t30 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); return ::ProjectZ::InGame::Interface::InterfaceToggle::GetToggleButton(__t24, __t25, __t26, __t27, __t28, __t29, __t30); }()));
#ifndef __3DS__   // 3DS port (hand edit) [menus]: option without effect or PC-only on the 3DS
    this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_toggleVerticalSync));
    this->_tooltips->Add(__S(3501));
#endif
    (this->_toggleDisableBlur = ([&]() { auto __t31 = ::Microsoft::Xna::Framework::Point(buttonWidth, buttonHeight); auto __t32 = ::Microsoft::Xna::Framework::Point(5, 2); auto __t33 = __S(3502); auto __t34 = ::ProjectZ::InGame::Things::GameSettings::DisableUiBlur; auto __t35 = ::System::Delegate<void(bool)>::New({}, [=](bool newState) -> void
        {
            (::ProjectZ::InGame::Things::GameSettings::DisableUiBlur = true); // 3DS port (hand edit): blur is not available
            (void)newState;
            return;
        }); auto __t36 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); auto __t37 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); return ::ProjectZ::InGame::Interface::InterfaceToggle::GetToggleButton(__t31, __t32, __t33, __t34, __t35, __t36, __t37); }()));
#ifndef __3DS__   // 3DS port (hand edit) [menus]: option without effect or PC-only on the 3DS
    this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_toggleDisableBlur));
    this->_tooltips->Add(__S(3503));
#endif
    (this->_togglePixelSnapping = ([&]() { auto __t38 = ::Microsoft::Xna::Framework::Point(buttonWidth, buttonHeight); auto __t39 = ::Microsoft::Xna::Framework::Point(5, 2); auto __t40 = __S(3504); auto __t41 = ::ProjectZ::InGame::Things::GameSettings::PixelSnapping; auto __t42 = ::System::Delegate<void(bool)>::New({static_cast<::System::Object*>(this)}, [=, this](bool newState) -> void
        {
            (::ProjectZ::InGame::Things::GameSettings::PixelSnapping = newState);
            this->_togglePixelGrid->ToggleElementColors(::ProjectZ::InGame::Things::GameSettings::PixelSnapping);
            return;
        }); auto __t43 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); auto __t44 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); return ::ProjectZ::InGame::Interface::InterfaceToggle::GetToggleButton(__t38, __t39, __t40, __t41, __t42, __t43, __t44); }()));
    this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_togglePixelSnapping));
    this->_tooltips->Add(__S(3505));
    (this->_togglePixelGrid = ([&]() { auto __t45 = ::Microsoft::Xna::Framework::Point(buttonWidth, buttonHeight); auto __t46 = ::Microsoft::Xna::Framework::Point(5, 2); auto __t47 = __S(3506); auto __t48 = ::ProjectZ::InGame::Things::GameSettings::PixelGrid; auto __t49 = ::System::Delegate<void(bool)>::New({}, [=](bool newState) -> void
        {
            (::ProjectZ::InGame::Things::GameSettings::PixelGrid = newState);
            return;
        }); auto __t50 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); auto __t51 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); return ::ProjectZ::InGame::Interface::InterfaceToggle::GetToggleButton(__t45, __t46, __t47, __t48, __t49, __t50, __t51); }()));
#ifndef __3DS__   // 3DS port (hand edit) [menus]: option without effect or PC-only on the 3DS
    this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_togglePixelGrid));
    this->_tooltips->Add(__S(3507));
#endif
    (this->_toggleEpilepsySafe = ([&]() { auto __t52 = ::Microsoft::Xna::Framework::Point(buttonWidth, buttonHeight); auto __t53 = ::Microsoft::Xna::Framework::Point(5, 2); auto __t54 = __S(3508); auto __t55 = ::ProjectZ::InGame::Things::GameSettings::EpilepsySafe; auto __t56 = ::System::Delegate<void(bool)>::New({}, [=](bool newState) -> void
        {
            (::ProjectZ::InGame::Things::GameSettings::EpilepsySafe = newState);
            return;
        }); auto __t57 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); auto __t58 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); return ::ProjectZ::InGame::Interface::InterfaceToggle::GetToggleButton(__t52, __t53, __t54, __t55, __t56, __t57, __t58); }()));
    this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_toggleEpilepsySafe));
    this->_tooltips->Add(__S(3509));
    (this->_bottomBar = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t59 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t59->Size = ::Microsoft::Xna::Framework::Point(width, static_cast<int32_t>((static_cast<double>(height) * ::ProjectZ::InGame::Things::Values::MenuFooterSize)))); (__t59->Selectable = true); (__t59->HorizontalMode = true); return __t59; }()));
    this->_bottomBar->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>((::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceButton>())->__ctor_Point_Point_s_BFunction(::Microsoft::Xna::Framework::Point(100, 18), ::Microsoft::Xna::Framework::Point(2, 4), __S(3197), ::System::Delegate<void(::ProjectZ::InGame::Interface::InterfaceElement*)>::New({}, [=](::ProjectZ::InGame::Interface::InterfaceElement* element) -> void
        {
            ::ProjectZ::Game1::UiPageManager->PopPage(static_cast<::System::Collections::Generic::Dictionary<::System::String*, ::System::Object*>*>(nullptr), ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::RightToLeft, ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::RightToLeft, false);
            return;
        }))));
    this->_videoSettingsLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_contentLayout));
    this->_videoSettingsLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_bottomBar));
    (this->PageLayout = static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_videoSettingsLayout));
    this->_togglePixelGrid->ToggleElementColors(::ProjectZ::InGame::Things::GameSettings::PixelSnapping);
    return this;
}

auto ::ProjectZ::InGame::Pages::VideoSettingsPage::SetGameScaleValue(int32_t value) -> void {
    this->_sliderGameScale->SetValue(value);
}

auto ::ProjectZ::InGame::Pages::VideoSettingsPage::SetInterfaceScale(int32_t value) -> void {
    this->_sliderUIScale->SetValue(value);
}

auto ::ProjectZ::InGame::Pages::VideoSettingsPage::SetFullscreenMode(int32_t value) -> void {
    this->_sliderFullscreen->SetValue(value);
}

auto ::ProjectZ::InGame::Pages::VideoSettingsPage::SetVerticalSync(bool state) -> void {
    this->_toggleVerticalSync->get_Toggle()->SetValue(state);
}

auto ::ProjectZ::InGame::Pages::VideoSettingsPage::SetNoBlurEffects(bool state) -> void {
    this->_toggleDisableBlur->get_Toggle()->SetValue(state);
}

auto ::ProjectZ::InGame::Pages::VideoSettingsPage::SetPixelSnapping(bool state) -> void {
    this->_togglePixelSnapping->get_Toggle()->SetValue(state);
}

auto ::ProjectZ::InGame::Pages::VideoSettingsPage::SetShowPixelGrid(bool state) -> void {
    this->_togglePixelGrid->get_Toggle()->SetValue(state);
}

auto ::ProjectZ::InGame::Pages::VideoSettingsPage::SetEpilepsySafe(bool state) -> void {
    this->_toggleEpilepsySafe->get_Toggle()->SetValue(state);
}

auto ::ProjectZ::InGame::Pages::VideoSettingsPage::OnLoad(::System::Collections::Generic::Dictionary<::System::String*, ::System::Object*>* intent) -> void {
    this->_bottomBar->Deselect(false);
    this->_bottomBar->Select(::ProjectZ::InGame::Interface::InterfaceElement_Directions::Left, false);
    this->_bottomBar->Deselect(false);
    this->PageLayout->Deselect(false);
    this->PageLayout->Select(::ProjectZ::InGame::Interface::InterfaceElement_Directions::Top, false);
}

auto ::ProjectZ::InGame::Pages::VideoSettingsPage::Update(::ProjectZ::InGame::Controls::CButtons pressedButtons, ::Microsoft::Xna::Framework::GameTime* gameTime) -> void {
    this->::ProjectZ::InGame::Interface::InterfacePage::Update(pressedButtons, gameTime);
    this->UpdateGameScaleSlider();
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

auto ::ProjectZ::InGame::Pages::VideoSettingsPage::OnResize_i_i(int32_t newWidth, int32_t newHeight) -> void {
}

auto ::ProjectZ::InGame::Pages::VideoSettingsPage::GameScaleSliderAdjustmentString(int32_t number) -> ::System::String* {
    int32_t maxScale = (::ProjectZ::Game1::MaxGameScale + 1);
    return ((number == maxScale) ? ::System::String::Concat(__S(363), ::ProjectZ::Game1::LanguageManager->GetString(__S(3510), __S(38), false, false)) : ([&]() -> ::System::String* {  auto __t1 = number; {  if ((__t1 == 0)) return __S(3511); } {  if ((__t1 == -1)) return __S(3512); } {  if ((__t1 == -2)) return __S(3513); } {  if ((__t1 == -3)) return __S(3514); } {  if (true) return ::System::String::Concat(::System::String::Concat(__S(363), ::System::ToStr(number)), __S(1359)); } return ::System::switch_fail<::System::String*>(); }()));
}

auto ::ProjectZ::InGame::Pages::VideoSettingsPage::UIScaleSliderAdjustmentString(int32_t number) -> ::System::String* {
    if ((number == 11))
    {
        return ::System::String::Concat(__S(363), ::ProjectZ::Game1::LanguageManager->GetString(__S(3510), __S(38), false, false));
    }
    return ::System::String::Concat(::System::String::Concat(__S(363), ::System::ToStr(number)), __S(1359));
}

auto ::ProjectZ::InGame::Pages::VideoSettingsPage::FullscreenSliderText(int32_t number) -> ::System::String* {
    return ::System::String::Concat(__S(363), ::ProjectZ::Game1::LanguageManager->GetString(::System::String::Concat(__S(3515), ::System::Prim<int32_t>::ToString((number + 1))), __S(38), false, false));
}

auto ::ProjectZ::InGame::Pages::VideoSettingsPage::FullscreenSliderAdjustment(int32_t number) -> void {
    (::ProjectZ::InGame::Things::GameSettings::ScreenMode = number);
    ::ProjectZ::Game1::ToggleFullscreen();
    (::ProjectZ::Game1::ScaleChanged = true);
}

auto ::ProjectZ::InGame::Pages::VideoSettingsPage::UpdateGameScaleSlider() -> void {
    (this->_sliderGameScale->CurrentStep = (::ProjectZ::InGame::Things::GameSettings::GameScale + 3));
}

auto ::ProjectZ::InGame::Pages::VideoSettingsPage::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch, ::Microsoft::Xna::Framework::Vector2 position, float height, float alpha) -> void {
    this->::ProjectZ::InGame::Interface::InterfacePage::Draw(spriteBatch, position, height, alpha);
    if (this->_showTooltip)
    {
        ::System::String* tooltipText = ::ProjectZ::InGame::Interface::PageTooltip::GetTooltipIndex(this->_videoSettingsLayout, this->_contentLayout, this->_tooltips);
        ::ProjectZ::InGame::Interface::PageTooltip::Draw(spriteBatch, tooltipText);
    }
}

// ---- MathHelper.cs
auto ::ProjectZ::InGame::Things::GameMath::GetRandomInt(int32_t min_, int32_t max_) -> int32_t {
    return ::ProjectZ::InGame::Things::GameMath::_rand->Next(min_, (max_ + 1));
}

auto ::ProjectZ::InGame::Things::GameMath::GetRandomFloat(float min_, float max_) -> float {
    return static_cast<float>((static_cast<double>(min_) + (static_cast<double>((max_ - min_)) * ::ProjectZ::Game1::RandomNumber->NextDouble())));
}

auto ::ProjectZ::InGame::Things::GameMath::RectToRectF(::Microsoft::Xna::Framework::Rectangle rect) -> ::ProjectZ::Base::RectangleF {
    return ::ProjectZ::Base::RectangleF(static_cast<float>((rect).X), static_cast<float>((rect).Y), static_cast<float>((rect).Width), static_cast<float>((rect).Height));
}

auto ::ProjectZ::InGame::Things::GameMath::RectFToRect(::ProjectZ::Base::RectangleF rect) -> ::Microsoft::Xna::Framework::Rectangle {
    return ::Microsoft::Xna::Framework::Rectangle(static_cast<int32_t>((rect).X), static_cast<int32_t>((rect).Y), static_cast<int32_t>((rect).Width), static_cast<int32_t>((rect).Height));
}

auto ::ProjectZ::InGame::Things::GameMath::HasSameSign(::Microsoft::Xna::Framework::Vector2 a, ::Microsoft::Xna::Framework::Vector2 b) -> bool {
    return (::ProjectZ::InGame::Things::GameMath::SameSign((a).X, (b).X) && ::ProjectZ::InGame::Things::GameMath::SameSign((a).Y, (b).Y));
}

auto ::ProjectZ::InGame::Things::GameMath::SameSign(float x, float y) -> bool {
    if (((x == 0.0f) && (y == 0.0f)))
    {
        return true;
    }
    return (::System::Math::Sign(x) == ::System::Math::Sign(y));
}

auto ::ProjectZ::InGame::Things::GameMath::HasInvertedSigns(::Microsoft::Xna::Framework::Vector2 a, ::Microsoft::Xna::Framework::Vector2 b) -> bool {
    return (::ProjectZ::InGame::Things::GameMath::OppositeSign((a).X, (b).X) && ::ProjectZ::InGame::Things::GameMath::OppositeSign((a).Y, (b).Y));
}

auto ::ProjectZ::InGame::Things::GameMath::OppositeSign(float x, float y) -> bool {
    if (((x == 0.0f) || (y == 0.0f)))
    {
        return false;
    }
    return (::System::Math::Sign(x) != ::System::Math::Sign(y));
}


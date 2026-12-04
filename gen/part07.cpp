// Generated. Do not edit.
#include "types_impl.h"
namespace dual { extern int g_hudPanel; }   // [hudpanel] runtime/dual_screen.cpp
// ---- RectangleF.cs
::ProjectZ::Base::RectangleF::RectangleF(float x, float y, float width, float height) {
    (this->X = x);
    (this->Y = y);
    (this->Width = width);
    (this->Height = height);
}

auto ::ProjectZ::Base::RectangleF::Intersects(::ProjectZ::Base::RectangleF second) -> bool {
    return (((((second).get_Left() < this->get_Right()) && (this->get_Left() < (second).get_Right())) && ((second).get_Top() < this->get_Bottom())) && (this->get_Top() < (second).get_Bottom()));
}

auto ::ProjectZ::Base::RectangleF::Contains_RectangleF(::ProjectZ::Base::RectangleF second) -> bool {
    return ((((this->get_Left() <= (second).get_Left()) && ((second).get_Right() <= this->get_Right())) && (this->get_Top() <= (second).get_Top())) && ((second).get_Bottom() <= this->get_Bottom()));
}

auto ::ProjectZ::Base::RectangleF::Contains_Vector2(::Microsoft::Xna::Framework::Vector2 position) -> bool {
    return ((((this->get_Left() <= (position).X) && ((position).X <= this->get_Right())) && (this->get_Top() <= (position).Y)) && ((position).Y <= this->get_Bottom()));
}

auto ::ProjectZ::Base::RectangleF::ToRectangle() -> ::Microsoft::Xna::Framework::Rectangle {
    return ::Microsoft::Xna::Framework::Rectangle(static_cast<int32_t>(this->X), static_cast<int32_t>(this->Y), static_cast<int32_t>(this->Width), static_cast<int32_t>(this->Height));
}

auto ::ProjectZ::Base::RectangleF::GetIntersection(::ProjectZ::Base::RectangleF second) -> ::ProjectZ::Base::RectangleF {
    float left = ::System::Math::Max(this->get_Left(), (second).get_Left());
    float right = ::System::Math::Min(this->get_Right(), (second).get_Right());
    float top = ::System::Math::Max(this->get_Top(), (second).get_Top());
    float down = ::System::Math::Min(this->get_Bottom(), (second).get_Bottom());
    return ::ProjectZ::Base::RectangleF(left, top, (right - left), (down - top));
}

auto ::ProjectZ::Base::RectangleF::op_Implicit(::Microsoft::Xna::Framework::Rectangle rectangle) -> ::ProjectZ::Base::RectangleF {
    return ::ProjectZ::Base::RectangleF(static_cast<float>((rectangle).X), static_cast<float>((rectangle).Y), static_cast<float>((rectangle).Width), static_cast<float>((rectangle).Height));
}

auto ::ProjectZ::Base::RectangleF::get_Left() -> float {
    return this->X;
}

auto ::ProjectZ::Base::RectangleF::get_Right() -> float {
    return (this->X + this->Width);
}

auto ::ProjectZ::Base::RectangleF::get_Top() -> float {
    return this->Y;
}

auto ::ProjectZ::Base::RectangleF::get_Bottom() -> float {
    return (this->Y + this->Height);
}

auto ::ProjectZ::Base::RectangleF::get_Center() -> ::Microsoft::Xna::Framework::Vector2 {
    return ::Microsoft::Xna::Framework::Vector2((this->X + (this->Width / 2.0f)), (this->Y + (this->Height / 2.0f)));
}

// ---- VirtualController.cs
auto ::ProjectZ::InGame::Controls::VirtualController::GetLeftStick() -> ::ProjectZ::InGame::Controls::VirtualStick* {
    return ::ProjectZ::InGame::Controls::VirtualController::_leftStick;
}

auto ::ProjectZ::InGame::Controls::VirtualController::GetRightStick() -> ::ProjectZ::InGame::Controls::VirtualStick* {
    return ::ProjectZ::InGame::Controls::VirtualController::_rightStick;
}

auto ::ProjectZ::InGame::Controls::VirtualController::GetButtons() -> ::System::Collections::Generic::List<::ProjectZ::InGame::Controls::VirtualButton*>* {
    return ::ProjectZ::InGame::Controls::VirtualController::_buttons;
}

auto ::ProjectZ::InGame::Controls::VirtualController::GetLeftStickOutput() -> ::Microsoft::Xna::Framework::Vector2 {
    return ((static_cast<::System::Object*>(::ProjectZ::InGame::Controls::VirtualController::_leftStick) != static_cast<::System::Object*>(nullptr)) ? ::ProjectZ::InGame::Controls::VirtualController::_leftStick->Output : ::Microsoft::Xna::Framework::Vector2::get_Zero());
}

auto ::ProjectZ::InGame::Controls::VirtualController::GetRightStickOutput() -> ::Microsoft::Xna::Framework::Vector2 {
    return ((static_cast<::System::Object*>(::ProjectZ::InGame::Controls::VirtualController::_rightStick) != static_cast<::System::Object*>(nullptr)) ? ::ProjectZ::InGame::Controls::VirtualController::_rightStick->Output : ::Microsoft::Xna::Framework::Vector2::get_Zero());
}

auto ::ProjectZ::InGame::Controls::VirtualController::GetShadowOffset() -> ::Microsoft::Xna::Framework::Point {
    int32_t offset = static_cast<int32_t>((3.0f * ::ProjectZ::InGame::Controls::VirtualController::get_ControlsScale()));
    return ::Microsoft::Xna::Framework::Point(offset, offset);
}

auto ::ProjectZ::InGame::Controls::VirtualController::Initialize(int32_t screenWidth, int32_t screenHeight, ::System::Nullable<bool> isMenu) -> void {
    ::System::Collections::Generic::Dictionary<::ProjectZ::InGame::Controls::CButtons, ::System::ValueTuple<bool, bool, ::System::Nullable<int32_t>>>* previousStates = ::System::gc_new<::System::Collections::Generic::Dictionary<::ProjectZ::InGame::Controls::CButtons, ::System::ValueTuple<bool, bool, ::System::Nullable<int32_t>>>>();
    for (::ProjectZ::InGame::Controls::VirtualButton* b : ::System::iter(*(::ProjectZ::InGame::Controls::VirtualController::_buttons)))
    {
        previousStates->set_Item(b->Button, ::System::ValueTuple<bool, bool, ::System::Nullable<int32_t>>(b->IsDown, b->WasDown, b->TouchId));
    }
    ::System::Nullable<::System::ValueTuple<bool, bool, ::System::Nullable<int32_t>>> previousControllerState = ((static_cast<::System::Object*>(::ProjectZ::InGame::Controls::VirtualController::_controllerButton) != static_cast<::System::Object*>(nullptr)) ? ::System::Nullable<::System::ValueTuple<bool, bool, ::System::Nullable<int32_t>>>((::System::ValueTuple<bool, bool, ::System::Nullable<int32_t>>)(::System::ValueTuple<bool, bool, ::System::Nullable<int32_t>>(::ProjectZ::InGame::Controls::VirtualController::_controllerButton->IsDown, ::ProjectZ::InGame::Controls::VirtualController::_controllerButton->WasDown, ::ProjectZ::InGame::Controls::VirtualController::_controllerButton->TouchId))) : ::System::Nullable<::System::ValueTuple<bool, bool, ::System::Nullable<int32_t>>>{});
    (::ProjectZ::InGame::Controls::VirtualController::_dPadSprite = static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr));
    (::ProjectZ::InGame::Controls::VirtualController::_dPadActive = false);
    (::ProjectZ::InGame::Controls::VirtualController::_dPadEditorOnly = false);
    (::ProjectZ::InGame::Controls::VirtualController::_leftStick = static_cast<::ProjectZ::InGame::Controls::VirtualStick*>(nullptr));
    (::ProjectZ::InGame::Controls::VirtualController::_rightStick = static_cast<::ProjectZ::InGame::Controls::VirtualStick*>(nullptr));
    ::ProjectZ::InGame::Controls::VirtualController::_buttons->Clear();
    (::ProjectZ::InGame::Controls::VirtualController::_controllerButton = static_cast<::ProjectZ::InGame::Controls::VirtualButton*>(nullptr));
    (::ProjectZ::InGame::Controls::VirtualController::_controllerHideTimer = 0.0f);
    (::ProjectZ::InGame::Controls::VirtualController::_controllerButtonHidden = false);
    if (!::System::nullable_eq(isMenu, nullptr))
    {
        (::ProjectZ::InGame::Controls::VirtualController::menu = (isMenu).get_Value());
    }
    (::ProjectZ::InGame::Controls::VirtualController::_screenWidth = screenWidth);
    (::ProjectZ::InGame::Controls::VirtualController::_screenHeight = screenHeight);
    float scale = ::ProjectZ::InGame::Controls::VirtualController::get_ControlsScale();
    int32_t buttonSize = static_cast<int32_t>((40.0f * scale));
    int32_t margin = static_cast<int32_t>((16.0f * scale));
    int32_t spacing = static_cast<int32_t>((8.0f * scale));
    int32_t leftX = margin;
    int32_t leftY = (screenHeight - margin);
    (::ProjectZ::InGame::Controls::VirtualController::_dPadDefaultBounds = ::Microsoft::Xna::Framework::Rectangle(leftX, ((leftY - (buttonSize * 3)) - (spacing * 2)), ((buttonSize * 3) + (spacing * 2)), ((buttonSize * 3) + (spacing * 2))));
    (::ProjectZ::InGame::Controls::VirtualController::_dPadBounds = ::ProjectZ::InGame::Controls::VirtualController::_dPadDefaultBounds);
    bool edit = ::ProjectZ::InGame::Controls::VirtualController::get_EditMode();
    bool dPadEnabled = ((((::ProjectZ::InGame::Things::GameSettings::TouchMovement == 0) || (::ProjectZ::InGame::Things::GameSettings::TouchMovement == 2))) || ((::ProjectZ::InGame::Things::GameSettings::TouchMovement == 1) && (::ProjectZ::InGame::Controls::VirtualController::menu || edit)));
    if ((dPadEnabled || edit))
    {
        (::ProjectZ::InGame::Controls::VirtualController::_dPadSprite = ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(660)));
        (::ProjectZ::InGame::Controls::VirtualController::_dPadActive = true);
        (::ProjectZ::InGame::Controls::VirtualController::_dPadEditorOnly = (!dPadEnabled));
        ::Microsoft::Xna::Framework::Rectangle rectLeft = ::Microsoft::Xna::Framework::Rectangle(leftX, ((leftY - (buttonSize * 2)) - spacing), buttonSize, buttonSize);
        ::Microsoft::Xna::Framework::Rectangle rectUp = ::Microsoft::Xna::Framework::Rectangle(((leftX + buttonSize) + spacing), ((leftY - (buttonSize * 3)) - (spacing * 2)), buttonSize, buttonSize);
        ::Microsoft::Xna::Framework::Rectangle rectRight = ::Microsoft::Xna::Framework::Rectangle(((leftX + (buttonSize * 2)) + (spacing * 2)), ((leftY - (buttonSize * 2)) - spacing), buttonSize, buttonSize);
        ::Microsoft::Xna::Framework::Rectangle rectDown = ::Microsoft::Xna::Framework::Rectangle(((leftX + buttonSize) + spacing), (leftY - buttonSize), buttonSize, buttonSize);
        ::ProjectZ::InGame::Controls::VirtualController::_buttons->Add((::System::gc_alloc<::ProjectZ::InGame::Controls::VirtualButton>())->__ctor(__S(561), ::ProjectZ::InGame::Controls::CButtons::Left, rectLeft));
        ::ProjectZ::InGame::Controls::VirtualController::_buttons->Add((::System::gc_alloc<::ProjectZ::InGame::Controls::VirtualButton>())->__ctor(__S(561), ::ProjectZ::InGame::Controls::CButtons::Up, rectUp));
        ::ProjectZ::InGame::Controls::VirtualController::_buttons->Add((::System::gc_alloc<::ProjectZ::InGame::Controls::VirtualButton>())->__ctor(__S(561), ::ProjectZ::InGame::Controls::CButtons::Right, rectRight));
        ::ProjectZ::InGame::Controls::VirtualController::_buttons->Add((::System::gc_alloc<::ProjectZ::InGame::Controls::VirtualButton>())->__ctor(__S(561), ::ProjectZ::InGame::Controls::CButtons::Down, rectDown));
        ::Microsoft::Xna::Framework::Rectangle rectUpLeft = ::Microsoft::Xna::Framework::Rectangle(leftX, ((leftY - (buttonSize * 3)) - (spacing * 2)), buttonSize, buttonSize);
        ::Microsoft::Xna::Framework::Rectangle rectUpRight = ::Microsoft::Xna::Framework::Rectangle(((leftX + (buttonSize * 2)) + (spacing * 2)), ((leftY - (buttonSize * 3)) - (spacing * 2)), buttonSize, buttonSize);
        ::Microsoft::Xna::Framework::Rectangle rectDownLeft = ::Microsoft::Xna::Framework::Rectangle(leftX, (leftY - buttonSize), buttonSize, buttonSize);
        ::Microsoft::Xna::Framework::Rectangle rectDownRight = ::Microsoft::Xna::Framework::Rectangle(((leftX + (buttonSize * 2)) + (spacing * 2)), (leftY - buttonSize), buttonSize, buttonSize);
        ::ProjectZ::InGame::Controls::VirtualController::_buttons->Add((::System::gc_alloc<::ProjectZ::InGame::Controls::VirtualButton>())->__ctor(__S(561), static_cast<::ProjectZ::InGame::Controls::CButtons>(5), rectUpLeft));
        ::ProjectZ::InGame::Controls::VirtualController::_buttons->Add((::System::gc_alloc<::ProjectZ::InGame::Controls::VirtualButton>())->__ctor(__S(561), static_cast<::ProjectZ::InGame::Controls::CButtons>(9), rectUpRight));
        ::ProjectZ::InGame::Controls::VirtualController::_buttons->Add((::System::gc_alloc<::ProjectZ::InGame::Controls::VirtualButton>())->__ctor(__S(561), static_cast<::ProjectZ::InGame::Controls::CButtons>(6), rectDownLeft));
        ::ProjectZ::InGame::Controls::VirtualController::_buttons->Add((::System::gc_alloc<::ProjectZ::InGame::Controls::VirtualButton>())->__ctor(__S(561), static_cast<::ProjectZ::InGame::Controls::CButtons>(10), rectDownRight));
    }
    int32_t rightX = (screenWidth - margin);
    int32_t rightY = (screenHeight - margin);
    ::Microsoft::Xna::Framework::Rectangle rectX = ::Microsoft::Xna::Framework::Rectangle(((rightX - (buttonSize * 3)) - (spacing * 2)), ((rightY - (buttonSize * 2)) - spacing), buttonSize, buttonSize);
    ::Microsoft::Xna::Framework::Rectangle rectY = ::Microsoft::Xna::Framework::Rectangle(((rightX - (buttonSize * 2)) - spacing), ((rightY - (buttonSize * 3)) - (spacing * 2)), buttonSize, buttonSize);
    ::Microsoft::Xna::Framework::Rectangle rectB = ::Microsoft::Xna::Framework::Rectangle((rightX - buttonSize), ((rightY - (buttonSize * 2)) - spacing), buttonSize, buttonSize);
    ::Microsoft::Xna::Framework::Rectangle rectA = ::Microsoft::Xna::Framework::Rectangle(((rightX - (buttonSize * 2)) - spacing), (rightY - buttonSize), buttonSize, buttonSize);
    ::ProjectZ::InGame::Controls::VirtualController::_buttons->Add((::System::gc_alloc<::ProjectZ::InGame::Controls::VirtualButton>())->__ctor(__S(661), ::ProjectZ::InGame::Controls::CButtons::X, rectX));
    ::ProjectZ::InGame::Controls::VirtualController::_buttons->Add((::System::gc_alloc<::ProjectZ::InGame::Controls::VirtualButton>())->__ctor(__S(662), ::ProjectZ::InGame::Controls::CButtons::Y, rectY));
    ::ProjectZ::InGame::Controls::VirtualController::_buttons->Add((::System::gc_alloc<::ProjectZ::InGame::Controls::VirtualButton>())->__ctor(__S(663), ::ProjectZ::InGame::Controls::CButtons::B, rectB));
    ::ProjectZ::InGame::Controls::VirtualController::_buttons->Add((::System::gc_alloc<::ProjectZ::InGame::Controls::VirtualButton>())->__ctor(__S(664), ::ProjectZ::InGame::Controls::CButtons::A, rectA));
    if ((::ProjectZ::InGame::Things::GameSettings::TouchSticks || edit))
    {
        bool sticksEditorOnly = (!::ProjectZ::InGame::Things::GameSettings::TouchSticks);
        int32_t extraButtonLift = (::ProjectZ::InGame::Things::GameSettings::SixButtons ? (buttonSize + spacing) : spacing);
        ::Microsoft::Xna::Framework::Rectangle rectExtraR = ::Microsoft::Xna::Framework::Rectangle((rectY).X, ((((rectY).Y - buttonSize) - spacing) - extraButtonLift), buttonSize, buttonSize);
        ::Microsoft::Xna::Framework::Rectangle anchorExtraR = ::Microsoft::Xna::Framework::Rectangle((rectY).X, ((((rectY).Y - buttonSize) - spacing) - (buttonSize + spacing)), buttonSize, buttonSize);
        ::ProjectZ::InGame::Controls::VirtualController::_buttons->Add(([&]() -> ::ProjectZ::InGame::Controls::VirtualButton* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::Controls::VirtualButton>())->__ctor(__S(665), ::ProjectZ::InGame::Controls::CButtons::RS, rectExtraR); (__t1->LayoutAnchor = anchorExtraR); (__t1->EditorOnly = sticksEditorOnly); return __t1; }()));
        int32_t dpadCenterX = (((::ProjectZ::InGame::Controls::VirtualController::_dPadDefaultBounds).X + ((::ProjectZ::InGame::Controls::VirtualController::_dPadDefaultBounds).Width / 2)) - (buttonSize / 2));
        ::Microsoft::Xna::Framework::Rectangle rectExtraL = ::Microsoft::Xna::Framework::Rectangle(dpadCenterX, (((::ProjectZ::InGame::Controls::VirtualController::_dPadDefaultBounds).Y - (buttonSize * 2)) - spacing), buttonSize, buttonSize);
        ::ProjectZ::InGame::Controls::VirtualController::_buttons->Add(([&]() -> ::ProjectZ::InGame::Controls::VirtualButton* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::Controls::VirtualButton>())->__ctor(__S(666), ::ProjectZ::InGame::Controls::CButtons::LS, rectExtraL); (__t2->EditorOnly = sticksEditorOnly); return __t2; }()));
    }
    float stickRadius = (40.0f * scale);
    float clusterWidth = static_cast<float>(((buttonSize * 3) + (spacing * 2)));
    float stickGap = (static_cast<float>((spacing * 2)) + stickRadius);
    int32_t stickLift = static_cast<int32_t>((20.0f * scale));
    ::Microsoft::Xna::Framework::Vector2 stickBesideDPad = ::Microsoft::Xna::Framework::Vector2(((static_cast<float>(leftX) + clusterWidth) + stickGap), ((static_cast<float>((screenHeight - margin)) - stickRadius) - static_cast<float>(stickLift)));
    ::Microsoft::Xna::Framework::Vector2 stickInCorner = ::Microsoft::Xna::Framework::Vector2((static_cast<float>(leftX) + stickGap), ((static_cast<float>((screenHeight - margin)) - stickRadius) - static_cast<float>(stickLift)));
    bool leftStickEnabled = ((((::ProjectZ::InGame::Things::GameSettings::TouchMovement == 0) || (::ProjectZ::InGame::Things::GameSettings::TouchMovement == 3))) || ((::ProjectZ::InGame::Things::GameSettings::TouchMovement == 1) && ((!::ProjectZ::InGame::Controls::VirtualController::menu) || edit)));
    if ((leftStickEnabled || edit))
    {
        ::Microsoft::Xna::Framework::Vector2 leftStickCenter = ((((::ProjectZ::InGame::Things::GameSettings::TouchMovement == 1) || (::ProjectZ::InGame::Things::GameSettings::TouchMovement == 3))) ? stickInCorner : stickBesideDPad);
        (::ProjectZ::InGame::Controls::VirtualController::_leftStick = ([&]() -> ::ProjectZ::InGame::Controls::VirtualStick* { auto __t3 = (::System::gc_alloc<::ProjectZ::InGame::Controls::VirtualStick>())->__ctor(__S(667), leftStickCenter, stickRadius); (__t3->LayoutKey = __S(658)); (__t3->AnchorCenter = stickBesideDPad); (__t3->EditorOnly = (!leftStickEnabled)); return __t3; }()));
    }
    if (((!::ProjectZ::InGame::Things::GameSettings::CameraLock) || edit))
    {
        ::Microsoft::Xna::Framework::Vector2 rightStickCenter = ::Microsoft::Xna::Framework::Vector2(((static_cast<float>(rightX) - clusterWidth) - stickGap), ((static_cast<float>((screenHeight - margin)) - stickRadius) - static_cast<float>(stickLift)));
        (::ProjectZ::InGame::Controls::VirtualController::_rightStick = ([&]() -> ::ProjectZ::InGame::Controls::VirtualStick* { auto __t4 = (::System::gc_alloc<::ProjectZ::InGame::Controls::VirtualStick>())->__ctor(__S(668), rightStickCenter, stickRadius); (__t4->LayoutKey = __S(659)); (__t4->EditorOnly = ::ProjectZ::InGame::Things::GameSettings::CameraLock); return __t4; }()));
    }
    int32_t topY = margin;
    ::Microsoft::Xna::Framework::Rectangle rectLB6 = ::Microsoft::Xna::Framework::Rectangle((rectX).X, (((rectY).Y - buttonSize) - spacing), buttonSize, buttonSize);
    ::Microsoft::Xna::Framework::Rectangle rectRB6 = ::Microsoft::Xna::Framework::Rectangle((rectB).X, (((rectY).Y - buttonSize) - spacing), buttonSize, buttonSize);
    bool triggersScaleOnly = (::ProjectZ::InGame::Things::GameSettings::TriggersScale && (!::ProjectZ::InGame::Things::GameSettings::SixButtons));
    bool triggersEnabled = (::ProjectZ::InGame::Things::GameSettings::SixButtons && ::ProjectZ::InGame::Things::GameSettings::TriggersScale);
    if ((::ProjectZ::InGame::Things::GameSettings::SixButtons || (edit && (!triggersScaleOnly))))
    {
        bool shouldersEditorOnly = (!::ProjectZ::InGame::Things::GameSettings::SixButtons);
        ::ProjectZ::InGame::Controls::VirtualController::_buttons->Add(([&]() -> ::ProjectZ::InGame::Controls::VirtualButton* { auto __t5 = (::System::gc_alloc<::ProjectZ::InGame::Controls::VirtualButton>())->__ctor(__S(669), ::ProjectZ::InGame::Controls::CButtons::LB, rectLB6); (__t5->EditorOnly = shouldersEditorOnly); return __t5; }()));
        ::ProjectZ::InGame::Controls::VirtualController::_buttons->Add(([&]() -> ::ProjectZ::InGame::Controls::VirtualButton* { auto __t6 = (::System::gc_alloc<::ProjectZ::InGame::Controls::VirtualButton>())->__ctor(__S(670), ::ProjectZ::InGame::Controls::CButtons::RB, rectRB6); (__t6->EditorOnly = shouldersEditorOnly); return __t6; }()));
    }
    else
    {
        if (triggersScaleOnly)
        {
            ::ProjectZ::InGame::Controls::VirtualController::_buttons->Add(([&]() -> ::ProjectZ::InGame::Controls::VirtualButton* { auto __t7 = (::System::gc_alloc<::ProjectZ::InGame::Controls::VirtualButton>())->__ctor(__S(670), ::ProjectZ::InGame::Controls::CButtons::RB, ::Microsoft::Xna::Framework::Rectangle((((screenWidth - margin) - (buttonSize * 2)) - (spacing * 2)), topY, buttonSize, buttonSize)); (__t7->LayoutAnchor = rectRB6); return __t7; }()));
            ::ProjectZ::InGame::Controls::VirtualController::_buttons->Add(([&]() -> ::ProjectZ::InGame::Controls::VirtualButton* { auto __t8 = (::System::gc_alloc<::ProjectZ::InGame::Controls::VirtualButton>())->__ctor(__S(669), ::ProjectZ::InGame::Controls::CButtons::LB, ::Microsoft::Xna::Framework::Rectangle(((margin + buttonSize) + (spacing * 2)), topY, buttonSize, buttonSize)); (__t8->LayoutAnchor = rectLB6); return __t8; }()));
        }
    }
    if ((triggersEnabled || edit))
    {
        ::ProjectZ::InGame::Controls::VirtualController::_buttons->Add(([&]() -> ::ProjectZ::InGame::Controls::VirtualButton* { auto __t9 = (::System::gc_alloc<::ProjectZ::InGame::Controls::VirtualButton>())->__ctor(__S(671), ::ProjectZ::InGame::Controls::CButtons::RT, ::Microsoft::Xna::Framework::Rectangle(((screenWidth - margin) - buttonSize), topY, buttonSize, buttonSize)); (__t9->EditorOnly = (!triggersEnabled)); return __t9; }()));
        ::ProjectZ::InGame::Controls::VirtualController::_buttons->Add(([&]() -> ::ProjectZ::InGame::Controls::VirtualButton* { auto __t10 = (::System::gc_alloc<::ProjectZ::InGame::Controls::VirtualButton>())->__ctor(__S(672), ::ProjectZ::InGame::Controls::CButtons::LT, ::Microsoft::Xna::Framework::Rectangle(margin, topY, buttonSize, buttonSize)); (__t10->EditorOnly = (!triggersEnabled)); return __t10; }()));
    }
    int32_t centerX = (screenWidth / 2);
    int32_t bottomY = ((screenHeight - margin) - buttonSize);
    ::ProjectZ::InGame::Controls::VirtualController::_buttons->Add((::System::gc_alloc<::ProjectZ::InGame::Controls::VirtualButton>())->__ctor(__S(673), ::ProjectZ::InGame::Controls::CButtons::Select, ::Microsoft::Xna::Framework::Rectangle(((centerX - (buttonSize * 2)) - spacing), bottomY, buttonSize, buttonSize)));
    (::ProjectZ::InGame::Controls::VirtualController::_controllerButton = (::System::gc_alloc<::ProjectZ::InGame::Controls::VirtualButton>())->__ctor(__S(674), ::ProjectZ::InGame::Controls::CButtons::None, ::Microsoft::Xna::Framework::Rectangle((centerX - (buttonSize / 2)), bottomY, buttonSize, buttonSize)));
    ::ProjectZ::InGame::Controls::VirtualController::_buttons->Add((::System::gc_alloc<::ProjectZ::InGame::Controls::VirtualButton>())->__ctor(__S(675), ::ProjectZ::InGame::Controls::CButtons::Start, ::Microsoft::Xna::Framework::Rectangle(((centerX + buttonSize) + spacing), bottomY, buttonSize, buttonSize)));
    ::ProjectZ::InGame::Controls::VirtualController::ApplyLayout();
    for (::ProjectZ::InGame::Controls::VirtualButton* button : ::System::iter(*(::ProjectZ::InGame::Controls::VirtualController::_buttons)))
    {
        ::System::ValueTuple<bool, bool, ::System::Nullable<int32_t>> state{};
        if (previousStates->TryGetValue(button->Button, state))
        {
            (button->IsDown = (state).Item1);
            (button->WasDown = (state).Item2);
            (button->TouchId = (state).Item3);
        }
    }
    if (((static_cast<::System::Object*>(::ProjectZ::InGame::Controls::VirtualController::_controllerButton) != static_cast<::System::Object*>(nullptr)) && (previousControllerState).HasValue))
    {
        (::ProjectZ::InGame::Controls::VirtualController::_controllerButton->IsDown = ((previousControllerState).get_Value()).Item1);
        (::ProjectZ::InGame::Controls::VirtualController::_controllerButton->WasDown = ((previousControllerState).get_Value()).Item2);
        (::ProjectZ::InGame::Controls::VirtualController::_controllerButton->TouchId = ((previousControllerState).get_Value()).Item3);
    }
}

auto ::ProjectZ::InGame::Controls::VirtualController::UpdateButtonsAlpha() -> void {
    for (::ProjectZ::InGame::Controls::VirtualButton* button : ::System::iter(*(::ProjectZ::InGame::Controls::VirtualController::_buttons)))
    {
        (button->DisplayAlpha = ::ProjectZ::InGame::Controls::VirtualController::UpdateButtonAlpha(button->DisplayAlpha, button->IsDown, false));
        (button->ShadowAlpha = ::ProjectZ::InGame::Controls::VirtualController::UpdateShadowAlpha(button->ShadowAlpha, button->IsDown, false));
    }
    if ((static_cast<::System::Object*>(::ProjectZ::InGame::Controls::VirtualController::_controllerButton) != static_cast<::System::Object*>(nullptr)))
    {
        (::ProjectZ::InGame::Controls::VirtualController::_controllerButton->DisplayAlpha = ::ProjectZ::InGame::Controls::VirtualController::UpdateButtonAlpha(::ProjectZ::InGame::Controls::VirtualController::_controllerButton->DisplayAlpha, ::ProjectZ::InGame::Controls::VirtualController::_controllerButton->IsDown, true));
        (::ProjectZ::InGame::Controls::VirtualController::_controllerButton->ShadowAlpha = ::ProjectZ::InGame::Controls::VirtualController::UpdateShadowAlpha(::ProjectZ::InGame::Controls::VirtualController::_controllerButton->ShadowAlpha, ::ProjectZ::InGame::Controls::VirtualController::_controllerButton->IsDown, true));
    }
    if ((static_cast<::System::Object*>(::ProjectZ::InGame::Controls::VirtualController::_leftStick) != static_cast<::System::Object*>(nullptr)))
    {
        (::ProjectZ::InGame::Controls::VirtualController::_leftStick->DisplayAlpha = ::ProjectZ::InGame::Controls::VirtualController::UpdateButtonAlpha(::ProjectZ::InGame::Controls::VirtualController::_leftStick->DisplayAlpha, ::ProjectZ::InGame::Controls::VirtualController::_leftStick->IsDown, false));
        (::ProjectZ::InGame::Controls::VirtualController::_leftStick->ShadowAlpha = ::ProjectZ::InGame::Controls::VirtualController::UpdateShadowAlpha(::ProjectZ::InGame::Controls::VirtualController::_leftStick->ShadowAlpha, ::ProjectZ::InGame::Controls::VirtualController::_leftStick->IsDown, false));
    }
    if ((static_cast<::System::Object*>(::ProjectZ::InGame::Controls::VirtualController::_rightStick) != static_cast<::System::Object*>(nullptr)))
    {
        (::ProjectZ::InGame::Controls::VirtualController::_rightStick->DisplayAlpha = ::ProjectZ::InGame::Controls::VirtualController::UpdateButtonAlpha(::ProjectZ::InGame::Controls::VirtualController::_rightStick->DisplayAlpha, ::ProjectZ::InGame::Controls::VirtualController::_rightStick->IsDown, false));
        (::ProjectZ::InGame::Controls::VirtualController::_rightStick->ShadowAlpha = ::ProjectZ::InGame::Controls::VirtualController::UpdateShadowAlpha(::ProjectZ::InGame::Controls::VirtualController::_rightStick->ShadowAlpha, ::ProjectZ::InGame::Controls::VirtualController::_rightStick->IsDown, false));
    }
    bool dPadActive = ::ProjectZ::InGame::Controls::VirtualController::DPadIsActive();
    (::ProjectZ::InGame::Controls::VirtualController::DPadButtonAlpha = ::ProjectZ::InGame::Controls::VirtualController::UpdateButtonAlpha(::ProjectZ::InGame::Controls::VirtualController::DPadButtonAlpha, dPadActive, false));
    (::ProjectZ::InGame::Controls::VirtualController::DPadShadowAlpha = ::ProjectZ::InGame::Controls::VirtualController::UpdateShadowAlpha(::ProjectZ::InGame::Controls::VirtualController::DPadShadowAlpha, dPadActive, false));
}

auto ::ProjectZ::InGame::Controls::VirtualController::UpdateButtonAlpha(float currentAlpha, bool isActive, bool isControllerButton) -> float {
    float buttonMaxAlpha = 1.0f;
    float targetAlpha = float{};
    if (isControllerButton)
    {
        if (((::ProjectZ::InGame::Things::GameSettings::TouchControls == 0) && ::ProjectZ::InGame::Controls::VirtualController::_controllerButtonHidden))
        {
            (targetAlpha = 0.0f);
        }
        else
        {
            (targetAlpha = (isActive ? buttonMaxAlpha : (static_cast<float>(::ProjectZ::InGame::Things::GameSettings::TouchOpacity) * 0.01f)));
        }
    }
    else
    {
        if ((::ProjectZ::InGame::Things::GameSettings::TouchControls == 0))
        {
            (targetAlpha = 0.0f);
        }
        else
        {
            if ((::ProjectZ::InGame::Things::GameSettings::TouchControls == 2))
            {
                (targetAlpha = buttonMaxAlpha);
            }
            else
            {
                (targetAlpha = (isActive ? buttonMaxAlpha : (static_cast<float>(::ProjectZ::InGame::Things::GameSettings::TouchOpacity) * 0.01f)));
            }
        }
    }
    float speed = (0.01f * ::ProjectZ::Game1::DeltaTime);
    return ::Microsoft::Xna::Framework::MathHelper::Lerp(currentAlpha, targetAlpha, ::Microsoft::Xna::Framework::MathHelper::Clamp(speed, 0.0f, 1.0f));
}

auto ::ProjectZ::InGame::Controls::VirtualController::UpdateShadowAlpha(float currentAlpha, bool isActive, bool isControllerButton) -> float {
    float targetAlpha = float{};
    if (isControllerButton)
    {
        if (((::ProjectZ::InGame::Things::GameSettings::TouchControls == 0) && ::ProjectZ::InGame::Controls::VirtualController::_controllerButtonHidden))
        {
            (targetAlpha = 0.0f);
        }
        else
        {
            (targetAlpha = (static_cast<float>(::ProjectZ::InGame::Things::GameSettings::ShadowOpacity) * 0.01f));
        }
    }
    else
    {
        if ((::ProjectZ::InGame::Things::GameSettings::TouchControls == 0))
        {
            (targetAlpha = 0.0f);
        }
        else
        {
            (targetAlpha = (static_cast<float>(::ProjectZ::InGame::Things::GameSettings::ShadowOpacity) * 0.01f));
        }
    }
    float speed = (0.01f * ::ProjectZ::Game1::DeltaTime);
    return ::Microsoft::Xna::Framework::MathHelper::Lerp(currentAlpha, targetAlpha, ::Microsoft::Xna::Framework::MathHelper::Clamp(speed, 0.0f, 1.0f));
}

auto ::ProjectZ::InGame::Controls::VirtualController::Update() -> void {
    for (::ProjectZ::InGame::Controls::VirtualButton* button : ::System::iter(*(::ProjectZ::InGame::Controls::VirtualController::_buttons)))
    {
        button->BeginUpdate();
    }
    { auto __t1 = ::ProjectZ::InGame::Controls::VirtualController::_controllerButton; if (__t1 != nullptr) { __t1->BeginUpdate(); } };
    { auto __t2 = ::ProjectZ::InGame::Controls::VirtualController::_leftStick; if (__t2 != nullptr) { __t2->BeginUpdate(); } };
    { auto __t3 = ::ProjectZ::InGame::Controls::VirtualController::_rightStick; if (__t3 != nullptr) { __t3->BeginUpdate(); } };
    if (::ProjectZ::InGame::Controls::VirtualController::get_EditMode())
    {
        ::ProjectZ::InGame::Controls::VirtualController::UpdateEditMode();
        return;
    }
    ::System::Collections::Generic::IReadOnlyList<::ProjectZ::PlatformTouch>* touches = ::ProjectZ::Game1::get_PlatformInput()->get_Touches();
    int32_t holdPadding = static_cast<int32_t>((12.0f * ::ProjectZ::InGame::Controls::VirtualController::get_ControlsScale()));
    bool anyTouchActive = false;
    {
        int32_t i = 0;
        for (; (i < touches->get_Count()); (i++))
        {
            ::ProjectZ::PlatformTouch touch = touches->get_Item(i);
            if ((((touch).get_State() == ::ProjectZ::PlatformTouchState::Pressed) || ((touch).get_State() == ::ProjectZ::PlatformTouchState::Moved)))
            {
                (anyTouchActive = true);
                break;
            }
        }
    }
    if ((::ProjectZ::InGame::Things::GameSettings::TouchControls == 0))
    {
        if (anyTouchActive)
        {
            (::ProjectZ::InGame::Controls::VirtualController::_controllerHideTimer = 0.0f);
            (::ProjectZ::InGame::Controls::VirtualController::_controllerButtonHidden = false);
        }
        else
        {
            (::ProjectZ::InGame::Controls::VirtualController::_controllerHideTimer += ::ProjectZ::Game1::DeltaTime);
            if ((::ProjectZ::InGame::Controls::VirtualController::_controllerHideTimer >= 5000.0f))
            {
                (::ProjectZ::InGame::Controls::VirtualController::_controllerButtonHidden = true);
            }
        }
    }
    else
    {
        (::ProjectZ::InGame::Controls::VirtualController::_controllerHideTimer = 0.0f);
        (::ProjectZ::InGame::Controls::VirtualController::_controllerButtonHidden = false);
    }
    if (((static_cast<::System::Object*>(::ProjectZ::InGame::Controls::VirtualController::_controllerButton) != static_cast<::System::Object*>(nullptr)) && !::System::nullable_eq(::ProjectZ::InGame::Controls::VirtualController::_controllerButton->TouchId, nullptr)))
    {
        bool foundTouch = false;
        {
            int32_t i = 0;
            for (; (i < touches->get_Count()); (i++))
            {
                ::ProjectZ::PlatformTouch touch = touches->get_Item(i);
                if (((touch).get_Id() != (::ProjectZ::InGame::Controls::VirtualController::_controllerButton->TouchId).get_Value()))
                {
                    continue;
                }
                if ((((touch).get_State() == ::ProjectZ::PlatformTouchState::Released) || ((touch).get_State() == ::ProjectZ::PlatformTouchState::Invalid)))
                {
                    break;
                }
                (foundTouch = true);
                if (::ProjectZ::InGame::Controls::VirtualController::_controllerButton->ContainsExpanded(((touch).get_Position()).ToPoint(), holdPadding))
                {
                    (::ProjectZ::InGame::Controls::VirtualController::_controllerButton->IsDown = true);
                }
                break;
            }
        }
        if (((!foundTouch) || (!::ProjectZ::InGame::Controls::VirtualController::_controllerButton->IsDown)))
        {
            (::ProjectZ::InGame::Controls::VirtualController::_controllerButton->TouchId = ::System::Nullable<int32_t>{});
        }
    }
    if ((::ProjectZ::InGame::Things::GameSettings::TouchControls == 0))
    {
        if ((((static_cast<::System::Object*>(::ProjectZ::InGame::Controls::VirtualController::_controllerButton) != static_cast<::System::Object*>(nullptr)) && (!::ProjectZ::InGame::Controls::VirtualController::_controllerButtonHidden)) && ::System::nullable_eq(::ProjectZ::InGame::Controls::VirtualController::_controllerButton->TouchId, nullptr)))
        {
            {
                int32_t i = 0;
                for (; (i < touches->get_Count()); (i++))
                {
                    ::ProjectZ::PlatformTouch touch = touches->get_Item(i);
                    if (((touch).get_State() != ::ProjectZ::PlatformTouchState::Pressed))
                    {
                        continue;
                    }
                    if (::ProjectZ::InGame::Controls::VirtualController::_controllerButton->Contains(((touch).get_Position()).ToPoint()))
                    {
                        (::ProjectZ::InGame::Controls::VirtualController::_controllerButton->IsDown = true);
                        (::ProjectZ::InGame::Controls::VirtualController::_controllerButton->TouchId = ::System::Nullable<int32_t>((int32_t)((touch).get_Id())));
                        break;
                    }
                }
            }
        }
        for (::ProjectZ::InGame::Controls::VirtualButton* button : ::System::iter(*(::ProjectZ::InGame::Controls::VirtualController::_buttons)))
        {
            (button->TouchId = ::System::Nullable<int32_t>{});
        }
        if ((static_cast<::System::Object*>(::ProjectZ::InGame::Controls::VirtualController::_leftStick) != static_cast<::System::Object*>(nullptr)))
        {
            (::ProjectZ::InGame::Controls::VirtualController::_leftStick->TouchId = ::System::Nullable<int32_t>{});
        }
        if ((static_cast<::System::Object*>(::ProjectZ::InGame::Controls::VirtualController::_rightStick) != static_cast<::System::Object*>(nullptr)))
        {
            (::ProjectZ::InGame::Controls::VirtualController::_rightStick->TouchId = ::System::Nullable<int32_t>{});
        }
        ::ProjectZ::InGame::Controls::VirtualController::UpdateButtonsAlpha();
        if (::ProjectZ::InGame::Controls::VirtualController::ControllerButtonPressed())
        {
            (::ProjectZ::InGame::Things::GameSettings::TouchControls = 1);
            ::ProjectZ::InGame::Interface::InterfacePage* onScreenControlsPage{};
            if (::ProjectZ::Game1::UiPageManager->InsideElement->TryGetValue(::System::TypeOf<::ProjectZ::InGame::Pages::ControlOnScreenPage>(), onScreenControlsPage))
            {
                ::ProjectZ::InGame::Pages::ControlOnScreenPage* onScreenSettingsPage = ::System::cast<::ProjectZ::InGame::Pages::ControlOnScreenPage>(onScreenControlsPage);
                onScreenSettingsPage->SetOnScreenControlsSlider(::ProjectZ::InGame::Things::GameSettings::TouchControls);
            }
        }
        return;
    }
    for (::ProjectZ::InGame::Controls::VirtualButton* button : ::System::iter(*(::ProjectZ::InGame::Controls::VirtualController::_buttons)))
    {
        if (::System::nullable_eq(button->TouchId, nullptr))
        {
            continue;
        }
        bool foundTouch = false;
        {
            int32_t i = 0;
            for (; (i < touches->get_Count()); (i++))
            {
                ::ProjectZ::PlatformTouch touch = touches->get_Item(i);
                if (((touch).get_Id() != (button->TouchId).get_Value()))
                {
                    continue;
                }
                if ((((touch).get_State() == ::ProjectZ::PlatformTouchState::Released) || ((touch).get_State() == ::ProjectZ::PlatformTouchState::Invalid)))
                {
                    break;
                }
                (foundTouch = true);
                if (button->ContainsExpanded(((touch).get_Position()).ToPoint(), holdPadding))
                {
                    (button->IsDown = true);
                }
                break;
            }
        }
        if (((!foundTouch) || (!button->IsDown)))
        {
            (button->TouchId = ::System::Nullable<int32_t>{});
        }
    }
    if (((static_cast<::System::Object*>(::ProjectZ::InGame::Controls::VirtualController::_leftStick) != static_cast<::System::Object*>(nullptr)) && !::System::nullable_eq(::ProjectZ::InGame::Controls::VirtualController::_leftStick->TouchId, nullptr)))
    {
        bool foundTouch = false;
        {
            int32_t i = 0;
            for (; (i < touches->get_Count()); (i++))
            {
                ::ProjectZ::PlatformTouch touch = touches->get_Item(i);
                if (((touch).get_Id() != (::ProjectZ::InGame::Controls::VirtualController::_leftStick->TouchId).get_Value()))
                {
                    continue;
                }
                if ((((touch).get_State() == ::ProjectZ::PlatformTouchState::Released) || ((touch).get_State() == ::ProjectZ::PlatformTouchState::Invalid)))
                {
                    break;
                }
                (foundTouch = true);
                (::ProjectZ::InGame::Controls::VirtualController::_leftStick->IsDown = true);
                ::ProjectZ::InGame::Controls::VirtualController::_leftStick->SetTouchPosition((touch).get_Position());
                break;
            }
        }
        if (((!foundTouch) || (!::ProjectZ::InGame::Controls::VirtualController::_leftStick->IsDown)))
        {
            (::ProjectZ::InGame::Controls::VirtualController::_leftStick->TouchId = ::System::Nullable<int32_t>{});
        }
    }
    if (((static_cast<::System::Object*>(::ProjectZ::InGame::Controls::VirtualController::_rightStick) != static_cast<::System::Object*>(nullptr)) && !::System::nullable_eq(::ProjectZ::InGame::Controls::VirtualController::_rightStick->TouchId, nullptr)))
    {
        bool foundTouch = false;
        {
            int32_t i = 0;
            for (; (i < touches->get_Count()); (i++))
            {
                ::ProjectZ::PlatformTouch touch = touches->get_Item(i);
                if (((touch).get_Id() != (::ProjectZ::InGame::Controls::VirtualController::_rightStick->TouchId).get_Value()))
                {
                    continue;
                }
                if ((((touch).get_State() == ::ProjectZ::PlatformTouchState::Released) || ((touch).get_State() == ::ProjectZ::PlatformTouchState::Invalid)))
                {
                    break;
                }
                (foundTouch = true);
                (::ProjectZ::InGame::Controls::VirtualController::_rightStick->IsDown = true);
                ::ProjectZ::InGame::Controls::VirtualController::_rightStick->SetTouchPosition((touch).get_Position());
                break;
            }
        }
        if (((!foundTouch) || (!::ProjectZ::InGame::Controls::VirtualController::_rightStick->IsDown)))
        {
            (::ProjectZ::InGame::Controls::VirtualController::_rightStick->TouchId = ::System::Nullable<int32_t>{});
        }
    }
    {
        int32_t i = 0;
        for (; (i < touches->get_Count()); (i++))
        {
            ::ProjectZ::PlatformTouch touch = touches->get_Item(i);
            if ((((touch).get_State() != ::ProjectZ::PlatformTouchState::Pressed) && ((touch).get_State() != ::ProjectZ::PlatformTouchState::Moved)))
            {
                continue;
            }
            bool alreadyUsed = false;
            if (((static_cast<::System::Object*>(::ProjectZ::InGame::Controls::VirtualController::_controllerButton) != static_cast<::System::Object*>(nullptr)) && ::System::nullable_eq(::ProjectZ::InGame::Controls::VirtualController::_controllerButton->TouchId, ::System::Nullable<int32_t>((int32_t)((touch).get_Id())))))
            {
                (alreadyUsed = true);
            }
            if ((!alreadyUsed))
            {
                for (::ProjectZ::InGame::Controls::VirtualButton* button : ::System::iter(*(::ProjectZ::InGame::Controls::VirtualController::_buttons)))
                {
                    if (::System::nullable_eq(button->TouchId, ::System::Nullable<int32_t>((int32_t)((touch).get_Id()))))
                    {
                        (alreadyUsed = true);
                        break;
                    }
                }
            }
            if ((((!alreadyUsed) && (static_cast<::System::Object*>(::ProjectZ::InGame::Controls::VirtualController::_leftStick) != static_cast<::System::Object*>(nullptr))) && ::System::nullable_eq(::ProjectZ::InGame::Controls::VirtualController::_leftStick->TouchId, ::System::Nullable<int32_t>((int32_t)((touch).get_Id())))))
            {
                (alreadyUsed = true);
            }
            if ((((!alreadyUsed) && (static_cast<::System::Object*>(::ProjectZ::InGame::Controls::VirtualController::_rightStick) != static_cast<::System::Object*>(nullptr))) && ::System::nullable_eq(::ProjectZ::InGame::Controls::VirtualController::_rightStick->TouchId, ::System::Nullable<int32_t>((int32_t)((touch).get_Id())))))
            {
                (alreadyUsed = true);
            }
            if (alreadyUsed)
            {
                continue;
            }
            ::Microsoft::Xna::Framework::Point point = ((touch).get_Position()).ToPoint();
            if ((((static_cast<::System::Object*>(::ProjectZ::InGame::Controls::VirtualController::_controllerButton) != static_cast<::System::Object*>(nullptr)) && ::System::nullable_eq(::ProjectZ::InGame::Controls::VirtualController::_controllerButton->TouchId, nullptr)) && ::ProjectZ::InGame::Controls::VirtualController::_controllerButton->Contains(point)))
            {
                (::ProjectZ::InGame::Controls::VirtualController::_controllerButton->IsDown = true);
                (::ProjectZ::InGame::Controls::VirtualController::_controllerButton->TouchId = ::System::Nullable<int32_t>((int32_t)((touch).get_Id())));
                continue;
            }
            bool claimed = false;
            for (::ProjectZ::InGame::Controls::VirtualButton* button : ::System::iter(*(::ProjectZ::InGame::Controls::VirtualController::_buttons)))
            {
                if (!::System::nullable_eq(button->TouchId, nullptr))
                {
                    continue;
                }
                if (button->Contains(point))
                {
                    (button->IsDown = true);
                    (button->TouchId = ::System::Nullable<int32_t>((int32_t)((touch).get_Id())));
                    (claimed = true);
                    break;
                }
            }
            if (claimed)
            {
                continue;
            }
            if ((((static_cast<::System::Object*>(::ProjectZ::InGame::Controls::VirtualController::_leftStick) != static_cast<::System::Object*>(nullptr)) && ::System::nullable_eq(::ProjectZ::InGame::Controls::VirtualController::_leftStick->TouchId, nullptr)) && ::ProjectZ::InGame::Controls::VirtualController::_leftStick->Contains(point)))
            {
                (::ProjectZ::InGame::Controls::VirtualController::_leftStick->IsDown = true);
                (::ProjectZ::InGame::Controls::VirtualController::_leftStick->TouchId = ::System::Nullable<int32_t>((int32_t)((touch).get_Id())));
                ::ProjectZ::InGame::Controls::VirtualController::_leftStick->SetTouchPosition((touch).get_Position());
                continue;
            }
            if ((((static_cast<::System::Object*>(::ProjectZ::InGame::Controls::VirtualController::_rightStick) != static_cast<::System::Object*>(nullptr)) && ::System::nullable_eq(::ProjectZ::InGame::Controls::VirtualController::_rightStick->TouchId, nullptr)) && ::ProjectZ::InGame::Controls::VirtualController::_rightStick->Contains(point)))
            {
                (::ProjectZ::InGame::Controls::VirtualController::_rightStick->IsDown = true);
                (::ProjectZ::InGame::Controls::VirtualController::_rightStick->TouchId = ::System::Nullable<int32_t>((int32_t)((touch).get_Id())));
                ::ProjectZ::InGame::Controls::VirtualController::_rightStick->SetTouchPosition((touch).get_Position());
            }
        }
    }
    ::ProjectZ::InGame::Controls::VirtualController::UpdateButtonsAlpha();
    if (::ProjectZ::InGame::Controls::VirtualController::ControllerButtonPressed())
    {
        (::ProjectZ::InGame::Things::GameSettings::TouchControls = 0);
        ::ProjectZ::InGame::Interface::InterfacePage* onScreenControlsPage{};
        if (::ProjectZ::Game1::UiPageManager->InsideElement->TryGetValue(::System::TypeOf<::ProjectZ::InGame::Pages::ControlOnScreenPage>(), onScreenControlsPage))
        {
            ::ProjectZ::InGame::Pages::ControlOnScreenPage* onScreenSettingsPage = ::System::cast<::ProjectZ::InGame::Pages::ControlOnScreenPage>(onScreenControlsPage);
            onScreenSettingsPage->SetOnScreenControlsSlider(::ProjectZ::InGame::Things::GameSettings::TouchControls);
        }
    }
}

auto ::ProjectZ::InGame::Controls::VirtualController::ButtonDown(::ProjectZ::InGame::Controls::CButtons button) -> bool {
    {
        int32_t i = 0;
        for (; (i < ::ProjectZ::InGame::Controls::VirtualController::_buttons->get_Count()); (i++))
        {
            if ((((::ProjectZ::InGame::Controls::VirtualController::_buttons->get_Item(i)->Button & button) != static_cast<::ProjectZ::InGame::Controls::CButtons>(0)) && ::ProjectZ::InGame::Controls::VirtualController::_buttons->get_Item(i)->IsDown))
            {
                return true;
            }
        }
    }
    return false;
}

auto ::ProjectZ::InGame::Controls::VirtualController::ButtonPressed(::ProjectZ::InGame::Controls::CButtons button) -> bool {
    {
        int32_t i = 0;
        for (; (i < ::ProjectZ::InGame::Controls::VirtualController::_buttons->get_Count()); (i++))
        {
            if ((((::ProjectZ::InGame::Controls::VirtualController::_buttons->get_Item(i)->Button & button) != static_cast<::ProjectZ::InGame::Controls::CButtons>(0)) && ::ProjectZ::InGame::Controls::VirtualController::_buttons->get_Item(i)->Pressed()))
            {
                return true;
            }
        }
    }
    return false;
}

auto ::ProjectZ::InGame::Controls::VirtualController::ButtonReleased(::ProjectZ::InGame::Controls::CButtons button) -> bool {
    {
        int32_t i = 0;
        for (; (i < ::ProjectZ::InGame::Controls::VirtualController::_buttons->get_Count()); (i++))
        {
            if ((((::ProjectZ::InGame::Controls::VirtualController::_buttons->get_Item(i)->Button & button) != static_cast<::ProjectZ::InGame::Controls::CButtons>(0)) && ::ProjectZ::InGame::Controls::VirtualController::_buttons->get_Item(i)->Released()))
            {
                return true;
            }
        }
    }
    return false;
}

auto ::ProjectZ::InGame::Controls::VirtualController::ControllerButtonDown() -> bool {
    return ((static_cast<::System::Object*>(::ProjectZ::InGame::Controls::VirtualController::_controllerButton) != static_cast<::System::Object*>(nullptr)) && ::ProjectZ::InGame::Controls::VirtualController::_controllerButton->IsDown);
}

auto ::ProjectZ::InGame::Controls::VirtualController::ControllerButtonPressed() -> bool {
    return ((static_cast<::System::Object*>(::ProjectZ::InGame::Controls::VirtualController::_controllerButton) != static_cast<::System::Object*>(nullptr)) && ::ProjectZ::InGame::Controls::VirtualController::_controllerButton->Pressed());
}

auto ::ProjectZ::InGame::Controls::VirtualController::ControllerButtonReleased() -> bool {
    return ((static_cast<::System::Object*>(::ProjectZ::InGame::Controls::VirtualController::_controllerButton) != static_cast<::System::Object*>(nullptr)) && ::ProjectZ::InGame::Controls::VirtualController::_controllerButton->Released());
}

auto ::ProjectZ::InGame::Controls::VirtualController::DPadIsActive() -> bool {
    return (((::ProjectZ::InGame::Controls::VirtualController::ButtonDown(::ProjectZ::InGame::Controls::CButtons::Left) || ::ProjectZ::InGame::Controls::VirtualController::ButtonDown(::ProjectZ::InGame::Controls::CButtons::Up)) || ::ProjectZ::InGame::Controls::VirtualController::ButtonDown(::ProjectZ::InGame::Controls::CButtons::Right)) || ::ProjectZ::InGame::Controls::VirtualController::ButtonDown(::ProjectZ::InGame::Controls::CButtons::Down));
}

auto ::ProjectZ::InGame::Controls::VirtualController::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    if (::ProjectZ::InGame::Controls::VirtualController::get_EditMode())
    {
        ::ProjectZ::InGame::Controls::VirtualController::DrawEditGrid(spriteBatch);
    }
    if ((static_cast<::System::Object*>(::ProjectZ::InGame::Controls::VirtualController::_controllerButton) != static_cast<::System::Object*>(nullptr)))
    {
        float alpha = ::ProjectZ::InGame::Controls::VirtualController::_controllerButton->DisplayAlpha;
        if ((static_cast<::System::Object*>(::ProjectZ::InGame::Controls::VirtualController::_controllerButton->Sprite) != static_cast<::System::Object*>(nullptr)))
        {
            float shadowAlpha = ::ProjectZ::InGame::Controls::VirtualController::_controllerButton->ShadowAlpha;
            ::Microsoft::Xna::Framework::Point shadowOffset = ::ProjectZ::InGame::Controls::VirtualController::GetShadowOffset();
            ::Microsoft::Xna::Framework::Rectangle src = ::ProjectZ::InGame::Controls::VirtualController::_controllerButton->Sprite->ScaledRectangle;
            ::Microsoft::Xna::Framework::Vector2 position = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((::ProjectZ::InGame::Controls::VirtualController::_controllerButton->Bounds).X), static_cast<float>((::ProjectZ::InGame::Controls::VirtualController::_controllerButton->Bounds).Y));
            ::Microsoft::Xna::Framework::Vector2 shadowPosition = ::Microsoft::Xna::Framework::Vector2(static_cast<float>(((::ProjectZ::InGame::Controls::VirtualController::_controllerButton->Bounds).X + (shadowOffset).X)), static_cast<float>(((::ProjectZ::InGame::Controls::VirtualController::_controllerButton->Bounds).Y + (shadowOffset).Y)));
            float scaleX = (static_cast<float>((::ProjectZ::InGame::Controls::VirtualController::_controllerButton->Bounds).Width) / static_cast<float>((src).Width));
            float scaleY = (static_cast<float>((::ProjectZ::InGame::Controls::VirtualController::_controllerButton->Bounds).Height) / static_cast<float>((src).Height));
            ::Microsoft::Xna::Framework::Vector2 scale = ::Microsoft::Xna::Framework::Vector2(scaleX, scaleY);
            spriteBatch->Draw(::ProjectZ::InGame::Controls::VirtualController::_controllerButton->Sprite->Texture, shadowPosition, ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(src)), (::Microsoft::Xna::Framework::Color::get_Black() * shadowAlpha), 0.0f, ::Microsoft::Xna::Framework::Vector2::get_Zero(), scale, static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0), 0.0f);
            spriteBatch->Draw(::ProjectZ::InGame::Controls::VirtualController::_controllerButton->Sprite->Texture, position, ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(src)), (::Microsoft::Xna::Framework::Color::get_White() * alpha), 0.0f, ::Microsoft::Xna::Framework::Vector2::get_Zero(), scale, static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0), 0.0f);
        }
        else
        {
            if (!::System::String::op_Equality(::ProjectZ::InGame::Controls::VirtualController::_controllerButton->SpriteName, __S(561)))
            {
                spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprWhite, ::ProjectZ::InGame::Controls::VirtualController::_controllerButton->Bounds, (::Microsoft::Xna::Framework::Color::get_White() * alpha));
            }
        }
    }
    if (((::ProjectZ::InGame::Things::GameSettings::TouchControls == 0) && (!::ProjectZ::InGame::Controls::VirtualController::get_EditMode())))
    {
        return;
    }
    if ((static_cast<::System::Object*>(::ProjectZ::InGame::Controls::VirtualController::_dPadSprite) != static_cast<::System::Object*>(nullptr)))
    {
        float alpha = ::ProjectZ::InGame::Controls::VirtualController::DPadButtonAlpha;
        float shadowAlpha = ::ProjectZ::InGame::Controls::VirtualController::DPadShadowAlpha;
        ::Microsoft::Xna::Framework::Point shadowOffset = ::ProjectZ::InGame::Controls::VirtualController::GetShadowOffset();
        ::Microsoft::Xna::Framework::Rectangle src = ::ProjectZ::InGame::Controls::VirtualController::_dPadSprite->ScaledRectangle;
        ::Microsoft::Xna::Framework::Vector2 position = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((::ProjectZ::InGame::Controls::VirtualController::_dPadBounds).X), static_cast<float>((::ProjectZ::InGame::Controls::VirtualController::_dPadBounds).Y));
        ::Microsoft::Xna::Framework::Vector2 shadowPosition = ::Microsoft::Xna::Framework::Vector2(static_cast<float>(((::ProjectZ::InGame::Controls::VirtualController::_dPadBounds).X + (shadowOffset).X)), static_cast<float>(((::ProjectZ::InGame::Controls::VirtualController::_dPadBounds).Y + (shadowOffset).Y)));
        float scaleX = (static_cast<float>((::ProjectZ::InGame::Controls::VirtualController::_dPadBounds).Width) / static_cast<float>((src).Width));
        float scaleY = (static_cast<float>((::ProjectZ::InGame::Controls::VirtualController::_dPadBounds).Height) / static_cast<float>((src).Height));
        ::Microsoft::Xna::Framework::Vector2 scale = ::Microsoft::Xna::Framework::Vector2(scaleX, scaleY);
        spriteBatch->Draw(::ProjectZ::InGame::Controls::VirtualController::_dPadSprite->Texture, shadowPosition, ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(src)), (::Microsoft::Xna::Framework::Color::get_Black() * shadowAlpha), 0.0f, ::Microsoft::Xna::Framework::Vector2::get_Zero(), scale, static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0), 0.0f);
        spriteBatch->Draw(::ProjectZ::InGame::Controls::VirtualController::_dPadSprite->Texture, position, ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(src)), (::Microsoft::Xna::Framework::Color::get_White() * alpha), 0.0f, ::Microsoft::Xna::Framework::Vector2::get_Zero(), scale, static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0), 0.0f);
    }
    ::ProjectZ::InGame::Controls::VirtualController::DrawStick(spriteBatch, ::ProjectZ::InGame::Controls::VirtualController::_leftStick);
    ::ProjectZ::InGame::Controls::VirtualController::DrawStick(spriteBatch, ::ProjectZ::InGame::Controls::VirtualController::_rightStick);
    {
        int32_t i = 0;
        for (; (i < ::ProjectZ::InGame::Controls::VirtualController::_buttons->get_Count()); (i++))
        {
            ::ProjectZ::InGame::Controls::VirtualButton* button = ::ProjectZ::InGame::Controls::VirtualController::_buttons->get_Item(i);
            float alpha = button->DisplayAlpha;
            if ((static_cast<::System::Object*>(button->Sprite) != static_cast<::System::Object*>(nullptr)))
            {
                float shadowAlpha = button->ShadowAlpha;
                ::Microsoft::Xna::Framework::Point shadowOffset = ::ProjectZ::InGame::Controls::VirtualController::GetShadowOffset();
                ::Microsoft::Xna::Framework::Rectangle src = button->Sprite->ScaledRectangle;
                ::Microsoft::Xna::Framework::Vector2 position = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((button->Bounds).X), static_cast<float>((button->Bounds).Y));
                ::Microsoft::Xna::Framework::Vector2 shadowPosition = ::Microsoft::Xna::Framework::Vector2(static_cast<float>(((button->Bounds).X + (shadowOffset).X)), static_cast<float>(((button->Bounds).Y + (shadowOffset).Y)));
                float scaleX = (static_cast<float>((button->Bounds).Width) / static_cast<float>((src).Width));
                float scaleY = (static_cast<float>((button->Bounds).Height) / static_cast<float>((src).Height));
                ::Microsoft::Xna::Framework::Vector2 scale = ::Microsoft::Xna::Framework::Vector2(scaleX, scaleY);
                spriteBatch->Draw(button->Sprite->Texture, shadowPosition, ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(src)), (::Microsoft::Xna::Framework::Color::get_Black() * shadowAlpha), 0.0f, ::Microsoft::Xna::Framework::Vector2::get_Zero(), scale, static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0), 0.0f);
                spriteBatch->Draw(button->Sprite->Texture, position, ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(src)), (::Microsoft::Xna::Framework::Color::get_White() * alpha), 0.0f, ::Microsoft::Xna::Framework::Vector2::get_Zero(), scale, static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0), 0.0f);
            }
            else
            {
                if (!::System::String::op_Equality(button->SpriteName, __S(561)))
                {
                    spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprWhite, button->Bounds, (::Microsoft::Xna::Framework::Color::get_White() * alpha));
                }
            }
        }
    }
}

auto ::ProjectZ::InGame::Controls::VirtualController::GetLayoutKey(::ProjectZ::InGame::Controls::CButtons button) -> ::System::String* {
    if ((button == ::ProjectZ::InGame::Controls::CButtons::None))
    {
        return __S(657);
    }
    if (((button & static_cast<::ProjectZ::InGame::Controls::CButtons>(15)) != static_cast<::ProjectZ::InGame::Controls::CButtons>(0)))
    {
        return __S(654);
    }
    return ::System::Obj_ToString(button);
}

auto ::ProjectZ::InGame::Controls::VirtualController::ResetLayout() -> void {
    ::ProjectZ::InGame::Things::GameSettings::TouchLayout->Clear();
    ::ProjectZ::InGame::Controls::VirtualController::ApplyLayout();
}

auto ::ProjectZ::InGame::Controls::VirtualController::ApplyLayout() -> void {
    ::Microsoft::Xna::Framework::Point dPadDelta{};
    ::ProjectZ::InGame::Controls::VirtualController::TryGetLayoutDelta(__S(654), ::ProjectZ::InGame::Controls::VirtualController::_dPadDefaultBounds, dPadDelta);
    (::ProjectZ::InGame::Controls::VirtualController::_dPadBounds = ::ProjectZ::InGame::Controls::VirtualController::_dPadDefaultBounds);
    (::ProjectZ::InGame::Controls::VirtualController::_dPadBounds).Offset(dPadDelta);
    for (::ProjectZ::InGame::Controls::VirtualButton* button : ::System::iter(*(::ProjectZ::InGame::Controls::VirtualController::_buttons)))
    {
        ::ProjectZ::InGame::Controls::VirtualController::ApplyButtonLayout(button, dPadDelta);
    }
    if ((static_cast<::System::Object*>(::ProjectZ::InGame::Controls::VirtualController::_controllerButton) != static_cast<::System::Object*>(nullptr)))
    {
        ::ProjectZ::InGame::Controls::VirtualController::ApplyButtonLayout(::ProjectZ::InGame::Controls::VirtualController::_controllerButton, ::Microsoft::Xna::Framework::Point::get_Zero());
    }
    ::ProjectZ::InGame::Controls::VirtualController::ApplyStickLayout(::ProjectZ::InGame::Controls::VirtualController::_leftStick);
    ::ProjectZ::InGame::Controls::VirtualController::ApplyStickLayout(::ProjectZ::InGame::Controls::VirtualController::_rightStick);
}

auto ::ProjectZ::InGame::Controls::VirtualController::ApplyButtonLayout(::ProjectZ::InGame::Controls::VirtualButton* button, ::Microsoft::Xna::Framework::Point dPadDelta) -> void {
    if (::System::String::op_Equality(button->LayoutKey, __S(654)))
    {
        (button->Bounds = button->DefaultBounds);
        (button->Bounds).Offset(dPadDelta);
    }
    else
    {
        ::Microsoft::Xna::Framework::Point delta{};
        if (::ProjectZ::InGame::Controls::VirtualController::TryGetLayoutDelta(button->LayoutKey, button->LayoutAnchor, delta))
        {
            (button->Bounds = button->LayoutAnchor);
            (button->Bounds).Offset(delta);
        }
        else
        {
            (button->Bounds = button->DefaultBounds);
        }
    }
}

auto ::ProjectZ::InGame::Controls::VirtualController::ApplyStickLayout(::ProjectZ::InGame::Controls::VirtualStick* stick) -> void {
    if ((static_cast<::System::Object*>(stick) == static_cast<::System::Object*>(nullptr)))
    {
        return;
    }
    ::Microsoft::Xna::Framework::Point delta{};
    if (::ProjectZ::InGame::Controls::VirtualController::TryGetLayoutDelta(stick->LayoutKey, ::ProjectZ::InGame::Controls::VirtualController::GetStickRect(stick->AnchorCenter, stick->Radius), delta))
    {
        (stick->Center = (stick->AnchorCenter + (delta).ToVector2()));
    }
    else
    {
        (stick->Center = stick->DefaultCenter);
    }
    (stick->KnobPosition = stick->Center);
}

auto ::ProjectZ::InGame::Controls::VirtualController::GetStickRect(::Microsoft::Xna::Framework::Vector2 center, float stickRadius) -> ::Microsoft::Xna::Framework::Rectangle {
    int32_t radius = static_cast<int32_t>(::System::MathF::Ceiling(stickRadius));
    return ::Microsoft::Xna::Framework::Rectangle((static_cast<int32_t>((center).X) - radius), (static_cast<int32_t>((center).Y) - radius), (radius * 2), (radius * 2));
}

auto ::ProjectZ::InGame::Controls::VirtualController::TryGetLayoutDelta(::System::String* key, ::Microsoft::Xna::Framework::Rectangle anchor, ::Microsoft::Xna::Framework::Point& delta) -> bool {
    (delta = ::Microsoft::Xna::Framework::Point::get_Zero());
    ::Microsoft::Xna::Framework::Vector2 offset{};
    if ((::System::String::op_Equality(key, static_cast<::System::String*>(nullptr)) || (!::ProjectZ::InGame::Things::GameSettings::TouchLayout->TryGetValue(key, offset))))
    {
        return false;
    }
    float scale = ::ProjectZ::InGame::Controls::VirtualController::get_ControlsScale();
    int32_t x = ((anchor).X + static_cast<int32_t>(::System::MathF::Round(((offset).X * scale))));
    int32_t y = ((anchor).Y + static_cast<int32_t>(::System::MathF::Round(((offset).Y * scale))));
    (x = ::System::Math::Clamp(x, 0, ::System::Math::Max(0, (::ProjectZ::InGame::Controls::VirtualController::_screenWidth - (anchor).Width))));
    (y = ::System::Math::Clamp(y, 0, ::System::Math::Max(0, (::ProjectZ::InGame::Controls::VirtualController::_screenHeight - (anchor).Height))));
    (delta = ::Microsoft::Xna::Framework::Point((x - (anchor).X), (y - (anchor).Y)));
    return true;
}

auto ::ProjectZ::InGame::Controls::VirtualController::TryGetLayoutRects(::System::String* key, ::Microsoft::Xna::Framework::Rectangle& anchor, ::Microsoft::Xna::Framework::Rectangle& current) -> bool {
    (anchor = ::Microsoft::Xna::Framework::Rectangle::get_Empty());
    (current = ::Microsoft::Xna::Framework::Rectangle::get_Empty());
    if (::System::String::op_Equality(key, __S(654)))
    {
        (anchor = ::ProjectZ::InGame::Controls::VirtualController::_dPadDefaultBounds);
        (current = ::ProjectZ::InGame::Controls::VirtualController::_dPadBounds);
        return ::ProjectZ::InGame::Controls::VirtualController::_dPadActive;
    }
    if ((::System::String::op_Equality(key, __S(658)) && (static_cast<::System::Object*>(::ProjectZ::InGame::Controls::VirtualController::_leftStick) != static_cast<::System::Object*>(nullptr))))
    {
        (anchor = ::ProjectZ::InGame::Controls::VirtualController::GetStickRect(::ProjectZ::InGame::Controls::VirtualController::_leftStick->AnchorCenter, ::ProjectZ::InGame::Controls::VirtualController::_leftStick->Radius));
        (current = ::ProjectZ::InGame::Controls::VirtualController::GetStickRect(::ProjectZ::InGame::Controls::VirtualController::_leftStick->Center, ::ProjectZ::InGame::Controls::VirtualController::_leftStick->Radius));
        return true;
    }
    if ((::System::String::op_Equality(key, __S(659)) && (static_cast<::System::Object*>(::ProjectZ::InGame::Controls::VirtualController::_rightStick) != static_cast<::System::Object*>(nullptr))))
    {
        (anchor = ::ProjectZ::InGame::Controls::VirtualController::GetStickRect(::ProjectZ::InGame::Controls::VirtualController::_rightStick->AnchorCenter, ::ProjectZ::InGame::Controls::VirtualController::_rightStick->Radius));
        (current = ::ProjectZ::InGame::Controls::VirtualController::GetStickRect(::ProjectZ::InGame::Controls::VirtualController::_rightStick->Center, ::ProjectZ::InGame::Controls::VirtualController::_rightStick->Radius));
        return true;
    }
    if (((static_cast<::System::Object*>(::ProjectZ::InGame::Controls::VirtualController::_controllerButton) != static_cast<::System::Object*>(nullptr)) && ::System::String::op_Equality(::ProjectZ::InGame::Controls::VirtualController::_controllerButton->LayoutKey, key)))
    {
        (anchor = ::ProjectZ::InGame::Controls::VirtualController::_controllerButton->LayoutAnchor);
        (current = ::ProjectZ::InGame::Controls::VirtualController::_controllerButton->Bounds);
        return true;
    }
    for (::ProjectZ::InGame::Controls::VirtualButton* button : ::System::iter(*(::ProjectZ::InGame::Controls::VirtualController::_buttons)))
    {
        if (::System::String::op_Equality(button->LayoutKey, key))
        {
            (anchor = button->LayoutAnchor);
            (current = button->Bounds);
            return true;
        }
    }
    return false;
}

auto ::ProjectZ::InGame::Controls::VirtualController::BeginEditMode() -> void {
    if (::ProjectZ::InGame::Controls::VirtualController::get_EditMode())
    {
        return;
    }
    ::ProjectZ::InGame::Controls::VirtualController::set_EditMode(true);
    (::ProjectZ::InGame::Controls::VirtualController::_editKeepAlive = 3);
    (::ProjectZ::InGame::Controls::VirtualController::_dragTouchId = ::System::Nullable<int32_t>{});
    (::ProjectZ::InGame::Controls::VirtualController::_dragKey = static_cast<::System::String*>(nullptr));
    (::ProjectZ::InGame::Controls::VirtualController::_lastTapKey = static_cast<::System::String*>(nullptr));
    ::ProjectZ::InGame::Controls::VirtualController::Initialize(::ProjectZ::Game1::WindowWidth, ::ProjectZ::Game1::WindowHeight, ::System::Nullable<bool>{});
}

auto ::ProjectZ::InGame::Controls::VirtualController::EndEditMode() -> void {
    if ((!::ProjectZ::InGame::Controls::VirtualController::get_EditMode()))
    {
        return;
    }
    ::ProjectZ::InGame::Controls::VirtualController::set_EditMode(false);
    (::ProjectZ::InGame::Controls::VirtualController::_dragTouchId = ::System::Nullable<int32_t>{});
    (::ProjectZ::InGame::Controls::VirtualController::_dragKey = static_cast<::System::String*>(nullptr));
    (::ProjectZ::InGame::Controls::VirtualController::_lastTapKey = static_cast<::System::String*>(nullptr));
    ::ProjectZ::InGame::Controls::VirtualController::Initialize(::ProjectZ::Game1::WindowWidth, ::ProjectZ::Game1::WindowHeight, ::System::Nullable<bool>{});
    ::ProjectZ::InGame::SaveLoad::SettingsSaveLoad::SaveSettings();
}

auto ::ProjectZ::InGame::Controls::VirtualController::KeepEditModeAlive() -> void {
    (::ProjectZ::InGame::Controls::VirtualController::_editKeepAlive = 3);
}

auto ::ProjectZ::InGame::Controls::VirtualController::UpdateEditMode() -> void {
    if (([&]() { auto __t1 = (--::ProjectZ::InGame::Controls::VirtualController::_editKeepAlive); auto __t2 = 0; return (__t1 < __t2); }()))
    {
        ::ProjectZ::InGame::Controls::VirtualController::EndEditMode();
        return;
    }
    (::ProjectZ::InGame::Controls::VirtualController::_editTime += ::ProjectZ::Game1::DeltaTime);
    for (::ProjectZ::InGame::Controls::VirtualButton* button : ::System::iter(*(::ProjectZ::InGame::Controls::VirtualController::_buttons)))
    {
        (button->TouchId = ::System::Nullable<int32_t>{});
    }
    if ((static_cast<::System::Object*>(::ProjectZ::InGame::Controls::VirtualController::_controllerButton) != static_cast<::System::Object*>(nullptr)))
    {
        (::ProjectZ::InGame::Controls::VirtualController::_controllerButton->TouchId = ::System::Nullable<int32_t>{});
    }
    if ((static_cast<::System::Object*>(::ProjectZ::InGame::Controls::VirtualController::_leftStick) != static_cast<::System::Object*>(nullptr)))
    {
        (::ProjectZ::InGame::Controls::VirtualController::_leftStick->TouchId = ::System::Nullable<int32_t>{});
    }
    if ((static_cast<::System::Object*>(::ProjectZ::InGame::Controls::VirtualController::_rightStick) != static_cast<::System::Object*>(nullptr)))
    {
        (::ProjectZ::InGame::Controls::VirtualController::_rightStick->TouchId = ::System::Nullable<int32_t>{});
    }
    ::System::Collections::Generic::IReadOnlyList<::ProjectZ::PlatformTouch>* touches = ::ProjectZ::Game1::get_PlatformInput()->get_Touches();
    if (!::System::nullable_eq(::ProjectZ::InGame::Controls::VirtualController::_dragTouchId, nullptr))
    {
        bool foundTouch = false;
        {
            int32_t i = 0;
            for (; (i < touches->get_Count()); (i++))
            {
                ::ProjectZ::PlatformTouch touch = touches->get_Item(i);
                if (((touch).get_Id() != (::ProjectZ::InGame::Controls::VirtualController::_dragTouchId).get_Value()))
                {
                    continue;
                }
                if ((((touch).get_State() == ::ProjectZ::PlatformTouchState::Released) || ((touch).get_State() == ::ProjectZ::PlatformTouchState::Invalid)))
                {
                    break;
                }
                (foundTouch = true);
                ::Microsoft::Xna::Framework::Vector2 delta = ((touch).get_Position() - ::ProjectZ::InGame::Controls::VirtualController::_dragStartTouch);
                float threshold = (6.0f * ::ProjectZ::InGame::Controls::VirtualController::get_ControlsScale());
                if (((!::ProjectZ::InGame::Controls::VirtualController::_dragMoved) && ((delta).LengthSquared() >= (threshold * threshold))))
                {
                    (::ProjectZ::InGame::Controls::VirtualController::_dragMoved = true);
                }
                if (::ProjectZ::InGame::Controls::VirtualController::_dragMoved)
                {
                    ::ProjectZ::InGame::Controls::VirtualController::SetDraggedOffset(delta);
                }
                break;
            }
        }
        if ((!foundTouch))
        {
            ::System::String* tappedKey = (::ProjectZ::InGame::Controls::VirtualController::_dragMoved ? static_cast<::System::String*>(nullptr) : ::ProjectZ::InGame::Controls::VirtualController::_dragKey);
            (::ProjectZ::InGame::Controls::VirtualController::_dragTouchId = ::System::Nullable<int32_t>{});
            (::ProjectZ::InGame::Controls::VirtualController::_dragKey = static_cast<::System::String*>(nullptr));
            if (::System::String::op_Equality(tappedKey, __S(657)))
            {
                ::ProjectZ::InGame::Controls::VirtualController::EndEditMode();
                return;
            }
            if (!::System::String::op_Equality(tappedKey, static_cast<::System::String*>(nullptr)))
            {
                if ((::System::String::op_Equality(tappedKey, ::ProjectZ::InGame::Controls::VirtualController::_lastTapKey) && ((::ProjectZ::InGame::Controls::VirtualController::_editTime - ::ProjectZ::InGame::Controls::VirtualController::_lastTapTime) <= 350.0f)))
                {
                    ::ProjectZ::InGame::Things::GameSettings::TouchLayout->Remove(tappedKey);
                    ::ProjectZ::InGame::Controls::VirtualController::ApplyLayout();
                    (::ProjectZ::InGame::Controls::VirtualController::_lastTapKey = static_cast<::System::String*>(nullptr));
                }
                else
                {
                    (::ProjectZ::InGame::Controls::VirtualController::_lastTapKey = tappedKey);
                    (::ProjectZ::InGame::Controls::VirtualController::_lastTapTime = ::ProjectZ::InGame::Controls::VirtualController::_editTime);
                }
            }
        }
    }
    if (::System::nullable_eq(::ProjectZ::InGame::Controls::VirtualController::_dragTouchId, nullptr))
    {
        {
            int32_t i = 0;
            for (; (i < touches->get_Count()); (i++))
            {
                ::ProjectZ::PlatformTouch touch = touches->get_Item(i);
                if (((touch).get_State() != ::ProjectZ::PlatformTouchState::Pressed))
                {
                    continue;
                }
                ::System::String* key = ::ProjectZ::InGame::Controls::VirtualController::HitTestLayoutKey(((touch).get_Position()).ToPoint());
                if (::System::String::op_Equality(key, static_cast<::System::String*>(nullptr)))
                {
                    continue;
                }
                (::ProjectZ::InGame::Controls::VirtualController::_dragTouchId = ::System::Nullable<int32_t>((int32_t)((touch).get_Id())));
                (::ProjectZ::InGame::Controls::VirtualController::_dragKey = key);
                (::ProjectZ::InGame::Controls::VirtualController::_dragStartTouch = (touch).get_Position());
                (::ProjectZ::InGame::Controls::VirtualController::_dragMoved = false);
                ::Microsoft::Xna::Framework::Rectangle anchor{};
                ::Microsoft::Xna::Framework::Rectangle current{};
                (::ProjectZ::InGame::Controls::VirtualController::_dragStartOffset = (::ProjectZ::InGame::Controls::VirtualController::TryGetLayoutRects(key, anchor, current) ? (::Microsoft::Xna::Framework::Vector2(static_cast<float>(((current).X - (anchor).X)), static_cast<float>(((current).Y - (anchor).Y))) / ::ProjectZ::InGame::Controls::VirtualController::get_ControlsScale()) : ::Microsoft::Xna::Framework::Vector2::get_Zero()));
                break;
            }
        }
    }
    ::ProjectZ::InGame::Controls::VirtualController::UpdateEditAlpha();
}

auto ::ProjectZ::InGame::Controls::VirtualController::SetDraggedOffset(::Microsoft::Xna::Framework::Vector2 delta) -> void {
    float scale = ::ProjectZ::InGame::Controls::VirtualController::get_ControlsScale();
    ::Microsoft::Xna::Framework::Vector2 offset = (::ProjectZ::InGame::Controls::VirtualController::_dragStartOffset + (delta / scale));
    ::Microsoft::Xna::Framework::Rectangle anchor{};
    ::Microsoft::Xna::Framework::Rectangle __t1{};
    if ((!::ProjectZ::InGame::Controls::VirtualController::TryGetLayoutRects(::ProjectZ::InGame::Controls::VirtualController::_dragKey, anchor, __t1)))
    {
        ::ProjectZ::InGame::Things::GameSettings::TouchLayout->set_Item(::ProjectZ::InGame::Controls::VirtualController::_dragKey, offset);
        ::ProjectZ::InGame::Controls::VirtualController::ApplyLayout();
        return;
    }
    int32_t grid = ::ProjectZ::InGame::Things::GameSettings::TouchGridSize;
    if ((grid > 1))
    {
        ::Microsoft::Xna::Framework::Vector2 anchorPosition = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((anchor).X), static_cast<float>((anchor).Y));
        ::Microsoft::Xna::Framework::Vector2 position = (anchorPosition + (offset * scale));
        ((position).X = (::System::MathF::Round(((position).X / static_cast<float>(grid))) * static_cast<float>(grid)));
        ((position).Y = (::System::MathF::Round(((position).Y / static_cast<float>(grid))) * static_cast<float>(grid)));
        (offset = ((position - anchorPosition) / scale));
    }
    ::ProjectZ::InGame::Things::GameSettings::TouchLayout->set_Item(::ProjectZ::InGame::Controls::VirtualController::_dragKey, offset);
    ::Microsoft::Xna::Framework::Point clamped{};
    if (::ProjectZ::InGame::Controls::VirtualController::TryGetLayoutDelta(::ProjectZ::InGame::Controls::VirtualController::_dragKey, anchor, clamped))
    {
        ::ProjectZ::InGame::Things::GameSettings::TouchLayout->set_Item(::ProjectZ::InGame::Controls::VirtualController::_dragKey, ((clamped).ToVector2() / scale));
    }
    ::ProjectZ::InGame::Controls::VirtualController::ApplyLayout();
}

auto ::ProjectZ::InGame::Controls::VirtualController::HitTestLayoutKey(::Microsoft::Xna::Framework::Point point) -> ::System::String* {
    if (((static_cast<::System::Object*>(::ProjectZ::InGame::Controls::VirtualController::_controllerButton) != static_cast<::System::Object*>(nullptr)) && ::ProjectZ::InGame::Controls::VirtualController::_controllerButton->Contains(point)))
    {
        return __S(657);
    }
    {
        int32_t i = (::ProjectZ::InGame::Controls::VirtualController::_buttons->get_Count() - 1);
        for (; (i >= 0); (i--))
        {
            ::ProjectZ::InGame::Controls::VirtualButton* button = ::ProjectZ::InGame::Controls::VirtualController::_buttons->get_Item(i);
            if (::System::String::op_Equality(button->LayoutKey, __S(654)))
            {
                continue;
            }
            if (button->Contains(point))
            {
                return button->LayoutKey;
            }
        }
    }
    if (((static_cast<::System::Object*>(::ProjectZ::InGame::Controls::VirtualController::_rightStick) != static_cast<::System::Object*>(nullptr)) && ::ProjectZ::InGame::Controls::VirtualController::_rightStick->Contains(point)))
    {
        return __S(659);
    }
    if (((static_cast<::System::Object*>(::ProjectZ::InGame::Controls::VirtualController::_leftStick) != static_cast<::System::Object*>(nullptr)) && ::ProjectZ::InGame::Controls::VirtualController::_leftStick->Contains(point)))
    {
        return __S(658);
    }
    if ((::ProjectZ::InGame::Controls::VirtualController::_dPadActive && (::ProjectZ::InGame::Controls::VirtualController::_dPadBounds).Contains(point)))
    {
        return __S(654);
    }
    return static_cast<::System::String*>(nullptr);
}

auto ::ProjectZ::InGame::Controls::VirtualController::UpdateEditAlpha() -> void {
    float shadowAlpha = (static_cast<float>(::ProjectZ::InGame::Things::GameSettings::ShadowOpacity) * 0.01f);
    for (::ProjectZ::InGame::Controls::VirtualButton* button : ::System::iter(*(::ProjectZ::InGame::Controls::VirtualController::_buttons)))
    {
        (button->DisplayAlpha = 1.0f);
        (button->ShadowAlpha = shadowAlpha);
    }
    if ((static_cast<::System::Object*>(::ProjectZ::InGame::Controls::VirtualController::_controllerButton) != static_cast<::System::Object*>(nullptr)))
    {
        (::ProjectZ::InGame::Controls::VirtualController::_controllerButton->DisplayAlpha = 1.0f);
        (::ProjectZ::InGame::Controls::VirtualController::_controllerButton->ShadowAlpha = shadowAlpha);
    }
    if ((static_cast<::System::Object*>(::ProjectZ::InGame::Controls::VirtualController::_leftStick) != static_cast<::System::Object*>(nullptr)))
    {
        (::ProjectZ::InGame::Controls::VirtualController::_leftStick->DisplayAlpha = 1.0f);
        (::ProjectZ::InGame::Controls::VirtualController::_leftStick->ShadowAlpha = shadowAlpha);
    }
    if ((static_cast<::System::Object*>(::ProjectZ::InGame::Controls::VirtualController::_rightStick) != static_cast<::System::Object*>(nullptr)))
    {
        (::ProjectZ::InGame::Controls::VirtualController::_rightStick->DisplayAlpha = 1.0f);
        (::ProjectZ::InGame::Controls::VirtualController::_rightStick->ShadowAlpha = shadowAlpha);
    }
    (::ProjectZ::InGame::Controls::VirtualController::DPadButtonAlpha = 1.0f);
    (::ProjectZ::InGame::Controls::VirtualController::DPadShadowAlpha = shadowAlpha);
}

auto ::ProjectZ::InGame::Controls::VirtualController::DrawEditGrid(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    int32_t grid = ::ProjectZ::InGame::Things::GameSettings::TouchGridSize;
    if (((grid < 10) || (static_cast<::System::Object*>(::ProjectZ::InGame::Graphics::Resources::SprWhite) == static_cast<::System::Object*>(nullptr))))
    {
        return;
    }
    ::Microsoft::Xna::Framework::Color color = ::ProjectZ::InGame::Controls::VirtualController::EditGridColor;
    {
        int32_t x = grid;
        for (; (x < ::ProjectZ::InGame::Controls::VirtualController::_screenWidth); (x += grid))
        {
            spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprWhite, ::Microsoft::Xna::Framework::Rectangle(x, 0, 1, ::ProjectZ::InGame::Controls::VirtualController::_screenHeight), color);
        }
    }
    {
        int32_t y = grid;
        for (; (y < ::ProjectZ::InGame::Controls::VirtualController::_screenHeight); (y += grid))
        {
            spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprWhite, ::Microsoft::Xna::Framework::Rectangle(0, y, ::ProjectZ::InGame::Controls::VirtualController::_screenWidth, 1), color);
        }
    }
}

auto ::ProjectZ::InGame::Controls::VirtualController::DrawStick(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch, ::ProjectZ::InGame::Controls::VirtualStick* stick) -> void {
    if ((static_cast<::System::Object*>(stick) == static_cast<::System::Object*>(nullptr)))
    {
        return;
    }
    int32_t baseSize = static_cast<int32_t>((stick->Radius * 2.0f));
    int32_t knobSize = static_cast<int32_t>((stick->Radius * 1.1f));
    ::Microsoft::Xna::Framework::Rectangle baseRect = ::Microsoft::Xna::Framework::Rectangle(static_cast<int32_t>(((stick->Center).X - stick->Radius)), static_cast<int32_t>(((stick->Center).Y - stick->Radius)), baseSize, baseSize);
    ::Microsoft::Xna::Framework::Rectangle knobRect = ::Microsoft::Xna::Framework::Rectangle(static_cast<int32_t>(((stick->KnobPosition).X - (static_cast<float>(knobSize) / 2.0f))), static_cast<int32_t>(((stick->KnobPosition).Y - (static_cast<float>(knobSize) / 2.0f))), knobSize, knobSize);
    float baseAlpha = stick->DisplayAlpha;
    float knobAlpha = stick->DisplayAlpha;
    ::Microsoft::Xna::Framework::Point shadowOffset = ::ProjectZ::InGame::Controls::VirtualController::GetShadowOffset();
    if ((static_cast<::System::Object*>(stick->BaseSprite) != static_cast<::System::Object*>(nullptr)))
    {
        ::Microsoft::Xna::Framework::Rectangle src = stick->BaseSprite->ScaledRectangle;
        float scaleX = (static_cast<float>((baseRect).Width) / static_cast<float>((src).Width));
        float scaleY = (static_cast<float>((baseRect).Height) / static_cast<float>((src).Height));
        ::Microsoft::Xna::Framework::Vector2 scale = ::Microsoft::Xna::Framework::Vector2(scaleX, scaleY);
        ::Microsoft::Xna::Framework::Vector2 basePosition = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((baseRect).X), static_cast<float>((baseRect).Y));
        ::Microsoft::Xna::Framework::Vector2 baseShadowPosition = ::Microsoft::Xna::Framework::Vector2(static_cast<float>(((baseRect).X + (shadowOffset).X)), static_cast<float>(((baseRect).Y + (shadowOffset).Y)));
        spriteBatch->Draw(stick->BaseSprite->Texture, baseShadowPosition, ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(src)), (::Microsoft::Xna::Framework::Color::get_Black() * stick->ShadowAlpha), 0.0f, ::Microsoft::Xna::Framework::Vector2::get_Zero(), scale, static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0), 0.0f);
        spriteBatch->Draw(stick->BaseSprite->Texture, basePosition, ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(src)), (::Microsoft::Xna::Framework::Color::get_White() * baseAlpha), 0.0f, ::Microsoft::Xna::Framework::Vector2::get_Zero(), scale, static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0), 0.0f);
    }
    else
    {
        spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprWhite, baseRect, (::Microsoft::Xna::Framework::Color::get_White() * baseAlpha));
    }
    if ((static_cast<::System::Object*>(stick->HeadSprite) != static_cast<::System::Object*>(nullptr)))
    {
        ::Microsoft::Xna::Framework::Rectangle src = stick->HeadSprite->ScaledRectangle;
        float scaleX = (static_cast<float>((knobRect).Width) / static_cast<float>((src).Width));
        float scaleY = (static_cast<float>((knobRect).Height) / static_cast<float>((src).Height));
        ::Microsoft::Xna::Framework::Vector2 scale = ::Microsoft::Xna::Framework::Vector2(scaleX, scaleY);
        ::Microsoft::Xna::Framework::Vector2 knobPosition = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((knobRect).X), static_cast<float>((knobRect).Y));
        ::Microsoft::Xna::Framework::Vector2 knobShadowPosition = ::Microsoft::Xna::Framework::Vector2(static_cast<float>(((knobRect).X + (shadowOffset).X)), static_cast<float>(((knobRect).Y + (shadowOffset).Y)));
        spriteBatch->Draw(stick->HeadSprite->Texture, knobShadowPosition, ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(src)), (::Microsoft::Xna::Framework::Color::get_Black() * stick->ShadowAlpha), 0.0f, ::Microsoft::Xna::Framework::Vector2::get_Zero(), scale, static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0), 0.0f);
        spriteBatch->Draw(stick->HeadSprite->Texture, knobPosition, ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(src)), (::Microsoft::Xna::Framework::Color::get_White() * knobAlpha), 0.0f, ::Microsoft::Xna::Framework::Vector2::get_Zero(), scale, static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0), 0.0f);
    }
    else
    {
        spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprWhite, knobRect, (::Microsoft::Xna::Framework::Color::get_White() * knobAlpha));
    }
}

auto ::ProjectZ::InGame::Controls::VirtualController::get_ControlsScale() -> float {
    return (static_cast<float>(::ProjectZ::InGame::Things::GameSettings::TouchScaling) * 0.25f);
}

// ---- EnemyGopongaFlowerGiant.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGopongaFlowerGiant::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyGopongaFlowerGiant* {
    this->_blockSound = false;
    this->_dealsDamage = true;
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::GopongaGiant;
    this->_dropIndex = 4;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1178));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGopongaFlowerGiant::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyGopongaFlowerGiant* {
    this->_blockSound = false;
    this->_dealsDamage = true;
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::GopongaGiant;
    this->_dropIndex = 4;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 16)), static_cast<float>((posY + 16)), 0.0f));
    (this->ResetPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 8)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-16, -16, 32, 32));
    (this->CanReset = false);
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)770, __t1, [__t1]() -> void { __t1->Reset(); }); }()));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1179), false));
    (this->_animator->OnAnimationFinished = ([&]() { auto __t2 = this; return ::System::Delegate<void()>::Method((intptr_t)771, __t2, [__t2]() -> void { __t2->AnimationFinished(); }); }()));
    this->_animator->Play_s(__S(96));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition);
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, sprite, ::Microsoft::Xna::Framework::Vector2(-16.0f, -16.0f));
    ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t3 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -14, -12, 28, 28, 8); (__t3->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_i_i(posX, posY))); (__t3->CollisionTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(1048577)); (__t3->IgnoresZ = true); return __t3; }());
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->States->Add(__S(96), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(::System::Delegate<void()>::New({}, [=]() -> void
        {
            return;
        })));
    this->_aiComponent->ChangeState(__S(96), false);
    (this->_damageState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState* { auto __t4 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), body, this->_aiComponent, sprite, this->_lives, this->_dropIndex, true, true, 396); (__t4->HitMultiplierX = 0.0f); (__t4->HitMultiplierY = 0.0f); (__t4->FlameOffset = ::Microsoft::Xna::Framework::Point(0, -8)); (__t4->OnBurn = ([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)772, __t5, [__t5]() -> void { __t5->OnBurn(); }); }())); return __t4; }()));
    (this->_collisionBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, -14.0f, -14.0f, 28.0f, 28.0f, 8.0f));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, -15.0f, -15.0f, 30.0f, 30.0f, 8.0f);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, -15.0f, -15.0f, 30.0f, 30.0f, 8.0f);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    ([&]() { auto __t6 = ::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index; auto __t7 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_collisionComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BoxCollisionComponent>())->__ctor(this->_collisionBox, ::ProjectZ::InGame::Things::Values_CollisionTypes::Enemy))); this->AddComponent(__t6, __t7); }());
    ([&]() { auto __t8 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t9 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* { auto __t11 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableBox, ([&]() { auto __t10 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)773, __t10, [__t10](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t10->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())); (__t11->BoomerangMultiplier = true); return __t11; }()))); this->AddComponent(__t8, __t9); }());
    ([&]() { auto __t12 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t13 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageBox, ::ProjectZ::InGame::Things::HitType::Enemy, 4))); this->AddComponent(__t12, __t13); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t14 = this; return ::System::Delegate<void()>::Method((intptr_t)774, __t14, [__t14]() -> void { __t14->Update(); }); }()))));
    ([&]() { auto __t15 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t16 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_pushComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(body->BodyBox, ([&]() { auto __t17 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)775, __t17, [__t17](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t17->OnPush(__a0, __a1); }); }())))); this->AddComponent(__t15, __t16); }());
    ([&]() { auto __t18 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index; auto __t19 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent* { auto __t20 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(body, sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer); (__t20->WaterOutline = false); return __t20; }())); this->AddComponent(__t18, __t19); }());
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGopongaFlowerGiant::Reset() -> void {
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

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGopongaFlowerGiant::OnBurn() -> void {
    this->_animator->Pause();
    (this->_dealsDamage = false);
    (this->_damageField->IsActive = false);
    (this->_hitComponent->IsActive = false);
    (this->_pushComponent->IsActive = false);
    this->RemoveComponent(::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index);
    (this->_collisionComponent = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::BoxCollisionComponent*>(nullptr));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGopongaFlowerGiant::Update() -> void {
    if (this->_blockSound)
    {
        (this->_soundCooldown += ::ProjectZ::Game1::DeltaTime);
        if ((this->_soundCooldown > 220.0f))
        {
            (this->_soundCooldown = 0.0f);
            (this->_blockSound = false);
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGopongaFlowerGiant::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGopongaFlowerGiant::AnimationFinished() -> void {
    if (::System::String::op_Equality(this->_animator->get_CurrentAnimation()->Id, __S(96)))
    {
        ::Microsoft::Xna::Framework::Vector2 playerDistance = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - this->EntityPosition->get_Position());
        if (((playerDistance).Length() < 128.0f))
        {
            this->_animator->Play_s(__S(235));
            this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Enemies::EnemyFireball>())->__ctor(this->Map, static_cast<int32_t>(this->EntityPosition->get_X()), static_cast<int32_t>(this->EntityPosition->get_Y()), 0.8f, false, 0.0)));
            return;
        }
        this->_animator->Play_s(__S(96));
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGopongaFlowerGiant::ValidateHit(::ProjectZ::InGame::Things::HitType hitType, bool pieceOfPower) -> bool {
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

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGopongaFlowerGiant::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* originObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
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

// ---- EnemyMonkey.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMonkey::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyMonkey* {
    this->_fleeCounter = 1500.0f;
    this->_bombCountdown = 5;
    this->_dropIndex = 2;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1231));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMonkey::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyMonkey* {
    this->_fleeCounter = 1500.0f;
    this->_bombCountdown = 5;
    this->_dropIndex = 2;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 33)), 17.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-16, -38, 32, 38));
    (this->CanReset = true);
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)954, __t1, [__t1]() -> void { __t1->Reset(); }); }()));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1232), false));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -8, -16, 16, 16, 8); (__t2->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_i_i(posX, posY))); (__t2->FieldLocked = false); (__t2->IgnoresZ = true); (__t2->DragAir = 1.0f); (__t2->Gravity = -0.125f); (__t2->CollisionTypes = ::ProjectZ::InGame::Things::Values_CollisionTypes::None); return __t2; }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateIdle = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t3 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t3->Init = ([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)955, __t4, [__t4]() -> void { __t4->InitIdle(); }); }())); return __t3; }());
    stateIdle->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(1233), false);
            return;
        }), 1000, 1500)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateThrowL = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t5 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t5->Init = ([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)956, __t6, [__t6]() -> void { __t6->InitThrow(); }); }())); return __t5; }());
    stateThrowL->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(666, static_cast<::System::Delegate<void(double)>*>(nullptr), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(1234), false);
            return;
        }), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateThrowR = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t7 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t7->Init = ([&]() { auto __t8 = this; return ::System::Delegate<void()>::Method((intptr_t)956, __t8, [__t8]() -> void { __t8->InitThrow(); }); }())); return __t7; }());
    stateThrowR->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(666, static_cast<::System::Delegate<void(double)>*>(nullptr), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(96), false);
            return;
        }), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateFall = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t10 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t9 = this; return ::System::Delegate<void()>::Method((intptr_t)957, __t9, [__t9]() -> void { __t9->UpdateFall(); }); }())); (__t10->Init = ([&]() { auto __t11 = this; return ::System::Delegate<void()>::Method((intptr_t)958, __t11, [__t11]() -> void { __t11->InitFall(); }); }())); return __t10; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateJump = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t13 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t12 = this; return ::System::Delegate<void()>::Method((intptr_t)959, __t12, [__t12]() -> void { __t12->UpdateJump(); }); }())); (__t13->Init = ([&]() { auto __t14 = this; return ::System::Delegate<void()>::Method((intptr_t)960, __t14, [__t14]() -> void { __t14->InitJump(); }); }())); return __t13; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateFlee = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t15 = this; return ::System::Delegate<void()>::Method((intptr_t)961, __t15, [__t15]() -> void { __t15->UpdateFlee(); }); }()));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->States->Add(__S(96), stateIdle);
    this->_aiComponent->States->Add(__S(1233), stateThrowL);
    this->_aiComponent->States->Add(__S(1234), stateThrowR);
    this->_aiComponent->States->Add(__S(1183), stateFall);
    this->_aiComponent->States->Add(__S(1087), stateJump);
    this->_aiComponent->States->Add(__S(1093), stateFlee);
    this->_aiComponent->ChangeState(__S(96), false);
    (this->_damageState = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, this->_aiComponent, this->_sprite, 1, this->_dropIndex, true, false, 396));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hitBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_f_f_f_f_f_f(static_cast<float>((posX - 8)), static_cast<float>(posY), 0.0f, 32.0f, 32.0f, 8.0f);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hitBox, ([&]() { auto __t16 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)962, __t16, [__t16](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t16->OnHit(__a0, __a1, __a2, __a3, __a4); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, this->_sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent>())->__ctor(this->_body, this->_sprite)));
    this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMonkey::Reset() -> void {
    if ((static_cast<::System::Object*>(this->_objBomb) != static_cast<::System::Object*>(nullptr)))
    {
        this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_objBomb));
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMonkey::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if (((hitType & ::ProjectZ::InGame::Things::HitType::BowWow) != static_cast<::ProjectZ::InGame::Things::HitType>(0)))
    {
        return this->_damageState->OnHit(gameObject, direction, hitType, damage, pieceOfPower);
    }
    if (((!this->_fleeing) && ((hitType & ::ProjectZ::InGame::Things::HitType::PegasusBootsPush) != static_cast<::ProjectZ::InGame::Things::HitType>(0))))
    {
        (this->_fleeing = true);
        (this->_body->IgnoresZ = false);
        (this->_body->IsGrounded = false);
        (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3(((direction).X * 0.35f), 0.75f, 1.75f));
        this->_aiComponent->ChangeState(__S(1183), false);
    }
    return ::ProjectZ::InGame::Things::Values_HitCollision::None;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMonkey::InitIdle() -> void {
    this->_animator->Play_s(__S(96));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMonkey::InitThrow() -> void {
    ::Microsoft::Xna::Framework::Vector2 direction = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - this->EntityPosition->get_Position());
    if (((((direction).Y < -32.0f) || (::System::Math::Abs((direction).X) > 64.0f)) || ((direction).Length() > 80.0f)))
    {
        this->_aiComponent->ChangeState(__S(96), false);
        return;
    }
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1040), true, 1.0f, 0.0f, false, 0.0f);
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2(0.0f, 0.0f));
    this->_animator->Play_s(::System::String::Concat(__S(1235), ((this->_throwState == 0) ? __S(1236) : __S(1237))));
    (this->_throwState = ((this->_throwState + 1) % 2));
    ::Microsoft::Xna::Framework::Vector3 throwDirection = ::Microsoft::Xna::Framework::Vector3(((this->_throwState == 0) ? 0.5f : -0.5f), 0.75f, 1.75f);
    (this->_bombCountdown--);
    if ((this->_bombCountdown >= 0))
    {
        this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Enemies::EnemyNut>())->__ctor(this->Map, ::Microsoft::Xna::Framework::Vector3(this->EntityPosition->get_X(), this->EntityPosition->get_Y(), 20.0f), throwDirection)));
    }
    else
    {
        (this->_objBomb = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjBomb>())->__ctor(this->Map, 0.0f, 0.0f, false, true, 1500, 1.75f));
        this->_objBomb->EntityPosition->Set_Vector3(::Microsoft::Xna::Framework::Vector3(this->EntityPosition->get_X(), this->EntityPosition->get_Y(), 20.0f));
        (this->_objBomb->Body->Velocity = throwDirection);
        (this->_objBomb->Body->Gravity = -0.1f);
        (this->_objBomb->Body->DragAir = 1.0f);
        (this->_objBomb->Body->Bounciness = 0.25f);
        this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_objBomb));
        (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow>())->__ctor_Map_GameObject_i_s(this->Map, static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_objBomb), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(924));
        (this->_bombCountdown = ::ProjectZ::Game1::RandomNumber->Next(10, 16));
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMonkey::InitFall() -> void {
    this->_animator->Play_s(__S(1183));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMonkey::UpdateFall() -> void {
    if (this->_body->IsGrounded)
    {
        this->_aiComponent->ChangeState(__S(1087), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMonkey::InitJump() -> void {
    this->_animator->Play_s(__S(96));
    (this->_body->IsGrounded = false);
    (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3(0.0f, 0.0f, 2.0f));
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(355), true, 1.0f, 0.0f, false, 0.0f);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMonkey::UpdateJump() -> void {
    if (this->_body->IsGrounded)
    {
        this->_aiComponent->ChangeState(__S(1093), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMonkey::UpdateFlee() -> void {
    (this->_fleeCounter -= ::ProjectZ::Game1::DeltaTime);
    (this->_sprite->Color = (::Microsoft::Xna::Framework::Color::get_White() * ::System::Math::Clamp((this->_fleeCounter / 125.0f), 0.0f, 1.0f)));
    if ((this->_fleeCounter <= 0.0f))
    {
        this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
        return;
    }
    if (this->_body->IsGrounded)
    {
        ::Microsoft::Xna::Framework::Vector2 direction = (this->EntityPosition->get_Position() - ::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position());
        if ((direction != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
        {
            (direction).Normalize();
        }
        (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3(((direction).X * 1.25f), ((direction).Y * 1.25f), 1.25f));
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(355), true, 1.0f, 0.0f, false, 0.0f);
    }
}

// ---- EnemySpikedBeetle.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemySpikedBeetle::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Enemies::EnemySpikedBeetle* {
    this->_walkSpeed = 0.5f;
    this->_runSpeed = 1.5f;
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::SpikedBeetle;
    this->_dropIndex = 4;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1286));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemySpikedBeetle::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemySpikedBeetle* {
    this->_walkSpeed = 0.5f;
    this->_runSpeed = 1.5f;
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::SpikedBeetle;
    this->_dropIndex = 4;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->ResetPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -16, 16, 16));
    (this->CanReset = true);
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1166, __t1, [__t1]() -> void { __t1->Reset(); }); }()));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1287), false));
    this->_animator->Play_s(__S(232));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition);
    (this->_animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, sprite, ::Microsoft::Xna::Framework::Vector2(-8.0f, -16.0f)));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -6, -10, 12, 9, 8); (__t2->MoveCollision = ([&]() { auto __t3 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)1167, __t3, [__t3](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t3->OnCollision(__a0); }); }())); (__t2->Drag = 0.8f); (__t2->Gravity = -0.1f); (__t2->Bounciness = 0.5f); (__t2->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_i_i(posX, posY))); (__t2->CollisionTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(1048577)); (__t2->AvoidTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(2178)); return __t2; }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateWalking = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)1168, __t4, [__t4]() -> void { __t4->UpdateAttack(); }); }()));
    stateWalking->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)1169, __t5, [__t5]() -> void { __t5->ToWaiting(); }); }()), 750, 1000)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateWaiting = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)1168, __t6, [__t6]() -> void { __t6->UpdateAttack(); }); }()));
    stateWaiting->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(([&]() { auto __t7 = this; return ::System::Delegate<void()>::Method((intptr_t)1170, __t7, [__t7]() -> void { __t7->ToWalking(); }); }()), 750, 1000)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateBack = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateBack->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(5000, ([&]() { auto __t8 = this; return ::System::Delegate<void(double)>::Method((intptr_t)1171, __t8, [__t8](double __a0) -> void { __t8->BackTick(__a0); }); }()), ([&]() { auto __t9 = this; return ::System::Delegate<void()>::Method((intptr_t)1172, __t9, [__t9]() -> void { __t9->BackEnd(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateRushing = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateStunned = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateStunned->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(1000, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t10 = this; return ::System::Delegate<void()>::Method((intptr_t)1170, __t10, [__t10]() -> void { __t10->ToWalking(); }); }()), true)));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->States->Add(__S(1049), stateWalking);
    this->_aiComponent->States->Add(__S(1288), stateRushing);
    this->_aiComponent->States->Add(__S(708), stateWaiting);
    this->_aiComponent->States->Add(__S(698), stateStunned);
    this->_aiComponent->States->Add(__S(1061), stateBack);
    (this->_damageState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState* { auto __t11 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, this->_aiComponent, sprite, this->_lives, this->_dropIndex, true, true, 396); (__t11->OnBurn = ([&]() { auto __t12 = this; return ::System::Delegate<void()>::Method((intptr_t)1173, __t12, [__t12]() -> void { __t12->OnBurn(); }); }())); return __t11; }()));
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiFallState>())->__ctor(this->_aiComponent, this->_body, ([&]() { auto __t13 = this; return ::System::Delegate<void()>::Method((intptr_t)1174, __t13, [__t13]() -> void { __t13->OnAbsorption(); }); }()), static_cast<::System::Delegate<void()>*>(nullptr), 250);
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDeepWaterState>())->__ctor(this->_body);
    this->ToWalking();
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -3.0f, -8.0f, 0.0f, 6.0f, 4.0f, 4.0f, false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -8.0f, -14.0f, 0.0f, 16.0f, 14.0f, 8.0f, false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* pushableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -7.0f, -13.0f, 0.0f, 14.0f, 13.0f, 8.0f, false);
    ([&]() { auto __t14 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t15 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageBox, ::ProjectZ::InGame::Things::HitType::Enemy, 2))); this->AddComponent(__t14, __t15); }());
    ([&]() { auto __t16 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t17 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* { auto __t19 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableBox, ([&]() { auto __t18 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)1175, __t18, [__t18](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t18->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())); (__t19->ArrowMultiplier = true); (__t19->BombMultiplier = true); (__t19->BoomerangMultiplier = true); return __t19; }()))); this->AddComponent(__t16, __t17); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    ([&]() { auto __t20 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t21 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_pushComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(pushableBox, ([&]() { auto __t22 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)1176, __t22, [__t22](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t22->OnPush(__a0, __a1); }); }())))); this->AddComponent(__t20, __t21); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t23 = this; return ::System::Delegate<void()>::Method((intptr_t)1177, __t23, [__t23]() -> void { __t23->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    ([&]() { auto __t24 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index; auto __t25 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent* { auto __t26 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent>())->__ctor(this->_body, sprite); (__t26->ShadowWidth = 10); (__t26->ShadowHeight = 5); return __t26; }())); this->AddComponent(__t24, __t25); }());
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow>())->__ctor_Map_GameObject_i_s(map, static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(924));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemySpikedBeetle::Reset() -> void {
    this->_animator->Continue();
    (this->_damageField->IsActive = true);
    (this->_hitComponent->IsActive = true);
    (this->_pushComponent->IsActive = true);
    (this->_animator->SpeedMultiplier = 1.0f);
    this->ToWalking();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemySpikedBeetle::OnBurn() -> void {
    this->_animator->Pause();
    (this->_damageField->IsActive = false);
    (this->_hitComponent->IsActive = false);
    (this->_pushComponent->IsActive = false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemySpikedBeetle::Update() -> void {
    if ((this->_body->FieldRectangle).Contains_Vector2(::ProjectZ::InGame::Map::MapManager::ObjLink->get_CenterPosition()))
    {
        (this->_playerInsideField = true);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemySpikedBeetle::ToWaiting() -> void {
    this->_animator->Play_s(__S(232));
    (this->_animator->IsPlaying = false);
    this->_aiComponent->ChangeState(__S(708), false);
    (this->_velocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemySpikedBeetle::ToWalking() -> void {
    this->_animator->Play_s(__S(232));
    this->_aiComponent->ChangeState(__S(1049), false);
    int32_t dir = ::ProjectZ::Game1::RandomNumber->Next(0, 4);
    (this->_velocityTarget = (::ProjectZ::InGame::GameObjects::Base::AnimationHelper::DirectionOffset->at(dir) * this->_walkSpeed));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemySpikedBeetle::ToBack() -> void {
    this->_animator->Play_s(__S(1061));
    this->_aiComponent->ChangeState(__S(1061), false);
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_velocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemySpikedBeetle::BackTick(double time_) -> void {
    if ((time_ <= 2000.0))
    {
        ((this->_animationComponent->SpriteOffset).X = (-8.0f + static_cast<float>(::System::Math::Sin((time_ / 25.0)))));
        this->_animationComponent->UpdateSprite();
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemySpikedBeetle::BackEnd() -> void {
    ((this->_animationComponent->SpriteOffset).X = -8.0f);
    this->_animationComponent->UpdateSprite();
    ((this->_body->Velocity).Z = 1.5f);
    this->ToWalking();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemySpikedBeetle::ToRushing(int32_t direction) -> void {
    (this->_body->VelocityTarget = (::ProjectZ::InGame::GameObjects::Base::AnimationHelper::DirectionOffset->at(direction) * this->_runSpeed));
    this->_aiComponent->ChangeState(__S(1288), false);
    this->_animator->Play_s(__S(232));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemySpikedBeetle::UpdateAttack() -> void {
    float oldPercentage = static_cast<float>(::System::Math::Pow(0.8999999761581421, static_cast<double>(::ProjectZ::Game1::TimeMultiplier)));
    (this->_body->VelocityTarget = ((this->_body->VelocityTarget * oldPercentage) + (this->_velocityTarget * (1.0f - oldPercentage))));
    if ((!this->_playerInsideField))
    {
        return;
    }
    ::System::Array<::ProjectZ::Base::RectangleF>* collisionRectangles = ::System::Array<::ProjectZ::Base::RectangleF>::New(4);
    (collisionRectangles->at(0) = ::ProjectZ::Base::RectangleF((this->EntityPosition->get_X() - 128.0f), (this->EntityPosition->get_Y() - 5.0f), 128.0f, 2.0f));
    (collisionRectangles->at(1) = ::ProjectZ::Base::RectangleF(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() - 128.0f), 2.0f, 128.0f));
    (collisionRectangles->at(2) = ::ProjectZ::Base::RectangleF(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() - 5.0f), 128.0f, 2.0f));
    (collisionRectangles->at(3) = ::ProjectZ::Base::RectangleF(this->EntityPosition->get_X(), this->EntityPosition->get_Y(), 2.0f, 128.0f));
    {
        int32_t i = 0;
        for (; (i < collisionRectangles->get_Length()); (i++))
        {
            if ((collisionRectangles->at(i)).Intersects(::ProjectZ::InGame::Map::MapManager::ObjLink->get_BodyRectangle()))
            {
                this->ToRushing(i);
                break;
            }
        }
    }
    (this->_playerInsideField = false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemySpikedBeetle::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if (this->_damageState->IsInDamageState())
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    if ((this->_damageState->CurrentLives <= 0))
    {
        (this->_damageField->IsActive = false);
        (this->_hitComponent->IsActive = false);
        (this->_pushComponent->IsActive = false);
    }
    (this->_body->DragAir = 0.9f);
    if (::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(1061)))
    {
        return this->_damageState->OnHit(gameObject, direction, hitType, damage, pieceOfPower);
    }
    if ((hitType == ::ProjectZ::InGame::Things::HitType::MagicRod))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::SpawnFire;
    }
    if ((hitType == ::ProjectZ::InGame::Things::HitType::ThrownObject))
    {
        (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3(((direction).X * 0.5f), ((direction).Y * 0.5f), 1.0f));
        this->ToBack();
        return ::ProjectZ::InGame::Things::Values_HitCollision::Enemy;
    }
    if (::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(698)))
    {
        this->_damageState->SetDamageState(false);
        (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3(((direction).X * 2.5f), ((direction).Y * 2.5f), 0.0f));
        return ::ProjectZ::InGame::Things::Values_HitCollision::RepellingParticle;
    }
    this->_aiComponent->ChangeState(__S(698), false);
    (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3(((direction).X * 2.5f), ((direction).Y * 2.5f), 0.0f));
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_velocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_animator->IsPlaying = false);
    return ::ProjectZ::InGame::Things::Values_HitCollision::RepellingParticle;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemySpikedBeetle::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    if ((type == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact))
    {
        (this->_body->DragAir = 0.975f);
        if (!::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(1061)))
        {
            (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3(((direction).X * 0.75f), ((direction).Y * 0.75f), 1.5f));
            this->ToBack();
        }
        else
        {
            (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3(((direction).X * 2.5f), ((direction).Y * 2.5f), (this->_body->Velocity).Z));
        }
    }
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemySpikedBeetle::OnCollision(::ProjectZ::InGame::Things::Values_BodyCollision direction) -> void {
    if (::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(698)))
    {
        return;
    }
    if (::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(1288)))
    {
        this->_aiComponent->ChangeState(__S(708), false);
        return;
    }
    if ((((direction & ::ProjectZ::InGame::Things::Values_BodyCollision::Horizontal) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)) && (::System::Math::Sign((this->_body->VelocityTarget).X) == ::System::Math::Sign((this->_velocityTarget).X))))
    {
        ((this->_velocityTarget).X = (-(this->_velocityTarget).X));
    }
    else
    {
        if ((((direction & ::ProjectZ::InGame::Things::Values_BodyCollision::Vertical) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)) && (::System::Math::Sign((this->_body->VelocityTarget).Y) == ::System::Math::Sign((this->_velocityTarget).Y))))
        {
            ((this->_velocityTarget).Y = (-(this->_velocityTarget).Y));
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemySpikedBeetle::OnAbsorption() -> void {
    (this->_animator->SpeedMultiplier = 1.5f);
}

// ---- MBossDesertLanmola.cs
auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossDesertLanmola::__ctor_0() -> ::ProjectZ::InGame::GameObjects::MidBoss::MBossDesertLanmola* {
    this->_bodyParts = ::System::Array<::ProjectZ::InGame::GameObjects::MidBoss::MBossDesertLanmolaBody*>::New(6);
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::DesertLanmola;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(2388));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossDesertLanmola::__ctor_Map_i_i_s_s(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* triggerKey, ::System::String* saveKey) -> ::ProjectZ::InGame::GameObjects::MidBoss::MBossDesertLanmola* {
    this->_bodyParts = ::System::Array<::ProjectZ::InGame::GameObjects::MidBoss::MBossDesertLanmolaBody*>::New(6);
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::DesertLanmola;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->_position = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -16, 16, 16));
    (this->_posX = posX);
    (this->_posY = posY);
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
    (this->_fieldSmall = map->GetField_i_i_i(posX, posY, 16));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateIdle = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateWaiting = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateWaiting->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(500, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1759, __t1, [__t1]() -> void { __t1->ToSpawning(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateSpawning = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateSpawning->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(500, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t2 = this; return ::System::Delegate<void()>::Method((intptr_t)1760, __t2, [__t2]() -> void { __t2->ToJumping(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateJumping = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateJumping->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((this->_jumpCountdown = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(500, ([&]() { auto __t3 = this; return ::System::Delegate<void(double)>::Method((intptr_t)1761, __t3, [__t3](double __a0) -> void { __t3->JumpTick(__a0); }); }()), ([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)1762, __t4, [__t4]() -> void { __t4->JumpEnd(); }); }()), true))));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateDespawning = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateDespawning->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(5500, ([&]() { auto __t5 = this; return ::System::Delegate<void(double)>::Method((intptr_t)1763, __t5, [__t5](double __a0) -> void { __t5->DespawnTick(__a0); }); }()), ([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)1764, __t6, [__t6]() -> void { __t6->DespawnEnd(); }); }()), true)));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((this->_damageTrigger = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(350, ([&]() { auto __t7 = this; return ::System::Delegate<void(double)>::Method((intptr_t)1765, __t7, [__t7](double __a0) -> void { __t7->DamageTick(__a0); }); }()), ([&]() { auto __t8 = this; return ::System::Delegate<void()>::Method((intptr_t)1766, __t8, [__t8]() -> void { __t8->FinishDamage(); }); }()), true))));
    this->_aiComponent->States->Add(__S(96), stateIdle);
    this->_aiComponent->States->Add(__S(708), stateWaiting);
    this->_aiComponent->States->Add(__S(723), stateSpawning);
    this->_aiComponent->States->Add(__S(940), stateJumping);
    this->_aiComponent->States->Add(__S(1027), stateDespawning);
    this->_aiComponent->ChangeState(__S(96), false);
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(2389), false));
    this->_animator->Play_s(__S(2390));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->_position));
    (this->_sprite->IsVisible = false);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2(0.0f, 0.0f))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent>())->__ctor(this->_sprite, ::ProjectZ::InGame::Things::Values::LayerBottom)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t9 = this; return ::System::Delegate<void()>::Method((intptr_t)1767, __t9, [__t9]() -> void { __t9->Update(); }); }()))));
    (this->_head = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::MidBoss::MBossDesertLanmolaHead>())->__ctor(map, this, ::Microsoft::Xna::Framework::Vector2(static_cast<float>(posX), static_cast<float>(posY))));
    map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_head));
    this->_head->Hide();
    {
        int32_t i = 0;
        for (; (i < this->_bodyParts->get_Length()); (i++))
        {
            (this->_bodyParts->at(i) = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::MidBoss::MBossDesertLanmolaBody>())->__ctor(map, ::Microsoft::Xna::Framework::Vector2(static_cast<float>(posX), static_cast<float>(posY)), (i == 5)));
            map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_bodyParts->at(i)));
            this->_bodyParts->at(i)->Hide();
        }
    }
    this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossDesertLanmola::Update() -> void {
    if (this->_isDying)
    {
        return;
    }
    if ((((!this->_defeated) && (!this->_initialized)) && this->get__playerInField()))
    {
        (this->_head = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::MidBoss::MBossDesertLanmolaHead>())->__ctor(this->Map, this, ::Microsoft::Xna::Framework::Vector2(static_cast<float>(this->_posX), static_cast<float>(this->_posY))));
        this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_head));
        this->_head->Hide();
        {
            int32_t i = 0;
            for (; (i < this->_bodyParts->get_Length()); (i++))
            {
                (this->_bodyParts->at(i) = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::MidBoss::MBossDesertLanmolaBody>())->__ctor(this->Map, ::Microsoft::Xna::Framework::Vector2(static_cast<float>(this->_posX), static_cast<float>(this->_posY)), (i == 5)));
                this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_bodyParts->at(i)));
                this->_bodyParts->at(i)->Hide();
            }
        }
        ::ProjectZ::Game1::GameManager->StartDialogPath(__S(2391));
        ::ProjectZ::Game1::AudioManager->SetMusicFadeTransition(79, 2, 350.0f);
        (this->_initialized = true);
        this->_aiComponent->ChangeState(__S(708), false);
    }
    else
    {
        if ((this->_initialized && (!this->get__playerInField())))
        {
            (this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::DesertLanmola);
            (this->_initialized = false);
            (this->_sprite->IsVisible = false);
            this->_aiComponent->ChangeState(__S(96), false);
            this->_animator->Play_s(__S(2390));
            ::ProjectZ::Game1::AudioManager->SetMusicFadeTransition(-1, 2, 350.0f);
            this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_head));
            for (::ProjectZ::InGame::GameObjects::MidBoss::MBossDesertLanmolaBody* item : ::System::iter(*(this->_bodyParts)))
            {
                if (((!::ProjectZ::InGame::Map::Camera::get_ClassicMode()) && item->get_IsVisible()))
                {
                    ::ProjectZ::InGame::GameObjects::Effects::ObjAnimator* anim = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_s_s_b(this->Map, (static_cast<int32_t>(item->EntityPosition->get_X()) - 8), ((static_cast<int32_t>(item->EntityPosition->get_Y()) - static_cast<int32_t>(item->EntityPosition->Z)) - 16), ::ProjectZ::InGame::Things::Values::LayerTop, __S(688), __S(196), true);
                    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(anim));
                    (anim->Animator->SpeedMultiplier = 1.75f);
                }
                this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(item));
            }
            if (::ProjectZ::Game1::AudioManager->IsPlaying(__S(2392)))
            {
                ::ProjectZ::Game1::AudioManager->StopSoundEffect(__S(2392));
            }
            if ((!::ProjectZ::InGame::Map::Camera::get_ClassicMode()))
            {
                if (this->_head->get_IsVisible())
                {
                    ::ProjectZ::InGame::GameObjects::Effects::ObjAnimator* anim = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_s_s_b(this->Map, static_cast<int32_t>(this->_head->EntityPosition->get_X()), (static_cast<int32_t>(this->_head->EntityPosition->get_Y()) - 16), ::ProjectZ::InGame::Things::Values::LayerTop, __S(195), __S(196), true);
                    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(anim));
                    (anim->Animator->SpeedMultiplier = 1.75f);
                }
                ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1080), true, 1.0f, 0.0f, false, 0.0f);
            }
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossDesertLanmola::ToSpawning() -> void {
    this->_aiComponent->ChangeState(__S(723), false);
    int32_t randomX = ::ProjectZ::Game1::RandomNumber->Next(0, 8);
    int32_t randomY = ::ProjectZ::Game1::RandomNumber->Next(0, 6);
    if (((randomX == 0) || (randomX == 7)))
    {
        (randomY = ::System::Math::Clamp(randomY, 1, 6));
    }
    this->_position->Set_Vector2(::Microsoft::Xna::Framework::Vector2(static_cast<float>((((this->_fieldSmall).X + (randomX * 16)) + 8)), static_cast<float>((((this->_fieldSmall).Y + (randomY * 16)) + 16))));
    (this->_sprite->IsVisible = true);
    this->_animator->Play_s(__S(2390));
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossDesertLanmola::ToJumping() -> void {
    (this->_sprite->IsVisible = false);
    ::Microsoft::Xna::Framework::Vector2 direction = (::Microsoft::Xna::Framework::Vector2(static_cast<float>(((this->_fieldSmall).get_Center()).X), static_cast<float>(((this->_fieldSmall).get_Center()).Y)) - this->_position->get_Position());
    (direction).Normalize();
    int32_t randomDistance = ::ProjectZ::Game1::RandomNumber->Next(48, 80);
    (this->_jumpPosition = (this->_position->get_Position() + (direction * static_cast<float>(randomDistance))));
    (this->_jumpStartPosition = this->_position->get_Position());
    (this->_jumpTime = ::ProjectZ::Game1::RandomNumber->Next(1500, 2000));
    (this->_jumpCountdown->StartTime = (this->_jumpTime + 1000));
    (this->_jumpLandSound = false);
    this->_aiComponent->ChangeState(__S(940), false);
    this->_head->Spawn(direction);
    this->_head->EntityPosition->Set_Vector2(this->_jumpStartPosition);
    this->SpawnParticles(::Microsoft::Xna::Framework::Vector2(this->_position->get_X(), this->_position->get_Y()));
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossDesertLanmola::JumpTick(double count) -> void {
    float jumpState = (1.0f - static_cast<float>(((count - 1000.0) / static_cast<double>(this->_jumpTime))));
    ::Microsoft::Xna::Framework::Vector3 headPosition = this->GetPosition(jumpState);
    if (((jumpState > 1.0f) && this->_head->get_IsVisible()))
    {
        this->_head->Hide();
        this->SpawnParticles(::Microsoft::Xna::Framework::Vector2((headPosition).X, (headPosition).Y));
    }
    if (((this->get__playerInField() && (!this->_jumpLandSound)) && (jumpState > 0.5f)))
    {
        (this->_jumpLandSound = true);
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(2392), true, 1.0f, 0.0f, false, 0.0f);
    }
    this->_head->EntityPosition->Set_Vector3(headPosition);
    if ((jumpState > 0.8f))
    {
        this->_head->SetDown();
    }
    {
        int32_t i = 0;
        for (; (i < this->_bodyParts->get_Length()); (i++))
        {
            float state = (1.0f - static_cast<float>(((count - static_cast<double>(((5 - i) * 166))) / static_cast<double>(this->_jumpTime))));
            ::Microsoft::Xna::Framework::Vector3 partPosition = this->GetPosition(state);
            bool spawnParticles = false;
            if ((((0.0f <= state) && (state <= 1.0f)) && (!this->_bodyParts->at(i)->get_IsVisible())))
            {
                (spawnParticles = true);
                this->_bodyParts->at(i)->Show();
            }
            if (((state >= 1.0f) && this->_bodyParts->at(i)->get_IsVisible()))
            {
                (spawnParticles = true);
                this->_bodyParts->at(i)->Hide();
            }
            if (spawnParticles)
            {
                this->SpawnParticles(::Microsoft::Xna::Framework::Vector2((partPosition).X, (partPosition).Y));
            }
            this->_bodyParts->at(i)->EntityPosition->Set_Vector3(partPosition);
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossDesertLanmola::JumpEnd() -> void {
    this->JumpTick(0.0);
    this->_aiComponent->ChangeState(__S(708), false);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossDesertLanmola::GetPosition(float state) -> ::Microsoft::Xna::Framework::Vector3 {
    ::Microsoft::Xna::Framework::Vector2 newPosition = ::Microsoft::Xna::Framework::Vector2::Lerp(this->_jumpStartPosition, this->_jumpPosition, state);
    float x = (state * 9.1365f);
    float newHeight = (((0.75f * ::System::MathF::Sin(x)) + (1.45f * ::System::MathF::Sin((x * 0.36f)))) * 10.0f);
    return ::Microsoft::Xna::Framework::Vector3((newPosition).X, (newPosition).Y, newHeight);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossDesertLanmola::SpawnParticles(::Microsoft::Xna::Framework::Vector2 position) -> void {
    ::ProjectZ::InGame::GameObjects::MidBoss::MBossDesertLanmolaSand* leftSand = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::MidBoss::MBossDesertLanmolaSand>())->__ctor(this->Map, ::Microsoft::Xna::Framework::Vector2(((position).X - 4.0f), (position).Y), false);
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(leftSand));
    ::ProjectZ::InGame::GameObjects::MidBoss::MBossDesertLanmolaSand* rightSand = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::MidBoss::MBossDesertLanmolaSand>())->__ctor(this->Map, ::Microsoft::Xna::Framework::Vector2(((position).X + 4.0f), (position).Y), true);
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(rightSand));
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossDesertLanmola::DamageTick(double time_) -> void {
    ::ProjectZ::InGame::Graphics::SpriteShader* currentEffect = ((::System::fmod_((350.0 - time_), 133.0) < 66.0) ? ::ProjectZ::InGame::Graphics::Resources::DamageSpriteShader0 : static_cast<::ProjectZ::InGame::Graphics::SpriteShader*>(nullptr));
    this->SetEffect(currentEffect);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossDesertLanmola::FinishDamage() -> void {
    this->SetEffect(static_cast<::ProjectZ::InGame::Graphics::SpriteShader*>(nullptr));
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossDesertLanmola::DespawnTick(double time_) -> void {
    ::ProjectZ::InGame::Graphics::SpriteShader* currentEffect = ((::System::fmod_(time_, 133.0) < 66.0) ? ::ProjectZ::InGame::Graphics::Resources::DamageSpriteShader0 : static_cast<::ProjectZ::InGame::Graphics::SpriteShader*>(nullptr));
    this->SetEffect(currentEffect);
    if ((time_ < 3500.0))
    {
        {
            int32_t i = 0;
            for (; (i < this->_bodyParts->get_Length()); (i++))
            {
                if ((((static_cast<::System::Object*>(this->_bodyParts->at(i)) != static_cast<::System::Object*>(nullptr)) && this->_bodyParts->at(i)->get_IsVisible()) && (time_ < static_cast<double>((3500 - ((6 - i) * 500))))))
                {
                    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(685), true, 1.0f, 0.0f, false, 0.0f);
                    ::ProjectZ::InGame::GameObjects::Effects::ObjAnimator* animation = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_s_s_b(this->Map, 0, 0, ::ProjectZ::InGame::Things::Values::LayerTop, __S(688), __S(196), true);
                    animation->EntityPosition->Set_Vector2(::Microsoft::Xna::Framework::Vector2((this->_bodyParts->at(i)->EntityPosition->get_X() - 8.0f), ((this->_bodyParts->at(i)->EntityPosition->get_Y() - 16.0f) - this->_bodyParts->at(i)->EntityPosition->Z)));
                    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(animation));
                    this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(animation));
                    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_bodyParts->at(i)));
                    (this->_bodyParts->at(i) = static_cast<::ProjectZ::InGame::GameObjects::MidBoss::MBossDesertLanmolaBody*>(nullptr));
                }
            }
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossDesertLanmola::DespawnEnd() -> void {
    ::ProjectZ::Game1::AudioManager->SetMusicFadeTransition(-1, 2, 350.0f);
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_head));
    ::ProjectZ::InGame::GameObjects::Effects::ObjAnimator* animation = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_s_s_b(this->Map, 0, 0, ::ProjectZ::InGame::Things::Values::LayerTop, __S(688), __S(196), true);
    animation->EntityPosition->Set_Vector2(::Microsoft::Xna::Framework::Vector2((this->_head->EntityPosition->get_X() - 8.0f), ((this->_head->EntityPosition->get_Y() - 16.0f) - this->_head->EntityPosition->Z)));
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(animation));
    ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_saveKey, __S(73));
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjItem>())->__ctor_Map_i_i_s_s_s_s_b(this->Map, (static_cast<int32_t>(this->_head->EntityPosition->get_X()) - 8), (static_cast<int32_t>(this->_head->EntityPosition->get_Y()) - 16), __S(691), __S(2393), __S(526), static_cast<::System::String*>(nullptr), false)));
    (this->_defeated = true);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossDesertLanmola::SetEffect(::ProjectZ::InGame::Graphics::SpriteShader* effect) -> void {
    (this->_head->get_Sprite()->SpriteShader = effect);
    for (::ProjectZ::InGame::GameObjects::MidBoss::MBossDesertLanmolaBody* part : ::System::iter(*(this->_bodyParts)))
    {
        if ((static_cast<::System::Object*>(part) != static_cast<::System::Object*>(nullptr)))
        {
            (part->get_Sprite()->SpriteShader = effect);
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossDesertLanmola::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* originObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if (((this->_damageTrigger->CurrentTime > 0.0) || ::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(1027))))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    (this->_lives -= damage);
    if ((this->_lives > 0))
    {
        this->_damageTrigger->OnInit();
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(686), true, 1.0f, 0.0f, false, 0.0f);
    }
    else
    {
        this->_head->Death();
        (this->_isDying = true);
        for (::ProjectZ::InGame::GameObjects::MidBoss::MBossDesertLanmolaBody* part : ::System::iter(*(this->_bodyParts)))
        {
            if ((static_cast<::System::Object*>(part) != static_cast<::System::Object*>(nullptr)))
            {
                part->Death();
            }
        }
        this->_aiComponent->ChangeState(__S(1027), false);
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(689), true, 1.0f, 0.0f, false, 0.0f);
    }
    return ::ProjectZ::InGame::Things::Values_HitCollision::Enemy;
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossDesertLanmola::get__playerInField() -> bool {
    return (this->_fieldRectangle).Contains(::ProjectZ::InGame::Map::MapManager::ObjLink->get_CenterPosition());
}

// ---- ObjCock.cs
auto ::ProjectZ::InGame::GameObjects::NPCs::ObjCock::__ctor_0() -> ::ProjectZ::InGame::GameObjects::NPCs::ObjCock* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObjectFollower::__ctor_s(__S(2200));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjCock::__ctor_Map_i_i_s(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* saveKey) -> ::ProjectZ::InGame::GameObjects::NPCs::ObjCock* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObjectFollower::__ctor_Map(map);
    (this->_map = map);
    this->set_IsVisible(false);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -16, 16, 16));
    (this->_saveKey = saveKey);
    if ((!::System::String::op_Equality(this->_saveKey, static_cast<::System::String*>(nullptr)) && ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(this->_saveKey), __S(73))))
    {
        (this->_resurrected = true);
        (this->IsDead = true);
        return this;
    }
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -4, -10, 8, 10, 8); (__t1->Bounciness = 0.0f); (__t1->Gravity = -0.075f); (__t1->Drag = 0.85f); (__t1->IsSlider = true); (__t1->CollisionTypes = ::ProjectZ::InGame::Things::Values_CollisionTypes::None); return __t1; }()));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(2567), false));
    this->_animator->Play_s(__S(1225));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_blinkTime = 990);
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateSkeleton = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateParticle = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t3 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t2 = this; return ::System::Delegate<void()>::Method((intptr_t)2056, __t2, [__t2]() -> void { __t2->UpdateParticle(); }); }())); (__t3->Init = ([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)2057, __t4, [__t4]() -> void { __t4->InitParticle(); }); }())); return __t3; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateBlinking = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateBlinking->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(this->_blinkTime, ([&]() { auto __t5 = this; return ::System::Delegate<void(double)>::Method((intptr_t)2058, __t5, [__t5](double __a0) -> void { __t5->TickBlink(__a0); }); }()), ([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)2059, __t6, [__t6]() -> void { __t6->EndBlink(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* statePreSpawn = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    statePreSpawn->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(1100, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t7 = this; return ::System::Delegate<void()>::Method((intptr_t)2060, __t7, [__t7]() -> void { __t7->ToSpawn(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateSpawn = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateSpawn->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(2500, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t8 = this; return ::System::Delegate<void()>::Method((intptr_t)2061, __t8, [__t8]() -> void { __t8->StartFollowing(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* statePreFollowing = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    statePreFollowing->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(100, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t9 = this; return ::System::Delegate<void()>::Method((intptr_t)2062, __t9, [__t9]() -> void { __t9->EndPreFollowing(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateFollowing = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t11 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t10 = this; return ::System::Delegate<void()>::Method((intptr_t)2063, __t10, [__t10]() -> void { __t10->UpdateFollowing(); }); }())); (__t11->Init = ([&]() { auto __t12 = this; return ::System::Delegate<void()>::Method((intptr_t)2064, __t12, [__t12]() -> void { __t12->InitWalk(); }); }())); return __t11; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateThrown = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t13 = this; return ::System::Delegate<void()>::Method((intptr_t)2065, __t13, [__t13]() -> void { __t13->UpdateThrown(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* statePickedUp = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t14 = this; return ::System::Delegate<void()>::Method((intptr_t)2066, __t14, [__t14]() -> void { __t14->UpdatePickedUp(); }); }()));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->States->Add(__S(2571), stateSkeleton);
    this->_aiComponent->States->Add(__S(1260), stateParticle);
    this->_aiComponent->States->Add(__S(2572), stateBlinking);
    this->_aiComponent->States->Add(__S(756), statePreSpawn);
    this->_aiComponent->States->Add(__S(752), stateSpawn);
    this->_aiComponent->States->Add(__S(2573), statePreFollowing);
    this->_aiComponent->States->Add(__S(2574), stateFollowing);
    this->_aiComponent->States->Add(__S(923), stateThrown);
    this->_aiComponent->States->Add(__S(2537), statePickedUp);
    ([&]() { auto __t15 = ::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent::Index; auto __t16 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_carriableComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent* { auto __t20 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent>())->__ctor((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CRectangle>())->__ctor_CPosition_Rectangle_b(this->EntityPosition, ::Microsoft::Xna::Framework::Rectangle(-6, -14, 12, 14), false), ([&]() { auto __t17 = this; return ::System::Delegate<::Microsoft::Xna::Framework::Vector3()>::Method((intptr_t)2067, __t17, [__t17]() -> ::Microsoft::Xna::Framework::Vector3 { return __t17->CarryInit(); }); }()), ([&]() { auto __t18 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector3)>::Method((intptr_t)2068, __t18, [__t18](::Microsoft::Xna::Framework::Vector3 __a0) -> bool { return __t18->CarryUpdate(__a0); }); }()), ([&]() { auto __t19 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Vector2)>::Method((intptr_t)2069, __t19, [__t19](::Microsoft::Xna::Framework::Vector2 __a0) -> void { __t19->CarryThrow(__a0); }); }())); (__t20->IsInstant = true); (__t20->StartGrabbing = ([&]() { auto __t21 = this; return ::System::Delegate<void()>::Method((intptr_t)2070, __t21, [__t21]() -> void { __t21->StartGrabbing(); }); }())); (__t20->CarryHeight = 14); return __t20; }()))); this->AddComponent(__t15, __t16); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::OcarinaListenerComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::OcarinaListenerComponent>())->__ctor_OcarinaPlayedTemplate(([&]() { auto __t22 = this; return ::System::Delegate<void(int32_t)>::Method((intptr_t)2071, __t22, [__t22](int32_t __a0) -> void { __t22->OnSongPlayed(__a0); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BoxCollisionComponent>())->__ctor((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, -8.0f, -16.0f, 16.0f, 16.0f, 8.0f), ::ProjectZ::InGame::Things::Values_CollisionTypes::Normal)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t23 = this; return ::System::Delegate<void()>::Method((intptr_t)2072, __t23, [__t23]() -> void { __t23->Update(); }); }()))));
    ([&]() { auto __t24 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index; auto __t25 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_drawComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, this->_sprite, ::ProjectZ::InGame::Things::Values::LayerBottom))); this->AddComponent(__t24, __t25); }());
    ([&]() { auto __t26 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index; auto __t27 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_shadowCompnent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent* { auto __t28 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent>())->__ctor(this->_body, this->_sprite); (__t28->IsActive = false); return __t28; }()))); this->AddComponent(__t26, __t27); }());
    if (::System::String::op_Equality(this->_saveKey, static_cast<::System::String*>(nullptr)))
    {
        this->ToActiveState();
        this->_aiComponent->ChangeState(__S(2574), false);
    }
    else
    {
        this->_animator->Play_s(__S(2571));
        this->_aiComponent->ChangeState(__S(2571), false);
    }
    (this->_updateCarry = true);
    (this->_carriableComponent->IsActive = false);
    return this;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjCock::SetPosition(::Microsoft::Xna::Framework::Vector2 position) -> void {
    this->EntityPosition->Set_Vector2(position);
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjCock::StartWorldTeleportRise(float durationMs) -> void {
    (this->_worldTeleportRise = true);
    (this->_worldTeleportRiseTime = 0.0f);
    (this->_worldTeleportRiseDuration = durationMs);
    (this->_body->IgnoresZ = true);
    (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3::get_Zero());
    (this->EntityPosition->Z = 0.0f);
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjCock::HoldForWorldTeleportFall(float delayMs) -> void {
    (this->_worldTeleportFallHold = true);
    (this->_worldTeleportFallDelay = delayMs);
    (this->_body->IgnoresZ = true);
    (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3::get_Zero());
    (this->_direction = 3);
    this->_animator->Play_s(::System::String::Concat(__S(1132), ::System::ToStr(this->_direction)));
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjCock::SetFacingDirection(int32_t direction) -> void {
    (this->_direction = direction);
    this->_animator->Play_s(::System::String::Concat(__S(1132), ::System::ToStr(direction)));
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjCock::SetActive(bool isActive) -> void {
    this->set_IsActive(isActive);
    this->set_IsVisible(isActive);
    (this->_drawComponent->IsActive = isActive);
    (this->_shadowCompnent->IsActive = isActive);
    (this->_carriableComponent->IsActive = isActive);
    if (isActive)
    {
        (::System::cast<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent>(this->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index))->Layer = ::ProjectZ::InGame::Things::Values::LayerPlayer);
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjCock::OnSongPlayed(int32_t songIndex) -> void {
    if (((songIndex == 2) && ::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(2571))))
    {
        this->_aiComponent->ChangeState(__S(1260), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjCock::Update() -> void {
    if ((static_cast<::System::Object*>(this->Map) == static_cast<::System::Object*>(nullptr)))
    {
        return;
    }
    if ((this->Map->IsDungeon && this->_resurrected))
    {
        this->SetActive(false);
    }
    if (((!this->Map->IsDungeon) && this->_resurrected))
    {
        this->SetActive(true);
    }
    if (this->_freezePlayer)
    {
        ::ProjectZ::InGame::Map::MapManager::ObjLink->FreezePlayer();
    }
    if ((static_cast<::System::Object*>(this->Map) != static_cast<::System::Object*>(this->_map)))
    {
        (this->_map = this->Map);
        if ((static_cast<::System::Object*>(this->_spriteShadow) != static_cast<::System::Object*>(nullptr)))
        {
            this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_spriteShadow));
        }
        if ((::System::Linq::Enumerable::ToList<::System::String*>(static_cast<::System::Collections::Generic::IEnumerable<::System::String*>*>(this->_aiComponent->States->get_Keys()))->IndexOf(this->_aiComponent->CurrentStateId) > 5))
        {
            (this->_spriteShadow = ([&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow>())->__ctor_Map_GameObject_i_s(this->Map, static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(924)); (__t1->ForceDraw = true); return __t1; }()));
            this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_spriteShadow));
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjCock::ToActiveState() -> void {
    (::System::cast<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent>(this->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index))->Layer = ::ProjectZ::InGame::Things::Values::LayerPlayer);
    (::System::cast<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent>(this->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index))->IsActive = true);
    this->RemoveComponent(::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index);
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjCock::InitParticle() -> void {
    (::ProjectZ::InGame::Map::MapManager::ObjLink->Direction = 1);
    (this->_freezePlayer = true);
    ::ProjectZ::Game1::AudioManager->SetMusic(84, 2, true);
    (this->_objParticle = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjCockParticle>())->__ctor(this->Map, ::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() - 8.0f))));
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_objParticle));
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjCock::UpdateParticle() -> void {
    if ((!this->_objParticle->IsRunning()))
    {
        this->_aiComponent->ChangeState(__S(2572), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjCock::TickBlink(double time_) -> void {
    (this->_sprite->SpriteShader = ((::System::fmod_((static_cast<double>(this->_blinkTime) - time_), 132.0) < 66.0) ? ::ProjectZ::InGame::Graphics::Resources::DamageSpriteShader0 : static_cast<::ProjectZ::InGame::Graphics::SpriteShader*>(nullptr)));
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjCock::EndBlink() -> void {
    (this->_sprite->SpriteShader = static_cast<::ProjectZ::InGame::Graphics::SpriteShader*>(nullptr));
    this->_aiComponent->ChangeState(__S(756), false);
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjCock::ToSpawn() -> void {
    ::ProjectZ::InGame::GameObjects::Effects::ObjAnimator* objAnimation = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_s_s_b(this->Map, static_cast<int32_t>(this->EntityPosition->get_X()), (static_cast<int32_t>(this->EntityPosition->get_Y()) - 8), ::ProjectZ::InGame::Things::Values::LayerTop, __S(2351), __S(196), true);
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(objAnimation));
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(333), true, 1.0f, 0.0f, false, 0.0f);
    ::ProjectZ::Game1::AudioManager->SetMusic(-1, 2, true);
    this->_animator->Play_s(__S(752));
    this->_aiComponent->ChangeState(__S(752), false);
    (this->_spriteShadow = ([&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow>())->__ctor_Map_GameObject_i_s(this->Map, static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(924)); (__t1->ForceDraw = true); return __t1; }()));
    this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_spriteShadow));
    this->ToActiveState();
    ::ProjectZ::InGame::SaveLoad::AchievementManager::Earn(83, true);
    ::ProjectZ::InGame::Things::GameItemCollected* itemRooster = ([&]() -> ::ProjectZ::InGame::Things::GameItemCollected* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::Things::GameItemCollected>())->__ctor(__S(512)); (__t2->Count = 1); return __t2; }());
    ::ProjectZ::InGame::Map::MapManager::ObjLink->PickUpItem(itemRooster, false, true, true);
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(487), true, 1.0f, 0.0f, false, 0.0f);
    ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_saveKey, __S(73));
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjCock::StartFollowing() -> void {
    this->_aiComponent->ChangeState(__S(2573), false);
    if ((!this->Map->IsDungeon))
    {
        (this->_carriableComponent->IsActive = true);
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjCock::EndPreFollowing() -> void {
    (this->_freezePlayer = false);
    this->_animator->Play_s(__S(1225));
    this->_aiComponent->ChangeState(__S(2574), false);
    (this->_resurrected = true);
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjCock::InitWalk() -> void {
    this->SetThrowState(false);
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjCock::UpdateFollowing() -> void {
    if (this->_worldTeleportRise)
    {
        (this->_worldTeleportRiseTime += ::ProjectZ::Game1::DeltaTime);
        (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
        (this->EntityPosition->Z = (::Microsoft::Xna::Framework::MathHelper::Clamp((this->_worldTeleportRiseTime / this->_worldTeleportRiseDuration), 0.0f, 1.0f) * 128.0f));
        if ((this->_worldTeleportRiseTime >= this->_worldTeleportRiseDuration))
        {
            (this->_worldTeleportRise = false);
        }
        return;
    }
    else
    {
        if (this->_worldTeleportFallHold)
        {
            (this->_worldTeleportFallDelay -= ::ProjectZ::Game1::DeltaTime);
            (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
            if ((this->_worldTeleportFallDelay <= 0.0f))
            {
                (this->_worldTeleportFallHold = false);
                (this->_body->IgnoresZ = false);
            }
            return;
        }
    }
    ::ProjectZ::InGame::GameObjects::ObjLink* Link = ::ProjectZ::InGame::Map::MapManager::ObjLink;
    if ((this->_updateCarry && (!this->Map->IsDungeon)))
    {
        (this->_carriableComponent->IsActive = ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s_s(__S(2575), __S(7)), __S(73)));
        (this->_updateCarry = false);
    }
    ::Microsoft::Xna::Framework::Vector2 playerDirection = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - this->EntityPosition->get_Position());
    float distance = (playerDirection).Length();
    float playerSpeed = (::ProjectZ::InGame::Map::MapManager::ObjLink->LastMoveVector).Length();
    float movementSpeed = ::Microsoft::Xna::Framework::MathHelper::Clamp(((distance - 18.0f) / 4.0f), -2.0f, 2.0f);
    if ((::System::Math::Abs((distance - 18.0f)) > 22.0f))
    {
        (movementSpeed = ::Microsoft::Xna::Framework::MathHelper::Clamp((distance / 22.0f), -2.0f, 2.0f));
    }
    if (this->_slowReturn)
    {
        (movementSpeed = ::Microsoft::Xna::Framework::MathHelper::Clamp(movementSpeed, playerSpeed, 1.0f));
    }
    if (((movementSpeed > 0.0f) && (!this->_isThrown)))
    {
        if ((playerDirection != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
        {
            (playerDirection).Normalize();
        }
        ((this->_body->Velocity).X = ((playerDirection).X * movementSpeed));
        ((this->_body->Velocity).Y = ((playerDirection).Y * movementSpeed));
        (this->_direction = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::GetDirection(playerDirection, 3.926991f));
        this->_animator->Play_s(::System::String::Concat(__S(1132), ::System::ToStr(this->_direction)));
    }
    if (((!this->_isThrown) && ((distance <= 18.0f) || (playerSpeed > 1.0f))))
    {
        (this->_slowReturn = false);
    }
    if (((this->_body->CurrentFieldState & ::ProjectZ::InGame::Map::MapStates_FieldStates::DeepWater) != static_cast<::ProjectZ::InGame::Map::MapStates_FieldStates>(0)))
    {
        (this->_body->IsGrounded = false);
        (this->_body->IgnoresZ = true);
        float targetPosZ = (7.5f + (::System::MathF::Sin((((static_cast<float>(::ProjectZ::Game1::TotalGameTime) / 1000.0f) * 3.1415927f) * 2.0f)) * 1.5f));
        (this->EntityPosition->Z = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::MoveToTarget_f_f_f(this->EntityPosition->Z, targetPosZ, (1.0f * ::ProjectZ::Game1::TimeMultiplier)));
    }
    else
    {
        (this->_body->IgnoresZ = false);
    }
    if (((Link->IsJumpingState() && this->_body->IsGrounded) && ((Link->RailJumpAmount() > 0.45f) || ((!Link->IsRailJumping()) && ((Link->get_Body()->Velocity).Z < 0.0f)))))
    {
        (this->_highJump = true);
    }
    if (((this->_bootCooldown <= 0.0f) && (::ProjectZ::InGame::Map::MapManager::ObjLink->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::BootKnockback)))
    {
        (this->_highJump = true);
        (this->_bootCooldown = 350.0f);
    }
    if ((this->_bootCooldown > 0.0f))
    {
        (this->_bootCooldown -= ::ProjectZ::Game1::DeltaTime);
    }
    if (this->_body->IsGrounded)
    {
        float jumpHeight = ::Microsoft::Xna::Framework::MathHelper::Clamp((distance / 18.0f), 1.0f, 2.0f);
        if (this->_slowReturn)
        {
            (jumpHeight = 1.0f);
        }
        else
        {
            if (((this->_highJump || Link->IsJumpingState()) || Link->IsRailJumping()))
            {
                (jumpHeight = 2.25f);
                (this->_highJump = false);
            }
        }
        ((this->_body->Velocity).Z = jumpHeight);
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjCock::TargetVelocity(::Microsoft::Xna::Framework::Vector2 targetVelocity, float maxSpeed, int32_t direction) -> void {
    ::Microsoft::Xna::Framework::Vector2 target = (this->_body->VelocityTarget + ((targetVelocity * 0.05f) * ::ProjectZ::Game1::TimeMultiplier));
    if (((target).Length() > maxSpeed))
    {
        (target).Normalize();
        (target *= maxSpeed);
    }
    (this->_body->VelocityTarget = target);
    (this->_direction = direction);
    this->_animator->Play_s(::System::String::Concat(__S(1132), ::System::ToStr(this->_direction)));
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjCock::UpdatePickedUp() -> void {
    if ((!::ProjectZ::InGame::Map::MapManager::ObjLink->IsFlying()))
    {
        ::ProjectZ::InGame::Map::MapManager::ObjLink->StartFlying(this);
    }
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1127), false, 1.0f, 0.0f, false, 0.0f);
    float targetPosZ = (36.0f + (::System::MathF::Sin((((static_cast<float>(::ProjectZ::Game1::TotalGameTime) / 450.0f) * 3.1415927f) * 2.0f)) * 1.5f));
    (this->EntityPosition->Z = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::MoveToTarget_f_f_f(this->EntityPosition->Z, targetPosZ, (0.5f * ::ProjectZ::Game1::TimeMultiplier)));
    if ((this->EntityPosition->Z > 14.0f))
    {
        (::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->Z = (this->EntityPosition->Z - 14.0f));
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjCock::UpdateThrown() -> void {
    if (this->_body->IsGrounded)
    {
        this->_aiComponent->ChangeState(__S(2574), false);
        ((this->_body->Velocity).X = 0.0f);
        ((this->_body->Velocity).Y = 0.0f);
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjCock::SetThrowState(bool thrown) -> void {
    (this->_isThrown = thrown);
    (this->_carriableComponent->Thrown = thrown);
    (this->_body->DragAir = (thrown ? 0.975f : 0.85f));
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjCock::StartGrabbing() -> void {
    if (this->_isThrown)
    {
        (::ProjectZ::InGame::Map::MapManager::ObjLink->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle);
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjCock::CarryInit() -> ::Microsoft::Xna::Framework::Vector3 {
    (this->_body->IgnoresZ = true);
    (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3::get_Zero());
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_body->CollisionTypes = ::ProjectZ::InGame::Map::MapManager::ObjLink->get_Body()->CollisionTypes);
    (this->_animator->SpeedMultiplier = 2.0f);
    this->_aiComponent->ChangeState(__S(2537), false);
    this->EntityPosition->AddPositionListener(::System::TypeOf<::ProjectZ::InGame::GameObjects::NPCs::ObjCock>(), ([&]() { auto __t1 = this; return ::System::Delegate<void(::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition*)>::Method((intptr_t)2073, __t1, [__t1](::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition* __a0) -> void { __t1->OnPositionChange(__a0); }); }()));
    return ::Microsoft::Xna::Framework::Vector3(this->EntityPosition->get_X(), this->EntityPosition->get_Y(), this->EntityPosition->Z);
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjCock::CarryUpdate(::Microsoft::Xna::Framework::Vector3 position) -> bool {
    this->EntityPosition->Set_Vector3(::Microsoft::Xna::Framework::Vector3((position).X, (position).Y, (position).Z));
    return true;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjCock::CarryThrow(::Microsoft::Xna::Framework::Vector2 direction) -> void {
    ::Microsoft::Xna::Framework::Vector2 lastVelocity = this->get_FlyVelocity();
    (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3((direction).X, (direction).Y, 0.0f));
    ::ProjectZ::InGame::Map::MapManager::ObjLink->StopFlying(lastVelocity);
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjCock::PauseFlying(bool paused) -> void {
    if (((static_cast<::System::Object*>(this->_body) == static_cast<::System::Object*>(nullptr)) || (paused == this->_flightPaused)))
    {
        return;
    }
    (this->_flightPaused = paused);
    if (paused)
    {
        (this->_pausedVelocity = this->_body->VelocityTarget);
        (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    }
    else
    {
        (this->_body->VelocityTarget = this->_pausedVelocity);
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjCock::StopFlying() -> void {
    (this->_body->IgnoresZ = false);
    (this->_body->IsGrounded = false);
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_body->CollisionTypes = ::ProjectZ::InGame::Things::Values_CollisionTypes::None);
    (this->_slowReturn = true);
    this->SetThrowState(true);
    (this->_animator->SpeedMultiplier = 1.0f);
    this->_aiComponent->ChangeState(__S(923), false);
    this->EntityPosition->RemovePositionListener(::System::TypeOf<::ProjectZ::InGame::GameObjects::NPCs::ObjCock>());
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjCock::OnPositionChange(::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition* newPosition) -> void {
    if (::ProjectZ::InGame::Map::MapManager::ObjLink->IsFlying())
    {
        ::ProjectZ::InGame::Map::MapManager::ObjLink->SetPosition(::Microsoft::Xna::Framework::Vector2(newPosition->get_X(), newPosition->get_Y()));
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjCock::BorrowRooster() -> void {
    this->_animator->Play_s(__S(1225));
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(487), true, 1.0f, 0.0f, false, 0.0f);
    this->_aiComponent->ChangeState(__S(2574), false);
    (this->_carriableComponent->IsActive = true);
    this->RemoveComponent(::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index);
    (::System::cast<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent>(this->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index))->Layer = ::ProjectZ::InGame::Things::Values::LayerPlayer);
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjCock::get_FlyVelocity() -> ::Microsoft::Xna::Framework::Vector2 {
    return (this->_flightPaused ? this->_pausedVelocity : ([&]() -> ::Microsoft::Xna::Framework::Vector2 { auto __t1 = ([&]() -> ::System::Nullable<::Microsoft::Xna::Framework::Vector2> { auto __t2 = this->_body; return __t2 != nullptr ? (::System::Nullable<::Microsoft::Xna::Framework::Vector2>)::System::Nullable<::Microsoft::Xna::Framework::Vector2>(__t2->VelocityTarget) : ::System::Nullable<::Microsoft::Xna::Framework::Vector2>{}; }()); return __t1.HasValue ? (::Microsoft::Xna::Framework::Vector2)__t1.Value : ::Microsoft::Xna::Framework::Vector2::get_Zero(); }()));
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjCock::get_Sprite() -> ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* {
    return this->_sprite;
}

// ---- ObjBubble.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjBubble::__ctor(::ProjectZ::InGame::Map::Map* map, ::Microsoft::Xna::Framework::Vector3 position, ::Microsoft::Xna::Framework::Vector3 velocity) -> ::ProjectZ::InGame::GameObjects::Things::ObjBubble* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f((position).X, (position).Y, (position).Z));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-3, -32, 6, 35));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1443), false));
    this->_animator->Play_s(__S(96));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition);
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, sprite, ::Microsoft::Xna::Framework::Vector2::get_Zero());
    ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -3, -3, 6, 6, 3); (__t1->Velocity = velocity); (__t1->Gravity = 0.0f); (__t1->DragAir = 0.975f); return __t1; }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t2 = this; return ::System::Delegate<void()>::Method((intptr_t)1458, __t2, [__t2]() -> void { __t2->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent>())->__ctor(sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjBubble::Update() -> void {
    if ((!this->_animator->IsPlaying))
    {
        this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    }
}

// ---- ObjButtonTouch.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjButtonTouch::__ctor(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, int32_t buttonWidth, int32_t buttonHeight, ::System::String* strKey, ::System::String* value, bool deleteOnTouch, bool resetKey) -> ::ProjectZ::InGame::GameObjects::Things::ObjButtonTouch* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map_s(map, __S(653));
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(0, 0, buttonWidth, buttonHeight));
    (this->_strKey = strKey);
    (this->_value = (::System::String::IsNullOrEmpty(value) ? __S(7) : value));
    (this->_deleteOnTouch = deleteOnTouch);
    (this->_resetKey = resetKey);
    if (::System::String::IsNullOrEmpty(this->_strKey))
    {
        (this->IsDead = true);
        return this;
    }
    (this->_collisionRectangle = ::Microsoft::Xna::Framework::Rectangle(posX, posY, buttonWidth, buttonHeight));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent>())->__ctor_KeyChangeTemplate(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1472, __t1, [__t1]() -> void { __t1->OnKeyChange(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t2 = this; return ::System::Delegate<void()>::Method((intptr_t)1473, __t2, [__t2]() -> void { __t2->Update(); }); }()))));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjButtonTouch::Init() -> void {
    this->CheckNextMapPosition();
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjButtonTouch::OnKeyChange() -> void {
    ::System::String* keyState = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s_s(this->_strKey, __S(7));
    (this->_currentState = ::System::String::op_Equality(keyState, this->_value));
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjButtonTouch::CheckNextMapPosition() -> void {
    if (((::ProjectZ::InGame::Map::MapManager::ObjLink->NextMapPositionStart).HasValue && (this->_collisionRectangle).Contains((::ProjectZ::InGame::Map::MapManager::ObjLink->NextMapPositionStart).get_Value())))
    {
        this->Activate();
        if (this->_deleteOnTouch)
        {
            (this->IsDead = true);
        }
        this->Map->Objects->TriggerKeyChange();
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjButtonTouch::Update() -> void {
    bool collision = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_BodyRectangle()).Intersects(::ProjectZ::Base::RectangleF::op_Implicit(this->_collisionRectangle));
    if (((!this->_currentState) && collision))
    {
        this->Activate();
    }
    else
    {
        if (((this->_resetKey && this->_currentState) && (!collision)))
        {
            this->Deactivate();
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjButtonTouch::Activate() -> void {
    (this->_currentState = true);
    ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_strKey, this->_value);
    if (this->_deleteOnTouch)
    {
        this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjButtonTouch::Deactivate() -> void {
    (this->_currentState = false);
    ::ProjectZ::Game1::GameManager->SaveManager->RemoveString(this->_strKey);
}

// ---- ObjChain.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjChain::__ctor(::ProjectZ::InGame::Map::Map* map, ::Microsoft::Xna::Framework::Vector2 startPosition) -> ::ProjectZ::InGame::GameObjects::Things::ObjChain* {
    this->_objChains = ::System::Array<::ProjectZ::InGame::GameObjects::Things::ObjSprite*>::New(5);
    this->_chains = ::System::Array<::ProjectZ::InGame::GameObjects::Things::ObjChain_Chain*>::New(6);
    this->_chainLengthInit = 7.5f;
    this->_chainLengthEnd = 4.0f;
    this->chain_alpha = 0.55f;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    ::System::String* modFile = ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::get_PathLAHDMods(), __S(1472));
    ::ProjectZ::InGame::Things::ModFile::Parse(modFile, static_cast<::System::Object*>(this));
    {
        int32_t i = 0;
        for (; (i < 6); (i++))
        {
            (this->_chains->at(i) = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjChain_Chain>())->__ctor(startPosition, startPosition));
        }
    }
    {
        int32_t i = 0;
        for (; (i < 5); (i++))
        {
            (this->_objChains->at(i) = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSprite>())->__ctor_Map_i_i_s_Vector2_i_s(map, static_cast<int32_t>((startPosition).X), static_cast<int32_t>((startPosition).Y), __S(1473), ::Microsoft::Xna::Framework::Vector2::get_Zero(), ::ProjectZ::InGame::Things::Values::LayerPlayer, static_cast<::System::String*>(nullptr)));
            (this->_objChains->at(i)->Sprite->Color = (::Microsoft::Xna::Framework::Color(255, 255, 255) * this->chain_alpha));
            map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_objChains->at(i)));
        }
    }
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjChain::SetVisible(bool visible) -> void {
    for (::ProjectZ::InGame::GameObjects::Things::ObjSprite* chainSegment : ::System::iter(*(this->_objChains)))
    {
        (chainSegment->Sprite->IsVisible = visible);
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjChain::SetChainPosition(::Microsoft::Xna::Framework::Vector2 position) -> void {
    {
        int32_t i = 0;
        for (; (i < this->_chains->get_Length()); (i++))
        {
            (this->_chains->at(i)->StartPosition = position);
            (this->_chains->at(i)->EndPosition = position);
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjChain::UpdateChain(::Microsoft::Xna::Framework::Vector3 startPosition, ::Microsoft::Xna::Framework::Vector3 endPosition) -> void {
    float distance = ((::Microsoft::Xna::Framework::Vector2((startPosition).X, (startPosition).Y) - ::Microsoft::Xna::Framework::Vector2((endPosition).X, (endPosition).Y))).Length();
    if (((distance - this->_chainLengthEnd) > (static_cast<float>((this->_chains->get_Length() - 1)) * this->_chainLengthInit)))
    {
        (this->_chainLength = ((distance - this->_chainLengthEnd) / static_cast<float>((this->_chains->get_Length() - 1))));
    }
    else
    {
        (this->_chainLength = this->_chainLengthInit);
    }
    this->BackwardPass(endPosition);
    this->ForwardPass(startPosition);
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjChain::BackwardPass(::Microsoft::Xna::Framework::Vector3 goalPosition) -> void {
    (this->_chains->at((this->_chains->get_Length() - 1))->EndPosition = ::Microsoft::Xna::Framework::Vector2((goalPosition).X, (goalPosition).Y));
    (this->_chains->at((this->_chains->get_Length() - 1))->Height = (goalPosition).Z);
    {
        int32_t i = (this->_chains->get_Length() - 1);
        for (; (i > 0); (i--))
        {
            ::Microsoft::Xna::Framework::Vector2 direction = (this->_chains->at(i)->StartPosition - this->_chains->at(i)->EndPosition);
            float chainLength = ((i < (this->_chains->get_Length() - 1)) ? this->_chainLength : this->_chainLengthEnd);
            if (((direction).Length() > chainLength))
            {
                (direction).Normalize();
                (direction *= chainLength);
            }
            (this->_chains->at(i)->StartPosition = (this->_chains->at(i)->EndPosition + direction));
            (this->_chains->at((i - 1))->EndPosition = this->_chains->at(i)->StartPosition);
            if ((this->_chains->at(i)->Height > 1.5f))
            {
                (this->_chains->at((i - 1))->Height = (this->_chains->at(i)->Height - 1.5f));
            }
            else
            {
                (this->_chains->at((i - 1))->Height = 0.0f);
            }
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjChain::ForwardPass(::Microsoft::Xna::Framework::Vector3 startPosition) -> void {
    (this->_chains->at(0)->StartPosition = ::Microsoft::Xna::Framework::Vector2((startPosition).X, (startPosition).Y));
    (this->_chains->at(0)->Height = ((startPosition).Z * 0.75f));
    {
        int32_t i = 0;
        for (; (i < this->_chains->get_Length()); (i++))
        {
            ::Microsoft::Xna::Framework::Vector2 direction = (this->_chains->at(i)->EndPosition - this->_chains->at(i)->StartPosition);
            float chainLength = ((i < (this->_chains->get_Length() - 1)) ? this->_chainLength : this->_chainLengthEnd);
            if (((direction).Length() > chainLength))
            {
                (direction).Normalize();
                (direction *= chainLength);
            }
            (this->_chains->at(i)->EndPosition = (this->_chains->at(i)->StartPosition + direction));
            if ((i < this->_objChains->get_Length()))
            {
                this->_objChains->at(i)->EntityPosition->Set_Vector2(::Microsoft::Xna::Framework::Vector2((this->_chains->at(i)->EndPosition).X, ((this->_chains->at(i)->EndPosition).Y + 3.0f)));
                (this->_objChains->at(i)->EntityPosition->Z = this->_chains->at(i)->Height);
            }
            if ((i < (this->_chains->get_Length() - 1)))
            {
                (this->_chains->at((i + 1))->StartPosition = this->_chains->at(i)->EndPosition);
                if ((this->_chains->at(i)->Height > ((static_cast<float>((i + 1)) * 3.0f) + 3.0f)))
                {
                    (this->_chains->at((i + 1))->Height = (this->_chains->at(i)->Height - ((static_cast<float>((i + 1)) * 3.0f) + 3.0f)));
                }
                else
                {
                    (this->_chains->at((i + 1))->Height = 0.0f);
                }
            }
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjChain::GetEndPosition() -> ::Microsoft::Xna::Framework::Vector2 {
    return this->_chains->at((this->_chains->get_Length() - 1))->EndPosition;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjChain_Chain::__ctor(::Microsoft::Xna::Framework::Vector2 startPosition, ::Microsoft::Xna::Framework::Vector2 endPosition) -> ::ProjectZ::InGame::GameObjects::Things::ObjChain_Chain* {
    (this->StartPosition = startPosition);
    (this->EndPosition = endPosition);
    return this;
}

// ---- ObjFinalBackground.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground* {
    this->_clouds = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart>>();
    this->_stars = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_StarAnimation>>();
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1397));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground::__ctor_Map_i_i_s(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* moveStarsKey) -> ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground* {
    this->_clouds = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart>>();
    this->_stars = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_StarAnimation>>();
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->_spawnPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->_moveStarKeys = moveStarsKey);
    (this->_cloudSprite = ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(1397)));
    ::Microsoft::Xna::Framework::Vector4 colorRed0 = ::Microsoft::Xna::Framework::Vector4(0.518f, 0.192f, 0.353f, 1.0f);
    ::Microsoft::Xna::Framework::Vector4 colorRed1 = ::Microsoft::Xna::Framework::Vector4(0.835f, 0.196f, 0.541f, 1.0f);
    ::Microsoft::Xna::Framework::Vector4 colorBlue0 = ::Microsoft::Xna::Framework::Vector4(0.29f, 0.255f, 0.996f, 1.0f);
    ::Microsoft::Xna::Framework::Vector4 colorBlue1 = ::Microsoft::Xna::Framework::Vector4(0.51f, 0.388f, 0.898f, 1.0f);
    ::Microsoft::Xna::Framework::Vector4 colorBlue2 = ::Microsoft::Xna::Framework::Vector4(0.259f, 0.741f, 0.776f, 1.0f);
    ::Microsoft::Xna::Framework::Vector4 colorBlue3 = ::Microsoft::Xna::Framework::Vector4(0.259f, 0.482f, 0.518f, 1.0f);
    ::Microsoft::Xna::Framework::Vector4 colorWhite = ::Microsoft::Xna::Framework::Vector4(0.969f, 0.99f, 0.91f, 1.0f);
    ::Microsoft::Xna::Framework::Vector4 colorGreen = ::Microsoft::Xna::Framework::Vector4(0.188f, 0.769f, 0.353f, 1.0f);
    ::Microsoft::Xna::Framework::Vector4 colorYellow = ::Microsoft::Xna::Framework::Vector4(0.975f, 0.675f, 0.031f, 1.0f);
    ::Microsoft::Xna::Framework::Vector4 colorLila0 = ::Microsoft::Xna::Framework::Vector4(0.518f, 0.388f, 0.906f, 1.0f);
    ::Microsoft::Xna::Framework::Vector4 colorLila1 = ::Microsoft::Xna::Framework::Vector4(0.71f, 0.322f, 0.808f, 1.0f);
    {
        int32_t cloudX = (posX - 80);
        int32_t cloudY = (posY + 56);
        float offset0 = 0.8f;
        this->_clouds->Add(([&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart { auto __t1 = ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart{}; (__t1.position = ::Microsoft::Xna::Framework::Vector2(static_cast<float>(cloudX), static_cast<float>((cloudY + 8)))); (__t1.color0 = colorRed0); (__t1.color1 = colorRed1); (__t1.offset = offset0); return __t1; }()));
        this->_clouds->Add(([&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart { auto __t2 = ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart{}; (__t2.position = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((cloudX + 8)), static_cast<float>(cloudY))); (__t2.color0 = colorRed0); (__t2.color1 = colorRed1); (__t2.offset = offset0); return __t2; }()));
        this->_clouds->Add(([&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart { auto __t3 = ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart{}; (__t3.position = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((cloudX + 16)), static_cast<float>((cloudY + 8)))); (__t3.color0 = colorRed0); (__t3.color1 = colorRed1); (__t3.offset = offset0); return __t3; }()));
    }
    {
        int32_t cloudX = (posX + 80);
        int32_t cloudY = (posY - 32);
        float offset0 = 0.8f;
        this->_clouds->Add(([&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart { auto __t4 = ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart{}; (__t4.position = ::Microsoft::Xna::Framework::Vector2(static_cast<float>(cloudX), static_cast<float>((cloudY + 8)))); (__t4.color0 = colorGreen); (__t4.color1 = colorWhite); (__t4.offset = offset0); return __t4; }()));
        this->_clouds->Add(([&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart { auto __t5 = ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart{}; (__t5.position = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((cloudX + 8)), static_cast<float>(cloudY))); (__t5.color0 = colorGreen); (__t5.color1 = colorWhite); (__t5.offset = offset0); return __t5; }()));
        this->_clouds->Add(([&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart { auto __t6 = ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart{}; (__t6.position = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((cloudX + 16)), static_cast<float>((cloudY + 8)))); (__t6.color0 = colorGreen); (__t6.color1 = colorWhite); (__t6.offset = offset0); return __t6; }()));
    }
    {
        int32_t cloudX = (posX + 88);
        int32_t cloudY = (posY + 40);
        float offset0 = 0.8f;
        this->_clouds->Add(([&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart { auto __t7 = ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart{}; (__t7.position = ::Microsoft::Xna::Framework::Vector2(static_cast<float>(cloudX), static_cast<float>((cloudY + 8)))); (__t7.color0 = colorLila0); (__t7.color1 = colorWhite); (__t7.offset = offset0); return __t7; }()));
        this->_clouds->Add(([&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart { auto __t8 = ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart{}; (__t8.position = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((cloudX + 8)), static_cast<float>(cloudY))); (__t8.color0 = colorLila0); (__t8.color1 = colorWhite); (__t8.offset = offset0); return __t8; }()));
        this->_clouds->Add(([&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart { auto __t9 = ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart{}; (__t9.position = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((cloudX + 16)), static_cast<float>((cloudY + 8)))); (__t9.color0 = colorLila0); (__t9.color1 = colorWhite); (__t9.offset = offset0); return __t9; }()));
        this->_clouds->Add(([&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart { auto __t10 = ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart{}; (__t10.position = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((cloudX + 24)), static_cast<float>(cloudY))); (__t10.color0 = colorLila0); (__t10.color1 = colorWhite); (__t10.offset = offset0); return __t10; }()));
    }
    {
        int32_t cloudX = (posX - 40);
        int32_t cloudY = (posY - 0);
        float offset0 = 0.8f;
        float offset1 = 0.75f;
        this->_clouds->Add(([&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart { auto __t11 = ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart{}; (__t11.position = ::Microsoft::Xna::Framework::Vector2(static_cast<float>(cloudX), static_cast<float>((cloudY + 16)))); (__t11.color0 = colorRed0); (__t11.color1 = colorRed1); (__t11.offset = offset0); return __t11; }()));
        this->_clouds->Add(([&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart { auto __t12 = ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart{}; (__t12.position = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((cloudX + 8)), static_cast<float>((cloudY + 8)))); (__t12.color0 = colorRed0); (__t12.color1 = colorRed1); (__t12.offset = offset0); return __t12; }()));
        this->_clouds->Add(([&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart { auto __t13 = ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart{}; (__t13.position = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((cloudX + 16)), static_cast<float>((cloudY + 16)))); (__t13.color0 = colorRed0); (__t13.color1 = colorRed1); (__t13.offset = offset0); return __t13; }()));
        this->_clouds->Add(([&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart { auto __t14 = ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart{}; (__t14.position = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((cloudX + 16)), static_cast<float>((cloudY + 8)))); (__t14.color0 = colorRed0); (__t14.color1 = colorRed1); (__t14.offset = offset1); return __t14; }()));
        this->_clouds->Add(([&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart { auto __t15 = ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart{}; (__t15.position = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((cloudX + 16)), static_cast<float>(cloudY))); (__t15.color0 = colorRed0); (__t15.color1 = colorRed1); (__t15.offset = offset1); return __t15; }()));
        this->_clouds->Add(([&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart { auto __t16 = ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart{}; (__t16.position = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((cloudX + 24)), static_cast<float>((cloudY + 8)))); (__t16.color0 = colorRed0); (__t16.color1 = colorRed1); (__t16.offset = offset1); return __t16; }()));
        this->_clouds->Add(([&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart { auto __t17 = ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart{}; (__t17.position = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((cloudX + 32)), static_cast<float>(cloudY))); (__t17.color0 = colorRed0); (__t17.color1 = colorRed1); (__t17.offset = offset1); return __t17; }()));
        this->_clouds->Add(([&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart { auto __t18 = ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart{}; (__t18.position = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((cloudX + 40)), static_cast<float>((cloudY + 8)))); (__t18.color0 = colorRed0); (__t18.color1 = colorRed1); (__t18.offset = offset1); return __t18; }()));
    }
    {
        int32_t cloudX = (posX + 32);
        int32_t cloudY = posY;
        int32_t offset0 = 1;
        float offset1 = 0.925f;
        this->_clouds->Add(([&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart { auto __t19 = ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart{}; (__t19.position = ::Microsoft::Xna::Framework::Vector2(static_cast<float>(cloudX), static_cast<float>((cloudY + 16)))); (__t19.color0 = colorGreen); (__t19.color1 = colorWhite); (__t19.offset = static_cast<float>(offset0)); return __t19; }()));
        this->_clouds->Add(([&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart { auto __t20 = ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart{}; (__t20.position = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((cloudX + 8)), static_cast<float>((cloudY + 8)))); (__t20.color0 = colorGreen); (__t20.color1 = colorWhite); (__t20.offset = static_cast<float>(offset0)); return __t20; }()));
        this->_clouds->Add(([&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart { auto __t21 = ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart{}; (__t21.position = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((cloudX + 16)), static_cast<float>((cloudY + 16)))); (__t21.color0 = colorGreen); (__t21.color1 = colorWhite); (__t21.offset = static_cast<float>(offset0)); return __t21; }()));
        this->_clouds->Add(([&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart { auto __t22 = ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart{}; (__t22.position = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((cloudX + 24)), static_cast<float>((cloudY + 8)))); (__t22.color0 = colorBlue2); (__t22.color1 = colorBlue3); (__t22.offset = offset1); return __t22; }()));
        this->_clouds->Add(([&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart { auto __t23 = ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart{}; (__t23.position = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((cloudX + 24)), static_cast<float>((cloudY + 16)))); (__t23.color0 = colorBlue2); (__t23.color1 = colorBlue3); (__t23.offset = offset1); return __t23; }()));
        this->_clouds->Add(([&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart { auto __t24 = ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart{}; (__t24.position = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((cloudX + 32)), static_cast<float>((cloudY + 16)))); (__t24.color0 = colorBlue2); (__t24.color1 = colorBlue3); (__t24.offset = offset1); return __t24; }()));
        this->_clouds->Add(([&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart { auto __t25 = ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart{}; (__t25.position = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((cloudX + 24)), static_cast<float>((cloudY + 24)))); (__t25.color0 = colorBlue2); (__t25.color1 = colorBlue3); (__t25.offset = offset1); return __t25; }()));
        this->_clouds->Add(([&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart { auto __t26 = ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart{}; (__t26.position = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((cloudX + 40)), static_cast<float>((cloudY + 8)))); (__t26.color0 = colorBlue2); (__t26.color1 = colorWhite); (__t26.offset = offset1); return __t26; }()));
        this->_clouds->Add(([&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart { auto __t27 = ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart{}; (__t27.position = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((cloudX + 48)), static_cast<float>((cloudY + 8)))); (__t27.color0 = colorBlue2); (__t27.color1 = colorWhite); (__t27.offset = offset1); return __t27; }()));
        this->_clouds->Add(([&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart { auto __t28 = ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart{}; (__t28.position = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((cloudX + 56)), static_cast<float>((cloudY + 16)))); (__t28.color0 = colorBlue2); (__t28.color1 = colorWhite); (__t28.offset = offset1); return __t28; }()));
        this->_clouds->Add(([&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart { auto __t29 = ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart{}; (__t29.position = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((cloudX + 32)), static_cast<float>(cloudY))); (__t29.color0 = colorBlue2); (__t29.color1 = colorBlue3); (__t29.offset = offset1); return __t29; }()));
    }
    {
        int32_t cloudX = (posX - 32);
        int32_t cloudY = (posY + 32);
        float offset0 = 0.65f;
        float offset1 = 0.7f;
        this->_clouds->Add(([&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart { auto __t30 = ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart{}; (__t30.position = ::Microsoft::Xna::Framework::Vector2(static_cast<float>(cloudX), static_cast<float>((cloudY + 16)))); (__t30.color0 = colorBlue2); (__t30.color1 = colorBlue3); (__t30.offset = offset0); return __t30; }()));
        this->_clouds->Add(([&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart { auto __t31 = ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart{}; (__t31.position = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((cloudX + 8)), static_cast<float>((cloudY + 8)))); (__t31.color0 = colorBlue2); (__t31.color1 = colorBlue3); (__t31.offset = offset0); return __t31; }()));
        this->_clouds->Add(([&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart { auto __t32 = ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart{}; (__t32.position = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((cloudX + 16)), static_cast<float>((cloudY + 16)))); (__t32.color0 = colorBlue2); (__t32.color1 = colorBlue3); (__t32.offset = offset0); return __t32; }()));
        this->_clouds->Add(([&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart { auto __t33 = ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart{}; (__t33.position = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((cloudX + 16)), static_cast<float>(cloudY))); (__t33.color0 = colorBlue2); (__t33.color1 = colorBlue3); (__t33.offset = offset0); return __t33; }()));
        this->_clouds->Add(([&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart { auto __t34 = ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart{}; (__t34.position = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((cloudX + 24)), static_cast<float>((cloudY + 8)))); (__t34.color0 = colorWhite); (__t34.color1 = colorYellow); (__t34.offset = offset1); return __t34; }()));
        this->_clouds->Add(([&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart { auto __t35 = ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart{}; (__t35.position = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((cloudX + 32)), static_cast<float>(cloudY))); (__t35.color0 = colorWhite); (__t35.color1 = colorYellow); (__t35.offset = offset1); return __t35; }()));
        this->_clouds->Add(([&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart { auto __t36 = ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart{}; (__t36.position = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((cloudX + 40)), static_cast<float>((cloudY + 8)))); (__t36.color0 = colorWhite); (__t36.color1 = colorYellow); (__t36.offset = offset1); return __t36; }()));
        this->_clouds->Add(([&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart { auto __t37 = ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart{}; (__t37.position = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((cloudX + 16)), static_cast<float>((cloudY + 32)))); (__t37.color0 = colorGreen); (__t37.color1 = colorWhite); (__t37.offset = offset0); return __t37; }()));
        this->_clouds->Add(([&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart { auto __t38 = ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart{}; (__t38.position = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((cloudX + 24)), static_cast<float>((cloudY + 24)))); (__t38.color0 = colorGreen); (__t38.color1 = colorWhite); (__t38.offset = offset0); return __t38; }()));
        this->_clouds->Add(([&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart { auto __t39 = ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart{}; (__t39.position = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((cloudX + 32)), static_cast<float>((cloudY + 32)))); (__t39.color0 = colorGreen); (__t39.color1 = colorWhite); (__t39.offset = offset0); return __t39; }()));
        this->_clouds->Add(([&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart { auto __t40 = ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart{}; (__t40.position = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((cloudX + 32)), static_cast<float>((cloudY + 16)))); (__t40.color0 = colorGreen); (__t40.color1 = colorWhite); (__t40.offset = offset0); return __t40; }()));
        this->_clouds->Add(([&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart { auto __t41 = ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart{}; (__t41.position = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((cloudX + 40)), static_cast<float>((cloudY + 24)))); (__t41.color0 = colorWhite); (__t41.color1 = colorYellow); (__t41.offset = offset1); return __t41; }()));
        this->_clouds->Add(([&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart { auto __t42 = ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart{}; (__t42.position = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((cloudX + 48)), static_cast<float>((cloudY + 16)))); (__t42.color0 = colorWhite); (__t42.color1 = colorYellow); (__t42.offset = offset1); return __t42; }()));
        this->_clouds->Add(([&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart { auto __t43 = ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart{}; (__t43.position = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((cloudX + 56)), static_cast<float>((cloudY + 24)))); (__t43.color0 = colorWhite); (__t43.color1 = colorYellow); (__t43.offset = offset1); return __t43; }()));
    }
    {
        int32_t cloudX = (posX - 136);
        int32_t cloudY = (posY + 8);
        float offset = 0.9f;
        float offset1 = 0.925f;
        this->_clouds->Add(([&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart { auto __t44 = ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart{}; (__t44.position = ::Microsoft::Xna::Framework::Vector2(static_cast<float>(cloudX), static_cast<float>((cloudY + 16)))); (__t44.color0 = colorBlue2); (__t44.color1 = colorBlue3); (__t44.offset = offset1); return __t44; }()));
        this->_clouds->Add(([&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart { auto __t45 = ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart{}; (__t45.position = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((cloudX + 8)), static_cast<float>((cloudY + 8)))); (__t45.color0 = colorBlue2); (__t45.color1 = colorBlue3); (__t45.offset = offset1); return __t45; }()));
        this->_clouds->Add(([&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart { auto __t46 = ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart{}; (__t46.position = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((cloudX + 16)), static_cast<float>((cloudY + 16)))); (__t46.color0 = colorBlue2); (__t46.color1 = colorBlue3); (__t46.offset = offset1); return __t46; }()));
        this->_clouds->Add(([&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart { auto __t47 = ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart{}; (__t47.position = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((cloudX + 16)), static_cast<float>(cloudY))); (__t47.color0 = colorBlue2); (__t47.color1 = colorBlue3); (__t47.offset = offset1); return __t47; }()));
        this->_clouds->Add(([&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart { auto __t48 = ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart{}; (__t48.position = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((cloudX + 24)), static_cast<float>((cloudY + 8)))); (__t48.color0 = colorWhite); (__t48.color1 = colorLila0); (__t48.offset = offset); return __t48; }()));
        this->_clouds->Add(([&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart { auto __t49 = ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart{}; (__t49.position = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((cloudX + 40)), static_cast<float>((cloudY + 8)))); (__t49.color0 = colorWhite); (__t49.color1 = colorLila0); (__t49.offset = offset); return __t49; }()));
        this->_clouds->Add(([&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart { auto __t50 = ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart{}; (__t50.position = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((cloudX + 32)), static_cast<float>((cloudY + 16)))); (__t50.color0 = colorBlue2); (__t50.color1 = colorWhite); (__t50.offset = offset1); return __t50; }()));
        this->_clouds->Add(([&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart { auto __t51 = ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart{}; (__t51.position = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((cloudX + 40)), static_cast<float>((cloudY + 24)))); (__t51.color0 = colorBlue2); (__t51.color1 = colorWhite); (__t51.offset = offset1); return __t51; }()));
        this->_clouds->Add(([&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart { auto __t52 = ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart{}; (__t52.position = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((cloudX + 48)), static_cast<float>((cloudY + 16)))); (__t52.color0 = colorBlue2); (__t52.color1 = colorWhite); (__t52.offset = offset1); return __t52; }()));
        this->_clouds->Add(([&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart { auto __t53 = ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart{}; (__t53.position = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((cloudX + 56)), static_cast<float>((cloudY + 24)))); (__t53.color0 = colorBlue2); (__t53.color1 = colorWhite); (__t53.offset = offset1); return __t53; }()));
        this->_clouds->Add(([&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart { auto __t54 = ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart{}; (__t54.position = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((cloudX + 24)), static_cast<float>((cloudY + 24)))); (__t54.color0 = colorWhite); (__t54.color1 = colorLila1); (__t54.offset = offset); return __t54; }()));
        this->_clouds->Add(([&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart { auto __t55 = ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart{}; (__t55.position = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((cloudX + 32)), static_cast<float>((cloudY + 32)))); (__t55.color0 = colorWhite); (__t55.color1 = colorLila1); (__t55.offset = offset); return __t55; }()));
    }
    {
        int32_t cloudX = (posX + 16);
        int32_t cloudY = (posY - 24);
        float offset0 = 0.85f;
        float offset1 = 0.825f;
        float offset2 = 0.8f;
        this->_clouds->Add(([&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart { auto __t56 = ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart{}; (__t56.position = ::Microsoft::Xna::Framework::Vector2(static_cast<float>(cloudX), static_cast<float>(cloudY))); (__t56.color0 = colorRed0); (__t56.color1 = colorRed1); (__t56.offset = offset2); return __t56; }()));
        this->_clouds->Add(([&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart { auto __t57 = ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart{}; (__t57.position = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((cloudX + 16)), static_cast<float>(cloudY))); (__t57.color0 = colorGreen); (__t57.color1 = colorWhite); (__t57.offset = offset0); return __t57; }()));
        this->_clouds->Add(([&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart { auto __t58 = ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart{}; (__t58.position = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((cloudX + 16)), static_cast<float>((cloudY - 16)))); (__t58.color0 = colorBlue0); (__t58.color1 = colorBlue1); (__t58.offset = offset0); return __t58; }()));
        this->_clouds->Add(([&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart { auto __t59 = ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart{}; (__t59.position = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((cloudX + 24)), static_cast<float>((cloudY - 8)))); (__t59.color0 = colorGreen); (__t59.color1 = colorWhite); (__t59.offset = offset0); return __t59; }()));
        this->_clouds->Add(([&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart { auto __t60 = ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart{}; (__t60.position = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((cloudX + 8)), static_cast<float>((cloudY - 8)))); (__t60.color0 = colorRed0); (__t60.color1 = colorRed1); (__t60.offset = offset2); return __t60; }()));
        this->_clouds->Add(([&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart { auto __t61 = ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart{}; (__t61.position = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((cloudX + 32)), static_cast<float>(cloudY))); (__t61.color0 = colorBlue2); (__t61.color1 = colorBlue3); (__t61.offset = offset1); return __t61; }()));
        this->_clouds->Add(([&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart { auto __t62 = ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart{}; (__t62.position = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((cloudX + 32)), static_cast<float>((cloudY - 16)))); (__t62.color0 = colorBlue2); (__t62.color1 = colorBlue3); (__t62.offset = offset1); return __t62; }()));
        this->_clouds->Add(([&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart { auto __t63 = ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart{}; (__t63.position = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((cloudX + 40)), static_cast<float>((cloudY - 8)))); (__t63.color0 = colorBlue2); (__t63.color1 = colorBlue3); (__t63.offset = offset1); return __t63; }()));
        this->_clouds->Add(([&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart { auto __t64 = ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart{}; (__t64.position = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((cloudX + 48)), static_cast<float>((cloudY - 16)))); (__t64.color0 = colorBlue2); (__t64.color1 = colorBlue3); (__t64.offset = offset1); return __t64; }()));
    }
    {
        int32_t cloudX = (posX - 88);
        int32_t cloudY = (posY - 24);
        float offset0 = 0.85f;
        float offset1 = 0.8f;
        this->_clouds->Add(([&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart { auto __t65 = ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart{}; (__t65.position = ::Microsoft::Xna::Framework::Vector2(static_cast<float>(cloudX), static_cast<float>(cloudY))); (__t65.color0 = colorBlue0); (__t65.color1 = colorBlue1); (__t65.offset = offset0); return __t65; }()));
        this->_clouds->Add(([&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart { auto __t66 = ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart{}; (__t66.position = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((cloudX + 8)), static_cast<float>((cloudY - 8)))); (__t66.color0 = colorBlue0); (__t66.color1 = colorBlue1); (__t66.offset = offset0); return __t66; }()));
        this->_clouds->Add(([&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart { auto __t67 = ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart{}; (__t67.position = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((cloudX + 8)), static_cast<float>((cloudY + 24)))); (__t67.color0 = colorBlue0); (__t67.color1 = colorBlue1); (__t67.offset = offset0); return __t67; }()));
        this->_clouds->Add(([&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart { auto __t68 = ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart{}; (__t68.position = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((cloudX + 32)), static_cast<float>(cloudY))); (__t68.color0 = colorRed0); (__t68.color1 = colorRed1); (__t68.offset = offset1); return __t68; }()));
        this->_clouds->Add(([&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart { auto __t69 = ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart{}; (__t69.position = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((cloudX + 16)), static_cast<float>((cloudY + 16)))); (__t69.color0 = colorBlue0); (__t69.color1 = colorBlue1); (__t69.offset = offset0); return __t69; }()));
        this->_clouds->Add(([&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart { auto __t70 = ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart{}; (__t70.position = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((cloudX + 24)), static_cast<float>((cloudY - 8)))); (__t70.color0 = colorRed0); (__t70.color1 = colorRed1); (__t70.offset = offset1); return __t70; }()));
        this->_clouds->Add(([&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart { auto __t71 = ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart{}; (__t71.position = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((cloudX + 40)), static_cast<float>(cloudY))); (__t71.color0 = colorYellow); (__t71.color1 = colorWhite); (__t71.offset = offset0); return __t71; }()));
        this->_clouds->Add(([&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart { auto __t72 = ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart{}; (__t72.position = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((cloudX + 24)), static_cast<float>((cloudY + 8)))); (__t72.color0 = colorRed0); (__t72.color1 = colorRed1); (__t72.offset = offset1); return __t72; }()));
        this->_clouds->Add(([&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart { auto __t73 = ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart{}; (__t73.position = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((cloudX + 24)), static_cast<float>((cloudY + 24)))); (__t73.color0 = colorRed0); (__t73.color1 = colorRed1); (__t73.offset = offset1); return __t73; }()));
        this->_clouds->Add(([&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart { auto __t74 = ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart{}; (__t74.position = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((cloudX + 16)), static_cast<float>(cloudY))); (__t74.color0 = colorBlue0); (__t74.color1 = colorBlue1); (__t74.offset = offset0); return __t74; }()));
        this->_clouds->Add(([&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart { auto __t75 = ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart{}; (__t75.position = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((cloudX + 32)), static_cast<float>((cloudY + 16)))); (__t75.color0 = colorGreen); (__t75.color1 = colorWhite); (__t75.offset = offset0); return __t75; }()));
        this->_clouds->Add(([&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart { auto __t76 = ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart{}; (__t76.position = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((cloudX + 36)), static_cast<float>((cloudY + 8)))); (__t76.color0 = colorGreen); (__t76.color1 = colorWhite); (__t76.offset = offset0); return __t76; }()));
        this->_clouds->Add(([&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart { auto __t77 = ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart{}; (__t77.position = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((cloudX + 40)), static_cast<float>((cloudY + 16)))); (__t77.color0 = colorYellow); (__t77.color1 = colorWhite); (__t77.offset = offset0); return __t77; }()));
    }
    int32_t randomDist = 16;
    int32_t halfOffset = 24;
    (this->_moveHeight = static_cast<float>(((halfOffset * 2) * 20)));
    (this->_positionTop = static_cast<float>((posY - ((halfOffset * 2) * 10))));
    {
        int32_t x = 0;
        for (; (x < 20); (x++))
        {
            {
                int32_t y = 0;
                for (; (y < 20); (y++))
                {
                    if ((::ProjectZ::Game1::RandomNumber->Next(0, 6) == 0))
                    {
                        continue;
                    }
                    ::Microsoft::Xna::Framework::Vector2 position = ::Microsoft::Xna::Framework::Vector2(static_cast<float>(((posX + (((x - 10) * halfOffset) * 2)) + ((y % 2) * halfOffset))), static_cast<float>((posY + (((y - 10) * halfOffset) * 2))));
                    this->_stars->Add(([&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_StarAnimation { auto __t78 = ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_StarAnimation{}; (__t78.position = (position + ::Microsoft::Xna::Framework::Vector2(static_cast<float>((::ProjectZ::Game1::RandomNumber->Next(0, (randomDist * 2)) - randomDist)), static_cast<float>((::ProjectZ::Game1::RandomNumber->Next(0, (randomDist * 2)) - randomDist))))); (__t78.animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1514), false)); (__t78.color = (::Microsoft::Xna::Framework::Color::get_White() * (static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(50, 75)) / 100.0f))); return __t78; }()));
                }
            }
        }
    }
    for (::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_StarAnimation star : ::System::iter(*(this->_stars)))
    {
        (star).animator->Play_s(__S(96));
        (star).animator->SetFrame(::ProjectZ::Game1::RandomNumber->Next(0, 4));
    }
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent>())->__ctor_KeyChangeTemplate(([&]() { auto __t79 = this; return ::System::Delegate<void()>::Method((intptr_t)1519, __t79, [__t79]() -> void { __t79->OnKeyChange(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t80 = this; return ::System::Delegate<void()>::Method((intptr_t)1520, __t80, [__t80]() -> void { __t80->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent>())->__ctor_DrawTemplate_i_CPosition(([&]() { auto __t81 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)1521, __t81, [__t81](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t81->Draw(__a0); }); }()), ::ProjectZ::InGame::Things::Values::LayerBackground, (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>((posY - 512)), 0.0f))));
    ::ProjectZ::Game1::GameManager->SetFinalMap();
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground::SnapToGrid(::Microsoft::Xna::Framework::Vector2 position) -> ::Microsoft::Xna::Framework::Vector2 {
    return (::ProjectZ::InGame::Things::GameSettings::PixelSnapping ? ::Microsoft::Xna::Framework::Vector2(::System::MathF::Round((position).X), ::System::MathF::Round((position).Y)) : position);
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground::SnapShaderOffset(::Microsoft::Xna::Framework::Vector2 screenOffset) -> ::Microsoft::Xna::Framework::Vector2 {
    if ((!::ProjectZ::InGame::Things::GameSettings::PixelSnapping))
    {
        return screenOffset;
    }
    float scale = ::ProjectZ::InGame::Map::MapManager::Camera->Scale;
    ::Microsoft::Xna::Framework::Vector2 phase = (::ProjectZ::InGame::Map::MapManager::Camera->get_PixelGridOffset() * scale);
    return ::Microsoft::Xna::Framework::Vector2(((::System::MathF::Round((((screenOffset).X - (phase).X) / scale)) * scale) + (phase).X), ((::System::MathF::Round((((screenOffset).Y - (phase).Y) / scale)) * scale) + (phase).Y));
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground::OnKeyChange() -> void {
    if (((!this->_moveStars) && ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(this->_moveStarKeys), __S(73))))
    {
        (this->_moveStars = true);
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground::Update() -> void {
    for (::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_StarAnimation star : ::System::iter(*(this->_stars)))
    {
        (star).animator->Update();
    }
    if (this->_moveStars)
    {
        (this->_movePosition += (::ProjectZ::Game1::TimeMultiplier * 8.0f));
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    ::Microsoft::Xna::Framework::Vector2 starOffset = ((-(this->_spawnPosition->get_Position() - ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground::get_CameraGamePosition())) * ::Microsoft::Xna::Framework::Vector2(1.0f, 0.75f));
    for (::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_StarAnimation star : ::System::iter(*(this->_stars)))
    {
        ::Microsoft::Xna::Framework::Vector2 offsetPosition = (star).position;
        ((offsetPosition).Y += this->_movePosition);
        ((offsetPosition).Y = (::System::fmod_(((offsetPosition).Y - this->_positionTop), this->_moveHeight) + this->_positionTop));
        (star).animator->Draw(spriteBatch, ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground::SnapToGrid((offsetPosition + starOffset)), (star).color);
    }
    float camVecX = (::ProjectZ::InGame::Map::MapManager::Camera->get_RoundX() + 4000.0f);
    float camVecY = ::ProjectZ::InGame::Map::MapManager::Camera->get_RoundY();
    ::Microsoft::Xna::Framework::Vector2 camVector = (::Microsoft::Xna::Framework::Vector2(camVecX, camVecY) * 0.85f);
    ::Microsoft::Xna::Framework::Vector2 renVector = (::Microsoft::Xna::Framework::Vector2(static_cast<float>(::ProjectZ::Game1::RenderWidth), static_cast<float>(::ProjectZ::Game1::RenderHeight)) / 2.0f);
    ::Microsoft::Xna::Framework::Vector2 shaderOffset = ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground::SnapShaderOffset((camVector - renVector));
    ::ProjectZ::InGame::Graphics::Resources::CloudShader->Effect->get_Parameters()->get_Item(__S(1515))->SetValue(shaderOffset);
    ::ProjectZ::InGame::Graphics::Resources::CloudShader->FloatParameter->set_Item(__S(13), ::ProjectZ::InGame::Map::MapManager::Camera->Scale);
    ::ProjectZ::InGame::Graphics::Resources::CloudShader->FloatParameter->set_Item(__S(1516), ::ProjectZ::InGame::Map::MapManager::Camera->Scale);
    ::ProjectZ::InGame::Graphics::Resources::CloudShader->FloatParameter->set_Item(__S(1517), ::ProjectZ::InGame::Map::MapManager::Camera->Scale);
    for (::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground_CloudPart cloud : ::System::iter(*(this->_clouds)))
    {
        spriteBatch->End();
        ::ProjectZ::InGame::Map::ObjectManager::SpriteBatchBegin(spriteBatch, ::ProjectZ::InGame::Graphics::Resources::CloudShader);
        ::ProjectZ::InGame::Graphics::Resources::CloudShader->Effect->get_Parameters()->get_Item(__S(1518))->SetValue((cloud).color0);
        ::ProjectZ::InGame::Graphics::Resources::CloudShader->Effect->get_Parameters()->get_Item(__S(1519))->SetValue((cloud).color1);
        ::Microsoft::Xna::Framework::Vector2 offset = (((-(this->_spawnPosition->get_Position() - ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground::get_CameraGamePosition())) * ::Microsoft::Xna::Framework::Vector2(1.0f, 0.35f)) * (cloud).offset);
        ::Microsoft::Xna::Framework::Vector2 position = ((cloud).position + offset);
        ((position).Y += this->_movePosition);
        (position = ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground::SnapToGrid(position));
        ::Microsoft::Xna::Framework::Rectangle cameraView = ::ProjectZ::InGame::Map::MapManager::Camera->GetGameView();
        if (((position).Y < static_cast<float>((cameraView).get_Bottom())))
        {
            ::ProjectZ::InGame::Graphics::DrawHelper::DrawNormalized_SpriteBatch_DictAtlasEntry_Vector2_Color(spriteBatch, this->_cloudSprite, position, ::Microsoft::Xna::Framework::Color::get_White());
        }
        spriteBatch->End();
        ::ProjectZ::InGame::Map::ObjectManager::SpriteBatchBegin(spriteBatch, static_cast<::ProjectZ::InGame::Graphics::SpriteShader*>(nullptr));
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjFinalBackground::get_CameraGamePosition() -> ::Microsoft::Xna::Framework::Vector2 {
    return (::ProjectZ::InGame::Things::GameSettings::PixelSnapping ? (::Microsoft::Xna::Framework::Vector2(::ProjectZ::InGame::Map::MapManager::Camera->get_RoundX(), ::ProjectZ::InGame::Map::MapManager::Camera->get_RoundY()) / ::ProjectZ::InGame::Map::MapManager::Camera->Scale) : (::Microsoft::Xna::Framework::Vector2(static_cast<float>(::ProjectZ::InGame::Map::MapManager::Camera->get_X()), static_cast<float>(::ProjectZ::InGame::Map::MapManager::Camera->get_Y())) / ::ProjectZ::InGame::Map::MapManager::Camera->Scale));
}

// ---- ItemSlotOverlay.cs
auto ::ProjectZ::InGame::Overlay::ItemSlotOverlay::__ctor() -> ::ProjectZ::InGame::Overlay::ItemSlotOverlay* {
    this->_lastSixButtonsState = ::System::Nullable<bool>{};
    this->UpdateButtonLayout();
    return this;
}

auto ::ProjectZ::InGame::Overlay::ItemSlotOverlay::UpdateButtonLayout() -> void {
    if (::System::nullable_eq(this->_lastSixButtonsState, ::System::Nullable<bool>((bool)(::ProjectZ::InGame::Things::GameSettings::SixButtons))))
    {
        return;
    }
    (this->_lastSixButtonsState = ::System::Nullable<bool>((bool)(::ProjectZ::InGame::Things::GameSettings::SixButtons)));
    if (::ProjectZ::InGame::Things::GameSettings::SixButtons)
    {
        (::ProjectZ::InGame::Overlay::ItemSlotOverlay::_itemSlots = ::System::Array<::Microsoft::Xna::Framework::Rectangle>::Of({::Microsoft::Xna::Framework::Rectangle((((::ProjectZ::InGame::Overlay::ItemSlotOverlay::RecItemselection).Width + (::ProjectZ::InGame::Overlay::ItemSlotOverlay::DistX / 2)) - ((::ProjectZ::InGame::Overlay::ItemSlotOverlay::RecItemselection).Width / 2)), (((::ProjectZ::InGame::Overlay::ItemSlotOverlay::RecItemselection).Height * 2) + (::ProjectZ::InGame::Overlay::ItemSlotOverlay::DistY * 2)), (::ProjectZ::InGame::Overlay::ItemSlotOverlay::RecItemselection).Width, (((::ProjectZ::InGame::Overlay::ItemSlotOverlay::RecItemselection).Height / 2) * 2)), ::Microsoft::Xna::Framework::Rectangle(((::ProjectZ::InGame::Overlay::ItemSlotOverlay::RecItemselection).Width + ::ProjectZ::InGame::Overlay::ItemSlotOverlay::DistX), ((::ProjectZ::InGame::Overlay::ItemSlotOverlay::RecItemselection).Height + ::ProjectZ::InGame::Overlay::ItemSlotOverlay::DistY), (::ProjectZ::InGame::Overlay::ItemSlotOverlay::RecItemselection).Width, (((::ProjectZ::InGame::Overlay::ItemSlotOverlay::RecItemselection).Height / 2) * 2)), ::Microsoft::Xna::Framework::Rectangle(0, ((::ProjectZ::InGame::Overlay::ItemSlotOverlay::RecItemselection).Height + ::ProjectZ::InGame::Overlay::ItemSlotOverlay::DistY), (::ProjectZ::InGame::Overlay::ItemSlotOverlay::RecItemselection).Width, (((::ProjectZ::InGame::Overlay::ItemSlotOverlay::RecItemselection).Height / 2) * 2)), ::Microsoft::Xna::Framework::Rectangle((((::ProjectZ::InGame::Overlay::ItemSlotOverlay::RecItemselection).Width + (::ProjectZ::InGame::Overlay::ItemSlotOverlay::DistX / 2)) - ((::ProjectZ::InGame::Overlay::ItemSlotOverlay::RecItemselection).Width / 2)), 0, (::ProjectZ::InGame::Overlay::ItemSlotOverlay::RecItemselection).Width, (((::ProjectZ::InGame::Overlay::ItemSlotOverlay::RecItemselection).Height / 2) * 2)), ::Microsoft::Xna::Framework::Rectangle(0, ((-(::ProjectZ::InGame::Overlay::ItemSlotOverlay::RecItemselection).Height) - ::ProjectZ::InGame::Overlay::ItemSlotOverlay::DistY), (::ProjectZ::InGame::Overlay::ItemSlotOverlay::RecItemselection).Width, (((::ProjectZ::InGame::Overlay::ItemSlotOverlay::RecItemselection).Height / 2) * 2)), ::Microsoft::Xna::Framework::Rectangle(((::ProjectZ::InGame::Overlay::ItemSlotOverlay::RecItemselection).Width + ::ProjectZ::InGame::Overlay::ItemSlotOverlay::DistX), ((-(::ProjectZ::InGame::Overlay::ItemSlotOverlay::RecItemselection).Height) - ::ProjectZ::InGame::Overlay::ItemSlotOverlay::DistY), (::ProjectZ::InGame::Overlay::ItemSlotOverlay::RecItemselection).Width, (((::ProjectZ::InGame::Overlay::ItemSlotOverlay::RecItemselection).Height / 2) * 2))}));
        { auto* __s = ::ProjectZ::InGame::Overlay::ItemSlotOverlay::_itemSlots; std::swap(__s->at(0), __s->at(1)); std::swap(__s->at(2), __s->at(3)); }   // 3DS port (hand edit) [abxy]: Nintendo diamond (X top, Y left, A right, B bottom); slots stay A,B,X,Y
    }
    else
    {
        (::ProjectZ::InGame::Overlay::ItemSlotOverlay::_itemSlots = ::System::Array<::Microsoft::Xna::Framework::Rectangle>::Of({::Microsoft::Xna::Framework::Rectangle((((::ProjectZ::InGame::Overlay::ItemSlotOverlay::RecItemselection).Width + (::ProjectZ::InGame::Overlay::ItemSlotOverlay::DistX / 2)) - ((::ProjectZ::InGame::Overlay::ItemSlotOverlay::RecItemselection).Width / 2)), (((::ProjectZ::InGame::Overlay::ItemSlotOverlay::RecItemselection).Height * 2) + (::ProjectZ::InGame::Overlay::ItemSlotOverlay::DistY * 2)), (::ProjectZ::InGame::Overlay::ItemSlotOverlay::RecItemselection).Width, (::ProjectZ::InGame::Overlay::ItemSlotOverlay::RecItemselection).Height), ::Microsoft::Xna::Framework::Rectangle(((::ProjectZ::InGame::Overlay::ItemSlotOverlay::RecItemselection).Width + ::ProjectZ::InGame::Overlay::ItemSlotOverlay::DistX), ((::ProjectZ::InGame::Overlay::ItemSlotOverlay::RecItemselection).Height + ::ProjectZ::InGame::Overlay::ItemSlotOverlay::DistY), (::ProjectZ::InGame::Overlay::ItemSlotOverlay::RecItemselection).Width, (::ProjectZ::InGame::Overlay::ItemSlotOverlay::RecItemselection).Height), ::Microsoft::Xna::Framework::Rectangle(0, ((::ProjectZ::InGame::Overlay::ItemSlotOverlay::RecItemselection).Height + ::ProjectZ::InGame::Overlay::ItemSlotOverlay::DistY), (::ProjectZ::InGame::Overlay::ItemSlotOverlay::RecItemselection).Width, (::ProjectZ::InGame::Overlay::ItemSlotOverlay::RecItemselection).Height), ::Microsoft::Xna::Framework::Rectangle((((::ProjectZ::InGame::Overlay::ItemSlotOverlay::RecItemselection).Width + (::ProjectZ::InGame::Overlay::ItemSlotOverlay::DistX / 2)) - ((::ProjectZ::InGame::Overlay::ItemSlotOverlay::RecItemselection).Width / 2)), 0, (::ProjectZ::InGame::Overlay::ItemSlotOverlay::RecItemselection).Width, (::ProjectZ::InGame::Overlay::ItemSlotOverlay::RecItemselection).Height)}));
        { auto* __s = ::ProjectZ::InGame::Overlay::ItemSlotOverlay::_itemSlots; std::swap(__s->at(0), __s->at(1)); std::swap(__s->at(2), __s->at(3)); }   // 3DS port (hand edit) [abxy]: Nintendo diamond (X top, Y left, A right, B bottom); slots stay A,B,X,Y
    }
    this->CreateItemBackgrounds();
}

auto ::ProjectZ::InGame::Overlay::ItemSlotOverlay::CreateItemBackgrounds() -> void {
    if ((((static_cast<::System::Object*>(this->get__hudOverlay()) != static_cast<::System::Object*>(nullptr)) && this->get__hudOverlay()->get_ShowItems()) && !::System::nullable_eq(([&]() -> ::System::Nullable<int32_t> { auto __t1 = ::ProjectZ::InGame::Overlay::ItemSlotOverlay::_uiBackgroundBoxes; return __t1 != nullptr ? (::System::Nullable<int32_t>)::System::Nullable<int32_t>(__t1->get_Length()) : ::System::Nullable<int32_t>{}; }()), ::System::Nullable<int32_t>((int32_t)(::ProjectZ::InGame::Overlay::ItemSlotOverlay::_itemSlots->get_Length())))))
    {
        (::ProjectZ::InGame::Overlay::ItemSlotOverlay::_uiBackgroundBoxes = ::System::Array<::ProjectZ::Base::UI::UiRectangle*>::New(::ProjectZ::InGame::Overlay::ItemSlotOverlay::_itemSlots->get_Length()));
        {
            int32_t i = 0;
            for (; (i < ::ProjectZ::InGame::Overlay::ItemSlotOverlay::_uiBackgroundBoxes->get_Length()); (i++))
            {
                (::ProjectZ::InGame::Overlay::ItemSlotOverlay::_uiBackgroundBoxes->at(i) = ([&]() -> ::ProjectZ::Base::UI::UiRectangle* { auto __t2 = (::System::gc_alloc<::ProjectZ::Base::UI::UiRectangle>())->__ctor(::ProjectZ::InGame::Overlay::ItemSlotOverlay::_itemSlots->at(i), ::System::String::Concat(__S(120), ::System::ToStr(i)), __S(55), ::ProjectZ::InGame::Things::Values::OverlayBackgroundColor, ::ProjectZ::InGame::Things::Values::OverlayBackgroundBlurColor, static_cast<::System::Delegate<void(::ProjectZ::Base::UI::UiElement*)>*>(nullptr)); (__t2->Radius = 2.0f); (__t2->IsHudElement = true); return __t2; }()));
                ::ProjectZ::Game1::UiManager->AddElement(static_cast<::ProjectZ::Base::UI::UiElement*>(::ProjectZ::InGame::Overlay::ItemSlotOverlay::_uiBackgroundBoxes->at(i)), false);
            }
        }
    }
}

auto ::ProjectZ::InGame::Overlay::ItemSlotOverlay::SetTransparency(float transparency) -> void {
    if (((static_cast<::System::Object*>(this->get__hudOverlay()) == static_cast<::System::Object*>(nullptr)) || (!this->get__hudOverlay()->get_ShowItems())))
    {
        return;
    }
    {
        int32_t i = 0;
        for (; (i < ::ProjectZ::InGame::Overlay::ItemSlotOverlay::_itemSlots->get_Length()); (i++))
        {
            (::ProjectZ::InGame::Overlay::ItemSlotOverlay::_uiBackgroundBoxes->at(i)->BackgroundColor = (this->get__hudOverlay()->ItemsBackgroundColor * (::dual::g_hudPanel ? transparency : 0.0f)));   // 3DS port (hand edit) [hudpanel]
            (::ProjectZ::InGame::Overlay::ItemSlotOverlay::_uiBackgroundBoxes->at(i)->BlurColor = (::ProjectZ::InGame::Things::Values::OverlayBackgroundBlurColor * (::dual::g_hudPanel ? transparency : 0.0f)));   // 3DS port (hand edit) [hudpanel]
        }
    }
}

auto ::ProjectZ::InGame::Overlay::ItemSlotOverlay::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch, bool drawItems, ::Microsoft::Xna::Framework::Point position, int32_t scale, float transparency) -> void {
    if ((!drawItems))
    {
        return;
    }
    {
        int32_t i = 0;
        for (; (i < ::ProjectZ::InGame::Overlay::ItemSlotOverlay::_itemSlots->get_Length()); (i++))
        {
            ::Microsoft::Xna::Framework::Rectangle slotRectangle = ::Microsoft::Xna::Framework::Rectangle((::ProjectZ::InGame::Overlay::ItemSlotOverlay::_itemSlots->at(i)).X, (::ProjectZ::InGame::Overlay::ItemSlotOverlay::_itemSlots->at(i)).Y, (::ProjectZ::InGame::Overlay::ItemSlotOverlay::RecItemselection).Width, (::ProjectZ::InGame::Overlay::ItemSlotOverlay::RecItemselection).Height);
            ::ProjectZ::InGame::Graphics::ItemDrawHelper::DrawItemWithInfo(spriteBatch, ::ProjectZ::Game1::GameManager->Equipment->at(i), position, slotRectangle, scale, (::Microsoft::Xna::Framework::Color::get_White() * transparency), false);
        }
    }
}

auto ::ProjectZ::InGame::Overlay::ItemSlotOverlay::UpdatePositions(::Microsoft::Xna::Framework::Rectangle uiWindow, ::Microsoft::Xna::Framework::Point offset, int32_t scale) -> void {
    this->UpdateButtonLayout();
    if (((static_cast<::System::Object*>(this->get__hudOverlay()) == static_cast<::System::Object*>(nullptr)) || (!this->get__hudOverlay()->get_ShowItems())))
    {
        return;
    }
    (this->ItemSlotPosition = ::Microsoft::Xna::Framework::Point((::ProjectZ::InGame::Things::GameSettings::ItemsOnRight ? ((((uiWindow).X + (uiWindow).Width) - (((((::ProjectZ::InGame::Overlay::ItemSlotOverlay::RecItemselection).Width * 2) + (::ProjectZ::InGame::Overlay::ItemSlotOverlay::DistX * 2)) + 16) * scale)) + this->get__hudOverlay()->get_ItemsOffsetX()) : (((uiWindow).X + (16 * scale)) + this->get__hudOverlay()->get_ItemsOffsetX())), ((((uiWindow).Y + (uiWindow).Height) - (((((::ProjectZ::InGame::Overlay::ItemSlotOverlay::RecItemselection).Height * 3) + (::ProjectZ::InGame::Overlay::ItemSlotOverlay::DistY * 2)) + 16) * scale)) + this->get__hudOverlay()->get_ItemsOffsetY())));
    if ((static_cast<::System::Object*>(::ProjectZ::InGame::Overlay::ItemSlotOverlay::_uiBackgroundBoxes) == static_cast<::System::Object*>(nullptr)))
    {
        this->CreateItemBackgrounds();
    }
    {
        int32_t i = 0;
        for (; (i < ::ProjectZ::InGame::Overlay::ItemSlotOverlay::_uiBackgroundBoxes->get_Length()); (i++))
        {
            (::ProjectZ::InGame::Overlay::ItemSlotOverlay::_uiBackgroundBoxes->at(i)->Rectangle = ::Microsoft::Xna::Framework::Rectangle((((this->ItemSlotPosition).X + ((::ProjectZ::InGame::Overlay::ItemSlotOverlay::_itemSlots->at(i)).X * scale)) + (offset).X), (((this->ItemSlotPosition).Y + ((::ProjectZ::InGame::Overlay::ItemSlotOverlay::_itemSlots->at(i)).Y * scale)) + (offset).Y), ((::ProjectZ::InGame::Overlay::ItemSlotOverlay::_itemSlots->at(i)).Width * scale), ((::ProjectZ::InGame::Overlay::ItemSlotOverlay::_itemSlots->at(i)).Height * scale)));
        }
    }
}

auto ::ProjectZ::InGame::Overlay::ItemSlotOverlay::get__hudOverlay() -> ::ProjectZ::InGame::Overlay::HUDOverlay* {
    return ::ProjectZ::Game1::GameManager->InGameOverlay->InGameHud;
}

// ---- PhotoSequence.cs
auto ::ProjectZ::InGame::Overlay::Sequences::PhotoSequence::__ctor() -> ::ProjectZ::InGame::Overlay::Sequences::PhotoSequence* {
    this->::ProjectZ::InGame::Overlay::Sequences::GameSequence::__ctor();
    (this->_sequenceWidth = 160);
    (this->_sequenceHeight = 144);
    (this->_usePixelGrid = true);
    return this;
}

auto ::ProjectZ::InGame::Overlay::Sequences::PhotoSequence::OnStart() -> void {
    this->Sprites->Clear();
    this->SpriteDict->Clear();
    ::System::String* photo = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(__S(327));
    if ((!::System::String::IsNullOrEmpty(photo)))
    {
        this->Sprites->Add(static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqSprite>())->__ctor(photo, ::Microsoft::Xna::Framework::Vector2(0.0f, 0.0f), 0, true)));
    }
    this->::ProjectZ::InGame::Overlay::Sequences::GameSequence::OnStart();
}

auto ::ProjectZ::InGame::Overlay::Sequences::PhotoSequence::Update() -> void {
    this->::ProjectZ::InGame::Overlay::Sequences::GameSequence::Update();
    (this->_counter += ::ProjectZ::Game1::DeltaTime);
    if (((this->_counter > 2500.0f) || ::ProjectZ::InGame::Controls::ControlHandler::ButtonPressed(::ProjectZ::InGame::Controls::CButtons::Start, false)))
    {
        (this->_counter = 0.0f);
        ::ProjectZ::Game1::GameManager->InGameOverlay->CloseOverlay();
    }
}

// ---- WeatherBirdSequence.cs
auto ::ProjectZ::InGame::Overlay::Sequences::WeatherBirdSequence::__ctor() -> ::ProjectZ::InGame::Overlay::Sequences::WeatherBirdSequence* {
    this->::ProjectZ::InGame::Overlay::Sequences::GameSequence::__ctor();
    (this->_sequenceWidth = 160);
    (this->_sequenceHeight = 144);
    (this->_usePixelGrid = true);
    return this;
}

auto ::ProjectZ::InGame::Overlay::Sequences::WeatherBirdSequence::OnStart() -> void {
    this->Sprites->Clear();
    this->SpriteDict->Clear();
    ::Microsoft::Xna::Framework::Vector2 position = ::Microsoft::Xna::Framework::Vector2::get_Zero();
    this->Sprites->Add(static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqSprite>())->__ctor(__S(335), position, 0, false)));
    this->Sprites->Add(static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqAnimation>())->__ctor(__S(336), __S(310), ::Microsoft::Xna::Framework::Vector2((position).X, ((position).Y + 112.0f)), 1)));
    {
        int32_t i = 0;
        for (; (i < 5); (i++))
        {
            this->Sprites->Add(static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqAnimation>())->__ctor(__S(336), __S(311), ::Microsoft::Xna::Framework::Vector2(((position).X + static_cast<float>((32 * i))), ((position).Y + 136.0f)), 1)));
        }
    }
    this->Sprites->Add(static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqAnimation>())->__ctor(__S(336), __S(337), ::Microsoft::Xna::Framework::Vector2(((position).X + 95.0f), ((position).Y + 56.0f)), 1)));
    this->Sprites->Add(static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqAnimation>())->__ctor(__S(336), __S(338), ::Microsoft::Xna::Framework::Vector2(((position).X + 32.0f), ((position).Y + 128.0f)), 1)));
    this->Sprites->Add(static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqAnimation>())->__ctor(__S(336), __S(338), ::Microsoft::Xna::Framework::Vector2(((position).X + 64.0f), ((position).Y + 120.0f)), 1)));
    this->Sprites->Add(static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqAnimation>())->__ctor(__S(336), __S(339), ::Microsoft::Xna::Framework::Vector2(((position).X + 8.0f), ((position).Y + 128.0f)), 1)));
    this->Sprites->Add(static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqAnimation>())->__ctor(__S(336), __S(339), ::Microsoft::Xna::Framework::Vector2(((position).X + 104.0f), ((position).Y + 128.0f)), 1)));
    this->Sprites->Add(static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqAnimation>())->__ctor(__S(336), __S(339), ::Microsoft::Xna::Framework::Vector2(((position).X + 144.0f), ((position).Y + 120.0f)), 1)));
    ([&]() { auto __t1 = __S(340); auto __t2 = static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>(([&]() -> ::ProjectZ::InGame::Overlay::Sequences::SeqAnimation* { auto __t3 = (::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqAnimation>())->__ctor(__S(341), __S(232), ::Microsoft::Xna::Framework::Vector2(((position).X - 40.0f), ((position).Y + 112.0f)), 3); (__t3->Shader = ::ProjectZ::InGame::Graphics::Resources::ColorShader); (__t3->Color = ::ProjectZ::Game1::GameManager->get_CloakColor()); return __t3; }())); this->AddDrawable(__t1, __t2); }());
    this->AddDrawable(__S(342), static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqAnimation>())->__ctor(__S(343), __S(232), ::Microsoft::Xna::Framework::Vector2((((position).X - 40.0f) - 22.0f), ((position).Y + 112.0f)), 3)));
    ([&]() { auto __t4 = __S(344); auto __t5 = static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>((this->_objUlrich = (::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqAnimation>())->__ctor(__S(345), __S(346), ::Microsoft::Xna::Framework::Vector2(((position).X + 180.0f), ((position).Y + 112.0f)), 2))); this->AddDrawable(__t4, __t5); }());
    this->AddDrawable(__S(347), static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqColor>())->__ctor(::Microsoft::Xna::Framework::Rectangle(static_cast<int32_t>((position).X), static_cast<int32_t>((position).Y), 160, 144), ::Microsoft::Xna::Framework::Color::get_Transparent(), 5)));
    ::ProjectZ::Game1::GameManager->StartDialogPath(__S(348));
    this->::ProjectZ::InGame::Overlay::Sequences::GameSequence::OnStart();
}

auto ::ProjectZ::InGame::Overlay::Sequences::WeatherBirdSequence::Update() -> void {
    if (::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s_s(__S(349), __S(7)), __S(73)))
    {
        (this->_objUlrich->Layer = 4);
    }
    this->::ProjectZ::InGame::Overlay::Sequences::GameSequence::Update();
}

// ---- NewGamePage.cs
auto ::ProjectZ::InGame::Pages::NewGamePage::__ctor(int32_t width, int32_t height) -> ::ProjectZ::InGame::Pages::NewGamePage* {
    this->_keyRepeatLimit = 500.0f;
    this->_charactersUpper = ::System::Array2<char16_t>::Of({{(char16_t)81, (char16_t)87, (char16_t)69, (char16_t)82, (char16_t)84, (char16_t)89, (char16_t)85, (char16_t)73, (char16_t)79, (char16_t)80}, {(char16_t)65, (char16_t)83, (char16_t)68, (char16_t)70, (char16_t)71, (char16_t)72, (char16_t)74, (char16_t)75, (char16_t)76, (char16_t)45}, {(char16_t)179, (char16_t)90, (char16_t)88, (char16_t)67, (char16_t)86, (char16_t)66, (char16_t)78, (char16_t)77, (char16_t)32, (char16_t)176}});
    this->_charactersLower = ::System::Array2<char16_t>::Of({{(char16_t)113, (char16_t)119, (char16_t)101, (char16_t)114, (char16_t)116, (char16_t)121, (char16_t)117, (char16_t)105, (char16_t)111, (char16_t)112}, {(char16_t)97, (char16_t)115, (char16_t)100, (char16_t)102, (char16_t)103, (char16_t)104, (char16_t)106, (char16_t)107, (char16_t)108, (char16_t)45}, {(char16_t)179, (char16_t)122, (char16_t)120, (char16_t)99, (char16_t)118, (char16_t)98, (char16_t)110, (char16_t)109, (char16_t)32, (char16_t)176}});
    this->_dummyButton = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceButton>())->__ctor_0();
    this->::ProjectZ::InGame::Interface::InterfacePage::__ctor();
    (this->_capsLockButtonColor = this->_dummyButton->Color);
    (this->_capsLockSelectedColor = this->_dummyButton->SelectionColor);
    (this->EnableTooltips = true);
    (this->_newGameLayout = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t1->Size = ::Microsoft::Xna::Framework::Point(width, height)); (__t1->Selectable = true); return __t1; }()));
    this->_newGameLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(([&]() -> ::ProjectZ::InGame::Interface::InterfaceLabel* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceLabel>())->__ctor_s(__S(3168)); (__t2->Margin = ::Microsoft::Xna::Framework::Point(0, 2)); return __t2; }())));
    (this->_labelNameInput = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceLabel* { auto __t3 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceLabel>())->__ctor_s(static_cast<::System::String*>(nullptr)); (__t3->Selectable = true); (__t3->Size = ::Microsoft::Xna::Framework::Point(200, 20)); return __t3; }()));
    ::ProjectZ::InGame::Interface::InterfaceListLayout* layerButton = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t4 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t4->Size = ::Microsoft::Xna::Framework::Point(200, 20)); return __t4; }());
    layerButton->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_labelNameInput));
    (this->_nameEntryButton = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceButton* { auto __t5 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceButton>())->__ctor_0(); (__t5->Size = ::Microsoft::Xna::Framework::Point(200, 20)); (__t5->InsideElement = static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(layerButton)); return __t5; }()));
    this->_newGameLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_nameEntryButton));
    {
        (this->_keyboardLayout = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t6 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t6->AutoSize = true); (__t6->Margin = ::Microsoft::Xna::Framework::Point(0, 5)); (__t6->Selectable = true); return __t6; }()));
        int32_t keyWidth = 20;
        int32_t keyHeight = 20;
        (this->_keyboardButtons = ::System::Array2<::ProjectZ::InGame::Interface::InterfaceButton*>::New(this->_charactersUpper->GetLength(0), this->_charactersUpper->GetLength(1)));
        (this->_keyboardRows = ::System::Array<::ProjectZ::InGame::Interface::InterfaceListLayout*>::New(this->_charactersUpper->GetLength(0)));
        {
            int32_t y = 0;
            for (; (y < this->_charactersUpper->GetLength(0)); (y++))
            {
                (this->_keyboardRows->at(y) = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t7 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t7->AutoSize = true); (__t7->HorizontalMode = true); (__t7->Selectable = true); return __t7; }()));
                {
                    int32_t x = 0;
                    for (; (x < this->_charactersUpper->GetLength(1)); (x++))
                    {
                        if ((static_cast<int32_t>(this->_charactersUpper->at(y, x)) == 45))
                        {
                            continue;
                        }
                        auto letterX = ::System::gc_new<::System::Cell<int32_t>>(x);
                        auto letterY = ::System::gc_new<::System::Cell<int32_t>>(y);
                        (this->_keyboardButtons->at(y, x) = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceButton* { auto __t8 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceButton>())->__ctor_Point_Point_s_BFunction(::Microsoft::Xna::Framework::Point(keyWidth, keyHeight), ::Microsoft::Xna::Framework::Point(1, 1), __S(0), ::System::Delegate<void(::ProjectZ::InGame::Interface::InterfaceElement*)>::New({static_cast<::System::Object*>(this), letterX, letterY}, [=, this](::ProjectZ::InGame::Interface::InterfaceElement* element) -> void
                            {
                                this->KeyPressed(letterX->v, letterY->v);
                                return;
                            })); (__t8->CornerRadius = 0.0f); return __t8; }()));
                        ::System::cast<::ProjectZ::InGame::Interface::InterfaceLabel>(this->_keyboardButtons->at(y, x)->InsideElement)->SetText(::System::Prim<char16_t>::ToString(this->_charactersUpper->at(y, x)));
                        if ((static_cast<int32_t>(this->_charactersUpper->at(y, x)) == 179))
                        {
                            (this->_capsLockButton = this->_keyboardButtons->at(y, x));
                        }
                        this->_keyboardRows->at(y)->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_keyboardButtons->at(y, x)));
                    }
                }
                this->_keyboardRows->at(y)->SetSelectionIndex(4);
                this->_keyboardLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_keyboardRows->at(y)));
            }
        }
        this->_newGameLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_keyboardLayout));
    }
    (this->_gameTypeLayout = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t9 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t9->Size = ::Microsoft::Xna::Framework::Point(260, 22)); (__t9->HorizontalMode = true); (__t9->Selectable = true); return __t9; }()));
    (this->_gameTypeSlider = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceSlider* { auto __t19 = ([&]() { auto __t10 = __S(3169); auto __t11 = 260; auto __t12 = 11; auto __t13 = ::Microsoft::Xna::Framework::Point(1, 2); auto __t14 = 0; auto __t15 = 4; auto __t16 = 1; auto __t17 = this->_gameType; auto __t18 = ::System::Delegate<void(int32_t)>::New({static_cast<::System::Object*>(this)}, [=, this](int32_t number) -> void
        {
            (this->_gameType = number);
            return;
        }); return (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceSlider>())->__ctor_s_i_i_Point_i_i_i_i_BFunction(__t10, __t11, __t12, __t13, __t14, __t15, __t16, __t17, __t18); }()); (__t19->SetString = ::System::Delegate<::System::String*(int32_t)>::New({static_cast<::System::Object*>(this)}, [=, this](int32_t number) -> ::System::String*
        {
            return this->GameTypeScaleSliderAdjustment(number);
        })); return __t19; }()));
    this->_gameTypeLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_gameTypeSlider));
    this->_newGameLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_gameTypeLayout));
    (this->_bottomLayout = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t20 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t20->Size = ::Microsoft::Xna::Framework::Point(260, 34)); (__t20->HorizontalMode = true); (__t20->Selectable = true); return __t20; }()));
    this->_bottomLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>((::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceButton>())->__ctor_Point_Point_s_BFunction(::Microsoft::Xna::Framework::Point(110, 20), ::Microsoft::Xna::Framework::Point(1, 0), __S(3170), ([&]() { auto __t21 = this; return ::System::Delegate<void(::ProjectZ::InGame::Interface::InterfaceElement*)>::Method((intptr_t)2305, __t21, [__t21](::ProjectZ::InGame::Interface::InterfaceElement* __a0) -> void { __t21->OnClickBackButton(__a0); }); }()))));
    this->_bottomLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>((this->_startGameButton = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceButton>())->__ctor_Point_Point_s_BFunction(::Microsoft::Xna::Framework::Point(110, 20), ::Microsoft::Xna::Framework::Point(1, 0), __S(3171), ([&]() { auto __t22 = this; return ::System::Delegate<void(::ProjectZ::InGame::Interface::InterfaceElement*)>::Method((intptr_t)2306, __t22, [__t22](::ProjectZ::InGame::Interface::InterfaceElement* __a0) -> void { __t22->OnClickNewGameButton(__a0); }); }())))));
    this->_bottomLayout->Select(::ProjectZ::InGame::Interface::InterfaceElement_Directions::Right, false);
    this->_bottomLayout->Deselect(false);
    this->_newGameLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_bottomLayout));
    this->_newGameLayout->Select(::ProjectZ::InGame::Interface::InterfaceElement_Directions::Top, false);
    (this->PageLayout = static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_newGameLayout));
    return this;
}

auto ::ProjectZ::InGame::Pages::NewGamePage::OnLoad(::System::Collections::Generic::Dictionary<::System::String*, ::System::Object*>* intent) -> void {
    if ((static_cast<::System::Object*>(intent) == static_cast<::System::Object*>(nullptr)))
    {
        return;
    }
    ::ProjectZ::Base::InputHandler::EnableTextInput();
    (this->_selectedSaveSlot = ::System::unbox<int32_t>(intent->get_Item(__S(3165))));
    if (::System::String::op_Equality(::ProjectZ::Game1::LanguageManager->CurrentLanguageCode, __S(56)))
    {
        (this->_strNameInput = __S(3172));
    }
    else
    {
        (this->_strNameInput = __S(385));
    }
    this->_labelNameInput->SetText(::System::String::Concat(this->_strNameInput, __S(363)));
    (this->_gameTypeSlider->CurrentStep = 0);
    (this->_upperMode = true);
    this->UpdateKeyboard();
    this->PageLayout->Deselect(false);
    this->PageLayout->Select(::ProjectZ::InGame::Interface::InterfaceElement_Directions::Top, false);
    this->::ProjectZ::InGame::Interface::InterfacePage::OnLoad(intent);
}

auto ::ProjectZ::InGame::Pages::NewGamePage::OnPop(::System::Collections::Generic::Dictionary<::System::String*, ::System::Object*>* intent) -> void {
    ::ProjectZ::Base::InputHandler::DisableTextInput();
}

auto ::ProjectZ::InGame::Pages::NewGamePage::GameTypeScaleSliderAdjustment(int32_t number) -> ::System::String* {
    ::System::String* gameType = ([&]() -> ::System::String* {  auto __t1 = number; {  if ((__t1 == 0)) return ::ProjectZ::Game1::LanguageManager->GetString(__S(3173), __S(38), false, false); } {  if ((__t1 == 1)) return ::ProjectZ::Game1::LanguageManager->GetString(__S(3174), __S(38), false, false); } {  if ((__t1 == 2)) return ::ProjectZ::Game1::LanguageManager->GetString(__S(3175), __S(38), false, false); } {  if ((__t1 == 3)) return ::ProjectZ::Game1::LanguageManager->GetString(__S(3176), __S(38), false, false); } {  if ((__t1 == 4)) return ::ProjectZ::Game1::LanguageManager->GetString(__S(3177), __S(38), false, false); } {  if (true) return ::ProjectZ::Game1::LanguageManager->GetString(__S(3173), __S(38), false, false); } return ::System::switch_fail<::System::String*>(); }());
    return ::System::String::Concat(__S(363), gameType);
}

auto ::ProjectZ::InGame::Pages::NewGamePage::UpdateKeyboard() -> void {
    (this->_capsLockButton->Color = (this->_upperMode ? this->_capsLockSelectedColor : this->_capsLockButtonColor));
    {
        int32_t y = 0;
        for (; (y < this->_charactersUpper->GetLength(0)); (y++))
        {
            {
                int32_t x = 0;
                for (; (x < this->_charactersUpper->GetLength(1)); (x++))
                {
                    if ((static_cast<::System::Object*>(this->_keyboardButtons->at(y, x)) != static_cast<::System::Object*>(nullptr)))
                    {
                        ::System::cast<::ProjectZ::InGame::Interface::InterfaceLabel>(this->_keyboardButtons->at(y, x)->InsideElement)->SetText(::System::Prim<char16_t>::ToString((this->_upperMode ? this->_charactersUpper->at(y, x) : this->_charactersLower->at(y, x))));
                    }
                }
            }
        }
    }
}

auto ::ProjectZ::InGame::Pages::NewGamePage::Update(::ProjectZ::InGame::Controls::CButtons pressedButtons, ::Microsoft::Xna::Framework::GameTime* gameTime) -> void {
    this->::ProjectZ::InGame::Interface::InterfacePage::Update(pressedButtons, gameTime);
    {
        int32_t y = 0;
        for (; (y < this->_charactersUpper->GetLength(0)); (y++))
        {
            {
                int32_t x = 0;
                for (; (x < this->_charactersUpper->GetLength(1)); (x++))
                {
                    if (((static_cast<::System::Object*>(this->_keyboardButtons->at(y, x)) != static_cast<::System::Object*>(nullptr)) && this->_keyboardButtons->at(y, x)->Selected))
                    {
                        {
                            int32_t y1 = 0;
                            for (; (y1 < this->_charactersUpper->GetLength(0)); (y1++))
                            {
                                this->_keyboardRows->at(y1)->SetSelectionIndex(x);
                            }
                        }
                    }
                }
            }
        }
    }
    if (this->_nameEntryButton->Selected)
    {
        ::System::String* strInput = ::ProjectZ::Base::InputHandler::ReturnCharacter();
        this->AddCharacters(strInput);
        if (::ProjectZ::InGame::Controls::ControlHandler::ButtonPressed(::ProjectZ::InGame::Controls::ControlHandler::CancelButton, true))
        {
            ::ProjectZ::Game1::UiPageManager->PopPage(static_cast<::System::Collections::Generic::Dictionary<::System::String*, ::System::Object*>*>(nullptr), ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::RightToLeft, ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::RightToLeft, false);
        }
        else
        {
            if (::ProjectZ::Base::InputHandler::KeyDown(static_cast<::Microsoft::Xna::Framework::Input::Keys>(8)))
            {
                if ((this->_keyRepeatTimer == 0.0f))
                {
                    this->RemoveCharacter();
                }
                (this->_keyRepeatTimer += ::ProjectZ::Game1::DeltaTime);
                if ((this->_keyRepeatTimer > this->_keyRepeatLimit))
                {
                    (this->_keyRepeatLimit = 50.0f);
                    (this->_keyRepeatTimer = 0.0f);
                }
            }
            else
            {
                if ((!::ProjectZ::Base::InputHandler::KeyDown(static_cast<::Microsoft::Xna::Framework::Input::Keys>(8))))
                {
                    (this->_keyRepeatTimer = 0.0f);
                    (this->_keyRepeatLimit = 500.0f);
                }
            }
        }
    }
    else
    {
        if (this->_keyboardLayout->Selected)
        {
            if (::ProjectZ::InGame::Controls::ControlHandler::ButtonPressed(::ProjectZ::InGame::Controls::ControlHandler::CancelButton, false))
            {
                this->RemoveCharacter();
            }
        }
        else
        {
            if (::ProjectZ::InGame::Controls::ControlHandler::ButtonPressed(::ProjectZ::InGame::Controls::ControlHandler::CancelButton, false))
            {
                (this->_startError = false);
                (this->_showTooltip = false);
                ::ProjectZ::Game1::UiPageManager->PopPage(static_cast<::System::Collections::Generic::Dictionary<::System::String*, ::System::Object*>*>(nullptr), ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::RightToLeft, ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::RightToLeft, false);
            }
        }
    }
    bool keyboardSelected = (this->_newGameLayout->get_SelectionIndex() == 1);
    if (::ProjectZ::InGame::Controls::ControlHandler::ButtonPressed(::ProjectZ::InGame::Controls::CButtons::Y, keyboardSelected))
    {
        (this->_showTooltip = (!this->_showTooltip));
        if (this->_showTooltip)
        {
            ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(34), true, 1.0f, 0.0f, false, 0.0f);
        }
        else
        {
            (this->_startError = false);
        }
    }
    else
    {
        if ((((::ProjectZ::InGame::Controls::ControlHandler::ButtonPressed(::ProjectZ::InGame::Controls::CButtons::LT, true) || ::ProjectZ::InGame::Controls::ControlHandler::ButtonPressed(::ProjectZ::InGame::Controls::CButtons::RT, true)) || ::ProjectZ::InGame::Controls::ControlHandler::ButtonPressed(::ProjectZ::InGame::Controls::CButtons::LB, true)) || ::ProjectZ::InGame::Controls::ControlHandler::ButtonPressed(::ProjectZ::InGame::Controls::CButtons::RB, true)))
        {
            (this->_upperMode = (!this->_upperMode));
            this->UpdateKeyboard();
        }
        else
        {
            if (::ProjectZ::InGame::Controls::ControlHandler::AnyButtonPressed())
            {
                if (this->_oneFrameBlock)
                {
                    (this->_oneFrameBlock = false);
                }
                else
                {
                    (this->_startError = false);
                    (this->_showTooltip = false);
                }
            }
        }
    }
    this->_labelNameInput->SetText(::System::String::Concat(this->_strNameInput, ((((gameTime->get_TotalGameTime()).get_Milliseconds() % 500) < 250) ? __S(97) : __S(363))));
    if (::ProjectZ::InGame::Controls::ControlHandler::ButtonPressed(::ProjectZ::InGame::Controls::CButtons::Start, false))
    {
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(39), true, 1.0f, 0.0f, false, 0.0f);
        this->OnClickNewGameButton(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_startGameButton));
    }
}

auto ::ProjectZ::InGame::Pages::NewGamePage::RemoveCharacter() -> void {
    if (::System::String::IsNullOrEmpty(this->_strNameInput))
    {
        return;
    }
    ::System::Globalization::TextElementEnumerator* textEnum = ::System::Globalization::StringInfo::GetTextElementEnumerator(this->_strNameInput);
    int32_t lastIndex = 0;
    while (textEnum->MoveNext())
    {
        (lastIndex = textEnum->get_ElementIndex());
    }
    (this->_strNameInput = this->_strNameInput->Substring(0, lastIndex));
}

auto ::ProjectZ::InGame::Pages::NewGamePage::AddCharacters(::System::String* letter) -> void {
    (this->_strNameInput = ::System::String::Concat(this->_strNameInput, letter));
    if ((this->_strNameInput->get_Length() > 12))
    {
        (this->_strNameInput = this->_strNameInput->Remove(12));
    }
}

auto ::ProjectZ::InGame::Pages::NewGamePage::KeyPressed(int32_t x, int32_t y) -> void {
    ::System::Array2<char16_t>* characters = (this->_upperMode ? this->_charactersUpper : this->_charactersLower);
    if ((static_cast<int32_t>(characters->at(y, x)) == 179))
    {
        (this->_upperMode = (!this->_upperMode));
        this->UpdateKeyboard();
    }
    else
    {
        if ((static_cast<int32_t>(characters->at(y, x)) == 176))
        {
            this->RemoveCharacter();
        }
        else
        {
            this->AddCharacters(::System::Prim<char16_t>::ToString(characters->at(y, x)));
        }
    }
}

auto ::ProjectZ::InGame::Pages::NewGamePage::OnClickNewGameButton(::ProjectZ::InGame::Interface::InterfaceElement* element) -> void {
    if ((this->_strNameInput->get_Length() <= 0))
    {
        (this->_showTooltip = true);
        (this->_startError = true);
        (this->_oneFrameBlock = true);
        return;
    }
    ::System::String* name = this->_strNameInput->ToLower();
    if (((::System::String::op_Equality(name, __S(3178)) || ::System::String::op_Equality(name, __S(3179))) || ::System::String::op_Equality(name, __S(3180))))
    {
        ::ProjectZ::Game1::AudioManager->SetMusic(59, 2, true);
        ::ProjectZ::InGame::SaveLoad::AchievementManager::Earn(0, true);
    }
    else
    {
        if ((::System::String::op_Equality(name, __S(3181)) || ::System::String::op_Equality(name, __S(3182))))
        {
            ::ProjectZ::Game1::AudioManager->SetMusic(95, 2, true);
            ::ProjectZ::InGame::SaveLoad::AchievementManager::Earn(0, true);
        }
    }
    ::ProjectZ::Game1::GameManager->CreateNewSaveFile(this->_selectedSaveSlot, this->_strNameInput);
    ::ProjectZ::InGame::Interface::InterfacePage* presetsPage{};
    if (::ProjectZ::Game1::UiPageManager->InsideElement->TryGetValue(::System::TypeOf<::ProjectZ::InGame::Pages::PresetOptionsPage>(), presetsPage))
    {
        ::ProjectZ::InGame::Pages::PresetOptionsPage* PresetSettingsPage = dynamic_cast<::ProjectZ::InGame::Pages::PresetOptionsPage*>(presetsPage);
        switch (this->_gameType)
        {
        case 1:
        {
            {
                PresetSettingsPage->SetModernValues();
                break;
            }
        }
        case 2:
        {
            {
                PresetSettingsPage->SetClassicValues();
                break;
            }
        }
        case 3:
        {
            {
                PresetSettingsPage->SetHybridValues();
                break;
            }
        }
        case 4:
        {
            {
                PresetSettingsPage->SetPuristValues();
                break;
            }
        }
        }
    }
    ::ProjectZ::InGame::GameObjects::ObjLink* link = ::ProjectZ::InGame::Map::MapManager::ObjLink;
    (link->SaveMap = __S(3183));
    (link->SavePosition = ::Microsoft::Xna::Framework::Vector2(link->get_PosX(), link->get_PosY()));
    ::ProjectZ::InGame::SaveLoad::SaveGameSaveLoad::SaveGame(::ProjectZ::Game1::GameManager, false);
    ::ProjectZ::InGame::SaveLoad::AchievementManager::Save();
    ::ProjectZ::Game1::UiPageManager->PopPage(static_cast<::System::Collections::Generic::Dictionary<::System::String*, ::System::Object*>*>(nullptr), ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::RightToLeft, ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::RightToLeft, true);
}

auto ::ProjectZ::InGame::Pages::NewGamePage::OnClickBackButton(::ProjectZ::InGame::Interface::InterfaceElement* element) -> void {
    ::ProjectZ::Game1::UiPageManager->PopPage(static_cast<::System::Collections::Generic::Dictionary<::System::String*, ::System::Object*>*>(nullptr), ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::RightToLeft, ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::RightToLeft, false);
}

auto ::ProjectZ::InGame::Pages::NewGamePage::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch, ::Microsoft::Xna::Framework::Vector2 position, float height, float alpha) -> void {
    this->::ProjectZ::InGame::Interface::InterfacePage::Draw(spriteBatch, position, height, alpha);
    if (this->_showTooltip)
    {
        ::System::String* tooltipText = this->GetOptionToolip();
        ::ProjectZ::InGame::Interface::PageTooltip::Draw(spriteBatch, tooltipText);
    }
}

auto ::ProjectZ::InGame::Pages::NewGamePage::GetOptionToolip() -> ::System::String* {
    int32_t index_ = this->_newGameLayout->get_SelectionIndex();
    ::System::String* tooltip = __S(0);
    if (this->_startError)
    {
        return ::ProjectZ::Game1::LanguageManager->GetString(__S(3184), __S(38), false, false);
    }
    switch (index_)
    {
    case 1:
    {
        {
            (tooltip = ::ProjectZ::Game1::LanguageManager->GetString(__S(3185), __S(38), false, false));
            break;
        }
    }
    case 2:
    {
        {
            (tooltip = ::ProjectZ::Game1::LanguageManager->GetString(__S(3186), __S(38), false, false));
            break;
        }
    }
    }
    if ((((index_ >= 1) && (index_ <= 2))))
    {
        return tooltip;
    }
    if ((index_ == 3))
    {
        (index_ = this->_gameTypeSlider->CurrentStep);
        switch (index_)
        {
        case 0:
        {
            {
                (tooltip = ::ProjectZ::Game1::LanguageManager->GetString(__S(3187), __S(38), false, false));
                break;
            }
        }
        case 1:
        {
            {
                (tooltip = ::ProjectZ::Game1::LanguageManager->GetString(__S(3188), __S(38), false, false));
                break;
            }
        }
        case 2:
        {
            {
                (tooltip = ::ProjectZ::Game1::LanguageManager->GetString(__S(3189), __S(38), false, false));
                break;
            }
        }
        case 3:
        {
            {
                (tooltip = ::ProjectZ::Game1::LanguageManager->GetString(__S(3190), __S(38), false, false));
                break;
            }
        }
        case 4:
        {
            {
                (tooltip = ::ProjectZ::Game1::LanguageManager->GetString(__S(3191), __S(38), false, false));
                break;
            }
        }
        }
        return tooltip;
    }
    if ((index_ == 4))
    {
        (index_ = this->_bottomLayout->get_SelectionIndex());
        switch (index_)
        {
        case 0:
        {
            {
                (tooltip = ::ProjectZ::Game1::LanguageManager->GetString(__S(3192), __S(38), false, false));
                break;
            }
        }
        case 1:
        {
            {
                (tooltip = ::ProjectZ::Game1::LanguageManager->GetString(__S(3193), __S(38), false, false));
                break;
            }
        }
        }
        return tooltip;
    }
    return __S(3113);
}

// ---- SaveCondition.cs
auto ::ProjectZ::InGame::SaveLoad::SaveCondition::TestCondition() -> void {
    ::ProjectZ::Game1::GameManager->SaveManager->SetString(__S(3561), __S(73));
    ::ProjectZ::Game1::GameManager->SaveManager->SetString(__S(3562), __S(73));
    ::ProjectZ::Game1::GameManager->SaveManager->SetString(__S(3563), __S(73));
    ::ProjectZ::Game1::GameManager->SaveManager->SetString(__S(3564), __S(7));
    ::ProjectZ::InGame::SaveLoad::ConditionNode* condition = ::ProjectZ::InGame::SaveLoad::SaveCondition::GetConditionNode(__S(3565));
    bool cCheck = condition->Check();
}

auto ::ProjectZ::InGame::SaveLoad::SaveCondition::CheckCondition(::System::String* strCondition) -> bool {
    ::ProjectZ::InGame::SaveLoad::ConditionNode* condition = ::ProjectZ::InGame::SaveLoad::SaveCondition::GetConditionNode(strCondition);
    return condition->Check();
}

auto ::ProjectZ::InGame::SaveLoad::SaveCondition::GetConditionNode(::System::String* strCondition) -> ::ProjectZ::InGame::SaveLoad::ConditionNode* {
    ::ProjectZ::InGame::SaveLoad::SaveCondition::BracketDictionary->Clear();
    (strCondition = ::ProjectZ::InGame::SaveLoad::SaveCondition::PreParse(strCondition));
    ::ProjectZ::InGame::SaveLoad::ConditionNode* node = ::ProjectZ::InGame::SaveLoad::SaveCondition::ParseCondition(strCondition);
    return ::ProjectZ::InGame::SaveLoad::SaveCondition::PostParse(node);
}

auto ::ProjectZ::InGame::SaveLoad::SaveCondition::PreParse(::System::String* strCondition) -> ::System::String* {
    while (strCondition->Contains(__S(3566)))
    {
        int32_t indexOpen = strCondition->IndexOf((char16_t)40);
        int32_t indexClose = strCondition->IndexOf((char16_t)41);
        ::System::String* subString0 = strCondition->Substring((indexOpen + 1), ((indexClose - indexOpen) - 1));
        int32_t index_ = ::ProjectZ::InGame::SaveLoad::SaveCondition::BracketDictionary->get_Count();
        ::ProjectZ::InGame::SaveLoad::SaveCondition::BracketDictionary->Add(index_, subString0);
        (strCondition = strCondition->Remove(indexOpen, ((indexClose - indexOpen) + 1)));
        (strCondition = strCondition->Insert(indexOpen, ::System::String::Concat(__S(3567), ::System::ToStr(index_))));
    }
    return strCondition;
}

auto ::ProjectZ::InGame::SaveLoad::SaveCondition::ParseCondition(::System::String* strCondition) -> ::ProjectZ::InGame::SaveLoad::ConditionNode* {
    if (::System::String::IsNullOrEmpty(strCondition))
    {
        return (::System::gc_alloc<::ProjectZ::InGame::SaveLoad::ConditionNode>())->__ctor();
    }
    if (strCondition->Contains(__S(9)))
    {
        ::System::Array<::System::String*>* subString = strCondition->Split(::System::Array<char16_t>::Of({(char16_t)124}), 2);
        ::ProjectZ::InGame::SaveLoad::CNodeOr* condition = (::System::gc_alloc<::ProjectZ::InGame::SaveLoad::CNodeOr>())->__ctor(::ProjectZ::InGame::SaveLoad::SaveCondition::ParseCondition(subString->at(0)), ::ProjectZ::InGame::SaveLoad::SaveCondition::ParseCondition(subString->at(1)));
        return static_cast<::ProjectZ::InGame::SaveLoad::ConditionNode*>(condition);
    }
    if (strCondition->Contains(__S(3568)))
    {
        ::System::Array<::System::String*>* subString = strCondition->Split(::System::Array<char16_t>::Of({(char16_t)38}), 2);
        ::ProjectZ::InGame::SaveLoad::CNodeAnd* condition = (::System::gc_alloc<::ProjectZ::InGame::SaveLoad::CNodeAnd>())->__ctor(::ProjectZ::InGame::SaveLoad::SaveCondition::ParseCondition(subString->at(0)), ::ProjectZ::InGame::SaveLoad::SaveCondition::ParseCondition(subString->at(1)));
        return static_cast<::ProjectZ::InGame::SaveLoad::ConditionNode*>(condition);
    }
    return static_cast<::ProjectZ::InGame::SaveLoad::ConditionNode*>((::System::gc_alloc<::ProjectZ::InGame::SaveLoad::CNode>())->__ctor(strCondition->Replace(__S(3569), __S(0)), strCondition->Contains((char16_t)33)));
}

auto ::ProjectZ::InGame::SaveLoad::SaveCondition::PostParse(::ProjectZ::InGame::SaveLoad::ConditionNode* conditionNode) -> ::ProjectZ::InGame::SaveLoad::ConditionNode* {
    ::ProjectZ::InGame::SaveLoad::CNode* cNode{};
    if ((((cNode = dynamic_cast<::ProjectZ::InGame::SaveLoad::CNode*>(conditionNode)) != nullptr)))
    {
        if (cNode->SaveKey->Contains((char16_t)35))
        {
            int32_t index_ = ::System::Prim<int32_t>::Parse(cNode->SaveKey->Replace(__S(3567), __S(0)));
            (conditionNode = ::ProjectZ::InGame::SaveLoad::SaveCondition::ParseCondition(::ProjectZ::InGame::SaveLoad::SaveCondition::BracketDictionary->get_Item(index_)));
        }
    }
    ::ProjectZ::InGame::SaveLoad::CNode* nodeLeft{};
    if ((((nodeLeft = dynamic_cast<::ProjectZ::InGame::SaveLoad::CNode*>(conditionNode->Left)) != nullptr)))
    {
        if (nodeLeft->SaveKey->Contains((char16_t)35))
        {
            int32_t index_ = ::System::Prim<int32_t>::Parse(nodeLeft->SaveKey->Replace(__S(3567), __S(0)));
            (conditionNode->Left = ::ProjectZ::InGame::SaveLoad::SaveCondition::ParseCondition(::ProjectZ::InGame::SaveLoad::SaveCondition::BracketDictionary->get_Item(index_)));
        }
    }
    ::ProjectZ::InGame::SaveLoad::CNode* nodeRight{};
    if ((((nodeRight = dynamic_cast<::ProjectZ::InGame::SaveLoad::CNode*>(conditionNode->Right)) != nullptr)))
    {
        if (nodeRight->SaveKey->Contains((char16_t)35))
        {
            int32_t index_ = ::System::Prim<int32_t>::Parse(nodeRight->SaveKey->Replace(__S(3567), __S(0)));
            (conditionNode->Right = ::ProjectZ::InGame::SaveLoad::SaveCondition::ParseCondition(::ProjectZ::InGame::SaveLoad::SaveCondition::BracketDictionary->get_Item(index_)));
        }
    }
    if ((static_cast<::System::Object*>(conditionNode->Left) != static_cast<::System::Object*>(nullptr)))
    {
        (conditionNode->Left = ::ProjectZ::InGame::SaveLoad::SaveCondition::PostParse(conditionNode->Left));
    }
    if ((static_cast<::System::Object*>(conditionNode->Right) != static_cast<::System::Object*>(nullptr)))
    {
        (conditionNode->Right = ::ProjectZ::InGame::SaveLoad::SaveCondition::PostParse(conditionNode->Right));
    }
    return conditionNode;
}

auto ::ProjectZ::InGame::SaveLoad::ConditionNode::Check() -> bool {
    return false;
}

auto ::ProjectZ::InGame::SaveLoad::CNode::__ctor(::System::String* saveKey, bool negate) -> ::ProjectZ::InGame::SaveLoad::CNode* {
    this->::ProjectZ::InGame::SaveLoad::ConditionNode::__ctor();
    if (saveKey->Contains(__S(3570)))
    {
        ::System::Array<::System::String*>* split = saveKey->Split(__S(3570), static_cast<::System::StringSplitOptions>(0));
        (this->SaveKey = split->at(0));
        (this->Condition = split->at(1));
    }
    else
    {
        (this->SaveKey = saveKey);
        (this->Condition = __S(73));
    }
    (this->Negate = negate);
    return this;
}

auto ::ProjectZ::InGame::SaveLoad::CNode::Check() -> bool {
    return (bool)(this->Negate ^ ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s_s(this->SaveKey, __S(7)), this->Condition));
}

auto ::ProjectZ::InGame::SaveLoad::CNodeAnd::__ctor(::ProjectZ::InGame::SaveLoad::ConditionNode* left, ::ProjectZ::InGame::SaveLoad::ConditionNode* right) -> ::ProjectZ::InGame::SaveLoad::CNodeAnd* {
    this->::ProjectZ::InGame::SaveLoad::ConditionNode::__ctor();
    (this->Left = left);
    (this->Right = right);
    return this;
}

auto ::ProjectZ::InGame::SaveLoad::CNodeAnd::Check() -> bool {
    return (this->Left->Check() && this->Right->Check());
}

auto ::ProjectZ::InGame::SaveLoad::CNodeOr::__ctor(::ProjectZ::InGame::SaveLoad::ConditionNode* left, ::ProjectZ::InGame::SaveLoad::ConditionNode* right) -> ::ProjectZ::InGame::SaveLoad::CNodeOr* {
    this->::ProjectZ::InGame::SaveLoad::ConditionNode::__ctor();
    (this->Left = left);
    (this->Right = right);
    return this;
}

auto ::ProjectZ::InGame::SaveLoad::CNodeOr::Check() -> bool {
    return (this->Left->Check() || this->Right->Check());
}

// ---- GameSettings.cs
auto ::ProjectZ::InGame::Things::GameSettings::RestoreDefaults() -> void {
    (::ProjectZ::InGame::Things::GameSettings::MenuBorder = 0);
    (::ProjectZ::InGame::Things::GameSettings::ClassicSword = false);
    (::ProjectZ::InGame::Things::GameSettings::StoreSavePos = false);
    (::ProjectZ::InGame::Things::GameSettings::LastSavePos = 0);
    (::ProjectZ::InGame::Things::GameSettings::Autosave = true);
    (::ProjectZ::InGame::Things::GameSettings::ItemsOnRight = false);
    (::ProjectZ::InGame::Things::GameSettings::HideAchievement = false);
    (::ProjectZ::InGame::Things::GameSettings::StreamAssets = false);
    (::ProjectZ::InGame::Things::GameSettings::ThreadMapLoad = ::ProjectZ::Game1::get_UserDataPaths()->get_DefaultMapThreadLoad());
    (::ProjectZ::InGame::Things::GameSettings::MapTeleport = 0);
    (::ProjectZ::InGame::Things::GameSettings::VarWidthFont = false);
    (::ProjectZ::InGame::Things::GameSettings::NoHelperText = false);
    (::ProjectZ::InGame::Things::GameSettings::DialogSkip = false);
    (::ProjectZ::InGame::Things::GameSettings::Uncensored = false);
    (::ProjectZ::InGame::Things::GameSettings::Unmissables = false);
    (::ProjectZ::InGame::Things::GameSettings::PhotosColor = false);
    (::ProjectZ::InGame::Things::GameSettings::NoAnimalDamage = false);
    (::ProjectZ::InGame::Things::GameSettings::CameraMode = 0);
    (::ProjectZ::InGame::Things::GameSettings::ModernFogEnabled = true);
    (::ProjectZ::InGame::Things::GameSettings::ModernFogDungeon = true);
    (::ProjectZ::InGame::Things::GameSettings::ModernFogSharp = 0.25f);
    (::ProjectZ::InGame::Things::GameSettings::ModernFogOpacity = 0.95f);
    (::ProjectZ::InGame::Things::GameSettings::ModernFogFade = 250);
    (::ProjectZ::InGame::Things::GameSettings::ClassicBorder = 1);
    (::ProjectZ::InGame::Things::GameSettings::ClassicAlpha = 1.0f);
    (::ProjectZ::InGame::Things::GameSettings::ClassicBias = 1);
    (::ProjectZ::InGame::Things::GameSettings::ClassicScrolling = true);
    (::ProjectZ::InGame::Things::GameSettings::ClassicScaling = true);
    (::ProjectZ::InGame::Things::GameSettings::ClassicItemDrop = false);
    (::ProjectZ::InGame::Things::GameSettings::CameraLock = true);
    (::ProjectZ::InGame::Things::GameSettings::SmoothCamera = true);
    (::ProjectZ::InGame::Things::GameSettings::ClassicOverworld = false);
    (::ProjectZ::InGame::Things::GameSettings::ClassicHouses = false);
    (::ProjectZ::InGame::Things::GameSettings::ClassicCaves = false);
    (::ProjectZ::InGame::Things::GameSettings::ClassicDungeons = false);
    (::ProjectZ::InGame::Things::GameSettings::ClassicCastle = false);
    (::ProjectZ::InGame::Things::GameSettings::ClassicEgg = false);
    (::ProjectZ::InGame::Things::GameSettings::Classic2DMaps = false);
    (::ProjectZ::InGame::Things::GameSettings::ClassicBosses = false);
    (::ProjectZ::InGame::Things::GameSettings::GameScale = (::ProjectZ::Game1::MaxGameScale + 1));
    (::ProjectZ::InGame::Things::GameSettings::UiScale = 11);
    (::ProjectZ::InGame::Things::GameSettings::ScreenMode = 0);
    (::ProjectZ::InGame::Things::GameSettings::VerticalSync = true);
    (::ProjectZ::InGame::Things::GameSettings::DisableUiBlur = true); // 3DS port (hand edit): no UI blur
    (::ProjectZ::InGame::Things::GameSettings::PixelSnapping = false);
    (::ProjectZ::InGame::Things::GameSettings::PixelGrid = false);
    (::ProjectZ::InGame::Things::GameSettings::EpilepsySafe = false);
    (::ProjectZ::InGame::Things::GameSettings::ColorCorrection = false);
    (::ProjectZ::InGame::Things::GameSettings::EnableShadows = true);
    (::ProjectZ::InGame::Things::GameSettings::FogEffects = true);
    (::ProjectZ::InGame::Things::GameSettings::GlobalLights = true);
    (::ProjectZ::InGame::Things::GameSettings::ObjectLights = true);
    (::ProjectZ::InGame::Things::GameSettings::ScreenShake = true);
    (::ProjectZ::InGame::Things::GameSettings::ExScreenShake = false);
    (::ProjectZ::InGame::Things::GameSettings::ClassicSprites = false);
    (::ProjectZ::InGame::Things::GameSettings::ClassicMusic = false);
    (::ProjectZ::InGame::Things::GameSettings::MuteInactive = true);
    (::ProjectZ::InGame::Things::GameSettings::HeartBeep = true);
    (::ProjectZ::InGame::Things::GameSettings::MutePowerups = false);
    (::ProjectZ::InGame::Things::GameSettings::MuteAchievement = false);
    (::ProjectZ::InGame::Things::GameSettings::DeadZone = 0.1f);
    (::ProjectZ::InGame::Things::GameSettings::Controller = __S(48));
    (::ProjectZ::InGame::Things::GameSettings::TriggersScale = false);
    (::ProjectZ::InGame::Things::GameSettings::SixButtons = false);
    (::ProjectZ::InGame::Things::GameSettings::SwapButtons = false);
    (::ProjectZ::InGame::Things::GameSettings::OldMovement = false);
    (::ProjectZ::InGame::Things::GameSettings::DigitalAnalog = false);
    (::ProjectZ::InGame::Things::GameSettings::TouchGridSize = 20);
    (::ProjectZ::InGame::Things::GameSettings::TouchControls = 1);
    (::ProjectZ::InGame::Things::GameSettings::TouchMovement = 0);
    (::ProjectZ::InGame::Things::GameSettings::TouchOpacity = 60);
    (::ProjectZ::InGame::Things::GameSettings::ShadowOpacity = 15);
    (::ProjectZ::InGame::Things::GameSettings::TouchScaling = 7);
    (::ProjectZ::InGame::Things::GameSettings::TouchSticks = false);
    ::ProjectZ::InGame::Things::GameSettings::TouchLayout->Clear();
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
    (::ProjectZ::InGame::Things::GameSettings::ChInvincibility = false);
    (::ProjectZ::InGame::Things::GameSettings::ChInfinRupees = false);
    (::ProjectZ::InGame::Things::GameSettings::ChInfinPowder = false);
    (::ProjectZ::InGame::Things::GameSettings::ChInfinBombs = false);
    (::ProjectZ::InGame::Things::GameSettings::ChInfinArrows = false);
    (::ProjectZ::InGame::Things::GameSettings::ChNoClipping = false);
    (::ProjectZ::InGame::Things::GameSettings::ChOneHitKills = false);
    (::ProjectZ::InGame::Things::GameSettings::ChGiveAllItems = false);
}

auto ::ProjectZ::InGame::Things::GameSettings::get_MusicVolume() -> int32_t {
    return ::ProjectZ::InGame::Things::GameSettings::_musicVolume;
}

void ::ProjectZ::InGame::Things::GameSettings::set_MusicVolume(int32_t value) {
    (::ProjectZ::InGame::Things::GameSettings::_musicVolume = value);
    { auto __t1 = ::ProjectZ::Game1::AudioManager; if (__t1 != nullptr) { __t1->SetMusicVolume((static_cast<float>(value) / 100.0f)); } };
}

auto ::ProjectZ::InGame::Things::GameSettings::get_EffectVolume() -> int32_t {
    return ::ProjectZ::InGame::Things::GameSettings::_effectVolume;
}

void ::ProjectZ::InGame::Things::GameSettings::set_EffectVolume(int32_t value) {
    (::ProjectZ::InGame::Things::GameSettings::_effectVolume = value);
}


// Generated. Do not edit.
#include "types_impl.h"
// ---- UiRectangle.cs
auto ::ProjectZ::Base::UI::UiRectangle::__ctor(::Microsoft::Xna::Framework::Rectangle rectangle, ::System::String* elementId, ::System::String* screen, ::Microsoft::Xna::Framework::Color color, ::Microsoft::Xna::Framework::Color blurColor, ::System::Delegate<void(::ProjectZ::Base::UI::UiElement*)>* update) -> ::ProjectZ::Base::UI::UiRectangle* {
    this->Radius = 0.0f;
    this->::ProjectZ::Base::UI::UiElement::__ctor(elementId, screen);
    (this->BlurColor = blurColor);
    (this->Rectangle = rectangle);
    (this->UpdateFunction = update);
    (this->BackgroundColor = color);
    return this;
}

auto ::ProjectZ::Base::UI::UiRectangle::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
}

auto ::ProjectZ::Base::UI::UiRectangle::DrawBlur(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    if ((static_cast<int32_t>((this->BackgroundColor).get_A()) <= 0))
    {
        return;
    }
    ::Microsoft::Xna::Framework::Color drawColor = ((::ProjectZ::InGame::Things::GameSettings::DisableUiBlur && this->IsHudElement) ? ::ProjectZ::Base::UI::UiRectangle::OpaqueHudColor : this->BackgroundColor);
    float radiusPx = (this->Radius * static_cast<float>(::ProjectZ::Game1::UiScale));
    ::ProjectZ::InGame::Graphics::Resources::RoundedCornerBlurEffect->get_Parameters()->get_Item(__S(10))->SetValue((this->BlurColor).ToVector4());
    { auto __t1 = ::ProjectZ::InGame::Graphics::Resources::RoundedCornerBlurEffect->get_Parameters()->get_Item(__S(11)); if (__t1 != nullptr) { __t1->SetValue((this->Rectangle).Width); } };
    { auto __t2 = ::ProjectZ::InGame::Graphics::Resources::RoundedCornerBlurEffect->get_Parameters()->get_Item(__S(12)); if (__t2 != nullptr) { __t2->SetValue((this->Rectangle).Height); } };
    { auto __t3 = ::ProjectZ::InGame::Graphics::Resources::RoundedCornerBlurEffect->get_Parameters()->get_Item(__S(13)); if (__t3 != nullptr) { __t3->SetValue(1.0f); } };
    { auto __t4 = ::ProjectZ::InGame::Graphics::Resources::RoundedCornerBlurEffect->get_Parameters()->get_Item(__S(14)); if (__t4 != nullptr) { __t4->SetValue(radiusPx); } };
    if ((::ProjectZ::InGame::Things::GameSettings::DisableUiBlur && this->IsHudElement) && (this->Rectangle).Width > 2 && (this->Rectangle).Height > 2)
    {
        // 3DS port (hand edit): flat parchment HUD panel with a 1 px solid DARK border.
        spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprWhite, this->Rectangle, ::Microsoft::Xna::Framework::Color(58, 34, 28));
        spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprWhite, ::Microsoft::Xna::Framework::Rectangle((this->Rectangle).X + 1, (this->Rectangle).Y + 1, (this->Rectangle).Width - 2, (this->Rectangle).Height - 2), drawColor);
        return;
    }
    spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprWhite, this->Rectangle, drawColor);
}

// ---- ButtonMapper.cs
auto ::ProjectZ::InGame::Controls::ButtonMapper::__ctor(::System::Array<::Microsoft::Xna::Framework::Input::Keys>* keys, ::System::Array<::Microsoft::Xna::Framework::Input::Buttons>* buttons) -> ::ProjectZ::InGame::Controls::ButtonMapper* {
    (this->Keys = keys);
    (this->Buttons = buttons);
    return this;
}

// ---- ControlHandler.cs
auto ::ProjectZ::InGame::Controls::ControlHandler::Initialize() -> void {
    ::System::String* modFile = ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::get_PathLAHDMods(), __S(631));
    ::ProjectZ::InGame::Things::ModFile::ParseStatic(modFile, ::System::TypeOf<::ProjectZ::InGame::Controls::ControlHandler>());
    ::ProjectZ::InGame::Controls::ControlHandler::SetControlStyle1();
    (::ProjectZ::InGame::Controls::ControlHandler::ControllerNames = ::System::Array<::System::String*>::Of({__S(48), __S(49), __S(50)}));
    // 3DS port (hand edit): the "Nintendo" row is A,B,X,Y in XNA order instead of the PC's swapped
    // B,A,Y,X, because plat maps the 3DS buttons to the XNA button of the SAME NAME (KEY_A -> Buttons.A),
    // not by position like SDL does for a Switch pad.
    (::ProjectZ::InGame::Controls::ControlHandler::ControllerLabels = ::System::Array2<::System::String*>::Of({{__S(17), __S(622), __S(623), __S(624), __S(632), __S(633), __S(634), __S(635), __S(629), __S(630)}, {__S(17), __S(622), __S(623), __S(624), __S(636), __S(637), __S(638), __S(639), __S(640), __S(630)}, {__S(641), __S(642), __S(643), __S(644), __S(645), __S(646), __S(647), __S(648), __S(649), __S(650)}}));
    ::ProjectZ::InGame::Controls::ControlHandler::SetControllerIndex(); // 3DS port (hand edit): default to Nintendo even without a settings file
}

auto ::ProjectZ::InGame::Controls::ControlHandler::SetControllerIndex() -> void {
    // 3DS port (hand edit): the console has one built-in pad, always labelled as Nintendo.
    (::ProjectZ::InGame::Things::GameSettings::Controller = ::ProjectZ::InGame::Controls::ControlHandler::ControllerNames->at(1));
    (::ProjectZ::InGame::Controls::ControlHandler::ControllerIndex = ::System::ArrayBase::IndexOf<::System::String*>(::ProjectZ::InGame::Controls::ControlHandler::ControllerNames, ::ProjectZ::InGame::Things::GameSettings::Controller));
}

auto ::ProjectZ::InGame::Controls::ControlHandler::GetButtonName(::Microsoft::Xna::Framework::Input::Buttons button) -> ::System::String* {
    ::System::String* buttonName = ::System::Obj_ToString(button);
    int32_t index_{};
    return (::ProjectZ::InGame::Controls::ControlHandler::ButtonIndexMap->TryGetValue(buttonName, index_) ? ::ProjectZ::InGame::Controls::ControlHandler::ControllerLabels->at(::ProjectZ::InGame::Controls::ControlHandler::ControllerIndex, index_) : buttonName);
}

auto ::ProjectZ::InGame::Controls::ControlHandler::SetControlStyle1() -> void {
    ::ProjectZ::InGame::Controls::ControlHandler::ButtonDictionary->Clear();
    ::ProjectZ::InGame::Controls::ControlHandler::ButtonDictionary->Add(::ProjectZ::InGame::Controls::CButtons::Up, (::System::gc_alloc<::ProjectZ::InGame::Controls::ButtonMapper>())->__ctor(::System::Array<::Microsoft::Xna::Framework::Input::Keys>::Of({static_cast<::Microsoft::Xna::Framework::Input::Keys>(38)}), ::System::Array<::Microsoft::Xna::Framework::Input::Buttons>::Of({static_cast<::Microsoft::Xna::Framework::Input::Buttons>(1)})));
    ::ProjectZ::InGame::Controls::ControlHandler::ButtonDictionary->Add(::ProjectZ::InGame::Controls::CButtons::Down, (::System::gc_alloc<::ProjectZ::InGame::Controls::ButtonMapper>())->__ctor(::System::Array<::Microsoft::Xna::Framework::Input::Keys>::Of({static_cast<::Microsoft::Xna::Framework::Input::Keys>(40)}), ::System::Array<::Microsoft::Xna::Framework::Input::Buttons>::Of({static_cast<::Microsoft::Xna::Framework::Input::Buttons>(2)})));
    ::ProjectZ::InGame::Controls::ControlHandler::ButtonDictionary->Add(::ProjectZ::InGame::Controls::CButtons::Left, (::System::gc_alloc<::ProjectZ::InGame::Controls::ButtonMapper>())->__ctor(::System::Array<::Microsoft::Xna::Framework::Input::Keys>::Of({static_cast<::Microsoft::Xna::Framework::Input::Keys>(37)}), ::System::Array<::Microsoft::Xna::Framework::Input::Buttons>::Of({static_cast<::Microsoft::Xna::Framework::Input::Buttons>(4)})));
    ::ProjectZ::InGame::Controls::ControlHandler::ButtonDictionary->Add(::ProjectZ::InGame::Controls::CButtons::Right, (::System::gc_alloc<::ProjectZ::InGame::Controls::ButtonMapper>())->__ctor(::System::Array<::Microsoft::Xna::Framework::Input::Keys>::Of({static_cast<::Microsoft::Xna::Framework::Input::Keys>(39)}), ::System::Array<::Microsoft::Xna::Framework::Input::Buttons>::Of({static_cast<::Microsoft::Xna::Framework::Input::Buttons>(8)})));
    ::ProjectZ::InGame::Controls::ControlHandler::ButtonDictionary->Add(::ProjectZ::InGame::Controls::CButtons::A, (::System::gc_alloc<::ProjectZ::InGame::Controls::ButtonMapper>())->__ctor(::System::Array<::Microsoft::Xna::Framework::Input::Keys>::Of({static_cast<::Microsoft::Xna::Framework::Input::Keys>(88)}), ::System::Array<::Microsoft::Xna::Framework::Input::Buttons>::Of({static_cast<::Microsoft::Xna::Framework::Input::Buttons>(4096)})));
    ::ProjectZ::InGame::Controls::ControlHandler::ButtonDictionary->Add(::ProjectZ::InGame::Controls::CButtons::B, (::System::gc_alloc<::ProjectZ::InGame::Controls::ButtonMapper>())->__ctor(::System::Array<::Microsoft::Xna::Framework::Input::Keys>::Of({static_cast<::Microsoft::Xna::Framework::Input::Keys>(67)}), ::System::Array<::Microsoft::Xna::Framework::Input::Buttons>::Of({static_cast<::Microsoft::Xna::Framework::Input::Buttons>(8192)})));
    ::ProjectZ::InGame::Controls::ControlHandler::ButtonDictionary->Add(::ProjectZ::InGame::Controls::CButtons::X, (::System::gc_alloc<::ProjectZ::InGame::Controls::ButtonMapper>())->__ctor(::System::Array<::Microsoft::Xna::Framework::Input::Keys>::Of({static_cast<::Microsoft::Xna::Framework::Input::Keys>(90)}), ::System::Array<::Microsoft::Xna::Framework::Input::Buttons>::Of({static_cast<::Microsoft::Xna::Framework::Input::Buttons>(16384)})));
    ::ProjectZ::InGame::Controls::ControlHandler::ButtonDictionary->Add(::ProjectZ::InGame::Controls::CButtons::Y, (::System::gc_alloc<::ProjectZ::InGame::Controls::ButtonMapper>())->__ctor(::System::Array<::Microsoft::Xna::Framework::Input::Keys>::Of({static_cast<::Microsoft::Xna::Framework::Input::Keys>(83)}), ::System::Array<::Microsoft::Xna::Framework::Input::Buttons>::Of({static_cast<::Microsoft::Xna::Framework::Input::Buttons>(32768)})));
    ::ProjectZ::InGame::Controls::ControlHandler::ButtonDictionary->Add(::ProjectZ::InGame::Controls::CButtons::LB, (::System::gc_alloc<::ProjectZ::InGame::Controls::ButtonMapper>())->__ctor(::System::Array<::Microsoft::Xna::Framework::Input::Keys>::Of({static_cast<::Microsoft::Xna::Framework::Input::Keys>(65)}), ::System::Array<::Microsoft::Xna::Framework::Input::Buttons>::Of({static_cast<::Microsoft::Xna::Framework::Input::Buttons>(256)})));
    ::ProjectZ::InGame::Controls::ControlHandler::ButtonDictionary->Add(::ProjectZ::InGame::Controls::CButtons::RB, (::System::gc_alloc<::ProjectZ::InGame::Controls::ButtonMapper>())->__ctor(::System::Array<::Microsoft::Xna::Framework::Input::Keys>::Of({static_cast<::Microsoft::Xna::Framework::Input::Keys>(68)}), ::System::Array<::Microsoft::Xna::Framework::Input::Buttons>::Of({static_cast<::Microsoft::Xna::Framework::Input::Buttons>(512)})));
    ::ProjectZ::InGame::Controls::ControlHandler::ButtonDictionary->Add(::ProjectZ::InGame::Controls::CButtons::LT, (::System::gc_alloc<::ProjectZ::InGame::Controls::ButtonMapper>())->__ctor(::System::Array<::Microsoft::Xna::Framework::Input::Keys>::Of({static_cast<::Microsoft::Xna::Framework::Input::Keys>(81)}), ::System::Array<::Microsoft::Xna::Framework::Input::Buttons>::Of({static_cast<::Microsoft::Xna::Framework::Input::Buttons>(8388608)})));
    ::ProjectZ::InGame::Controls::ControlHandler::ButtonDictionary->Add(::ProjectZ::InGame::Controls::CButtons::RT, (::System::gc_alloc<::ProjectZ::InGame::Controls::ButtonMapper>())->__ctor(::System::Array<::Microsoft::Xna::Framework::Input::Keys>::Of({static_cast<::Microsoft::Xna::Framework::Input::Keys>(87)}), ::System::Array<::Microsoft::Xna::Framework::Input::Buttons>::Of({static_cast<::Microsoft::Xna::Framework::Input::Buttons>(4194304)})));
    ::ProjectZ::InGame::Controls::ControlHandler::ButtonDictionary->Add(::ProjectZ::InGame::Controls::CButtons::Select, (::System::gc_alloc<::ProjectZ::InGame::Controls::ButtonMapper>())->__ctor(::System::Array<::Microsoft::Xna::Framework::Input::Keys>::Of({static_cast<::Microsoft::Xna::Framework::Input::Keys>(32)}), ::System::Array<::Microsoft::Xna::Framework::Input::Buttons>::Of({static_cast<::Microsoft::Xna::Framework::Input::Buttons>(32)})));
    ::ProjectZ::InGame::Controls::ControlHandler::ButtonDictionary->Add(::ProjectZ::InGame::Controls::CButtons::Start, (::System::gc_alloc<::ProjectZ::InGame::Controls::ButtonMapper>())->__ctor(::System::Array<::Microsoft::Xna::Framework::Input::Keys>::Of({static_cast<::Microsoft::Xna::Framework::Input::Keys>(13)}), ::System::Array<::Microsoft::Xna::Framework::Input::Buttons>::Of({static_cast<::Microsoft::Xna::Framework::Input::Buttons>(16)})));
    ::ProjectZ::InGame::Controls::ControlHandler::ButtonDictionary->Add(::ProjectZ::InGame::Controls::CButtons::LS, (::System::gc_alloc<::ProjectZ::InGame::Controls::ButtonMapper>())->__ctor(::System::Array<::Microsoft::Xna::Framework::Input::Keys>::Of({static_cast<::Microsoft::Xna::Framework::Input::Keys>(69)}), ::System::Array<::Microsoft::Xna::Framework::Input::Buttons>::Of({static_cast<::Microsoft::Xna::Framework::Input::Buttons>(64)})));
    ::ProjectZ::InGame::Controls::ControlHandler::ButtonDictionary->Add(::ProjectZ::InGame::Controls::CButtons::RS, (::System::gc_alloc<::ProjectZ::InGame::Controls::ButtonMapper>())->__ctor(::System::Array<::Microsoft::Xna::Framework::Input::Keys>::Of({static_cast<::Microsoft::Xna::Framework::Input::Keys>(82)}), ::System::Array<::Microsoft::Xna::Framework::Input::Buttons>::Of({static_cast<::Microsoft::Xna::Framework::Input::Buttons>(128)})));
    ::ProjectZ::InGame::Controls::ControlHandler::SetConfirmCancelButtons();
}

auto ::ProjectZ::InGame::Controls::ControlHandler::SetControlStyle2() -> void {
    ::ProjectZ::InGame::Controls::ControlHandler::ButtonDictionary->Clear();
    ::ProjectZ::InGame::Controls::ControlHandler::ButtonDictionary->Add(::ProjectZ::InGame::Controls::CButtons::Up, (::System::gc_alloc<::ProjectZ::InGame::Controls::ButtonMapper>())->__ctor(::System::Array<::Microsoft::Xna::Framework::Input::Keys>::Of({static_cast<::Microsoft::Xna::Framework::Input::Keys>(87)}), ::System::Array<::Microsoft::Xna::Framework::Input::Buttons>::Of({static_cast<::Microsoft::Xna::Framework::Input::Buttons>(1)})));
    ::ProjectZ::InGame::Controls::ControlHandler::ButtonDictionary->Add(::ProjectZ::InGame::Controls::CButtons::Down, (::System::gc_alloc<::ProjectZ::InGame::Controls::ButtonMapper>())->__ctor(::System::Array<::Microsoft::Xna::Framework::Input::Keys>::Of({static_cast<::Microsoft::Xna::Framework::Input::Keys>(83)}), ::System::Array<::Microsoft::Xna::Framework::Input::Buttons>::Of({static_cast<::Microsoft::Xna::Framework::Input::Buttons>(2)})));
    ::ProjectZ::InGame::Controls::ControlHandler::ButtonDictionary->Add(::ProjectZ::InGame::Controls::CButtons::Left, (::System::gc_alloc<::ProjectZ::InGame::Controls::ButtonMapper>())->__ctor(::System::Array<::Microsoft::Xna::Framework::Input::Keys>::Of({static_cast<::Microsoft::Xna::Framework::Input::Keys>(65)}), ::System::Array<::Microsoft::Xna::Framework::Input::Buttons>::Of({static_cast<::Microsoft::Xna::Framework::Input::Buttons>(4)})));
    ::ProjectZ::InGame::Controls::ControlHandler::ButtonDictionary->Add(::ProjectZ::InGame::Controls::CButtons::Right, (::System::gc_alloc<::ProjectZ::InGame::Controls::ButtonMapper>())->__ctor(::System::Array<::Microsoft::Xna::Framework::Input::Keys>::Of({static_cast<::Microsoft::Xna::Framework::Input::Keys>(68)}), ::System::Array<::Microsoft::Xna::Framework::Input::Buttons>::Of({static_cast<::Microsoft::Xna::Framework::Input::Buttons>(8)})));
    ::ProjectZ::InGame::Controls::ControlHandler::ButtonDictionary->Add(::ProjectZ::InGame::Controls::CButtons::A, (::System::gc_alloc<::ProjectZ::InGame::Controls::ButtonMapper>())->__ctor(::System::Array<::Microsoft::Xna::Framework::Input::Keys>::Of({static_cast<::Microsoft::Xna::Framework::Input::Keys>(97)}), ::System::Array<::Microsoft::Xna::Framework::Input::Buttons>::Of({static_cast<::Microsoft::Xna::Framework::Input::Buttons>(4096)})));
    ::ProjectZ::InGame::Controls::ControlHandler::ButtonDictionary->Add(::ProjectZ::InGame::Controls::CButtons::B, (::System::gc_alloc<::ProjectZ::InGame::Controls::ButtonMapper>())->__ctor(::System::Array<::Microsoft::Xna::Framework::Input::Keys>::Of({static_cast<::Microsoft::Xna::Framework::Input::Keys>(98)}), ::System::Array<::Microsoft::Xna::Framework::Input::Buttons>::Of({static_cast<::Microsoft::Xna::Framework::Input::Buttons>(8192)})));
    ::ProjectZ::InGame::Controls::ControlHandler::ButtonDictionary->Add(::ProjectZ::InGame::Controls::CButtons::X, (::System::gc_alloc<::ProjectZ::InGame::Controls::ButtonMapper>())->__ctor(::System::Array<::Microsoft::Xna::Framework::Input::Keys>::Of({static_cast<::Microsoft::Xna::Framework::Input::Keys>(100)}), ::System::Array<::Microsoft::Xna::Framework::Input::Buttons>::Of({static_cast<::Microsoft::Xna::Framework::Input::Buttons>(16384)})));
    ::ProjectZ::InGame::Controls::ControlHandler::ButtonDictionary->Add(::ProjectZ::InGame::Controls::CButtons::Y, (::System::gc_alloc<::ProjectZ::InGame::Controls::ButtonMapper>())->__ctor(::System::Array<::Microsoft::Xna::Framework::Input::Keys>::Of({static_cast<::Microsoft::Xna::Framework::Input::Keys>(101)}), ::System::Array<::Microsoft::Xna::Framework::Input::Buttons>::Of({static_cast<::Microsoft::Xna::Framework::Input::Buttons>(32768)})));
    ::ProjectZ::InGame::Controls::ControlHandler::ButtonDictionary->Add(::ProjectZ::InGame::Controls::CButtons::LB, (::System::gc_alloc<::ProjectZ::InGame::Controls::ButtonMapper>())->__ctor(::System::Array<::Microsoft::Xna::Framework::Input::Keys>::Of({static_cast<::Microsoft::Xna::Framework::Input::Keys>(103)}), ::System::Array<::Microsoft::Xna::Framework::Input::Buttons>::Of({static_cast<::Microsoft::Xna::Framework::Input::Buttons>(256)})));
    ::ProjectZ::InGame::Controls::ControlHandler::ButtonDictionary->Add(::ProjectZ::InGame::Controls::CButtons::RB, (::System::gc_alloc<::ProjectZ::InGame::Controls::ButtonMapper>())->__ctor(::System::Array<::Microsoft::Xna::Framework::Input::Keys>::Of({static_cast<::Microsoft::Xna::Framework::Input::Keys>(104)}), ::System::Array<::Microsoft::Xna::Framework::Input::Buttons>::Of({static_cast<::Microsoft::Xna::Framework::Input::Buttons>(512)})));
    ::ProjectZ::InGame::Controls::ControlHandler::ButtonDictionary->Add(::ProjectZ::InGame::Controls::CButtons::LT, (::System::gc_alloc<::ProjectZ::InGame::Controls::ButtonMapper>())->__ctor(::System::Array<::Microsoft::Xna::Framework::Input::Keys>::Of({static_cast<::Microsoft::Xna::Framework::Input::Keys>(105)}), ::System::Array<::Microsoft::Xna::Framework::Input::Buttons>::Of({static_cast<::Microsoft::Xna::Framework::Input::Buttons>(8388608)})));
    ::ProjectZ::InGame::Controls::ControlHandler::ButtonDictionary->Add(::ProjectZ::InGame::Controls::CButtons::RT, (::System::gc_alloc<::ProjectZ::InGame::Controls::ButtonMapper>())->__ctor(::System::Array<::Microsoft::Xna::Framework::Input::Keys>::Of({static_cast<::Microsoft::Xna::Framework::Input::Keys>(102)}), ::System::Array<::Microsoft::Xna::Framework::Input::Buttons>::Of({static_cast<::Microsoft::Xna::Framework::Input::Buttons>(4194304)})));
    ::ProjectZ::InGame::Controls::ControlHandler::ButtonDictionary->Add(::ProjectZ::InGame::Controls::CButtons::Select, (::System::gc_alloc<::ProjectZ::InGame::Controls::ButtonMapper>())->__ctor(::System::Array<::Microsoft::Xna::Framework::Input::Keys>::Of({static_cast<::Microsoft::Xna::Framework::Input::Keys>(32)}), ::System::Array<::Microsoft::Xna::Framework::Input::Buttons>::Of({static_cast<::Microsoft::Xna::Framework::Input::Buttons>(32)})));
    ::ProjectZ::InGame::Controls::ControlHandler::ButtonDictionary->Add(::ProjectZ::InGame::Controls::CButtons::Start, (::System::gc_alloc<::ProjectZ::InGame::Controls::ButtonMapper>())->__ctor(::System::Array<::Microsoft::Xna::Framework::Input::Keys>::Of({static_cast<::Microsoft::Xna::Framework::Input::Keys>(13)}), ::System::Array<::Microsoft::Xna::Framework::Input::Buttons>::Of({static_cast<::Microsoft::Xna::Framework::Input::Buttons>(16)})));
    ::ProjectZ::InGame::Controls::ControlHandler::ButtonDictionary->Add(::ProjectZ::InGame::Controls::CButtons::LS, (::System::gc_alloc<::ProjectZ::InGame::Controls::ButtonMapper>())->__ctor(::System::Array<::Microsoft::Xna::Framework::Input::Keys>::Of({static_cast<::Microsoft::Xna::Framework::Input::Keys>(96)}), ::System::Array<::Microsoft::Xna::Framework::Input::Buttons>::Of({static_cast<::Microsoft::Xna::Framework::Input::Buttons>(64)})));
    ::ProjectZ::InGame::Controls::ControlHandler::ButtonDictionary->Add(::ProjectZ::InGame::Controls::CButtons::RS, (::System::gc_alloc<::ProjectZ::InGame::Controls::ButtonMapper>())->__ctor(::System::Array<::Microsoft::Xna::Framework::Input::Keys>::Of({static_cast<::Microsoft::Xna::Framework::Input::Keys>(110)}), ::System::Array<::Microsoft::Xna::Framework::Input::Buttons>::Of({static_cast<::Microsoft::Xna::Framework::Input::Buttons>(128)})));
    ::ProjectZ::InGame::Controls::ControlHandler::SetConfirmCancelButtons();
}

auto ::ProjectZ::InGame::Controls::ControlHandler::SaveButtonMaps(::ProjectZ::InGame::SaveLoad::SaveManager* saveManager) -> void {
    for (::System::Collections::Generic::KeyValuePair<::ProjectZ::InGame::Controls::CButtons, ::ProjectZ::InGame::Controls::ButtonMapper*> buttonMap : ::System::iter(*(::ProjectZ::InGame::Controls::ControlHandler::ButtonDictionary)))
    {
        {
            int32_t i = 0;
            for (; (i < (buttonMap).get_Value()->Keys->get_Length()); (i++))
            {
                saveManager->SetInt(::System::String::Concat(::System::String::Concat(::System::String::Concat(__S(651), ::System::ToStr((buttonMap).get_Key())), __S(652)), ::System::ToStr(i)), static_cast<int32_t>((buttonMap).get_Value()->Keys->at(i)));
            }
        }
        {
            int32_t i = 0;
            for (; (i < (buttonMap).get_Value()->Buttons->get_Length()); (i++))
            {
                saveManager->SetInt(::System::String::Concat(::System::String::Concat(::System::String::Concat(__S(651), ::System::ToStr((buttonMap).get_Key())), __S(653)), ::System::ToStr(i)), static_cast<int32_t>((buttonMap).get_Value()->Buttons->at(i)));
            }
        }
    }
}

auto ::ProjectZ::InGame::Controls::ControlHandler::LoadButtonMap(::ProjectZ::InGame::SaveLoad::SaveManager* saveManager) -> void {
    for (::System::Collections::Generic::KeyValuePair<::ProjectZ::InGame::Controls::CButtons, ::ProjectZ::InGame::Controls::ButtonMapper*> buttonMap : ::System::iter(*(::ProjectZ::InGame::Controls::ControlHandler::ButtonDictionary)))
    {
        int32_t index_ = 0;
        int32_t key = int32_t{};
        ::System::Collections::Generic::List<::Microsoft::Xna::Framework::Input::Keys>* keys = ::System::gc_new<::System::Collections::Generic::List<::Microsoft::Xna::Framework::Input::Keys>>();
        while (([&]() { auto __t1 = (key = saveManager->GetInt_s_i(::System::String::Concat(::System::String::Concat(::System::String::Concat(__S(651), ::System::ToStr((buttonMap).get_Key())), __S(652)), ::System::ToStr(index_)), -1)); auto __t2 = 0; return (__t1 >= __t2); }()))
        {
            keys->Add(static_cast<::Microsoft::Xna::Framework::Input::Keys>(key));
            (index_++);
        }
        if ((keys->get_Count() > 0))
        {
            ((buttonMap).get_Value()->Keys = keys->ToArray());
        }
        (index_ = 0);
        int32_t button = int32_t{};
        ::System::Collections::Generic::List<::Microsoft::Xna::Framework::Input::Buttons>* gamepadButtons = ::System::gc_new<::System::Collections::Generic::List<::Microsoft::Xna::Framework::Input::Buttons>>();
        while (([&]() { auto __t3 = (button = saveManager->GetInt_s_i(::System::String::Concat(::System::String::Concat(::System::String::Concat(__S(651), ::System::ToStr((buttonMap).get_Key())), __S(653)), ::System::ToStr(index_)), -1)); auto __t4 = 0; return (__t3 >= __t4); }()))
        {
            gamepadButtons->Add(static_cast<::Microsoft::Xna::Framework::Input::Buttons>(button));
            (index_++);
        }
        if ((gamepadButtons->get_Count() > 0))
        {
            ((buttonMap).get_Value()->Buttons = gamepadButtons->ToArray());
        }
    }
    ::ProjectZ::InGame::Controls::ControlHandler::SetConfirmCancelButtons();
}

auto ::ProjectZ::InGame::Controls::ControlHandler::SetConfirmCancelButtons() -> void {
    if (::ProjectZ::InGame::Things::GameSettings::SwapButtons)
    {
        (::ProjectZ::InGame::Controls::ControlHandler::ConfirmButton = ::ProjectZ::InGame::Controls::CButtons::B);
        (::ProjectZ::InGame::Controls::ControlHandler::CancelButton = ::ProjectZ::InGame::Controls::CButtons::A);
    }
    else
    {
        (::ProjectZ::InGame::Controls::ControlHandler::ConfirmButton = ::ProjectZ::InGame::Controls::CButtons::A);
        (::ProjectZ::InGame::Controls::ControlHandler::CancelButton = ::ProjectZ::InGame::Controls::CButtons::B);
    }
}

auto ::ProjectZ::InGame::Controls::ControlHandler::Update() -> void {
    if ((::ProjectZ::InGame::Controls::ControlHandler::_scrollCounter < 0.0f))
    {
        (::ProjectZ::InGame::Controls::ControlHandler::_scrollCounter += 125.0f);
    }
    (::ProjectZ::InGame::Controls::ControlHandler::_initDirection = (::ProjectZ::InGame::Controls::ControlHandler::_scrollCounter == 500.0f));
    ::Microsoft::Xna::Framework::Vector2 direction = ::ProjectZ::InGame::Controls::ControlHandler::GetMoveVector2();
    if (((direction).Length() != 0.0f))
    {
        (::ProjectZ::InGame::Controls::ControlHandler::_scrollCounter -= ::ProjectZ::Game1::DeltaTime);
    }
    else
    {
        (::ProjectZ::InGame::Controls::ControlHandler::_scrollCounter = 500.0f);
    }
    for (::System::Collections::Generic::KeyValuePair<::ProjectZ::InGame::Controls::CButtons, ::ProjectZ::InGame::Controls::ButtonMapper*> button : ::System::iter(*(::ProjectZ::InGame::Controls::ControlHandler::ButtonDictionary)))
    {
        {
            int32_t i = 0;
            for (; (i < (button).get_Value()->Keys->get_Length()); (i++))
            {
                if (::ProjectZ::Base::InputHandler::LastKeyDown((button).get_Value()->Keys->at(i)))
                {
                    (::ProjectZ::InGame::Controls::ControlHandler::LastKeyboardDown = true);
                }
            }
        }
    }
    for (::System::Collections::Generic::KeyValuePair<::ProjectZ::InGame::Controls::CButtons, ::ProjectZ::InGame::Controls::ButtonMapper*> button : ::System::iter(*(::ProjectZ::InGame::Controls::ControlHandler::ButtonDictionary)))
    {
        {
            int32_t i = 0;
            for (; (i < (button).get_Value()->Buttons->get_Length()); (i++))
            {
                if (::ProjectZ::Base::InputHandler::LastGamePadDown((button).get_Value()->Buttons->at(i)))
                {
                    (::ProjectZ::InGame::Controls::ControlHandler::LastKeyboardDown = false);
                }
            }
        }
    }
    (::ProjectZ::InGame::Controls::ControlHandler::DebugButtons = ::ProjectZ::InGame::Controls::CButtons::None);
}

auto ::ProjectZ::InGame::Controls::ControlHandler::Digitalize(::Microsoft::Xna::Framework::Vector2 vec) -> ::Microsoft::Xna::Framework::Vector2 {
    float ax = ::System::Math::Abs((vec).X);
    float ay = ::System::Math::Abs((vec).Y);
    float threshold = 0.35f;
    if ((ax > ay))
    {
        if (((ay / ax) >= threshold))
        {
            return ::Microsoft::Xna::Framework::Vector2(static_cast<float>(::System::Math::Sign((vec).X)), static_cast<float>(::System::Math::Sign((vec).Y)));
        }
        return ::Microsoft::Xna::Framework::Vector2(static_cast<float>(::System::Math::Sign((vec).X)), 0.0f);
    }
    else
    {
        if (((ax / ay) >= threshold))
        {
            return ::Microsoft::Xna::Framework::Vector2(static_cast<float>(::System::Math::Sign((vec).X)), static_cast<float>(::System::Math::Sign((vec).Y)));
        }
        return ::Microsoft::Xna::Framework::Vector2(0.0f, static_cast<float>(::System::Math::Sign((vec).Y)));
    }
}

auto ::ProjectZ::InGame::Controls::ControlHandler::GetMoveVector2() -> ::Microsoft::Xna::Framework::Vector2 {
    ::Microsoft::Xna::Framework::Vector2 vec = ::ProjectZ::InGame::Controls::ControlHandler::GetAnalogDirection();
    if (((vec != ::Microsoft::Xna::Framework::Vector2::get_Zero()) && ::ProjectZ::InGame::Things::GameSettings::DigitalAnalog))
    {
        (vec = ::ProjectZ::InGame::Controls::ControlHandler::Digitalize(vec));
    }
    if ((vec == ::Microsoft::Xna::Framework::Vector2::get_Zero()))
    {
        if (::ProjectZ::InGame::Controls::ControlHandler::ButtonDown(::ProjectZ::InGame::Controls::CButtons::Left))
        {
            ((vec).X = -1.0f);
        }
        else
        {
            if (::ProjectZ::InGame::Controls::ControlHandler::ButtonDown(::ProjectZ::InGame::Controls::CButtons::Right))
            {
                ((vec).X = 1.0f);
            }
        }
        if (::ProjectZ::InGame::Controls::ControlHandler::ButtonDown(::ProjectZ::InGame::Controls::CButtons::Up))
        {
            ((vec).Y = -1.0f);
        }
        else
        {
            if (::ProjectZ::InGame::Controls::ControlHandler::ButtonDown(::ProjectZ::InGame::Controls::CButtons::Down))
            {
                ((vec).Y = 1.0f);
            }
        }
    }
    return vec;
}

auto ::ProjectZ::InGame::Controls::ControlHandler::GetCameraVector2() -> ::Microsoft::Xna::Framework::Vector2 {
    ::Microsoft::Xna::Framework::Input::GamePadState st = ::ProjectZ::Base::InputHandler::get_GamePadState();
    ::Microsoft::Xna::Framework::Vector2 vec = ::Microsoft::Xna::Framework::Vector2((((st).get_ThumbSticks()).get_Right()).X, (-(((st).get_ThumbSticks()).get_Right()).Y));
    if (((::System::Math::Abs((vec).X) > ::ProjectZ::InGame::Things::GameSettings::DeadZone) || (::System::Math::Abs((vec).Y) > ::ProjectZ::InGame::Things::GameSettings::DeadZone)))
    {
        return vec;
    }
    ::Microsoft::Xna::Framework::Vector2 keyEventStick = ::ProjectZ::Game1::get_PlatformInput()->get_RightStick();
    if (((::System::Math::Abs((keyEventStick).X) > ::ProjectZ::InGame::Things::GameSettings::DeadZone) || (::System::Math::Abs((keyEventStick).Y) > ::ProjectZ::InGame::Things::GameSettings::DeadZone)))
    {
        return ::Microsoft::Xna::Framework::Vector2((keyEventStick).X, (keyEventStick).Y);
    }
    if (::ProjectZ::Game1::get_PlatformInput()->get_HasTouchInput())
    {
        ::Microsoft::Xna::Framework::Vector2 touchVec = ::ProjectZ::InGame::Controls::VirtualController::GetRightStickOutput();
        if ((touchVec != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
        {
            return touchVec;
        }
    }
    return ::Microsoft::Xna::Framework::Vector2::get_Zero();
}

auto ::ProjectZ::InGame::Controls::ControlHandler::GetAnalogDirection() -> ::Microsoft::Xna::Framework::Vector2 {
    ::Microsoft::Xna::Framework::Input::GamePadState st = ::ProjectZ::Base::InputHandler::get_GamePadState();
    ::Microsoft::Xna::Framework::Vector2 vec = ::Microsoft::Xna::Framework::Vector2((((st).get_ThumbSticks()).get_Left()).X, (-(((st).get_ThumbSticks()).get_Left()).Y));
    if (((::System::Math::Abs((vec).X) > ::ProjectZ::InGame::Things::GameSettings::DeadZone) || (::System::Math::Abs((vec).Y) > ::ProjectZ::InGame::Things::GameSettings::DeadZone)))
    {
        return vec;
    }
    if (::ProjectZ::Game1::get_PlatformInput()->get_HasTouchInput())
    {
        ::Microsoft::Xna::Framework::Vector2 touchVec = ::ProjectZ::InGame::Controls::VirtualController::GetLeftStickOutput();
        if ((touchVec != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
        {
            return touchVec;
        }
    }
    return ::Microsoft::Xna::Framework::Vector2::get_Zero();
}

auto ::ProjectZ::InGame::Controls::ControlHandler::LastButtonDown(::ProjectZ::InGame::Controls::CButtons button) -> bool {
    {
        int32_t i = 0;
        for (; (i < ::ProjectZ::InGame::Controls::ControlHandler::ButtonDictionary->get_Item(button)->Keys->get_Length()); (i++))
        {
            if (::ProjectZ::Base::InputHandler::LastKeyDown(::ProjectZ::InGame::Controls::ControlHandler::ButtonDictionary->get_Item(button)->Keys->at(i)))
            {
                return true;
            }
        }
    }
    {
        int32_t i = 0;
        for (; (i < ::ProjectZ::InGame::Controls::ControlHandler::ButtonDictionary->get_Item(button)->Buttons->get_Length()); (i++))
        {
            if (::ProjectZ::Base::InputHandler::LastGamePadDown(::ProjectZ::InGame::Controls::ControlHandler::ButtonDictionary->get_Item(button)->Buttons->at(i)))
            {
                return true;
            }
        }
    }
    return false;
}

auto ::ProjectZ::InGame::Controls::ControlHandler::ButtonDown(::ProjectZ::InGame::Controls::CButtons button) -> bool {
    ::Microsoft::Xna::Framework::Vector2 direction = ::ProjectZ::InGame::Controls::ControlHandler::GetAnalogDirection();
    if ((::ProjectZ::InGame::Controls::ControlHandler::_initDirection && (direction != ::Microsoft::Xna::Framework::Vector2::get_Zero())))
    {
        int32_t dir = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::GetDirection(direction, 3.926991f);
        if ((((((dir == 0) && (button == ::ProjectZ::InGame::Controls::CButtons::Left)) || ((dir == 1) && (button == ::ProjectZ::InGame::Controls::CButtons::Up))) || ((dir == 2) && (button == ::ProjectZ::InGame::Controls::CButtons::Right))) || ((dir == 3) && (button == ::ProjectZ::InGame::Controls::CButtons::Down))))
        {
            return true;
        }
    }
    {
        int32_t i = 0;
        for (; (i < ::ProjectZ::InGame::Controls::ControlHandler::ButtonDictionary->get_Item(button)->Keys->get_Length()); (i++))
        {
            if (::ProjectZ::Base::InputHandler::KeyDown(::ProjectZ::InGame::Controls::ControlHandler::ButtonDictionary->get_Item(button)->Keys->at(i)))
            {
                return true;
            }
        }
    }
    {
        int32_t i = 0;
        for (; (i < ::ProjectZ::InGame::Controls::ControlHandler::ButtonDictionary->get_Item(button)->Buttons->get_Length()); (i++))
        {
            if (::ProjectZ::Base::InputHandler::GamePadDown(::ProjectZ::InGame::Controls::ControlHandler::ButtonDictionary->get_Item(button)->Buttons->at(i)))
            {
                return true;
            }
        }
    }
    if ((::ProjectZ::Game1::get_PlatformInput()->get_HasTouchInput() && ::ProjectZ::InGame::Controls::VirtualController::ButtonDown(button)))
    {
        return true;
    }
    if (::ProjectZ::Game1::get_PlatformInput()->IsButtonDown(button))
    {
        return true;
    }
    return false;
}

auto ::ProjectZ::InGame::Controls::ControlHandler::ButtonPressed(::ProjectZ::InGame::Controls::CButtons button, bool controllerOnly) -> bool {
    ::Microsoft::Xna::Framework::Vector2 direction = ::ProjectZ::InGame::Controls::ControlHandler::GetAnalogDirection();
    if ((::ProjectZ::InGame::Controls::ControlHandler::_initDirection && (direction != ::Microsoft::Xna::Framework::Vector2::get_Zero())))
    {
        int32_t dir = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::GetDirection(direction, 3.926991f);
        if ((((((dir == 0) && (button == ::ProjectZ::InGame::Controls::CButtons::Left)) || ((dir == 1) && (button == ::ProjectZ::InGame::Controls::CButtons::Up))) || ((dir == 2) && (button == ::ProjectZ::InGame::Controls::CButtons::Right))) || ((dir == 3) && (button == ::ProjectZ::InGame::Controls::CButtons::Down))))
        {
            return true;
        }
    }
    if ((!controllerOnly))
    {
        {
            int32_t i = 0;
            for (; (i < ::ProjectZ::InGame::Controls::ControlHandler::ButtonDictionary->get_Item(button)->Keys->get_Length()); (i++))
            {
                if (::ProjectZ::Base::InputHandler::KeyPressed(::ProjectZ::InGame::Controls::ControlHandler::ButtonDictionary->get_Item(button)->Keys->at(i)))
                {
                    return true;
                }
            }
        }
    }
    {
        int32_t i = 0;
        for (; (i < ::ProjectZ::InGame::Controls::ControlHandler::ButtonDictionary->get_Item(button)->Buttons->get_Length()); (i++))
        {
            if (::ProjectZ::Base::InputHandler::GamePadPressed(::ProjectZ::InGame::Controls::ControlHandler::ButtonDictionary->get_Item(button)->Buttons->at(i)))
            {
                return true;
            }
        }
    }
    if (((::ProjectZ::InGame::Controls::ControlHandler::DebugButtons & button) != static_cast<::ProjectZ::InGame::Controls::CButtons>(0)))
    {
        return true;
    }
    if ((::ProjectZ::Game1::get_PlatformInput()->get_HasTouchInput() && ::ProjectZ::InGame::Controls::VirtualController::ButtonPressed(button)))
    {
        return true;
    }
    if (((button == ::ProjectZ::InGame::Controls::CButtons::Select) && ::ProjectZ::Base::InputHandler::PlatformSelectPressed()))
    {
        return true;
    }
    if (::ProjectZ::Game1::get_PlatformInput()->WasButtonPressed(button))
    {
        return true;
    }
    return false;
}

auto ::ProjectZ::InGame::Controls::ControlHandler::ButtonReleased(::ProjectZ::InGame::Controls::CButtons button) -> bool {
    ::Microsoft::Xna::Framework::Vector2 direction = ::ProjectZ::InGame::Controls::ControlHandler::GetAnalogDirection();
    if ((direction != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
    {
        int32_t dir = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::GetDirection(direction, 3.926991f);
        if ((((((dir == 0) && (button == ::ProjectZ::InGame::Controls::CButtons::Left)) || ((dir == 1) && (button == ::ProjectZ::InGame::Controls::CButtons::Up))) || ((dir == 2) && (button == ::ProjectZ::InGame::Controls::CButtons::Right))) || ((dir == 3) && (button == ::ProjectZ::InGame::Controls::CButtons::Down))))
        {
            return true;
        }
    }
    {
        int32_t i = 0;
        for (; (i < ::ProjectZ::InGame::Controls::ControlHandler::ButtonDictionary->get_Item(button)->Keys->get_Length()); (i++))
        {
            if (::ProjectZ::Base::InputHandler::KeyReleased(::ProjectZ::InGame::Controls::ControlHandler::ButtonDictionary->get_Item(button)->Keys->at(i)))
            {
                return true;
            }
        }
    }
    {
        int32_t i = 0;
        for (; (i < ::ProjectZ::InGame::Controls::ControlHandler::ButtonDictionary->get_Item(button)->Buttons->get_Length()); (i++))
        {
            if (::ProjectZ::Base::InputHandler::GamePadReleased(::ProjectZ::InGame::Controls::ControlHandler::ButtonDictionary->get_Item(button)->Buttons->at(i)))
            {
                return true;
            }
        }
    }
    if ((::ProjectZ::Game1::get_PlatformInput()->get_HasTouchInput() && ::ProjectZ::InGame::Controls::VirtualController::ButtonReleased(button)))
    {
        return true;
    }
    if (::ProjectZ::Game1::get_PlatformInput()->WasButtonReleased(button))
    {
        return true;
    }
    return false;
}

auto ::ProjectZ::InGame::Controls::ControlHandler::MenuButtonDown(::ProjectZ::InGame::Controls::CButtons button) -> bool {
    ::Microsoft::Xna::Framework::Vector2 direction = ::ProjectZ::InGame::Controls::ControlHandler::GetAnalogDirection();
    if ((direction != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
    {
        int32_t dir = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::GetDirection(direction, 3.926991f);
        if (((((((dir == 0) && (button == ::ProjectZ::InGame::Controls::CButtons::Left)) || ((dir == 1) && (button == ::ProjectZ::InGame::Controls::CButtons::Up))) || ((dir == 2) && (button == ::ProjectZ::InGame::Controls::CButtons::Right))) || ((dir == 3) && (button == ::ProjectZ::InGame::Controls::CButtons::Down))) && ((::ProjectZ::InGame::Controls::ControlHandler::_scrollCounter < 0.0f) || ::ProjectZ::InGame::Controls::ControlHandler::_initDirection)))
        {
            return true;
        }
    }
    return (::ProjectZ::InGame::Controls::ControlHandler::ButtonPressed(button, false) || (::ProjectZ::InGame::Controls::ControlHandler::ButtonDown(button) && (::ProjectZ::InGame::Controls::ControlHandler::_scrollCounter < 0.0f)));
}

auto ::ProjectZ::InGame::Controls::ControlHandler::TrendyButtonDown(::ProjectZ::InGame::Controls::CButtons button) -> bool {
    for (::Microsoft::Xna::Framework::Input::Keys key : ::System::iter(*(::ProjectZ::InGame::Controls::ControlHandler::ButtonDictionary->get_Item(button)->Keys)))
    {
        if (::ProjectZ::Base::InputHandler::KeyDown(key))
        {
            return true;
        }
    }
    if (((button == ::ProjectZ::InGame::Controls::ControlHandler::CancelButton) && ::ProjectZ::Base::InputHandler::GamePadDown((::ProjectZ::InGame::Things::GameSettings::SwapButtons ? static_cast<::Microsoft::Xna::Framework::Input::Buttons>(4096) : static_cast<::Microsoft::Xna::Framework::Input::Buttons>(8192)))))
    {
        return true;
    }
    if (((button == ::ProjectZ::InGame::Controls::ControlHandler::ConfirmButton) && ::ProjectZ::Base::InputHandler::GamePadDown((::ProjectZ::InGame::Things::GameSettings::SwapButtons ? static_cast<::Microsoft::Xna::Framework::Input::Buttons>(8192) : static_cast<::Microsoft::Xna::Framework::Input::Buttons>(4096)))))
    {
        return true;
    }
    if ((::ProjectZ::Game1::get_PlatformInput()->get_HasTouchInput() && ::ProjectZ::InGame::Controls::VirtualController::ButtonDown(button)))
    {
        return true;
    }
    if (::ProjectZ::Game1::get_PlatformInput()->IsButtonDown(button))
    {
        return true;
    }
    return false;
}

auto ::ProjectZ::InGame::Controls::ControlHandler::GetPressedButtons() -> ::ProjectZ::InGame::Controls::CButtons {
    ::ProjectZ::InGame::Controls::CButtons pressedButtons = static_cast<::ProjectZ::InGame::Controls::CButtons>(0);
    for (::System::Collections::Generic::KeyValuePair<::ProjectZ::InGame::Controls::CButtons, ::ProjectZ::InGame::Controls::ButtonMapper*> bEntry : ::System::iter(*(::ProjectZ::InGame::Controls::ControlHandler::ButtonDictionary)))
    {
        {
            int32_t i = 0;
            for (; (i < (bEntry).get_Value()->Keys->get_Length()); (i++))
            {
                if (::ProjectZ::Base::InputHandler::KeyPressed((bEntry).get_Value()->Keys->at(i)))
                {
                    (pressedButtons |= (bEntry).get_Key());
                }
            }
        }
        {
            int32_t i = 0;
            for (; (i < (bEntry).get_Value()->Buttons->get_Length()); (i++))
            {
                if (::ProjectZ::Base::InputHandler::GamePadPressed((bEntry).get_Value()->Buttons->at(i)))
                {
                    (pressedButtons |= (bEntry).get_Key());
                }
            }
        }
    }
    for (auto __e_button : ::System::iter(*(::System::Enum::GetValues(::System::TypeOf<::ProjectZ::InGame::Controls::CButtons>()))))
    {
        ::ProjectZ::InGame::Controls::CButtons button = ::System::unbox<::ProjectZ::InGame::Controls::CButtons>(__e_button);
        {
            if ((button == ::ProjectZ::InGame::Controls::CButtons::None))
            {
                continue;
            }
            if ((::ProjectZ::Game1::get_PlatformInput()->get_HasTouchInput() && ::ProjectZ::InGame::Controls::VirtualController::ButtonPressed(button)))
            {
                (pressedButtons |= button);
            }
            if (::ProjectZ::Game1::get_PlatformInput()->WasButtonPressed(button))
            {
                (pressedButtons |= button);
            }
        }
    }
    return pressedButtons;
}

auto ::ProjectZ::InGame::Controls::ControlHandler::AnyButtonPressed() -> bool {
    for (::System::Collections::Generic::KeyValuePair<::ProjectZ::InGame::Controls::CButtons, ::ProjectZ::InGame::Controls::ButtonMapper*> bEntry : ::System::iter(*(::ProjectZ::InGame::Controls::ControlHandler::ButtonDictionary)))
    {
        {
            int32_t i = 0;
            for (; (i < (bEntry).get_Value()->Keys->get_Length()); (i++))
            {
                if (::ProjectZ::Base::InputHandler::KeyPressed((bEntry).get_Value()->Keys->at(i)))
                {
                    return true;
                }
            }
        }
        {
            int32_t i = 0;
            for (; (i < (bEntry).get_Value()->Buttons->get_Length()); (i++))
            {
                if (::ProjectZ::Base::InputHandler::GamePadPressed((bEntry).get_Value()->Buttons->at(i)))
                {
                    return true;
                }
            }
        }
    }
    for (auto __e_button : ::System::iter(*(::System::Enum::GetValues(::System::TypeOf<::ProjectZ::InGame::Controls::CButtons>()))))
    {
        ::ProjectZ::InGame::Controls::CButtons button = ::System::unbox<::ProjectZ::InGame::Controls::CButtons>(__e_button);
        {
            if ((button == ::ProjectZ::InGame::Controls::CButtons::None))
            {
                continue;
            }
            if ((::ProjectZ::Game1::get_PlatformInput()->get_HasTouchInput() && ::ProjectZ::InGame::Controls::VirtualController::ButtonPressed(button)))
            {
                return true;
            }
            if (::ProjectZ::Game1::get_PlatformInput()->WasButtonPressed(button))
            {
                return true;
            }
        }
    }
    if ((::ProjectZ::InGame::Controls::ControlHandler::GetMoveVector2() != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
    {
        return true;
    }
    return false;
}

auto ::ProjectZ::InGame::Controls::ControlHandler::get_ReverseTrendyLabels() -> bool {
    return ::ProjectZ::InGame::Controls::ControlHandler::reverse_trendy_labels;
}

auto ::ProjectZ::InGame::Controls::ControlHandler::get_ReverseTeleportLabels() -> bool {
    return ::ProjectZ::InGame::Controls::ControlHandler::reverse_teleport_labels;
}

auto ::ProjectZ::InGame::Controls::ControlHandler::get_ReverseSettingsLabels() -> bool {
    return ::ProjectZ::InGame::Controls::ControlHandler::reverse_settings_labels;
}

// ---- ObjDungeonBarrier.cs
auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonBarrier::__ctor(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* strKey, bool negate, int32_t type, bool horseBox) -> ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonBarrier* {
    this->_collidingObjects = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (type = ::Microsoft::Xna::Framework::MathHelper::Clamp(type, 0, 3));
    (this->_dictBarrier = ::ProjectZ::InGame::Graphics::Resources::GetSprite(::System::String::Concat(__S(1344), ::System::ToStr(type))));
    (this->_dictBarrierBack = ::ProjectZ::InGame::Graphics::Resources::GetSprite(::System::String::Concat(__S(1345), ::System::ToStr(type))));
    (this->SprEditorImage = this->_dictBarrier->Texture);
    (this->EditorIconSource = this->_dictBarrier->ScaledRectangle);
    (this->EditorIconScale = this->_dictBarrier->Scale);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f((static_cast<float>(posX) + 2.5f), static_cast<float>((posY + 5)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(0, -5, 11, 14));
    (this->_key = strKey);
    (this->_negate = negate);
    if (horseBox)
    {
        (this->_horseBoxHack = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjCollider>())->__ctor_Map_i_i_b_i_Rectangle_CollisionTypes_i(map, (posX + 3), (posY + 6), false, 16, ::Microsoft::Xna::Framework::Rectangle(0, 0, 8, 8), ::ProjectZ::InGame::Things::Values_CollisionTypes::Barrier, -1));
        map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_horseBoxHack));
    }
    ::ProjectZ::InGame::GameObjects::Base::Components::BoxCollisionComponent* collisionComponent = ([&]() { auto __t1 = (this->_bodyBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, 0.0f, -1.0f, 11.0f, 10.0f, 4.0f)); auto __t2 = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(131073); return (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BoxCollisionComponent>())->__ctor(__t1, __t2); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(collisionComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent>())->__ctor_KeyChangeTemplate(([&]() { auto __t3 = this; return ::System::Delegate<void()>::Method((intptr_t)1350, __t3, [__t3]() -> void { __t3->KeyChanged(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)1351, __t4, [__t4]() -> void { __t4->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent>())->__ctor_DrawTemplate(([&]() { auto __t5 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)1352, __t5, [__t5](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t5->DrawShadow(__a0); }); }()))));
    ([&]() { auto __t6 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index; auto __t7 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_drawComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent>())->__ctor_DrawTemplate_i_CPosition(([&]() { auto __t8 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)1353, __t8, [__t8](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t8->Draw(__a0); }); }()), ::ProjectZ::InGame::Things::Values::LayerBottom, this->EntityPosition))); this->AddComponent(__t6, __t7); }());
    this->KeyChanged();
    if (this->_isUp)
    {
        (this->_stateCounter = 200.0f);
    }
    if (((static_cast<::System::Object*>(this->_horseBoxHack) != static_cast<::System::Object*>(nullptr)) && (!this->_isUp)))
    {
        this->_horseBoxHack->set_IsActive(false);
    }
    this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonBarrier::KeyChanged() -> void {
    if ((!::System::String::IsNullOrWhiteSpace(this->_key)))
    {
        (this->_isUp = (this->_negate != ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s_s(this->_key, __S(7)), __S(73))));
        if (this->_isUp)
        {
            (this->_drawComponent->Layer = ::ProjectZ::InGame::Things::Values::LayerPlayer);
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonBarrier::Update() -> void {
    if (((!this->_isUp) && (this->_stateCounter > 0.0f)))
    {
        (this->_stateCounter -= ::ProjectZ::Game1::DeltaTime);
        if ((this->_stateCounter < 0.0f))
        {
            (this->_stateCounter = 0.0f);
            (this->_drawComponent->Layer = ::ProjectZ::InGame::Things::Values::LayerBottom);
        }
        if ((static_cast<::System::Object*>(this->_horseBoxHack) != static_cast<::System::Object*>(nullptr)))
        {
            this->_horseBoxHack->set_IsActive(false);
        }
    }
    else
    {
        if ((this->_isUp && (this->_stateCounter < 200.0f)))
        {
            (this->_stateCounter += ::ProjectZ::Game1::DeltaTime);
            if ((this->_stateCounter > 200.0f))
            {
                (this->_stateCounter = 200.0f);
            }
            if ((static_cast<::System::Object*>(this->_horseBoxHack) != static_cast<::System::Object*>(nullptr)))
            {
                this->_horseBoxHack->set_IsActive(true);
            }
        }
    }
    (this->_transitionPercentage = ((::System::MathF::Sin((((this->_stateCounter / 200.0f) * 3.1415927f) - 1.5707964f)) * 0.5f) + 0.5f));
    (this->_transitionState = (this->_transitionPercentage * 4.0f));
    if ((this->EntityPosition->Z != (this->_transitionState - 4.0f)))
    {
        ::ProjectZ::Base::Box lastBox = this->_bodyBox->Box;
        (this->EntityPosition->Z = (this->_transitionState - 4.0f));
        this->EntityPosition->NotifyListeners();
        this->_collidingObjects->Clear();
        this->Map->Objects->GetComponentList(this->_collidingObjects, static_cast<int32_t>((this->EntityPosition->get_Position()).X), (static_cast<int32_t>((this->EntityPosition->get_Position()).Y) - 1), 11, 8, ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Mask);
        for (::ProjectZ::InGame::GameObjects::Base::GameObject* collidingObject : ::System::iter(*(this->_collidingObjects)))
        {
            ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* collisionBody = dynamic_cast<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent*>(collidingObject->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index));
            ::ProjectZ::Base::Box collisionBodyBox = collisionBody->BodyBox->Box;
            if ((collisionBodyBox).Intersects(this->_bodyBox->Box))
            {
                if ((!(collisionBodyBox).Intersects(lastBox)))
                {
                    (collisionBody->Position->Z = (this->EntityPosition->Z + (this->_bodyBox->Box).Depth));
                    collisionBody->Position->NotifyListeners();
                }
            }
            if (((collidingObject->GetType() == ::System::TypeOf<::ProjectZ::InGame::GameObjects::ObjLink>()) && (static_cast<::System::Object*>(this->LinkHack) == static_cast<::System::Object*>(nullptr))))
            {
                (this->LinkHack = dynamic_cast<::ProjectZ::InGame::GameObjects::ObjLink*>(collidingObject));
                if (((!this->LinkHack->IsJumpingState()) && (static_cast<double>(this->LinkHack->_jumpStartZPos) >= 4.0)))
                {
                    (this->LinkHack = static_cast<::ProjectZ::InGame::GameObjects::ObjLink*>(nullptr));
                }
            }
        }
    }
    if ((((static_cast<::System::Object*>(this->LinkHack) != static_cast<::System::Object*>(nullptr)) && this->LinkHack->get_Body()->IsGrounded) && (this->LinkHack->get_Body()->BodyBox->Box).Intersects(this->_bodyBox->Box)))
    {
        (this->LinkHack->get_Body()->Position->Z = 4.0f);
    }
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonBarrier::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    ::ProjectZ::InGame::Graphics::DrawHelper::DrawNormalized_SpriteBatch_DictAtlasEntry_Vector2_Color(spriteBatch, this->_dictBarrierBack, ::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() - 1.0f)), ::Microsoft::Xna::Framework::Color::get_White());
    if ((this->_transitionState != 0.0f))
    {
        ::Microsoft::Xna::Framework::Rectangle rectangle = this->_dictBarrier->ScaledRectangle;
        ((rectangle).Height = static_cast<int32_t>(((static_cast<float>(((this->_dictBarrier->SourceRectangle).Height - 4)) + this->_transitionState) / this->_dictBarrier->Scale)));
        ::ProjectZ::InGame::Graphics::DrawHelper::DrawNormalized_SpriteBatch_Texture2D_Vector2_Rectangle_Color_f(spriteBatch, this->_dictBarrier->Texture, ::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), ((this->EntityPosition->get_Y() - 1.0f) - this->_transitionState)), rectangle, ::Microsoft::Xna::Framework::Color::get_White(), 1.0f);
    }
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonBarrier::DrawShadow(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    ::ProjectZ::InGame::Graphics::DrawHelper::DrawShadow(this->_dictBarrier->Texture, ::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() - 6.0f)), this->_dictBarrier->ScaledRectangle, static_cast<float>((this->_dictBarrier->SourceRectangle).Width), static_cast<float>((this->_dictBarrier->SourceRectangle).Height), false, this->Map->ShadowHeight, this->Map->ShadowRotation, (::Microsoft::Xna::Framework::Color::get_White() * this->_transitionPercentage));
}

// ---- ObjDungeonTeleporter.cs
auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonTeleporter::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonTeleporter* {
    this->_pointPositions = ::System::Array<::Microsoft::Xna::Framework::Vector2>::New(4);
    this->enabled = true;
    this->teleport_range = 4.25f;
    this->light_source = true;
    this->light_red = 255;
    this->light_grn = 175;
    this->light_blu = 175;
    this->light_bright = 1.0f;
    this->light_size = 64;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1371));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonTeleporter::__ctor_Map_i_i_s_s(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* teleportMap, ::System::String* teleporterId) -> ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonTeleporter* {
    this->_pointPositions = ::System::Array<::Microsoft::Xna::Framework::Vector2>::New(4);
    this->enabled = true;
    this->teleport_range = 4.25f;
    this->light_source = true;
    this->light_red = 255;
    this->light_grn = 175;
    this->light_blu = 175;
    this->light_bright = 1.0f;
    this->light_size = 64;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    ::System::String* modFile = ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::get_PathLAHDMods(), __S(1372));
    ::ProjectZ::InGame::Things::ModFile::Parse(modFile, static_cast<::System::Object*>(this));
    if ((!this->enabled))
    {
        return this;
    }
    (this->_pointRectangle = ::ProjectZ::InGame::Graphics::Resources::SourceRectangle(__S(1373)));
    ::Microsoft::Xna::Framework::Rectangle sourceRectangle = ::ProjectZ::InGame::Graphics::Resources::SourceRectangle(__S(1371));
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 8)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -8, 16, 16));
    (this->TeleportPosition = ::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() + (static_cast<float>((::ProjectZ::InGame::Map::MapManager::ObjLink->CollisionBoxSize).Y) / 2.0f))));
    (this->_teleportMap = teleportMap);
    (this->_teleporterId = teleporterId);
    (this->_origin = ::Microsoft::Xna::Framework::Point((posX + 8), (posY + 8)));
    (this->_centerAnimator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1374), false));
    this->_centerAnimator->Play_s(__S(96));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    (this->_animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_centerAnimator, this->_sprite, ::Microsoft::Xna::Framework::Vector2::get_Zero()));
    (this->_lockTeleporter = true);
    this->Map->DungeonTeleporters->Add(this);
    if ((!::System::String::op_Equality(teleporterId, static_cast<::System::String*>(nullptr)) && ::System::String::op_Equality(::ProjectZ::InGame::Map::MapManager::ObjLink->NextMapPositionId, teleporterId)))
    {
        this->PlacePlayer();
        this->Lock();
    }
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1389, __t1, [__t1]() -> void { __t1->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent>())->__ctor_DrawTemplate_i_CPosition(([&]() { auto __t2 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)1390, __t2, [__t2](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t2->Draw(__a0); }); }()), ::ProjectZ::InGame::Things::Values::LayerBottom, this->EntityPosition)));
    ([&]() { auto __t3 = ::ProjectZ::InGame::GameObjects::Base::Components::LightDrawComponent::Index; auto __t4 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::LightDrawComponent* { auto __t6 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::LightDrawComponent>())->__ctor_DrawTemplate(([&]() { auto __t5 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)1391, __t5, [__t5](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t5->DrawLight(__a0); }); }())); (__t6->Layer = ::ProjectZ::InGame::Things::Values::LightLayer1); return __t6; }())); this->AddComponent(__t3, __t4); }());
    this->UpdatePositions();
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonTeleporter::Lock() -> void {
    (this->_isColliding = true);
    (this->_lockTeleporter = true);
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonTeleporter::Update() -> void {
    ::Microsoft::Xna::Framework::Vector2 distance = (this->TeleportPosition - ::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position());
    if (((distance).Length() < this->teleport_range))
    {
        this->OnCollision();
    }
    (this->_rotateCount -= ::ProjectZ::Game1::DeltaTime);
    this->UpdatePositions();
    if ((!this->_isColliding))
    {
        (this->_lockTeleporter = false);
    }
    (this->_isColliding = false);
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonTeleporter::OnCollision() -> void {
    (this->_isColliding = true);
    if ((this->_lockTeleporter || (::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->Z > 1.0f)))
    {
        return;
    }
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(290), true, 1.0f, 0.0f, false, 0.0f);
    if (((!::System::String::IsNullOrEmpty(this->_teleportMap)) && !::System::String::op_Equality(this->Map->MapName, this->_teleportMap)))
    {
        ::ProjectZ::InGame::Map::MapManager::ObjLink->SetPosition(this->TeleportPosition);
        ::ProjectZ::InGame::Map::MapManager::ObjLink->StartTeleportation_s_s(this->_teleportMap, this->_teleporterId);
        (this->_lockTeleporter = true);
        return;
    }
    for (::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonTeleporter* teleporter : ::System::iter(*(this->Map->DungeonTeleporters)))
    {
        if (((static_cast<::System::Object*>(teleporter) != static_cast<::System::Object*>(this)) && ::System::String::op_Equality(teleporter->_teleporterId, this->_teleporterId)))
        {
            ::ProjectZ::InGame::Map::MapManager::ObjLink->SetPosition(this->TeleportPosition);
            ::ProjectZ::InGame::Map::MapManager::ObjLink->StartTeleportation_ObjDungeonTeleporter(teleporter);
            (this->_lockTeleporter = true);
            break;
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonTeleporter::UpdatePositions() -> void {
    float radiants = (this->_rotateCount / 150.0f);
    {
        int32_t i = 0;
        for (; (i < 4); (i++))
        {
            (this->_pointPositions->at(i) = ::Microsoft::Xna::Framework::Vector2((static_cast<float>((this->_origin).X) + static_cast<float>(((7.0 * ::System::Math::Sin((static_cast<double>(radiants) + (1.5707963267948966 * static_cast<double>(i))))) - 2.0))), ((static_cast<float>((this->_origin).Y) + static_cast<float>((7.0 * ::System::Math::Cos((static_cast<double>(radiants) + (1.5707963267948966 * static_cast<double>(i))))))) - 2.0f)));
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonTeleporter::PlacePlayer() -> void {
    (::ProjectZ::InGame::Map::MapManager::ObjLink->NextMapPositionStart = ::System::Nullable<::Microsoft::Xna::Framework::Vector2>((::Microsoft::Xna::Framework::Vector2)(this->TeleportPosition)));
    (::ProjectZ::InGame::Map::MapManager::ObjLink->NextMapPositionEnd = ::System::Nullable<::Microsoft::Xna::Framework::Vector2>((::Microsoft::Xna::Framework::Vector2)(this->TeleportPosition)));
    (::ProjectZ::InGame::Map::MapManager::ObjLink->TransitionInWalking = false);
    (::ProjectZ::InGame::Map::MapManager::ObjLink->DirectionEntry = 3);
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonTeleporter::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    this->_sprite->Draw(spriteBatch);
    {
        int32_t i = 0;
        for (; (i < this->_pointPositions->get_Length()); (i++))
        {
            ::Microsoft::Xna::Framework::Vector2 position = (::ProjectZ::InGame::Things::GameSettings::PixelSnapping ? ::Microsoft::Xna::Framework::Vector2(::System::MathF::Round((this->_pointPositions->at(i)).X), ::System::MathF::Round((this->_pointPositions->at(i)).Y)) : this->_pointPositions->at(i));
            spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::get_SprObjects(), position, ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(this->_pointRectangle)), ::Microsoft::Xna::Framework::Color::get_White());
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonTeleporter::DrawLight(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    if ((this->light_source && ::ProjectZ::InGame::Things::GameSettings::ObjectLights))
    {
        ::Microsoft::Xna::Framework::Color _lightColor = ::Microsoft::Xna::Framework::Color(this->light_red, this->light_grn, this->light_blu);
        ::Microsoft::Xna::Framework::Rectangle _lightRectangle = ::Microsoft::Xna::Framework::Rectangle((static_cast<int32_t>(this->EntityPosition->get_X()) - (this->light_size / 2)), (static_cast<int32_t>(this->EntityPosition->get_Y()) - (this->light_size / 2)), this->light_size, this->light_size);
        ::ProjectZ::InGame::Graphics::DrawHelper::DrawLight(spriteBatch, _lightRectangle, (_lightColor * this->light_bright));
    }
}

// ---- EnemyBone.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBone::__ctor(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, float speed) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyBone* {
    this->_liveTime = 1250.0;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-5, -5, 10, 10));
    (this->CanReset = false);
    ::ProjectZ::InGame::GameObjects::Base::Animator* animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1081), false);
    animator->Play_s(__S(96));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2(-5.0f, -5.0f));
    ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -3, -3, 6, 6, 8); (__t1->IgnoresZ = true); (__t1->IgnoreHoles = true); (__t1->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_i_i(posX, posY))); (__t1->CollisionTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(1048577)); (__t1->MoveCollision = ([&]() { auto __t2 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)549, __t2, [__t2](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t2->OnCollision(__a0); }); }())); return __t1; }());
    ::Microsoft::Xna::Framework::Vector2 velocity = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - this->EntityPosition->get_Position());
    if ((velocity != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
    {
        (velocity).Normalize();
    }
    (body->VelocityTarget = (velocity * speed));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -3.0f, -3.0f, 0.0f, 6.0f, 6.0f, 4.0f, false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -3.0f, -3.0f, 0.0f, 6.0f, 6.0f, 8.0f, false);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageBox, ::ProjectZ::InGame::Things::HitType::Enemy, 2)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(body));
    ([&]() { auto __t3 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t4 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent* { auto __t6 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(body->BodyBox, ([&]() { auto __t5 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)550, __t5, [__t5](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t5->OnPush(__a0, __a1); }); }())); (__t6->RepelParticle = true); return __t6; }())); this->AddComponent(__t3, __t4); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableBox, ([&]() { auto __t7 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)551, __t7, [__t7](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t7->OnHit(__a0, __a1, __a2, __a3, __a4); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t8 = this; return ::System::Delegate<void()>::Method((intptr_t)552, __t8, [__t8]() -> void { __t8->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent>())->__ctor(this->_sprite, ::ProjectZ::InGame::Things::Values::LayerTop)));
    this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBone::OnCollision(::ProjectZ::InGame::Things::Values_BodyCollision collision) -> void {
    this->Despawn();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBone::Update() -> void {
    (this->_liveTime -= static_cast<double>(::ProjectZ::Game1::DeltaTime));
    if ((this->_liveTime <= 125.0))
    {
        (this->_sprite->Color = (::Microsoft::Xna::Framework::Color::get_White() * (static_cast<float>(this->_liveTime) / 125.0f)));
    }
    if ((this->_liveTime < 0.0))
    {
        this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBone::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* originObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    this->Despawn();
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(238), true, 1.0f, 0.0f, false, 0.0f);
    return ::ProjectZ::InGame::Things::Values_HitCollision::Blocking;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBone::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    if ((type == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact))
    {
        this->Despawn();
    }
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBone::Despawn() -> void {
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_s_s_b(this->Map, static_cast<int32_t>(this->EntityPosition->get_X()), static_cast<int32_t>(this->EntityPosition->get_Y()), ::ProjectZ::InGame::Things::Values::LayerTop, __S(1082), __S(196), true)));
}

// ---- EnemyDarknut.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyDarknut::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyDarknut* {
    this->_attackRange = 50;
    this->_followRange = 65;
    this->_isActive = true;
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::Darknut;
    this->_dropIndex = 4;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1129));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyDarknut::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyDarknut* {
    this->_attackRange = 50;
    this->_followRange = 65;
    this->_isActive = true;
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::Darknut;
    this->_dropIndex = 4;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->ResetPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -16, 16, 16));
    (this->CanReset = true);
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)643, __t1, [__t1]() -> void { __t1->Reset(); }); }()));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1130), false));
    this->_animator->Play_s(__S(1131));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2(-8.0f, -16.0f));
    (this->_fieldRectangle = map->GetField_i_i(posX, posY));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -6, -12, 12, 12, 8); (__t2->MoveCollision = ([&]() { auto __t3 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)644, __t3, [__t3](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t3->OnCollision(__a0); }); }())); (__t2->CollisionTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(1048593)); (__t2->AvoidTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(130)); (__t2->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(this->_fieldRectangle)); (__t2->Bounciness = 0.25f); (__t2->AbsorbPercentage = 0.75f); (__t2->Drag = 0.85f); return __t2; }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateSpawned = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateSpawned->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(550, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)645, __t4, [__t4]() -> void { __t4->EndWallSpawn(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateIdle = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t5 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t5->Init = ([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)646, __t6, [__t6]() -> void { __t6->InitIdle(); }); }())); return __t5; }());
    stateIdle->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(([&]() { auto __t7 = this; return ::System::Delegate<void()>::Method((intptr_t)647, __t7, [__t7]() -> void { __t7->EndIdle(); }); }()), 300, 500)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateWalk = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t8 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t8->Init = ([&]() { auto __t9 = this; return ::System::Delegate<void()>::Method((intptr_t)648, __t9, [__t9]() -> void { __t9->InitWalking(); }); }())); return __t8; }());
    stateWalk->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(96), false);
            return;
        }), 550, 850)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateAttack = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t10 = this; return ::System::Delegate<void()>::Method((intptr_t)649, __t10, [__t10]() -> void { __t10->StateAttack(); }); }()));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerUpdate>())->__ctor(([&]() { auto __t11 = this; return ::System::Delegate<void()>::Method((intptr_t)650, __t11, [__t11]() -> void { __t11->UpdateDamageTick(); }); }()))));
    this->_aiComponent->States->Add(__S(921), stateSpawned);
    this->_aiComponent->States->Add(__S(96), stateIdle);
    this->_aiComponent->States->Add(__S(1049), stateWalk);
    this->_aiComponent->States->Add(__S(236), stateAttack);
    (this->_damageState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState* { auto __t12 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, this->_aiComponent, this->_sprite, this->_lives, this->_dropIndex, true, true, 396); (__t12->OnDeath = ([&]() { auto __t13 = this; return ::System::Delegate<void(bool)>::Method((intptr_t)651, __t13, [__t13](bool __a0) -> void { __t13->OnDeath(__a0); }); }())); (__t12->OnBurn = ([&]() { auto __t14 = this; return ::System::Delegate<void()>::Method((intptr_t)652, __t14, [__t14]() -> void { __t14->OnBurn(); }); }())); return __t12; }()));
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiFallState>())->__ctor(this->_aiComponent, this->_body, ([&]() { auto __t15 = this; return ::System::Delegate<void()>::Method((intptr_t)653, __t15, [__t15]() -> void { __t15->OnHoleAbsorb(); }); }()), ([&]() { auto __t16 = this; return ::System::Delegate<void()>::Method((intptr_t)654, __t16, [__t16]() -> void { __t16->OnAbsorbDeath(); }); }()), 600);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -3.0f, -8.0f, 0.0f, 6.0f, 6.0f, 4.0f, false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -3.0f, -12.0f, 0.0f, 6.0f, 8.0f, 8.0f, false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* pushableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -7.0f, -11.0f, 0.0f, 14.0f, 11.0f, 4.0f, false);
    ([&]() { auto __t17 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t18 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageBox, ::ProjectZ::InGame::Things::HitType::Enemy, 2))); this->AddComponent(__t17, __t18); }());
    ([&]() { auto __t19 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t20 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* { auto __t22 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableBox, ([&]() { auto __t21 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)655, __t21, [__t21](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t21->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())); (__t22->ArrowMultiplier = true); (__t22->BombMultiplier = true); (__t22->BoomerangMultiplier = true); return __t22; }()))); this->AddComponent(__t19, __t20); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    ([&]() { auto __t23 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t24 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_pushComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(pushableBox, ([&]() { auto __t25 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)656, __t25, [__t25](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t25->OnPush(__a0, __a1); }); }())))); this->AddComponent(__t23, __t24); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, this->_sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowCSpriteComponent>())->__ctor(this->_sprite)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t26 = this; return ::System::Delegate<void()>::Method((intptr_t)657, __t26, [__t26]() -> void { __t26->Update(); }); }()))));
    (this->_sword = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Enemies::EnemyDarknutSword>())->__ctor(this->Map, this));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyDarknut::Reset() -> void {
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
    (this->_damageState->CurrentLives = this->_lives);
    this->_aiComponent->ChangeState(__S(96), false);
    this->_aiComponent->ChangeState(__S(96), false);
    (this->_animator->SpeedMultiplier = 1.0f);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyDarknut::Update() -> void {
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

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyDarknut::OnBurn() -> void {
    this->_animator->Pause();
    this->_sword->get_Animator()->Pause();
    (this->_sword->get_DamageField()->IsActive = false);
    (this->_sword->get_HitComponent()->IsActive = false);
    (this->_sword->get_PushComponent()->IsActive = false);
    (this->_damageField->IsActive = false);
    (this->_hitComponent->IsActive = false);
    (this->_pushComponent->IsActive = false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyDarknut::Init() -> void {
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_sword));
    (this->_direction = ::ProjectZ::Game1::RandomNumber->Next(0, 4));
    this->_aiComponent->ChangeState(((::ProjectZ::Game1::RandomNumber->Next(0, 2) == 0) ? __S(1049) : __S(96)), false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyDarknut::UpdateDamageTick() -> void {
    (this->_sword->get_Sprite()->SpriteShader = this->_sprite->SpriteShader);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyDarknut::WallSpawn() -> void {
    this->set_IsActive(true);
    this->_sword->set_IsActive(true);
    (this->_damageState->IsActive = false);
    this->_aiComponent->ChangeState(__S(921), false);
    (this->_direction = 3);
    this->_animator->Play_s(::System::String::Concat(__S(1044), ::System::ToStr(this->_direction)));
    this->_sword->get_Animator()->Play_s(::System::String::Concat(__S(1044), ::System::ToStr(this->_direction)));
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyDarknut::EndWallSpawn() -> void {
    (this->_damageState->IsActive = true);
    this->_aiComponent->ChangeState(__S(236), false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyDarknut::InitIdle() -> void {
    this->_animator->Play_s(::System::String::Concat(__S(1132), ::System::ToStr(this->_direction)));
    this->_sword->get_Animator()->Play_s(::System::String::Concat(__S(1132), ::System::ToStr(this->_direction)));
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyDarknut::EndIdle() -> void {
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

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyDarknut::InitWalking() -> void {
    this->ChangeDirection();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyDarknut::StateAttack() -> void {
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

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyDarknut::ChangeDirection() -> void {
    (this->_direction = ::ProjectZ::Game1::RandomNumber->Next(0, 4));
    this->_animator->Play_s(::System::String::Concat(__S(1044), ::System::ToStr(this->_direction)));
    this->_sword->get_Animator()->Play_s(::System::String::Concat(__S(1044), ::System::ToStr(this->_direction)));
    (this->_body->VelocityTarget = (::ProjectZ::InGame::GameObjects::Base::AnimationHelper::DirectionOffset->at(this->_direction) * 0.5f));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyDarknut::OnDeath(bool pieceOfPower) -> void {
    this->_damageState->BaseOnDeath(pieceOfPower);
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_sword));
    if ((!this->SpawnGoldLeaf))
    {
        return;
    }
    ::Microsoft::Xna::Framework::Vector2 playerDirection = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - this->EntityPosition->get_Position());
    if ((playerDirection != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
    {
        (playerDirection).Normalize();
    }
    (playerDirection *= 1.75f);
    ::ProjectZ::InGame::GameObjects::Things::ObjItem* objLeaf = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjItem>())->__ctor_Map_i_i_s_s_s_s_b(this->Map, 0, 0, static_cast<::System::String*>(nullptr), __S(1133), __S(118), static_cast<::System::String*>(nullptr), false);
    if ((!objLeaf->IsDead))
    {
        objLeaf->EntityPosition->Set_Vector3(::Microsoft::Xna::Framework::Vector3(this->EntityPosition->get_X(), this->EntityPosition->get_Y(), this->EntityPosition->Z));
        objLeaf->SetVelocity(::Microsoft::Xna::Framework::Vector3((playerDirection).X, (playerDirection).Y, 1.0f));
        (objLeaf->Collectable = false);
        this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(objLeaf));
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyDarknut::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    if ((type == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact))
    {
        (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3(((direction).X * 2.5f), ((direction).Y * 2.5f), (this->_body->Velocity).Z));
    }
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyDarknut::OnCollision(::ProjectZ::InGame::Things::Values_BodyCollision direction) -> void {
    if (!::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(1049)))
    {
        return;
    }
    this->_aiComponent->ChangeState(__S(96), false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyDarknut::OnHoleAbsorb() -> void {
    (this->_animator->SpeedMultiplier = 3.0f);
    this->_animator->Play_s(::System::String::Concat(__S(1044), ::System::ToStr(this->_direction)));
    (this->_sword->get_Animator()->SpeedMultiplier = 3.0f);
    this->_sword->get_Animator()->Play_s(::System::String::Concat(__S(1044), ::System::ToStr(this->_direction)));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyDarknut::OnAbsorbDeath() -> void {
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_sword));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyDarknut::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    ::ProjectZ::InGame::Things::Values_HitCollision hit = this->_damageState->OnHit(gameObject, direction, hitType, damage, pieceOfPower);
    if ((this->_damageState->CurrentLives <= 0))
    {
        (this->_damageField->IsActive = false);
        (this->_hitComponent->IsActive = false);
        (this->_pushComponent->IsActive = false);
    }
    return hit;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyDarknut::get_Body() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* {
    return this->_body;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyDarknut::get_Direction() -> int32_t {
    return this->_direction;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyDarknut::get_AiState() -> ::System::String* {
    return this->_aiComponent->CurrentStateId;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyDarknut::get_HittableBox() -> ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* {
    return this->_hitComponent->HittableBox;
}

void ::ProjectZ::InGame::GameObjects::Enemies::EnemyDarknut::set_HittableBox(::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* value) {
    (this->_hitComponent->HittableBox = value);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyDarknut::get_IsActive() -> bool {
    return this->_isActive;
}

void ::ProjectZ::InGame::GameObjects::Enemies::EnemyDarknut::set_IsActive(bool value) {
    (this->_isActive = value);
    this->_sword->set_IsActive(value);
}

// ---- EnemyMoblinPig.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinPig::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinPig* {
    this->_shotOffset = ::System::Array<::Microsoft::Xna::Framework::Vector2>::Of({::Microsoft::Xna::Framework::Vector2(-8.0f, -3.0f), ::Microsoft::Xna::Framework::Vector2(0.0f, -3.0f), ::Microsoft::Xna::Framework::Vector2(8.0f, -3.0f), ::Microsoft::Xna::Framework::Vector2(0.0f, 2.0f)});
    this->_moveSpeed = 0.5f;
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::MoblinPig;
    this->_dropIndex = 4;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1223));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinPig::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinPig* {
    this->_shotOffset = ::System::Array<::Microsoft::Xna::Framework::Vector2>::Of({::Microsoft::Xna::Framework::Vector2(-8.0f, -3.0f), ::Microsoft::Xna::Framework::Vector2(0.0f, -3.0f), ::Microsoft::Xna::Framework::Vector2(8.0f, -3.0f), ::Microsoft::Xna::Framework::Vector2(0.0f, 2.0f)});
    this->_moveSpeed = 0.5f;
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::MoblinPig;
    this->_dropIndex = 4;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->ResetPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -16, 16, 16));
    (this->CanReset = true);
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)908, __t1, [__t1]() -> void { __t1->Reset(); }); }()));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1224), false));
    this->_animator->Play_s(__S(1225));
    (this->_spearCooldown = 2000.0f);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition);
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, sprite, ::Microsoft::Xna::Framework::Vector2(-8.0f, -16.0f));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -6, -10, 12, 10, 8); (__t2->MoveCollision = ([&]() { auto __t3 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)909, __t3, [__t3](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t3->OnCollision(__a0); }); }())); (__t2->CollisionTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(1048593)); (__t2->AvoidTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(130)); (__t2->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_i_i(posX, posY))); (__t2->Bounciness = 0.25f); (__t2->Drag = 0.85f); return __t2; }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateInit = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateInit->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(750, static_cast<::System::Delegate<void(double)>*>(nullptr), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(1049), false);
            return;
        }), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateWalk = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t4 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t4->Init = ([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)910, __t5, [__t5]() -> void { __t5->InitWalking(); }); }())); return __t4; }());
    stateWalk->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(96), false);
            return;
        }), 550, 850)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateIdle = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t6 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t6->Init = ([&]() { auto __t7 = this; return ::System::Delegate<void()>::Method((intptr_t)911, __t7, [__t7]() -> void { __t7->InitIdle(); }); }())); return __t6; }());
    stateIdle->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(1049), false);
            return;
        }), 300, 500)));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->States->Add(__S(755), stateInit);
    this->_aiComponent->States->Add(__S(1049), stateWalk);
    this->_aiComponent->States->Add(__S(96), stateIdle);
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiFallState>())->__ctor(this->_aiComponent, this->_body, ([&]() { auto __t8 = this; return ::System::Delegate<void()>::Method((intptr_t)912, __t8, [__t8]() -> void { __t8->OnHoleAbsorb(); }); }()), static_cast<::System::Delegate<void()>*>(nullptr), 600);
    (this->_damageState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState* { auto __t9 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, this->_aiComponent, sprite, this->_lives, this->_dropIndex, true, true, 396); (__t9->OnBurn = ([&]() { auto __t10 = this; return ::System::Delegate<void()>::Method((intptr_t)913, __t10, [__t10]() -> void { __t10->OnBurn(); }); }())); return __t9; }()));
    this->_aiComponent->ChangeState(__S(755), false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -3.0f, -8.0f, 0.0f, 6.0f, 6.0f, 4.0f, false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -7.0f, -15.0f, 0.0f, 14.0f, 15.0f, 8.0f, false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* pushableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -7.0f, -11.0f, 0.0f, 14.0f, 11.0f, 4.0f, false);
    ([&]() { auto __t11 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t12 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageBox, ::ProjectZ::InGame::Things::HitType::Enemy, 2))); this->AddComponent(__t11, __t12); }());
    ([&]() { auto __t13 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t14 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* { auto __t16 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableBox, ([&]() { auto __t15 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)914, __t15, [__t15](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t15->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())); (__t16->ArrowMultiplier = true); (__t16->BombMultiplier = true); (__t16->BoomerangMultiplier = true); return __t16; }()))); this->AddComponent(__t13, __t14); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    ([&]() { auto __t17 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t18 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_pushComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(pushableBox, ([&]() { auto __t19 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)915, __t19, [__t19](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t19->OnPush(__a0, __a1); }); }())))); this->AddComponent(__t17, __t18); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowCSpriteComponent>())->__ctor(sprite)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t20 = this; return ::System::Delegate<void()>::Method((intptr_t)916, __t20, [__t20]() -> void { __t20->Update(); }); }()))));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinPig::Reset() -> void {
    this->_animator->Continue();
    (this->_damageField->IsActive = true);
    (this->_hitComponent->IsActive = true);
    (this->_pushComponent->IsActive = true);
    (this->_direction = ::ProjectZ::Game1::RandomNumber->Next(0, 4));
    this->_aiComponent->ChangeState(__S(96), false);
    this->_aiComponent->ChangeState(__S(96), false);
    this->_animator->Play_s(__S(96));
    (this->_damageState->CurrentLives = ::ProjectZ::InGame::GameObjects::EnemyLives::MoblinPig);
    (this->_animator->SpeedMultiplier = 1.0f);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinPig::Update() -> void {
    if ((this->_spearCooldown > 0.0f))
    {
        (this->_spearCooldown -= ::ProjectZ::Game1::DeltaTime);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinPig::OnBurn() -> void {
    this->_animator->Pause();
    (this->_damageField->IsActive = false);
    (this->_hitComponent->IsActive = false);
    (this->_pushComponent->IsActive = false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinPig::InitIdle() -> void {
    this->_animator->Play_s(::System::String::Concat(__S(1132), ::System::ToStr(this->_direction)));
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    this->ThrowSpear();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinPig::InitWalking() -> void {
    this->ChangeDirection();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinPig::ChangeDirection() -> void {
    (this->_direction = ::ProjectZ::Game1::RandomNumber->Next(0, 4));
    this->_animator->Play_s(::System::String::Concat(__S(1044), ::System::ToStr(this->_direction)));
    (this->_body->VelocityTarget = (::ProjectZ::InGame::GameObjects::Base::AnimationHelper::DirectionOffset->at(this->_direction) * this->_moveSpeed));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinPig::ThrowSpear() -> void {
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

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinPig::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    if ((type == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact))
    {
        (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3(((direction).X * 2.5f), ((direction).Y * 2.5f), (this->_body->Velocity).Z));
    }
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinPig::OnCollision(::ProjectZ::InGame::Things::Values_BodyCollision direction) -> void {
    if (!::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(1049)))
    {
        return;
    }
    this->_aiComponent->ChangeState(__S(96), false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinPig::OnHoleAbsorb() -> void {
    (this->_animator->SpeedMultiplier = 3.0f);
    this->_animator->Play_s(::System::String::Concat(__S(1044), ::System::ToStr(this->_direction)));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinPig::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    ::ProjectZ::InGame::Things::Values_HitCollision hit = this->_damageState->OnHit(gameObject, direction, hitType, damage, pieceOfPower);
    if ((this->_damageState->CurrentLives <= 0))
    {
        (this->_damageField->IsActive = false);
        (this->_hitComponent->IsActive = false);
        (this->_pushComponent->IsActive = false);
    }
    return hit;
}

// ---- EnemyShroudedStalfos.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyShroudedStalfos::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyShroudedStalfos* {
    this->_shotOffset = ::System::Array<::Microsoft::Xna::Framework::Vector2>::Of({::Microsoft::Xna::Framework::Vector2(-8.0f, -3.0f), ::Microsoft::Xna::Framework::Vector2(0.0f, -3.0f), ::Microsoft::Xna::Framework::Vector2(8.0f, -3.0f), ::Microsoft::Xna::Framework::Vector2(0.0f, 2.0f)});
    this->_moveSpeed = 0.5f;
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::ShroudedStalfos;
    this->_dropIndex = 4;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1280));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyShroudedStalfos::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyShroudedStalfos* {
    this->_shotOffset = ::System::Array<::Microsoft::Xna::Framework::Vector2>::Of({::Microsoft::Xna::Framework::Vector2(-8.0f, -3.0f), ::Microsoft::Xna::Framework::Vector2(0.0f, -3.0f), ::Microsoft::Xna::Framework::Vector2(8.0f, -3.0f), ::Microsoft::Xna::Framework::Vector2(0.0f, 2.0f)});
    this->_moveSpeed = 0.5f;
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::ShroudedStalfos;
    this->_dropIndex = 4;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->ResetPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -16, 16, 16));
    (this->CanReset = true);
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1143, __t1, [__t1]() -> void { __t1->Reset(); }); }()));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1281), false));
    this->_animator->Play_s(__S(1131));
    (this->_spearCooldown = 2000.0f);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition);
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, sprite, ::Microsoft::Xna::Framework::Vector2(-8.0f, -16.0f));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -6, -10, 12, 10, 8); (__t2->MoveCollision = ([&]() { auto __t3 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)1144, __t3, [__t3](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t3->OnCollision(__a0); }); }())); (__t2->CollisionTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(1048721)); (__t2->AvoidTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(130)); (__t2->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_i_i(posX, posY))); (__t2->Bounciness = 0.25f); (__t2->Drag = 0.85f); return __t2; }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* walkingState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t4 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t4->Init = ([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)1145, __t5, [__t5]() -> void { __t5->InitWalking(); }); }())); return __t4; }());
    walkingState->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(96), false);
            return;
        }), 550, 850)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* idleState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t6 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t6->Init = ([&]() { auto __t7 = this; return ::System::Delegate<void()>::Method((intptr_t)1146, __t7, [__t7]() -> void { __t7->InitIdle(); }); }())); return __t6; }());
    idleState->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(1049), false);
            return;
        }), 300, 500)));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->States->Add(__S(1049), walkingState);
    this->_aiComponent->States->Add(__S(96), idleState);
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiFallState>())->__ctor(this->_aiComponent, this->_body, ([&]() { auto __t8 = this; return ::System::Delegate<void()>::Method((intptr_t)1147, __t8, [__t8]() -> void { __t8->OnHoleAbsorb(); }); }()), static_cast<::System::Delegate<void()>*>(nullptr), 600);
    (this->_damageState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState* { auto __t9 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, this->_aiComponent, sprite, this->_lives, this->_dropIndex, true, true, 396); (__t9->OnBurn = ([&]() { auto __t10 = this; return ::System::Delegate<void()>::Method((intptr_t)1148, __t10, [__t10]() -> void { __t10->OnBurn(); }); }())); return __t9; }()));
    (this->_direction = ::ProjectZ::Game1::RandomNumber->Next(0, 4));
    this->_aiComponent->ChangeState(((::ProjectZ::Game1::RandomNumber->Next(0, 2) == 0) ? __S(1049) : __S(96)), false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -3.0f, -8.0f, 0.0f, 6.0f, 6.0f, 4.0f, false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittabelBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -7.0f, -15.0f, 0.0f, 14.0f, 15.0f, 8.0f, false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* pushableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -7.0f, -11.0f, 0.0f, 14.0f, 11.0f, 4.0f, false);
    ([&]() { auto __t11 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t12 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageBox, ::ProjectZ::InGame::Things::HitType::Enemy, 2))); this->AddComponent(__t11, __t12); }());
    ([&]() { auto __t13 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t14 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* { auto __t16 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittabelBox, ([&]() { auto __t15 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)1149, __t15, [__t15](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t15->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())); (__t16->ArrowMultiplier = true); (__t16->BombMultiplier = true); (__t16->BoomerangMultiplier = true); return __t16; }()))); this->AddComponent(__t13, __t14); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    ([&]() { auto __t17 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t18 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_pushComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(pushableBox, ([&]() { auto __t19 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)1150, __t19, [__t19](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t19->OnPush(__a0, __a1); }); }())))); this->AddComponent(__t17, __t18); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowCSpriteComponent>())->__ctor(sprite)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t20 = this; return ::System::Delegate<void()>::Method((intptr_t)1151, __t20, [__t20]() -> void { __t20->Update(); }); }()))));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyShroudedStalfos::Reset() -> void {
    this->_animator->Continue();
    (this->_damageField->IsActive = true);
    (this->_hitComponent->IsActive = true);
    (this->_pushComponent->IsActive = true);
    (this->_direction = ::ProjectZ::Game1::RandomNumber->Next(0, 4));
    this->_aiComponent->ChangeState(__S(96), false);
    this->_aiComponent->ChangeState(__S(96), false);
    this->_animator->Play_s(__S(96));
    (this->_damageState->CurrentLives = ::ProjectZ::InGame::GameObjects::EnemyLives::ShroudedStalfos);
    (this->_animator->SpeedMultiplier = 1.0f);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyShroudedStalfos::Update() -> void {
    if ((this->_spearCooldown > 0.0f))
    {
        (this->_spearCooldown -= ::ProjectZ::Game1::DeltaTime);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyShroudedStalfos::OnBurn() -> void {
    this->_animator->Pause();
    (this->_damageField->IsActive = false);
    (this->_hitComponent->IsActive = false);
    (this->_pushComponent->IsActive = false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyShroudedStalfos::InitIdle() -> void {
    this->_animator->Pause();
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    this->ThrowSpear();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyShroudedStalfos::InitWalking() -> void {
    this->ChangeDirection();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyShroudedStalfos::ChangeDirection() -> void {
    (this->_direction = ::ProjectZ::Game1::RandomNumber->Next(0, 4));
    this->_animator->Play_s(::System::String::Concat(__S(1044), ::System::ToStr(this->_direction)));
    (this->_body->VelocityTarget = (::ProjectZ::InGame::GameObjects::Base::AnimationHelper::DirectionOffset->at(this->_direction) * this->_moveSpeed));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyShroudedStalfos::ThrowSpear() -> void {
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

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyShroudedStalfos::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    if ((type == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact))
    {
        (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3(((direction).X * 2.5f), ((direction).Y * 2.5f), (this->_body->Velocity).Z));
    }
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyShroudedStalfos::OnCollision(::ProjectZ::InGame::Things::Values_BodyCollision direction) -> void {
    if (!::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(1049)))
    {
        return;
    }
    this->_aiComponent->ChangeState(__S(96), false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyShroudedStalfos::OnHoleAbsorb() -> void {
    (this->_animator->SpeedMultiplier = 3.0f);
    this->_animator->Play_s(::System::String::Concat(__S(1044), ::System::ToStr(this->_direction)));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyShroudedStalfos::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    ::ProjectZ::InGame::Things::Values_HitCollision hit = this->_damageState->OnHit(gameObject, direction, hitType, damage, pieceOfPower);
    if ((this->_damageState->CurrentLives <= 0))
    {
        (this->_damageField->IsActive = false);
        (this->_hitComponent->IsActive = false);
        (this->_pushComponent->IsActive = false);
    }
    return hit;
}

// ---- ObjBeetleSpawner.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjBeetleSpawner::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Things::ObjBeetleSpawner* {
    this->_enemyList = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->_spawnCounter = 1250.0f;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1057));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjBeetleSpawner::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Things::ObjBeetleSpawner* {
    this->_enemyList = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->_spawnCounter = 1250.0f;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 8)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-16, -16, 32, 32));
    (this->_triggerField = map->GetField_i_i(posX, posY));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1417, __t1, [__t1]() -> void { __t1->Update(); }); }()))));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjBeetleSpawner::Update() -> void {
    ::Microsoft::Xna::Framework::Vector2 playerDistance = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - this->EntityPosition->get_Position());
    if (((playerDistance).Length() < 40.0f))
    {
        (this->_spawnCounter -= ::ProjectZ::Game1::DeltaTime);
    }
    if ((this->_spawnCounter <= 0.0f))
    {
        (this->_spawnCounter = 1250.0f);
        this->Map->Objects->GetGameObjectsWithTag(this->_enemyList, ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy, (this->_triggerField).X, (this->_triggerField).Y, (this->_triggerField).Width, (this->_triggerField).Height);
        if ((this->_enemyList->get_Count() < 4))
        {
            ::ProjectZ::InGame::GameObjects::Enemies::EnemyBeetle* newBeetle = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Enemies::EnemyBeetle>())->__ctor_Map_i_i(this->Map, (static_cast<int32_t>(this->EntityPosition->get_X()) - 8), (static_cast<int32_t>(this->EntityPosition->get_Y()) - 8));
            this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(newBeetle));
        }
    }
}

// ---- ObjOverworld.cs
auto ::ProjectZ::InGame::GameObjects::Identifiers::ObjOverworld::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Identifiers::ObjOverworld* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(2341));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Identifiers::ObjOverworld::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Identifiers::ObjOverworld* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (map->IsOverworld = true);
    (this->_offset = ::Microsoft::Xna::Framework::Vector2(static_cast<float>(posX), static_cast<float>(posY)));
    (::ProjectZ::InGame::GameObjects::Identifiers::ObjOverworld::GridOrigin = this->_offset);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1697, __t1, [__t1]() -> void { __t1->Update(); }); }()))));
    if (!::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s_s(__S(2342), __S(7)), __S(73)))
    {
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(__S(2343), __S(7));
    }
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Identifiers::ObjOverworld::Update() -> void {
    int32_t offsetX = (static_cast<int32_t>(((::ProjectZ::InGame::Map::MapManager::ObjLink->get_CenterPosition()).X - (this->_offset).X)) / ::ProjectZ::InGame::Things::Values::FieldWidth);
    int32_t offsetY = (static_cast<int32_t>(((::ProjectZ::InGame::Map::MapManager::ObjLink->get_CenterPosition()).Y - (this->_offset).Y)) / ::ProjectZ::InGame::Things::Values::FieldHeight);
    ::ProjectZ::Game1::GameManager->SetMapPosition(::Microsoft::Xna::Framework::Point(offsetX, offsetY), true);
}

// ---- MBossCueBall.cs
auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossCueBall::__ctor_0() -> ::ProjectZ::InGame::GameObjects::MidBoss::MBossCueBall* {
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::CueBall;
    this->_moveClockwise = 1;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(2377));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossCueBall::__ctor_Map_i_i_s_s(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* saveKey, ::System::String* enterKey) -> ::ProjectZ::InGame::GameObjects::MidBoss::MBossCueBall* {
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::CueBall;
    this->_moveClockwise = 1;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 16)), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-16, -16, 32, 32));
    (this->_saveKey = saveKey);
    (this->_enterKey = enterKey);
    if (((!::System::String::IsNullOrEmpty(this->_saveKey)) && ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(this->_saveKey), __S(73))))
    {
        (this->IsDead = true);
        return this;
    }
    (this->_animation = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(2378), false));
    this->_animation->Play_s(__S(2379));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animation, this->_sprite, ::Microsoft::Xna::Framework::Vector2(-16.0f, -16.0f));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -16, -16, 32, 32, 8); (__t1->IgnoreHoles = true); (__t1->IgnoresZ = true); (__t1->Drag = 0.9f); (__t1->MoveCollision = ([&]() { auto __t2 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)1749, __t2, [__t2](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t2->OnCollision(__a0); }); }())); return __t1; }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateWaiting = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateWaiting->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(400, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t3 = this; return ::System::Delegate<void()>::Method((intptr_t)1750, __t3, [__t3]() -> void { __t3->ToMoving(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateMoving = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)1751, __t4, [__t4]() -> void { __t4->UpdateMoving(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateSpinning = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)1752, __t5, [__t5]() -> void { __t5->UpdateSpinning(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateDead = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t6 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t6->Init = ([&]() { auto __t7 = this; return ::System::Delegate<void()>::Method((intptr_t)1753, __t7, [__t7]() -> void { __t7->InitDeath(); }); }())); return __t6; }());
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->States->Add(__S(708), stateWaiting);
    this->_aiComponent->States->Add(__S(709), stateMoving);
    this->_aiComponent->States->Add(__S(2380), stateSpinning);
    this->_aiComponent->States->Add(__S(945), stateDead);
    (this->_aiDamageState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState* { auto __t8 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, this->_aiComponent, this->_sprite, this->_lives, 0, false, false, 396); (__t8->HitMultiplierX = 0.0f); (__t8->HitMultiplierY = 0.0f); (__t8->OnDeath = ([&]() { auto __t9 = this; return ::System::Delegate<void(bool)>::Method((intptr_t)1754, __t9, [__t9](bool __a0) -> void { __t9->OnDeath(__a0); }); }())); (__t8->ExplosionOffsetY = 16); (__t8->BossHitSound = true); return __t8; }()));
    this->_aiDamageState->AddBossDamageState(([&]() { auto __t10 = this; return ::System::Delegate<void()>::Method((intptr_t)1755, __t10, [__t10]() -> void { __t10->OnDeathEnd(); }); }()));
    this->ToMoving();
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageCollider = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -14.0f, -14.0f, 0.0f, 28.0f, 28.0f, 2.0f, false);
    if ((!::System::String::IsNullOrEmpty(enterKey)))
    {
        this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent>())->__ctor_KeyChangeTemplate(([&]() { auto __t11 = this; return ::System::Delegate<void()>::Method((intptr_t)1756, __t11, [__t11]() -> void { __t11->OnKeyChange(); }); }()))));
    }
    ([&]() { auto __t12 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t13 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageCollider, ::ProjectZ::InGame::Things::HitType::Enemy, 4))); this->AddComponent(__t12, __t13); }());
    ([&]() { auto __t14 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t15 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_pushComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent* { auto __t17 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(this->_body->BodyBox, ([&]() { auto __t16 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)1757, __t16, [__t16](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t16->OnPush(__a0, __a1); }); }())); (__t17->CooldownTime = 50); return __t17; }()))); this->AddComponent(__t14, __t15); }());
    ([&]() { auto __t18 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t19 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* { auto __t21 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(this->_body->BodyBox, ([&]() { auto __t20 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)1758, __t20, [__t20](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t20->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())); (__t21->IsActive = false); (__t21->ArrowMultiplier = true); (__t21->BombMultiplier = true); (__t21->BoomerangMultiplier = true); (__t21->MagicRodMultiplier = true); return __t21; }()))); this->AddComponent(__t18, __t19); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent>())->__ctor(this->_sprite, ::ProjectZ::InGame::Things::Values::LayerBottom)));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossCueBall::OnKeyChange() -> void {
    if ((!this->_entered))
    {
        ::System::String* strEnterKey = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s_s(this->_enterKey, __S(7));
        if (::System::String::op_Equality(strEnterKey, __S(73)))
        {
            (this->_entered = true);
            ::ProjectZ::Game1::AudioManager->SetMusicFadeTransition(79, 2, 350.0f);
            (this->_hitComponent->IsActive = true);
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossCueBall::ToMoving() -> void {
    this->_aiComponent->ChangeState(__S(709), false);
    (this->_moveDirection = ((this->_moveDirection + this->_moveClockwise) % 4));
    if ((this->_moveDirection < 0))
    {
        (this->_moveDirection += 4);
    }
    this->_animation->Play_s(::System::String::Concat(__S(1026), ::System::ToStr(this->_moveDirection)));
    (this->_body->VelocityTarget = (::ProjectZ::InGame::GameObjects::Base::AnimationHelper::DirectionOffset->at(this->_moveDirection) * 1.25f));
    (this->_lastFrameIndex = 1);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossCueBall::UpdateMoving() -> void {
    if (((this->_lastFrameIndex == 1) && (this->_lastFrameIndex != this->_animation->get_CurrentFrameIndex())))
    {
        float posX = (this->EntityPosition->get_X() + ((::ProjectZ::InGame::GameObjects::Base::AnimationHelper::DirectionOffset->at(this->_moveDirection)).X * 22.0f));
        float posY = (this->EntityPosition->get_Y() + ((::ProjectZ::InGame::GameObjects::Base::AnimationHelper::DirectionOffset->at(this->_moveDirection)).Y * 22.0f));
        this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_s_s_b(this->Map, static_cast<int32_t>(posX), static_cast<int32_t>(posY), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(2381), ::System::String::Concat(__S(2382), ::System::ToStr(this->_moveDirection)), true)));
        if (this->_entered)
        {
            ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(2383), true, 1.0f, 0.0f, false, 0.0f);
        }
    }
    (this->_lastFrameIndex = this->_animation->get_CurrentFrameIndex());
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossCueBall::ToWaiting() -> void {
    this->_aiComponent->ChangeState(__S(708), false);
    this->_animation->Pause();
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossCueBall::ToSpinning() -> void {
    this->_aiComponent->ChangeState(__S(2380), false);
    (this->_spinStart = this->_moveDirection);
    (this->_spinCounter = 0.0f);
    (this->_spinTime = 1533.18f);
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossCueBall::UpdateSpinning() -> void {
    (this->_spinCounter += ::ProjectZ::Game1::DeltaTime);
    if ((this->_spinCounter >= this->_spinTime))
    {
        (this->_moveDirection += this->_moveClockwise);
        (this->_moveClockwise = (-this->_moveClockwise));
        this->ToMoving();
        return;
    }
    int32_t counterDir = static_cast<int32_t>((this->_spinCounter / 66.66f));
    int32_t spinDirection = ((this->_spinStart + (this->_moveClockwise * counterDir)) % 4);
    if ((spinDirection < 0))
    {
        (spinDirection += 4);
    }
    if ((spinDirection != this->_moveDirection))
    {
        (this->_count++);
    }
    if (((spinDirection != this->_moveDirection) && ((this->_count % 3) == 0)))
    {
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(2383), true, 1.0f, 0.0f, false, 0.0f);
        int32_t offset = 22;
        if ((spinDirection == 0))
        {
            this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_s_s_b(this->Map, (static_cast<int32_t>(this->EntityPosition->get_X()) - offset), static_cast<int32_t>(this->EntityPosition->get_Y()), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(2381), __S(2384), true)));
        }
        else
        {
            if ((spinDirection == 1))
            {
                this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_s_s_b(this->Map, static_cast<int32_t>(this->EntityPosition->get_X()), (static_cast<int32_t>(this->EntityPosition->get_Y()) - offset), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(2381), __S(2385), true)));
            }
            else
            {
                if ((spinDirection == 2))
                {
                    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_s_s_b(this->Map, (static_cast<int32_t>(this->EntityPosition->get_X()) + offset), static_cast<int32_t>(this->EntityPosition->get_Y()), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(2381), __S(2386), true)));
                }
                else
                {
                    if ((spinDirection == 3))
                    {
                        this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_s_s_b(this->Map, static_cast<int32_t>(this->EntityPosition->get_X()), (static_cast<int32_t>(this->EntityPosition->get_Y()) + offset), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(2381), __S(2387), true)));
                    }
                }
            }
        }
    }
    (this->_moveDirection = spinDirection);
    this->_animation->Play_s(::System::String::Concat(__S(1026), ::System::ToStr(this->_moveDirection)));
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossCueBall::InitDeath() -> void {
    ((this->_body->Velocity).X = (this->_body->VelocityTarget).X);
    ((this->_body->Velocity).Y = (this->_body->VelocityTarget).Y);
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_damageField->IsActive = false);
    (this->_pushComponent->IsActive = false);
    (this->_hitComponent->IsActive = false);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossCueBall::OnDeath(bool pieceOfPower) -> void {
    if (!::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(714)))
    {
        this->_aiComponent->ChangeState(__S(714), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossCueBall::OnDeathEnd() -> void {
    if ((!::System::String::IsNullOrEmpty(this->_saveKey)))
    {
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_saveKey, __S(73));
    }
    ::ProjectZ::Game1::AudioManager->SetMusicFadeTransition(-1, 2, 350.0f);
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(717), true, 1.0f, 0.0f, false, 0.0f);
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(197), true, 1.0f, 0.0f, false, 0.0f);
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonFairy>())->__ctor_Map_i_i_i_s(this->Map, static_cast<int32_t>(this->EntityPosition->get_X()), static_cast<int32_t>(this->EntityPosition->get_Y()), 8, static_cast<::System::String*>(nullptr))));
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossCueBall::OnCollision(::ProjectZ::InGame::Things::Values_BodyCollision collision) -> void {
    if (::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(709)))
    {
        this->ToWaiting();
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossCueBall::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    return true;
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossCueBall::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if ((((!this->_entered) || this->_aiDamageState->IsInDamageState()) || (this->_aiDamageState->CurrentLives <= 0)))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    if (::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(2380)))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::RepellingParticle;
    }
    int32_t dir = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::GetDirection(direction, 3.926991f);
    (dir = ((dir + 2) % 4));
    if ((dir == this->_moveDirection))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::RepellingParticle;
    }
    this->_aiDamageState->OnHit(gameObject, direction, hitType, damage, false);
    if ((0 < this->_aiDamageState->CurrentLives))
    {
        this->ToSpinning();
    }
    else
    {
        this->_aiComponent->ChangeState(__S(945), false);
    }
    return ::ProjectZ::InGame::Things::Values_HitCollision::Enemy;
}

// ---- ObjBird.cs
auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBird::__ctor_0() -> ::ProjectZ::InGame::GameObjects::NPCs::ObjBird* {
    this->_dropIndex = 2;
    this->_chickenList = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::NPCs::ObjBird*>>();
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(2199));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBird::__ctor_Map_i_i_b(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, bool swarmSpawn) -> ::ProjectZ::InGame::GameObjects::NPCs::ObjBird* {
    this->_dropIndex = 2;
    this->_chickenList = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::NPCs::ObjBird*>>();
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    ::Microsoft::Xna::Framework::Rectangle rectangle = ::Microsoft::Xna::Framework::Rectangle(0, 0, 14, 8);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->ResetPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -32, 16, 32));
    (this->CanReset = true);
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)2003, __t1, [__t1]() -> void { __t1->Reset(); }); }()));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -6, -8, 12, 8, 8); (__t2->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_i_i(posX, posY))); (__t2->MoveCollision = ([&]() { auto __t3 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)2004, __t3, [__t3](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t3->OnCollision(__a0); }); }())); (__t2->Bounciness = 0.25f); (__t2->Drag = 0.15f); (__t2->DragAir = 1.0f); (__t2->Gravity = -0.1f); (__t2->CollisionTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(1048713)); (__t2->AvoidTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(1048714)); return __t2; }()));
    (this->_objectField = map->GetField_i_i(posX, posY));
    (this->_swarmSpawn = swarmSpawn);
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(2534), false));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2(-8.0f, -15.0f));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateIdle = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t4 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t4->Init = ([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)2005, __t5, [__t5]() -> void { __t5->InitIdle(); }); }())); return __t4; }());
    stateIdle->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(1049), false);
            return;
        }), 500, 1500)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateWalking = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t7 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)2006, __t6, [__t6]() -> void { __t6->UpdateWalking(); }); }())); (__t7->Init = ([&]() { auto __t8 = this; return ::System::Delegate<void()>::Method((intptr_t)2007, __t8, [__t8]() -> void { __t8->InitWalk(); }); }())); return __t7; }());
    stateWalking->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(96), false);
            return;
        }), 750, 1500)));
    stateWalking->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((this->_changeDirectionSwitch = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerSwitch>())->__ctor(250))));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateFleeIdle = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t10 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t9 = this; return ::System::Delegate<void()>::Method((intptr_t)2008, __t9, [__t9]() -> void { __t9->UpdateFleeState(); }); }())); (__t10->Init = ([&]() { auto __t11 = this; return ::System::Delegate<void()>::Method((intptr_t)2005, __t11, [__t11]() -> void { __t11->InitIdle(); }); }())); return __t10; }());
    stateFleeIdle->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(2535), false);
            return;
        }), 500, 1500)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateFleeWalking = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t13 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t12 = this; return ::System::Delegate<void()>::Method((intptr_t)2008, __t12, [__t12]() -> void { __t12->UpdateFleeState(); }); }())); (__t13->Init = ([&]() { auto __t14 = this; return ::System::Delegate<void()>::Method((intptr_t)2007, __t14, [__t14]() -> void { __t14->InitWalk(); }); }())); return __t13; }());
    stateFleeWalking->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(2536), false);
            return;
        }), 750, 1500)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateFleeing = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t15 = this; return ::System::Delegate<void()>::Method((intptr_t)2009, __t15, [__t15]() -> void { __t15->UpdateFleeing(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateAttack = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t16 = this; return ::System::Delegate<void()>::Method((intptr_t)2010, __t16, [__t16]() -> void { __t16->UpdateAttack(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateThrown = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t17 = this; return ::System::Delegate<void()>::Method((intptr_t)2011, __t17, [__t17]() -> void { __t17->UpdateThrown(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* statePickedUp = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t18 = this; return ::System::Delegate<void()>::Method((intptr_t)2012, __t18, [__t18]() -> void { __t18->UpdatePickedUp(); }); }()));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->States->Add(__S(96), stateIdle);
    this->_aiComponent->States->Add(__S(1049), stateWalking);
    this->_aiComponent->States->Add(__S(2536), stateFleeIdle);
    this->_aiComponent->States->Add(__S(2535), stateFleeWalking);
    this->_aiComponent->States->Add(__S(1073), stateFleeing);
    this->_aiComponent->States->Add(__S(236), stateAttack);
    this->_aiComponent->States->Add(__S(923), stateThrown);
    this->_aiComponent->States->Add(__S(2537), statePickedUp);
    (this->_damageState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState* { auto __t19 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, this->_aiComponent, this->_sprite, 2, this->_dropIndex, true, true, 396); (__t19->OnBurn = ([&]() { auto __t20 = this; return ::System::Delegate<void()>::Method((intptr_t)2013, __t20, [__t20]() -> void { __t20->OnBurn(); }); }())); (__t19->OnDeath = ([&]() { auto __t21 = this; return ::System::Delegate<void(bool)>::Method((intptr_t)2014, __t21, [__t21](bool __a0) -> void { __t21->TrackKills(__a0); }); }())); return __t19; }()));
    this->_aiComponent->ChangeState(((::ProjectZ::Game1::RandomNumber->Next(0, 10) < 5) ? __S(96) : __S(1049)), false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* box = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -6.0f, -12.0f, 0.0f, 12.0f, 12.0f, 8.0f, true);
    if ((!swarmSpawn))
    {
        ([&]() { auto __t22 = ::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent::Index; auto __t23 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_carriableComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent* { auto __t27 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent>())->__ctor((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CRectangle>())->__ctor_CPosition_Rectangle_b(this->EntityPosition, ::Microsoft::Xna::Framework::Rectangle(-6, -14, 12, 14), false), ([&]() { auto __t24 = this; return ::System::Delegate<::Microsoft::Xna::Framework::Vector3()>::Method((intptr_t)2015, __t24, [__t24]() -> ::Microsoft::Xna::Framework::Vector3 { return __t24->CarryInit(); }); }()), ([&]() { auto __t25 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector3)>::Method((intptr_t)2016, __t25, [__t25](::Microsoft::Xna::Framework::Vector3 __a0) -> bool { return __t25->CarryUpdate(__a0); }); }()), ([&]() { auto __t26 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Vector2)>::Method((intptr_t)2017, __t26, [__t26](::Microsoft::Xna::Framework::Vector2 __a0) -> void { __t26->CarryThrow(__a0); }); }())); (__t27->IsInstant = true); (__t27->StartGrabbing = ([&]() { auto __t28 = this; return ::System::Delegate<void()>::Method((intptr_t)2018, __t28, [__t28]() -> void { __t28->StartGrabbing(); }); }())); return __t27; }()))); this->AddComponent(__t22, __t23); }());
    }
    ([&]() { auto __t29 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t30 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent* { auto __t31 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(box, ::ProjectZ::InGame::Things::HitType::Enemy, 2); (__t31->IsActive = false); return __t31; }()))); this->AddComponent(__t29, __t30); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, this->_sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent>())->__ctor(this->_body, this->_sprite)));
    ([&]() { auto __t32 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t33 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_pushComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent* { auto __t35 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(this->_body->BodyBox, ([&]() { auto __t34 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)2019, __t34, [__t34](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t34->OnPush(__a0, __a1); }); }())); (__t35->RepelMultiplier = 2.25f); return __t35; }()))); this->AddComponent(__t32, __t33); }());
    ([&]() { auto __t36 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t37 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(this->_body->BodyBox, ([&]() { auto __t38 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)2020, __t38, [__t38](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t38->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())))); this->AddComponent(__t36, __t37); }());
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow>())->__ctor_Map_GameObject_i_s(map, static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(924));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBird::TrackKills(bool pieceOfPower) -> void {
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

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBird::Reset() -> void {
    (this->_attackMode = false);
    (this->_damageField->IsActive = false);
    (this->_hitComponent->IsActive = true);
    (this->_pushComponent->IsActive = true);
    if ((static_cast<::System::Object*>(this->_carriableComponent) != static_cast<::System::Object*>(nullptr)))
    {
        (this->_carriableComponent->IsActive = true);
    }
    this->_aiComponent->ChangeState(__S(96), false);
    (this->_hitCounter = 0);
    this->DeleteBirds();
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBird::InitAttackMode() -> void {
    this->_aiComponent->ChangeState(__S(236), false);
    float radiant = (static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(0, 628)) / 100.0f);
    ::Microsoft::Xna::Framework::Vector2 offset = ::Microsoft::Xna::Framework::Vector2(::System::MathF::Sin(radiant), ::System::MathF::Cos(radiant));
    ::Microsoft::Xna::Framework::Vector2 spawnPosition = ((::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() + ::Microsoft::Xna::Framework::Vector2(0.0f, 24.0f)) + (offset * 80.0f));
    this->EntityPosition->Set_Vector2(spawnPosition);
    (this->EntityPosition->Z = 16.0f);
    (this->_damageField->IsActive = true);
    ::Microsoft::Xna::Framework::Vector2 direction = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - ::Microsoft::Xna::Framework::Vector2((this->EntityPosition->get_Position()).X, ((this->EntityPosition->get_Position()).Y - 16.0f)));
    if ((direction != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
    {
        (direction).Normalize();
    }
    (this->_body->VelocityTarget = (direction * 1.5f));
    (this->_body->IgnoresZ = true);
    (this->_body->CollisionTypes = ::ProjectZ::InGame::Things::Values_CollisionTypes::None);
    (this->_body->AvoidTypes = ::ProjectZ::InGame::Things::Values_CollisionTypes::None);
    (this->_direction = (((this->_body->VelocityTarget).X < 0.0f) ? 0 : 1));
    this->_animator->Play_s(::System::String::Concat(__S(1044), ::System::ToStr(this->_direction)));
    (this->_animator->SpeedMultiplier = 2.0f);
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBird::UpdateAttack() -> void {
    (this->_attackingCounter += ::ProjectZ::Game1::DeltaTime);
    int32_t target = ((this->_attackingCounter < 2000.0f) ? 1 : 0);
    (this->_attackTransparency = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::MoveToTarget_f_f_f(this->_attackTransparency, static_cast<float>(target), (0.1f * ::ProjectZ::Game1::TimeMultiplier)));
    (this->_sprite->Color = (::Microsoft::Xna::Framework::Color::get_White() * this->_attackTransparency));
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1127), false, 1.0f, 0.0f, false, 0.0f);
    if ((this->_attackTransparency == 0.0f))
    {
        this->_chickenList->Remove(this);
        this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBird::DeleteBirds() -> void {
    for (::ProjectZ::InGame::GameObjects::NPCs::ObjBird* chicken : ::System::iter(*(::System::Linq::Enumerable::ToList<::ProjectZ::InGame::GameObjects::NPCs::ObjBird*>(static_cast<::System::Collections::Generic::IEnumerable<::ProjectZ::InGame::GameObjects::NPCs::ObjBird*>*>(this->_chickenList)))))
    {
        this->_chickenList->Remove(chicken);
        this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(chicken));
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBird::SpawnBirds() -> void {
    if ((!this->_attackMode))
    {
        return;
    }
    ::Microsoft::Xna::Framework::Vector2 playerDir = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - this->EntityPosition->get_Position());
    if (((::ProjectZ::InGame::Map::Camera::get_ClassicMode() && ::ProjectZ::InGame::Map::MapManager::ObjLink->FieldTransition(this->_objectField)) || ((!::ProjectZ::InGame::Map::Camera::get_ClassicMode()) && ((playerDir).Length() > 140.0f))))
    {
        (this->_attackMode = false);
        (this->_hitCounter = 0);
        this->_aiComponent->ChangeState(__S(96), false);
        return;
    }
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(2538), false, 1.0f, 0.0f, false, 0.0f);
    (this->_attackCounter -= ::ProjectZ::Game1::DeltaTime);
    if ((this->_attackCounter < 0.0f))
    {
        (this->_attackCounter += static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(300, 550)));
        ::ProjectZ::InGame::GameObjects::NPCs::ObjBird* objBird = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::NPCs::ObjBird>())->__ctor_Map_i_i_b(this->Map, static_cast<int32_t>(this->EntityPosition->get_X()), static_cast<int32_t>(this->EntityPosition->get_Y()), true);
        objBird->InitAttackMode();
        ::ProjectZ::InGame::SaveLoad::AchievementManager::Earn(17, true);
        this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(objBird));
        this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(objBird));
        this->_chickenList->Add(objBird);
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBird::OnBurn() -> void {
    (this->_damageField->IsActive = false);
    (this->_hitComponent->IsActive = false);
    (this->_pushComponent->IsActive = false);
    (this->_carriableComponent->IsActive = false);
    this->_animator->Pause();
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBird::InitIdle() -> void {
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    this->_animator->Play_s(::System::String::Concat(__S(1041), ::System::ToStr(this->_direction)));
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBird::InitWalk() -> void {
    float rotation = (static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(0, 628)) / 100.0f);
    (this->_body->VelocityTarget = ((::Microsoft::Xna::Framework::Vector2(static_cast<float>(::System::Math::Sin(static_cast<double>(rotation))), static_cast<float>(::System::Math::Cos(static_cast<double>(rotation)))) * static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(25, 40))) / 100.0f));
    this->UpdateAnimation();
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBird::UpdateWalking() -> void {
    if (this->_body->IsGrounded)
    {
        ((this->_body->Velocity).Z = 0.65f);
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBird::UpdateFleeState() -> void {
    this->SpawnBirds();
    ::Microsoft::Xna::Framework::Vector2 distance = (this->EntityPosition->get_Position() - ::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position());
    if (((distance).Length() < 32.0f))
    {
        this->_aiComponent->ChangeState(__S(1073), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBird::UpdateFleeing() -> void {
    this->SpawnBirds();
    ::Microsoft::Xna::Framework::Vector2 playerDir = (this->EntityPosition->get_Position() - ::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position());
    if (((playerDir).Length() > 48.0f))
    {
        this->_aiComponent->ChangeState(__S(2536), false);
        return;
    }
    if ((playerDir != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
    {
        (playerDir).Normalize();
    }
    (this->_body->VelocityTarget = playerDir);
    this->UpdateAnimation();
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBird::UpdateAnimation() -> void {
    (this->_direction = (((this->_body->VelocityTarget).X < 0.0f) ? 0 : 1));
    this->_animator->Play_s(::System::String::Concat(__S(1044), ::System::ToStr(this->_direction)));
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBird::StartGrabbing() -> void {
    if (this->_isThrown)
    {
        (::ProjectZ::InGame::Map::MapManager::ObjLink->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle);
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBird::CarryInit() -> ::Microsoft::Xna::Framework::Vector3 {
    (this->_body->IgnoresZ = true);
    (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3::get_Zero());
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_animator->SpeedMultiplier = 2.0f);
    this->_aiComponent->ChangeState(__S(2537), false);
    return ::Microsoft::Xna::Framework::Vector3(this->EntityPosition->get_X(), this->EntityPosition->get_Y(), this->EntityPosition->Z);
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBird::CarryUpdate(::Microsoft::Xna::Framework::Vector3 position) -> bool {
    this->EntityPosition->Set_Vector3(::Microsoft::Xna::Framework::Vector3((position).X, (position).Y, (position).Z));
    return true;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBird::CarryThrow(::Microsoft::Xna::Framework::Vector2 velocity) -> void {
    (this->_isThrown = true);
    (this->_carriableComponent->Thrown = true);
    (this->_body->IgnoresZ = false);
    (this->_body->IsGrounded = false);
    (this->_body->DragAir = 0.94f);
    (this->_body->Velocity = (::Microsoft::Xna::Framework::Vector3((velocity).X, (velocity).Y, 0.0f) * 0.95f));
    this->_aiComponent->ChangeState(__S(923), false);
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBird::UpdatePickedUp() -> void {
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(2538), false, 1.0f, 0.0f, false, 0.0f);
    this->UpdateAnimation();
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBird::UpdateThrown() -> void {
    if (this->_body->IsGrounded)
    {
        (this->_body->DragAir = 1.0f);
        this->_aiComponent->ChangeState(__S(1049), false);
    }
    this->UpdateAnimation();
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBird::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if ((::ProjectZ::InGame::Things::GameSettings::NoAnimalDamage || this->_swarmSpawn))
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
    if (this->_damageState->IsInDamageState())
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    this->_damageState->SetDamageState(true);
    (this->_hitCounter++);
    if ((this->_hitCounter > 35))
    {
        (this->_attackMode = true);
    }
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(682), true, 1.0f, 0.0f, false, 0.0f);
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(2538), true, 1.0f, 0.0f, false, 0.0f);
    this->_aiComponent->ChangeState(__S(1073), false);
    ::ProjectZ::Game1::GameManager->StartDialogPath(__S(2539));
    ((this->_body->Velocity).X = ((direction).X * 3.5f));
    ((this->_body->Velocity).Y = ((direction).Y * 3.5f));
    return ::ProjectZ::InGame::Things::Values_HitCollision::Blocking;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBird::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    if ((type == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Continues))
    {
        (this->_body->Velocity = (::Microsoft::Xna::Framework::Vector3((direction).X, (direction).Y, 0.0f) * 0.65f));
        if (!::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(96)))
        {
            return true;
        }
        this->_aiComponent->ChangeState(__S(1049), false);
        float offsetAngle = ::Microsoft::Xna::Framework::MathHelper::ToRadians(static_cast<float>((::ProjectZ::Game1::RandomNumber->Next(45, 85) * ((this->_direction * 2) - 1))));
        ::Microsoft::Xna::Framework::Vector2 newDirection = (::Microsoft::Xna::Framework::Vector2((((direction).X * static_cast<float>(::System::Math::Cos(static_cast<double>(offsetAngle)))) - ((direction).Y * static_cast<float>(::System::Math::Sin(static_cast<double>(offsetAngle))))), (((direction).X * static_cast<float>(::System::Math::Sin(static_cast<double>(offsetAngle)))) + ((direction).Y * static_cast<float>(::System::Math::Cos(static_cast<double>(offsetAngle)))))) * 0.5f);
        (this->_body->VelocityTarget = newDirection);
        this->UpdateAnimation();
    }
    return true;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBird::OnCollision(::ProjectZ::InGame::Things::Values_BodyCollision moveCollision) -> void {
    if (((moveCollision & ::ProjectZ::InGame::Things::Values_BodyCollision::Floor) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)))
    {
        ((this->_body->Velocity).X = ((this->_body->Velocity).X * 0.8f));
        (this->_isThrown = false);
        (this->_carriableComponent->Thrown = false);
        return;
    }
    if ((!this->_changeDirectionSwitch->State))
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
    this->UpdateAnimation();
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBird::get_Sprite() -> ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* {
    return this->_sprite;
}

// ---- ObjWalrusSwim.cs
auto ::ProjectZ::InGame::GameObjects::NPCs::ObjWalrusSwim::__ctor_0() -> ::ProjectZ::InGame::GameObjects::NPCs::ObjWalrusSwim* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(2186));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjWalrusSwim::__ctor_Map_i_i_s(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* strSpawnKey) -> ::ProjectZ::InGame::GameObjects::NPCs::ObjWalrusSwim* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(2779), false));
    this->_animator->Play_s(__S(265));
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 16)), static_cast<float>((posY + 29)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-16, -32, 32, 32));
    (this->_spawnPosition = this->EntityPosition->get_Position());
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_body = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -16, -12, 32, 12, 8));
    (this->_spawnKey = strSpawnKey);
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateHidden = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t1->Init = ([&]() { auto __t2 = this; return ::System::Delegate<void()>::Method((intptr_t)2263, __t2, [__t2]() -> void { __t2->InitHidden(); }); }())); return __t1; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateSwim = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t4 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t3 = this; return ::System::Delegate<void()>::Method((intptr_t)2264, __t3, [__t3]() -> void { __t3->UpdateSwim(); }); }())); (__t4->Init = ([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)2265, __t5, [__t5]() -> void { __t5->InitSwim(); }); }())); return __t4; }());
    this->_aiComponent->States->Add(__S(759), stateHidden);
    this->_aiComponent->States->Add(__S(1141), stateSwim);
    this->_aiComponent->ChangeState(__S(759), false);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::OcarinaListenerComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::OcarinaListenerComponent>())->__ctor_OcarinaPlayedTemplate(([&]() { auto __t6 = this; return ::System::Delegate<void(int32_t)>::Method((intptr_t)2266, __t6, [__t6](int32_t __a0) -> void { __t6->OnSongPlayed(__a0); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent>())->__ctor(this->_sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent>())->__ctor(this->_body, this->_sprite)));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjWalrusSwim::OnSongPlayed(int32_t songIndex) -> void {
    if (!::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(this->_spawnKey), __S(73)))
    {
        return;
    }
    if (((songIndex == 0) && ::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(759))))
    {
        this->_aiComponent->ChangeState(__S(1141), false);
        ::ProjectZ::InGame::SaveLoad::AchievementManager::Earn(54, true);
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjWalrusSwim::SpawnSplash() -> void {
    if (this->_init)
    {
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(2785), true, 1.0f, 0.0f, false, 0.0f);
    }
    (this->_init = true);
    ::ProjectZ::InGame::GameObjects::Effects::ObjAnimator* splashAnimator0 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_i_i_s_s_b(this->Map, (static_cast<int32_t>(this->EntityPosition->get_X()) - 6), (static_cast<int32_t>(this->EntityPosition->get_Y()) + 1), 0, 0, ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(693), __S(96), true);
    ::ProjectZ::InGame::GameObjects::Effects::ObjAnimator* splashAnimator1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_i_i_s_s_b(this->Map, (static_cast<int32_t>(this->EntityPosition->get_X()) + 6), (static_cast<int32_t>(this->EntityPosition->get_Y()) + 2), 0, 0, ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(693), __S(96), true);
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(splashAnimator0));
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(splashAnimator1));
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjWalrusSwim::InitHidden() -> void {
    (this->_moveCounter = 0.0f);
    (this->_sprite->IsVisible = false);
    this->SpawnSplash();
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjWalrusSwim::InitSwim() -> void {
    (this->_despawnTime = 0.0f);
    (this->_dialog = false);
    (this->_sprite->IsVisible = true);
    this->EntityPosition->Set_Vector2(this->_spawnPosition);
    this->SpawnSplash();
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjWalrusSwim::UpdateSwim() -> void {
    (this->_moveCounter += ::ProjectZ::Game1::DeltaTime);
    if ((!::ProjectZ::Game1::GameManager->InGameOverlay->TextboxOverlay->IsOpen))
    {
        (this->_despawnTime += ::ProjectZ::Game1::DeltaTime);
        if ((this->_despawnTime > 5000.0f))
        {
            this->_aiComponent->ChangeState(__S(759), false);
        }
    }
    if (((!this->_dialog) && (this->_moveCounter > 2000.0f)))
    {
        ::Microsoft::Xna::Framework::Vector2 playerDistance = (this->EntityPosition->get_Position() - ::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position());
        if (((playerDistance).Length() < 80.0f))
        {
            (this->_dialog = true);
            ::ProjectZ::Game1::GameManager->StartDialogPath(__S(2786));
        }
    }
    ::Microsoft::Xna::Framework::Vector2 offset = ::Microsoft::Xna::Framework::Vector2(0.0f, static_cast<float>(static_cast<int32_t>(::System::MathF::Round(::System::MathF::Cos((((this->_moveCounter / 2000.0f) * 3.1415927f) * 2.0f))))));
    this->EntityPosition->Set_Vector2((this->_spawnPosition + offset));
    this->_animator->Play_s(::System::String::Concat(__S(2705), (((offset).Y > 0.0f) ? __S(1069) : __S(1070))));
}

// ---- ObjButton.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjButton::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Things::ObjButton* {
    this->_pushTime = 200;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(653));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjButton::__ctor_Map_i_i_s(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* strKey) -> ::ProjectZ::InGame::GameObjects::Things::ObjButton* {
    this->_pushTime = 200;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    if ((::System::String::op_Equality(strKey, __S(1446)) && (!::ProjectZ::InGame::Things::GameSettings::Unmissables)))
    {
        return this;
    }
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(0, 0, 16, 16));
    (this->_strKey = strKey);
    (this->_collisionComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BoxCollisionComponent>())->__ctor((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, 5.0f, 3.0f, 6.0f, 3.0f, 2.0f), ::ProjectZ::InGame::Things::Values_CollisionTypes::Normal));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawSpriteComponent>())->__ctor_s_CPosition_Vector2_i(__S(653), this->EntityPosition, ::Microsoft::Xna::Framework::Vector2::get_Zero(), ::ProjectZ::InGame::Things::Values::LayerBottom));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::ObjectCollisionComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::ObjectCollisionComponent>())->__ctor_Rectangle_ObjectCollisionTemplate(::Microsoft::Xna::Framework::Rectangle((posX + 3), (posY + 3), 10, 10), ([&]() { auto __t1 = this; return ::System::Delegate<void(::ProjectZ::InGame::GameObjects::Base::GameObject*)>::Method((intptr_t)1467, __t1, [__t1](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0) -> void { __t1->OnCollision(__a0); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t2 = this; return ::System::Delegate<void()>::Method((intptr_t)1468, __t2, [__t2]() -> void { __t2->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_collisionComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_sprite));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent>())->__ctor_KeyChangeTemplate(([&]() { auto __t3 = this; return ::System::Delegate<void()>::Method((intptr_t)1469, __t3, [__t3]() -> void { __t3->OnKeyChange(); }); }()))));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjButton::OnKeyChange() -> void {
    if (((!::System::String::IsNullOrEmpty(this->_strKey)) && ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(this->_strKey), __S(73))))
    {
        this->Activate();
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjButton::Update() -> void {
    if (this->_isActivated)
    {
        return;
    }
    if (this->_isColliding)
    {
        (this->_counter -= ::ProjectZ::Game1::DeltaTime);
        if ((this->_counter <= 0.0f))
        {
            ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1116), true, 1.0f, 0.0f, false, 0.0f);
            if ((!::System::String::IsNullOrEmpty(this->_strKey)))
            {
                ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_strKey, __S(73));
            }
            this->Activate();
        }
    }
    else
    {
        (this->_counter = static_cast<float>(this->_pushTime));
    }
    (this->_isColliding = false);
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjButton::OnCollision(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject) -> void {
    if (::ProjectZ::InGame::Map::MapManager::ObjLink->IsGrounded())
    {
        (this->_isColliding = true);
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjButton::Activate() -> void {
    if (this->_isActivated)
    {
        return;
    }
    (this->_isActivated = true);
    ((this->_collisionComponent->CollisionBox->Box).Depth = 0.0f);
    ((this->_sprite->Sprite->SourceRectangle).X += 16);
}

// ---- ObjCandyGrabberControls.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjCandyGrabberControls::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Things::ObjCandyGrabberControls* {
    this->_animationSpeed = 100;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(::ProjectZ::InGame::GameObjects::Things::ObjCandyGrabberControls::get_ControlsTexture());
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjCandyGrabberControls::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Things::ObjCandyGrabberControls* {
    this->_animationSpeed = 100;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->_sourceTop = ::ProjectZ::InGame::Graphics::Resources::SourceRectangle(::ProjectZ::InGame::GameObjects::Things::ObjCandyGrabberControls::get_ControlsTexture()));
    (this->_sourceButton0 = ::ProjectZ::InGame::Graphics::Resources::SourceRectangle(__S(1465)));
    (this->_sourceButton1 = ::ProjectZ::InGame::Graphics::Resources::SourceRectangle(__S(1466)));
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(0, 0, 16, 16));
    (this->_collisionBox = ::ProjectZ::Base::Box(static_cast<float>((posX + 6)), static_cast<float>((posY + 32)), 0.0f, 4.0f, 10.0f, 8.0f));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1481, __t1, [__t1]() -> void { __t1->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent>())->__ctor_DrawTemplate_i_CPosition(([&]() { auto __t2 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)1482, __t2, [__t2](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t2->Draw(__a0); }); }()), ::ProjectZ::InGame::Things::Values::LayerBottom, this->EntityPosition)));
    this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjCandyGrabberControls::Update() -> void {
    (this->_buttonFrame = ((static_cast<int32_t>(::ProjectZ::Game1::TotalGameTime) % (2 * this->_animationSpeed)) / this->_animationSpeed));
    bool allowedToStartGame = ((::ProjectZ::InGame::Map::MapManager::ObjLink->get_Body()->BodyBox->Box).Intersects(this->_collisionBox) && ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(__S(1461)), __S(73)));
    ::ProjectZ::Game1::GameManager->SaveManager->SetBool(__S(1460), allowedToStartGame);
    if (allowedToStartGame)
    {
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(__S(1464), __S(73));
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjCandyGrabberControls::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::get_SprObjects(), (this->EntityPosition->get_Position() + ::Microsoft::Xna::Framework::Vector2(1.0f, 1.0f)), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(this->_sourceTop)), ::Microsoft::Xna::Framework::Color::get_White());
    bool pressFirstButton = ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(__S(1457)), __S(73));
    spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::get_SprObjects(), (this->EntityPosition->get_Position() + ::Microsoft::Xna::Framework::Vector2(1.0f, 17.0f)), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(((pressFirstButton && (this->_buttonFrame == 1)) ? this->_sourceButton1 : this->_sourceButton0))), ::Microsoft::Xna::Framework::Color::get_White());
    bool pressSecondButton = ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(__S(1458)), __S(73));
    spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::get_SprObjects(), (this->EntityPosition->get_Position() + ::Microsoft::Xna::Framework::Vector2(9.0f, 17.0f)), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(((pressSecondButton && (this->_buttonFrame == 1)) ? this->_sourceButton1 : this->_sourceButton0))), ::Microsoft::Xna::Framework::Color::get_White());
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjCandyGrabberControls::get_ControlsTexture() -> ::System::String* {
    // 3DS port (hand edit): "Nintendo" uses the same (non reversed) texture as XBox, see ControlHandler::Initialize.
    bool swap = (bool)(::ProjectZ::InGame::Controls::ControlHandler::get_ReverseTrendyLabels() ^ ::ProjectZ::InGame::Things::GameSettings::SwapButtons);
    return ([&]() -> ::System::String* {  auto __t1 = ::System::ValueTuple<::System::String*, bool>(::ProjectZ::InGame::Things::GameSettings::Controller, swap); {  if (::System::String::op_Equality((__t1).Item1, __S(48)) && ((__t1).Item2 == false)) return __S(1467); } {  if (::System::String::op_Equality((__t1).Item1, __S(48)) && ((__t1).Item2 == true)) return __S(1468); } {  if (::System::String::op_Equality((__t1).Item1, __S(49)) && ((__t1).Item2 == false)) return __S(1467); } {  if (::System::String::op_Equality((__t1).Item1, __S(49)) && ((__t1).Item2 == true)) return __S(1468); } {  if (::System::String::op_Equality((__t1).Item1, __S(50)) && ((__t1).Item2 == false)) return __S(1469); } {  if (::System::String::op_Equality((__t1).Item1, __S(50)) && ((__t1).Item2 == true)) return __S(1470); } {  if (true) return __S(1467); } return ::System::switch_fail<::System::String*>(); }());
}

// ---- ObjDoor.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjDoor::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Things::ObjDoor* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1500));
    (this->EditorColor = (::Microsoft::Xna::Framework::Color::get_Yellow() * 0.65f));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjDoor::__ctor_Map_i_i_i_i_s_s_s_i_i_b(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, int32_t width, int32_t height, ::System::String* entryId, ::System::String* nextMapId, ::System::String* exitId, int32_t direction, int32_t mode, bool savePosition) -> ::ProjectZ::InGame::GameObjects::Things::ObjDoor* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(0, 0, width, height));
    if ((this->Map->Is2dMap || (mode != 1)))
    {
        (this->_collisionRectangle = ::Microsoft::Xna::Framework::Rectangle(posX, posY, width, height));
    }
    else
    {
        (this->_collisionRectangle = ::Microsoft::Xna::Framework::Rectangle((posX + 6), (posY + 6), (width - 12), (height - 12)));
        (this->_positionOffset = 4);
    }
    if ((mode == 4))
    {
        ((this->_collisionRectangle).Height = 10);
    }
    (this->_entryId = entryId);
    (this->_direction = direction);
    (this->_mode = mode);
    (this->_savePosition = savePosition);
    if ((!::System::String::op_Equality(this->_entryId, static_cast<::System::String*>(nullptr)) && ::System::String::op_Equality(::ProjectZ::InGame::Map::MapManager::ObjLink->NextMapPositionId, this->_entryId)))
    {
        if ((::System::String::op_Equality(map->MapName, __S(1501)) && (::System::String::op_Equality(entryId, __S(1502)) || ::System::String::op_Equality(entryId, __S(1503)))))
        {
            (this->_backdoorLevel8 = true);
        }
        this->PlacePlayer();
    }
    (this->_nextMap = nextMapId);
    (this->_exitId = exitId);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* collisionBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, 0.0f, 0.0f, 0.0f, static_cast<float>(width), static_cast<float>(height), 4.0f, true);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BoxCollisionComponent>())->__ctor(collisionBox, ::ProjectZ::InGame::Things::Values_CollisionTypes::Passageway)));
    if (((!::System::String::IsNullOrEmpty(this->_nextMap)) && (!::System::String::IsNullOrEmpty(this->_exitId))))
    {
        this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1508, __t1, [__t1]() -> void { __t1->Update(); }); }()))));
        this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::ObjectCollisionComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::ObjectCollisionComponent>())->__ctor_Rectangle_ObjectCollisionTemplate(this->_collisionRectangle, ([&]() { auto __t2 = this; return ::System::Delegate<void(::ProjectZ::InGame::GameObjects::Base::GameObject*)>::Method((intptr_t)1509, __t2, [__t2](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0) -> void { __t2->OnCollision(__a0); }); }()))));
    }
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjDoor::Update() -> void {
    (this->_wasColliding = this->_isColliding);
    (this->_isColliding = false);
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjDoor::OnCollision(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject) -> void {
    if ((((this->_mode == 1) && (!::ProjectZ::InGame::Map::MapManager::ObjLink->IsGrounded())) && (!this->Map->Is2dMap)))
    {
        return;
    }
    if ((((this->_mode == 3) && (!::ProjectZ::InGame::Map::MapManager::ObjLink->IsDiving())) && (!this->Map->Is2dMap)))
    {
        return;
    }
    if (::ProjectZ::InGame::Map::MapManager::ObjLink->IsRailJumping())
    {
        return;
    }
    (this->_isColliding = true);
    if ((((::ProjectZ::InGame::Map::MapManager::ObjLink->WasHoleReset || ::ProjectZ::InGame::Map::MapManager::ObjLink->IsDying()) || this->_wasColliding) || this->_isTransitioning))
    {
        return;
    }
    (this->_isTransitioning = true);
    ::Microsoft::Xna::Framework::Vector2 transitionEnd = ::Microsoft::Xna::Framework::Vector2((static_cast<float>((this->_collisionRectangle).X) + (static_cast<float>((this->_collisionRectangle).Width) / 2.0f)), ((static_cast<float>((this->_collisionRectangle).Y) + (static_cast<float>((this->_collisionRectangle).Height) / 2.0f)) + (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Body()->get_Height() / 2.0f)));
    ::Microsoft::Xna::Framework::Color color = ::ProjectZ::InGame::Things::Values::MapTransitionColor;
    bool colorMode = false;
    if ((this->_mode == 0))
    {
        if ((this->_direction == 1))
        {
            ((transitionEnd).Y = static_cast<float>(((this->_collisionRectangle).Y + 8)));
        }
        else
        {
            if ((this->_direction == 3))
            {
                ((transitionEnd).Y = static_cast<float>(((this->_collisionRectangle).Y + 16)));
            }
        }
        if ((!this->Map->Is2dMap))
        {
            (::ProjectZ::InGame::Map::MapManager::ObjLink->Direction = ((this->_direction + 2) % 4));
        }
        if ((this->Map->Is2dMap && ((this->_direction % 2) == 0)))
        {
            ((transitionEnd).Y = static_cast<float>((this->_collisionRectangle).get_Bottom()));
        }
    }
    else
    {
        if ((this->_mode == 3))
        {
            if (this->Map->Is2dMap)
            {
                if ((this->_direction == 0))
                {
                    (transitionEnd = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() + ::Microsoft::Xna::Framework::Vector2(8.0f, 0.0f)));
                }
                else
                {
                    if ((this->_direction == 2))
                    {
                        (transitionEnd = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() + ::Microsoft::Xna::Framework::Vector2(-8.0f, 0.0f)));
                    }
                    else
                    {
                        if ((this->_direction == 3))
                        {
                            (transitionEnd = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() + ::Microsoft::Xna::Framework::Vector2(((::ProjectZ::InGame::Map::MapManager::ObjLink->GetSwimVelocity()).X * 8.0f), -8.0f)));
                        }
                    }
                }
                (::ProjectZ::InGame::Map::MapManager::ObjLink->Direction = 3);
            }
            else
            {
                (transitionEnd = ::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position());
            }
        }
        else
        {
            if ((this->_mode == 5))
            {
                (transitionEnd = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() + ((::ProjectZ::InGame::Map::MapManager::ObjLink->get_Body()->VelocityTarget * 60.0f) * 0.35f)));
                (color = ::Microsoft::Xna::Framework::Color::get_White());
                (colorMode = true);
            }
        }
    }
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1504), true, 1.0f, 0.0f, false, 0.0f);
    (::ProjectZ::InGame::Map::MapManager::ObjLink->MapTransitionStart = ::System::Nullable<::Microsoft::Xna::Framework::Vector2>((::Microsoft::Xna::Framework::Vector2)(::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position())));
    (::ProjectZ::InGame::Map::MapManager::ObjLink->MapTransitionEnd = ::System::Nullable<::Microsoft::Xna::Framework::Vector2>((::Microsoft::Xna::Framework::Vector2)(transitionEnd)));
    (::ProjectZ::InGame::Map::MapManager::ObjLink->TransitionOutWalking = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() != transitionEnd));
    ::ProjectZ::InGame::GameSystems::MapTransitionSystem* transitionSystem = ::System::cast<::ProjectZ::InGame::GameSystems::MapTransitionSystem>(::ProjectZ::Game1::GameManager->GameSystems->get_Item(::System::TypeOf<::ProjectZ::InGame::GameSystems::MapTransitionSystem>()));
    transitionSystem->AppendMapChange_s_s_b_b_Color_b(this->_nextMap, this->_exitId, false, false, color, colorMode);
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjDoor::PlacePlayer() -> void {
    (this->_isColliding = true);
    (this->_wasColliding = true);
    ::Microsoft::Xna::Framework::Vector2 transitionStart = ::Microsoft::Xna::Framework::Vector2((static_cast<float>((this->_collisionRectangle).X) + (static_cast<float>((this->_collisionRectangle).Width) / 2.0f)), ((static_cast<float>((this->_collisionRectangle).Y) + (static_cast<float>((this->_collisionRectangle).Height) / 2.0f)) + (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Body()->get_Height() / 2.0f)));
    ::Microsoft::Xna::Framework::Vector2 transitionEnd = transitionStart;
    if (((this->_mode == 0) || (this->_mode == 1)))
    {
        if ((::ProjectZ::InGame::Map::MapManager::ObjLink->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::OcarinaTeleport))
        {
            if ((this->_direction == 0))
            {
                ((transitionEnd).X = ((static_cast<float>((this->_collisionRectangle).X) - ::System::MathF::Ceiling((::ProjectZ::InGame::Map::MapManager::ObjLink->get_Body()->get_Width() / 2.0f))) - static_cast<float>(this->_positionOffset)));
            }
            else
            {
                if ((this->_direction == 1))
                {
                    ((transitionEnd).Y = static_cast<float>(((this->_collisionRectangle).Y - this->_positionOffset)));
                }
                else
                {
                    if ((this->_direction == 2))
                    {
                        ((transitionEnd).X = ((static_cast<float>(((this->_collisionRectangle).X + (this->_collisionRectangle).Width)) + ::System::MathF::Ceiling((::ProjectZ::InGame::Map::MapManager::ObjLink->get_Body()->get_Width() / 2.0f))) + static_cast<float>(this->_positionOffset)));
                    }
                    else
                    {
                        if ((this->_direction == 3))
                        {
                            ((transitionEnd).Y = ((static_cast<float>(((this->_collisionRectangle).Y + (this->_collisionRectangle).Height)) + ::ProjectZ::InGame::Map::MapManager::ObjLink->get_Body()->get_Height()) + static_cast<float>(this->_positionOffset)));
                        }
                    }
                }
            }
        }
        if (this->Map->Is2dMap)
        {
            if (((this->_direction % 2) == 0))
            {
                ((transitionStart).Y = static_cast<float>((this->_collisionRectangle).get_Bottom()));
                ((transitionEnd).Y = static_cast<float>((this->_collisionRectangle).get_Bottom()));
            }
            if ((this->_direction == 1))
            {
                ((transitionEnd).Y -= 4.0f);
            }
            if ((this->_direction == 3))
            {
                ((transitionEnd).Y += 4.0f);
            }
        }
    }
    else
    {
        if ((this->_mode == 2))
        {
            (::ProjectZ::InGame::Map::MapManager::ObjLink->NextMapFallStart = true);
        }
        else
        {
            if ((this->_mode == 3))
            {
                if ((this->_direction == 0))
                {
                    ((transitionEnd).X = ((static_cast<float>((this->_collisionRectangle).X) - ::System::MathF::Ceiling((::ProjectZ::InGame::Map::MapManager::ObjLink->get_Body()->get_Width() / 2.0f))) - static_cast<float>(this->_positionOffset)));
                }
                else
                {
                    if ((this->_direction == 1))
                    {
                        ((transitionEnd).Y = static_cast<float>(((this->_collisionRectangle).Y - this->_positionOffset)));
                    }
                    else
                    {
                        if ((this->_direction == 2))
                        {
                            ((transitionEnd).X = ((static_cast<float>(((this->_collisionRectangle).X + (this->_collisionRectangle).Width)) + ::System::MathF::Ceiling((::ProjectZ::InGame::Map::MapManager::ObjLink->get_Body()->get_Width() / 2.0f))) + static_cast<float>(this->_positionOffset)));
                        }
                        else
                        {
                            if ((this->_direction == 3))
                            {
                                ((transitionEnd).Y = ((static_cast<float>(((this->_collisionRectangle).Y + (this->_collisionRectangle).Height)) + ::ProjectZ::InGame::Map::MapManager::ObjLink->get_Body()->get_Height()) + static_cast<float>(this->_positionOffset)));
                            }
                        }
                    }
                }
            }
            else
            {
                if ((this->_mode == 4))
                {
                }
                else
                {
                    if ((this->_mode == 5))
                    {
                        (transitionEnd = (transitionStart + ((::Microsoft::Xna::Framework::Vector2(0.0f, -0.5f) * 60.0f) * 0.35f)));
                    }
                    else
                    {
                        if ((this->_mode == 6))
                        {
                            (::ProjectZ::InGame::Map::MapManager::ObjLink->NextMapFallRotateStart = true);
                        }
                    }
                }
            }
        }
    }
    if (this->_savePosition)
    {
        (::ProjectZ::InGame::Map::MapManager::ObjLink->SaveMap = this->Map->MapName);
        (::ProjectZ::InGame::Map::MapManager::ObjLink->SavePosition = transitionEnd);
        (::ProjectZ::InGame::Map::MapManager::ObjLink->SaveDirection = (::System::String::op_Equality(this->_entryId, __S(1505)) ? 3 : this->_direction));
        if (::ProjectZ::InGame::Things::GameSettings::Autosave)
        {
            ::ProjectZ::InGame::SaveLoad::SettingsSaveLoad::SaveSettings();
            ::ProjectZ::InGame::SaveLoad::SaveGameSaveLoad::SaveGame(::ProjectZ::Game1::GameManager, true);
            ::ProjectZ::InGame::SaveLoad::AchievementManager::Save();
        }
    }
    if (this->_backdoorLevel8)
    {
        (::ProjectZ::InGame::Map::MapManager::ObjLink->SaveMap = __S(1501));
        (::ProjectZ::InGame::Map::MapManager::ObjLink->SavePosition = ::Microsoft::Xna::Framework::Vector2(576.0f, 1028.0f));
        (::ProjectZ::InGame::Map::MapManager::ObjLink->SaveDirection = 1);
    }
    (::ProjectZ::InGame::Map::MapManager::ObjLink->NextMapPositionStart = ::System::Nullable<::Microsoft::Xna::Framework::Vector2>((::Microsoft::Xna::Framework::Vector2)(transitionStart)));
    (::ProjectZ::InGame::Map::MapManager::ObjLink->NextMapPositionEnd = ::System::Nullable<::Microsoft::Xna::Framework::Vector2>((::Microsoft::Xna::Framework::Vector2)(transitionEnd)));
    (::ProjectZ::InGame::Map::MapManager::ObjLink->TransitionInWalking = (transitionStart != transitionEnd));
    (::ProjectZ::InGame::Map::MapManager::ObjLink->DirectionEntry = this->_direction);
    if ((this->_mode == 7))
    {
        (::ProjectZ::InGame::Map::MapManager::ObjLink->Fall2DEntry = true);
        (::ProjectZ::InGame::Map::MapManager::ObjLink->NextMapPositionEnd = ::System::Nullable<::Microsoft::Xna::Framework::Vector2>{});
    }
}

// ---- ObjNote.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjNote::__ctor(::ProjectZ::InGame::Map::Map* map, ::Microsoft::Xna::Framework::Vector2 position, int32_t direction) -> ::ProjectZ::InGame::GameObjects::Things::ObjNote* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f((position).X, (position).Y, 8.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-4, -32, 8, 32));
    (this->_startPosition = ::Microsoft::Xna::Framework::Vector3(this->EntityPosition->get_X(), this->EntityPosition->get_Y(), this->EntityPosition->Z));
    (this->_endPosition = (this->_startPosition + ::Microsoft::Xna::Framework::Vector3(static_cast<float>((15 * direction)), 0.0f, 17.0f)));
    (this->_moveDir = (::Microsoft::Xna::Framework::Vector2((this->_endPosition).X, ((this->_endPosition).Y + (this->_endPosition).Z)) - ::Microsoft::Xna::Framework::Vector2((this->_startPosition).X, ((this->_startPosition).Y + (this->_startPosition).Z))));
    (this->_moveDir).Normalize();
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_s_CPosition_Vector2(__S(1602), this->EntityPosition, ::Microsoft::Xna::Framework::Vector2::get_Zero()));
    (this->_sprite->Color = ::Microsoft::Xna::Framework::Color::get_Transparent());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1603, __t1, [__t1]() -> void { __t1->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent>())->__ctor(this->_sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjNote::Update() -> void {
    (this->_counter += ::ProjectZ::Game1::DeltaTime);
    float transparency = 1.0f;
    if ((this->_counter > 900.0f))
    {
        (transparency = ((1000.0f - this->_counter) / 100.0f));
    }
    else
    {
        if ((this->_counter < 100.0f))
        {
            (transparency = (this->_counter / 100.0f));
        }
    }
    (this->_sprite->Color = (::Microsoft::Xna::Framework::Color::get_White() * transparency));
    float percentage = (this->_counter / 1000.0f);
    ::Microsoft::Xna::Framework::Vector3 newPosition = ::Microsoft::Xna::Framework::Vector3::Lerp(this->_startPosition, this->_endPosition, percentage);
    this->EntityPosition->Set_Vector3(newPosition);
    (this->_sprite->DrawOffset = (::Microsoft::Xna::Framework::Vector2(-3.0f, -12.0f) + ((this->_moveDir * ::System::MathF::Sin((this->_counter * 0.015f))) * 1.25f)));
    if ((this->_counter > 1000.0f))
    {
        this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    }
}

// ---- ObjPickupAnimation.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjPickupAnimation::__ctor(::ProjectZ::InGame::Map::Map* map, float posX, float posY) -> ::ProjectZ::InGame::GameObjects::Things::ObjPickupAnimation* {
    this->_sourceRectangle0 = ::Microsoft::Xna::Framework::Rectangle(66, 258, 12, 12);
    this->_sourceRectangle1 = ::Microsoft::Xna::Framework::Rectangle(80, 256, 16, 16);
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->SprEditorImage = ::ProjectZ::InGame::Graphics::Resources::get_SprItem());
    (this->EditorIconSource = ::Microsoft::Xna::Framework::Rectangle(64, 168, 16, 16));
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(posX, posY, 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-29, -29, 58, 58));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1619, __t1, [__t1]() -> void { __t1->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent>())->__ctor_DrawTemplate_i_CPosition(([&]() { auto __t2 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)1620, __t2, [__t2](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t2->Draw(__a0); }); }()), ::ProjectZ::InGame::Things::Values::LayerPlayer, this->EntityPosition)));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjPickupAnimation::Update() -> void {
    if ((this->_state == 0))
    {
        if ((this->_counter > 380.0))
        {
            (this->_state = 1);
            (this->_counter = 0.0);
        }
    }
    else
    {
        if ((this->_state == 1))
        {
            if ((this->_counter > 66.0))
            {
                (this->_state = 2);
                (this->_counter = 0.0);
            }
        }
        else
        {
            if ((this->_state == 2))
            {
                if ((this->_counter > 116.0))
                {
                    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
                }
            }
        }
    }
    (this->_counter += static_cast<double>(::ProjectZ::Game1::DeltaTime));
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjPickupAnimation::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    if ((this->_state == 0))
    {
        {
            int32_t y = 0;
            for (; (y < 2); (y++))
            {
                {
                    int32_t x = 0;
                    for (; (x < 2); (x++))
                    {
                        float distance = static_cast<float>((23.0 * (1.0 - (this->_counter / 380.0))));
                        ::Microsoft::Xna::Framework::Vector2 position = ((this->EntityPosition->get_Position() + (::Microsoft::Xna::Framework::Vector2(static_cast<float>(((x * 2) - 1)), static_cast<float>(((y * 2) - 1))) * distance)) + ::Microsoft::Xna::Framework::Vector2(-6.0f, -6.0f));
                        spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::get_SprItem(), position, ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(this->_sourceRectangle0)), ::Microsoft::Xna::Framework::Color::get_White());
                    }
                }
            }
        }
    }
    else
    {
        if ((this->_state == 1))
        {
            spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::get_SprItem(), (this->EntityPosition->get_Position() + ::Microsoft::Xna::Framework::Vector2(-6.0f, -6.0f)), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(this->_sourceRectangle0)), ::Microsoft::Xna::Framework::Color::get_White());
        }
        else
        {
            if ((this->_state == 2))
            {
                spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::get_SprItem(), (this->EntityPosition->get_Position() + ::Microsoft::Xna::Framework::Vector2(-8.0f, -8.0f)), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(this->_sourceRectangle1)), ::Microsoft::Xna::Framework::Color::get_White());
            }
        }
    }
}

// ---- ObjSlow.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjSlow::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Things::ObjSlow* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1633));
    (this->EditorColor = (::Microsoft::Xna::Framework::Color::get_Orange() * 0.5f));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjSlow::__ctor_Map_i_i_f(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, float slowdownPercentage) -> ::ProjectZ::InGame::GameObjects::Things::ObjSlow* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->_slowdownPercentage = slowdownPercentage);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(0, 0, 16, 16));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* collisionBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, 0.0f, 0.0f, 0.0f, 16.0f, 16.0f, 4.0f, true);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BoxCollisionComponent>())->__ctor(collisionBox, ::ProjectZ::InGame::Things::Values_CollisionTypes::Passageway)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::ObjectCollisionComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::ObjectCollisionComponent>())->__ctor_Rectangle_ObjectCollisionTemplate(::Microsoft::Xna::Framework::Rectangle(posX, posY, 16, 12), ([&]() { auto __t1 = this; return ::System::Delegate<void(::ProjectZ::InGame::GameObjects::Base::GameObject*)>::Method((intptr_t)1651, __t1, [__t1](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0) -> void { __t1->OnCollision(__a0); }); }()))));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjSlow::OnCollision(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject) -> void {
    ::ProjectZ::InGame::Map::MapManager::ObjLink->SlowDown(this->_slowdownPercentage);
}

// ---- ObjStoneRespawner.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjStoneRespawner::__ctor(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* spriteId, ::System::String* spawnItem, ::System::String* pickupKey, ::System::String* dialogPath, bool isHeavy, bool potMessage, bool fromSpawner, bool itemsRespawn) -> ::ProjectZ::InGame::GameObjects::Things::ObjStoneRespawner* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(0, 0, 16, 16));
    (this->_spriteId = spriteId);
    (this->_pickupKey = pickupKey);
    (this->_dialogPath = dialogPath);
    (this->_isHeavy = isHeavy);
    (this->_potMessage = potMessage);
    (this->_respawnedStone = fromSpawner);
    (this->_itemRespawns = itemsRespawn);
    if (!::System::String::op_Equality(spawnItem, __S(473)))
    {
        (this->_spawnItem = spawnItem);
    }
    else
    {
        (this->_spawnItem = __S(0));
    }
    (this->_lastFieldTime = this->Map->GetUpdateState_Vector2(this->EntityPosition->get_Position()));
    (this->_objectField = this->Map->GetField_Vector2(::Microsoft::Xna::Framework::Vector2(static_cast<float>((posX + 8)), static_cast<float>((posY + 8)))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1668, __t1, [__t1]() -> void { __t1->Update(); }); }()))));
    this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjStoneRespawner::Update() -> void {
    if (this->_respawnedStone)
    {
        this->DeleteThis();
        return;
    }
    if (::ProjectZ::InGame::Map::Camera::get_ClassicMode())
    {
        if (::ProjectZ::InGame::Map::MapManager::ObjLink->FieldTransition(this->_objectField))
        {
            this->SpawnStone();
        }
    }
    else
    {
        int32_t updateState = this->Map->GetUpdateState_Vector2(this->EntityPosition->get_Position());
        if ((this->_lastFieldTime < updateState))
        {
            this->SpawnStone();
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjStoneRespawner::DeleteThis() -> void {
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjStoneRespawner::SpawnStone() -> void {
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    ::System::String* spawnedItem = (this->_itemRespawns ? this->_spawnItem : static_cast<::System::String*>(nullptr));
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjStone>())->__ctor(this->Map, static_cast<int32_t>(this->EntityPosition->get_X()), static_cast<int32_t>(this->EntityPosition->get_Y()), this->_spriteId, spawnedItem, this->_pickupKey, this->_dialogPath, this->_isHeavy, this->_potMessage, this->_itemRespawns)));
}

// ---- ObjWeatherBird.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjWeatherBird::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Things::ObjWeatherBird* {
    this->_moveOffset = ::System::Array<::Microsoft::Xna::Framework::Point>::Of({::Microsoft::Xna::Framework::Point(-1, 0), ::Microsoft::Xna::Framework::Point(0, -1), ::Microsoft::Xna::Framework::Point(1, 0), ::Microsoft::Xna::Framework::Point(0, 1)});
    this->_allowedDirection = 1;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1673));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjWeatherBird::__ctor_Map_i_i_s(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* saveKey) -> ::ProjectZ::InGame::GameObjects::Things::ObjWeatherBird* {
    this->_moveOffset = ::System::Array<::Microsoft::Xna::Framework::Point>::Of({::Microsoft::Xna::Framework::Point(-1, 0), ::Microsoft::Xna::Framework::Point(0, -1), ::Microsoft::Xna::Framework::Point(1, 0), ::Microsoft::Xna::Framework::Point(0, 1)});
    this->_allowedDirection = 1;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 1)), static_cast<float>((posY + 30)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(0, -30, 16, 32));
    (this->_saveKey = saveKey);
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown* movingTrigger = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(500, ([&]() { auto __t1 = this; return ::System::Delegate<void(double)>::Method((intptr_t)1685, __t1, [__t1](double __a0) -> void { __t1->MoveTick(__a0); }); }()), ([&]() { auto __t2 = this; return ::System::Delegate<void()>::Method((intptr_t)1686, __t2, [__t2]() -> void { __t2->MoveEnd(); }); }()), true);
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->States->Add(__S(96), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t3 = this; return ::System::Delegate<void()>::Method((intptr_t)1687, __t3, [__t3]() -> void { __t3->UpdateIdle(); }); }())));
    ([&]() { auto __t4 = this->_aiComponent->States; auto __t5 = __S(709); auto __t6 = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t7 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t7->Init = ([&]() { auto __t8 = this; return ::System::Delegate<void()>::Method((intptr_t)1688, __t8, [__t8]() -> void { __t8->InitMoving(); }); }())); auto __t9 = __t7->Trigger; __t9->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>(movingTrigger)); return __t7; }()); __t4->Add(__t5, __t6); }());
    this->_aiComponent->States->Add(__S(1476), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0());
    if ((!::System::String::op_Equality(this->_saveKey, static_cast<::System::String*>(nullptr)) && ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(this->_saveKey), __S(73))))
    {
        this->EntityPosition->Set_Vector2(::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() - 16.0f)));
        this->_aiComponent->ChangeState(__S(1476), false);
    }
    else
    {
        this->_aiComponent->ChangeState(__S(96), false);
    }
    ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t10 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, 0, -10, 14, 12, 8); (__t10->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_i_i(posX, posY))); return __t10; }());
    ::ProjectZ::InGame::GameObjects::Base::Animator* animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1674), false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition);
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(animator, sprite, ::Microsoft::Xna::Framework::Vector2(0.0f, -30.0f));
    animator->Play_s(__S(96));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::InteractComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::InteractComponent>())->__ctor(body->BodyBox, ([&]() { auto __t11 = this; return ::System::Delegate<bool()>::Method((intptr_t)1689, __t11, [__t11]() -> bool { return __t11->Interact(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BoxCollisionComponent>())->__ctor(body->BodyBox, ::ProjectZ::InGame::Things::Values_CollisionTypes::Normal)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(body, sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(body->BodyBox, ([&]() { auto __t12 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)1690, __t12, [__t12](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t12->OnPush(__a0, __a1); }); }()))));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjWeatherBird::Interact() -> bool {
    ::ProjectZ::Game1::GameManager->StartDialogPath(__S(211));
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjWeatherBird::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    if (!::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(96)))
    {
        return false;
    }
    if ((type != ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Continues))
    {
        return false;
    }
    ::ProjectZ::InGame::Things::GameItemCollected* stoneLifter = ::ProjectZ::Game1::GameManager->GetItem(__S(410));
    if ((static_cast<::System::Object*>(stoneLifter) == static_cast<::System::Object*>(nullptr)))
    {
        return false;
    }
    int32_t pushDirection = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::GetDirection(direction, 3.926991f);
    if (((this->_allowedDirection != -1) && (this->_allowedDirection != pushDirection)))
    {
        return false;
    }
    (this->_wasPushed = true);
    (this->_pushCounter += ::ProjectZ::Game1::DeltaTime);
    if ((this->_pushCounter < 250.0f))
    {
        return false;
    }
    (this->_startPosition = this->EntityPosition->get_Position());
    (this->_aimPosition = ::Microsoft::Xna::Framework::Vector2(((this->_startPosition).X + static_cast<float>(((this->_moveOffset->at(pushDirection)).X * 16))), ((this->_startPosition).Y + static_cast<float>(((this->_moveOffset->at(pushDirection)).Y * 16)))));
    this->_aiComponent->ChangeState(__S(709), false);
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjWeatherBird::UpdateIdle() -> void {
    if ((!this->_wasPushed))
    {
        (this->_pushCounter = 0.0f);
    }
    (this->_wasPushed = false);
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjWeatherBird::InitMoving() -> void {
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1590), true, 1.0f, 0.0f, false, 0.0f);
    if (!::System::String::op_Equality(this->_saveKey, static_cast<::System::String*>(nullptr)))
    {
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_saveKey, __S(73));
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjWeatherBird::MoveTick(double time_) -> void {
    ::ProjectZ::InGame::Map::MapManager::ObjLink->FreezePlayer();
    float amount = static_cast<float>(::System::Math::Sin((((500.0 - time_) / 500.0) * 1.5707963267948966)));
    this->EntityPosition->Set_Vector2(::Microsoft::Xna::Framework::Vector2::Lerp(this->_startPosition, this->_aimPosition, amount));
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjWeatherBird::MoveEnd() -> void {
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1355), true, 1.0f, 0.0f, false, 0.0f);
    this->EntityPosition->Set_Vector2(this->_aimPosition);
    this->_aiComponent->ChangeState(__S(1476), false);
}

// ---- InterfaceListLayout.cs
auto ::ProjectZ::InGame::Interface::InterfaceListLayout::__ctor() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* {
    this->Elements = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::Interface::InterfaceElement*>>();
    this->ContentAlignment = ::ProjectZ::InGame::Interface::InterfaceElement_Gravities::Center;
    this->ScrollbarColor = ::Microsoft::Xna::Framework::Color(90, 110, 170);
    this->ScrollbarTrackColor = ::Microsoft::Xna::Framework::Color(95, 95, 95);
    this->_clipPaddingTop = 0;
    this->_clipPaddingBottom = 6;
    this->::ProjectZ::InGame::Interface::InterfaceElement::__ctor();
    return this;
}

auto ::ProjectZ::InGame::Interface::InterfaceListLayout::Update() -> void {
    this->::ProjectZ::InGame::Interface::InterfaceElement::Update();
    for (::ProjectZ::InGame::Interface::InterfaceElement* element : ::System::iter(*(this->Elements)))
    {
        element->Update();
    }
    if ((this->Scrollable && (!this->HorizontalMode)))
    {
        int32_t max_ = ::System::Math::Max(0, (this->_height - this->get_ViewHeight()));
        (this->_scrollTarget = ::Microsoft::Xna::Framework::MathHelper::Clamp(this->_scrollTarget, 0.0f, static_cast<float>(max_)));
        float t = ::Microsoft::Xna::Framework::MathHelper::Clamp((::ProjectZ::Game1::DeltaTime / 80.0f), 0.0f, 1.0f);
        (this->_scrollOffset = ::Microsoft::Xna::Framework::MathHelper::Lerp(this->_scrollOffset, this->_scrollTarget, t));
        if ((::System::Math::Abs((this->_scrollOffset - this->_scrollTarget)) < 0.5f))
        {
            (this->_scrollOffset = this->_scrollTarget);
        }
    }
}

auto ::ProjectZ::InGame::Interface::InterfaceListLayout::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch, ::Microsoft::Xna::Framework::Vector2 drawPosition, float scale, float transparency) -> void {
    for (::ProjectZ::InGame::Interface::InterfaceElement* element : ::System::iter(*(this->Elements)))
    {
        if (element->ChangeUp)
        {
            (this->Recalculate = true);
            (element->ChangeUp = false);
        }
    }
    if (this->Recalculate)
    {
        this->CalculatePosition();
    }
    this->::ProjectZ::InGame::Interface::InterfaceElement::Draw(spriteBatch, drawPosition, scale, transparency);
    if (((!this->Scrollable) || this->HorizontalMode))
    {
        for (::ProjectZ::InGame::Interface::InterfaceElement* element : ::System::iter(*(this->Elements)))
        {
            if ((element->get_Visible() && (!element->get_Hidden())))
            {
                element->Draw(spriteBatch, (((element->Position).ToVector2() * scale) + drawPosition), scale, transparency);
            }
        }
        return;
    }
    ::Microsoft::Xna::Framework::Graphics::GraphicsDevice* device = spriteBatch->get_GraphicsDevice();
    ::Microsoft::Xna::Framework::Rectangle prevScissor = device->get_ScissorRectangle();
    ::Microsoft::Xna::Framework::Graphics::RasterizerState* prevRasterizer = ::ProjectZ::InGame::Interface::InterfaceElement::ActiveRasterizer;
    spriteBatch->End();
    ::Microsoft::Xna::Framework::Rectangle outerBounds = (device->get_Viewport()).get_Bounds();
    device->set_ScissorRectangle(::Microsoft::Xna::Framework::Rectangle::Intersect(this->ComputeScreenClip(drawPosition, scale), outerBounds));
    (::ProjectZ::InGame::Interface::InterfaceElement::ActiveRasterizer = ::ProjectZ::InGame::Interface::InterfaceElement::UiScissorRasterizer);
    spriteBatch->Begin(static_cast<::Microsoft::Xna::Framework::Graphics::SpriteSortMode>(0), static_cast<::Microsoft::Xna::Framework::Graphics::BlendState*>(nullptr), ::Microsoft::Xna::Framework::Graphics::SamplerState::PointWrap, static_cast<::Microsoft::Xna::Framework::Graphics::DepthStencilState*>(nullptr), ::ProjectZ::InGame::Interface::InterfaceElement::ActiveRasterizer, static_cast<::Microsoft::Xna::Framework::Graphics::Effect*>(nullptr), ::System::Nullable<::Microsoft::Xna::Framework::Matrix>((::Microsoft::Xna::Framework::Matrix)(::ProjectZ::Game1::get_GetMatrix())));
    float applied = static_cast<float>(::System::Math::Round(static_cast<double>(this->_scrollOffset)));
    ::Microsoft::Xna::Framework::Vector2 offset = ::Microsoft::Xna::Framework::Vector2(0.0f, (applied * scale));
    for (::ProjectZ::InGame::Interface::InterfaceElement* element : ::System::iter(*(this->Elements)))
    {
        if (((!element->get_Visible()) || element->get_Hidden()))
        {
            continue;
        }
        float top = (static_cast<float>((element->Position).Y) - applied);
        float bottom = (top + static_cast<float>((element->Size).Y));
        if (((bottom < static_cast<float>((-this->_clipPaddingTop))) || (top > static_cast<float>(((this->Size).Y + this->_clipPaddingBottom)))))
        {
            continue;
        }
        element->Draw(spriteBatch, ((((element->Position).ToVector2() * scale) + drawPosition) - offset), scale, transparency);
    }
    spriteBatch->End();
    (::ProjectZ::InGame::Interface::InterfaceElement::ActiveRasterizer = prevRasterizer);
    device->set_ScissorRectangle(prevScissor);
    spriteBatch->Begin(static_cast<::Microsoft::Xna::Framework::Graphics::SpriteSortMode>(0), static_cast<::Microsoft::Xna::Framework::Graphics::BlendState*>(nullptr), ::Microsoft::Xna::Framework::Graphics::SamplerState::PointWrap, static_cast<::Microsoft::Xna::Framework::Graphics::DepthStencilState*>(nullptr), ::ProjectZ::InGame::Interface::InterfaceElement::ActiveRasterizer, static_cast<::Microsoft::Xna::Framework::Graphics::Effect*>(nullptr), ::System::Nullable<::Microsoft::Xna::Framework::Matrix>((::Microsoft::Xna::Framework::Matrix)(::ProjectZ::Game1::get_GetMatrix())));
    this->DrawScrollbar(spriteBatch, drawPosition, scale, transparency);
}

auto ::ProjectZ::InGame::Interface::InterfaceListLayout::MoveSelection(int32_t steps, bool playSound) -> int32_t {
    if (((this->Elements->get_Count() == 0) || (steps == 0)))
    {
        return 0;
    }
    int32_t dir = ::System::Math::Sign(steps);
    int32_t remaining = ::System::Math::Abs(steps);
    int32_t index_ = this->_selectionIndex;
    int32_t moved = 0;
    while ((remaining > 0))
    {
        int32_t next = (index_ + dir);
        while ((((next >= 0) && (next < this->Elements->get_Count())) && ((!this->Elements->get_Item(next)->Selectable) || (!this->Elements->get_Item(next)->get_Visible()))))
        {
            (next += dir);
        }
        if (((next < 0) || (next >= this->Elements->get_Count())))
        {
            break;
        }
        (index_ = next);
        (moved++);
        (remaining--);
    }
    if ((moved == 0))
    {
        return 0;
    }
    this->Elements->get_Item(this->_selectionIndex)->Deselect(true);
    (this->_selectionIndex = index_);
    this->Elements->get_Item(this->_selectionIndex)->Select(((dir < 0) ? (this->HorizontalMode ? ::ProjectZ::InGame::Interface::InterfaceElement_Directions::Right : ::ProjectZ::InGame::Interface::InterfaceElement_Directions::Down) : (this->HorizontalMode ? ::ProjectZ::InGame::Interface::InterfaceElement_Directions::Left : ::ProjectZ::InGame::Interface::InterfaceElement_Directions::Top)), true);
    this->EnsureSelectionVisible();
    if (playSound)
    {
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(41), true, 1.0f, 0.0f, false, 0.0f);
    }
    return moved;
}

auto ::ProjectZ::InGame::Interface::InterfaceListLayout::PressedButton(::ProjectZ::InGame::Controls::CButtons pressedButton) -> ::ProjectZ::InGame::Interface::InterfaceElement_InputEventReturn {
    ::ProjectZ::InGame::Interface::InterfaceElement_InputEventReturn eValue = this->Elements->get_Item(this->_selectionIndex)->PressedButton(pressedButton);
    if ((eValue != ::ProjectZ::InGame::Interface::InterfaceElement_InputEventReturn::Nothing))
    {
        return eValue;
    }
    int32_t direction = 0;
    if ((this->HorizontalMode ? ::ProjectZ::InGame::Controls::ControlHandler::MenuButtonDown(::ProjectZ::InGame::Controls::CButtons::Left) : ::ProjectZ::InGame::Controls::ControlHandler::MenuButtonDown(::ProjectZ::InGame::Controls::CButtons::Up)))
    {
        (direction = -1);
    }
    if ((this->HorizontalMode ? ::ProjectZ::InGame::Controls::ControlHandler::MenuButtonDown(::ProjectZ::InGame::Controls::CButtons::Right) : ::ProjectZ::InGame::Controls::ControlHandler::MenuButtonDown(::ProjectZ::InGame::Controls::CButtons::Down)))
    {
        (direction = 1);
    }
    if ((direction == 0))
    {
        return ::ProjectZ::InGame::Interface::InterfaceElement_InputEventReturn::Nothing;
    }
    this->Elements->get_Item(this->_selectionIndex)->Deselect(true);
    ::ProjectZ::InGame::Interface::InterfaceElement_InputEventReturn rValue = ::ProjectZ::InGame::Interface::InterfaceElement_InputEventReturn::Something;
    do
    {
        (this->_selectionIndex += direction);
        if ((this->_selectionIndex < 0))
        {
            (rValue = (this->PreventSelection ? ::ProjectZ::InGame::Interface::InterfaceElement_InputEventReturn::Something : ::ProjectZ::InGame::Interface::InterfaceElement_InputEventReturn::Nothing));
            (this->_selectionIndex = (this->Elements->get_Count() - 1));
        }
        else
        {
            if ((this->_selectionIndex >= this->Elements->get_Count()))
            {
                (rValue = (this->PreventSelection ? ::ProjectZ::InGame::Interface::InterfaceElement_InputEventReturn::Something : ::ProjectZ::InGame::Interface::InterfaceElement_InputEventReturn::Nothing));
                (this->_selectionIndex = 0);
            }
        }
    }
    while (((!this->Elements->get_Item(this->_selectionIndex)->Selectable) || (!this->Elements->get_Item(this->_selectionIndex)->get_Visible())));
    if ((direction < 0))
    {
        this->Elements->get_Item(this->_selectionIndex)->Select((this->HorizontalMode ? ::ProjectZ::InGame::Interface::InterfaceElement_Directions::Right : ::ProjectZ::InGame::Interface::InterfaceElement_Directions::Down), true);
    }
    else
    {
        this->Elements->get_Item(this->_selectionIndex)->Select((this->HorizontalMode ? ::ProjectZ::InGame::Interface::InterfaceElement_Directions::Left : ::ProjectZ::InGame::Interface::InterfaceElement_Directions::Top), true);
    }
    this->EnsureSelectionVisible();
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(41), true, 1.0f, 0.0f, false, 0.0f);
    return rValue;
}

auto ::ProjectZ::InGame::Interface::InterfaceListLayout::Select(::ProjectZ::InGame::Interface::InterfaceElement_Directions direction, bool animate) -> void {
    if (((!this->Selectable) || (this->Elements->get_Count() == 0)))
    {
        return;
    }
    int32_t dir = 1;
    if ((((!this->HorizontalMode) && (direction == ::ProjectZ::InGame::Interface::InterfaceElement_Directions::Down)) || (this->HorizontalMode && (direction == ::ProjectZ::InGame::Interface::InterfaceElement_Directions::Right))))
    {
        (this->_selectionIndex = (this->Elements->get_Count() - 1));
        (dir = -1);
    }
    else
    {
        if ((((!this->HorizontalMode) && (direction == ::ProjectZ::InGame::Interface::InterfaceElement_Directions::Top)) || (this->HorizontalMode && (direction == ::ProjectZ::InGame::Interface::InterfaceElement_Directions::Left))))
        {
            (this->_selectionIndex = 0);
            (dir = 1);
        }
        else
        {
            if (((((this->_selectionIndex < 0) || (this->_selectionIndex >= this->Elements->get_Count())) || (!this->Elements->get_Item(this->_selectionIndex)->Selectable)) || (!this->Elements->get_Item(this->_selectionIndex)->get_Visible())))
            {
                (this->_selectionIndex = 0);
                (dir = 1);
            }
        }
    }
    while ((((this->_selectionIndex >= 0) && (this->_selectionIndex < this->Elements->get_Count())) && ((!this->Elements->get_Item(this->_selectionIndex)->Selectable) || (!this->Elements->get_Item(this->_selectionIndex)->get_Visible()))))
    {
        (this->_selectionIndex += dir);
    }
    if (((this->_selectionIndex < 0) || (this->_selectionIndex >= this->Elements->get_Count())))
    {
        (this->_selectionIndex = ::Microsoft::Xna::Framework::MathHelper::Clamp(this->_selectionIndex, 0, (this->Elements->get_Count() - 1)));
        return;
    }
    this->Elements->get_Item(this->_selectionIndex)->Select(direction, animate);
    this->EnsureSelectionVisible();
    this->::ProjectZ::InGame::Interface::InterfaceElement::Select(direction, animate);
}

auto ::ProjectZ::InGame::Interface::InterfaceListLayout::SetSelectionIndex(int32_t index_) -> void {
    (this->_selectionIndex = ::Microsoft::Xna::Framework::MathHelper::Clamp(index_, 0, (this->Elements->get_Count() - 1)));
    this->EnsureSelectionVisible();
}

auto ::ProjectZ::InGame::Interface::InterfaceListLayout::Select_i_b(int32_t index_, bool animate) -> void {
    if ((this->Elements->get_Count() == 0))
    {
        return;
    }
    if (((this->_selectionIndex >= 0) && (this->_selectionIndex < this->Elements->get_Count())))
    {
        this->Elements->get_Item(this->_selectionIndex)->Deselect(false);
    }
    (this->_selectionIndex = ::Microsoft::Xna::Framework::MathHelper::Clamp(index_, 0, (this->Elements->get_Count() - 1)));
    this->Elements->get_Item(this->_selectionIndex)->Select(::ProjectZ::InGame::Interface::InterfaceElement_Directions::Left, animate);
    this->EnsureSelectionVisible();
}

auto ::ProjectZ::InGame::Interface::InterfaceListLayout::Deselect(bool animate) -> void {
    if ((!this->Selectable))
    {
        return;
    }
    if (((this->_selectionIndex >= 0) && (this->_selectionIndex < this->Elements->get_Count())))
    {
        this->Elements->get_Item(this->_selectionIndex)->Deselect(animate);
    }
    this->::ProjectZ::InGame::Interface::InterfaceElement::Deselect(animate);
}

auto ::ProjectZ::InGame::Interface::InterfaceListLayout::AddElement_InterfaceElement(::ProjectZ::InGame::Interface::InterfaceElement* element) -> ::ProjectZ::InGame::Interface::InterfaceElement* {
    (this->Recalculate = true);
    this->Elements->Add(element);
    return element;
}

auto ::ProjectZ::InGame::Interface::InterfaceListLayout::AddElement_i_InterfaceElement(int32_t index_, ::ProjectZ::InGame::Interface::InterfaceElement* element) -> ::ProjectZ::InGame::Interface::InterfaceElement* {
    (index_ = ::Microsoft::Xna::Framework::MathHelper::Clamp(index_, 0, this->Elements->get_Count()));
    this->Elements->Insert(index_, element);
    if ((this->Elements->get_Count() == 1))
    {
        (this->_selectionIndex = 0);
    }
    else
    {
        if ((index_ <= this->_selectionIndex))
        {
            (this->_selectionIndex++);
        }
    }
    (this->Recalculate = true);
    return element;
}

auto ::ProjectZ::InGame::Interface::InterfaceListLayout::RemoveElement(::ProjectZ::InGame::Interface::InterfaceElement* element) -> bool {
    int32_t index_ = this->Elements->IndexOf(element);
    if ((index_ < 0))
    {
        return false;
    }
    bool wasSelected = (index_ == this->_selectionIndex);
    if ((wasSelected && (this->Elements->get_Count() > 1)))
    {
        element->Deselect(false);
    }
    this->Elements->RemoveAt(index_);
    if ((this->Elements->get_Count() == 0))
    {
        (this->_selectionIndex = 0);
    }
    else
    {
        if ((this->_selectionIndex >= this->Elements->get_Count()))
        {
            (this->_selectionIndex = (this->Elements->get_Count() - 1));
        }
        if (wasSelected)
        {
            int32_t start = this->_selectionIndex;
            do
            {
                if ((this->Elements->get_Item(this->_selectionIndex)->Selectable && this->Elements->get_Item(this->_selectionIndex)->get_Visible()))
                {
                    this->Elements->get_Item(this->_selectionIndex)->Select(::ProjectZ::InGame::Interface::InterfaceElement_Directions::Top, false);
                    break;
                }
                (this->_selectionIndex++);
                if ((this->_selectionIndex >= this->Elements->get_Count()))
                {
                    (this->_selectionIndex = 0);
                }
            }
            while ((this->_selectionIndex != start));
        }
    }
    (this->Recalculate = true);
    return true;
}

auto ::ProjectZ::InGame::Interface::InterfaceListLayout::ReplaceElement_InterfaceElement_InterfaceElement(::ProjectZ::InGame::Interface::InterfaceElement* oldElement, ::ProjectZ::InGame::Interface::InterfaceElement* newElement) -> ::ProjectZ::InGame::Interface::InterfaceElement* {
    int32_t index_ = this->Elements->IndexOf(oldElement);
    if ((index_ < 0))
    {
        return static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(nullptr);
    }
    bool wasSelected = (this->_selectionIndex == index_);
    if (wasSelected)
    {
        oldElement->Deselect(false);
    }
    this->Elements->set_Item(index_, newElement);
    if (((wasSelected && newElement->Selectable) && newElement->get_Visible()))
    {
        newElement->Select(::ProjectZ::InGame::Interface::InterfaceElement_Directions::Top, false);
    }
    (this->Recalculate = true);
    return newElement;
}

auto ::ProjectZ::InGame::Interface::InterfaceListLayout::ReplaceElement_i_InterfaceElement(int32_t index_, ::ProjectZ::InGame::Interface::InterfaceElement* newElement) -> ::ProjectZ::InGame::Interface::InterfaceElement* {
    if (((index_ < 0) || (index_ >= this->Elements->get_Count())))
    {
        return static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(nullptr);
    }
    bool wasSelected = (this->_selectionIndex == index_);
    if (wasSelected)
    {
        this->Elements->get_Item(index_)->Deselect(false);
    }
    this->Elements->set_Item(index_, newElement);
    if (((wasSelected && newElement->Selectable) && newElement->get_Visible()))
    {
        newElement->Select(::ProjectZ::InGame::Interface::InterfaceElement_Directions::Top, false);
    }
    (this->Recalculate = true);
    return newElement;
}

auto ::ProjectZ::InGame::Interface::InterfaceListLayout::CalculatePosition() -> void {
    (this->Recalculate = false);
    (this->_width = 0);
    (this->_height = 0);
    for (::ProjectZ::InGame::Interface::InterfaceElement* element : ::System::iter(*(this->Elements)))
    {
        if (element->get_Hidden())
        {
            continue;
        }
        if (element->Recalculate)
        {
            element->CalculatePosition();
        }
        if (this->HorizontalMode)
        {
            (this->_width += ((element->Size).X + ((element->Margin).X * 2)));
            (this->_height = ::Microsoft::Xna::Framework::MathHelper::Max(((element->Size).Y + ((element->Margin).Y * 2)), this->_height));
        }
        else
        {
            (this->_width = ::Microsoft::Xna::Framework::MathHelper::Max(((element->Size).X + ((element->Margin).X * 2)), this->_width));
            (this->_height += ((element->Size).Y + ((element->Margin).Y * 2)));
        }
    }
    if (this->AutoSize)
    {
        ((this->Size).X = this->_width);
        ((this->Size).Y = this->_height);
        (this->ChangeUp = true);
    }
    int32_t centerX = ((this->Size).X / 2);
    int32_t centerY = ((this->Size).Y / 2);
    int32_t currentX = (centerX - (this->_width / 2));
    int32_t currentY = (centerY - (this->_height / 2));
    if ((this->Scrollable && (!this->HorizontalMode)))
    {
        (currentY = 0);
    }
    if (((this->ContentAlignment & ::ProjectZ::InGame::Interface::InterfaceElement_Gravities::Left) != static_cast<::ProjectZ::InGame::Interface::InterfaceElement_Gravities>(0)))
    {
        (currentX = 0);
    }
    else
    {
        if (((this->ContentAlignment & ::ProjectZ::InGame::Interface::InterfaceElement_Gravities::Right) != static_cast<::ProjectZ::InGame::Interface::InterfaceElement_Gravities>(0)))
        {
            (currentX = ((this->Size).X - this->_width));
        }
    }
    if (((this->ContentAlignment & ::ProjectZ::InGame::Interface::InterfaceElement_Gravities::Top) != static_cast<::ProjectZ::InGame::Interface::InterfaceElement_Gravities>(0)))
    {
        (currentY = 0);
    }
    else
    {
        if (((this->ContentAlignment & ::ProjectZ::InGame::Interface::InterfaceElement_Gravities::Bottom) != static_cast<::ProjectZ::InGame::Interface::InterfaceElement_Gravities>(0)))
        {
            (currentY = ((this->Size).Y - this->_height));
        }
    }
    for (::ProjectZ::InGame::Interface::InterfaceElement* element : ::System::iter(*(this->Elements)))
    {
        if (element->get_Hidden())
        {
            continue;
        }
        ::Microsoft::Xna::Framework::Point elementPosition = ::Microsoft::Xna::Framework::Point{};
        if (this->HorizontalMode)
        {
            (currentX += (element->Margin).X);
            (elementPosition = ::Microsoft::Xna::Framework::Point(currentX, (centerY - ((element->Size).Y / 2))));
            (currentX += ((element->Size).X + (element->Margin).X));
        }
        else
        {
            (currentY += (element->Margin).Y);
            (elementPosition = ::Microsoft::Xna::Framework::Point((centerX - ((element->Size).X / 2)), currentY));
            (currentY += ((element->Size).Y + (element->Margin).Y));
        }
        (element->Position = elementPosition);
    }
    if ((this->Scrollable && (!this->HorizontalMode)))
    {
        this->EnsureSelectionVisible();
    }
}

auto ::ProjectZ::InGame::Interface::InterfaceListLayout::EnsureSelectionVisible() -> void {
    if (((!this->Scrollable) || this->HorizontalMode))
    {
        return;
    }
    if (((this->_selectionIndex < 0) || (this->_selectionIndex >= this->Elements->get_Count())))
    {
        return;
    }
    ::ProjectZ::InGame::Interface::InterfaceElement* el = this->Elements->get_Item(this->_selectionIndex);
    int32_t top = ((el->Position).Y - (el->Margin).Y);
    int32_t bottom = (((el->Position).Y + (el->Size).Y) + (el->Margin).Y);
    if ((static_cast<float>(top) < this->_scrollTarget))
    {
        (this->_scrollTarget = static_cast<float>(top));
    }
    else
    {
        if ((static_cast<float>(bottom) > (this->_scrollTarget + static_cast<float>(this->get_ViewHeight()))))
        {
            (this->_scrollTarget = static_cast<float>((bottom - this->get_ViewHeight())));
        }
    }
    int32_t max_ = ::System::Math::Max(0, (this->_height - this->get_ViewHeight()));
    (this->_scrollTarget = ::Microsoft::Xna::Framework::MathHelper::Clamp(this->_scrollTarget, 0.0f, static_cast<float>(max_)));
}

auto ::ProjectZ::InGame::Interface::InterfaceListLayout::ComputeScreenClip(::Microsoft::Xna::Framework::Vector2 drawPosition, float scale) -> ::Microsoft::Xna::Framework::Rectangle {
    ::Microsoft::Xna::Framework::Matrix m = ::ProjectZ::Game1::get_GetMatrix();
    ::Microsoft::Xna::Framework::Vector2 tl = ::Microsoft::Xna::Framework::Vector2::Transform((drawPosition - ::Microsoft::Xna::Framework::Vector2(0.0f, (static_cast<float>(this->_clipPaddingTop) * scale))), m);
    ::Microsoft::Xna::Framework::Vector2 br = ::Microsoft::Xna::Framework::Vector2::Transform((drawPosition + (::Microsoft::Xna::Framework::Vector2(static_cast<float>((this->Size).X), static_cast<float>(((this->Size).Y + this->_clipPaddingBottom))) * scale)), m);
    int32_t x = static_cast<int32_t>(::System::Math::Floor(static_cast<double>(::System::Math::Min((tl).X, (br).X))));
    int32_t y = static_cast<int32_t>(::System::Math::Floor(static_cast<double>(::System::Math::Min((tl).Y, (br).Y))));
    int32_t w = static_cast<int32_t>(::System::Math::Ceiling(static_cast<double>(::System::Math::Abs(((br).X - (tl).X)))));
    int32_t h = static_cast<int32_t>(::System::Math::Ceiling(static_cast<double>(::System::Math::Abs(((br).Y - (tl).Y)))));
    return ::Microsoft::Xna::Framework::Rectangle(x, y, w, h);
}

auto ::ProjectZ::InGame::Interface::InterfaceListLayout::DrawScrollbar(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch, ::Microsoft::Xna::Framework::Vector2 drawPosition, float scale, float transparency) -> void {
    int32_t max_ = ::System::Math::Max(0, (this->_height - this->get_ViewHeight()));
    if ((max_ <= 0))
    {
        return;
    }
    int32_t barWidth = 4;
    int32_t edgePad = 5;
    int32_t viewHeight = (((this->Size).Y + this->_clipPaddingTop) + this->_clipPaddingBottom);
    float viewTop = ((drawPosition).Y - (static_cast<float>(this->_clipPaddingTop) * scale));
    float trackX = ((drawPosition).X + (static_cast<float>((((this->Size).X - 4) - 5)) * scale));
    spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprWhite, ::Microsoft::Xna::Framework::Rectangle(static_cast<int32_t>(trackX), static_cast<int32_t>(viewTop), static_cast<int32_t>((4.0f * scale)), static_cast<int32_t>((static_cast<float>(viewHeight) * scale))), (this->ScrollbarTrackColor * (0.5f * transparency)));
    float ratio = (static_cast<float>(viewHeight) / static_cast<float>(this->_height));
    float thumbHeight = ::System::Math::Min(::System::Math::Max((static_cast<float>(viewHeight) * ratio), 8.0f), static_cast<float>(viewHeight));
    float travel = ::System::Math::Max(0.0f, (static_cast<float>(viewHeight) - thumbHeight));
    float thumbTop = ((this->_scrollOffset / static_cast<float>(max_)) * travel);
    spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprWhite, ::Microsoft::Xna::Framework::Rectangle(static_cast<int32_t>(trackX), static_cast<int32_t>((viewTop + (thumbTop * scale))), static_cast<int32_t>((4.0f * scale)), static_cast<int32_t>((thumbHeight * scale))), (this->ScrollbarColor * transparency));
}

auto ::ProjectZ::InGame::Interface::InterfaceListLayout::ToggleElementColors(bool disableSetting) -> void {
    for (::ProjectZ::InGame::Interface::InterfaceElement* element : ::System::iter(*(this->Elements)))
    {
        ::ProjectZ::InGame::Interface::InterfaceButton* buttonElement{};
        if ((((buttonElement = dynamic_cast<::ProjectZ::InGame::Interface::InterfaceButton*>(element)) != nullptr)))
        {
            (buttonElement->Color = (disableSetting ? buttonElement->Backup_Color : buttonElement->Backup_Color_Disabled));
            (buttonElement->SelectionColor = (disableSetting ? buttonElement->Backup_SelectionColor : buttonElement->Backup_SelectionColor_Disabled));
        }
        ::ProjectZ::InGame::Interface::InterfaceToggle* toggleElement{};
        if ((((toggleElement = dynamic_cast<::ProjectZ::InGame::Interface::InterfaceToggle*>(element)) != nullptr)))
        {
            (toggleElement->ColorToggled = (disableSetting ? toggleElement->Backup_ColorToggled : toggleElement->Backup_ColorToggled_Disabled));
            (toggleElement->ColorToggledBackground = (disableSetting ? toggleElement->Backup_ColorToggledBackground : toggleElement->Backup_ColorToggledBackground_Disabled));
        }
    }
}

auto ::ProjectZ::InGame::Interface::InterfaceListLayout::get_SelectionIndex() -> int32_t {
    return this->_selectionIndex;
}

auto ::ProjectZ::InGame::Interface::InterfaceListLayout::get_Toggle() -> ::ProjectZ::InGame::Interface::InterfaceToggle* {
    {
        int32_t i = 0;
        for (; (i < this->Elements->get_Count()); (i++))
        {
            ::ProjectZ::InGame::Interface::InterfaceElement* __t1{};
            ::ProjectZ::InGame::Interface::InterfaceToggle* toggle{};
            if ((((toggle = dynamic_cast<::ProjectZ::InGame::Interface::InterfaceToggle*>((__t1 = this->Elements->get_Item(i)))) != nullptr)))
            {
                return toggle;
            }
        }
    }
    return static_cast<::ProjectZ::InGame::Interface::InterfaceToggle*>(nullptr);
}

auto ::ProjectZ::InGame::Interface::InterfaceListLayout::get_ViewHeight() -> int32_t {
    return (((this->Size).Y + this->_clipPaddingTop) + this->_clipPaddingBottom);
}

// ---- QuitGamePage.cs
auto ::ProjectZ::InGame::Pages::QuitGamePage::__ctor(int32_t width, int32_t height) -> ::ProjectZ::InGame::Pages::QuitGamePage* {
    this->::ProjectZ::InGame::Interface::InterfacePage::__ctor();
    int32_t margin = 6;
    ::ProjectZ::InGame::Interface::InterfaceListLayout* hLayout = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t1->Size = ::Microsoft::Xna::Framework::Point(150, 25)); (__t1->Margin = ::Microsoft::Xna::Framework::Point(0, 2)); (__t1->Selectable = true); (__t1->HorizontalMode = true); return __t1; }());
    hLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(([&]() -> ::ProjectZ::InGame::Interface::InterfaceButton* { auto __t3 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceButton>())->__ctor_Point_Point_s_BFunction(::Microsoft::Xna::Framework::Point(74, 25), ::Microsoft::Xna::Framework::Point::get_Zero(), __S(3140), ([&]() { auto __t2 = this; return ::System::Delegate<void(::ProjectZ::InGame::Interface::InterfaceElement*)>::Method((intptr_t)2307, __t2, [__t2](::ProjectZ::InGame::Interface::InterfaceElement* __a0) -> void { __t2->OnClickYes(__a0); }); }())); (__t3->Margin = ::Microsoft::Xna::Framework::Point(2, 0)); return __t3; }())));
    hLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(([&]() -> ::ProjectZ::InGame::Interface::InterfaceButton* { auto __t5 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceButton>())->__ctor_Point_Point_s_BFunction(::Microsoft::Xna::Framework::Point(74, 25), ::Microsoft::Xna::Framework::Point::get_Zero(), __S(3141), ([&]() { auto __t4 = this; return ::System::Delegate<void(::ProjectZ::InGame::Interface::InterfaceElement*)>::Method((intptr_t)2308, __t4, [__t4](::ProjectZ::InGame::Interface::InterfaceElement* __a0) -> void { __t4->OnClickNo(__a0); }); }())); (__t5->Margin = ::Microsoft::Xna::Framework::Point(2, 0)); return __t5; }())));
    ::ProjectZ::InGame::Interface::InterfaceListLayout* yesNoLayoutInside = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t6 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t6->Size = ::Microsoft::Xna::Framework::Point((150 + (margin * 2)), 55)); (__t6->Selectable = true); return __t6; }());
    yesNoLayoutInside->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(([&]() -> ::ProjectZ::InGame::Interface::InterfaceLabel* { auto __t7 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceLabel>())->__ctor_SpriteFont_s_Point_Point(::ProjectZ::InGame::Graphics::Resources::GameHeaderFont, __S(3142), ::Microsoft::Xna::Framework::Point(150, 30), ::Microsoft::Xna::Framework::Point(1, 2)); (__t7->TextColor = ::ProjectZ::InGame::Interface::InterfaceElement::MainTextColor); return __t7; }())));
    yesNoLayoutInside->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(hLayout));
    ::ProjectZ::InGame::Interface::InterfaceListLayout* yesNoLayout = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t8 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t8->Size = ::Microsoft::Xna::Framework::Point(width, height)); (__t8->Selectable = true); return __t8; }());
    yesNoLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(yesNoLayoutInside));
    (this->PageLayout = static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(yesNoLayout));
    return this;
}

auto ::ProjectZ::InGame::Pages::QuitGamePage::Update(::ProjectZ::InGame::Controls::CButtons pressedButtons, ::Microsoft::Xna::Framework::GameTime* gameTime) -> void {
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

auto ::ProjectZ::InGame::Pages::QuitGamePage::OnLoad(::System::Collections::Generic::Dictionary<::System::String*, ::System::Object*>* intent) -> void {
    this->PageLayout->Deselect(false);
    this->PageLayout->Select(::ProjectZ::InGame::Interface::InterfaceElement_Directions::Right, false);
}

auto ::ProjectZ::InGame::Pages::QuitGamePage::OnClickNo(::ProjectZ::InGame::Interface::InterfaceElement* element) -> void {
    ::ProjectZ::Game1::UiPageManager->PopPage(static_cast<::System::Collections::Generic::Dictionary<::System::String*, ::System::Object*>*>(nullptr), ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::RightToLeft, ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::RightToLeft, false);
}

auto ::ProjectZ::InGame::Pages::QuitGamePage::OnClickYes(::ProjectZ::InGame::Interface::InterfaceElement* element) -> void {
    (::ProjectZ::Game1::InProgress = false);
    if (::ProjectZ::Game1::GameManager->SaveManager->get_HistoryEnabled())
    {
        ::ProjectZ::Game1::GameManager->SaveManager->RevertHistory();
        ::ProjectZ::Game1::GameManager->SaveManager->DisableHistory();
    }
    if (::ProjectZ::InGame::Things::GameSettings::Autosave)
    {
        ::ProjectZ::InGame::SaveLoad::SettingsSaveLoad::SaveSettings();
        ::ProjectZ::InGame::SaveLoad::SaveGameSaveLoad::SaveGame(::ProjectZ::Game1::GameManager, false);
        ::ProjectZ::InGame::SaveLoad::AchievementManager::Save();
    }
    (::ProjectZ::InGame::Map::MapManager::CameraOffset = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    ::ProjectZ::Game1::ScreenManager->ChangeScreen(__S(3152));
}

// ---- ControlSettingsPage.cs
auto ::ProjectZ::InGame::Pages::ControlSettingsPage::__ctor(int32_t width, int32_t height) -> ::ProjectZ::InGame::Pages::ControlSettingsPage* {
    this->_controlCooldown = 0.0f;
    this->_tooltips = ::System::gc_new<::System::Collections::Generic::List<::System::String*>>();
    this->::ProjectZ::InGame::Interface::InterfacePage::__ctor();
    (this->EnableTooltips = true);
    bool compact = ::ProjectZ::Game1::get_PlatformPresentation()->get_UseCompactMenus();
    int32_t buttonWidth = 320;
    int32_t buttonHeight = (compact ? 12 : 14);
    int32_t sliderHeight = (compact ? 10 : 12);
    (this->_controlSettingsList = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t1->Size = ::Microsoft::Xna::Framework::Point(width, (height - 12))); (__t1->Selectable = true); return __t1; }()));
    this->_controlSettingsList->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>((::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceLabel>())->__ctor_SpriteFont_s_Point_Point(::ProjectZ::InGame::Graphics::Resources::GameHeaderFont, __S(3309), ::Microsoft::Xna::Framework::Point(buttonWidth, static_cast<int32_t>((static_cast<double>(height) * ::ProjectZ::InGame::Things::Values::MenuHeaderSize))), ::Microsoft::Xna::Framework::Point(0, 0))));
    (this->_contentLayout = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t2->Size = ::Microsoft::Xna::Framework::Point(width, (static_cast<int32_t>((static_cast<double>(height) * ::ProjectZ::InGame::Things::Values::MenuContentSize)) - 12))); (__t2->Selectable = true); (__t2->ContentAlignment = ::ProjectZ::InGame::Interface::InterfaceElement_Gravities::Top); (__t2->Scrollable = (compact ? true : false)); return __t2; }()));
    (this->_sliderDeadZone = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceSlider* { auto __t12 = ([&]() { auto __t3 = __S(3331); auto __t4 = buttonWidth; auto __t5 = sliderHeight; auto __t6 = ::Microsoft::Xna::Framework::Point(1, 2); auto __t7 = 0; auto __t8 = 100; auto __t9 = 1; auto __t10 = static_cast<int32_t>(::System::MathF::Round((::ProjectZ::InGame::Things::GameSettings::DeadZone * 100.0f))); auto __t11 = ::System::Delegate<void(int32_t)>::New({}, [=](int32_t number) -> void
        {
            (::ProjectZ::InGame::Things::GameSettings::DeadZone = static_cast<float>((static_cast<double>(number) * 0.01)));
            return;
        }); return (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceSlider>())->__ctor_s_i_i_Point_i_i_i_i_BFunction(__t3, __t4, __t5, __t6, __t7, __t8, __t9, __t10, __t11); }()); (__t12->SetString = ::System::Delegate<::System::String*(int32_t)>::New({}, [=](int32_t number) -> ::System::String*
        {
            return ::System::String::Concat(::System::String::Concat(__S(61), ::System::ToStr(number)), __S(3203));
        })); return __t12; }()));
    this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_sliderDeadZone));
    this->_tooltips->Add(__S(3332));
    if (::ProjectZ::Game1::get_PlatformInput()->get_HasTouchInput())
    {
        this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>((::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceButton>())->__ctor_Point_Point_s_BFunction(::Microsoft::Xna::Framework::Point(buttonWidth, buttonHeight), ::Microsoft::Xna::Framework::Point(1, 2), __S(3333), ::System::Delegate<void(::ProjectZ::InGame::Interface::InterfaceElement*)>::New({}, [=](::ProjectZ::InGame::Interface::InterfaceElement* element) -> void
            {
                ::ProjectZ::Game1::UiPageManager->ChangePage_Type(::System::TypeOf<::ProjectZ::InGame::Pages::ControlOnScreenPage>());
                return;
            }))));
        this->_tooltips->Add(__S(3334));
    }
#ifndef __3DS__   // 3DS port (hand edit) [menus]: controller type and remapping are fixed by the port (item hotkeys, ZL/ZR zoom)
    this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>((this->_controllerType = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceButton>())->__ctor_Point_Point_s_BFunction(::Microsoft::Xna::Framework::Point(buttonWidth, buttonHeight), ::Microsoft::Xna::Framework::Point(0, 2), __S(0), ([&]() { auto __t13 = this; return ::System::Delegate<void(::ProjectZ::InGame::Interface::InterfaceElement*)>::Method((intptr_t)2314, __t13, [__t13](::ProjectZ::InGame::Interface::InterfaceElement* __a0) -> void { __t13->PressButtonSetController(__a0); }); }())))));
    this->UpdateControllerOverrideText();
    this->_tooltips->Add(__S(3335));
    this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>((::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceButton>())->__ctor_Point_Point_s_BFunction(::Microsoft::Xna::Framework::Point(buttonWidth, buttonHeight), ::Microsoft::Xna::Framework::Point(1, 2), __S(3336), ::System::Delegate<void(::ProjectZ::InGame::Interface::InterfaceElement*)>::New({}, [=](::ProjectZ::InGame::Interface::InterfaceElement* element) -> void
        {
            ::ProjectZ::Game1::UiPageManager->ChangePage_Type(::System::TypeOf<::ProjectZ::InGame::Pages::ControlMappingPage>());
            return;
        }))));
    this->_tooltips->Add(__S(3337));
#endif
    (this->_toggleTriggersScale = ([&]() { auto __t14 = ::Microsoft::Xna::Framework::Point(buttonWidth, buttonHeight); auto __t15 = ::Microsoft::Xna::Framework::Point(5, 2); auto __t16 = __S(3338); auto __t17 = ::ProjectZ::InGame::Things::GameSettings::TriggersScale; auto __t18 = ::System::Delegate<void(bool)>::New({static_cast<::System::Object*>(this)}, [=, this](bool newState) -> void
        {
            (::ProjectZ::InGame::Things::GameSettings::TriggersScale = newState);
            this->ReloadVirtualController();
            return;
        }); auto __t19 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); auto __t20 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); return ::ProjectZ::InGame::Interface::InterfaceToggle::GetToggleButton(__t14, __t15, __t16, __t17, __t18, __t19, __t20); }()));
#ifndef __3DS__   // 3DS port (hand edit) [menus]: option without effect or PC-only on the 3DS
    this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_toggleTriggersScale));
    this->_tooltips->Add(__S(3339));
#endif
    (this->_toggleSixButtons = ::ProjectZ::InGame::Interface::InterfaceToggle::GetToggleButton(::Microsoft::Xna::Framework::Point(buttonWidth, buttonHeight), ::Microsoft::Xna::Framework::Point(5, 2), __S(3340), ::ProjectZ::InGame::Things::GameSettings::SixButtons, ::System::Delegate<void(bool)>::New({static_cast<::System::Object*>(this)}, [=, this](bool newState) -> void
        {
            this->UpdateSixButtonToggle(newState);
            this->ReloadVirtualController();
            return;
        }), ::System::Nullable<::Microsoft::Xna::Framework::Color>(), ::System::Nullable<::Microsoft::Xna::Framework::Color>()));
#ifndef __3DS__   // 3DS port (hand edit) [menus]: option without effect or PC-only on the 3DS
    this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_toggleSixButtons));
    this->_tooltips->Add(__S(3341));
#endif
    (this->_toggleSwapButtons = ([&]() { auto __t21 = ::Microsoft::Xna::Framework::Point(buttonWidth, buttonHeight); auto __t22 = ::Microsoft::Xna::Framework::Point(5, 2); auto __t23 = __S(3342); auto __t24 = ::ProjectZ::InGame::Things::GameSettings::SwapButtons; auto __t25 = ::System::Delegate<void(bool)>::New({static_cast<::System::Object*>(this)}, [=, this](bool newState) -> void
        {
            (this->_controlCooldown = 500.0f);
            (::ProjectZ::InGame::Things::GameSettings::SwapButtons = newState);
            ::ProjectZ::InGame::Controls::ControlHandler::SetConfirmCancelButtons();
            return;
        }); auto __t26 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); auto __t27 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); return ::ProjectZ::InGame::Interface::InterfaceToggle::GetToggleButton(__t21, __t22, __t23, __t24, __t25, __t26, __t27); }()));
    this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_toggleSwapButtons));
    this->_tooltips->Add(__S(3343));
    (this->_toggleClassicMove = ([&]() { auto __t28 = ::Microsoft::Xna::Framework::Point(buttonWidth, buttonHeight); auto __t29 = ::Microsoft::Xna::Framework::Point(5, 2); auto __t30 = __S(3344); auto __t31 = ::ProjectZ::InGame::Things::GameSettings::OldMovement; auto __t32 = ::System::Delegate<void(bool)>::New({}, [=](bool newState) -> void
        {
            (::ProjectZ::InGame::Things::GameSettings::OldMovement = newState);
            return;
        }); auto __t33 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); auto __t34 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); return ::ProjectZ::InGame::Interface::InterfaceToggle::GetToggleButton(__t28, __t29, __t30, __t31, __t32, __t33, __t34); }()));
    this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_toggleClassicMove));
    this->_tooltips->Add(__S(3345));
    (this->_toggleDigitalAnalog = ([&]() { auto __t35 = ::Microsoft::Xna::Framework::Point(buttonWidth, buttonHeight); auto __t36 = ::Microsoft::Xna::Framework::Point(5, 2); auto __t37 = __S(3346); auto __t38 = ::ProjectZ::InGame::Things::GameSettings::DigitalAnalog; auto __t39 = ::System::Delegate<void(bool)>::New({}, [=](bool newState) -> void
        {
            (::ProjectZ::InGame::Things::GameSettings::DigitalAnalog = newState);
            return;
        }); auto __t40 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); auto __t41 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); return ::ProjectZ::InGame::Interface::InterfaceToggle::GetToggleButton(__t35, __t36, __t37, __t38, __t39, __t40, __t41); }()));
    this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_toggleDigitalAnalog));
    this->_tooltips->Add(__S(3347));
    (this->_bottomBar = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t42 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t42->Size = ::Microsoft::Xna::Framework::Point(width, static_cast<int32_t>((static_cast<double>(height) * ::ProjectZ::InGame::Things::Values::MenuFooterSize)))); (__t42->Selectable = true); (__t42->HorizontalMode = true); return __t42; }()));
    this->_bottomBar->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>((::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceButton>())->__ctor_Point_Point_s_BFunction(::Microsoft::Xna::Framework::Point(100, 18), ::Microsoft::Xna::Framework::Point(2, 4), __S(3197), ::System::Delegate<void(::ProjectZ::InGame::Interface::InterfaceElement*)>::New({}, [=](::ProjectZ::InGame::Interface::InterfaceElement* element) -> void
        {
            ::ProjectZ::Game1::UiPageManager->PopPage(static_cast<::System::Collections::Generic::Dictionary<::System::String*, ::System::Object*>*>(nullptr), ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::RightToLeft, ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::RightToLeft, false);
            return;
        }))));
    this->_controlSettingsList->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_contentLayout));
    this->_controlSettingsList->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_bottomBar));
    (this->PageLayout = static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_controlSettingsList));
    return this;
}

auto ::ProjectZ::InGame::Pages::ControlSettingsPage::SetDeadZoneValue(int32_t value) -> void {
    this->_sliderDeadZone->SetValue(value);
}

auto ::ProjectZ::InGame::Pages::ControlSettingsPage::SetTriggerScale(bool state) -> void {
    this->_toggleTriggersScale->get_Toggle()->SetValue(state);
}

auto ::ProjectZ::InGame::Pages::ControlSettingsPage::SetSixButtons(bool state) -> void {
    this->_toggleSixButtons->get_Toggle()->SetValue(state);
}

auto ::ProjectZ::InGame::Pages::ControlSettingsPage::SetSwapButtons(bool state) -> void {
    this->_toggleSwapButtons->get_Toggle()->SetValue(state);
    ::ProjectZ::InGame::Controls::ControlHandler::SetConfirmCancelButtons();
}

auto ::ProjectZ::InGame::Pages::ControlSettingsPage::SetClassicMove(bool state) -> void {
    this->_toggleClassicMove->get_Toggle()->SetValue(state);
}

auto ::ProjectZ::InGame::Pages::ControlSettingsPage::SetDigitalAnalog(bool state) -> void {
    this->_toggleDigitalAnalog->get_Toggle()->SetValue(state);
}

auto ::ProjectZ::InGame::Pages::ControlSettingsPage::UpdateControllerOverrideText() -> void {
    ::System::String* UpdateText = ::System::String::Concat(::System::String::Concat(::ProjectZ::Game1::LanguageManager->GetString(__S(3304), __S(38), false, false), __S(61)), ::ProjectZ::InGame::Things::GameSettings::Controller);
    if (this->_controllerType == nullptr) return;   // 3DS port (hand edit) [menus]: the selector is not built on the 3DS
    (this->_controllerType->InsideLabel->OverrideText = UpdateText);
}

auto ::ProjectZ::InGame::Pages::ControlSettingsPage::Update(::ProjectZ::InGame::Controls::CButtons pressedButtons, ::Microsoft::Xna::Framework::GameTime* gameTime) -> void {
    this->::ProjectZ::InGame::Interface::InterfacePage::Update(pressedButtons, gameTime);
    if ((this->_controlCooldown > 0.0f))
    {
        (this->_controlCooldown -= ::ProjectZ::Game1::DeltaTime);
    }
    if (((this->_controlCooldown <= 0.0f) && ::ProjectZ::InGame::Controls::ControlHandler::ButtonPressed(::ProjectZ::InGame::Controls::ControlHandler::CancelButton, false)))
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

auto ::ProjectZ::InGame::Pages::ControlSettingsPage::OnLoad(::System::Collections::Generic::Dictionary<::System::String*, ::System::Object*>* intent) -> void {
    this->_bottomBar->Deselect(false);
    this->_bottomBar->Select(::ProjectZ::InGame::Interface::InterfaceElement_Directions::Left, false);
    this->_bottomBar->Deselect(false);
    this->PageLayout->Deselect(false);
    this->PageLayout->Select(::ProjectZ::InGame::Interface::InterfaceElement_Directions::Top, false);
}

auto ::ProjectZ::InGame::Pages::ControlSettingsPage::PressButtonSetController(::ProjectZ::InGame::Interface::InterfaceElement* element) -> void {
    int32_t index_ = ::System::ArrayBase::IndexOf<::System::String*>(::ProjectZ::InGame::Controls::ControlHandler::ControllerNames, ::ProjectZ::InGame::Things::GameSettings::Controller);
    (index_ = ((index_ + 1) % ::ProjectZ::InGame::Controls::ControlHandler::ControllerNames->get_Length()));
    (::ProjectZ::InGame::Things::GameSettings::Controller = ::ProjectZ::InGame::Controls::ControlHandler::ControllerNames->at(index_));
    ::ProjectZ::InGame::Controls::ControlHandler::SetControllerIndex();
    this->UpdateControllerOverrideText();
    ::ProjectZ::InGame::Pages::ControlMappingPage::UpdateLabels();
}

auto ::ProjectZ::InGame::Pages::ControlSettingsPage::ReloadVirtualController() -> void {
    if (::ProjectZ::Game1::get_PlatformInput()->get_HasTouchInput())
    {
        ::ProjectZ::InGame::Controls::VirtualController::Initialize(::ProjectZ::Game1::WindowWidth, ::ProjectZ::Game1::WindowHeight, ::System::Nullable<bool>((bool)(true)));
    }
}

auto ::ProjectZ::InGame::Pages::ControlSettingsPage::UpdateSixButtonToggle(bool newState) -> void {
    (::ProjectZ::InGame::Things::GameSettings::SixButtons = newState);
    (::ProjectZ::InGame::Things::Values::HandItemSlots = (newState ? 6 : 4));
    ::ProjectZ::Game1::GameManager->InGameOverlay->UpdateInventoryButtons(newState);
    if (::ProjectZ::Game1::InProgress)
    {
        ::ProjectZ::Game1::GameManager->UpdateEquipment();
    }
    this->ReloadVirtualController();
}

auto ::ProjectZ::InGame::Pages::ControlSettingsPage::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch, ::Microsoft::Xna::Framework::Vector2 position, float height, float alpha) -> void {
    this->::ProjectZ::InGame::Interface::InterfacePage::Draw(spriteBatch, position, height, alpha);
    if (this->_showTooltip)
    {
        ::System::String* tooltipText = ::ProjectZ::InGame::Interface::PageTooltip::GetTooltipIndex(this->_controlSettingsList, this->_contentLayout, this->_tooltips);
        ::ProjectZ::InGame::Interface::PageTooltip::Draw(spriteBatch, tooltipText);
    }
}

// ---- DialogPathLoader.cs
auto ::ProjectZ::InGame::SaveLoad::DialogPathLoader::LoadScripts_s_DictionarysListDialogPath(::System::String* filePath, ::System::Collections::Generic::Dictionary<::System::String*, ::System::Collections::Generic::List<::ProjectZ::InGame::Overlay::DialogPath*>*>* dialogPaths) -> void {
    (filePath = ::ProjectZ::InGame::Things::GameFS::ToAssetPath(filePath));
    ::System::IO::StreamReader* reader = ::System::gc_new<::System::IO::StreamReader>(::ProjectZ::InGame::Things::GameFS::OpenRead(filePath));
    ::System::Finally __dispose_reader([&]{ if (reader) reader->Dispose(); });
    ::ProjectZ::InGame::SaveLoad::DialogPathLoader::LoadScripts_StreamReader_DictionarysListDialogPath_b(reader, dialogPaths, false);
}

auto ::ProjectZ::InGame::SaveLoad::DialogPathLoader::LoadScripts_StreamReader_DictionarysListDialogPath_b(::System::IO::StreamReader* reader, ::System::Collections::Generic::Dictionary<::System::String*, ::System::Collections::Generic::List<::ProjectZ::InGame::Overlay::DialogPath*>*>* dialogPaths, bool replaceKeys) -> void {
    ::System::Collections::Generic::HashSet<::System::String*>* replacedKeys = ::System::gc_new<::System::Collections::Generic::HashSet<::System::String*>>();
    while ((!reader->get_EndOfStream()))
    {
        ::System::String* strLine = reader->ReadLine()->Replace(__S(363), __S(0));
        if (((strLine->get_Length() == 0) || strLine->StartsWith(__S(365))))
        {
            continue;
        }
        ::System::Array<::System::String*>* split = strLine->Split(::System::Array<::System::String*>::Of({__S(3527)}), static_cast<::System::StringSplitOptions>(0));
        if ((split->get_Length() <= 1))
        {
            continue;
        }
        ::System::Array<::System::String*>* splitKey = split->at(0)->Split((char16_t)58, static_cast<::System::StringSplitOptions>(0));
        ::ProjectZ::InGame::Overlay::DialogPath* newPath = static_cast<::ProjectZ::InGame::Overlay::DialogPath*>(nullptr);
        if ((splitKey->get_Length() == 2))
        {
            (newPath = (::System::gc_alloc<::ProjectZ::InGame::Overlay::DialogPath>())->__ctor_s_s(splitKey->at(0), splitKey->at(1)));
        }
        else
        {
            (newPath = (::System::gc_alloc<::ProjectZ::InGame::Overlay::DialogPath>())->__ctor_s_s(splitKey->at(1), splitKey->at(2)));
        }
        {
            int32_t i = 1;
            for (; (i < split->get_Length()); (i++))
            {
                ::ProjectZ::InGame::SaveLoad::DialogPathLoader::AddAction(newPath, split->at(i), splitKey->at(0));
            }
        }
        if ((replaceKeys && replacedKeys->Add(splitKey->at(0))))
        {
            dialogPaths->Remove(splitKey->at(0));
        }
        if (dialogPaths->ContainsKey(splitKey->at(0)))
        {
            dialogPaths->get_Item(splitKey->at(0))->Add(newPath);
        }
        else
        {
            dialogPaths->Add(splitKey->at(0), ([&]() -> ::System::Collections::Generic::List<::ProjectZ::InGame::Overlay::DialogPath*>* { auto __t1 = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::Overlay::DialogPath*>>(); __t1->Add(newPath); return __t1; }()));
        }
    }
}

auto ::ProjectZ::InGame::SaveLoad::DialogPathLoader::AddAction(::ProjectZ::InGame::Overlay::DialogPath* path, ::System::String* split, ::System::String* key) -> void {
    if (((!split->Contains((char16_t)91)) && (split->get_Length() > 0)))
    {
        path->Action->Add(static_cast<::ProjectZ::InGame::Overlay::DialogAction*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::DialogActionStartDialog>())->__ctor(split)));
        return;
    }
    ::System::String* action = split->Replace(__S(3529), __S(0))->Replace(__S(3528), __S(0));
    ::System::Array<::System::String*>* stringSplit = action->Split((char16_t)58, static_cast<::System::StringSplitOptions>(0));
    if (::System::String::op_Equality(stringSplit->at(0), __S(384)))
    {
        path->Action->Add(static_cast<::ProjectZ::InGame::Overlay::DialogAction*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::DialogActionStartPath>())->__ctor(stringSplit->at(1))));
    }
    else
    {
        if (::System::String::op_Equality(stringSplit->at(0), __S(1018)))
        {
            path->Action->Add(static_cast<::ProjectZ::InGame::Overlay::DialogAction*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::DialogActionWait>())->__ctor(stringSplit->at(1), stringSplit->at(2))));
        }
        else
        {
            if (::System::String::op_Equality(stringSplit->at(0), __S(57)))
            {
                path->Action->Add(static_cast<::ProjectZ::InGame::Overlay::DialogAction*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::DialogActionEarnAchievement>())->__ctor(stringSplit->at(1))));
            }
            else
            {
                if (::System::String::op_Equality(stringSplit->at(0), __S(3530)))
                {
                    int32_t time_ = ::System::Prim<int32_t>::Parse(stringSplit->at(1));
                    path->Action->Add(static_cast<::ProjectZ::InGame::Overlay::DialogAction*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::DialogActionCountdown>())->__ctor(static_cast<float>(time_))));
                }
                else
                {
                    if (::System::String::op_Equality(stringSplit->at(0), __S(3531)))
                    {
                        path->Action->Add(static_cast<::ProjectZ::InGame::Overlay::DialogAction*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::DialogActionUpdateObjects>())->__ctor()));
                    }
                    else
                    {
                        if ((::System::String::op_Equality(stringSplit->at(0), __S(944)) && (stringSplit->get_Length() == 2)))
                        {
                            path->Action->Add(static_cast<::ProjectZ::InGame::Overlay::DialogAction*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::DialogActionFreezePlayerTime>())->__ctor(::System::Prim<int32_t>::Parse(stringSplit->at(1)))));
                        }
                        else
                        {
                            if ((::System::String::op_Equality(stringSplit->at(0), __S(944)) && (stringSplit->get_Length() == 3)))
                            {
                                path->Action->Add(static_cast<::ProjectZ::InGame::Overlay::DialogAction*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::DialogActionFreezePlayer>())->__ctor(stringSplit->at(1), stringSplit->at(2))));
                            }
                            else
                            {
                                if (::System::String::op_Equality(stringSplit->at(0), __S(3532)))
                                {
                                    path->Action->Add(static_cast<::ProjectZ::InGame::Overlay::DialogAction*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::DialogActionFreezePlayerSkippable>())->__ctor(::System::Prim<int32_t>::Parse(stringSplit->at(1)))));
                                }
                                else
                                {
                                    if ((::System::String::op_Equality(stringSplit->at(0), __S(3533)) && (stringSplit->get_Length() == 2)))
                                    {
                                        path->Action->Add(static_cast<::ProjectZ::InGame::Overlay::DialogAction*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::DialogActionLockPlayerTime>())->__ctor(::System::Prim<int32_t>::Parse(stringSplit->at(1)))));
                                    }
                                    else
                                    {
                                        if ((::System::String::op_Equality(stringSplit->at(0), __S(3533)) && (stringSplit->get_Length() == 3)))
                                        {
                                            path->Action->Add(static_cast<::ProjectZ::InGame::Overlay::DialogAction*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::DialogActionLockPlayer>())->__ctor(stringSplit->at(1), stringSplit->at(2))));
                                        }
                                        else
                                        {
                                            if ((::System::String::op_Equality(stringSplit->at(0), __S(697)) && (stringSplit->get_Length() == 6)))
                                            {
                                                path->Action->Add(static_cast<::ProjectZ::InGame::Overlay::DialogAction*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::DialogActionShake>())->__ctor(::System::Prim<int32_t>::Parse(stringSplit->at(1)), ::System::Prim<int32_t>::Parse(stringSplit->at(2)), ::System::Prim<int32_t>::Parse(stringSplit->at(3)), ::System::Prim<float>::Parse(stringSplit->at(4), static_cast<::System::IFormatProvider*>(::System::Globalization::CultureInfo::get_InvariantCulture())), ::System::Prim<float>::Parse(stringSplit->at(5), static_cast<::System::IFormatProvider*>(::System::Globalization::CultureInfo::get_InvariantCulture())))));
                                            }
                                            else
                                            {
                                                if (::System::String::op_Equality(stringSplit->at(0), __S(3534)))
                                                {
                                                    if ((stringSplit->get_Length() == 2))
                                                    {
                                                        path->Action->Add(static_cast<::ProjectZ::InGame::Overlay::DialogAction*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::DialogActionSetVariable>())->__ctor(key, stringSplit->at(1))));
                                                    }
                                                    else
                                                    {
                                                        path->Action->Add(static_cast<::ProjectZ::InGame::Overlay::DialogAction*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::DialogActionSetVariable>())->__ctor(stringSplit->at(1), stringSplit->at(2))));
                                                    }
                                                }
                                                else
                                                {
                                                    if (::System::String::op_Equality(stringSplit->at(0), __S(3535)))
                                                    {
                                                        path->Action->Add(static_cast<::ProjectZ::InGame::Overlay::DialogAction*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::DialogActionAddValue>())->__ctor(stringSplit->at(1), ::System::Prim<int32_t>::Parse(stringSplit->at(2)), stringSplit->at(3))));
                                                    }
                                                    else
                                                    {
                                                        if (::System::String::op_Equality(stringSplit->at(0), __S(3536)))
                                                        {
                                                            path->Action->Add(static_cast<::ProjectZ::InGame::Overlay::DialogAction*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::DialogActionGetVariable>())->__ctor(stringSplit->at(1), stringSplit->at(2), stringSplit->at(3))));
                                                        }
                                                        else
                                                        {
                                                            if (::System::String::op_Equality(stringSplit->at(0), __S(3537)))
                                                            {
                                                                path->Action->Add(static_cast<::ProjectZ::InGame::Overlay::DialogAction*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::DialogActionRemoveString>())->__ctor(stringSplit->at(1))));
                                                            }
                                                            else
                                                            {
                                                                if (::System::String::op_Equality(stringSplit->at(0), __S(3538)))
                                                                {
                                                                    path->Action->Add(static_cast<::ProjectZ::InGame::Overlay::DialogAction*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::DialogActionRemoveInt>())->__ctor(stringSplit->at(1))));
                                                                }
                                                                else
                                                                {
                                                                    if (::System::String::op_Equality(stringSplit->at(0), __S(3539)))
                                                                    {
                                                                        path->Action->Add(static_cast<::ProjectZ::InGame::Overlay::DialogAction*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::DialogActionGetRandom>())->__ctor(stringSplit->at(1), stringSplit->at(2), stringSplit->at(3))));
                                                                    }
                                                                    else
                                                                    {
                                                                        if (::System::String::op_Equality(stringSplit->at(0), __S(554)))
                                                                        {
                                                                            path->Action->Add(static_cast<::ProjectZ::InGame::Overlay::DialogAction*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::DialogActionGetCloak>())->__ctor(stringSplit->at(1))));
                                                                        }
                                                                        else
                                                                        {
                                                                            if (::System::String::op_Equality(stringSplit->at(0), __S(3540)))
                                                                            {
                                                                                int32_t itemCount = ::System::Prim<int32_t>::Parse(stringSplit->at(2));
                                                                                path->Action->Add(static_cast<::ProjectZ::InGame::Overlay::DialogAction*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::DialogActionCheckItem>())->__ctor(stringSplit->at(1), itemCount, stringSplit->at(3))));
                                                                            }
                                                                            else
                                                                            {
                                                                                if (::System::String::op_Equality(stringSplit->at(0), __S(1063)))
                                                                                {
                                                                                    int32_t cooldownTime = ::System::Prim<int32_t>::Parse(stringSplit->at(1));
                                                                                    path->Action->Add(static_cast<::ProjectZ::InGame::Overlay::DialogAction*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::DialogActionCooldown>())->__ctor(cooldownTime, stringSplit->at(2))));
                                                                                }
                                                                                else
                                                                                {
                                                                                    if (::System::String::op_Equality(stringSplit->at(0), __S(3541)))
                                                                                    {
                                                                                        int32_t itemCount = ::System::Prim<int32_t>::Parse(stringSplit->at(2));
                                                                                        path->Action->Add(static_cast<::ProjectZ::InGame::Overlay::DialogAction*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::DialogActionAddItem>())->__ctor(stringSplit->at(1), itemCount)));
                                                                                    }
                                                                                    else
                                                                                    {
                                                                                        if (::System::String::op_Equality(stringSplit->at(0), __S(3542)))
                                                                                        {
                                                                                            int32_t itemCount = ::System::Prim<int32_t>::Parse(stringSplit->at(2));
                                                                                            path->Action->Add(static_cast<::ProjectZ::InGame::Overlay::DialogAction*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::DialogActionAddItemAmount>())->__ctor(stringSplit->at(1), itemCount)));
                                                                                        }
                                                                                        else
                                                                                        {
                                                                                            if (::System::String::op_Equality(stringSplit->at(0), __S(3543)))
                                                                                            {
                                                                                                int32_t itemCount = ::System::Prim<int32_t>::Parse(stringSplit->at(2));
                                                                                                path->Action->Add(static_cast<::ProjectZ::InGame::Overlay::DialogAction*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::DialogActionRemoveItem>())->__ctor(stringSplit->at(1), itemCount, stringSplit->at(3))));
                                                                                            }
                                                                                            else
                                                                                            {
                                                                                                if (::System::String::op_Equality(stringSplit->at(0), __S(3544)))
                                                                                                {
                                                                                                    path->Action->Add(static_cast<::ProjectZ::InGame::Overlay::DialogAction*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::DialogActionRemoveEquipment>())->__ctor(stringSplit->at(1), stringSplit->at(2))));
                                                                                                }
                                                                                                else
                                                                                                {
                                                                                                    if (::System::String::op_Equality(stringSplit->at(0), __S(3545)))
                                                                                                    {
                                                                                                        if ((stringSplit->get_Length() == 3))
                                                                                                        {
                                                                                                            path->Action->Add(static_cast<::ProjectZ::InGame::Overlay::DialogAction*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::DialogActionStopMusicTime>())->__ctor(::System::Prim<int32_t>::Parse(stringSplit->at(1)), ::System::Prim<int32_t>::Parse(stringSplit->at(2)))));
                                                                                                        }
                                                                                                        else
                                                                                                        {
                                                                                                            path->Action->Add(static_cast<::ProjectZ::InGame::Overlay::DialogAction*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::DialogActionStopMusic>())->__ctor()));
                                                                                                        }
                                                                                                    }
                                                                                                    else
                                                                                                    {
                                                                                                        if (::System::String::op_Equality(stringSplit->at(0), __S(2085)))
                                                                                                        {
                                                                                                            int32_t songNr = ::System::Prim<int32_t>::Parse(stringSplit->at(1));
                                                                                                            int32_t priority = ::System::Prim<int32_t>::Parse(stringSplit->at(2));
                                                                                                            path->Action->Add(static_cast<::ProjectZ::InGame::Overlay::DialogAction*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::DialogActionPlayMusic>())->__ctor(songNr, priority)));
                                                                                                        }
                                                                                                        else
                                                                                                        {
                                                                                                            if (::System::String::op_Equality(stringSplit->at(0), __S(3546)))
                                                                                                            {
                                                                                                                path->Action->Add(static_cast<::ProjectZ::InGame::Overlay::DialogAction*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::DialogActionMusicSpeed>())->__ctor(::System::Prim<float>::Parse(stringSplit->at(1), static_cast<::System::IFormatProvider*>(::System::Globalization::CultureInfo::get_InvariantCulture())))));
                                                                                                            }
                                                                                                            else
                                                                                                            {
                                                                                                                if (::System::String::op_Equality(stringSplit->at(0), __S(3547)))
                                                                                                                {
                                                                                                                    path->Action->Add(static_cast<::ProjectZ::InGame::Overlay::DialogAction*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::DialogActionSoundEffect>())->__ctor(stringSplit->at(1))));
                                                                                                                }
                                                                                                                else
                                                                                                                {
                                                                                                                    if (::System::String::op_Equality(stringSplit->at(0), __S(559)))
                                                                                                                    {
                                                                                                                        ::System::Array<::System::String*>* choices = ::System::Array<::System::String*>::New((stringSplit->get_Length() - 3));
                                                                                                                        {
                                                                                                                            int32_t j = 0;
                                                                                                                            for (; (j < (stringSplit->get_Length() - 3)); (j++))
                                                                                                                            {
                                                                                                                                (choices->at(j) = stringSplit->at((j + 3)));
                                                                                                                            }
                                                                                                                        }
                                                                                                                        path->Action->Add(static_cast<::ProjectZ::InGame::Overlay::DialogAction*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::DialogActionDialog>())->__ctor(stringSplit->at(1), stringSplit->at(2), choices)));
                                                                                                                    }
                                                                                                                    else
                                                                                                                    {
                                                                                                                        if (::System::String::op_Equality(stringSplit->at(0), __S(3548)))
                                                                                                                        {
                                                                                                                            path->Action->Add(static_cast<::ProjectZ::InGame::Overlay::DialogAction*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::DialogActionClose>())->__ctor()));
                                                                                                                        }
                                                                                                                        else
                                                                                                                        {
                                                                                                                            if (::System::String::op_Equality(stringSplit->at(0), __S(3549)))
                                                                                                                            {
                                                                                                                                path->Action->Add(static_cast<::ProjectZ::InGame::Overlay::DialogAction*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::DialogActionBuyItem>())->__ctor(stringSplit->at(1))));
                                                                                                                            }
                                                                                                                            else
                                                                                                                            {
                                                                                                                                if (::System::String::op_Equality(stringSplit->at(0), __S(3550)))
                                                                                                                                {
                                                                                                                                    path->Action->Add(static_cast<::ProjectZ::InGame::Overlay::DialogAction*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::DialogActionOpenBook>())->__ctor()));
                                                                                                                                }
                                                                                                                                else
                                                                                                                                {
                                                                                                                                    if (::System::String::op_Equality(stringSplit->at(0), __S(3551)))
                                                                                                                                    {
                                                                                                                                        path->Action->Add(static_cast<::ProjectZ::InGame::Overlay::DialogAction*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::DialogActionStartSequence>())->__ctor(stringSplit->at(1))));
                                                                                                                                    }
                                                                                                                                    else
                                                                                                                                    {
                                                                                                                                        if (::System::String::op_Equality(stringSplit->at(0), __S(3552)))
                                                                                                                                        {
                                                                                                                                            int32_t posX = ::System::Prim<int32_t>::Parse(stringSplit->at(2));
                                                                                                                                            int32_t posY = ::System::Prim<int32_t>::Parse(stringSplit->at(3));
                                                                                                                                            path->Action->Add(static_cast<::ProjectZ::InGame::Overlay::DialogAction*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::DialogActionSeqSetPosition>())->__ctor(stringSplit->at(1), ::Microsoft::Xna::Framework::Vector2(static_cast<float>(posX), static_cast<float>(posY)))));
                                                                                                                                        }
                                                                                                                                        else
                                                                                                                                        {
                                                                                                                                            if (::System::String::op_Equality(stringSplit->at(0), __S(3553)))
                                                                                                                                            {
                                                                                                                                                int32_t posX = ::System::Prim<int32_t>::Parse(stringSplit->at(2));
                                                                                                                                                int32_t posY = ::System::Prim<int32_t>::Parse(stringSplit->at(3));
                                                                                                                                                float time_ = ::System::Prim<float>::Parse(stringSplit->at(4), static_cast<::System::IFormatProvider*>(::System::Globalization::CultureInfo::get_InvariantCulture()));
                                                                                                                                                path->Action->Add(static_cast<::ProjectZ::InGame::Overlay::DialogAction*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::DialogActionSeqLerp>())->__ctor(stringSplit->at(1), ::Microsoft::Xna::Framework::Vector2(static_cast<float>(posX), static_cast<float>(posY)), time_)));
                                                                                                                                            }
                                                                                                                                            else
                                                                                                                                            {
                                                                                                                                                if (::System::String::op_Equality(stringSplit->at(0), __S(3554)))
                                                                                                                                                {
                                                                                                                                                    uint8_t colorR = ::System::Prim<uint8_t>::Parse(stringSplit->at(2));
                                                                                                                                                    uint8_t colorG = ::System::Prim<uint8_t>::Parse(stringSplit->at(3));
                                                                                                                                                    uint8_t colorB = ::System::Prim<uint8_t>::Parse(stringSplit->at(4));
                                                                                                                                                    uint8_t colorA = ::System::Prim<uint8_t>::Parse(stringSplit->at(5));
                                                                                                                                                    int32_t time_ = ::System::Prim<int32_t>::Parse(stringSplit->at(6));
                                                                                                                                                    path->Action->Add(static_cast<::ProjectZ::InGame::Overlay::DialogAction*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::DialogActionSeqColorLerp>())->__ctor(stringSplit->at(1), ::Microsoft::Xna::Framework::Color(colorR, colorG, colorB, colorA), time_)));
                                                                                                                                                }
                                                                                                                                                else
                                                                                                                                                {
                                                                                                                                                    if (::System::String::op_Equality(stringSplit->at(0), __S(3555)))
                                                                                                                                                    {
                                                                                                                                                        path->Action->Add(static_cast<::ProjectZ::InGame::Overlay::DialogAction*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::DialogActionSeqPlay>())->__ctor(stringSplit->at(1), stringSplit->at(2))));
                                                                                                                                                    }
                                                                                                                                                    else
                                                                                                                                                    {
                                                                                                                                                        if (::System::String::op_Equality(stringSplit->at(0), __S(3556)))
                                                                                                                                                        {
                                                                                                                                                            int32_t stopFrameIndex = ::System::Prim<int32_t>::Parse(stringSplit->at(2));
                                                                                                                                                            path->Action->Add(static_cast<::ProjectZ::InGame::Overlay::DialogAction*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::DialogActionFinishAnimation>())->__ctor(stringSplit->at(1), stopFrameIndex)));
                                                                                                                                                        }
                                                                                                                                                        else
                                                                                                                                                        {
                                                                                                                                                            if (::System::String::op_Equality(stringSplit->at(0), __S(3557)))
                                                                                                                                                            {
                                                                                                                                                                path->Action->Add(static_cast<::ProjectZ::InGame::Overlay::DialogAction*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::DialogActionCloseOverlay>())->__ctor()));
                                                                                                                                                            }
                                                                                                                                                            else
                                                                                                                                                            {
                                                                                                                                                                if (::System::String::op_Equality(stringSplit->at(0), __S(3558)))
                                                                                                                                                                {
                                                                                                                                                                    path->Action->Add(static_cast<::ProjectZ::InGame::Overlay::DialogAction*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::DialogActionFillHearts>())->__ctor()));
                                                                                                                                                                }
                                                                                                                                                                else
                                                                                                                                                                {
                                                                                                                                                                    if (::System::String::op_Equality(stringSplit->at(0), __S(752)))
                                                                                                                                                                    {
                                                                                                                                                                        path->Action->Add(static_cast<::ProjectZ::InGame::Overlay::DialogAction*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::DialogActionSpawnObject>())->__ctor(key, stringSplit->at(1), stringSplit->at(2))));
                                                                                                                                                                    }
                                                                                                                                                                    else
                                                                                                                                                                    {
                                                                                                                                                                        if (::System::String::op_Equality(stringSplit->at(0), __S(3559)))
                                                                                                                                                                        {
                                                                                                                                                                            path->Action->Add(static_cast<::ProjectZ::InGame::Overlay::DialogAction*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::DialogActionChangeMap>())->__ctor(stringSplit->at(1), stringSplit->at(2))));
                                                                                                                                                                        }
                                                                                                                                                                        else
                                                                                                                                                                        {
                                                                                                                                                                            if (::System::String::op_Equality(stringSplit->at(0), __S(3560)))
                                                                                                                                                                            {
                                                                                                                                                                                path->Action->Add(static_cast<::ProjectZ::InGame::Overlay::DialogAction*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::DialogActionSaveHistory>())->__ctor(::System::Prim<bool>::Parse(stringSplit->at(1)))));
                                                                                                                                                                            }
                                                                                                                                                                            else
                                                                                                                                                                            {
                                                                                                                                                                                if (::System::String::op_Equality(stringSplit->at(0), __S(93)))
                                                                                                                                                                                {
                                                                                                                                                                                    path->Action->Add(static_cast<::ProjectZ::InGame::Overlay::DialogAction*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::DialogDisableOptions>())->__ctor(::System::Prim<bool>::Parse(stringSplit->at(1)))));
                                                                                                                                                                                }
                                                                                                                                                                                else
                                                                                                                                                                                {
                                                                                                                                                                                    if (::System::String::op_Equality(stringSplit->at(0), __S(94)))
                                                                                                                                                                                    {
                                                                                                                                                                                        path->Action->Add(static_cast<::ProjectZ::InGame::Overlay::DialogAction*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::DialogDisableInventory>())->__ctor(::System::Prim<bool>::Parse(stringSplit->at(1)))));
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
            }
        }
    }
}


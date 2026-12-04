#pragma once
#include "types.h"
template<class T> inline auto ::ProjectZ::Base::ObjActivator::GetActivator(::System::Reflection::ConstructorInfo* ctor) -> ::System::Delegate<T(::System::Array<::System::Object*>*)>* {
    auto __c_ctor = ::System::gc_new<::System::Cell<::System::Reflection::ConstructorInfo*>>(ctor);
    return ::System::Delegate<T(::System::Array<::System::Object*>*)>::New({__c_ctor}, [=](::System::Array<::System::Object*>* args) -> T
        {
            return ::System::conv<T>(__c_ctor->v->Invoke(args));
        });
}

template<class T> inline auto ::ProjectZ::Base::UI::UiEditList<T>::__ctor(::Microsoft::Xna::Framework::Rectangle rectangle, ::Microsoft::Xna::Framework::Graphics::SpriteFont* font, ::System::Collections::Generic::List<T>* list, ::System::String* elementId, ::System::String* screen, ::System::Delegate<void(::ProjectZ::Base::UI::UiElement*)>* update) -> ::ProjectZ::Base::UI::UiEditList<T>* {
    this->_currentSelection = -1;
    this->_startSelection = -1;
    this->::ProjectZ::Base::UI::UiElement::__ctor(elementId, screen);
    (this->Rectangle = rectangle);
    (this->_list = list);
    (this->UpdateFunction = update);
    (this->Font = font);
    return this;
}

template<class T> inline auto ::ProjectZ::Base::UI::UiEditList<T>::Update() -> void {
    int32_t listEntrySize = 17;
    (this->_currentSelection = -1);
    if (::ProjectZ::Base::InputHandler::MouseIntersect(this->Rectangle))
    {
        {
            if (::ProjectZ::Base::InputHandler::MouseWheelUp())
            {
                (this->_scrollPosition--);
            }
            if (::ProjectZ::Base::InputHandler::MouseWheelDown())
            {
                (this->_scrollPosition++);
            }
            int32_t maxVisibleEntries = ((this->Rectangle).Height / listEntrySize);
            int32_t maxScrollPosition = ((maxVisibleEntries >= this->_list->get_Count()) ? 0 : (this->_list->get_Count() - maxVisibleEntries));
            (this->_scrollPosition = ::System::Math::Clamp(this->_scrollPosition, 0, maxScrollPosition));
        }
        (this->_currentSelection = ((((::ProjectZ::Base::InputHandler::MousePosition()).Y - (this->Rectangle).Y) + (this->_scrollPosition * listEntrySize)) / listEntrySize));
        if (((this->_currentSelection < this->_list->get_Count()) && ::ProjectZ::Base::InputHandler::MouseLeftStart()))
        {
            (this->_isSwapping = true);
            (this->SelectedEntry = this->_currentSelection);
            (this->_startSelection = this->_currentSelection);
        }
        if ((this->_isSwapping && ::ProjectZ::Base::InputHandler::MouseLeftDown_0()))
        {
            if (((this->_startSelection != this->_currentSelection) && (this->_currentSelection < this->_list->get_Count())))
            {
                T copy = this->_list->get_Item(this->_startSelection);
                this->_list->set_Item(this->_startSelection, this->_list->get_Item(this->_currentSelection));
                this->_list->set_Item(this->_currentSelection, copy);
                (this->_startSelection = this->_currentSelection);
                (this->SelectedEntry = this->_currentSelection);
            }
        }
    }
    if ((!::ProjectZ::Base::InputHandler::MouseLeftDown_0()))
    {
        (this->_isSwapping = false);
    }
    this->::ProjectZ::Base::UI::UiElement::Update();
}

template<class T> inline auto ::ProjectZ::Base::UI::UiEditList<T>::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    int32_t posY = (this->Rectangle).Y;
    {
        int32_t i = this->_scrollPosition;
        for (; (i < this->_list->get_Count()); (i++))
        {
            bool marked = ((this->_currentSelection == i) || (this->SelectedEntry == i));
            ::Microsoft::Xna::Framework::Rectangle buttonRectangle = ::Microsoft::Xna::Framework::Rectangle(((this->Rectangle).X + 5), (posY + 5), ((this->Rectangle).Width - 10), 16);
            spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprWhite, buttonRectangle, (marked ? this->FontColor : this->BackgroundColor));
            ::System::String* text = ::System::Obj_ToString(this->_list->get_Item(i));
            ::Microsoft::Xna::Framework::Vector2 labelSize = this->Font->MeasureString(text);
            ::Microsoft::Xna::Framework::Vector2 textPosition = ::Microsoft::Xna::Framework::Vector2(static_cast<float>(static_cast<int32_t>((static_cast<float>(((this->Rectangle).X + ((this->Rectangle).Width / 2))) - ((labelSize).X / 2.0f)))), static_cast<float>(static_cast<int32_t>(((static_cast<float>(((posY + 1) + 8)) - ((labelSize).Y / 2.0f)) + 2.0f))));
            spriteBatch->DrawString(this->Font, text, textPosition, (marked ? this->BackgroundColor : this->FontColor));
            (posY += 17);
        }
    }
    if ((this->_list->get_Count() > 0))
    {
        int32_t listEntrySize = 17;
        int32_t maxVisibleEntries = ((this->Rectangle).Height / listEntrySize);
        int32_t maxScrollPosition = ((maxVisibleEntries >= this->_list->get_Count()) ? 0 : (this->_list->get_Count() - maxVisibleEntries));
        int32_t scrollBarHeight = static_cast<int32_t>(((static_cast<float>(maxVisibleEntries) / static_cast<float>(this->_list->get_Count())) * static_cast<float>((this->Rectangle).Height)));
        if ((maxScrollPosition > 0))
        {
            spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprWhite, ::Microsoft::Xna::Framework::Rectangle((((this->Rectangle).get_Right() - 5) + 1), (this->Rectangle).Y, 3, (this->Rectangle).Height), ::ProjectZ::InGame::Things::Values::ColorBackgroundLight);
            spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprWhite, ::Microsoft::Xna::Framework::Rectangle((((this->Rectangle).get_Right() - 5) + 1), ((this->Rectangle).Y + static_cast<int32_t>(((static_cast<float>(this->_scrollPosition) / static_cast<float>(maxScrollPosition)) * static_cast<float>(((this->Rectangle).Height - scrollBarHeight))))), 3, scrollBarHeight), this->BackgroundColor);
        }
    }
}

template<class T> inline auto ::ProjectZ::InGame::Map::ObjectManager::ReduceToClosestHittable(::System::Delegate<bool(T)>* shouldRestrict, ::ProjectZ::Base::Box hitBox, ::Microsoft::Xna::Framework::Vector2 forceOrigin) -> void {
    auto target = ::System::gc_new<::System::Cell<T>>(T{});
    float targetDistanceSq = 3.4028235E+38f;
    for (::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject : ::System::iter(*(this->_hittableObjectList)))
    {
        if (((gameObject->GetType() != ::System::TypeOf<T>()) || (!gameObject->get_IsActive())))
        {
            continue;
        }
        T obj = ::System::conv<T>(gameObject);
        if ((!shouldRestrict->Invoke(obj)))
        {
            continue;
        }
        ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* hittableComponent = dynamic_cast<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent*>(::System::deref(obj).Components->at(::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index));
        if (((!hittableComponent->IsActive) || (!(hittableComponent->HittableBox->Box).Intersects(hitBox))))
        {
            continue;
        }
        float distanceSq = ::Microsoft::Xna::Framework::Vector2::DistanceSquared((hittableComponent->HittableBox->Box).get_Center(), forceOrigin);
        if (((::System::conv<::System::Object*>(target->v) == static_cast<::System::Object*>(nullptr)) || (distanceSq < targetDistanceSq)))
        {
            (target->v = obj);
            (targetDistanceSq = distanceSq);
        }
    }
    if ((::System::conv<::System::Object*>(target->v) != static_cast<::System::Object*>(nullptr)))
    {
        this->_hittableObjectList->RemoveAll(::System::Delegate<bool(::ProjectZ::InGame::GameObjects::Base::GameObject*)>::New({target}, [=](::ProjectZ::InGame::GameObjects::Base::GameObject* go) -> bool
            {
                return ((go->GetType() == ::System::TypeOf<T>()) && (!::System::Object::ReferenceEquals(static_cast<::System::Object*>(go), ::System::conv<::System::Object*>(target->v))));
            }));
    }
}


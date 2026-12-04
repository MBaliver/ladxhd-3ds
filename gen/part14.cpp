// Generated. Do not edit.
#include "types_impl.h"
namespace plat { bool tune(const char*); }
#include <algorithm>
#include <cmath>
#include <string>
#include <unordered_map>
#include <vector>
namespace dual { void loadingTick(float progress); void loadingDone(); }   // runtime/load_indicator.cpp
// ---- UIManager.cs
auto ::ProjectZ::Base::UI::UiManager::RemoveMarked(::System::Collections::Generic::List<::ProjectZ::Base::UI::UiElement*>* list) -> void {
    list->RemoveAll(::System::Delegate<bool(::ProjectZ::Base::UI::UiElement*)>::New({}, [=](::ProjectZ::Base::UI::UiElement* e) -> bool
        {
            return e->Remove;
        }));
}

auto ::ProjectZ::Base::UI::UiManager::EnqueueDeferredAction(::System::Delegate<void()>* action) -> void {
    this->_deferredActions->Enqueue(action);
}

auto ::ProjectZ::Base::UI::UiManager::RunDeferredActions() -> void {
    while (((this->_deferredActions->get_Count() > 0) && (!::ProjectZ::Base::InputHandler::MouseLeftDown_0())))
    {
        ::System::Delegate<void()>* action = this->_deferredActions->Dequeue();
        ::ProjectZ::Base::InputHandler::ResetInputState();
        action->Invoke();
        ::ProjectZ::Base::InputHandler::ResetInputState();
    }
}

auto ::ProjectZ::Base::UI::UiManager::UpdateElements(::System::Collections::Generic::List<::ProjectZ::Base::UI::UiElement*>* list) -> void {
    for (::ProjectZ::Base::UI::UiElement* element : ::System::iter(*(::System::Linq::Enumerable::ToList<::ProjectZ::Base::UI::UiElement*>(static_cast<::System::Collections::Generic::IEnumerable<::ProjectZ::Base::UI::UiElement*>*>(list)))))
    {
        if (::System::Linq::Enumerable::Contains<::System::String*>(static_cast<::System::Collections::Generic::IEnumerable<::System::String*>*>(element->Screens), this->_currentScreen))
        {
            element->Update();
        }
    }
}

auto ::ProjectZ::Base::UI::UiManager::Update() -> void {
    this->RunDeferredActions();
    ::ProjectZ::Base::UI::UiManager::RemoveMarked(this->_elementList);
    ::ProjectZ::Base::UI::UiManager::RemoveMarked(this->_elementListNoHide);
    this->UpdateElements(this->_elementList);
    this->UpdateElements(this->_elementListNoHide);
}

auto ::ProjectZ::Base::UI::UiManager::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    if (::ProjectZ::Base::UI::UiManager::HideOverlay)
    {
        ::ProjectZ::Game1::GameManager->InGameOverlay->TextboxOverlay->get_TextboxBackground()->Draw(spriteBatch);
        auto* choices = ::ProjectZ::Game1::GameManager->InGameOverlay->TextboxOverlay->get_TextboxBackgroundChoice();
        for (int32_t i = 0, n = choices->get_Count(); i < n; ++i)
        {
            ::ProjectZ::Base::UI::UiRectangle* element = choices->get_Item(i);
            if ((::System::Linq::Enumerable::Contains<::System::String*>(static_cast<::System::Collections::Generic::IEnumerable<::System::String*>*>(element->Screens), this->_currentScreen) && element->IsVisible))
            {
                element->Draw(spriteBatch);
            }
        }
        return;
    }
    for (int32_t i = 0, n = this->_elementList->get_Count(); i < n; ++i)
    {
        ::ProjectZ::Base::UI::UiElement* element = this->_elementList->get_Item(i);
        if ((::System::Linq::Enumerable::Contains<::System::String*>(static_cast<::System::Collections::Generic::IEnumerable<::System::String*>*>(element->Screens), this->_currentScreen) && element->IsVisible))
        {
            element->Draw(spriteBatch);
        }
    }
    for (int32_t i = 0, n = this->_elementListNoHide->get_Count(); i < n; ++i)
    {
        ::ProjectZ::Base::UI::UiElement* element = this->_elementListNoHide->get_Item(i);
        if ((::System::Linq::Enumerable::Contains<::System::String*>(static_cast<::System::Collections::Generic::IEnumerable<::System::String*>*>(element->Screens), this->_currentScreen) && element->IsVisible))
        {
            element->Draw(spriteBatch);
        }
    }
}

auto ::ProjectZ::Base::UI::UiManager::DrawBlur(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    for (int32_t i = 0, n = this->_elementListNoHide->get_Count(); i < n; ++i)
    {
        ::ProjectZ::Base::UI::UiElement* element = this->_elementListNoHide->get_Item(i);
        if ((::System::Linq::Enumerable::Contains<::System::String*>(static_cast<::System::Collections::Generic::IEnumerable<::System::String*>*>(element->Screens), this->_currentScreen) && element->IsVisible))
        {
            element->DrawBlur(spriteBatch);
        }
    }
    if (::ProjectZ::Base::UI::UiManager::HideOverlay)
    {
        ::ProjectZ::Game1::GameManager->InGameOverlay->TextboxOverlay->get_TextboxBackground()->DrawBlur(spriteBatch);
        auto* choices = ::ProjectZ::Game1::GameManager->InGameOverlay->TextboxOverlay->get_TextboxBackgroundChoice();
        for (int32_t i = 0, n = choices->get_Count(); i < n; ++i)
        {
            ::ProjectZ::Base::UI::UiRectangle* element = choices->get_Item(i);
            if ((::System::Linq::Enumerable::Contains<::System::String*>(static_cast<::System::Collections::Generic::IEnumerable<::System::String*>*>(element->Screens), this->_currentScreen) && element->IsVisible))
            {
                element->DrawBlur(spriteBatch);
            }
        }
        return;
    }
    for (int32_t i = 0, n = this->_elementList->get_Count(); i < n; ++i)
    {
        ::ProjectZ::Base::UI::UiElement* element = this->_elementList->get_Item(i);
        if ((::System::Linq::Enumerable::Contains<::System::String*>(static_cast<::System::Collections::Generic::IEnumerable<::System::String*>*>(element->Screens), this->_currentScreen) && element->IsVisible))
        {
            element->DrawBlur(spriteBatch);
        }
    }
}

auto ::ProjectZ::Base::UI::UiManager::OnResize() -> void {
    for (::ProjectZ::Base::UI::UiElement* uiElement : ::System::iter(*(::System::Linq::Enumerable::ToList<::ProjectZ::Base::UI::UiElement*>(this->get_AllElements()))))
    {
        { auto __t1 = uiElement->SizeUpdate; if (__t1 != nullptr) { __t1->Invoke(uiElement); } };
    }
}

auto ::ProjectZ::Base::UI::UiManager::AddElement(::ProjectZ::Base::UI::UiElement* element, bool alwaysDraw) -> ::ProjectZ::Base::UI::UiElement* {
    if ((static_cast<::System::Object*>(element) == static_cast<::System::Object*>(nullptr)))
    {
        return static_cast<::ProjectZ::Base::UI::UiElement*>(nullptr);
    }
    if (alwaysDraw)
    {
        this->_elementListNoHide->Add(element);
    }
    else
    {
        this->_elementList->Add(element);
    }
    return element;
}

auto ::ProjectZ::Base::UI::UiManager::GetElement(::System::String* elementId) -> ::ProjectZ::Base::UI::UiElement* {
    auto __c_elementId = ::System::gc_new<::System::Cell<::System::String*>>(elementId);
    return ::System::Linq::Enumerable::FirstOrDefault<::ProjectZ::Base::UI::UiElement*>(this->get_AllElements(), ::System::Delegate<bool(::ProjectZ::Base::UI::UiElement*)>::New({__c_elementId}, [=](::ProjectZ::Base::UI::UiElement* e) -> bool
        {
            return ::System::String::op_Equality(e->ElementId, __c_elementId->v);
        }));
}

auto ::ProjectZ::Base::UI::UiManager::RemoveElement(::System::String* elementId, ::System::String* screenId) -> void {
    for (::ProjectZ::Base::UI::UiElement* element : ::System::iter(*(::System::Linq::Enumerable::ToList<::ProjectZ::Base::UI::UiElement*>(this->get_AllElements()))))
    {
        if ((element->ElementId->Contains(elementId) && ::System::Linq::Enumerable::Contains<::System::String*>(static_cast<::System::Collections::Generic::IEnumerable<::System::String*>*>(element->Screens), screenId)))
        {
            (element->Remove = true);
        }
    }
}

auto ::ProjectZ::Base::UI::UiManager::get_CurrentScreen() -> ::System::String* {
    return this->_currentScreen;
}

void ::ProjectZ::Base::UI::UiManager::set_CurrentScreen(::System::String* value) {
    // [perf-60fps] ToUpper() allocated a new string on every call (several per frame).
    // Screen names are a small fixed set: cache one pinned upper-case copy per name.
    if (this->_currentScreen && value->s == this->_currentScreen->s) return;
    static std::vector<std::pair<std::u16string, ::System::String*>> s_upper;
    for (auto& e : s_upper) if (e.first == value->s) { (this->_currentScreen = e.second); return; }
    ::System::String* up = value->ToUpper();
    if (s_upper.size() < 64) { s_upper.emplace_back(value->s, up); ::System::gc::pin(up); }
    (this->_currentScreen = up);
}

auto ::ProjectZ::Base::UI::UiManager::get_AllElements() -> ::System::Collections::Generic::IEnumerable<::ProjectZ::Base::UI::UiElement*>* {
    return ::System::Linq::Enumerable::Concat<::ProjectZ::Base::UI::UiElement*>(static_cast<::System::Collections::Generic::IEnumerable<::ProjectZ::Base::UI::UiElement*>*>(this->_elementList), static_cast<::System::Collections::Generic::IEnumerable<::ProjectZ::Base::UI::UiElement*>*>(this->_elementListNoHide));
}

// ---- AiTriggerUpdate.cs
auto ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerUpdate::__ctor(::System::Delegate<void()>* update) -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerUpdate* {
    this->::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger::__ctor();
    (this->UpdateFun = update);
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerUpdate::Update() -> void {
    { auto __t1 = this->UpdateFun; if (__t1 != nullptr) { __t1->Invoke(); } };
}

// ---- AiComponent.cs
auto ::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::ChangeState(::System::String* newStateId, bool silentMode) -> void {
    (this->LastStateId = this->CurrentStateId);
    (this->CurrentStateId = newStateId);
    (this->CurrentState = this->States->get_Item(newStateId));
    if ((!silentMode))
    {
        { auto __t1 = this->CurrentState->Init; if (__t1 != nullptr) { __t1->Invoke(); } };
        for (::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger* trigger : ::System::iter(*(this->CurrentState->Trigger)))
        {
            trigger->OnInit();
        }
    }
}

// ---- BodyDrawShadowComponent.cs
auto ::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent::__ctor(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* body, ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite) -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent* {
    this->ShadowWidth = 8;
    this->ShadowHeight = 4;
    this->OffsetY = 0;
    this->Transparency = 1.0f;
    this->::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::__ctor_0();
    (this->_body = body);
    (this->_sprite = sprite);
    (this->Draw = ([&]() { auto __t1 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)28, __t1, [__t1](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t1->SpriteDrawFunction(__a0); }); }()));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent::SpriteDrawFunction(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    if (((!this->IsActive) || (!this->_sprite->IsVisible)))
    {
        return;
    }
    float multSprite = (1.0f - (this->_body->Position->Z / 10.0f));
    if (((multSprite > 0.0f) && (static_cast<::System::Object*>(this->Owner->Map) != static_cast<::System::Object*>(nullptr))))
    {
        this->_sprite->DrawShadow(spriteBatch, ((::Microsoft::Xna::Framework::Color::get_White() * this->Transparency) * multSprite), -1, ([&]() -> float { auto __t1 = this->Height; return __t1.HasValue ? (float)__t1.Value : this->Owner->Map->ShadowHeight; }()), ([&]() -> float { auto __t2 = this->Rotation; return __t2.HasValue ? (float)__t2.Value : this->Owner->Map->ShadowRotation; }()));
    }
    float shadowZ = this->_body->Position->Z;
    if (((shadowZ <= 0.0f) && (this->HeightOverride != static_cast<::System::Delegate<float()>*>(nullptr))))
    {
        (shadowZ = this->HeightOverride->Invoke());
    }
    if ((shadowZ > 0.0f))
    {
        float mult = ::Microsoft::Xna::Framework::MathHelper::Clamp((shadowZ / 1.0f), 0.0f, 1.0f);
        ::ProjectZ::InGame::Graphics::DrawHelper::DrawShadow(::ProjectZ::InGame::Graphics::Resources::get_SprItem(), ::Microsoft::Xna::Framework::Vector2((((this->_body->BodyBox->Box).X + ((this->_body->BodyBox->Box).Width / 2.0f)) - (static_cast<float>(this->ShadowWidth) / 2.0f)), ((((this->_body->BodyBox->Box).Y + (this->_body->BodyBox->Box).Height) - static_cast<float>(this->ShadowHeight)) + static_cast<float>(this->OffsetY))), ::Microsoft::Xna::Framework::Rectangle(1, 218, 8, 4), static_cast<float>(this->ShadowWidth), static_cast<float>(this->ShadowHeight), false, 1.0f, 0.0f, ((::Microsoft::Xna::Framework::Color::get_White() * this->Transparency) * mult));
    }
}

// ---- KeyChangeListenerComponent.cs
auto ::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent* {
    this->::ProjectZ::InGame::GameObjects::Base::Components::Component::__ctor();
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent::__ctor_KeyChangeTemplate(::System::Delegate<void()>* keyChangeFunction) -> ::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent* {
    this->::ProjectZ::InGame::GameObjects::Base::Components::Component::__ctor();
    (this->KeyChangeFunction = keyChangeFunction);
    return this;
}

// ---- PushableComponent.cs
auto ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent* {
    this->RepelMultiplier = 1.85f;
    this->InertiaTime = 0;
    this->CooldownTime = 250;
    this->IsActive = true;
    this->::ProjectZ::InGame::GameObjects::Base::Components::Component::__ctor();
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::__ctor_CBox_PushableTemplate(::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* rectangle, ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>* push) -> ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent* {
    this->RepelMultiplier = 1.85f;
    this->InertiaTime = 0;
    this->CooldownTime = 250;
    this->IsActive = true;
    this->::ProjectZ::InGame::GameObjects::Base::Components::Component::__ctor();
    (this->PushableBox = rectangle);
    (this->Push = push);
    return this;
}

// ---- SystemAnimation.cs
auto ::ProjectZ::InGame::GameObjects::Base::Systems::SystemAnimation::__ctor(::ProjectZ::InGame::Map::ObjectManager* objectManager) -> ::ProjectZ::InGame::GameObjects::Base::Systems::SystemAnimation* {
    this->_objectList = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->_objectListSet = ::System::gc_new<::System::Collections::Generic::HashSet<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    (this->_objectManager = objectManager);
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Base::Systems::SystemAnimation::Update(bool dialogOpen) -> void {
    this->_objectList->Clear();
    this->_objectListSet->Clear();
    if ((((::ProjectZ::InGame::Map::Camera::get_ClassicMode() && (!::ProjectZ::InGame::Map::Camera::LockCamera)) && (::ProjectZ::InGame::Things::GameSettings::ClassicBorder != 0)) && ((::ProjectZ::InGame::Things::GameSettings::ClassicBorder != 1) || (::ProjectZ::InGame::Things::GameSettings::ClassicAlpha >= 1.0f))))
    {
        this->Pool->GetComponentList(this->_objectList, (::ProjectZ::InGame::Map::ObjectManager::UpdateField).X, (::ProjectZ::InGame::Map::ObjectManager::UpdateField).Y, (::ProjectZ::InGame::Map::ObjectManager::UpdateField).Width, (::ProjectZ::InGame::Map::ObjectManager::UpdateField).Height, ::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Mask);
        ::ProjectZ::InGame::Map::ObjectManager::FilterObjectsInField(this->_objectList, ::ProjectZ::Base::RectangleF::op_Implicit(::ProjectZ::InGame::Map::ObjectManager::ActualField));
        this->_objectListSet->UnionWith(static_cast<::System::Collections::Generic::IEnumerable<::ProjectZ::InGame::GameObjects::Base::GameObject*>*>(this->_objectList));
    }
    else
    {
        this->Pool->GetComponentList(this->_objectList, ::ProjectZ::InGame::Map::ObjectManager::ViewportX, ::ProjectZ::InGame::Map::ObjectManager::ViewportY, ::ProjectZ::InGame::Map::ObjectManager::ViewportW, ::ProjectZ::InGame::Map::ObjectManager::ViewportH, ::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Mask);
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
            ::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent* animationComponent{};
            if ((((animationComponent = dynamic_cast<::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent*>((__t1 = gameObject->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index)))) != nullptr)))
            {
                if (((!dialogOpen) || animationComponent->UpdateWithOpenDialog))
                {
                    animationComponent->UpdateAnimation();
                }
            }
        }
    }
}

// ---- BossFinalBoss.cs
auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss* {
    this->_fireballOffset = ::System::Array<::Microsoft::Xna::Framework::Vector2>::Of({::Microsoft::Xna::Framework::Vector2(-15.0f, -8.0f), ::Microsoft::Xna::Framework::Vector2(0.0f, -24.0f), ::Microsoft::Xna::Framework::Vector2(15.0f, -8.0f), ::Microsoft::Xna::Framework::Vector2(0.0f, -4.0f)});
    this->_bodyParts = ::System::Array<::Microsoft::Xna::Framework::Vector2>::New(6);
    this->_giantZolLives = ::ProjectZ::InGame::GameObjects::EnemyLives::F_GiantZol;
    this->_agahnimLives = ::ProjectZ::InGame::GameObjects::EnemyLives::F_Agahnim;
    this->_ganonLives = ::ProjectZ::InGame::GameObjects::EnemyLives::F_Ganon;
    this->_moldormLives = ::ProjectZ::InGame::GameObjects::EnemyLives::F_Moldorm;
    this->_dethILives = ::ProjectZ::InGame::GameObjects::EnemyLives::F_DethI;
    this->_agahnimInit = true;
    this->_moldormTails = ::System::Array<::ProjectZ::InGame::GameObjects::Bosses::BossFinalBossMoldormTail*>::New(4);
    this->_moldormPositions = ::System::Array<::Microsoft::Xna::Framework::Vector2>::New(48);
    this->_moldormPositionsNew = ::System::Array<::Microsoft::Xna::Framework::Vector2>::New(48);
    this->_partDist = ::System::Array<float>::New(4);
    this->_moldormDirection = 1;
    this->_moveDist = 40;
    this->_moveSpeed = 0.25f;
    this->_dethIParts = ::System::Array<::ProjectZ::InGame::GameObjects::Bosses::BossFinalBossDethITail*>::New(8);
    this->_spriteDethIParts = ::System::Array<::System::String*>::Of({__S(778), __S(779), __S(779), __S(780)});
    this->_dethIPartDistance = ::System::Array<float>::Of({18.0f, 10.0f, 10.0f, 10.0f});
    this->_dethIPart0 = -1.5707964f;
    this->_dethIPart1 = -1.5707964f;
    this->_dethIPartSpeed0 = 0.002513274f;
    this->_dethIPartSpeed1 = 0.002513274f;
    this->_dethIStateDeathCounter = 2500;
    this->DealtPlayerDamage = false;
    this->light_source = true;
    this->light_red = 255;
    this->light_grn = 255;
    this->light_blu = 140;
    this->light_bright = 0.75f;
    this->light_size = 28;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(781));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::__ctor_Map_i_i_s(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* saveKey) -> ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss* {
    this->_fireballOffset = ::System::Array<::Microsoft::Xna::Framework::Vector2>::Of({::Microsoft::Xna::Framework::Vector2(-15.0f, -8.0f), ::Microsoft::Xna::Framework::Vector2(0.0f, -24.0f), ::Microsoft::Xna::Framework::Vector2(15.0f, -8.0f), ::Microsoft::Xna::Framework::Vector2(0.0f, -4.0f)});
    this->_bodyParts = ::System::Array<::Microsoft::Xna::Framework::Vector2>::New(6);
    this->_giantZolLives = ::ProjectZ::InGame::GameObjects::EnemyLives::F_GiantZol;
    this->_agahnimLives = ::ProjectZ::InGame::GameObjects::EnemyLives::F_Agahnim;
    this->_ganonLives = ::ProjectZ::InGame::GameObjects::EnemyLives::F_Ganon;
    this->_moldormLives = ::ProjectZ::InGame::GameObjects::EnemyLives::F_Moldorm;
    this->_dethILives = ::ProjectZ::InGame::GameObjects::EnemyLives::F_DethI;
    this->_agahnimInit = true;
    this->_moldormTails = ::System::Array<::ProjectZ::InGame::GameObjects::Bosses::BossFinalBossMoldormTail*>::New(4);
    this->_moldormPositions = ::System::Array<::Microsoft::Xna::Framework::Vector2>::New(48);
    this->_moldormPositionsNew = ::System::Array<::Microsoft::Xna::Framework::Vector2>::New(48);
    this->_partDist = ::System::Array<float>::New(4);
    this->_moldormDirection = 1;
    this->_moveDist = 40;
    this->_moveSpeed = 0.25f;
    this->_dethIParts = ::System::Array<::ProjectZ::InGame::GameObjects::Bosses::BossFinalBossDethITail*>::New(8);
    this->_spriteDethIParts = ::System::Array<::System::String*>::Of({__S(778), __S(779), __S(779), __S(780)});
    this->_dethIPartDistance = ::System::Array<float>::Of({18.0f, 10.0f, 10.0f, 10.0f});
    this->_dethIPart0 = -1.5707964f;
    this->_dethIPart1 = -1.5707964f;
    this->_dethIPartSpeed0 = 0.002513274f;
    this->_dethIPartSpeed1 = 0.002513274f;
    this->_dethIStateDeathCounter = 2500;
    this->DealtPlayerDamage = false;
    this->light_source = true;
    this->light_red = 255;
    this->light_grn = 255;
    this->light_blu = 140;
    this->light_bright = 0.75f;
    this->light_size = 28;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    ::System::String* modFile = ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::get_PathLAHDMods(), __S(782));
    ::ProjectZ::InGame::Things::ModFile::Parse(modFile, static_cast<::System::Object*>(this));
    this->set_IsVisible(true);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 8)), 0.0f));
    this->EntityPosition->AddPositionListener(::System::TypeOf<::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss>(), ([&]() { auto __t1 = this; return ::System::Delegate<void(::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition*)>::Method((intptr_t)113, __t1, [__t1](::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition* __a0) -> void { __t1->OnUpdatePosition(__a0); }); }()));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-16, -24, 32, 40));
    (this->_saveKey = saveKey);
    if (((!::System::String::IsNullOrEmpty(this->_saveKey)) && ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(this->_saveKey), __S(73))))
    {
        (this->IsDead = true);
        return this;
    }
    (this->_bodyStartPosition = this->EntityPosition->get_Position());
    (this->_bodyTargetPosition = (this->_bodyStartPosition - ::Microsoft::Xna::Framework::Vector2(0.0f, static_cast<float>(this->_moveDist))));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(783), false));
    this->_animator->Play_s(__S(784));
    (this->_animatorBody = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(783), false));
    this->_animatorBody->Play_s(__S(96));
    (this->_animatorWeapon = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(785), false));
    (this->_animatorEye = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(786), false));
    (this->_spriteBody = ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(787)));
    (this->_bodyPosition = this->EntityPosition->get_Position());
    (this->_hideBody = true);
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2::get_Zero());
    {
        int32_t i = 0;
        for (; (i < this->_dethIParts->get_Length()); (i++))
        {
            (this->_dethIParts->at(i) = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Bosses::BossFinalBossDethITail>())->__ctor(map, this, this->_spriteDethIParts->at((i % 4)), this->EntityPosition->get_Position()));
            map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_dethIParts->at(i)));
        }
    }
    (this->_roomRectangle = map->GetField_i_i(posX, posY));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -7, -7, 14, 14, 8); (__t2->MoveCollision = ([&]() { auto __t3 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)114, __t3, [__t3](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t3->OnCollision(__a0); }); }())); (__t2->AbsorbPercentage = 1.0f); (__t2->Gravity = -0.085f); (__t2->DragAir = 1.0f); (__t2->Drag = 0.8f); (__t2->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_i_i(posX, posY))); (__t2->CollisionTypes = ::ProjectZ::InGame::Things::Values_CollisionTypes::Normal); return __t2; }()));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateIdle = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t5 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)115, __t4, [__t4]() -> void { __t4->UpdateIdle(); }); }())); (__t5->Init = ([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)116, __t6, [__t6]() -> void { __t6->InitIdle(); }); }())); return __t5; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateMoveBody = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t8 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t7 = this; return ::System::Delegate<void()>::Method((intptr_t)117, __t7, [__t7]() -> void { __t7->UpdateMoveBody(); }); }())); (__t8->Init = ([&]() { auto __t9 = this; return ::System::Delegate<void()>::Method((intptr_t)118, __t9, [__t9]() -> void { __t9->InitMoveBody(); }); }())); return __t8; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateMoveHead = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t10 = this; return ::System::Delegate<void()>::Method((intptr_t)119, __t10, [__t10]() -> void { __t10->UpdateMoveHead(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateWobble = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t12 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t11 = this; return ::System::Delegate<void()>::Method((intptr_t)120, __t11, [__t11]() -> void { __t11->UpdateWobble(); }); }())); (__t12->Init = ([&]() { auto __t13 = this; return ::System::Delegate<void()>::Method((intptr_t)121, __t13, [__t13]() -> void { __t13->InitWobble(); }); }())); return __t12; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateDespawn = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t15 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t14 = this; return ::System::Delegate<void()>::Method((intptr_t)122, __t14, [__t14]() -> void { __t14->UpdateDespawn(); }); }())); (__t15->Init = ([&]() { auto __t16 = this; return ::System::Delegate<void()>::Method((intptr_t)123, __t16, [__t16]() -> void { __t16->InitStartDespawn(); }); }())); return __t15; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateGiantZolSpawn = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t18 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t17 = this; return ::System::Delegate<void()>::Method((intptr_t)124, __t17, [__t17]() -> void { __t17->UpdateGiantZolSpawn(); }); }())); (__t18->Init = ([&]() { auto __t19 = this; return ::System::Delegate<void()>::Method((intptr_t)125, __t19, [__t19]() -> void { __t19->InitGiantZolSpawn(); }); }())); return __t18; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateGiantZolJump = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t21 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t20 = this; return ::System::Delegate<void()>::Method((intptr_t)126, __t20, [__t20]() -> void { __t20->UpdateGiantZolJump(); }); }())); (__t21->Init = ([&]() { auto __t22 = this; return ::System::Delegate<void()>::Method((intptr_t)127, __t22, [__t22]() -> void { __t22->InitGiantZolJump(); }); }())); return __t21; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateGiantZolWait = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t23 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t23->Init = ([&]() { auto __t24 = this; return ::System::Delegate<void()>::Method((intptr_t)128, __t24, [__t24]() -> void { __t24->InitGiantZolWait(); }); }())); return __t23; }());
    stateGiantZolWait->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(800, static_cast<::System::Delegate<void(double)>*>(nullptr), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(788), false);
            return;
        }), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateGiantZolDespawn = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t26 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t25 = this; return ::System::Delegate<void()>::Method((intptr_t)129, __t25, [__t25]() -> void { __t25->UpdateGiantZolDespawn(); }); }())); (__t26->Init = ([&]() { auto __t27 = this; return ::System::Delegate<void()>::Method((intptr_t)130, __t27, [__t27]() -> void { __t27->InitGiantZolDespawn(); }); }())); return __t26; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateGiantZolHidden = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t28 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t28->Init = ([&]() { auto __t29 = this; return ::System::Delegate<void()>::Method((intptr_t)131, __t29, [__t29]() -> void { __t29->InitGiantZolHidden(); }); }())); return __t28; }());
    stateGiantZolHidden->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(2200, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t30 = this; return ::System::Delegate<void()>::Method((intptr_t)132, __t30, [__t30]() -> void { __t30->EndGiantZolHidden(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateGiantZolDamaged = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t31 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t31->Init = ([&]() { auto __t32 = this; return ::System::Delegate<void()>::Method((intptr_t)133, __t32, [__t32]() -> void { __t32->InitGiantZolDamaged(); }); }())); return __t31; }());
    stateGiantZolDamaged->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(2200, ([&]() { auto __t33 = this; return ::System::Delegate<void(double)>::Method((intptr_t)134, __t33, [__t33](double __a0) -> void { __t33->TickGiantZolDamaged(__a0); }); }()), ([&]() { auto __t34 = this; return ::System::Delegate<void()>::Method((intptr_t)135, __t34, [__t34]() -> void { __t34->EndGiantZolDamge(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateGiantZolHideExplode = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t35 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t35->Init = ([&]() { auto __t36 = this; return ::System::Delegate<void()>::Method((intptr_t)136, __t36, [__t36]() -> void { __t36->InitGiantZolHideExplode(); }); }())); return __t35; }());
    stateGiantZolHideExplode->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(2200, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t37 = this; return ::System::Delegate<void()>::Method((intptr_t)132, __t37, [__t37]() -> void { __t37->EndGiantZolHidden(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateGiantZolExplode = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t38 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t38->Init = ([&]() { auto __t39 = this; return ::System::Delegate<void()>::Method((intptr_t)137, __t39, [__t39]() -> void { __t39->InitGiantZolExplode(); }); }())); return __t38; }());
    stateGiantZolExplode->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(2800, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t40 = this; return ::System::Delegate<void()>::Method((intptr_t)138, __t40, [__t40]() -> void { __t40->GiantZolEnd(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateAgahnimPreAttack = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t41 = this; return ::System::Delegate<void()>::Method((intptr_t)139, __t41, [__t41]() -> void { __t41->UpdateManPreAttack(); }); }()));
    stateAgahnimPreAttack->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(1100, static_cast<::System::Delegate<void(double)>*>(nullptr), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(789), false);
            return;
        }), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateAgahnimAttack = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t43 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t42 = this; return ::System::Delegate<void()>::Method((intptr_t)140, __t42, [__t42]() -> void { __t42->UpdateManAttack(); }); }())); (__t43->Init = ([&]() { auto __t44 = this; return ::System::Delegate<void()>::Method((intptr_t)141, __t44, [__t44]() -> void { __t44->InitManAttack(); }); }())); return __t43; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateAgahnimPostAttack = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t46 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t45 = this; return ::System::Delegate<void()>::Method((intptr_t)142, __t45, [__t45]() -> void { __t45->UpdateManPostAttack(); }); }())); (__t46->Init = ([&]() { auto __t47 = this; return ::System::Delegate<void()>::Method((intptr_t)143, __t47, [__t47]() -> void { __t47->InitPostAttack(); }); }())); return __t46; }());
    stateAgahnimPostAttack->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(1300, static_cast<::System::Delegate<void(double)>*>(nullptr), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(790), false);
            return;
        }), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateAgahnimDespawn = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t49 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t48 = this; return ::System::Delegate<void()>::Method((intptr_t)144, __t48, [__t48]() -> void { __t48->UpdateManDespawn(); }); }())); (__t49->Init = ([&]() { auto __t50 = this; return ::System::Delegate<void()>::Method((intptr_t)145, __t50, [__t50]() -> void { __t50->InitManDespawn(); }); }())); return __t49; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateAgahnimMove = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t52 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t51 = this; return ::System::Delegate<void()>::Method((intptr_t)146, __t51, [__t51]() -> void { __t51->UpdateManMove(); }); }())); (__t52->Init = ([&]() { auto __t53 = this; return ::System::Delegate<void()>::Method((intptr_t)147, __t53, [__t53]() -> void { __t53->InitManMove(); }); }())); return __t52; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateAgahnimMoveWait = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateAgahnimMoveWait->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(650, static_cast<::System::Delegate<void(double)>*>(nullptr), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(791), false);
            return;
        }), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateAgahnimSpawn = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t55 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t54 = this; return ::System::Delegate<void()>::Method((intptr_t)148, __t54, [__t54]() -> void { __t54->UpdateManSpawn(); }); }())); (__t55->Init = ([&]() { auto __t56 = this; return ::System::Delegate<void()>::Method((intptr_t)149, __t56, [__t56]() -> void { __t56->InitManSpawn(); }); }())); return __t55; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateAgahnimRotate = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t57 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t57->Init = ([&]() { auto __t58 = this; return ::System::Delegate<void()>::Method((intptr_t)150, __t58, [__t58]() -> void { __t58->InitManRotate(); }); }())); return __t57; }());
    stateAgahnimRotate->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(2500, ([&]() { auto __t59 = this; return ::System::Delegate<void(double)>::Method((intptr_t)151, __t59, [__t59](double __a0) -> void { __t59->TickRotate(__a0); }); }()), ([&]() { auto __t60 = this; return ::System::Delegate<void()>::Method((intptr_t)152, __t60, [__t60]() -> void { __t60->EndRotate(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateExplode = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t61 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t61->Init = ([&]() { auto __t62 = this; return ::System::Delegate<void()>::Method((intptr_t)153, __t62, [__t62]() -> void { __t62->InitExplode(); }); }())); return __t61; }());
    stateExplode->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(950, static_cast<::System::Delegate<void(double)>*>(nullptr), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(792), false);
            return;
        }), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateExplodeDespawn = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t64 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t63 = this; return ::System::Delegate<void()>::Method((intptr_t)154, __t63, [__t63]() -> void { __t63->UpdateDepawn(); }); }())); (__t64->Init = ([&]() { auto __t65 = this; return ::System::Delegate<void()>::Method((intptr_t)155, __t65, [__t65]() -> void { __t65->InitDespawn(); }); }())); return __t64; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateMove = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t67 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t66 = this; return ::System::Delegate<void()>::Method((intptr_t)156, __t66, [__t66]() -> void { __t66->UpdateMove(); }); }())); (__t67->Init = ([&]() { auto __t68 = this; return ::System::Delegate<void()>::Method((intptr_t)157, __t68, [__t68]() -> void { __t68->InitMove(); }); }())); return __t67; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateMoveWait = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateMoveWait->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(650, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t69 = this; return ::System::Delegate<void()>::Method((intptr_t)158, __t69, [__t69]() -> void { __t69->EndMoveWait(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateMoldormSpawn = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t71 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t70 = this; return ::System::Delegate<void()>::Method((intptr_t)159, __t70, [__t70]() -> void { __t70->UpdateMoldormSpawn(); }); }())); (__t71->Init = ([&]() { auto __t72 = this; return ::System::Delegate<void()>::Method((intptr_t)160, __t72, [__t72]() -> void { __t72->InitMoldormSpawn(); }); }())); return __t71; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateMoldorm = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t74 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t73 = this; return ::System::Delegate<void()>::Method((intptr_t)161, __t73, [__t73]() -> void { __t73->UpdateMoldorm(); }); }())); (__t74->Init = ([&]() { auto __t75 = this; return ::System::Delegate<void()>::Method((intptr_t)162, __t75, [__t75]() -> void { __t75->InitMoldorm(); }); }())); return __t74; }());
    stateMoldorm->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((this->_moldormSpeedUp = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerSwitch>())->__ctor(3000))));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateMoldormDying = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t77 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t76 = this; return ::System::Delegate<void()>::Method((intptr_t)163, __t76, [__t76]() -> void { __t76->UpdateMoldormDying(); }); }())); (__t77->Init = ([&]() { auto __t78 = this; return ::System::Delegate<void()>::Method((intptr_t)164, __t78, [__t78]() -> void { __t78->InitMoldormDying(); }); }())); return __t77; }());
    stateMoldormDying->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(1250, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t79 = this; return ::System::Delegate<void()>::Method((intptr_t)165, __t79, [__t79]() -> void { __t79->MoldormExplode(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateMoldormDespawn = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t80 = this; return ::System::Delegate<void()>::Method((intptr_t)166, __t80, [__t80]() -> void { __t80->UpdateMoldormDespawn(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateGanonSpawn = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t82 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t81 = this; return ::System::Delegate<void()>::Method((intptr_t)167, __t81, [__t81]() -> void { __t81->UpdateGanonSpawn(); }); }())); (__t82->Init = ([&]() { auto __t83 = this; return ::System::Delegate<void()>::Method((intptr_t)168, __t83, [__t83]() -> void { __t83->InitGanonSpawn(); }); }())); return __t82; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateGanonPreSpawnWeapon = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t84 = this; return ::System::Delegate<void()>::Method((intptr_t)169, __t84, [__t84]() -> void { __t84->UpdateGanonPreSpawnWeapon(); }); }()));
    stateGanonPreSpawnWeapon->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(850, static_cast<::System::Delegate<void(double)>*>(nullptr), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(793), false);
            return;
        }), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateGanonSpawnWeapon = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t86 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t85 = this; return ::System::Delegate<void()>::Method((intptr_t)170, __t85, [__t85]() -> void { __t85->UpdateGanonSpawnWeapon(); }); }())); (__t86->Init = ([&]() { auto __t87 = this; return ::System::Delegate<void()>::Method((intptr_t)171, __t87, [__t87]() -> void { __t87->InitGanonSpawnWeapon(); }); }())); return __t86; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateGanon = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t89 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t88 = this; return ::System::Delegate<void()>::Method((intptr_t)172, __t88, [__t88]() -> void { __t88->UpdateGanon(); }); }())); (__t89->Init = ([&]() { auto __t90 = this; return ::System::Delegate<void()>::Method((intptr_t)173, __t90, [__t90]() -> void { __t90->InitGanon(); }); }())); return __t89; }());
    stateGanon->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(1000, static_cast<::System::Delegate<void(double)>*>(nullptr), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(794), false);
            return;
        }), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateGanonBats = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t92 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t91 = this; return ::System::Delegate<void()>::Method((intptr_t)174, __t91, [__t91]() -> void { __t91->UpdateGanonBats(); }); }())); (__t92->Init = ([&]() { auto __t93 = this; return ::System::Delegate<void()>::Method((intptr_t)175, __t93, [__t93]() -> void { __t93->InitGanonBats(); }); }())); return __t92; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateGanonThrow = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t95 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t94 = this; return ::System::Delegate<void()>::Method((intptr_t)176, __t94, [__t94]() -> void { __t94->UpdateGanonThrow(); }); }())); (__t95->Init = ([&]() { auto __t96 = this; return ::System::Delegate<void()>::Method((intptr_t)177, __t96, [__t96]() -> void { __t96->InitGanonThrow(); }); }())); return __t95; }());
    stateGanonThrow->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(800, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t97 = this; return ::System::Delegate<void()>::Method((intptr_t)178, __t97, [__t97]() -> void { __t97->ThrowWeapon(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateGanonPostThrow = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t98 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t98->Init = ([&]() { auto __t99 = this; return ::System::Delegate<void()>::Method((intptr_t)179, __t99, [__t99]() -> void { __t99->InitGanonPostThrow(); }); }())); return __t98; }());
    stateGanonPostThrow->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(1100, static_cast<::System::Delegate<void(double)>*>(nullptr), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(795), false);
            return;
        }), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateGanonMove = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t101 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t100 = this; return ::System::Delegate<void()>::Method((intptr_t)180, __t100, [__t100]() -> void { __t100->UpdateGanonMove(); }); }())); (__t101->Init = ([&]() { auto __t102 = this; return ::System::Delegate<void()>::Method((intptr_t)181, __t102, [__t102]() -> void { __t102->InitGanonMove(); }); }())); return __t101; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateGanonCatchWeapon = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t104 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t103 = this; return ::System::Delegate<void()>::Method((intptr_t)182, __t103, [__t103]() -> void { __t103->UpdateGanonCatchWeapon(); }); }())); (__t104->Init = ([&]() { auto __t105 = this; return ::System::Delegate<void()>::Method((intptr_t)183, __t105, [__t105]() -> void { __t105->InitGanonCatchWeapon(); }); }())); return __t104; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateGanonWait = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t106 = this; return ::System::Delegate<void()>::Method((intptr_t)184, __t106, [__t106]() -> void { __t106->UpdateGanonWait(); }); }()));
    stateGanonWait->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(1000, static_cast<::System::Delegate<void(double)>*>(nullptr), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(794), false);
            return;
        }), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateGanonDeath = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t107 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t107->Init = ([&]() { auto __t108 = this; return ::System::Delegate<void()>::Method((intptr_t)185, __t108, [__t108]() -> void { __t108->InitGanonDeath(); }); }())); return __t107; }());
    stateGanonDeath->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(2200, ([&]() { auto __t109 = this; return ::System::Delegate<void(double)>::Method((intptr_t)186, __t109, [__t109](double __a0) -> void { __t109->TickGanonDamage(__a0); }); }()), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(796), false);
            return;
        }), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateGanonExplode = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t110 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t110->Init = ([&]() { auto __t111 = this; return ::System::Delegate<void()>::Method((intptr_t)187, __t111, [__t111]() -> void { __t111->InitGanonExplode(); }); }())); return __t110; }());
    stateGanonExplode->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(2200, static_cast<::System::Delegate<void(double)>*>(nullptr), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(797), false);
            return;
        }), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateLanmola = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t113 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t112 = this; return ::System::Delegate<void()>::Method((intptr_t)188, __t112, [__t112]() -> void { __t112->UpdateLanmola(); }); }())); (__t113->Init = ([&]() { auto __t114 = this; return ::System::Delegate<void()>::Method((intptr_t)189, __t114, [__t114]() -> void { __t114->InitLanmola(); }); }())); return __t113; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateLanmolaExplode = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t115 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t115->Init = ([&]() { auto __t116 = this; return ::System::Delegate<void()>::Method((intptr_t)190, __t116, [__t116]() -> void { __t116->InitLanmolaExplose(); }); }())); return __t115; }());
    stateLanmolaExplode->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(2200, static_cast<::System::Delegate<void(double)>*>(nullptr), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(798), false);
            return;
        }), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateLanmolaMove = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t118 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t117 = this; return ::System::Delegate<void()>::Method((intptr_t)191, __t117, [__t117]() -> void { __t117->UpdateLanmolaMove(); }); }())); (__t118->Init = ([&]() { auto __t119 = this; return ::System::Delegate<void()>::Method((intptr_t)192, __t119, [__t119]() -> void { __t119->InitLanmolaMove(); }); }())); return __t118; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateLanmolaHidden = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t120 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t120->Init = ([&]() { auto __t121 = this; return ::System::Delegate<void()>::Method((intptr_t)193, __t121, [__t121]() -> void { __t121->InitLanmolaHidden(); }); }())); return __t120; }());
    stateLanmolaHidden->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(1000, static_cast<::System::Delegate<void(double)>*>(nullptr), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(799), false);
            return;
        }), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateLanmolaDespawn = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t123 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t122 = this; return ::System::Delegate<void()>::Method((intptr_t)194, __t122, [__t122]() -> void { __t122->UpdateLanmolaDespawn(); }); }())); (__t123->Init = ([&]() { auto __t124 = this; return ::System::Delegate<void()>::Method((intptr_t)195, __t124, [__t124]() -> void { __t124->InitLanmolaDespawn(); }); }())); return __t123; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateDethISpawn = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t126 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t125 = this; return ::System::Delegate<void()>::Method((intptr_t)196, __t125, [__t125]() -> void { __t125->UpdateFianalSpawn(); }); }())); (__t126->Init = ([&]() { auto __t127 = this; return ::System::Delegate<void()>::Method((intptr_t)197, __t127, [__t127]() -> void { __t127->InitFinalSpawn(); }); }())); return __t126; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateDethI = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t129 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t128 = this; return ::System::Delegate<void()>::Method((intptr_t)198, __t128, [__t128]() -> void { __t128->UpdateFinal(); }); }())); (__t129->Init = ([&]() { auto __t130 = this; return ::System::Delegate<void()>::Method((intptr_t)199, __t130, [__t130]() -> void { __t130->InitFinal(); }); }())); return __t129; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateDethIBlink = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t131 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t131->Init = ([&]() { auto __t132 = this; return ::System::Delegate<void()>::Method((intptr_t)200, __t132, [__t132]() -> void { __t132->InitFinalBlink(); }); }())); return __t131; }());
    stateDethIBlink->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(this->_dethIStateDeathCounter, ([&]() { auto __t133 = this; return ::System::Delegate<void(double)>::Method((intptr_t)201, __t133, [__t133](double __a0) -> void { __t133->TickFinalDespawn(__a0); }); }()), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(800), false);
            return;
        }), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateDethIDeath = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t135 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t134 = this; return ::System::Delegate<void()>::Method((intptr_t)202, __t134, [__t134]() -> void { __t134->UpdateFinalDeath(); }); }())); (__t135->Init = ([&]() { auto __t136 = this; return ::System::Delegate<void()>::Method((intptr_t)203, __t136, [__t136]() -> void { __t136->InitFinalDeath(); }); }())); return __t135; }());
    this->_aiComponent->States->Add(__S(96), stateIdle);
    this->_aiComponent->States->Add(__S(801), stateMoveBody);
    this->_aiComponent->States->Add(__S(802), stateMoveHead);
    this->_aiComponent->States->Add(__S(803), stateWobble);
    this->_aiComponent->States->Add(__S(758), stateDespawn);
    this->_aiComponent->States->Add(__S(804), stateGiantZolSpawn);
    this->_aiComponent->States->Add(__S(788), stateGiantZolJump);
    this->_aiComponent->States->Add(__S(805), stateGiantZolWait);
    this->_aiComponent->States->Add(__S(806), stateGiantZolDespawn);
    this->_aiComponent->States->Add(__S(807), stateGiantZolHidden);
    this->_aiComponent->States->Add(__S(808), stateGiantZolDamaged);
    this->_aiComponent->States->Add(__S(809), stateGiantZolHideExplode);
    this->_aiComponent->States->Add(__S(810), stateGiantZolExplode);
    this->_aiComponent->States->Add(__S(811), stateAgahnimPreAttack);
    this->_aiComponent->States->Add(__S(789), stateAgahnimAttack);
    this->_aiComponent->States->Add(__S(812), stateAgahnimPostAttack);
    this->_aiComponent->States->Add(__S(790), stateAgahnimDespawn);
    this->_aiComponent->States->Add(__S(813), stateAgahnimMove);
    this->_aiComponent->States->Add(__S(814), stateAgahnimMoveWait);
    this->_aiComponent->States->Add(__S(791), stateAgahnimSpawn);
    this->_aiComponent->States->Add(__S(815), stateAgahnimRotate);
    this->_aiComponent->States->Add(__S(816), stateMoldormSpawn);
    this->_aiComponent->States->Add(__S(817), stateMoldorm);
    this->_aiComponent->States->Add(__S(818), stateMoldormDying);
    this->_aiComponent->States->Add(__S(819), stateMoldormDespawn);
    this->_aiComponent->States->Add(__S(820), stateGanonSpawn);
    this->_aiComponent->States->Add(__S(821), stateGanonPreSpawnWeapon);
    this->_aiComponent->States->Add(__S(793), stateGanonSpawnWeapon);
    this->_aiComponent->States->Add(__S(822), stateGanon);
    this->_aiComponent->States->Add(__S(794), stateGanonBats);
    this->_aiComponent->States->Add(__S(823), stateGanonThrow);
    this->_aiComponent->States->Add(__S(824), stateGanonPostThrow);
    this->_aiComponent->States->Add(__S(795), stateGanonMove);
    this->_aiComponent->States->Add(__S(825), stateGanonCatchWeapon);
    this->_aiComponent->States->Add(__S(826), stateGanonWait);
    this->_aiComponent->States->Add(__S(827), stateGanonDeath);
    this->_aiComponent->States->Add(__S(796), stateGanonExplode);
    this->_aiComponent->States->Add(__S(797), stateLanmola);
    this->_aiComponent->States->Add(__S(828), stateLanmolaExplode);
    this->_aiComponent->States->Add(__S(798), stateLanmolaMove);
    this->_aiComponent->States->Add(__S(829), stateLanmolaHidden);
    this->_aiComponent->States->Add(__S(799), stateLanmolaDespawn);
    this->_aiComponent->States->Add(__S(830), stateDethISpawn);
    this->_aiComponent->States->Add(__S(212), stateDethI);
    this->_aiComponent->States->Add(__S(831), stateDethIBlink);
    this->_aiComponent->States->Add(__S(800), stateDethIDeath);
    this->_aiComponent->States->Add(__S(832), stateExplode);
    this->_aiComponent->States->Add(__S(792), stateExplodeDespawn);
    this->_aiComponent->States->Add(__S(833), stateMove);
    this->_aiComponent->States->Add(__S(834), stateMoveWait);
    (this->_aiDamageState = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, this->_aiComponent, this->_sprite, 8, 0, false, true, 396));
    (this->_aiDamageState->OnDeath = ([&]() { auto __t137 = this; return ::System::Delegate<void(bool)>::Method((intptr_t)204, __t137, [__t137](bool __a0) -> void { __t137->OnZeroLives(__a0); }); }()));
    (this->_aiDamageState->BossHitSound = true);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageCollider = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -6.0f, -6.0f, 0.0f, 12.0f, 12.0f, 8.0f, false);
    (this->_hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -7.0f, -7.0f, 0.0f, 14.0f, 14.0f, 8.0f, false));
    (this->_hittableBoxMan = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -6.0f, -12.0f, 0.0f, 12.0f, 18.0f, 8.0f, false));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(this->_body->BodyBox, ([&]() { auto __t138 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)205, __t138, [__t138](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t138->OnPush(__a0, __a1); }); }()))));
    ([&]() { auto __t139 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t140 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hittableComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(this->_hittableBox, ([&]() { auto __t141 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)206, __t141, [__t141](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t141->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())))); this->AddComponent(__t139, __t140); }());
    ([&]() { auto __t142 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t143 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent* { auto __t144 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageCollider, ::ProjectZ::InGame::Things::HitType::Enemy, 2); (__t144->IsActive = false); (__t144->OnDamagedPlayer = ([&]() { auto __t145 = this; return ::System::Delegate<void()>::Method((intptr_t)207, __t145, [__t145]() -> void { __t145->OnDamagedPlayer(); }); }())); return __t144; }()))); this->AddComponent(__t142, __t143); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t146 = this; return ::System::Delegate<void()>::Method((intptr_t)208, __t146, [__t146]() -> void { __t146->Update(); }); }()))));
    ([&]() { auto __t147 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index; auto __t148 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_drawComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent>())->__ctor_DrawTemplate_i_CPosition(([&]() { auto __t149 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)209, __t149, [__t149](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t149->Draw(__a0); }); }()), ::ProjectZ::InGame::Things::Values::LayerPlayer, this->EntityPosition))); this->AddComponent(__t147, __t148); }());
    ([&]() { auto __t150 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index; auto __t151 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_bodyShadow = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent* { auto __t152 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent>())->__ctor(this->_body, this->_sprite); (__t152->ShadowWidth = 14); (__t152->ShadowHeight = 5); return __t152; }()))); this->AddComponent(__t150, __t151); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::LightDrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::LightDrawComponent>())->__ctor_DrawTemplate(([&]() { auto __t153 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)210, __t153, [__t153](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t153->DrawLight(__a0); }); }()))));
    this->_aiComponent->ChangeState(__S(96), false);
    {
        int32_t i = 0;
        for (; (i < this->_bodyParts->get_Length()); (i++))
        {
            (this->_bodyParts->at(i) = ::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), this->EntityPosition->get_Y()));
        }
    }
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::OnDamagedPlayer() -> void {
    (this->DealtPlayerDamage = true);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::InitIdle() -> void {
    ::ProjectZ::Game1::GameManager->StartDialogPath(__S(835));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::UpdateIdle() -> void {
    if (((!::ProjectZ::Game1::GameManager->DialogIsRunning()) && (!::ProjectZ::Game1::GameManager->InGameOverlay->TextboxOverlay->IsOpen)))
    {
        this->_aiComponent->ChangeState(__S(801), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::InitMoveBody() -> void {
    (this->_hideBody = false);
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(836), true, 1.0f, 0.0f, false, 0.0f);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::UpdateBodyPartPosition(float state) -> void {
    ::Microsoft::Xna::Framework::Vector2 direction = (this->_bodyPosition - this->EntityPosition->get_Position());
    float stateRad = (1.5707964f - ((state * 3.1415927f) / 2.0f));
    float max_ = ::System::MathF::Sin(stateRad);
    float min_ = ::System::MathF::Sin((stateRad - 1.5707964f));
    {
        int32_t i = 0;
        for (; (i < this->_bodyParts->get_Length()); (i++))
        {
            float percentage = (stateRad - (((static_cast<float>((i + 1)) / static_cast<float>((this->_bodyParts->get_Length() + 1))) * 3.1415927f) / 2.0f));
            float sinState = ((::System::MathF::Sin(percentage) - min_) / (max_ - min_));
            (this->_bodyParts->at(i) = (this->EntityPosition->get_Position() + (direction * (1.0f - sinState))));
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::UpdateMoveBody() -> void {
    (this->_moveSpeed = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::MoveToTarget_f_f_f(this->_moveSpeed, 1.75f, (0.05f * ::ProjectZ::Game1::TimeMultiplier)));
    (this->_bodyPosition = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::MoveToTarget_Vector2_Vector2_f(this->_bodyPosition, this->_bodyTargetPosition, (this->_moveSpeed * ::ProjectZ::Game1::TimeMultiplier)));
    float bodyState = ::System::Math::Clamp((0.5f - (((this->_bodyPosition).Y - (this->_bodyTargetPosition).Y) / (static_cast<float>(this->_moveDist) * 0.5f))), 0.0f, 0.5f);
    this->UpdateBodyPartPosition(bodyState);
    if ((this->_bodyPosition == this->_bodyTargetPosition))
    {
        (this->_moveSpeed = 0.25f);
        this->_animatorBody->Play_s(__S(752));
        this->_aiComponent->ChangeState(__S(802), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::UpdateMoveHead() -> void {
    (this->_moveSpeed = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::MoveToTarget_f_f_f(this->_moveSpeed, 1.75f, (0.05f * ::ProjectZ::Game1::TimeMultiplier)));
    ::Microsoft::Xna::Framework::Vector2 newPosition = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::MoveToTarget_Vector2_Vector2_f(this->EntityPosition->get_Position(), this->_bodyTargetPosition, (this->_moveSpeed * ::ProjectZ::Game1::TimeMultiplier));
    this->EntityPosition->set_X((newPosition).X);
    this->EntityPosition->set_Y((newPosition).Y);
    float bodyState = ::System::Math::Clamp((2.5f - ((this->EntityPosition->get_Y() - (this->_bodyTargetPosition).Y) / (static_cast<float>(this->_moveDist) * 0.5f))), 0.5f, 1.0f);
    this->UpdateBodyPartPosition(bodyState);
    if ((this->EntityPosition->get_Position() == this->_bodyTargetPosition))
    {
        this->_aiComponent->ChangeState(__S(803), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::InitWobble() -> void {
    this->_animatorBody->Play_s(__S(803));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::UpdateWobble() -> void {
    if ((!this->_animatorBody->IsPlaying))
    {
        this->_aiComponent->ChangeState(__S(758), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::InitStartDespawn() -> void {
    (this->_hideBody = true);
    this->_animator->Play_s(__S(758));
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(837), true, 1.0f, 0.0f, false, 0.0f);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::UpdateDespawn() -> void {
    if ((!this->_animator->IsPlaying))
    {
        this->_aiComponent->ChangeState(__S(804), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::InitGiantZolSpawn() -> void {
    (this->_giantZolForm = true);
    (this->_hideHead = false);
    (this->_pushRepel = true);
    (this->_bodyShadow->IsActive = true);
    (this->_damageField->IsActive = true);
    (this->_hittableComponent->HittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -8.0f, -8.0f, 0.0f, 16.0f, 16.0f, 8.0f, true));
    (this->_hittableComponent->IsActive = true);
    (this->_drawComponent->Layer = ::ProjectZ::InGame::Things::Values::LayerPlayer);
    this->_animator->Play_s(__S(838));
    if ((static_cast<::System::Object*>(this->_spriteShadow) == static_cast<::System::Object*>(nullptr)))
    {
        (this->_spriteShadow = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow>())->__ctor_Map_GameObject_f_f_i_s(this->Map, static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), -8.0f, -7.0f, ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(839)));
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::UpdateGiantZolSpawn() -> void {
    if ((!this->_animator->IsPlaying))
    {
        this->_aiComponent->ChangeState(__S(788), false);
    }
    (this->_shadowTimer += ::ProjectZ::Game1::DeltaTime);
    if ((this->_shadowTimer > 400.0f))
    {
        this->set_IsVisible(true);
        (this->_shadowTimer = 0.0f);
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::InitGiantZolJump() -> void {
    this->_animator->Play_s(__S(840));
    ::Microsoft::Xna::Framework::Vector2 playerDirection = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - this->EntityPosition->get_Position());
    if ((playerDirection != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
    {
        (playerDirection).Normalize();
    }
    (this->_body->IsGrounded = false);
    ((this->_body->Velocity).X = ((playerDirection).X * 0.5f));
    ((this->_body->Velocity).Y = ((playerDirection).Y * 0.5f));
    ((this->_body->Velocity).Z = 1.75f);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::UpdateGiantZolJump() -> void {
    if (this->_body->IsGrounded)
    {
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(841), true, 1.0f, 0.0f, false, 0.0f);
        if ((::ProjectZ::Game1::RandomNumber->Next(0, 3) == 0))
        {
            this->_aiComponent->ChangeState(__S(806), false);
        }
        else
        {
            this->_aiComponent->ChangeState(__S(805), false);
        }
    }
    else
    {
        if (((this->_body->Velocity).Y < -0.5f))
        {
            this->_animator->Play_s(__S(842));
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::InitGiantZolWait() -> void {
    this->_animator->Play_s(__S(843));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::InitGiantZolDespawn() -> void {
    (this->_bodyShadow->IsActive = false);
    (this->_damageField->IsActive = false);
    (this->_hittableComponent->IsActive = false);
    (this->_pushRepel = false);
    this->_animator->Play_s(__S(844));
    this->EntityPosition->Offset(::Microsoft::Xna::Framework::Vector2(0.0f, -2.0f));
    this->set_IsVisible(false);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::UpdateGiantZolDespawn() -> void {
    if ((!this->_animator->IsPlaying))
    {
        this->_aiComponent->ChangeState(__S(807), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::InitGiantZolHidden() -> void {
    (this->_hideHead = true);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::EndGiantZolHidden() -> void {
    this->EntityPosition->Set_Vector2(this->RandomRoomPosition());
    this->_aiComponent->ChangeState(__S(804), false);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::InitGiantZolDamaged() -> void {
    this->_animator->Play_s(__S(845));
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(846), true, 1.0f, 0.0f, false, 0.0f);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::TickGiantZolDamaged(double counter) -> void {
    double time_ = (2200.0 - counter);
    if (((time_ < 396.0) && (::System::fmod_(time_, 132.0) < 66.0)))
    {
        (this->_sprite->SpriteShader = ::ProjectZ::InGame::Graphics::Resources::DamageSpriteShader0);
    }
    else
    {
        (this->_sprite->SpriteShader = static_cast<::ProjectZ::InGame::Graphics::SpriteShader*>(nullptr));
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::EndGiantZolDamge() -> void {
    (this->_giantZolForm = false);
    if ((this->_giantZolLives <= 0))
    {
        this->_aiComponent->ChangeState(__S(810), false);
        this->_spriteShadow->Destroy();
    }
    else
    {
        this->_aiComponent->ChangeState(__S(806), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::InitGiantZolHideExplode() -> void {
    this->set_IsVisible(false);
    (this->_pushRepel = false);
    (this->_hideHead = true);
    (this->_bodyShadow->IsActive = false);
    (this->_damageField->IsActive = false);
    (this->_hittableComponent->IsActive = false);
    this->InitGiantZolExplode();
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::InitGiantZolExplode() -> void {
    this->EntityPosition->Offset(::Microsoft::Xna::Framework::Vector2(0.0f, -2.0f));
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(847), true, 1.0f, 0.0f, false, 0.0f);
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    this->ExplodeAnimation();
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::GiantZolEnd() -> void {
    this->_aiComponent->ChangeState(__S(813), false);
    (this->_agahnimTargetPosition = ::Microsoft::Xna::Framework::Vector2(static_cast<float>(((this->_roomRectangle).get_Center()).X), static_cast<float>(((this->_roomRectangle).Y + 43))));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::InitManSpawn() -> void {
    this->_animator->Play_s(__S(848));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::UpdateManSpawn() -> void {
    if (this->_animator->IsPlaying)
    {
        return;
    }
    (this->_pushRepel = true);
    (this->_damageField->IsActive = true);
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(849), true, 1.0f, 0.0f, false, 0.0f);
    this->_aiComponent->ChangeState(__S(811), false);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::UpdateManPreAttack() -> void {
    ::Microsoft::Xna::Framework::Vector2 playerDirection = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - this->EntityPosition->get_Position());
    (this->_direction = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::GetDirection(playerDirection, 3.926991f));
    if (this->_agahnimInit)
    {
        this->_animator->Play_s(::System::String::Concat(__S(850), ::System::ToStr(this->_direction)));
        this->_animator->Pause();
    }
    else
    {
        this->_animator->Play_s(::System::String::Concat(__S(851), ::System::ToStr(this->_direction)));
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::InitManAttack() -> void {
    (this->_agahnimInit = false);
    this->_animator->Play_s(::System::String::Concat(__S(850), ::System::ToStr(this->_direction)));
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(852), true, 1.0f, 0.0f, false, 0.0f);
    (this->_objFireball = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Bosses::BossFinalBossFireball>())->__ctor(this, (this->EntityPosition->get_Position() + this->_fireballOffset->at(this->_direction))));
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_objFireball));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::UpdateManAttack() -> void {
    ::Microsoft::Xna::Framework::Vector2 playerDirection = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - this->EntityPosition->get_Position());
    int32_t newDirection = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::GetDirection(playerDirection, 3.926991f);
    if ((newDirection != this->_direction))
    {
        (this->_direction = newDirection);
        this->_animator->Play_s(::System::String::Concat(__S(850), ::System::ToStr(this->_direction)));
        this->_objFireball->EntityPosition->Set_Vector2((this->EntityPosition->get_Position() + this->_fireballOffset->at(this->_direction)));
    }
    if (this->_objFireball->get_IsReady())
    {
        this->_aiComponent->ChangeState(__S(812), false);
        this->_objFireball->Fire();
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::InitPostAttack() -> void {
    this->_animator->Play_s(::System::String::Concat(__S(851), ::System::ToStr(this->_direction)));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::UpdateManPostAttack() -> void {
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::InitManDespawn() -> void {
    (this->_pushRepel = false);
    (this->_damageField->IsActive = false);
    this->_animator->Play_s(__S(853));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::UpdateManDespawn() -> void {
    if ((!this->_animator->IsPlaying))
    {
        this->_aiComponent->ChangeState(__S(813), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::InitManMove() -> void {
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(836), true, 1.0f, 0.0f, false, 0.0f);
    (this->_body->CollisionTypes = ::ProjectZ::InGame::Things::Values_CollisionTypes::None);
    (this->_agahnimTargetPosition = this->RandomRoomPositionSide());
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::UpdateManMove() -> void {
    ::Microsoft::Xna::Framework::Vector2 direction = (this->_agahnimTargetPosition - this->EntityPosition->get_Position());
    if (((direction).Length() < 2.0f))
    {
        (this->_body->CollisionTypes = ::ProjectZ::InGame::Things::Values_CollisionTypes::Normal);
        this->_aiComponent->ChangeState(__S(814), false);
    }
    else
    {
        (direction).Normalize();
        ::Microsoft::Xna::Framework::Vector2 targetVelocity = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::MoveToTarget_Vector2_Vector2_f(::Microsoft::Xna::Framework::Vector2((this->_body->Velocity).X, (this->_body->Velocity).Y), direction, (0.15f * ::ProjectZ::Game1::TimeMultiplier));
        ((this->_body->Velocity).X = (targetVelocity).X);
        ((this->_body->Velocity).Y = (targetVelocity).Y);
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::InitManRotate() -> void {
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(854), true, 1.0f, 0.0f, false, 0.0f);
    this->_animator->Play_s(__S(855));
    this->_animator->SetFrame(((this->_direction + 3) % 4));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::TickRotate(double time_) -> void {
    float rotateSpeed = ::System::Math::Clamp(((2500.0f - static_cast<float>(time_)) / 1625.0f), 0.0f, 1.0f);
    (this->_animator->SpeedMultiplier = ((rotateSpeed * 3.0f) + 1.0f));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::EndRotate() -> void {
    (this->_pushRepel = false);
    this->EntityPosition->Set_Vector2(::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() - 4.0f)));
    (this->_animator->SpeedMultiplier = 1.0f);
    this->_aiComponent->ChangeState(__S(832), false);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::InitMoldormSpawn() -> void {
    this->_animator->Play_s(__S(856));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::UpdateMoldormSpawn() -> void {
    if ((!this->_animator->IsPlaying))
    {
        this->_aiComponent->ChangeState(__S(817), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::InitMoldorm() -> void {
    (this->_pushRepel = true);
    (this->_body->CollisionTypes = ::ProjectZ::InGame::Things::Values_CollisionTypes::Normal);
    (this->_drawMoldormTail = true);
    (this->_damageField->IsActive = true);
    {
        int32_t i = 0;
        for (; (i < this->_moldormPositions->get_Length()); (i++))
        {
            (this->_moldormPositions->at(i) = this->EntityPosition->get_Position());
        }
    }
    {
        int32_t i = 0;
        for (; (i < this->_moldormTails->get_Length()); (i++))
        {
            ::System::String* animationId = static_cast<::System::String*>(nullptr);
            if ((i == (this->_moldormTails->get_Length() - 1)))
            {
                (animationId = __S(857));
            }
            else
            {
                if ((i == (this->_moldormTails->get_Length() - 2)))
                {
                    (animationId = __S(858));
                }
                else
                {
                    (animationId = __S(859));
                }
            }
            (this->_moldormTails->at(i) = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Bosses::BossFinalBossMoldormTail>())->__ctor(this->Map, this, animationId, (i == (this->_moldormTails->get_Length() - 1))));
            this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_moldormTails->at(i)));
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::UpdateMoldormTail_0() -> void {
    (this->_moldormTails->at(3)->Sprite->SpriteShader = ((::System::fmod_(::ProjectZ::Game1::TotalGameTime, 132.0) < 66.0) ? ::ProjectZ::InGame::Graphics::Resources::DamageSpriteShader0 : static_cast<::ProjectZ::InGame::Graphics::SpriteShader*>(nullptr)));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::UpdateMoldorm() -> void {
    this->UpdateMoldormTail_0();
    (this->_moldormChangeCounter -= ::ProjectZ::Game1::DeltaTime);
    if ((this->_moldormChangeCounter < 0.0f))
    {
        (this->_moldormChangeCounter += static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(500, 2000)));
        (this->_moldormDirection = (-this->_moldormDirection));
    }
    (this->_moldormRadiant += ((::ProjectZ::Game1::TimeMultiplier * 0.065f) * static_cast<float>(this->_moldormDirection)));
    (this->_moldormSpeed = (this->_moldormSpeedUp->State ? 1.0f : 1.75f));
    if (this->_moldormHit)
    {
        (this->_moldormSpeed = 0.0f);
        this->UpdateMoldormTail_CPosition(this->EntityPosition);
    }
    else
    {
        (this->_moldormSoundCounter -= (::ProjectZ::Game1::DeltaTime * this->_moldormSpeed));
        if ((this->_moldormSoundCounter < 0.0f))
        {
            (this->_moldormSoundCounter += 250.0f);
            ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(860), true, 1.0f, 0.0f, false, 0.0f);
        }
    }
    (this->_body->VelocityTarget = (::Microsoft::Xna::Framework::Vector2(::System::MathF::Sin(this->_moldormRadiant), ::System::MathF::Cos(this->_moldormRadiant)) * this->_moldormSpeed));
    (this->_directionChangeMultiplier = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::MoveToTarget_f_f_f(this->_directionChangeMultiplier, 1.0f, (0.1f * ::ProjectZ::Game1::TimeMultiplier)));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::InitMoldormDying() -> void {
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::UpdateMoldormDying() -> void {
    this->UpdateMoldormTail_0();
    (this->_moldormRadiant += ((::ProjectZ::Game1::TimeMultiplier * 0.065f) * static_cast<float>(this->_moldormDirection)));
    this->UpdateMoldormTail_CPosition(this->EntityPosition);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::MoldormExplode() -> void {
    this->_aiComponent->ChangeState(__S(819), false);
    this->_animator->Play_s(__S(844));
    (this->_drawMoldormTail = false);
    {
        int32_t i = 0;
        for (; (i < this->_moldormTails->get_Length()); (i++))
        {
            if ((static_cast<::System::Object*>(this->_moldormTails->at(i)) != static_cast<::System::Object*>(nullptr)))
            {
                this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_moldormTails->at(i)));
                (this->_moldormTails->at(i) = static_cast<::ProjectZ::InGame::GameObjects::Bosses::BossFinalBossMoldormTail*>(nullptr));
            }
        }
    }
    (this->_pushRepel = false);
    (this->_damageField->IsActive = false);
    (this->_bodyShadow->IsActive = false);
    (this->_drawComponent->Layer = ::ProjectZ::InGame::Things::Values::LayerBottom);
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(861), true, 1.0f, 0.0f, false, 0.0f);
    this->ExplosionParticle();
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::UpdateMoldormDespawn() -> void {
    if ((!this->_animator->IsPlaying))
    {
        this->_aiComponent->ChangeState(__S(833), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::OnUpdatePosition(::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition* position) -> void {
    if (::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(817)))
    {
        this->UpdateMoldormTail_CPosition(position);
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::UpdateMoldormTail_CPosition(::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition* position) -> void {
    while ((this->_moldormRadiant < 6.2831855f))
    {
        (this->_moldormRadiant += 6.2831855f);
    }
    (this->_moldormRadiant = ((float)::System::fmod_(this->_moldormRadiant, 6.2831855f)));
    int32_t radiantIndex = (static_cast<int32_t>((((this->_moldormRadiant + 0.3926991f) / 6.2831855f) * 8.0f)) % 8);
    this->_animator->Play_s(::System::String::Concat(__S(862), ::System::ToStr(((8 - radiantIndex) % 8))));
    (this->_moldormPositions->at(0) = position->get_Position());
    if ((!this->_aiDamageState->IsInDamageState()))
    {
        if (this->_moldormHit)
        {
            (this->_moldormHit = false);
            this->_moldormSpeedUp->Reset();
        }
        (this->_partDist = ::System::Array<float>::Of({12.0f, 12.0f, 12.0f, 10.0f}));
    }
    else
    {
        {
            int32_t i = 0;
            for (; (i < this->_partDist->get_Length()); (i++))
            {
                if ((this->_partDist->at(i) > 0.0f))
                {
                    (this->_partDist->at(i) -= (::ProjectZ::Game1::TimeMultiplier * 1.75f));
                    if ((this->_partDist->at(i) < 0.0f))
                    {
                        (this->_partDist->at(i) = 0.0f);
                    }
                    break;
                }
            }
        }
    }
    float partPos = 0.0f;
    int32_t partIndex = 0;
    float targetDist = (this->_partDist->at(0) / 8.0f);
    {
        int32_t i = 1;
        for (; (i < this->_moldormPositions->get_Length()); (i++))
        {
            while (((partIndex + 1) < this->_moldormPositions->get_Length()))
            {
                float dist = ((this->_moldormPositions->at((partIndex + 1)) - this->_moldormPositions->at(partIndex))).Length();
                if (((dist - partPos) >= targetDist))
                {
                    float percentage = ((dist > 0.0f) ? (((dist - partPos) - targetDist) / dist) : 1.0f);
                    ::Microsoft::Xna::Framework::Vector2 newPosition = ::Microsoft::Xna::Framework::Vector2::Lerp(this->_moldormPositions->at((partIndex + 1)), this->_moldormPositions->at(partIndex), percentage);
                    (partPos += targetDist);
                    if (((i / 8) < this->_partDist->get_Length()))
                    {
                        (targetDist = (this->_partDist->at((i / 8)) / 8.0f));
                    }
                    (this->_moldormPositionsNew->at(i) = newPosition);
                    break;
                }
                else
                {
                    (partIndex++);
                    (targetDist -= (dist - partPos));
                    (partPos = 0.0f);
                }
            }
            if (((partIndex + 1) >= this->_moldormPositions->get_Length()))
            {
                (this->_moldormPositionsNew->at(i) = this->_moldormPositions->at((this->_moldormPositions->get_Length() - 1)));
            }
        }
    }
    {
        int32_t i = 1;
        for (; (i < this->_moldormPositions->get_Length()); (i++))
        {
            (this->_moldormPositions->at(i) = this->_moldormPositionsNew->at(i));
        }
    }
    {
        int32_t i = 0;
        for (; (i < this->_moldormTails->get_Length()); (i++))
        {
            this->_moldormTails->at(i)->EntityPosition->Set_Vector2(this->_moldormPositions->at(((i + 1) * 8)));
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::InitLanmolaDespawn() -> void {
    (this->_damageField->IsActive = false);
    this->_animator->Play_s(__S(844));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::UpdateLanmolaDespawn() -> void {
    if ((!this->_animator->IsPlaying))
    {
        this->_aiComponent->ChangeState(__S(830), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::InitLanmolaHidden() -> void {
    this->_animator->Play_s(__S(863));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::InitLanmolaExplose() -> void {
    ::ProjectZ::Game1::AudioManager->StopAllMusic(20);
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(689), true, 1.0f, 0.0f, false, 0.0f);
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    this->ExplodeAnimation();
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::InitLanmolaMove() -> void {
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(836), true, 1.0f, 0.0f, false, 0.0f);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::UpdateLanmolaMove() -> void {
    ::Microsoft::Xna::Framework::Vector2 targetPosition = ::Microsoft::Xna::Framework::Vector2(((this->_body->FieldRectangle).X + 80.0f), ((this->_body->FieldRectangle).Y + 40.0f));
    ::Microsoft::Xna::Framework::Vector2 direction = (targetPosition - this->EntityPosition->get_Position());
    float moveSpeed = 1.25f;
    if (((direction).Length() > (moveSpeed * ::ProjectZ::Game1::TimeMultiplier)))
    {
        (direction).Normalize();
        (this->_body->VelocityTarget = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::MoveToTarget_Vector2_Vector2_f(this->_body->VelocityTarget, (direction * moveSpeed), (0.075f * ::ProjectZ::Game1::TimeMultiplier)));
    }
    else
    {
        (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
        this->_aiComponent->ChangeState(__S(829), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::InitLanmola() -> void {
    (this->_damageField->IsActive = true);
    (this->_damageField->CollisionBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -6.0f, -6.0f, 0.0f, 12.0f, 12.0f, 8.0f, false));
    (this->_hittableComponent->HittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -6.0f, -6.0f, 0.0f, 12.0f, 12.0f, 8.0f, false));
    (this->_drawComponent->Layer = ::ProjectZ::InGame::Things::Values::LayerPlayer);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::UpdateLanmola() -> void {
    (this->_lanmolaParticleCounter -= ::ProjectZ::Game1::DeltaTime);
    if ((this->_lanmolaParticleCounter < 0.0f))
    {
        (this->_lanmolaParticleCounter += 125.0f);
        ::ProjectZ::InGame::GameObjects::Effects::ObjAnimator* objParticle = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_s_s_b(this->Map, static_cast<int32_t>(this->EntityPosition->get_X()), static_cast<int32_t>(this->EntityPosition->get_Y()), ::ProjectZ::InGame::Things::Values::LayerBottom, __S(864), __S(865), true);
        this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(objParticle));
    }
    ::Microsoft::Xna::Framework::Vector2 playerDirection = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - ::Microsoft::Xna::Framework::Vector2((this->EntityPosition->get_Position()).X, ((this->EntityPosition->get_Position()).Y + 4.0f)));
    if ((playerDirection != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
    {
        (playerDirection).Normalize();
        (this->_body->VelocityTarget = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::MoveToTarget_Vector2_Vector2_f(this->_body->VelocityTarget, (playerDirection * 1.5f), (::ProjectZ::Game1::TimeMultiplier * 0.035f)));
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::CatchWeapon() -> void {
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(866), true, 1.0f, 0.0f, false, 0.0f);
    if ((this->_ganonLives > 0))
    {
        this->_aiComponent->ChangeState(__S(825), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::InitGanonDeath() -> void {
    (this->_ganonForm = false);
    this->_animator->Pause();
    this->_animatorWeapon->Pause();
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(689), true, 1.0f, 0.0f, false, 0.0f);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::InitGanonExplode() -> void {
    (this->_drawGanonWeapon = false);
    this->EntityPosition->Set_Vector2(::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() - 4.0f)));
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(861), true, 1.0f, 0.0f, false, 0.0f);
    this->ExplodeAnimation();
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::TickGanonDamage(double counter) -> void {
    double time_ = (2200.0 - counter);
    (this->_sprite->SpriteShader = ((::System::fmod_(time_, 132.0) < 66.0) ? ::ProjectZ::InGame::Graphics::Resources::DamageSpriteShader0 : static_cast<::ProjectZ::InGame::Graphics::SpriteShader*>(nullptr)));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::UpdateGanonWait() -> void {
    ::Microsoft::Xna::Framework::Vector2 playerDirection = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - this->EntityPosition->get_Position());
    int32_t dir = (((playerDirection).X < 0.0f) ? -1 : 1);
    this->_animator->Play_s(::System::String::Concat(__S(867), ::System::ToStr(dir)));
    this->_animatorWeapon->Play_s(::System::String::Concat(__S(867), ::System::ToStr(dir)));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::InitGanonCatchWeapon() -> void {
    (this->_drawGanonWeapon = true);
    ::Microsoft::Xna::Framework::Vector2 playerDirection = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - this->EntityPosition->get_Position());
    int32_t dir = (((playerDirection).X < 0.0f) ? -1 : 1);
    this->_animator->Play_s(::System::String::Concat(__S(868), ::System::ToStr(dir)));
    this->_animatorWeapon->Play_s(::System::String::Concat(__S(868), ::System::ToStr(dir)));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::UpdateGanonCatchWeapon() -> void {
    if ((!this->_animatorWeapon->IsPlaying))
    {
        this->_aiComponent->ChangeState(__S(826), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::InitGanonMove() -> void {
    (this->_ganonTargetPosition = this->RandomRoomPosition());
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::UpdateGanonMove() -> void {
    ::Microsoft::Xna::Framework::Vector2 moveDirection = (this->_ganonTargetPosition - this->EntityPosition->get_Position());
    if (((moveDirection).Length() > 8.0f))
    {
        if ((moveDirection != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
        {
            (moveDirection).Normalize();
        }
        (this->_body->VelocityTarget = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::MoveToTarget_Vector2_Vector2_f(this->_body->VelocityTarget, (moveDirection * 1.5f), (0.075f * ::ProjectZ::Game1::TimeMultiplier)));
        (this->_direction = (((moveDirection).X < 0.0f) ? -1 : 1));
        this->_animator->Play_s(::System::String::Concat(__S(867), ::System::ToStr(this->_direction)));
    }
    else
    {
        (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::InitGanonPostThrow() -> void {
    (this->_drawGanonWeapon = false);
    this->_animator->Play_s(::System::String::Concat(__S(869), ::System::ToStr(this->_direction)));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::InitGanonThrow() -> void {
    (this->_drawGanonWeapon = true);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::UpdateGanonThrow() -> void {
    this->UpdateDirection();
    this->_animator->Play_s(::System::String::Concat(__S(870), ::System::ToStr(this->_direction)));
    this->_animatorWeapon->Play_s(::System::String::Concat(__S(870), ::System::ToStr(this->_direction)));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::ThrowWeapon() -> void {
    this->_aiComponent->ChangeState(__S(824), false);
    ::Microsoft::Xna::Framework::Vector2 position = (this->EntityPosition->get_Position() - ::Microsoft::Xna::Framework::Vector2(static_cast<float>(((-this->_direction) * 12)), 22.0f));
    ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBossWeapon* objWeapon = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Bosses::BossFinalBossWeapon>())->__ctor(this->Map, this, static_cast<int32_t>((position).X), static_cast<int32_t>((position).Y), this->_direction);
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(objWeapon));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::UpdateDirection() -> void {
    ::Microsoft::Xna::Framework::Vector2 playerDirection = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - this->EntityPosition->get_Position());
    (this->_direction = (((playerDirection).X < 0.0f) ? -1 : 1));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::InitGanonBats() -> void {
    (this->_batIndex = 0);
    (this->_batCounter = 200.0f);
    this->UpdateDirection();
    (this->_batIndexStart = ((this->_direction < 0) ? 3 : 0));
    this->_animator->Play_s(::System::String::Concat(__S(871), ::System::ToStr(this->_direction)));
    this->_animatorWeapon->Play_s(::System::String::Concat(__S(871), ::System::ToStr(this->_direction)));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::UpdateGanonBats() -> void {
    (this->_batCounter += ::ProjectZ::Game1::DeltaTime);
    if ((this->_batCounter > 550.0f))
    {
        (this->_batIndex++);
        (this->_batCounter -= 550.0f);
        if ((this->_batIndex > 8))
        {
            this->_aiComponent->ChangeState(__S(823), false);
            return;
        }
        if ((this->_batIndex >= 7))
        {
            return;
        }
        float radians = ((static_cast<float>(((this->_batIndexStart + this->_batIndex) - 1)) / 3.0f) * 3.1415927f);
        ::Microsoft::Xna::Framework::Vector2 position = ((this->EntityPosition->get_Position() - ::Microsoft::Xna::Framework::Vector2(static_cast<float>((this->_direction * 9)), 26.0f)) + (::Microsoft::Xna::Framework::Vector2(::System::MathF::Cos(radians), (static_cast<float>(this->_direction) * (-::System::MathF::Sin(radians)))) * 24.0f));
        ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBossBat* objBat = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Bosses::BossFinalBossBat>())->__ctor(this->Map, this, static_cast<int32_t>((position).X), static_cast<int32_t>((position).Y));
        this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(objBat));
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::InitGanonSpawn() -> void {
    (this->_ganonForm = true);
    (this->_pushRepel = true);
    (this->_damageField->IsActive = true);
    (this->_damageField->CollisionBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, -12.0f, -17.0f, 24.0f, 24.0f, 8.0f));
    (this->_hittableComponent->HittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, -12.0f, -17.0f, 24.0f, 24.0f, 8.0f));
    ::Microsoft::Xna::Framework::Vector2 playerDirection = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - this->EntityPosition->get_Position());
    int32_t dir = (((playerDirection).X < 0.0f) ? -1 : 1);
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(849), true, 1.0f, 0.0f, false, 0.0f);
    this->_animator->Play_s(::System::String::Concat(__S(872), ::System::ToStr(dir)));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::UpdateGanonSpawn() -> void {
    if ((!this->_animator->IsPlaying))
    {
        this->_aiComponent->ChangeState(__S(821), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::UpdateGanonPreSpawnWeapon() -> void {
    ::Microsoft::Xna::Framework::Vector2 playerDirection = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - this->EntityPosition->get_Position());
    int32_t dir = (((playerDirection).X < 0.0f) ? -1 : 1);
    this->_animator->Play_s(::System::String::Concat(__S(873), ::System::ToStr(dir)));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::InitGanonSpawnWeapon() -> void {
    (this->_drawGanonWeapon = true);
    ::Microsoft::Xna::Framework::Vector2 playerDirection = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - this->EntityPosition->get_Position());
    int32_t dir = (((playerDirection).X < 0.0f) ? -1 : 1);
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(874), true, 1.0f, 0.0f, false, 0.0f);
    this->_animator->Play_s(::System::String::Concat(__S(868), ::System::ToStr(dir)));
    this->_animatorWeapon->Play_s(::System::String::Concat(__S(868), ::System::ToStr(dir)));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::UpdateGanonSpawnWeapon() -> void {
    if ((!this->_animatorWeapon->IsPlaying))
    {
        this->_aiComponent->ChangeState(__S(822), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::InitGanon() -> void {
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::UpdateGanon() -> void {
    ::Microsoft::Xna::Framework::Vector2 playerDirection = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - this->EntityPosition->get_Position());
    int32_t dir = (((playerDirection).X < 0.0f) ? -1 : 1);
    this->_animator->Play_s(::System::String::Concat(__S(867), ::System::ToStr(dir)));
    this->_animatorWeapon->Play_s(::System::String::Concat(__S(867), ::System::ToStr(dir)));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::InitFinalDeath() -> void {
    (this->_sprite->SpriteShader = static_cast<::ProjectZ::InGame::Graphics::SpriteShader*>(nullptr));
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(689), true, 1.0f, 0.0f, false, 0.0f);
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(875), true, 1.0f, 0.0f, false, 0.0f);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::UpdateFinalDeath() -> void {
    (this->_dethIPartCounter -= ::ProjectZ::Game1::DeltaTime);
    if ((this->_dethIPartCounter < -300.0f))
    {
        this->FinalExplose();
    }
    {
        int32_t i = 0;
        for (; (i < 4); (i++))
        {
            if ((static_cast<float>((i * 300)) >= this->_dethIPartCounter))
            {
                this->_dethIParts->at(i)->SetActive(false);
                this->_dethIParts->at((i + 4))->SetActive(false);
            }
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::FinalExplose() -> void {
    if ((!::System::String::IsNullOrEmpty(this->_saveKey)))
    {
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_saveKey, __S(73));
    }
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    this->ExplodeAnimation();
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::InitFinalBlink() -> void {
    ::ProjectZ::Game1::AudioManager->SetMusic(93, 2, true);
    ::ProjectZ::Game1::AudioManager->StopSoundEffect(__S(876));
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(689), true, 1.0f, 0.0f, false, 0.0f);
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    ::ProjectZ::Game1::GameManager->StartDialog(__S(877));
    (this->_damageField->IsActive = false);
    {
        int32_t i = 0;
        for (; (i < 8); (i++))
        {
            this->_dethIParts->at(i)->DeactivateDamageField();
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::TickFinalDespawn(double counter) -> void {
    double time_ = (static_cast<double>(this->_dethIStateDeathCounter) - counter);
    (this->_sprite->SpriteShader = ((::System::fmod_(time_, 132.0) < 66.0) ? ::ProjectZ::InGame::Graphics::Resources::DamageSpriteShader0 : static_cast<::ProjectZ::InGame::Graphics::SpriteShader*>(nullptr)));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::InitFinalSpawn() -> void {
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(849), true, 1.0f, 0.0f, false, 0.0f);
    ::ProjectZ::Game1::AudioManager->SetMusic(79, 2, true);
    (this->_targetPosition = this->EntityPosition->get_Position());
    this->_animator->Play_s(__S(878));
    (this->_damageField->IsActive = true);
    (this->_damageField->CollisionBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, -8.0f, -12.0f, 16.0f, 16.0f, 8.0f));
    (this->_hittableComponent->HittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, -6.0f, -8.0f, 12.0f, 14.0f, 8.0f));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::UpdateFianalSpawn() -> void {
    if ((!this->_animator->IsPlaying))
    {
        this->_aiComponent->ChangeState(__S(212), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::RandomRoomPositionFinal() -> ::Microsoft::Xna::Framework::Vector2 {
    int32_t posY = 0;
    if ((::ProjectZ::Game1::RandomNumber->Next(1, 10) <= 6))
    {
        (posY = ::ProjectZ::Game1::RandomNumber->Next(8, 48));
    }
    else
    {
        if ((::ProjectZ::Game1::RandomNumber->Next(1, 10) <= 6))
        {
            (posY = ::ProjectZ::Game1::RandomNumber->Next(8, 72));
        }
    }
    int32_t posX = int32_t{};
    if (((16 < posY) || (posY < 48)))
    {
        (posX = ::ProjectZ::Game1::RandomNumber->Next(16, 96));
    }
    else
    {
        (posX = ::ProjectZ::Game1::RandomNumber->Next(0, 128));
    }
    return ::Microsoft::Xna::Framework::Vector2(static_cast<float>((((this->_roomRectangle).X + 24) + posX)), static_cast<float>((((this->_roomRectangle).Y + 24) + posY)));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::InitFinal() -> void {
    (this->_dethIState = true);
    this->_animator->Play_s(__S(212));
    (this->_hittableComponent->BoomerangMultiplier = true);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::UpdateFinal() -> void {
    this->_animatorEye->Update();
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(876), false, 1.0f, 0.0f, false, 0.0f);
    ::Microsoft::Xna::Framework::Vector2 distance = (this->_targetPosition - this->EntityPosition->get_Position());
    if (((distance).Length() > 4.0f))
    {
        (distance).Normalize();
        (this->_body->VelocityTarget = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::MoveToTarget_Vector2_Vector2_f(this->_body->VelocityTarget, (distance * 0.5f), (0.0125f * ::ProjectZ::Game1::TimeMultiplier)));
    }
    else
    {
        (this->_targetPosition = this->RandomRoomPositionFinal());
    }
    if ((!this->_animatorEye->IsPlaying))
    {
        (this->_dethIEyeCounter -= ::ProjectZ::Game1::DeltaTime);
    }
    if ((this->_dethIEyeCounter <= 0.0f))
    {
        if ((this->_dethIEyeState == 0))
        {
            (this->_dethIEyeState = 1);
            (this->_dethIEyeCounter += static_cast<float>((1250 + ::ProjectZ::Game1::RandomNumber->Next(750))));
            this->_animatorEye->Play_s(__S(879));
        }
        else
        {
            if ((this->_dethIEyeState == 1))
            {
                (this->_dethIEyeState = 0);
                (this->_dethIEyeCounter += static_cast<float>((2500 + ::ProjectZ::Game1::RandomNumber->Next(2500))));
                this->_animatorEye->Play_s(__S(880));
            }
        }
    }
    if ((this->_dethIPartCounter < 1200.0f))
    {
        (this->_dethIPartCounter += ::ProjectZ::Game1::DeltaTime);
    }
    if ((this->_dethIPartCounter > 300.0f))
    {
        (this->_dethIPart0 += (::ProjectZ::Game1::DeltaTime * this->_dethIPartSpeed0));
        (this->_dethIPart1 += (::ProjectZ::Game1::DeltaTime * this->_dethIPartSpeed1));
        ::Microsoft::Xna::Framework::Vector2 directionPart0 = ::Microsoft::Xna::Framework::Vector2(::System::MathF::Cos(this->_dethIPart0), ::System::MathF::Sin(this->_dethIPart0));
        this->SetFinalPartsPosition(directionPart0, 0);
        ::Microsoft::Xna::Framework::Vector2 directionPart1 = ::Microsoft::Xna::Framework::Vector2((-::System::MathF::Cos(this->_dethIPart1)), ::System::MathF::Sin(this->_dethIPart1));
        this->SetFinalPartsPosition(directionPart1, 1);
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::DrawLight(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    if ((((!::ProjectZ::InGame::Things::GameSettings::ObjectLights) || (!this->light_source)) || (!this->_dethIState)))
    {
        return;
    }
    int32_t size = int32_t{};
    if ((this->_dethIEyeState == 1))
    {
        (size = (this->_animatorEye->IsPlaying ? ([&]() -> int32_t {  auto __t1 = this->_animatorEye->get_CurrentFrameIndex(); {  if ((__t1 == 0)) return static_cast<int32_t>((static_cast<float>(this->light_size) * 0.8f)); } {  if ((__t1 == 1)) return static_cast<int32_t>((static_cast<float>(this->light_size) * 0.9f)); } {  if (true) return this->light_size; } return ::System::switch_fail<int32_t>(); }()) : this->light_size));
    }
    else
    {
        if (this->_animatorEye->IsPlaying)
        {
            (size = ([&]() -> int32_t {  auto __t2 = this->_animatorEye->get_CurrentFrameIndex(); {  if ((__t2 == 0)) return static_cast<int32_t>((static_cast<float>(this->light_size) * 0.9f)); } {  if (true) return static_cast<int32_t>((static_cast<float>(this->light_size) * 0.8f)); } return ::System::switch_fail<int32_t>(); }()));
        }
        else
        {
            return;
        }
    }
    if ((size <= 0))
    {
        return;
    }
    ::Microsoft::Xna::Framework::Rectangle lightRectangle = ::Microsoft::Xna::Framework::Rectangle((static_cast<int32_t>(this->EntityPosition->get_X()) - (size / 2)), (static_cast<int32_t>(this->EntityPosition->get_Y()) - (size / 2)), size, size);
    spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprLight, lightRectangle, (::Microsoft::Xna::Framework::Color(this->light_red, this->light_grn, this->light_blu) * this->light_bright));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::SetFinalPartsPosition(::Microsoft::Xna::Framework::Vector2 direction, int32_t index_) -> void {
    ::Microsoft::Xna::Framework::Vector2 position = ::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() - 5.0f));
    {
        int32_t i = 0;
        for (; (i < 4); (i++))
        {
            if ((static_cast<float>(((i + 1) * 300)) > this->_dethIPartCounter))
            {
                break;
            }
            this->_dethIParts->at((i + (index_ * 4)))->SetActive(true);
            (position += (direction * this->_dethIPartDistance->at(i)));
            this->_dethIParts->at((i + (index_ * 4)))->EntityPosition->Set_Vector2(position);
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::InitExplode() -> void {
    (this->_pushRepel = false);
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(861), true, 1.0f, 0.0f, false, 0.0f);
    this->ExplodeAnimation();
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::ExplodeAnimation() -> void {
    this->_animator->Play_s(__S(784));
    (this->_damageField->IsActive = false);
    (this->_bodyShadow->IsActive = false);
    (this->_drawComponent->Layer = ::ProjectZ::InGame::Things::Values::LayerBottom);
    this->ExplosionParticle();
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::ExplosionParticle() -> void {
    {
        int32_t i = 0;
        for (; (i < 8); (i++))
        {
            float radiant = ((static_cast<float>(i) / 4.0f) * 3.1415927f);
            ::Microsoft::Xna::Framework::Vector2 velocity = (::Microsoft::Xna::Framework::Vector2(::System::MathF::Sin(radiant), ::System::MathF::Cos(radiant)) * 2.5f);
            ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBossParticle* objParticle0 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Bosses::BossFinalBossParticle>())->__ctor(this->Map, ::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() - this->EntityPosition->Z)), velocity);
            this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(objParticle0));
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::InitDespawn() -> void {
    this->_animator->Play_s(__S(844));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::UpdateDepawn() -> void {
    if ((!this->_animator->IsPlaying))
    {
        this->_aiComponent->ChangeState(__S(833), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::InitMove() -> void {
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(836), true, 1.0f, 0.0f, false, 0.0f);
    (this->_body->CollisionTypes = ::ProjectZ::InGame::Things::Values_CollisionTypes::None);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::UpdateMove() -> void {
    ::Microsoft::Xna::Framework::Vector2 direction = (::Microsoft::Xna::Framework::Vector2(static_cast<float>(((this->_roomRectangle).get_Center()).X), static_cast<float>(((this->_roomRectangle).Y + 43))) - this->EntityPosition->get_Position());
    if (((direction).Length() < 2.0f))
    {
        (this->_body->CollisionTypes = ::ProjectZ::InGame::Things::Values_CollisionTypes::Normal);
        this->_aiComponent->ChangeState(__S(834), false);
    }
    else
    {
        (direction).Normalize();
        ::Microsoft::Xna::Framework::Vector2 targetVelocity = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::MoveToTarget_Vector2_Vector2_f(::Microsoft::Xna::Framework::Vector2((this->_body->Velocity).X, (this->_body->Velocity).Y), direction, (0.15f * ::ProjectZ::Game1::TimeMultiplier));
        ((this->_body->Velocity).X = (targetVelocity).X);
        ((this->_body->Velocity).Y = (targetVelocity).Y);
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::EndMoveWait() -> void {
    if ((this->_moveCounter == 0))
    {
        this->_aiComponent->ChangeState(__S(816), false);
    }
    else
    {
        if ((this->_moveCounter == 1))
        {
            this->_aiComponent->ChangeState(__S(820), false);
        }
    }
    (this->_moveCounter++);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::HitBoss(::ProjectZ::InGame::GameObjects::Base::GameObject* origin, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageBox) -> bool {
    if ((((!this->_aiDamageState->IsInDamageState()) && ::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(812))) && (damageBox->Box).Intersects(this->_hittableBoxMan->Box)))
    {
        this->_aiDamageState->OnHit(origin, direction, ::ProjectZ::InGame::Things::HitType::Boss, 1, false);
        if (::ProjectZ::InGame::Things::GameSettings::ChOneHitKills)
        {
            (this->_agahnimLives -= 1000);
        }
        else
        {
            (this->_agahnimLives--);
        }
        if ((this->_agahnimLives <= 0))
        {
            this->_aiComponent->ChangeState(__S(815), false);
        }
        return true;
    }
    return false;
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::OnZeroLives(bool pieceOfPower) -> void {
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::RandomRoomPositionSide() -> ::Microsoft::Xna::Framework::Vector2 {
    (this->_sideIndex = ((this->_sideIndex + ::ProjectZ::Game1::RandomNumber->Next(1, 4)) % 4));
    if ((this->_sideIndex == 0))
    {
        return ::Microsoft::Xna::Framework::Vector2(static_cast<float>((((this->_roomRectangle).X + 16) + 16)), static_cast<float>(((((this->_roomRectangle).Y + 32) + 16) + ::ProjectZ::Game1::RandomNumber->Next(0, 32))));
    }
    else
    {
        if ((this->_sideIndex == 2))
        {
            return ::Microsoft::Xna::Framework::Vector2(static_cast<float>(((this->_roomRectangle).X + 128)), static_cast<float>(((((this->_roomRectangle).Y + 32) + 16) + ::ProjectZ::Game1::RandomNumber->Next(0, 32))));
        }
        else
        {
            if ((this->_sideIndex == 1))
            {
                return ::Microsoft::Xna::Framework::Vector2(static_cast<float>(((((this->_roomRectangle).X + 32) + 16) + ::ProjectZ::Game1::RandomNumber->Next(0, 64))), static_cast<float>(((this->_roomRectangle).Y + 32)));
            }
            else
            {
                return ::Microsoft::Xna::Framework::Vector2(static_cast<float>(((((this->_roomRectangle).X + 32) + 16) + ::ProjectZ::Game1::RandomNumber->Next(0, 64))), static_cast<float>(((this->_roomRectangle).Y + 100)));
            }
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::RandomRoomPosition() -> ::Microsoft::Xna::Framework::Vector2 {
    int32_t posY = ::ProjectZ::Game1::RandomNumber->Next(0, 80);
    int32_t posX = int32_t{};
    if (((16 < posY) || (posY < 48)))
    {
        (posX = ::ProjectZ::Game1::RandomNumber->Next(16, 96));
    }
    else
    {
        (posX = ::ProjectZ::Game1::RandomNumber->Next(0, 128));
    }
    return ::Microsoft::Xna::Framework::Vector2(static_cast<float>((((this->_roomRectangle).X + 24) + posX)), static_cast<float>((((this->_roomRectangle).Y + 24) + posY)));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::Update() -> void {
    this->_animatorBody->Update();
    if (this->_drawGanonWeapon)
    {
        this->_animatorWeapon->Update();
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    if (this->_drawMoldormTail)
    {
        {
            int32_t i = (this->_moldormTails->get_Length() - 1);
            for (; (i >= 0); (i--))
            {
                if ((i != (this->_moldormTails->get_Length() - 1)))
                {
                    (this->_moldormTails->at(i)->Sprite->SpriteShader = this->_sprite->SpriteShader);
                }
                this->_moldormTails->at(i)->Sprite->Draw(spriteBatch);
            }
        }
    }
    if ((!this->_hideBody))
    {
        {
            int32_t i = 0;
            for (; (i < this->_bodyParts->get_Length()); (i++))
            {
                ::ProjectZ::InGame::Graphics::DrawHelper::DrawNormalized_SpriteBatch_DictAtlasEntry_Vector2_Color(spriteBatch, this->_spriteBody, this->_bodyParts->at(i), ::Microsoft::Xna::Framework::Color::get_White());
            }
        }
    }
    if ((!this->_hideBody))
    {
        this->_animatorBody->Draw(spriteBatch, this->_bodyPosition, ::Microsoft::Xna::Framework::Color::get_White());
    }
    if ((static_cast<::System::Object*>(this->_sprite->SpriteShader) != static_cast<::System::Object*>(nullptr)))
    {
        spriteBatch->End();
        ::ProjectZ::InGame::Map::ObjectManager::SpriteBatchBegin(spriteBatch, this->_sprite->SpriteShader);
    }
    if (this->_drawGanonWeapon)
    {
        this->_animatorWeapon->Draw(spriteBatch, this->EntityPosition->get_Position(), ::Microsoft::Xna::Framework::Color::get_White());
    }
    if ((!this->_hideHead))
    {
        this->_sprite->Draw(spriteBatch);
    }
    if ((static_cast<::System::Object*>(this->_sprite->SpriteShader) != static_cast<::System::Object*>(nullptr)))
    {
        spriteBatch->End();
        ::ProjectZ::InGame::Map::ObjectManager::SpriteBatchBegin(spriteBatch, this->_sprite->SpriteShader);
    }
    if ((this->_dethIState && ((this->_dethIEyeState == 1) || ((this->_dethIEyeState == 0) && this->_animatorEye->IsPlaying))))
    {
        this->_animatorEye->Draw(spriteBatch, ::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() + 1.0f)), ::Microsoft::Xna::Framework::Color::get_White());
    }
    if ((static_cast<::System::Object*>(this->_sprite->SpriteShader) != static_cast<::System::Object*>(nullptr)))
    {
        spriteBatch->End();
        ::ProjectZ::InGame::Map::ObjectManager::SpriteBatchBegin(spriteBatch, static_cast<::ProjectZ::InGame::Graphics::SpriteShader*>(nullptr));
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if (((this->_giantZolForm && ::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(788))) || ::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(805))))
    {
        if (((hitType & ::ProjectZ::InGame::Things::HitType::MagicPowder) != static_cast<::ProjectZ::InGame::Things::HitType>(0)))
        {
            ((this->_body->Velocity).X = (direction).X);
            ((this->_body->Velocity).Y = (direction).Y);
            if (((this->_body->Velocity).Z > 0.0f))
            {
                ((this->_body->Velocity).Z = 0.0f);
            }
            this->_aiComponent->ChangeState(__S(808), false);
            if (::ProjectZ::InGame::Things::GameSettings::ChOneHitKills)
            {
                (this->_giantZolLives -= 1000);
            }
            else
            {
                (this->_giantZolLives--);
            }
            return ::ProjectZ::InGame::Things::Values_HitCollision::Enemy;
        }
        if (((hitType & static_cast<::ProjectZ::InGame::Things::HitType>(8195)) != static_cast<::ProjectZ::InGame::Things::HitType>(0)))
        {
            this->_aiComponent->ChangeState(__S(809), false);
            return ::ProjectZ::InGame::Things::Values_HitCollision::Enemy;
        }
    }
    if (::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(817)))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::RepellingParticle;
    }
    if (((this->_ganonForm && (!this->_aiDamageState->IsInDamageState())) && (((hitType & ::ProjectZ::InGame::Things::HitType::PegasusBootsSword) != static_cast<::ProjectZ::InGame::Things::HitType>(0)) || ((hitType & ::ProjectZ::InGame::Things::HitType::SwordSpin) != static_cast<::ProjectZ::InGame::Things::HitType>(0)))))
    {
        (this->_ganonLives -= damage);
        if ((this->_ganonLives <= 0))
        {
            this->_aiComponent->ChangeState(__S(827), false);
        }
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(686), true, 1.0f, 0.0f, false, 0.0f);
        this->_aiDamageState->SetDamageState(true);
        return ::ProjectZ::InGame::Things::Values_HitCollision::Repelling;
    }
    if ((this->_ganonForm && ((hitType & ::ProjectZ::InGame::Things::HitType::Sword) != static_cast<::ProjectZ::InGame::Things::HitType>(0))))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::Repelling;
    }
    if ((::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(797)) && (!this->_aiDamageState->IsInDamageState())))
    {
        if (((hitType & static_cast<::ProjectZ::InGame::Things::HitType>(16764)) != static_cast<::ProjectZ::InGame::Things::HitType>(0)))
        {
            this->_aiDamageState->SetDamageState(true);
            this->_aiComponent->ChangeState(__S(828), false);
            return ::ProjectZ::InGame::Things::Values_HitCollision::Enemy;
        }
        else
        {
            this->_aiDamageState->SetDamageState(false);
            ((this->_body->Velocity).X += (direction).X);
            ((this->_body->Velocity).Y += (direction).Y);
            if (pieceOfPower)
            {
                ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(684), true, 1.0f, 0.0f, false, 0.0f);
            }
            else
            {
                ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(194), true, 1.0f, 0.0f, false, 0.0f);
            }
            return static_cast<::ProjectZ::InGame::Things::Values_HitCollision>(80);
        }
    }
    if (::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(212)))
    {
        if ((((((!this->_aiDamageState->IsInDamageState()) && (((this->_dethIEyeState == 0) && (this->_animatorEye->get_CurrentFrameIndex() < 1)) || ((this->_dethIEyeState == 1) && (this->_animatorEye->get_CurrentFrameIndex() >= 1)))) && ((((hitType & ::ProjectZ::InGame::Things::HitType::Bow) != static_cast<::ProjectZ::InGame::Things::HitType>(0)) || ((hitType & ::ProjectZ::InGame::Things::HitType::Boomerang) != static_cast<::ProjectZ::InGame::Things::HitType>(0))) || ((hitType & ::ProjectZ::InGame::Things::HitType::Bomb) != static_cast<::ProjectZ::InGame::Things::HitType>(0)))) && (::System::MathF::Abs((direction).Y) > ::System::MathF::Abs((direction).X))) && ((direction).Y < 0.0f)))
        {
            this->_aiDamageState->SetDamageState(true);
            if (::ProjectZ::InGame::Things::GameSettings::ChOneHitKills)
            {
                (this->_dethILives -= 1000);
            }
            else
            {
                (this->_dethILives -= damage);
            }
            if ((this->_dethILives <= 0))
            {
                ::ProjectZ::InGame::Map::MapManager::ObjLink->ToggleLowHealthBeep(false);
                this->_aiComponent->ChangeState(__S(831), false);
                if ((!this->DealtPlayerDamage))
                {
                    ::ProjectZ::InGame::SaveLoad::AchievementManager::Earn(107, true);
                }
            }
            ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(686), true, 1.0f, 0.0f, false, 0.0f);
            (this->_dethIPartSpeed0 = (0.002513274f * (1.0f + (static_cast<float>((::ProjectZ::Game1::RandomNumber->Next(0, 101) - 50)) / 500.0f))));
            (this->_dethIPartSpeed1 = (0.002513274f * (1.0f + (static_cast<float>((::ProjectZ::Game1::RandomNumber->Next(0, 101) - 50)) / 500.0f))));
            return ::ProjectZ::InGame::Things::Values_HitCollision::Enemy;
        }
        else
        {
            return ::ProjectZ::InGame::Things::Values_HitCollision::RepellingParticle;
        }
    }
    return ::ProjectZ::InGame::Things::Values_HitCollision::None;
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::HitTail(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if (((::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(817)) && (!this->_aiDamageState->IsInDamageState())) && ((hitType & ::ProjectZ::InGame::Things::HitType::Sword) != static_cast<::ProjectZ::InGame::Things::HitType>(0))))
    {
        if (::ProjectZ::InGame::Things::GameSettings::ChOneHitKills)
        {
            (damage = 1000);
        }
        (this->_moldormLives -= damage);
        if ((this->_moldormLives <= 0))
        {
            this->_aiComponent->ChangeState(__S(818), false);
        }
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(686), true, 1.0f, 0.0f, false, 0.0f);
        ::ProjectZ::Game1::AudioManager->StopSoundEffect(__S(860));
        (this->_moldormHit = true);
        this->_aiDamageState->SetDamageState(true);
        return ::ProjectZ::InGame::Things::Values_HitCollision::Enemy;
    }
    return ::ProjectZ::InGame::Things::Values_HitCollision::None;
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::OnCollision(::ProjectZ::InGame::Things::Values_BodyCollision collision) -> void {
    if (::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(817)))
    {
        if ((::ProjectZ::Game1::RandomNumber->Next(0, 2) == 0))
        {
            (this->_moldormDirection = (-this->_moldormDirection));
        }
        if (((collision & ::ProjectZ::InGame::Things::Values_BodyCollision::Horizontal) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)))
        {
            (this->_moldormRadiant = static_cast<float>(::System::Math::Atan2(static_cast<double>(((-(this->_body->VelocityTarget).X) * this->_directionChangeMultiplier)), static_cast<double>((this->_body->VelocityTarget).Y))));
        }
        else
        {
            if (((collision & ::ProjectZ::InGame::Things::Values_BodyCollision::Vertical) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)))
            {
                (this->_moldormRadiant = static_cast<float>(::System::Math::Atan2(static_cast<double>((this->_body->VelocityTarget).X), static_cast<double>(((-(this->_body->VelocityTarget).Y) * this->_directionChangeMultiplier)))));
            }
        }
        (this->_directionChangeMultiplier *= 0.75f);
    }
    if (::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(797)))
    {
        if (((collision & ::ProjectZ::InGame::Things::Values_BodyCollision::Horizontal) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)))
        {
            ((this->_body->Velocity).X = ((-(this->_body->VelocityTarget).X) * 0.125f));
            ((this->_body->VelocityTarget).X = 0.0f);
        }
        else
        {
            if (((collision & ::ProjectZ::InGame::Things::Values_BodyCollision::Vertical) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)))
            {
                ((this->_body->Velocity).Y = ((-(this->_body->VelocityTarget).Y) * 0.125f));
                ((this->_body->VelocityTarget).Y = 0.0f);
            }
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    if ((!this->_pushRepel))
    {
        return false;
    }
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss::get_Sprite() -> ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* {
    return this->_sprite;
}

// ---- MBossGohma.cs
auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossGohma::__ctor(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* saveKey, bool onTop) -> ::ProjectZ::InGame::GameObjects::MidBoss::MBossGohma* {
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::Ghoma;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map_s(map, __S(2419));
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 16)), static_cast<float>((posY + 16)), 0.0f));
    (this->ResetPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 16)), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-16, -16, 32, 16));
    (this->CanReset = false);
    if ((static_cast<::System::Object*>(map) != static_cast<::System::Object*>(nullptr)))
    {
        (this->_fieldRectangle = map->GetField_i_i(posX, posY));
    }
    (this->_saveKey = saveKey);
    if ((!::System::String::IsNullOrEmpty(this->_saveKey)))
    {
        int32_t bossState = ::ProjectZ::Game1::GameManager->SaveManager->GetInt_s_i(this->_saveKey, 0);
        if ((bossState == 2))
        {
            (this->IsDead = true);
            return this;
        }
        else
        {
            ::ProjectZ::Game1::GameManager->SaveManager->SetInt(this->_saveKey, 0);
            ::ProjectZ::Game1::GameManager->SaveManager->SetString(::System::String::Concat(this->_saveKey, __S(2420)), __S(7));
        }
        this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent>())->__ctor_KeyChangeTemplate(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1806, __t1, [__t1]() -> void { __t1->OnKeyChange(); }); }()))));
    }
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(2421), false));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    (this->_animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2(0.0f, -16.0f)));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -14, -14, 28, 14, 8); (__t2->IgnoreHoles = true); (__t2->MoveCollision = ([&]() { auto __t3 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)1807, __t3, [__t3](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t3->OnCollision(__a0); }); }())); (__t2->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(this->Map->GetField_i_i(posX, posY))); return __t2; }()));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateIdle = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)1808, __t4, [__t4]() -> void { __t4->UpdateIdle(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateWalk = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t5 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t5->Init = ([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)1809, __t6, [__t6]() -> void { __t6->InitWalk(); }); }())); return __t5; }());
    stateWalk->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(([&]() { auto __t7 = this; return ::System::Delegate<void()>::Method((intptr_t)1810, __t7, [__t7]() -> void { __t7->ChangeState(); }); }()), 1500, 3000)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateRun = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t8 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t8->Init = ([&]() { auto __t9 = this; return ::System::Delegate<void()>::Method((intptr_t)1811, __t9, [__t9]() -> void { __t9->InitRun(); }); }())); return __t8; }());
    stateRun->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(([&]() { auto __t10 = this; return ::System::Delegate<void()>::Method((intptr_t)1810, __t10, [__t10]() -> void { __t10->ChangeState(); }); }()), 1500, 2500)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateShake = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t11 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t11->Init = ([&]() { auto __t12 = this; return ::System::Delegate<void()>::Method((intptr_t)1812, __t12, [__t12]() -> void { __t12->InitShake(); }); }())); return __t11; }());
    stateShake->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(1500, ([&]() { auto __t13 = this; return ::System::Delegate<void(double)>::Method((intptr_t)1813, __t13, [__t13](double __a0) -> void { __t13->ShakeTick(__a0); }); }()), ([&]() { auto __t14 = this; return ::System::Delegate<void()>::Method((intptr_t)1814, __t14, [__t14]() -> void { __t14->ShakeEnd(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateAttack = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t16 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t15 = this; return ::System::Delegate<void()>::Method((intptr_t)1815, __t15, [__t15]() -> void { __t15->UpdateAttack(); }); }())); (__t16->Init = ([&]() { auto __t17 = this; return ::System::Delegate<void()>::Method((intptr_t)1816, __t17, [__t17]() -> void { __t17->InitAttack(); }); }())); return __t16; }());
    stateAttack->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((this->_attackAbortTrigger = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(65, static_cast<::System::Delegate<void(double)>*>(nullptr), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(2422), false);
            return;
        }), false))));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateAttackReturn = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t19 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t18 = this; return ::System::Delegate<void()>::Method((intptr_t)1817, __t18, [__t18]() -> void { __t18->UpdateAttackRevert(); }); }())); (__t19->Init = ([&]() { auto __t20 = this; return ::System::Delegate<void()>::Method((intptr_t)1818, __t20, [__t20]() -> void { __t20->InitAttackReturn(); }); }())); return __t19; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateWait = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateEye0 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateEye0->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(1000, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t21 = this; return ::System::Delegate<void()>::Method((intptr_t)1819, __t21, [__t21]() -> void { __t21->ToEye1(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateEye1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateEye1->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(400, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t22 = this; return ::System::Delegate<void()>::Method((intptr_t)1820, __t22, [__t22]() -> void { __t22->ToEye2(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateEye2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateEye2->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(350, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t23 = this; return ::System::Delegate<void()>::Method((intptr_t)1821, __t23, [__t23]() -> void { __t23->ToEye3(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateEye3 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateEye3->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(1000, static_cast<::System::Delegate<void(double)>*>(nullptr), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(232), false);
            return;
        }), true)));
    this->_aiComponent->States->Add(__S(96), stateIdle);
    this->_aiComponent->States->Add(__S(232), stateWalk);
    this->_aiComponent->States->Add(__S(196), stateRun);
    this->_aiComponent->States->Add(__S(2423), stateShake);
    this->_aiComponent->States->Add(__S(236), stateAttack);
    this->_aiComponent->States->Add(__S(2422), stateAttackReturn);
    this->_aiComponent->States->Add(__S(1018), stateWait);
    this->_aiComponent->States->Add(__S(2424), stateEye0);
    this->_aiComponent->States->Add(__S(2425), stateEye1);
    this->_aiComponent->States->Add(__S(2426), stateEye2);
    this->_aiComponent->States->Add(__S(2427), stateEye3);
    (this->_aiDamageState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState* { auto __t24 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, this->_aiComponent, this->_sprite, this->_lives, 0, false, false, 396); (__t24->BossHitSound = true); (__t24->HitMultiplierX = 0.0f); (__t24->HitMultiplierY = 0.0f); (__t24->ExplosionOffsetY = 8); return __t24; }()));
    this->_aiDamageState->AddBossDamageState(([&]() { auto __t25 = this; return ::System::Delegate<void()>::Method((intptr_t)1822, __t25, [__t25]() -> void { __t25->OnDeath(); }); }()));
    this->_aiComponent->ChangeState(__S(96), false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageCollider = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -14.0f, -14.0f, 0.0f, 28.0f, 14.0f, 8.0f, false);
    ([&]() { auto __t26 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t27 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent* { auto __t28 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageCollider, ::ProjectZ::InGame::Things::HitType::Enemy, 4); (__t28->OnDamagedPlayer = ([&]() { auto __t29 = this; return ::System::Delegate<void()>::Method((intptr_t)1823, __t29, [__t29]() -> void { __t29->OnDamagedPlayer(); }); }())); return __t28; }()))); this->AddComponent(__t26, __t27); }());
    ([&]() { auto __t30 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t31 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_pushComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(this->_body->BodyBox, ([&]() { auto __t32 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)1824, __t32, [__t32](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t32->OnPush(__a0, __a1); }); }())))); this->AddComponent(__t30, __t31); }());
    ([&]() { auto __t33 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t34 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* { auto __t36 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(this->_body->BodyBox, ([&]() { auto __t35 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)1825, __t35, [__t35](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t35->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())); (__t36->ArrowMultiplier = true); (__t36->BombMultiplier = true); return __t36; }()))); this->AddComponent(__t33, __t34); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, this->_sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowCSpriteComponent>())->__ctor(this->_sprite)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::OcarinaListenerComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::OcarinaListenerComponent>())->__ctor_OcarinaPlayedTemplate(([&]() { auto __t37 = this; return ::System::Delegate<void(int32_t)>::Method((intptr_t)1826, __t37, [__t37](int32_t __a0) -> void { __t37->OnSongPlayed(__a0); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t38 = this; return ::System::Delegate<void()>::Method((intptr_t)1827, __t38, [__t38]() -> void { __t38->Update(); }); }()))));
    this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossGohma::OnKeyChange() -> void {
    (this->_bossState = ::ProjectZ::Game1::GameManager->SaveManager->GetInt_s_i(this->_saveKey, 0));
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossGohma::OnSongPlayed(int32_t songIndex) -> void {
    if (((songIndex != 1) && (!this->_isDying)))
    {
        this->ToEye0();
        (this->_usedOcarina = true);
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossGohma::OnDamagedPlayer() -> void {
    ::ProjectZ::Game1::GameManager->SaveManager->SetString(::System::String::Concat(this->_saveKey, __S(2420)), __S(73));
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossGohma::Update() -> void {
    if (this->_isDying)
    {
        return;
    }
    if (((!this->_initialized) && this->get__playerInField()))
    {
        if ((::ProjectZ::Game1::AudioManager->GetCurrentMusic() != 79))
        {
            ::ProjectZ::Game1::AudioManager->SetMusicFadeTransition(79, 2, 350.0f);
        }
        this->_aiComponent->ChangeState(__S(232), false);
        (this->_hitComponent->IsActive = true);
        (this->_initialized = true);
    }
    else
    {
        if ((this->_initialized && (!this->get__playerInField())))
        {
            ::ProjectZ::Game1::AudioManager->SetMusicFadeTransition(-1, 2, 350.0f);
            this->_animator->Play_s(__S(226));
            (this->_animator->SpeedMultiplier = 1.0f);
            this->_aiComponent->ChangeState(__S(96), false);
            (this->_aiDamageState->CurrentLives = this->_lives);
            (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
            (this->_hitComponent->IsActive = false);
            (this->_initialized = false);
            if ((!::ProjectZ::InGame::Map::Camera::get_ClassicMode()))
            {
                ::ProjectZ::InGame::GameObjects::Effects::ObjAnimator* anim = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_s_s_b(this->Map, static_cast<int32_t>(this->EntityPosition->get_X()), (static_cast<int32_t>(this->EntityPosition->get_Y()) - 8), ::ProjectZ::InGame::Things::Values::LayerTop, __S(195), __S(196), true);
                this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(anim));
                (anim->Animator->SpeedMultiplier = 1.75f);
                ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1080), true, 1.0f, 0.0f, false, 0.0f);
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

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossGohma::ChangeState() -> void {
    (this->_animator->SpeedMultiplier = 1.0f);
    bool changeState = ((::ProjectZ::Game1::RandomNumber->Next(0, 4) < 3) && ((::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position()).Y < ((this->EntityPosition->get_Position()).Y + 40.0f)));
    if (changeState)
    {
        if ((::ProjectZ::Game1::RandomNumber->Next(0, 2) == 0))
        {
            this->_aiComponent->ChangeState(__S(2423), false);
        }
        else
        {
            this->ToEye0();
        }
    }
    else
    {
        this->_aiComponent->ChangeState(__S(232), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossGohma::UpdateIdle() -> void {
    if (this->get__playerInField())
    {
        this->_aiComponent->ChangeState(__S(232), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossGohma::ToEye0() -> void {
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    this->_animator->Play_s(__S(226));
    this->_aiComponent->ChangeState(__S(2424), false);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossGohma::ToEye1() -> void {
    this->_animator->Play_s(__S(769));
    this->_aiComponent->ChangeState(__S(2425), false);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossGohma::ToEye2() -> void {
    ::ProjectZ::InGame::GameObjects::Enemies::EnemyFireball* fireball = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Enemies::EnemyFireball>())->__ctor(this->Map, static_cast<int32_t>(this->EntityPosition->get_X()), (static_cast<int32_t>(this->EntityPosition->get_Y()) - 8), 1.25f, true, 0.0);
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(fireball));
    (fireball->OnHitPlayer = ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            ::ProjectZ::Game1::GameManager->SaveManager->SetString(::System::String::Concat(this->_saveKey, __S(2420)), __S(73));
            return;
        }));
    this->_aiComponent->ChangeState(__S(2426), false);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossGohma::ToEye3() -> void {
    this->_animator->Play_s(__S(226));
    this->_aiComponent->ChangeState(__S(2427), false);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossGohma::InitWalk() -> void {
    int32_t direction = (-1 + (::ProjectZ::Game1::RandomNumber->Next(0, 2) * 2));
    (this->_body->VelocityTarget = (::Microsoft::Xna::Framework::Vector2(static_cast<float>(direction), 0.0f) * 1.0f));
    this->_animator->Play_s(__S(232));
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossGohma::InitRun() -> void {
    int32_t direction = (-1 + (::ProjectZ::Game1::RandomNumber->Next(0, 2) * 2));
    (this->_body->VelocityTarget = (::Microsoft::Xna::Framework::Vector2(static_cast<float>(direction), 0.0f) * 1.5f));
    this->_animator->Play_s(__S(232));
    (this->_animator->SpeedMultiplier = 1.5f);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossGohma::InitShake() -> void {
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossGohma::ShakeTick(double counter) -> void {
    ((this->_animationComponent->SpriteOffset).X = ::System::MathF::Sin((3.1415927f * (((1500.0f - static_cast<float>(counter)) / 1000.0f) * 12.0f))));
    this->_animationComponent->UpdateSprite();
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossGohma::ShakeEnd() -> void {
    ((this->_animationComponent->SpriteOffset).X = 0.0f);
    ::Microsoft::Xna::Framework::Vector2 playerDirection = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - this->EntityPosition->get_Position());
    if (((playerDirection).Y < 0.0f))
    {
        this->_aiComponent->ChangeState(__S(196), false);
    }
    else
    {
        this->_aiComponent->ChangeState(__S(236), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossGohma::InitAttack() -> void {
    (this->_attackStartPosition = this->EntityPosition->get_Position());
    (this->_attackTargetPosition = (this->EntityPosition->get_Position() + ::Microsoft::Xna::Framework::Vector2(0.0f, static_cast<float>(((this->_bossState == 1) ? 45 : 25)))));
    ::Microsoft::Xna::Framework::Vector2 playerDirection = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - this->EntityPosition->get_Position());
    int32_t offset = 44;
    if ((((playerDirection).X < -22.0f) && ((this->_body->FieldRectangle).get_Left() <= (((this->EntityPosition->get_Position()).X - 14.0f) - static_cast<float>(offset)))))
    {
        ((this->_attackTargetPosition).X -= static_cast<float>(offset));
    }
    if ((((playerDirection).X > 22.0f) && ((((this->EntityPosition->get_Position()).X + 14.0f) + static_cast<float>(offset)) <= (this->_body->FieldRectangle).get_Right())))
    {
        ((this->_attackTargetPosition).X += static_cast<float>(offset));
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossGohma::UpdateAttack() -> void {
    ::Microsoft::Xna::Framework::Vector2 targetDirection = (this->_attackTargetPosition - this->EntityPosition->get_Position());
    float offset = (1.5f * ::ProjectZ::Game1::TimeMultiplier);
    if (((targetDirection).Length() <= offset))
    {
        this->EntityPosition->Set_Vector2(this->_attackTargetPosition);
        this->_aiComponent->ChangeState(__S(2422), false);
        ((this->_attackStartPosition).X = (this->_attackTargetPosition).X);
    }
    else
    {
        (targetDirection).Normalize();
        this->EntityPosition->Move((targetDirection * 1.5f));
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossGohma::InitAttackReturn() -> void {
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(947), true, 1.0f, 0.0f, false, 0.0f);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossGohma::UpdateAttackRevert() -> void {
    ::Microsoft::Xna::Framework::Vector2 targetDirection = (this->_attackStartPosition - this->EntityPosition->get_Position());
    float offset = (1.0f * ::ProjectZ::Game1::TimeMultiplier);
    if (((targetDirection).Length() <= offset))
    {
        this->EntityPosition->Set_Vector2(this->_attackStartPosition);
        this->_aiComponent->ChangeState(__S(232), false);
    }
    else
    {
        (targetDirection).Normalize();
        this->EntityPosition->Move((targetDirection * 1.0f));
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossGohma::OnDeath() -> void {
    if ((!::ProjectZ::InGame::Things::GameSettings::NoHeartDrops))
    {
        this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjItem>())->__ctor_Map_i_i_s_s_s_s_b(this->Map, (static_cast<int32_t>(this->EntityPosition->get_X()) - 8), (static_cast<int32_t>(this->EntityPosition->get_Y()) - 16), __S(691), static_cast<::System::String*>(nullptr), __S(82), static_cast<::System::String*>(nullptr), false)));
    }
    ::ProjectZ::Game1::GameManager->SaveManager->SetInt(this->_saveKey, (this->_bossState + 1));
    if ((this->_bossState == 1))
    {
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_saveKey, __S(73));
        ::ProjectZ::Game1::AudioManager->SetMusicFadeTransition(-1, 2, 350.0f);
        bool failedAchievement = ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s_s(::System::String::Concat(this->_saveKey, __S(2420)), __S(7)), __S(73));
        if (((!failedAchievement) && this->_usedOcarina))
        {
            ::ProjectZ::InGame::SaveLoad::AchievementManager::Earn(67, true);
        }
        ::ProjectZ::Game1::GameManager->SaveManager->RemoveString(::System::String::Concat(this->_saveKey, __S(2420)));
    }
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossGohma::OnCollision(::ProjectZ::InGame::Things::Values_BodyCollision collision) -> void {
    ((this->_body->VelocityTarget).X = (-(this->_body->VelocityTarget).X));
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossGohma::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    if ((::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(236)) && (!this->_attackAbortTrigger->IsRunning())))
    {
        this->_attackAbortTrigger->OnInit();
        this->_attackAbortTrigger->Start();
    }
    return true;
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossGohma::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if (((((hitType & static_cast<::ProjectZ::InGame::Things::HitType>(116)) == static_cast<::ProjectZ::InGame::Things::HitType>(0)) || (!::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(2425)) && !::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(2426)))) || this->_aiDamageState->IsInDamageState()))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::RepellingParticle;
    }
    this->_aiDamageState->OnHit(gameObject, direction, hitType, damage, pieceOfPower);
    if ((hitType != ::ProjectZ::InGame::Things::HitType::Bow))
    {
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(::System::String::Concat(this->_saveKey, __S(2420)), __S(73));
    }
    if ((this->_aiDamageState->CurrentLives <= 0))
    {
        (this->_isDying = true);
        (this->_damageField->IsActive = false);
        (this->_hitComponent->IsActive = false);
        (this->_pushComponent->IsActive = false);
    }
    return ::ProjectZ::InGame::Things::Values_HitCollision::Enemy;
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossGohma::get__playerInField() -> bool {
    return (this->_fieldRectangle).Contains(::ProjectZ::InGame::Map::MapManager::ObjLink->get_CenterPosition());
}

// ---- ObjLetterGirl.cs
auto ::ProjectZ::InGame::GameObjects::NPCs::ObjLetterGirl::__ctor_0() -> ::ProjectZ::InGame::GameObjects::NPCs::ObjLetterGirl* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(2651));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjLetterGirl::__ctor_Map_i_i_s(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* dialogId) -> ::ProjectZ::InGame::GameObjects::NPCs::ObjLetterGirl* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-12, -24, 24, 40));
    (this->_dialogId = dialogId);
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(2652), false));
    this->_animator->Play_s(__S(96));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition);
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, sprite, ::Microsoft::Xna::Framework::Vector2::get_Zero());
    ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* body = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -8, -13, 16, 12, 8);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyCollisionComponent>())->__ctor(body, static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(278529))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::InteractComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::InteractComponent>())->__ctor((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, -7.0f, -10.0f, 14.0f, 24.0f, 8.0f), ([&]() { auto __t1 = this; return ::System::Delegate<bool()>::Method((intptr_t)2139, __t1, [__t1]() -> bool { return __t1->Interact(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t2 = this; return ::System::Delegate<void()>::Method((intptr_t)2140, __t2, [__t2]() -> void { __t2->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(body, sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent>())->__ctor(body, sprite)));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjLetterGirl::Update() -> void {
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

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjLetterGirl::Interact() -> bool {
    ::ProjectZ::Game1::GameManager->StartDialogPath(this->_dialogId);
    return true;
}

// ---- ObjMouse.cs
auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMouse::__ctor(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::NPCs::ObjMouse* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->SprEditorImage = ::ProjectZ::InGame::Graphics::Resources::SprNpCs);
    (this->EditorIconSource = ::Microsoft::Xna::Framework::Rectangle(63, 280, 15, 14));
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>(((posY + 8) + 4)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-9, -16, 18, 16));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -5, -8, 10, 8, 8); (__t1->MoveCollision = ([&]() { auto __t2 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)2197, __t2, [__t2](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t2->OnCollision(__a0); }); }())); (__t1->CollisionTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(137)); (__t1->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_i_i(posX, posY))); (__t1->DragAir = 0.85f); (__t1->Drag = 0.85f); (__t1->Gravity = -0.15f); return __t1; }()));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(2732), false));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition);
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, sprite, ::Microsoft::Xna::Framework::Vector2(-9.0f, static_cast<float>((-this->_animator->get_FrameHeight()))));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateIdle = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t3 = this; return ::System::Delegate<void()>::Method((intptr_t)2198, __t3, [__t3]() -> void { __t3->StateIdle(); }); }()));
    stateIdle->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((this->_hitCooldown = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerSwitch>())->__ctor(250))));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateWalking = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t5 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)2199, __t4, [__t4]() -> void { __t4->StateWalking(); }); }())); (__t5->Init = ([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)2200, __t6, [__t6]() -> void { __t6->InitWalk(); }); }())); return __t5; }());
    stateWalking->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(([&]() { auto __t7 = this; return ::System::Delegate<void()>::Method((intptr_t)2201, __t7, [__t7]() -> void { __t7->ToIdle(); }); }()), 750, 1500)));
    stateWalking->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((this->_changeDirectionSwitch = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerSwitch>())->__ctor(250))));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->States->Add(__S(96), stateIdle);
    this->_aiComponent->States->Add(__S(1049), stateWalking);
    this->_aiComponent->ChangeState(((::ProjectZ::Game1::RandomNumber->Next(0, 2) == 0) ? __S(96) : __S(1049)), false);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(this->_body->BodyBox, ([&]() { auto __t8 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)2202, __t8, [__t8](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t8->OnPush(__a0, __a1); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(this->_body->BodyBox, ([&]() { auto __t9 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)2203, __t9, [__t9](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t9->OnHit(__a0, __a1, __a2, __a3, __a4); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowCSpriteComponent>())->__ctor(sprite)));
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow>())->__ctor_Map_GameObject_i_s(map, static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(924));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMouse::ToIdle() -> void {
    this->_aiComponent->ChangeState(__S(96), false);
    ((this->_body->VelocityTarget).X = 0.0f);
    ((this->_body->VelocityTarget).Y = 0.0f);
    this->_animator->Play_s(::System::String::Concat(__S(1132), ::System::ToStr(this->_direction)));
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMouse::InitWalk() -> void {
    float rotation = (static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(0, 628)) / 100.0f);
    (this->_body->VelocityTarget = ((::Microsoft::Xna::Framework::Vector2(static_cast<float>(::System::Math::Sin(static_cast<double>(rotation))), static_cast<float>(::System::Math::Cos(static_cast<double>(rotation)))) * static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(25, 40))) / 50.0f));
    (this->_direction = (((this->_body->VelocityTarget).X < 0.0f) ? 0 : 1));
    this->_animator->Play_s(::System::String::Concat(__S(1044), ::System::ToStr(this->_direction)));
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMouse::StateIdle() -> void {
    if ((!this->_animator->IsPlaying))
    {
        this->_aiComponent->ChangeState(__S(1049), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMouse::StateWalking() -> void {
    if (this->_body->IsGrounded)
    {
        ((this->_body->Velocity).Z = 1.0f);
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMouse::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if (!::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(96)))
    {
        this->ToIdle();
    }
    if ((!this->_hitCooldown->State))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    this->_hitCooldown->Reset();
    ((this->_body->Velocity).X += ((direction).X * 4.0f));
    ((this->_body->Velocity).Y += ((direction).Y * 4.0f));
    return ::ProjectZ::InGame::Things::Values_HitCollision::Blocking;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMouse::OnCollision(::ProjectZ::InGame::Things::Values_BodyCollision moveCollision) -> void {
    if (!::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(1049)))
    {
        return;
    }
    if (::System::Obj_HasFlag(moveCollision, ::ProjectZ::InGame::Things::Values_BodyCollision::Horizontal))
    {
        if ((!this->_changeDirectionSwitch->State))
        {
            return;
        }
        this->_changeDirectionSwitch->Reset();
        ((this->_body->VelocityTarget).X *= -0.5f);
        (this->_direction = ((this->_direction + 1) % 2));
        this->_animator->Play_s(::System::String::Concat(__S(1044), ::System::ToStr(this->_direction)));
    }
    else
    {
        if (::System::Obj_HasFlag(moveCollision, ::ProjectZ::InGame::Things::Values_BodyCollision::Vertical))
        {
            ((this->_body->VelocityTarget).Y *= -0.5f);
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMouse::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    (this->_body->Velocity = (::Microsoft::Xna::Framework::Vector3((direction).X, (direction).Y, 0.0f) * 1.0f));
    if (::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(1049)))
    {
        return true;
    }
    this->_aiComponent->ChangeState(__S(1049), false);
    float offsetAngle = ::Microsoft::Xna::Framework::MathHelper::ToRadians(static_cast<float>((::ProjectZ::Game1::RandomNumber->Next(45, 85) * ((this->_direction * 2) - 1))));
    ::Microsoft::Xna::Framework::Vector2 newDirection = (::Microsoft::Xna::Framework::Vector2((((direction).X * static_cast<float>(::System::Math::Cos(static_cast<double>(offsetAngle)))) - ((direction).Y * static_cast<float>(::System::Math::Sin(static_cast<double>(offsetAngle))))), (((direction).X * static_cast<float>(::System::Math::Sin(static_cast<double>(offsetAngle)))) + ((direction).Y * static_cast<float>(::System::Math::Cos(static_cast<double>(offsetAngle)))))) * 0.5f);
    (this->_body->VelocityTarget = newDirection);
    (this->_direction = (((this->_body->VelocityTarget).X < 0.0f) ? 0 : 1));
    this->_animator->Play_s(::System::String::Concat(__S(1044), ::System::ToStr(this->_direction)));
    return true;
}

// ---- ObjAquaticPlant.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjAquaticPlant::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Things::ObjAquaticPlant* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1420));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjAquaticPlant::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Things::ObjAquaticPlant* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    ::Microsoft::Xna::Framework::Rectangle sourceTop = ::ProjectZ::InGame::Graphics::Resources::SourceRectangle(__S(1421));
    ::Microsoft::Xna::Framework::Rectangle sourceBottom = ::ProjectZ::InGame::Graphics::Resources::SourceRectangle(__S(1422));
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(0, 0, 16, 16));
    (this->_topPlant = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_Texture2D_CPosition_Rectangle_Vector2(::ProjectZ::InGame::Graphics::Resources::get_SprObjects(), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 1)), static_cast<float>(posY), 0.0f), sourceTop, ::Microsoft::Xna::Framework::Vector2::get_Zero()));
    (this->_bottomPlant = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_Texture2D_CPosition_Rectangle_Vector2(::ProjectZ::InGame::Graphics::Resources::get_SprObjects(), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 7)), static_cast<float>((posY + 10)), 0.0f), sourceBottom, ::Microsoft::Xna::Framework::Vector2::get_Zero()));
    (this->_counter = static_cast<double>(::ProjectZ::Game1::RandomNumber->Next(0, 450)));
    (this->_topLeafDivider = static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(350, 450)));
    (this->_bottomLeafDivider = static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(250, 350)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1421, __t1, [__t1]() -> void { __t1->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent>())->__ctor_DrawTemplate_i_CPosition(([&]() { auto __t2 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)1422, __t2, [__t2](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t2->Draw(__a0); }); }()), ::ProjectZ::InGame::Things::Values::LayerBottom, this->EntityPosition)));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjAquaticPlant::Update() -> void {
    (this->_counter += static_cast<double>(::ProjectZ::Game1::DeltaTime));
    ((this->_topPlant->DrawOffset).X = static_cast<float>(::System::Math::Sin((this->_counter / static_cast<double>(this->_topLeafDivider)))));
    ((this->_bottomPlant->DrawOffset).X = static_cast<float>(::System::Math::Sin((this->_counter / static_cast<double>(this->_bottomLeafDivider)))));
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjAquaticPlant::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    this->_topPlant->Draw(spriteBatch);
    this->_bottomPlant->Draw(spriteBatch);
}

// ---- ObjBook.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjBook::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Things::ObjBook* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1433));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjBook::__ctor_Map_i_i_s_s_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* strKey, ::System::String* dialogKey, int32_t spriteIndex) -> ::ProjectZ::InGame::GameObjects::Things::ObjBook* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -16, 16, 18));
    (this->_strKey = strKey);
    (this->_dialogKey = dialogKey);
    (this->_openBookKey = ::System::String::Concat(dialogKey, __S(1434)));
    (spriteIndex = ::Microsoft::Xna::Framework::MathHelper::Clamp(spriteIndex, 0, 3));
    if (((!::System::String::IsNullOrEmpty(this->_strKey)) && !::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(this->_strKey), __S(73))))
    {
        (this->EntityPosition->Z = 30.0f);
        (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(((-::ProjectZ::InGame::Things::Values::FieldWidth) / 2), -32, ::ProjectZ::InGame::Things::Values::FieldWidth, ::ProjectZ::InGame::Things::Values::FieldHeight));
    }
    else
    {
        (this->_hasFallen = true);
    }
    (this->_spriteBook = ::ProjectZ::InGame::Graphics::Resources::GetSprite(::System::String::Concat(__S(1435), ::System::ToStr(spriteIndex))));
    (this->_spriteBookOpen = ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(1436)));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_DictAtlasEntry_CPosition_Vector2(this->_spriteBook, this->EntityPosition, ::Microsoft::Xna::Framework::Vector2(-4.0f, -11.0f)));
    ::Microsoft::Xna::Framework::Rectangle tileRectangle = map->GetField_i_i(posX, posY);
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -4, -11, 8, 11, 8); (__t1->IsActive = false); (__t1->Gravity = -0.125f); (__t1->Bounciness = 0.45f); return __t1; }()));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* interactionBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -6.0f, -11.0f, 0.0f, 12.0f, 13.0f, 8.0f, false);
    if ((!this->_hasFallen))
    {
        ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hitBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_f_f_f_f_f_f((this->EntityPosition->get_X() + static_cast<float>((this->EntitySize).X)), (this->EntityPosition->get_Y() + static_cast<float>((this->EntitySize).Y)), 0.0f, static_cast<float>((this->EntitySize).Width), static_cast<float>((this->EntitySize).Height), 16.0f);
        this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hitBox, ([&]() { auto __t2 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)1447, __t2, [__t2](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t2->OnHit(__a0, __a1, __a2, __a3, __a4); }); }()))));
    }
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::InteractComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::InteractComponent>())->__ctor(interactionBox, ([&]() { auto __t3 = this; return ::System::Delegate<bool()>::Method((intptr_t)1448, __t3, [__t3]() -> bool { return __t3->OnInteract(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent>())->__ctor_KeyChangeTemplate(([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)1449, __t4, [__t4]() -> void { __t4->OnKeyChange(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent>())->__ctor(this->_sprite, ::ProjectZ::InGame::Things::Values::LayerBottom)));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjBook::OnKeyChange() -> void {
    ::System::String* keyState = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(this->_openBookKey);
    bool openBook = ::System::String::op_Equality(keyState, __S(73));
    this->_sprite->SetSprite((openBook ? this->_spriteBookOpen : this->_spriteBook));
    ((this->_sprite->DrawOffset).X = (static_cast<float>(((-(this->_sprite->SourceRectangle).Width) / 2)) * this->_sprite->Scale));
    ((this->_sprite->DrawOffset).Y = -11.0f);
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjBook::OnInteract() -> bool {
    ::ProjectZ::Game1::GameManager->StartDialogPath(this->_dialogKey);
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjBook::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if (this->_hasFallen)
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    if ((hitType == ::ProjectZ::InGame::Things::HitType::PegasusBootsPush))
    {
        this->StartFalling();
    }
    return ::ProjectZ::InGame::Things::Values_HitCollision::None;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjBook::StartFalling() -> void {
    (this->_hasFallen = true);
    (this->_body->IsActive = true);
    if ((!::System::String::IsNullOrEmpty(this->_strKey)))
    {
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_strKey, __S(73));
    }
}

// ---- ObjCandyGrabber.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjCandyGrabber::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Things::ObjCandyGrabber* {
    this->_collidingObjects = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->_grab2Count = 5000.0f;
    this->_currentState = ::ProjectZ::InGame::GameObjects::Things::ObjCandyGrabber_State::Idle;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1449));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjCandyGrabber::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Things::ObjCandyGrabber* {
    this->_collidingObjects = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->_grab2Count = 5000.0f;
    this->_currentState = ::ProjectZ::InGame::GameObjects::Things::ObjCandyGrabber_State::Idle;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>((posY + 38)), 0.0f));
    (this->_recTop = ::ProjectZ::InGame::Graphics::Resources::SourceRectangle(__S(1450)));
    (this->_recGrabberLeft = ::ProjectZ::InGame::Graphics::Resources::SourceRectangle(__S(1451)));
    (this->_recGrabberRight = ::ProjectZ::InGame::Graphics::Resources::SourceRectangle(__S(1452)));
    (this->_recGrabberLeftClosed = ::ProjectZ::InGame::Graphics::Resources::SourceRectangle(__S(1453)));
    (this->_recGrabberRightClosed = ::ProjectZ::InGame::Graphics::Resources::SourceRectangle(__S(1454)));
    (this->_recLine = ::ProjectZ::InGame::Graphics::Resources::SourceRectangle(__S(1455)));
    (this->_vecStart = ::Microsoft::Xna::Framework::Vector2(static_cast<float>(posX), static_cast<float>((posY + 38))));
    (this->_fieldRectangle = this->Map->GetField_i_i(posX, posY));
    ::Microsoft::Xna::Framework::Rectangle shadowSourceRectangle = ::Microsoft::Xna::Framework::Rectangle(0, 0, 65, 66);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent>())->__ctor_KeyChangeTemplate(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1478, __t1, [__t1]() -> void { __t1->OnKeyChange(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t2 = this; return ::System::Delegate<void()>::Method((intptr_t)1479, __t2, [__t2]() -> void { __t2->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent>())->__ctor_DrawTemplate_i_CPosition(([&]() { auto __t3 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)1480, __t3, [__t3](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t3->Draw(__a0); }); }()), ::ProjectZ::InGame::Things::Values::LayerPlayer, this->EntityPosition)));
    ([&]() { auto __t4 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index; auto __t5 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowSpriteComponent* { auto __t6 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowSpriteComponent>())->__ctor_CSprite_Texture2D_CPosition_Rectangle_Vector2_Nullablef_Nullablef(static_cast<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite*>(nullptr), ::ProjectZ::InGame::Graphics::Resources::SprShadow, this->EntityPosition, shadowSourceRectangle, ::Microsoft::Xna::Framework::Vector2(0.0f, -5.0f), ::System::Nullable<float>((float)(1.0f)), ::System::Nullable<float>((float)(0.0f))); (__t6->Width = 16.0f); (__t6->Height = 8.0f); return __t6; }())); this->AddComponent(__t4, __t5); }());
    ([&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow* { auto __t7 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow>())->__ctor_Map_GameObject_f_f_i_s(this->Map, static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), 0.0f, -14.0f, ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(839)); (__t7->ForceDraw = true); return __t7; }());
    this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjCandyGrabber::AddAlwaysAnimateToObjects() -> void {
    ::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>* objectList = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->Map->Objects->GetGameObjectsWithTag(objectList, static_cast<::ProjectZ::InGame::Things::Values_GameObjectTag>(192), (this->_fieldRectangle).X, (this->_fieldRectangle).Y, (this->_fieldRectangle).Width, (this->_fieldRectangle).Height);
    for (::ProjectZ::InGame::GameObjects::Base::GameObject* obj : ::System::iter(*(objectList)))
    {
        if ((((dynamic_cast<::ProjectZ::InGame::GameObjects::Things::ObjItem*>(obj) != nullptr) || (dynamic_cast<::ProjectZ::InGame::GameObjects::Things::ObjRollBand*>(obj) != nullptr))))
        {
            this->Map->Objects->RegisterAlwaysAnimateObject(obj);
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjCandyGrabber::Update() -> void {
    std::function<::ProjectZ::InGame::GameObjects::Things::ObjCandyGrabber_State()> HandleIdle;
    std::function<::ProjectZ::InGame::GameObjects::Things::ObjCandyGrabber_State()> HandleMoveX;
    std::function<::ProjectZ::InGame::GameObjects::Things::ObjCandyGrabber_State()> HandleIdleY;
    std::function<::ProjectZ::InGame::GameObjects::Things::ObjCandyGrabber_State()> HandleWaitY;
    std::function<::ProjectZ::InGame::GameObjects::Things::ObjCandyGrabber_State()> HandleMoveY;
    std::function<::ProjectZ::InGame::GameObjects::Things::ObjCandyGrabber_State()> HandleGrab0;
    std::function<::ProjectZ::InGame::GameObjects::Things::ObjCandyGrabber_State()> HandleGrab1;
    std::function<::ProjectZ::InGame::GameObjects::Things::ObjCandyGrabber_State()> HandleGrab2;
    std::function<::ProjectZ::InGame::GameObjects::Things::ObjCandyGrabber_State()> HandleGrab3;
    std::function<::ProjectZ::InGame::GameObjects::Things::ObjCandyGrabber_State()> HandleBackY;
    std::function<::ProjectZ::InGame::GameObjects::Things::ObjCandyGrabber_State()> HandleBackX;
    std::function<::ProjectZ::InGame::GameObjects::Things::ObjCandyGrabber_State()> HandleBackWait;
    std::function<::ProjectZ::InGame::GameObjects::Things::ObjCandyGrabber_State()> HandleResetClaw;
    HandleIdle = [&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjCandyGrabber_State
    {
        if (::ProjectZ::InGame::Controls::ControlHandler::TrendyButtonDown(::ProjectZ::InGame::Controls::ControlHandler::CancelButton))
        {
            this->StartGrabbing_0();
        }
        return this->_currentState;
    };
    HandleMoveX = [&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjCandyGrabber_State
    {
        if (((this->_marinGame || ::ProjectZ::InGame::Controls::ControlHandler::TrendyButtonDown(::ProjectZ::InGame::Controls::ControlHandler::CancelButton)) && (this->EntityPosition->get_X() < ((this->_vecStart).X + 112.0f))))
        {
            ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1456), false, 1.0f, 0.0f, false, 0.0f);
            this->EntityPosition->Move(::Microsoft::Xna::Framework::Vector2(0.25f, 0.0f));
            if ((this->EntityPosition->get_X() > ((this->_vecStart).X + 112.0f)))
            {
                this->EntityPosition->Set_Vector2(::Microsoft::Xna::Framework::Vector2(((this->_vecStart).X + 112.0f), this->EntityPosition->get_Y()));
            }
            return this->_currentState;
        }
        ::ProjectZ::Game1::AudioManager->StopSoundEffect(__S(1456));
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(__S(1457), __S(7));
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(__S(1458), __S(73));
        return (this->_marinGame ? ::ProjectZ::InGame::GameObjects::Things::ObjCandyGrabber_State::WaitY : ::ProjectZ::InGame::GameObjects::Things::ObjCandyGrabber_State::IdleY);
    };
    HandleIdleY = [&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjCandyGrabber_State
    {
        return (::ProjectZ::InGame::Controls::ControlHandler::TrendyButtonDown(::ProjectZ::InGame::Controls::ControlHandler::ConfirmButton) ? ::ProjectZ::InGame::GameObjects::Things::ObjCandyGrabber_State::MoveY : this->_currentState);
    };
    HandleWaitY = [&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjCandyGrabber_State
    {
        (this->_waitCounter += ::ProjectZ::Game1::DeltaTime);
        return ((this->_waitCounter > 1000.0f) ? ::ProjectZ::InGame::GameObjects::Things::ObjCandyGrabber_State::MoveY : this->_currentState);
    };
    HandleMoveY = [&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjCandyGrabber_State
    {
        if (((this->_marinGame || ::ProjectZ::InGame::Controls::ControlHandler::TrendyButtonDown(::ProjectZ::InGame::Controls::ControlHandler::ConfirmButton)) && (this->EntityPosition->get_Y() < ((this->_vecStart).Y + 64.0f))))
        {
            ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1456), false, 1.0f, 0.0f, false, 0.0f);
            this->EntityPosition->Move(::Microsoft::Xna::Framework::Vector2(0.0f, 0.25f));
            if ((this->EntityPosition->get_Y() > ((this->_vecStart).Y + 64.0f)))
            {
                this->EntityPosition->Set_Vector2(::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), ((this->_vecStart).Y + 64.0f)));
            }
            return this->_currentState;
        }
        ::ProjectZ::Game1::AudioManager->StopSoundEffect(__S(1456));
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(__S(1458), __S(7));
        (this->_waitCounter = 0.0f);
        return ::ProjectZ::InGame::GameObjects::Things::ObjCandyGrabber_State::Grab0;
    };
    HandleGrab0 = [&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjCandyGrabber_State
    {
        (this->_waitCounter += ::ProjectZ::Game1::DeltaTime);
        if ((this->_waitCounter > 1200.0f))
        {
            (this->_waitCounter = 0.0f);
            (this->_grab2Count = 0.0f);
            return ::ProjectZ::InGame::GameObjects::Things::ObjCandyGrabber_State::Grab1;
        }
        return this->_currentState;
    };
    HandleGrab1 = [&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjCandyGrabber_State
    {
        (this->_waitCounter += ::ProjectZ::Game1::DeltaTime);
        return ((this->_waitCounter > 1200.0f) ? ::ProjectZ::InGame::GameObjects::Things::ObjCandyGrabber_State::Grab2 : this->_currentState);
    };
    HandleGrab2 = [&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjCandyGrabber_State
    {
        (this->_grabState += (0.25f * ::ProjectZ::Game1::TimeMultiplier));
        if ((this->_grabState > 15.0f))
        {
            (this->_grabState = 15.0f);
            return ::ProjectZ::InGame::GameObjects::Things::ObjCandyGrabber_State::Grab3;
        }
        return this->_currentState;
    };
    HandleGrab3 = [&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjCandyGrabber_State
    {
        (this->_grab2Count += ::ProjectZ::Game1::DeltaTime);
        if ((this->_grab2Count > 500.0f))
        {
            (this->_grabState = 16.0f);
        }
        if ((this->_grab2Count > 2000.0f))
        {
            this->Grab();
        }
        if ((this->_grab2Count > 3000.0f))
        {
            return ::ProjectZ::InGame::GameObjects::Things::ObjCandyGrabber_State::BackY;
        }
        return this->_currentState;
    };
    HandleBackY = [&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjCandyGrabber_State
    {
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1456), false, 1.0f, 0.0f, false, 0.0f);
        (this->_grabState -= (0.25f * ::ProjectZ::Game1::TimeMultiplier));
        if ((this->_grabState < 0.0f))
        {
            (this->_grabState = 0.0f);
            return ::ProjectZ::InGame::GameObjects::Things::ObjCandyGrabber_State::BackX;
        }
        return this->_currentState;
    };
    HandleBackX = [&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjCandyGrabber_State
    {
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1456), false, 1.0f, 0.0f, false, 0.0f);
        ::Microsoft::Xna::Framework::Vector2 vecBack = (this->_vecStart - this->EntityPosition->get_Position());
        (vecBack).Normalize();
        this->EntityPosition->Move((vecBack * 0.5f));
        if (((this->EntityPosition->get_X() <= (this->_vecStart).X) && (this->EntityPosition->get_Y() <= (this->_vecStart).Y)))
        {
            ::ProjectZ::Game1::AudioManager->StopSoundEffect(__S(1456));
            (this->_waitCounter = 0.0f);
            this->EntityPosition->Set_Vector2(this->_vecStart);
            return ::ProjectZ::InGame::GameObjects::Things::ObjCandyGrabber_State::BackWait;
        }
        return this->_currentState;
    };
    HandleBackWait = [&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjCandyGrabber_State
    {
        (this->_waitCounter += ::ProjectZ::Game1::DeltaTime);
        if ((this->_waitCounter > 1500.0f))
        {
            (this->_grab2Count = 0.0f);
            this->EndGrabbing();
            (this->_waitCounter = 0.0f);
            return ::ProjectZ::InGame::GameObjects::Things::ObjCandyGrabber_State::ResetClaw;
        }
        return this->_currentState;
    };
    HandleResetClaw = [&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjCandyGrabber_State
    {
        (this->_waitCounter += ::ProjectZ::Game1::DeltaTime);
        if ((this->_waitCounter > 1500.0f))
        {
            this->ResetClaw();
            (this->_waitCounter = 0.0f);
            return ::ProjectZ::InGame::GameObjects::Things::ObjCandyGrabber_State::Idle;
        }
        return this->_currentState;
    };
    if ((!this->_alwaysAnimate))
    {
        this->AddAlwaysAnimateToObjects();
        (this->_alwaysAnimate = true);
    }
    (this->_blinkCount = ::System::fmod_((this->_blinkCount + ::ProjectZ::Game1::DeltaTime), 500.0f));
    (this->_grabberRectangle = ::ProjectZ::Base::Box((this->EntityPosition->get_X() + 6.0f), (this->EntityPosition->get_Y() - 3.0f), 0.0f, 4.0f, 4.0f, 2.0f));
    (this->_currentState = ([&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjCandyGrabber_State {  auto __t1 = this->_currentState; {  if ((__t1 == ::ProjectZ::InGame::GameObjects::Things::ObjCandyGrabber_State::Idle)) return HandleIdle(); } {  if ((__t1 == ::ProjectZ::InGame::GameObjects::Things::ObjCandyGrabber_State::MoveX)) return HandleMoveX(); } {  if ((__t1 == ::ProjectZ::InGame::GameObjects::Things::ObjCandyGrabber_State::IdleY)) return HandleIdleY(); } {  if ((__t1 == ::ProjectZ::InGame::GameObjects::Things::ObjCandyGrabber_State::WaitY)) return HandleWaitY(); } {  if ((__t1 == ::ProjectZ::InGame::GameObjects::Things::ObjCandyGrabber_State::MoveY)) return HandleMoveY(); } {  if ((__t1 == ::ProjectZ::InGame::GameObjects::Things::ObjCandyGrabber_State::Grab0)) return HandleGrab0(); } {  if ((__t1 == ::ProjectZ::InGame::GameObjects::Things::ObjCandyGrabber_State::Grab1)) return HandleGrab1(); } {  if ((__t1 == ::ProjectZ::InGame::GameObjects::Things::ObjCandyGrabber_State::Grab2)) return HandleGrab2(); } {  if ((__t1 == ::ProjectZ::InGame::GameObjects::Things::ObjCandyGrabber_State::Grab3)) return HandleGrab3(); } {  if ((__t1 == ::ProjectZ::InGame::GameObjects::Things::ObjCandyGrabber_State::BackY)) return HandleBackY(); } {  if ((__t1 == ::ProjectZ::InGame::GameObjects::Things::ObjCandyGrabber_State::BackX)) return HandleBackX(); } {  if ((__t1 == ::ProjectZ::InGame::GameObjects::Things::ObjCandyGrabber_State::BackWait)) return HandleBackWait(); } {  if ((__t1 == ::ProjectZ::InGame::GameObjects::Things::ObjCandyGrabber_State::ResetClaw)) return HandleResetClaw(); } {  if (true) return this->_currentState; } return ::System::switch_fail<::ProjectZ::InGame::GameObjects::Things::ObjCandyGrabber_State>(); }()));
    if (((this->_currentState != ::ProjectZ::InGame::GameObjects::Things::ObjCandyGrabber_State::Idle) && (static_cast<int32_t>(this->_currentState) < 5)))
    {
        ::ProjectZ::InGame::Map::MapManager::ObjLink->FreezePlayer();
    }
    this->UpdateItemPos();
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjCandyGrabber::OnKeyChange() -> void {
    ::System::String* strMarinGame = __S(1459);
    if (((!this->_marinGame) && ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s_s(strMarinGame, __S(7)), __S(73))))
    {
        ::ProjectZ::Game1::GameManager->SaveManager->RemoveString(strMarinGame);
        ::ProjectZ::InGame::SaveLoad::AchievementManager::Earn(51, true);
        (this->_marinGame = true);
        (this->_currentState = ::ProjectZ::InGame::GameObjects::Things::ObjCandyGrabber_State::MoveX);
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjCandyGrabber::StartGrabbing_0() -> void {
    if ((!::ProjectZ::Game1::GameManager->SaveManager->GetBool(__S(1460), false)))
    {
        return;
    }
    (::ProjectZ::InGame::Map::MapManager::ObjLink->Direction = 1);
    (::ProjectZ::InGame::Map::MapManager::ObjLink->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle);
    ::ProjectZ::InGame::Map::MapManager::ObjLink->FreezePlayer();
    ::ProjectZ::Game1::GameManager->SaveManager->SetString(__S(1461), __S(7));
    (this->_currentState = ::ProjectZ::InGame::GameObjects::Things::ObjCandyGrabber_State::MoveX);
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjCandyGrabber::Grab() -> void {
    if ((static_cast<::System::Object*>(this->_grabbedBody) != static_cast<::System::Object*>(nullptr)))
    {
        return;
    }
    this->_collidingObjects->Clear();
    this->Map->Objects->GetComponentList(this->_collidingObjects, static_cast<int32_t>((this->_grabberRectangle).get_Left()), static_cast<int32_t>((this->_grabberRectangle).get_Back()), static_cast<int32_t>((this->_grabberRectangle).Width), static_cast<int32_t>((this->_grabberRectangle).Height), ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Mask);
    for (::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject : ::System::iter(*(this->_collidingObjects)))
    {
        ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* objBody = ::System::cast<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>(gameObject->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index));
        if ((((dynamic_cast<::ProjectZ::InGame::GameObjects::Things::ObjItem*>(gameObject) != nullptr) || this->_marinGame) && (objBody->BodyBox->Box).Intersects(this->_grabberRectangle)))
        {
            ::ProjectZ::InGame::GameObjects::Things::ObjItem* objitem{};
            if ((((objitem = dynamic_cast<::ProjectZ::InGame::GameObjects::Things::ObjItem*>(gameObject)) != nullptr)))
            {
                if (::System::String::op_Equality(objitem->_itemName, __S(494)))
                {
                    ::ProjectZ::Game1::GameManager->SaveManager->SetString(__S(1462), __S(73));
                }
                else
                {
                    ::ProjectZ::Game1::GameManager->SaveManager->SetString(objitem->SaveKey, __S(73));
                }
            }
            this->StartGrabbing_BodyComponent(objBody);
            return;
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjCandyGrabber::StartGrabbing_BodyComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* body) -> void {
    (this->_grabbedBody = body);
    (this->_grabbedBody->AdditionalMovementVT = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_grabbedBody->IgnoresZ = true);
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1463), false, 1.0f, 0.0f, false, 0.0f);
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjCandyGrabber::UpdateItemPos() -> void {
    { auto __t1 = this->_grabbedBody; if (__t1 != nullptr) { __t1->Position->Set_Vector3(::Microsoft::Xna::Framework::Vector3((this->EntityPosition->get_X() + 8.0f), (this->EntityPosition->get_Y() + 0.001f), (13.0f - this->_grabState))); } };
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjCandyGrabber::EndGrabbing() -> void {
    if ((static_cast<::System::Object*>(this->_grabbedBody) == static_cast<::System::Object*>(nullptr)))
    {
        return;
    }
    (this->_grabbedBody->AdditionalMovementVT = ::Microsoft::Xna::Framework::Vector2(0.0f, 0.16666667f));
    (this->_grabbedBody->IgnoresZ = false);
    (this->_grabbedBody = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent*>(nullptr));
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjCandyGrabber::ResetClaw() -> void {
    (this->_grabState = 0.0f);
    (this->_grab2Count = 3.4028235E+38f);
    ::ProjectZ::Game1::GameManager->SaveManager->SetString(__S(1464), __S(7));
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjCandyGrabber::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::get_SprObjects(), ::Microsoft::Xna::Framework::Vector2((this->EntityPosition->get_Position()).X, ((this->EntityPosition->get_Position()).Y - 38.0f)), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(::Microsoft::Xna::Framework::Rectangle((this->_recTop).X, ((this->_recTop).Y + ((this->_blinkCount >= 250.0f) ? (this->_recTop).Height : 0)), (this->_recTop).Width, (this->_recTop).Height))), ::Microsoft::Xna::Framework::Color::get_White());
    spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::get_SprObjects(), ::Microsoft::Xna::Framework::Vector2((this->EntityPosition->get_X() + 6.0f), ((this->EntityPosition->get_Y() - 38.0f) + static_cast<float>((this->_recTop).Height))), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(::Microsoft::Xna::Framework::Rectangle((this->_recLine).X, (this->_recLine).Y, (this->_recLine).Width, static_cast<int32_t>(::System::Math::Ceiling(static_cast<double>(this->_grabState)))))), ::Microsoft::Xna::Framework::Color::get_White());
    spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::get_SprObjects(), ::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), (((this->EntityPosition->get_Y() - 38.0f) + static_cast<float>((this->_recTop).Height)) + this->_grabState)), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(((this->_grab2Count > 1000.0f) ? this->_recGrabberLeftClosed : this->_recGrabberLeft))), ::Microsoft::Xna::Framework::Color::get_White());
    spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::get_SprObjects(), ::Microsoft::Xna::Framework::Vector2((this->EntityPosition->get_X() + static_cast<float>((this->_recGrabberLeft).Width)), (((this->EntityPosition->get_Y() - 38.0f) + static_cast<float>((this->_recTop).Height)) + this->_grabState)), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(((this->_grab2Count > 2000.0f) ? this->_recGrabberRightClosed : this->_recGrabberRight))), ::Microsoft::Xna::Framework::Color::get_White());
}

// ---- ObjObjectSpawner.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjObjectSpawner::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Things::ObjObjectSpawner* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1605));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjObjectSpawner::__ctor_Map_i_i_s_s_s_s_b(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* strKey, ::System::String* strValue, ::System::String* strSpawnObjectId, ::System::String* strSpawnParameter, bool canDespawn) -> ::ProjectZ::InGame::GameObjects::Things::ObjObjectSpawner* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->_strKey = strKey);
    (this->_strValue = (::System::String::IsNullOrEmpty(strValue) ? __S(7) : strValue));
    (this->_strSpawnObjectId = strSpawnObjectId);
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
    (this->_canDespawn = canDespawn);
    (this->_objParameter = ::ProjectZ::InGame::SaveLoad::MapData::GetParameter(strSpawnObjectId, parameter));
    if ((static_cast<::System::Object*>(this->_objParameter) != static_cast<::System::Object*>(nullptr)))
    {
        (this->_objParameter->at(1) = ::System::box<int32_t>(posX));
        (this->_objParameter->at(2) = ::System::box<int32_t>(posY));
    }
    if (!::System::String::op_Equality(this->_strSpawnObjectId, static_cast<::System::String*>(nullptr)))
    {
        (this->_spawnObject = ::ProjectZ::InGame::Map::ObjectManager::GetGameObject(map, this->_strSpawnObjectId, this->_objParameter));
    }
    if ((static_cast<::System::Object*>(this->_spawnObject) == static_cast<::System::Object*>(nullptr)))
    {
        (this->IsDead = true);
        return this;
    }
    ::ProjectZ::InGame::GameObjects::Things::ObjBush* bush{};
    if ((((bush = dynamic_cast<::ProjectZ::InGame::GameObjects::Things::ObjBush*>(this->_spawnObject)) != nullptr)))
    {
        (bush->NoRespawn = true);
    }
    ::ProjectZ::InGame::GameObjects::Things::ObjStone* stone{};
    if ((((stone = dynamic_cast<::ProjectZ::InGame::GameObjects::Things::ObjStone*>(this->_spawnObject)) != nullptr)))
    {
        (stone->NoRespawn = true);
    }
    ::ProjectZ::InGame::GameObjects::Things::ObjMoveStone* moveStone{};
    if ((((moveStone = dynamic_cast<::ProjectZ::InGame::GameObjects::Things::ObjMoveStone*>(this->_spawnObject)) != nullptr)))
    {
        (moveStone->NoRespawn = true);
    }
    if ((!::System::String::IsNullOrEmpty(this->_strKey)))
    {
        this->_spawnObject->set_IsActive(false);
        this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent>())->__ctor_KeyChangeTemplate(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1607, __t1, [__t1]() -> void { __t1->KeyChanged(); }); }()))));
    }
    this->Map->Objects->SpawnObject_GameObject(this->_spawnObject);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t2 = this; return ::System::Delegate<void()>::Method((intptr_t)1608, __t2, [__t2]() -> void { __t2->Update(); }); }()))));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjObjectSpawner::Update() -> void {
    if ((((!this->_fixDuplicate) && ::System::String::op_Equality(this->_strKey, __S(1606))) && ::System::String::op_Equality(this->_strValue, __S(466))))
    {
        ::System::String* value = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s_s(this->_strKey, __S(7));
        if (!::System::String::op_Equality(value, this->_strValue))
        {
            ::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>* objects = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
            this->Map->Objects->GetComponentList(objects, (static_cast<int32_t>(this->_spawnObject->EntityPosition->get_X()) - 8), (static_cast<int32_t>(this->_spawnObject->EntityPosition->get_Y()) - 8), 16, 16, ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Mask);
            for (::ProjectZ::InGame::GameObjects::Base::GameObject* obj : ::System::iter(*(objects)))
            {
                ::ProjectZ::InGame::GameObjects::NPCs::ObjPersonNew* person{};
                if (((((person = dynamic_cast<::ProjectZ::InGame::GameObjects::NPCs::ObjPersonNew*>(obj)) != nullptr)) && (!::System::Object::ReferenceEquals(static_cast<::System::Object*>(person), static_cast<::System::Object*>(this->_spawnObject)))))
                {
                    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(person));
                    (this->_fixDuplicate = true);
                }
            }
        }
    }
    else
    {
        if ((!this->_fixDuplicate))
        {
            (this->_fixDuplicate = true);
        }
    }
    if (this->_fixDuplicate)
    {
        this->RemoveComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index);
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjObjectSpawner::KeyChanged() -> void {
    ::System::String* value = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s_s(this->_strKey, __S(7));
    if (((!this->_isSpawned) && ::System::String::op_Equality(value, this->_strValue)))
    {
        this->_spawnObject->set_IsActive(true);
        (this->_isSpawned = true);
        if ((!this->_canDespawn))
        {
            this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
        }
    }
    else
    {
        if ((this->_isSpawned && !::System::String::op_Equality(value, this->_strValue)))
        {
            if (this->_canDespawn)
            {
                this->_spawnObject->set_IsActive(false);
            }
            else
            {
                this->Map->Objects->DeleteObjects->Add(this->_spawnObject);
            }
            (this->_isSpawned = false);
        }
    }
}

// ---- ObjSmallStone.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjSmallStone::__ctor(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, int32_t posZ, ::Microsoft::Xna::Framework::Vector3 velocity, bool flipSprite, int32_t despawnTime) -> ::ProjectZ::InGame::GameObjects::Things::ObjSmallStone* {
    this->_fadeOutTime = 75;
    this->_despawnTime = 150;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->FreezePersist = true);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>((posY + 8)), static_cast<float>(posZ)));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-4, -24, 8, 24));
    if ((despawnTime > 0))
    {
        (this->_despawnTime = despawnTime);
    }
    else
    {
        (this->_despawnTime = ::ProjectZ::Game1::RandomNumber->Next(225, 275));
    }
    (this->_bodyComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -4, -8, 8, 8, 8); (__t1->CollisionTypes = ::ProjectZ::InGame::Things::Values_CollisionTypes::None); (__t1->Bounciness = 0.75f); (__t1->Gravity = -0.15f); (__t1->Gravity2D = 0.1f); (__t1->Drag = 0.5f); (__t1->DragAir = 1.0f); (__t1->MaxJumpHeight = 8.0f); (__t1->IsGrounded = false); (__t1->Velocity = velocity); (__t1->MoveCollision = ([&]() { auto __t2 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)1652, __t2, [__t2](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t2->OnCollision(__a0); }); }())); return __t1; }()));
    (this->_blueStone = (posZ > 32));
    ::Microsoft::Xna::Framework::Rectangle sourceRectangle = ::ProjectZ::InGame::Graphics::Resources::SourceRectangle((this->_blueStone ? __S(1634) : __S(1635)));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_Texture2D_CPosition_Rectangle_Vector2(::ProjectZ::InGame::Graphics::Resources::get_SprObjects(), this->EntityPosition, sourceRectangle, ::Microsoft::Xna::Framework::Vector2(-4.0f, -8.0f)));
    (this->_sprite->Color = ::Microsoft::Xna::Framework::Color::get_White());
    (this->_sprite->SpriteEffect = (flipSprite ? static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(1) : static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_bodyComponent));
    if (this->_blueStone)
    {
        this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t3 = this; return ::System::Delegate<void()>::Method((intptr_t)1653, __t3, [__t3]() -> void { __t3->UpdateBounceDespawn(); }); }()))));
    }
    else
    {
        this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)1654, __t4, [__t4]() -> void { __t4->Update(); }); }()))));
    }
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent>())->__ctor(this->_sprite, (this->_blueStone ? ::ProjectZ::InGame::Things::Values::LayerPlayer : ::ProjectZ::InGame::Things::Values::LayerTop))));
    ([&]() { auto __t5 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index; auto __t6 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_shadowComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent>())->__ctor(this->_bodyComponent, this->_sprite))); this->AddComponent(__t5, __t6); }());
    map->Objects->RegisterFreezePersistObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjSmallStone::OnCollision(::ProjectZ::InGame::Things::Values_BodyCollision collision) -> void {
    if ((this->_blueStone && ((collision & ::ProjectZ::InGame::Things::Values_BodyCollision::Floor) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0))))
    {
        ((this->_bodyComponent->Velocity).X = ((static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(0, 11)) / 5.0f) - 1.0f));
        ((this->_bodyComponent->Velocity).Y = ((static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(0, 11)) / 5.0f) - 1.0f));
        if (((this->_bodyComponent->Velocity).Z > 2.0f))
        {
            ((this->_bodyComponent->Velocity).Z = 2.0f);
        }
    }
    if (((collision & ::ProjectZ::InGame::Things::Values_BodyCollision::Horizontal) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)))
    {
        ((this->_bodyComponent->Velocity).X = ((-(this->_bodyComponent->Velocity).X) * 0.25f));
    }
    if (((collision & ::ProjectZ::InGame::Things::Values_BodyCollision::Vertical) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)))
    {
        ((this->_bodyComponent->Velocity).Y = ((-(this->_bodyComponent->Velocity).Y) * 0.25f));
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjSmallStone::UpdateBounceDespawn() -> void {
    if ((((this->_bodyComponent->Velocity).Z == 0.0f) && this->_bodyComponent->IsGrounded))
    {
        this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjSmallStone::Update() -> void {
    (this->_despawnCounter += ::ProjectZ::Game1::DeltaTime);
    float transparency = (1.0f - ((this->_despawnCounter - static_cast<float>(this->_despawnTime)) / static_cast<float>(this->_fadeOutTime)));
    (this->_sprite->Color = (::Microsoft::Xna::Framework::Color::get_White() * transparency));
    (this->_shadowComponent->Transparency = transparency);
    if ((this->_despawnCounter >= static_cast<float>((this->_despawnTime + this->_fadeOutTime))))
    {
        this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    }
}

// ---- ObjZZZ.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjZZZ::__ctor(::ProjectZ::InGame::Map::Map* map, ::Microsoft::Xna::Framework::Vector2 position, ::Microsoft::Xna::Framework::Vector2 direction) -> ::ProjectZ::InGame::GameObjects::Things::ObjZZZ* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f((position).X, (position).Y, 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -8, 16, 16));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_s_CPosition(__S(1680), this->EntityPosition));
    (this->_direction = direction);
    (this->_dirOrthogonal = ::Microsoft::Xna::Framework::Vector2((this->_direction).Y, (-(this->_direction).X)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1693, __t1, [__t1]() -> void { __t1->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent>())->__ctor(this->_sprite, ::ProjectZ::InGame::Things::Values::LayerTop)));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjZZZ::Update() -> void {
    int32_t target = ((this->_moveCounter < 750.0f) ? 1 : 0);
    (this->_transparency = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::MoveToTarget_f_f_f(this->_transparency, static_cast<float>(target), (0.25f * ::ProjectZ::Game1::TimeMultiplier)));
    (this->_sprite->Color = (::Microsoft::Xna::Framework::Color::get_White() * this->_transparency));
    (this->_moveCounter += ::ProjectZ::Game1::DeltaTime);
    this->EntityPosition->Set_Vector2(((this->EntityPosition->get_Position() + ((this->_direction * 0.175f) * ::ProjectZ::Game1::TimeMultiplier)) + (((this->_dirOrthogonal * ::ProjectZ::Game1::TimeMultiplier) * 0.125f) * ::System::MathF::Sin((this->_moveCounter / 100.0f)))));
    if ((this->_moveCounter > 850.0f))
    {
        this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    }
}

// ---- MipChain.cs
auto ::ProjectZ::InGame::Graphics::MipChain::IsMipFile(::System::String* fileName) -> bool {
    return ::ProjectZ::InGame::Graphics::MipChain::MipFileRegex->IsMatch(fileName);
}

auto ::ProjectZ::InGame::Graphics::MipChain::TryLoad(::System::String* assetPath) -> ::Microsoft::Xna::Framework::Graphics::Texture2D* {
    if (((!::ProjectZ::InGame::Graphics::MipChain::Enabled) || (!assetPath->EndsWith(__S(58), static_cast<::System::StringComparison>(5)))))
    {
        return static_cast<::Microsoft::Xna::Framework::Graphics::Texture2D*>(nullptr);
    }
    ::System::String* basePath = assetPath->Substring(0, (assetPath->get_Length() - 4));
    if ((!::ProjectZ::InGame::Things::GameFS::Exists(::ProjectZ::InGame::Graphics::MipChain::LevelPath(basePath, 1))))
    {
        return static_cast<::Microsoft::Xna::Framework::Graphics::Texture2D*>(nullptr);
    }
    int32_t width{};
    int32_t height{};
    ::System::Array<uint8_t>* level0 = ::ProjectZ::InGame::Graphics::MipChain::Decode(assetPath, width, height);
    ::Microsoft::Xna::Framework::Graphics::Texture2D* texture = ::System::gc_new<::Microsoft::Xna::Framework::Graphics::Texture2D>(::ProjectZ::Game1::Graphics->get_GraphicsDevice(), width, height, true, static_cast<::Microsoft::Xna::Framework::Graphics::SurfaceFormat>(0));
    texture->SetData<uint8_t>(0, ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>{}, level0, 0, level0->get_Length());
    ::System::Array<uint8_t>* previous = level0;
    int32_t previousWidth = width;
    int32_t previousHeight = height;
    int32_t supplied = 0;
    {
        int32_t level = 1;
        for (; (level < texture->get_LevelCount()); (level++))
        {
            int32_t levelWidth = ::System::Math::Max(1, (width >> level));
            int32_t levelHeight = ::System::Math::Max(1, (height >> level));
            ::System::String* levelPath = ::ProjectZ::InGame::Graphics::MipChain::LevelPath(basePath, level);
            ::System::Array<uint8_t>* data = static_cast<::System::Array<uint8_t>*>(nullptr);
            if (::ProjectZ::InGame::Things::GameFS::Exists(levelPath))
            {
                int32_t fileWidth{};
                int32_t fileHeight{};
                ::System::Array<uint8_t>* decoded = ::ProjectZ::InGame::Graphics::MipChain::Decode(levelPath, fileWidth, fileHeight);
                if (((fileWidth == levelWidth) && (fileHeight == levelHeight)))
                {
                    (data = decoded);
                    (supplied++);
                }
                else
                {
                    ::System::Diagnostics::Debug::WriteLine(::System::String::Concat({__S(2930), levelPath, __S(2931), ::System::ToStr(fileWidth), __S(1359), ::System::ToStr(fileHeight), __S(2932), ::System::ToStr(level), __S(2933), ::System::ToStr(levelWidth), __S(1359), ::System::ToStr(levelHeight), __S(2934)}));
                }
            }
            (data != nullptr ? data : (data = ::ProjectZ::InGame::Graphics::MipChain::Downsample(previous, previousWidth, previousHeight, levelWidth, levelHeight)));
            texture->SetData<uint8_t>(level, ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>{}, data, 0, data->get_Length());
            (previous = data);
            (previousWidth = levelWidth);
            (previousHeight = levelHeight);
        }
    }
    ::System::Diagnostics::Debug::WriteLine(::System::String::Concat({__S(2930), assetPath, __S(61), ::System::ToStr(texture->get_LevelCount()), __S(2935), ::System::ToStr(supplied), __S(2936), ::System::ToStr(((texture->get_LevelCount() - 1) - supplied)), __S(2937)}));
    return texture;
}

auto ::ProjectZ::InGame::Graphics::MipChain::LevelPath(::System::String* basePath, int32_t level) -> ::System::String* {
    return ::System::String::Concat(::System::String::Concat(::System::String::Concat(basePath, __S(2938)), ::System::ToStr(level)), __S(58));
}

auto ::ProjectZ::InGame::Graphics::MipChain::Decode(::System::String* path, int32_t& width, int32_t& height) -> ::System::Array<uint8_t>* {
    auto pixels = ::System::gc_new<::System::Cell<::System::Array<uint8_t>*>>(static_cast<::System::Array<uint8_t>*>(nullptr));
    {
        ::System::IO::Stream* stream = ::ProjectZ::InGame::Things::GameFS::OpenReadAny(path);
        ::System::Finally __dispose_stream([&]{ if (stream) stream->Dispose(); });
        {
            {
                ::Microsoft::Xna::Framework::Graphics::Texture2D* decoded = ([&]() { auto __t1 = ::ProjectZ::Game1::Graphics->get_GraphicsDevice(); auto __t2 = stream; auto __t3 = ::System::Delegate<void(::System::Array<uint8_t>*)>::New({pixels}, [=](::System::Array<uint8_t>* data) -> void
                    {
                        ::Microsoft::Xna::Framework::Graphics::DefaultColorProcessors::ZeroTransparentPixels->Invoke(data);
                        (pixels->v = data);
                        return;
                    }); return ::Microsoft::Xna::Framework::Graphics::Texture2D::FromStream(__t1, __t2, __t3); }());
                ::System::Finally __dispose_decoded([&]{ if (decoded) decoded->Dispose(); });
                {
                    (width = decoded->get_Width());
                    (height = decoded->get_Height());
                }
            }
        }
    }
    return pixels->v;
}

auto ::ProjectZ::InGame::Graphics::MipChain::Downsample(::System::Array<uint8_t>* source, int32_t sourceWidth, int32_t sourceHeight, int32_t width, int32_t height) -> ::System::Array<uint8_t>* {
    ::System::Array<uint8_t>* result = ::System::Array<uint8_t>::New(((width * height) * 4));
    {
        int32_t y = 0;
        for (; (y < height); (y++))
        {
            int32_t y0 = ::System::Math::Min((y * 2), (sourceHeight - 1));
            int32_t y1 = ::System::Math::Min(((y * 2) + 1), (sourceHeight - 1));
            {
                int32_t x = 0;
                for (; (x < width); (x++))
                {
                    int32_t x0 = ::System::Math::Min((x * 2), (sourceWidth - 1));
                    int32_t x1 = ::System::Math::Min(((x * 2) + 1), (sourceWidth - 1));
                    int32_t r = 0;
                    int32_t g = 0;
                    int32_t b = 0;
                    int32_t a = 0;
                    ::ProjectZ::InGame::Graphics::MipChain::Accumulate(source, (((y0 * sourceWidth) + x0) * 4), r, g, b, a);
                    ::ProjectZ::InGame::Graphics::MipChain::Accumulate(source, (((y0 * sourceWidth) + x1) * 4), r, g, b, a);
                    ::ProjectZ::InGame::Graphics::MipChain::Accumulate(source, (((y1 * sourceWidth) + x0) * 4), r, g, b, a);
                    ::ProjectZ::InGame::Graphics::MipChain::Accumulate(source, (((y1 * sourceWidth) + x1) * 4), r, g, b, a);
                    int32_t offset = (((y * width) + x) * 4);
                    if ((a > 0))
                    {
                        (result->at(offset) = static_cast<uint8_t>(((r + (a / 2)) / a)));
                        (result->at((offset + 1)) = static_cast<uint8_t>(((g + (a / 2)) / a)));
                        (result->at((offset + 2)) = static_cast<uint8_t>(((b + (a / 2)) / a)));
                    }
                    (result->at((offset + 3)) = static_cast<uint8_t>(((a + 2) / 4)));
                }
            }
        }
    }
    return result;
}

auto ::ProjectZ::InGame::Graphics::MipChain::Accumulate(::System::Array<uint8_t>* data, int32_t index_, int32_t& r, int32_t& g, int32_t& b, int32_t& a) -> void {
    int32_t alpha = static_cast<int32_t>(data->at((index_ + 3)));
    (r += (static_cast<int32_t>(data->at(index_)) * alpha));
    (g += (static_cast<int32_t>(data->at((index_ + 1))) * alpha));
    (b += (static_cast<int32_t>(data->at((index_ + 2))) * alpha));
    (a += alpha);
}

// ---- FieldStates.cs
auto ::ProjectZ::InGame::Map::MapStates::GetLevel(::ProjectZ::InGame::Map::MapStates_FieldStates state) -> int32_t {
    if (((state & ::ProjectZ::InGame::Map::MapStates_FieldStates::Level1) != static_cast<::ProjectZ::InGame::Map::MapStates_FieldStates>(0)))
    {
        return 1;
    }
    if (((state & ::ProjectZ::InGame::Map::MapStates_FieldStates::Level2) != static_cast<::ProjectZ::InGame::Map::MapStates_FieldStates>(0)))
    {
        return 2;
    }
    return 0;
}

// ---- ObjectManager.cs
auto ::ProjectZ::InGame::Map::ObjectManager::__ctor(::ProjectZ::InGame::Map::Map* owner) -> ::ProjectZ::InGame::Map::ObjectManager* {
    this->ObjectList = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::GameObjectItem*>>();
    this->ObjectListB = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::GameObjectItem*>>();
    this->SpawnObjects = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->DeleteObjects = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->__p_AlwaysAnimateObjectsMain = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->__p_AlwaysAnimateObjectsTemp = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->_alwaysAnimateLock = ::System::gc_new<::System::Object>();
    this->_poolSpawnedObjects = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->_keyChangeListeners = ::System::gc_new<::System::Collections::Generic::List<::System::Delegate<void()>*>>();
    this->_updateGameObjects = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->_damageFieldObjects = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->_drawShadowObjects = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->_overlapObjects = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->_depthObjectList = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->_objectTypeList = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->_objectTagAllList = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->_collisionObjects = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->_collidingObjects = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->_lightObjectList = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->_carriableObjectList = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->_hittableObjectList = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->_pushableObjectList = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->_interactableObjectList = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->_scrollTileObjects = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->_updateGameObjectsSet = ::System::gc_new<::System::Collections::Generic::HashSet<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->_collidingObjectsSet = ::System::gc_new<::System::Collections::Generic::HashSet<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->_damageFieldObjectsSet = ::System::gc_new<::System::Collections::Generic::HashSet<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->_alwaysAnimateSet = ::System::gc_new<::System::Collections::Generic::HashSet<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->db_damageList = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->db_bodyList = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->db_gameObjectList = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->_freezePersistObjects = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    (this->Owner = owner);
    (this->_systemBody = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Systems::SystemBody>())->__ctor(this));
    (this->_systemSolids = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Systems::SystemSolids>())->__ctor());
    (this->_systemAi = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Systems::SystemAi>())->__ctor(this));
    (this->_systemAnimator = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Systems::SystemAnimation>())->__ctor(this));
    return this;
}

auto ::ProjectZ::InGame::Map::ObjectManager::GetMergedObjectLists() -> ::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::GameObjectItem*>* {
    ::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::GameObjectItem*>* objectList = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::GameObjectItem*>>();
    for (::ProjectZ::InGame::GameObjects::GameObjectItem* obj : ::System::iter(*(this->ObjectList)))
    {
        objectList->Add(obj);
    }
    for (::ProjectZ::InGame::GameObjects::GameObjectItem* obj : ::System::iter(*(this->ObjectListB)))
    {
        objectList->Add(obj);
    }
    return objectList;
}

// ============================================================================
// [perf-stream] Object streaming for big maps (the overworld).
//
// The PC game instantiates every object of a map at load (17k for the
// overworld, ~450k managed objects), which is most of the load time and of the
// collector's work on the 3DS. Only what is near the screen is ever updated,
// drawn or collided with (the systems query the pools by viewport), so the
// static, stateless scenery - colliders, deep water, synchronised animated
// tiles, plain sprites (trees, fences...), slow/current fields - is created
// only in a window around the camera and removed again far away from it.
// Bushes and grass (ObjBush) are streamed too: one cut is gone for the rest of
// the visit (the bush spawns its own ObjBushRespawner, which is not streamed),
// and the Grass field state that grass sets in its constructor is applied for
// the whole map at load. A streamed object that moved away from where it was
// created (a bush Link carries) is let go: it stays as a normal object.
// Enemy respawners are streamed with their current enemy (streamRespawnerEnemy).
// Everything else (enemies placed directly, NPCs, doors, items, key listeners,
// stones, music zones...) is still created at load and stays.
//
//  - cells of 80x64 px (half a room), by the object's map position;
//  - cells touching the viewport grown by 48 px are created immediately, the
//    rest of a one-room (160x128) margin at one cell per frame;
//  - a cell is removed once it is more than two rooms from the viewport;
//  - a streamed object the game itself removed or killed is never recreated,
//    and a cell holding a deactivated object is kept;
//  - map field states that such objects set in their constructor (deep water)
//    are applied for the whole map at load.
// Disabled in editor mode and with LADXHD_STREAM=0 (host).
namespace {
using ::ProjectZ::InGame::GameObjects::GameObjectItem;
using ::ProjectZ::InGame::GameObjects::Base::GameObject;
using ::ProjectZ::InGame::Map::ObjectManager;

constexpr int kStreamCellW = 80, kStreamCellH = 64;
constexpr int kStreamNowMargin = 48;                    // created the same frame
constexpr int kStreamLoadX = 160, kStreamLoadY = 128;   // created lazily
constexpr int kStreamDropX = 320, kStreamDropY = 256;   // removed beyond this
constexpr int kStreamMinItems = 3000;                   // smaller maps load everything

struct StreamItem {
    GameObjectItem* item;
    bool alt;
    bool gone;
    GameObject* live = nullptr;
    ::Microsoft::Xna::Framework::Vector2 livePos{};   // where `live` was created
    std::vector<GameObject*> children;
    int32_t refCount = 0;
};
struct StreamCell { std::vector<int32_t> items; bool loaded = false; };
struct StreamState {
    int nx = 0, ny = 0;
    std::vector<StreamItem> items;      // the items are kept alive by ObjectList / ObjectListB
    std::vector<StreamCell> cells;
    std::vector<int32_t> loadedCells;
    std::unordered_map<GameObject*, int32_t> liveToItem; // >=0: parent item idx; <0: -(itemIdx+1) child
    bool collecting = false;
    bool inStreamDrop = false;
};
std::unordered_map<ObjectManager*, StreamState>& streamStates() { static std::unordered_map<ObjectManager*, StreamState> m; return m; }

void __streamOnRemove(ObjectManager* om, GameObject* go) {
    auto it = streamStates().find(om);
    if (it == streamStates().end()) return;
    StreamState& st = it->second;
    if (st.inStreamDrop) return;
    auto lit = st.liveToItem.find(go);
    if (lit == st.liveToItem.end()) return;
    int32_t enc = lit->second;
    st.liveToItem.erase(lit);
    if (enc >= 0) {
        StreamItem& si = st.items[(size_t)enc];
        si.gone = true;
        si.live = nullptr;
    } else {
        StreamItem& si = st.items[(size_t)(-enc - 1)];
        for (size_t i = 0; i < si.children.size(); ++i) {
            if (si.children[i] == go) { si.children[i] = si.children.back(); si.children.pop_back(); break; }
        }
    }
}

bool streamEnabled() {
    if (::ProjectZ::Game1::EditorMode) return false;
#ifndef __3DS__
    static int on = -1;
    if (on < 0) { const char* e = std::getenv("LADXHD_STREAM"); on = (e && *e == '0') ? 0 : 1; }
    return on != 0;
#else
    return true;
#endif
}

// 0 = always loaded, 1 = streamed, 2 = streamed and sets the DeepWater field state,
// 3 = streamed and sets the Grass field state.
int streamKind(GameObjectItem* it) {
    using namespace ::ProjectZ::InGame::GameObjects;
    static std::unordered_map<::System::String*, int> byTemplate;   // template names are shared String objects per map file
    static ::System::Object* owner = nullptr;
    if (!it || !it->Index || !it->Parameter) return 0;
    ::ProjectZ::InGame::GameObjects::GameObjectTemplate* t = nullptr;
    if (!GameObjectTemplates::ObjectTemplates->TryGetValue(it->Index, t) || !t) return 0;
    ::System::Type* ty = t->ObjectType;
    int kind = 0;
    if (ty == ::System::TypeOf<Things::ObjEnemyRespawner>()) kind = 1;   // see streamRespawnerEnemy
    else if (ty == ::System::TypeOf<Things::ObjCollider>() || ty == ::System::TypeOf<Things::ObjSprite>() ||
        ty == ::System::TypeOf<Things::ObjSlow>() || ty == ::System::TypeOf<Things::ObjQuicksand>()) kind = 1;
    else if (ty == ::System::TypeOf<Things::ObjWaterDeep>()) kind = 2;
    else if (ty == ::System::TypeOf<Things::ObjBush>()) {
        // parameters: map, x, y, spawnItem, spriteId, hasCollider, drawShadow, setGrassField, ...
        ::System::Array<::System::Object*>* p = it->Parameter;
        bool grass = false;
        kind = (p->get_Length() > 7 && ::System::try_unbox<bool>(p->data[7], grass) && grass) ? 3 : 1;
    }
    else if (ty == ::System::TypeOf<Things::ObjAnimatedTile>()) {
        // only tiles animated from the global clock: they carry no state of their own
        ::System::Array<::System::Object*>* p = it->Parameter;
        bool sync = false;
        if (p->get_Length() > 6 && ::System::try_unbox<bool>(p->data[6], sync) && sync) kind = 1;
    }
    (void)byTemplate; (void)owner;
    return kind;
}

bool streamItemPos(GameObjectItem* it, int32_t& x, int32_t& y) {
    ::System::Array<::System::Object*>* p = it->Parameter;
    return p && p->get_Length() > 2 && ::System::try_unbox<int32_t>(p->data[1], x) && ::System::try_unbox<int32_t>(p->data[2], y);
}

void streamItemBounds(GameObjectItem* it, int32_t px, int32_t py, int32_t& x0, int32_t& y0, int32_t& x1, int32_t& y1) {
    using namespace ::ProjectZ::InGame::GameObjects;
    x0 = px; y0 = py; x1 = px + 16; y1 = py + 16;
    GameObjectTemplate* t = nullptr;
    if (!GameObjectTemplates::ObjectTemplates->TryGetValue(it->Index, t) || !t) return;
    ::System::Array<::System::Object*>* p = it->Parameter;
    if (!p) return;
    ::System::Type* ty = t->ObjectType;
    if (ty == ::System::TypeOf<Things::ObjSprite>()) {
        if (p->get_Length() >= 5) {
            auto* sid = dynamic_cast<::System::String*>(p->data[3]);
            ::Microsoft::Xna::Framework::Vector2 off{};
            if (sid && ::System::try_unbox<::Microsoft::Xna::Framework::Vector2>(p->data[4], off)) {
                if (auto* spr = ::ProjectZ::InGame::Graphics::Resources::GetSprite(sid)) {
                    int32_t ox = static_cast<int32_t>(static_cast<float>(px) + off.X - (spr->Origin).X);
                    int32_t oy = static_cast<int32_t>(static_cast<float>(py) + off.Y - (spr->Origin).Y);
                    x0 = std::min(x0, ox); y0 = std::min(y0, oy);
                    x1 = std::max(x1, ox + (spr->SourceRectangle).Width);
                    y1 = std::max(y1, oy + (spr->SourceRectangle).Height);
                }
            }
        }
    } else if (ty == ::System::TypeOf<Things::ObjCollider>()) {
        if (p->get_Length() >= 7) {
            if (auto* rects = dynamic_cast<::System::Array<::Microsoft::Xna::Framework::Rectangle>*>(p->data[6])) {
                for (int32_t i = 0; i < rects->get_Length(); ++i) {
                    const auto& r = rects->at(i);
                    x0 = std::min(x0, px + r.X); y0 = std::min(y0, py + r.Y);
                    x1 = std::max(x1, px + r.X + r.Width); y1 = std::max(y1, py + r.Y + r.Height);
                }
                return;
            }
        }
        if (p->get_Length() >= 6) {
            ::Microsoft::Xna::Framework::Rectangle r{};
            if (::System::try_unbox<::Microsoft::Xna::Framework::Rectangle>(p->data[5], r)) {
                x0 = std::min(x0, px + r.X); y0 = std::min(y0, py + r.Y);
                x1 = std::max(x1, px + r.X + r.Width); y1 = std::max(y1, py + r.Y + r.Height);
            }
        }
    }
}

void streamViewport(int& x, int& y, int& w, int& h) {
    float scale = ::ProjectZ::InGame::Map::MapManager::Camera->Scale;
    if (!(scale > 0.0f)) scale = 1.0f;
    x = static_cast<int32_t>((static_cast<float>((::ProjectZ::InGame::Map::MapManager::Camera->get_X() - (::ProjectZ::Game1::RenderWidth / 2))) / scale));
    y = static_cast<int32_t>((static_cast<float>((::ProjectZ::InGame::Map::MapManager::Camera->get_Y() - (::ProjectZ::Game1::RenderHeight / 2))) / scale));
    w = static_cast<int32_t>((static_cast<float>(::ProjectZ::Game1::RenderWidth) / scale));
    h = static_cast<int32_t>((static_cast<float>(::ProjectZ::Game1::RenderHeight) / scale));
}

void streamLoadCell(ObjectManager* om, StreamState& st, int32_t ci) {
    StreamCell& c = st.cells[(size_t)ci];
    if (c.loaded) return;
    c.loaded = true;
    st.loadedCells.push_back(ci);
    for (int32_t idx : c.items) {
        StreamItem& si = st.items[(size_t)idx];
        ++si.refCount;
        if (si.gone || si.live) continue;
        // Same steps as LoadObjects for one object: constructor, add to the map,
        // then the objects it spawned from its constructor, then Init.
        int32_t sp0 = om->SpawnObjects->get_Count();
        GameObject* go = ObjectManager::GetGameObject(om->Owner, si.item->Index, si.item->Parameter);
        if (go != nullptr && !go->IsDead) {
            om->AddObjectToMap(go, si.alt);
            si.live = go;
            if (go->EntityPosition) si.livePos = go->EntityPosition->_position;
            st.liveToItem[go] = idx;
        } else {
            si.gone = true;
        }
        int32_t sp1 = om->SpawnObjects->get_Count();
        for (int32_t k = sp0; k < sp1; k++) {
            GameObject* child = om->SpawnObjects->get_Item(k);
            if (child != nullptr && !child->IsDead) {
                om->AddObjectToMap(child, false);
                si.children.push_back(child);
                st.liveToItem[child] = -(idx + 1);
            }
        }
        if (sp1 > sp0) om->SpawnObjects->RemoveRange(sp0, sp1 - sp0);
        if (si.live) si.live->Init();
        auto kids = si.children;
        for (GameObject* ch : kids) ch->Init();
    }
}

// [perf-stream] Enemy respawners are streamed too. The enemy a respawner made last (in
// its constructor, or later from Update) goes with it when its cell is dropped, and a
// cell is never dropped while that enemy is alive near the screen (one chasing Link).
GameObject* streamRespawnerEnemy(ObjectManager* om, GameObject* live) {
    auto* r = dynamic_cast<::ProjectZ::InGame::GameObjects::Things::ObjEnemyRespawner*>(live);
    if (!r || !r->_gameObject) return nullptr;
    GameObject* en = r->_gameObject;
    return (en->Map == om->Owner && !en->IsDead) ? en : nullptr;
}

bool streamDropCell(ObjectManager* om, StreamState& st, int32_t ci) {
    StreamCell& c = st.cells[(size_t)ci];
    int vx = 0, vy = 0, vw = 0, vh = 0;
    streamViewport(vx, vy, vw, vh);
    for (int32_t idx : c.items) {
        StreamItem& si = st.items[(size_t)idx];
        if (si.refCount != 1) continue;
        if (si.live && si.live->EntityPosition) {
            // moved since it was created (carried, thrown...): no longer streamed, it lives on as is
            const auto& pos = si.live->EntityPosition->_position;
            if (std::fabs(pos.X - si.livePos.X) > 1.0f || std::fabs(pos.Y - si.livePos.Y) > 1.0f) {
                st.liveToItem.erase(si.live);
                si.live = nullptr;
                si.gone = true;
            }
        }
        if (si.live && si.live->Map == om->Owner && !si.live->IsDead && !si.live->get_IsActive()) return false;   // something switched it off: keep
        if (GameObject* en = si.live ? streamRespawnerEnemy(om, si.live) : nullptr) {
            if (en->EntityPosition) {
                const auto& ep = en->EntityPosition->_position;
                if (ep.X > vx - kStreamDropX && ep.X < vx + vw + kStreamDropX && ep.Y > vy - kStreamDropY && ep.Y < vy + vh + kStreamDropY) return false;
            }
        }
        for (GameObject* ch : si.children) {
            if (ch->Map == om->Owner && !ch->IsDead && !ch->get_IsActive()) return false;
        }
    }
    st.inStreamDrop = true;
    for (int32_t idx : c.items) {
        StreamItem& si = st.items[(size_t)idx];
        if (--si.refCount > 0) continue;
        if (si.live) {
            st.liveToItem.erase(si.live);
            if (GameObject* en = streamRespawnerEnemy(om, si.live)) {
                if (std::find(si.children.begin(), si.children.end(), en) == si.children.end()) {
                    st.liveToItem.erase(en);
                    om->RemoveObject(en);
                }
            }
            if (si.live->Map != om->Owner || si.live->IsDead) si.gone = true;
            else om->RemoveObject(si.live);
            si.live = nullptr;
        }
        for (GameObject* ch : si.children) {
            st.liveToItem.erase(ch);
            if (ch->Map == om->Owner && !ch->IsDead) om->RemoveObject(ch);
        }
        si.children.clear();
    }
    st.inStreamDrop = false;
    c.loaded = false;
    return true;
}
} // namespace

// Called at the top of ObjectManager::Update and once a map finished loading.
void __streamUpdate(::ProjectZ::InGame::Map::ObjectManager* om) {
    auto it = streamStates().find(om);
    if (it == streamStates().end() || !::ProjectZ::InGame::Map::MapManager::Camera) return;
    StreamState& st = it->second;
    if (st.collecting) return;
    int vx, vy, vw, vh;
    streamViewport(vx, vy, vw, vh);
    auto cellRange = [&](int mx, int my, int& x0, int& y0, int& x1, int& y1) {
        auto fl = [](int a, int b) { return a >= 0 ? a / b : -((-a + b - 1) / b); };
        x0 = std::max(0, fl(vx - mx, kStreamCellW)); y0 = std::max(0, fl(vy - my, kStreamCellH));
        x1 = std::min(st.nx - 1, fl(vx + vw + mx, kStreamCellW)); y1 = std::min(st.ny - 1, fl(vy + vh + my, kStreamCellH));
    };
    int x0, y0, x1, y1;
    // drop far cells (at most two per frame)
    cellRange(kStreamDropX, kStreamDropY, x0, y0, x1, y1);
    int dropped = 0;
    for (size_t i = 0; i < st.loadedCells.size() && dropped < 2;) {
        int32_t ci = st.loadedCells[i];
        int cx = ci % st.nx, cy = ci / st.nx;
        if ((cx < x0 || cx > x1 || cy < y0 || cy > y1) && streamDropCell(om, st, ci)) {
            st.loadedCells[i] = st.loadedCells.back(); st.loadedCells.pop_back(); dropped++;
        } else i++;
    }
    // everything on (or about to be on) screen
    cellRange(kStreamNowMargin, kStreamNowMargin, x0, y0, x1, y1);
    for (int cy = y0; cy <= y1; cy++) for (int cx = x0; cx <= x1; cx++) streamLoadCell(om, st, cy * st.nx + cx);
    // one more cell of the margin
    cellRange(kStreamLoadX, kStreamLoadY, x0, y0, x1, y1);
    for (int cy = y0; cy <= y1; cy++) for (int cx = x0; cx <= x1; cx++) {
        int32_t ci = cy * st.nx + cx;
        if (!st.cells[(size_t)ci].loaded && !st.cells[(size_t)ci].items.empty()) { streamLoadCell(om, st, ci); return; }
    }
}

void __streamForget(::ProjectZ::InGame::Map::ObjectManager* om) { streamStates().erase(om); }

// After LoadObjects outside editor mode: the item lists are only needed for the
// streamed objects from here on.
void __streamTrimItems(::ProjectZ::InGame::Map::ObjectManager* om) {
    auto it = streamStates().find(om);
    om->ObjectList->Clear();
    om->ObjectListB->Clear();
    if (it == streamStates().end()) return;
    for (auto& si : it->second.items) (si.alt ? om->ObjectListB : om->ObjectList)->Add(si.item);
}

// [perf-update] Objects carried from one map to the next (Link, followers and
// their parts such as the chain sprites) never go through RemoveObject on the
// map they leave, so their position keeps the old pools' "position changed"
// listeners. Through those delegates a single carried object kept the old
// pools - and with them every object of the previous map, ~500k objects for
// the overworld - alive for as long as it lived. The old pools are discarded
// here anyway; shrink them to one empty tile first so the stale listeners
// (which still run, clamped to that tile) no longer reference the old map's
// objects.
void __releaseDiscardedPools(::ProjectZ::InGame::Map::ObjectManager* om) {
    if (!om) return;
    __streamForget(om);
    if (om->_gameObjectPool) om->_gameObjectPool->__ctor(om->_gameObjectPool->Map, 1, 1, om->_gameObjectPool->TileWidth, om->_gameObjectPool->TileHeight);
    if (om->_drawPool) om->_drawPool->__ctor(1, 1, om->_drawPool->TileWidth, om->_drawPool->TileHeight);
    if (om->_drawPoolB) om->_drawPoolB->__ctor(1, 1, om->_drawPoolB->TileWidth, om->_drawPoolB->TileHeight);
}

auto ::ProjectZ::InGame::Map::ObjectManager::LoadObjects() -> void {
    __releaseDiscardedPools(this);
    using namespace ::System::gc;
    int64_t __t = nowUs();
    auto __lap = [&](int slot) { int64_t n = nowUs(); g_perfUs[slot] += n - __t; g_perfCount[slot]++; __t = n; };
    (this->_gameObjectPool = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Pools::ComponentPool>())->__ctor(this->Owner, this->Owner->get_MapWidth(), this->Owner->get_MapHeight(), 32, 32));
    (this->_drawPool = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Pools::ComponentDrawPool>())->__ctor(this->Owner->get_MapWidth(), this->Owner->get_MapHeight(), 32, 32));
    (this->_drawPoolB = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Pools::ComponentDrawPool>())->__ctor(this->Owner->get_MapWidth(), this->Owner->get_MapHeight(), 32, 32));
    (this->_systemAnimator->Pool = this->_gameObjectPool);
    (this->_systemAi->Pool = this->_gameObjectPool);
    (this->_systemBody->Pool = this->_gameObjectPool);
    (this->_systemSolids->Pool = this->_gameObjectPool);
    this->ClearPools();
    int32_t __done = 0, __inited = 0;
    // [perf-stream] set up streaming for big maps
    StreamState* __stream = nullptr;
    if (streamEnabled() && this->ObjectList->get_Count() + this->ObjectListB->get_Count() >= kStreamMinItems) {
        __stream = &streamStates()[this];
        *__stream = StreamState{};
        __stream->collecting = true;
        __stream->nx = (this->Owner->get_MapWidth() * 16 + kStreamCellW - 1) / kStreamCellW + 1;
        __stream->ny = (this->Owner->get_MapHeight() * 16 + kStreamCellH - 1) / kStreamCellH + 1;
        __stream->cells.resize((size_t)__stream->nx * (size_t)__stream->ny);
    }
    auto __streamTake = [&](::ProjectZ::InGame::GameObjects::GameObjectItem* item, bool alt) -> bool {
        if (!__stream) return false;
        int kind = streamKind(item);
        int32_t px = 0, py = 0;
        if (kind == 0 || !streamItemPos(item, px, py)) return false;
        if (kind == 2) this->Owner->AddFieldState(px / 16, py / 16, ::ProjectZ::InGame::Map::MapStates_FieldStates::DeepWater);
        if (kind == 3) this->Owner->SetFieldState(px / 16, py / 16, ::ProjectZ::InGame::Map::MapStates_FieldStates::Grass);
        int32_t bx0 = 0, by0 = 0, bx1 = 0, by1 = 0;
        streamItemBounds(item, px, py, bx0, by0, bx1, by1);
        int cx0 = std::min(std::max<int>(bx0, 0) / kStreamCellW, __stream->nx - 1);
        int cy0 = std::min(std::max<int>(by0, 0) / kStreamCellH, __stream->ny - 1);
        int cx1 = std::min(std::max<int>(bx1 - 1, 0) / kStreamCellW, __stream->nx - 1);
        int cy1 = std::min(std::max<int>(by1 - 1, 0) / kStreamCellH, __stream->ny - 1);
        int32_t idx = (int32_t)__stream->items.size();
        for (int cy = cy0; cy <= cy1; ++cy) {
            for (int cx = cx0; cx <= cx1; ++cx) {
                __stream->cells[(size_t)cy * (size_t)__stream->nx + (size_t)cx].items.push_back(idx);
            }
        }
        __stream->items.push_back(StreamItem{item, alt, false});
        return true;
    };
    const int32_t __total = this->ObjectList->get_Count() + this->ObjectListB->get_Count() + 1;
    // [maplod] tune word "maplodtypes": create time per object template, top 20 logged after the loop
    const bool __byType = ::plat::tune("maplodtypes");
    std::unordered_map<std::string, std::pair<int64_t, int>> __types;
    auto __typeAdd = [&](::ProjectZ::InGame::GameObjects::GameObjectItem* it, int64_t us) {
        auto& e = __types[it->Index ? it->Index->utf8() : std::string("?")]; e.first += us; e.second++;
    };
    __lap(kPerfPools);
    for (::ProjectZ::InGame::GameObjects::GameObjectItem* gameObj : ::System::iter(*(this->ObjectList)))
    {
        ::System::gc::safePoint({this, gameObj}); // 3DS: collect load garbage between objects
        if ((++__done & 31) == 0) ::dual::loadingTick(0.15f + 0.75f * (float)__done / (float)__total);
        __t = nowUs();
        if (__streamTake(gameObj, false)) continue;
        ::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject = ::ProjectZ::InGame::Map::ObjectManager::GetGameObject(this->Owner, gameObj->Index, gameObj->Parameter);
        if (nowUs() - __t > 30000) { char l[160]; std::snprintf(l, sizeof l, "[slowobj] %d ms %s", (int)((nowUs() - __t) / 1000), gameObj->Index ? gameObj->Index->utf8().c_str() : "?"); memLogLine(l); }
        if (__byType) __typeAdd(gameObj, nowUs() - __t);
        __lap(kPerfCreate);
        this->AddObjectToMap(gameObject, false);
        __lap(kPerfAddToMap);
    }
    for (::ProjectZ::InGame::GameObjects::GameObjectItem* gameObj : ::System::iter(*(this->ObjectListB)))
    {
        ::System::gc::safePoint({this, gameObj}); // 3DS: collect load garbage between objects
        if ((++__done & 31) == 0) ::dual::loadingTick(0.15f + 0.75f * (float)__done / (float)__total);
        __t = nowUs();
        if (__streamTake(gameObj, true)) continue;
        ::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject = ::ProjectZ::InGame::Map::ObjectManager::GetGameObject(this->Owner, gameObj->Index, gameObj->Parameter);
        if (nowUs() - __t > 30000) { char l[160]; std::snprintf(l, sizeof l, "[slowobj] %d ms %s", (int)((nowUs() - __t) / 1000), gameObj->Index ? gameObj->Index->utf8().c_str() : "?"); memLogLine(l); }
        if (__byType) __typeAdd(gameObj, nowUs() - __t);
        __lap(kPerfCreate);
        this->AddObjectToMap(gameObject, true);
        __lap(kPerfAddToMap);
    }
    if (__byType && !__types.empty()) {
        std::vector<std::pair<std::string, std::pair<int64_t, int>>> v(__types.begin(), __types.end());
        std::sort(v.begin(), v.end(), [](const auto& a, const auto& b) { return a.second.first > b.second.first; });
        for (size_t i = 0; i < v.size() && i < 20; ++i) {
            char l[160]; std::snprintf(l, sizeof l, "[maplodtype] %-28s %6d us x%d", v[i].first.c_str(), (int)v[i].second.first, v[i].second.second); memLogLine(l);
        }
    }
    this->AddSpawnedObjects(true);
    this->UpdateKeyListeners();
    __lap(kPerfSpawned);
    for (::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject : ::System::iter(*(this->_poolSpawnedObjects)))
    {
        ::System::gc::safePoint({this, gameObject});
        if ((++__inited & 63) == 0) ::dual::loadingTick(0.9f + 0.1f * (float)__inited / (float)(this->_poolSpawnedObjects->get_Count() + 1));
        __t = nowUs();
        gameObject->Init();
        __lap(kPerfInit);
    }
    this->UpdateKeyListeners();
    this->AddSpawnedObjects(false);
    __lap(kPerfSpawned);
    if (__stream) __stream->collecting = false;
    (this->_finishedLoading = true);
}

auto ::ProjectZ::InGame::Map::ObjectManager::UpdateViewPort() -> void {
    float scale = ::ProjectZ::InGame::Map::MapManager::Camera->Scale;
    (::ProjectZ::InGame::Map::ObjectManager::ViewportX = static_cast<int32_t>((static_cast<float>((::ProjectZ::InGame::Map::MapManager::Camera->get_X() - (::ProjectZ::Game1::RenderWidth / 2))) / scale)));
    (::ProjectZ::InGame::Map::ObjectManager::ViewportY = static_cast<int32_t>((static_cast<float>((::ProjectZ::InGame::Map::MapManager::Camera->get_Y() - (::ProjectZ::Game1::RenderHeight / 2))) / scale)));
    (::ProjectZ::InGame::Map::ObjectManager::ViewportW = static_cast<int32_t>((static_cast<float>(::ProjectZ::Game1::RenderWidth) / scale)));
    (::ProjectZ::InGame::Map::ObjectManager::ViewportH = static_cast<int32_t>((static_cast<float>(::ProjectZ::Game1::RenderHeight) / scale)));
}

auto ::ProjectZ::InGame::Map::ObjectManager::Update(bool frozen) -> void {
    __streamUpdate(this);   // [perf-stream]
    ::ProjectZ::InGame::GameObjects::ObjLink* Link = ::ProjectZ::InGame::Map::MapManager::ObjLink;
    if (frozen)
    {
        this->UpdateFreezePersistObjects();
        this->UpdateKeyListeners();
        this->UpdateDeleteObjects();
        this->AddSpawnedObjects(false);
        return;
    }
    if (Link->FreezeWorldAroundPlayer)
    {
        (Link->FreezeWorldAroundPlayer = false);
        Link->Update();
        this->UpdateFreezePersistObjects();
        this->UpdateDeleteObjects();
        this->AddSpawnedObjects(false);
        return;
    }
    bool worldFrozen = Link->FreezeWorldForEvents;
    (this->_systemAnimator->GameWorldFrozen = worldFrozen);
    (this->_systemAi->GameWorldFrozen = worldFrozen);
    (this->_systemBody->GameWorldFrozen = worldFrozen);
    (this->_systemSolids->GameWorldFrozen = worldFrozen);
    if ((worldFrozen && (Link->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Ocarina)))
    {
        Link->Animation->Update();
    }
    if (::ProjectZ::InGame::Map::Camera::get_ClassicMode())
    {
        (::ProjectZ::InGame::Map::ObjectManager::UpdateField = this->Owner->GetField_Vector2(Link->get_CenterPosition()));
        (::ProjectZ::InGame::Map::ObjectManager::ActualField = ::Microsoft::Xna::Framework::Rectangle(((::ProjectZ::InGame::Map::ObjectManager::UpdateField).X - 16), ((::ProjectZ::InGame::Map::ObjectManager::UpdateField).Y - 16), ((::ProjectZ::InGame::Map::ObjectManager::UpdateField).Width + 32), ((::ProjectZ::InGame::Map::ObjectManager::UpdateField).Height + 32)));
        if ((this->_resetPending && (!::ProjectZ::InGame::Map::MapManager::Camera->get_FieldScrollActive())))
        {
            (this->_resetPending = false);
            this->ResetSpawnPositions(this->_resetField);
        }
        if ((this->_holeResetPending && (!::ProjectZ::InGame::Map::MapManager::Camera->get_FieldScrollActive())))
        {
            (this->_holeResetPending = false);
            this->Owner->ResetHoleMap();
        }
        if (Link->FieldChange)
        {
            if ((!Link->PreventReset))
            {
                (this->_resetField = Link->PreviousField);
                (this->_resetPending = true);
            }
            (this->_holeResetPending = true);
        }
    }
    else
    {
        this->UpdateViewPort();
    }
    if (((static_cast<::System::Object*>(this->get_AlwaysAnimateObjectsMain()) != static_cast<::System::Object*>(nullptr)) && (this->get_AlwaysAnimateObjectsMain()->get_Count() != 0)))
    {
        {
            ::System::Lock __lock3(this->_alwaysAnimateLock);
            {
                {
                    try
                    {
                        this->get_AlwaysAnimateObjectsTemp()->AddRange(static_cast<::System::Collections::Generic::IEnumerable<::ProjectZ::InGame::GameObjects::Base::GameObject*>*>(this->get_AlwaysAnimateObjectsMain()));
                    }
                    catch (::System::ArgumentException* ex)
                    {
                        {
                            ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(849), true, 1.0f, 0.0f, false, 0.0f);
                            ::System::Diagnostics::Debug::WriteLine(::System::String::Concat({__S(3119), ex->get_Message(), __S(3120), ::System::ToStr(this->get_AlwaysAnimateObjectsMain()->get_Count()), __S(3121)}));
                            this->get_AlwaysAnimateObjectsTemp()->AddRange(static_cast<::System::Collections::Generic::IEnumerable<::ProjectZ::InGame::GameObjects::Base::GameObject*>*>(this->get_AlwaysAnimateObjectsMain()->ToArray()));
                        }
                    }
                    catch (::System::Exception* ex)
                    {
                        {
                            ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(861), true, 1.0f, 0.0f, false, 0.0f);
                            ::System::Diagnostics::Debug::WriteLine(::System::String::Concat({__S(3122), ::System::ToStr(ex)}));
                        }
                    }
                }
            }
        }
    }
    this->_systemAnimator->Update(false);
    this->UpdateGameObjects();
    this->_systemAi->Update();
    this->UpdateKeyListeners();
    this->_systemBody->Update();
    this->_systemSolids->Update();
    this->UpdatePlayerCollision();
    this->UpdateDamageFields();
    this->UpdateDeleteObjects();
    this->AddSpawnedObjects(false);
    this->get_AlwaysAnimateObjectsTemp()->Clear();
}

auto ::ProjectZ::InGame::Map::ObjectManager::RegisterAlwaysAnimateObject(::ProjectZ::InGame::GameObjects::Base::GameObject* obj) -> void {
    {
        ::System::Lock __lock2(this->_alwaysAnimateLock);
        {
            if (this->_alwaysAnimateSet->Add(obj))
            {
                this->get_AlwaysAnimateObjectsMain()->Add(obj);
            }
        }
    }
}

auto ::ProjectZ::InGame::Map::ObjectManager::RegisterFreezePersistObject(::ProjectZ::InGame::GameObjects::Base::GameObject* obj) -> void {
    if ((!this->_freezePersistObjects->Contains(obj)))
    {
        this->_freezePersistObjects->Add(obj);
    }
}

auto ::ProjectZ::InGame::Map::ObjectManager::UpdateFreezePersistObjects() -> void {
    {
        int32_t i = (this->_freezePersistObjects->get_Count() - 1);
        for (; (i >= 0); (i--))
        {
            ::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject = this->_freezePersistObjects->get_Item(i);
            if ((((static_cast<::System::Object*>(gameObject) == static_cast<::System::Object*>(nullptr)) || gameObject->IsDead) || (static_cast<::System::Object*>(gameObject->Map) == static_cast<::System::Object*>(nullptr))))
            {
                this->_freezePersistObjects->RemoveAt(i);
                continue;
            }
            if ((!gameObject->get_IsActive()))
            {
                continue;
            }
            ::ProjectZ::InGame::GameObjects::Base::Components::Component* __t1{};
            ::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent* updateComponent{};
            if (((((updateComponent = dynamic_cast<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent*>((__t1 = gameObject->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index)))) != nullptr)) && updateComponent->IsActive))
            {
                { auto __t2 = updateComponent->UpdateFunction; if (__t2 != nullptr) { __t2->Invoke(); } };
            }
        }
    }
}

auto ::ProjectZ::InGame::Map::ObjectManager::UpdateAnimations() -> void {
    this->_systemAnimator->Update(true);
}

auto ::ProjectZ::InGame::Map::ObjectManager::AddSpawnedObjects(bool suppressInit) -> void {
    if ((this->SpawnObjects->get_Count() > 0))
    {
        {
            int32_t index_ = 0;
            for (; (index_ < this->SpawnObjects->get_Count()); (index_++))
            {
                if ((!suppressInit))
                {
                    this->SpawnObjects->get_Item(index_)->Init();
                }
                this->AddObjectToMap(this->SpawnObjects->get_Item(index_), false);
            }
        }
        this->SpawnObjects->Clear();
    }
}

auto ::ProjectZ::InGame::Map::ObjectManager::ResetSpawnPositions(::Microsoft::Xna::Framework::Rectangle field) -> void {
    this->_updateGameObjects->Clear();
    this->_gameObjectPool->GetComponentList(this->_updateGameObjects, (field).X, (field).Y, (field).Width, ((field).Height + 4), ::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Mask);
    ::ProjectZ::InGame::Map::ObjectManager::FilterObjectsInField(this->_updateGameObjects, ::ProjectZ::Base::RectangleF(static_cast<float>((field).X), static_cast<float>((field).Y), static_cast<float>((field).Width), static_cast<float>(((field).Height + 4))));
    for (::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject : ::System::iter(*(this->_updateGameObjects)))
    {
        if (((static_cast<::System::Object*>(gameObject) != static_cast<::System::Object*>(nullptr)) && gameObject->CanReset))
        {
            gameObject->ResetToSpawn();
            { auto __t1 = gameObject->OnReset; if (__t1 != nullptr) { __t1->Invoke(); } };
        }
    }
}

auto ::ProjectZ::InGame::Map::ObjectManager::FilterObjectsInField(::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>* gameObjectList, ::ProjectZ::Base::RectangleF actualField) -> void {
    int32_t writeIndex = 0;
    {
        int32_t readIndex = 0;
        for (; (readIndex < gameObjectList->get_Count()); (readIndex++))
        {
            ::ProjectZ::InGame::GameObjects::Base::GameObject* obj = gameObjectList->get_Item(readIndex);
            ::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition* entityPos = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition* { auto __t1 = obj; return __t1 != nullptr ? (::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition*)__t1->EntityPosition : static_cast<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition*>(nullptr); }());
            if (((static_cast<::System::Object*>(entityPos) != static_cast<::System::Object*>(nullptr)) && (!(actualField).Contains_Vector2(entityPos->get_Position()))))
            {
                continue;
            }
            gameObjectList->set_Item((writeIndex++), obj);
        }
    }
    if ((writeIndex < gameObjectList->get_Count()))
    {
        gameObjectList->RemoveRange(writeIndex, (gameObjectList->get_Count() - writeIndex));
    }
}

auto ::ProjectZ::InGame::Map::ObjectManager::FilterObjectsInFog(::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>* gameObjectList) -> void {
    ::ProjectZ::InGame::Map::DiscoveryFog* fog = ([&]() -> ::ProjectZ::InGame::Map::DiscoveryFog* { auto __t1 = ::ProjectZ::Game1::GameManager; return __t1 != nullptr ? (::ProjectZ::InGame::Map::DiscoveryFog*)__t1->MapDiscoveryFog : static_cast<::ProjectZ::InGame::Map::DiscoveryFog*>(nullptr); }());
    if (((static_cast<::System::Object*>(fog) == static_cast<::System::Object*>(nullptr)) || (!fog->get_FreezeActive())))
    {
        return;
    }
    int32_t writeIndex = 0;
    {
        int32_t readIndex = 0;
        for (; (readIndex < gameObjectList->get_Count()); (readIndex++))
        {
            ::ProjectZ::InGame::GameObjects::Base::GameObject* obj = gameObjectList->get_Item(readIndex);
            ::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition* entityPos = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition* { auto __t2 = obj; return __t2 != nullptr ? (::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition*)__t2->EntityPosition : static_cast<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition*>(nullptr); }());
            if ((static_cast<::System::Object*>(obj) == static_cast<::System::Object*>(::ProjectZ::InGame::Map::MapManager::ObjLink)))
            {
                gameObjectList->set_Item((writeIndex++), obj);
                continue;
            }
            if ((((static_cast<::System::Object*>(entityPos) != static_cast<::System::Object*>(nullptr)) && (!obj->FreezePersist)) && (!obj->AnimatedTile)))
            {
                bool hidden = fog->IsHiddenAt(entityPos->get_X(), entityPos->get_Y());
                if ((((obj->HomeFogNode).X == (-2147483647-1)) && (!hidden)))
                {
                    (obj->HomeFogNode = fog->NodeAt(entityPos->get_X(), entityPos->get_Y()));
                }
                if ((hidden && ((obj->HomeFogNode).X == (-2147483647-1))))
                {
                    continue;
                }
            }
            gameObjectList->set_Item((writeIndex++), obj);
        }
    }
    if ((writeIndex < gameObjectList->get_Count()))
    {
        gameObjectList->RemoveRange(writeIndex, (gameObjectList->get_Count() - writeIndex));
    }
}

auto ::ProjectZ::InGame::Map::ObjectManager::UpdateGameObjects() -> void {
    this->_updateGameObjects->Clear();
    this->_updateGameObjectsSet->Clear();
    if ((((::ProjectZ::InGame::Map::Camera::get_ClassicMode() && (!::ProjectZ::InGame::Map::Camera::LockCamera)) && (::ProjectZ::InGame::Things::GameSettings::ClassicBorder != 0)) && ((::ProjectZ::InGame::Things::GameSettings::ClassicBorder != 1) || (::ProjectZ::InGame::Things::GameSettings::ClassicAlpha >= 1.0f))))
    {
        this->_gameObjectPool->GetComponentList(this->_updateGameObjects, (::ProjectZ::InGame::Map::ObjectManager::UpdateField).X, (::ProjectZ::InGame::Map::ObjectManager::UpdateField).Y, (::ProjectZ::InGame::Map::ObjectManager::UpdateField).Width, (::ProjectZ::InGame::Map::ObjectManager::UpdateField).Height, ::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Mask);
        ::ProjectZ::InGame::Map::ObjectManager::FilterObjectsInField(this->_updateGameObjects, ::ProjectZ::Base::RectangleF::op_Implicit(::ProjectZ::InGame::Map::ObjectManager::ActualField));
        this->_updateGameObjectsSet->UnionWith(static_cast<::System::Collections::Generic::IEnumerable<::ProjectZ::InGame::GameObjects::Base::GameObject*>*>(this->_updateGameObjects));
        if (::ProjectZ::InGame::Map::MapManager::Camera->get_FieldScrolling())
        {
            ::Microsoft::Xna::Framework::Rectangle prev = ::ProjectZ::InGame::Map::MapManager::ObjLink->PreviousField;
            if (((prev).Width > 0))
            {
                this->_scrollTileObjects->Clear();
                this->_gameObjectPool->GetComponentList(this->_scrollTileObjects, ((prev).X - 16), ((prev).Y - 16), ((prev).Width + 32), ((prev).Height + 32), ::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Mask);
                {
                    int32_t i = 0;
                    for (; (i < this->_scrollTileObjects->get_Count()); (i++))
                    {
                        ::ProjectZ::InGame::GameObjects::Base::GameObject* obj = this->_scrollTileObjects->get_Item(i);
                        if (((obj->AnimatedTile && (!obj->IsDead)) && this->_updateGameObjectsSet->Add(obj)))
                        {
                            this->_updateGameObjects->Add(obj);
                        }
                    }
                }
            }
        }
    }
    else
    {
        ::Microsoft::Xna::Framework::Vector2 updateFieldSize = ::Microsoft::Xna::Framework::Vector2(static_cast<float>(::ProjectZ::Game1::RenderWidth), static_cast<float>(::ProjectZ::Game1::RenderHeight));
        this->_gameObjectPool->GetComponentList(this->_updateGameObjects, static_cast<int32_t>(((static_cast<float>(::ProjectZ::InGame::Map::MapManager::Camera->get_X()) - ((updateFieldSize).X / 2.0f)) / ::ProjectZ::InGame::Map::MapManager::Camera->Scale)), static_cast<int32_t>(((static_cast<float>(::ProjectZ::InGame::Map::MapManager::Camera->get_Y()) - ((updateFieldSize).Y / 2.0f)) / ::ProjectZ::InGame::Map::MapManager::Camera->Scale)), static_cast<int32_t>(((updateFieldSize).X / ::ProjectZ::InGame::Map::MapManager::Camera->Scale)), static_cast<int32_t>(((updateFieldSize).Y / ::ProjectZ::InGame::Map::MapManager::Camera->Scale)), ::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Mask);
        ::ProjectZ::InGame::Map::ObjectManager::FilterObjectsInFog(this->_updateGameObjects);
        this->_updateGameObjectsSet->UnionWith(static_cast<::System::Collections::Generic::IEnumerable<::ProjectZ::InGame::GameObjects::Base::GameObject*>*>(this->_updateGameObjects));
    }
    {
        int32_t i = 0;
        for (; (i < this->get_AlwaysAnimateObjectsTemp()->get_Count()); (i++))
        {
            ::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject = this->get_AlwaysAnimateObjectsTemp()->get_Item(i);
            if ((((static_cast<::System::Object*>(gameObject) != static_cast<::System::Object*>(nullptr)) && (!gameObject->IsDead)) && this->_updateGameObjectsSet->Add(gameObject)))
            {
                this->_updateGameObjects->Add(gameObject);
            }
        }
    }
    {
        int32_t i = 0;
        for (; (i < this->_updateGameObjects->get_Count()); (i++))
        {
            ::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject = this->_updateGameObjects->get_Item(i);
            if ((!gameObject->get_IsActive()))
            {
                continue;
            }
            ::ProjectZ::InGame::GameObjects::Base::Components::Component* __t1{};
            ::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent* updateComponent{};
            if (((((updateComponent = dynamic_cast<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent*>((__t1 = gameObject->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index)))) != nullptr)) && updateComponent->IsActive))
            {
                { auto __t2 = updateComponent->UpdateFunction; if (__t2 != nullptr) { __t2->Invoke(); } };
            }
        }
    }
}

auto ::ProjectZ::InGame::Map::ObjectManager::UpdateKeyListeners() -> void {
    int32_t max_ = 5;
    while ((this->_keyChanged && (max_ > 0)))
    {
        (max_--);
        (this->_keyChanged = false);
        for (::System::Delegate<void()>* listener : ::System::iter(*(this->_keyChangeListeners)))
        {
            listener->Invoke();
        }
    }
}

auto ::ProjectZ::InGame::Map::ObjectManager::UpdatePlayerCollision() -> void {
    ::ProjectZ::InGame::GameObjects::ObjLink* Link = ::ProjectZ::InGame::Map::MapManager::ObjLink;
    this->_collidingObjects->Clear();
    this->_collidingObjectsSet->Clear();
    this->_gameObjectPool->GetComponentList(this->_collidingObjects, static_cast<int32_t>((Link->get_BodyRectangle()).X), static_cast<int32_t>((Link->get_BodyRectangle()).Y), static_cast<int32_t>((Link->get_BodyRectangle()).Width), static_cast<int32_t>((Link->get_BodyRectangle()).Height), ::ProjectZ::InGame::GameObjects::Base::Components::ObjectCollisionComponent::Mask);
    this->_collidingObjectsSet->UnionWith(static_cast<::System::Collections::Generic::IEnumerable<::ProjectZ::InGame::GameObjects::Base::GameObject*>*>(this->_collidingObjects));
    {
        int32_t i = 0;
        for (; (i < this->get_AlwaysAnimateObjectsTemp()->get_Count()); (i++))
        {
            ::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject = this->get_AlwaysAnimateObjectsTemp()->get_Item(i);
            if ((((static_cast<::System::Object*>(gameObject) != static_cast<::System::Object*>(nullptr)) && (!gameObject->IsDead)) && this->_collidingObjectsSet->Add(gameObject)))
            {
                this->_collidingObjects->Add(gameObject);
            }
        }
    }
    {
        int32_t i = 0;
        for (; (i < this->_collidingObjects->get_Count()); (i++))
        {
            ::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject = this->_collidingObjects->get_Item(i);
            if ((!gameObject->get_IsActive()))
            {
                continue;
            }
            ::ProjectZ::InGame::GameObjects::Base::Components::Component* __t1{};
            ::ProjectZ::InGame::GameObjects::Base::Components::ObjectCollisionComponent* component{};
            if ((((component = dynamic_cast<::ProjectZ::InGame::GameObjects::Base::Components::ObjectCollisionComponent*>((__t1 = gameObject->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::ObjectCollisionComponent::Index)))) != nullptr)))
            {
                bool collides = (component->TriggerOnCollision ? (component->CollisionRectangle->Rectangle).Intersects(Link->get_BodyRectangle()) : (component->CollisionRectangle->Rectangle).Contains_RectangleF(Link->get_BodyRectangle()));
                if (collides)
                {
                    component->OnCollision->Invoke(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(Link));
                }
            }
        }
    }
}

auto ::ProjectZ::InGame::Map::ObjectManager::UpdateDamageFields() -> void {
    ::ProjectZ::Base::Box LinkHitBox = ::ProjectZ::InGame::Map::MapManager::ObjLink->DamageCollider->Box;
    this->_damageFieldObjects->Clear();
    this->_damageFieldObjectsSet->Clear();
    this->_gameObjectPool->GetComponentList(this->_damageFieldObjects, static_cast<int32_t>((LinkHitBox).X), static_cast<int32_t>((LinkHitBox).Y), static_cast<int32_t>((LinkHitBox).Width), static_cast<int32_t>((LinkHitBox).Height), ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Mask);
    this->_damageFieldObjectsSet->UnionWith(static_cast<::System::Collections::Generic::IEnumerable<::ProjectZ::InGame::GameObjects::Base::GameObject*>*>(this->_damageFieldObjects));
    {
        int32_t i = 0;
        for (; (i < this->get_AlwaysAnimateObjectsTemp()->get_Count()); (i++))
        {
            ::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject = this->get_AlwaysAnimateObjectsTemp()->get_Item(i);
            if ((((static_cast<::System::Object*>(gameObject) != static_cast<::System::Object*>(nullptr)) && (!gameObject->IsDead)) && this->_damageFieldObjectsSet->Add(gameObject)))
            {
                this->_damageFieldObjects->Add(gameObject);
            }
        }
    }
    {
        int32_t i = 0;
        for (; (i < this->_damageFieldObjects->get_Count()); (i++))
        {
            ::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject = this->_damageFieldObjects->get_Item(i);
            if ((!gameObject->get_IsActive()))
            {
                continue;
            }
            ::ProjectZ::InGame::GameObjects::Base::Components::Component* __t1{};
            ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent* damageField{};
            if ((((damageField = dynamic_cast<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent*>((__t1 = gameObject->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index)))) != nullptr)))
            {
                if ((damageField->IsActive && (damageField->CollisionBox->Box).Intersects(LinkHitBox)))
                {
                    { auto __t2 = damageField->OnDamage; if (__t2 != nullptr) { __t2->Invoke(); } };
                }
            }
        }
    }
}

auto ::ProjectZ::InGame::Map::ObjectManager::UpdateDeleteObjects() -> void {
    if ((this->DeleteObjects->get_Count() == 0))
    {
        return;
    }
    {
        ::System::Lock __lock2(this->_alwaysAnimateLock);
        {
            for (::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject : ::System::iter(*(this->DeleteObjects)))
            {
                this->_alwaysAnimateSet->Remove(gameObject);
                this->get_AlwaysAnimateObjectsMain()->Remove(gameObject);
                this->_freezePersistObjects->Remove(gameObject);
            }
        }
    }
    for (::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject : ::System::iter(*(this->DeleteObjects)))
    {
        this->RemoveObject(gameObject);
    }
    this->DeleteObjects->Clear();
}

auto ::ProjectZ::InGame::Map::ObjectManager::SpriteBatchBegin(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch, ::ProjectZ::InGame::Graphics::SpriteShader* spriteShader) -> void {
    ::ProjectZ::InGame::Map::ObjectManager::SetSpriteShader(spriteShader);
    (::ProjectZ::InGame::Map::ObjectManager::CurrentEffect = ([&]() -> ::Microsoft::Xna::Framework::Graphics::Effect* { auto __t1 = spriteShader; return __t1 != nullptr ? (::Microsoft::Xna::Framework::Graphics::Effect*)__t1->Effect : static_cast<::Microsoft::Xna::Framework::Graphics::Effect*>(nullptr); }()));
    spriteBatch->Begin(static_cast<::Microsoft::Xna::Framework::Graphics::SpriteSortMode>(0), static_cast<::Microsoft::Xna::Framework::Graphics::BlendState*>(nullptr), ((::ProjectZ::InGame::Map::MapManager::Camera->Scale >= 1.0f) ? ::Microsoft::Xna::Framework::Graphics::SamplerState::PointClamp : ::Microsoft::Xna::Framework::Graphics::SamplerState::AnisotropicWrap), static_cast<::Microsoft::Xna::Framework::Graphics::DepthStencilState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::RasterizerState*>(nullptr), ::ProjectZ::InGame::Map::ObjectManager::CurrentEffect, ::System::Nullable<::Microsoft::Xna::Framework::Matrix>((::Microsoft::Xna::Framework::Matrix)(::ProjectZ::InGame::Map::MapManager::Camera->get_TransformMatrix())));
}

auto ::ProjectZ::InGame::Map::ObjectManager::SetSpriteShader(::ProjectZ::InGame::Graphics::SpriteShader* spriteShader) -> void {
    if ((static_cast<::System::Object*>(spriteShader) == static_cast<::System::Object*>(nullptr)))
    {
        return;
    }
    for (::System::Collections::Generic::KeyValuePair<::System::String*, float> parameter : ::System::iter(*(spriteShader->FloatParameter)))
    {
        { auto __t1 = spriteShader->Effect->get_Parameters()->get_Item((parameter).get_Key()); if (__t1 != nullptr) { __t1->SetValue((parameter).get_Value()); } };
    }
    for (::System::Collections::Generic::KeyValuePair<::System::String*, ::Microsoft::Xna::Framework::Vector4> parameter : ::System::iter(*(spriteShader->Vector4Parameter)))
    {
        { auto __t2 = spriteShader->Effect->get_Parameters()->get_Item((parameter).get_Key()); if (__t2 != nullptr) { __t2->SetValue((parameter).get_Value()); } };
    }
}

auto ::ProjectZ::InGame::Map::ObjectManager::SpriteBatchBeginAnisotropic(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch, ::Microsoft::Xna::Framework::Graphics::Effect* effect) -> void {
    (::ProjectZ::InGame::Map::ObjectManager::CurrentEffect = effect);
    spriteBatch->Begin(static_cast<::Microsoft::Xna::Framework::Graphics::SpriteSortMode>(0), static_cast<::Microsoft::Xna::Framework::Graphics::BlendState*>(nullptr), ::Microsoft::Xna::Framework::Graphics::SamplerState::AnisotropicClamp, static_cast<::Microsoft::Xna::Framework::Graphics::DepthStencilState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::RasterizerState*>(nullptr), effect, ::System::Nullable<::Microsoft::Xna::Framework::Matrix>((::Microsoft::Xna::Framework::Matrix)(::ProjectZ::InGame::Map::MapManager::Camera->get_TransformMatrix())));
}

auto ::ProjectZ::InGame::Map::ObjectManager::DrawBottom(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    if ((!this->_finishedLoading))
    {
        return;
    }
    ::ProjectZ::InGame::Map::ObjectManager::SpriteBatchBegin(spriteBatch, static_cast<::ProjectZ::InGame::Graphics::SpriteShader*>(nullptr));
    this->_drawPool->DrawPool(spriteBatch, ::ProjectZ::InGame::Map::ObjectManager::ViewportX, ::ProjectZ::InGame::Map::ObjectManager::ViewportY, ::ProjectZ::InGame::Map::ObjectManager::ViewportW, ::ProjectZ::InGame::Map::ObjectManager::ViewportH, 0, 1);
    spriteBatch->End();
    ::ProjectZ::InGame::Map::ObjectManager::SpriteBatchBegin(spriteBatch, static_cast<::ProjectZ::InGame::Graphics::SpriteShader*>(nullptr));
    this->_drawPoolB->DrawPool(spriteBatch, ::ProjectZ::InGame::Map::ObjectManager::ViewportX, ::ProjectZ::InGame::Map::ObjectManager::ViewportY, ::ProjectZ::InGame::Map::ObjectManager::ViewportW, ::ProjectZ::InGame::Map::ObjectManager::ViewportH, 0, 1);
    spriteBatch->End();
}

auto ::ProjectZ::InGame::Map::ObjectManager::DrawMiddle(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    if ((!this->_finishedLoading))
    {
        return;
    }
    ::ProjectZ::InGame::Map::ObjectManager::SpriteBatchBegin(spriteBatch, static_cast<::ProjectZ::InGame::Graphics::SpriteShader*>(nullptr));
    this->_drawPool->DrawPool(spriteBatch, ::ProjectZ::InGame::Map::ObjectManager::ViewportX, ::ProjectZ::InGame::Map::ObjectManager::ViewportY, ::ProjectZ::InGame::Map::ObjectManager::ViewportW, ::ProjectZ::InGame::Map::ObjectManager::ViewportH, 1, 2);
    spriteBatch->End();
    this->Owner->HoleMap->Draw(spriteBatch);
    ::ProjectZ::InGame::Map::ObjectManager::SpriteBatchBegin(spriteBatch, static_cast<::ProjectZ::InGame::Graphics::SpriteShader*>(nullptr));
    this->_drawPoolB->DrawPool(spriteBatch, ::ProjectZ::InGame::Map::ObjectManager::ViewportX, ::ProjectZ::InGame::Map::ObjectManager::ViewportY, ::ProjectZ::InGame::Map::ObjectManager::ViewportW, ::ProjectZ::InGame::Map::ObjectManager::ViewportH, 1, 2);
    spriteBatch->End();
    if ((((::ProjectZ::InGame::Things::GameSettings::EnableShadows && this->Owner->UseShadows) && (!::ProjectZ::Game1::GameManager->UseShockEffect)) && (static_cast<::System::Object*>(this->ShadowTexture) != static_cast<::System::Object*>(nullptr))))
    {
        spriteBatch->Begin(static_cast<::Microsoft::Xna::Framework::Graphics::SpriteSortMode>(0), static_cast<::Microsoft::Xna::Framework::Graphics::BlendState*>(nullptr), ::Microsoft::Xna::Framework::Graphics::SamplerState::AnisotropicClamp, static_cast<::Microsoft::Xna::Framework::Graphics::DepthStencilState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::RasterizerState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::Effect*>(nullptr), ::System::Nullable<::Microsoft::Xna::Framework::Matrix>());
        spriteBatch->Draw(this->ShadowTexture, ::Microsoft::Xna::Framework::Rectangle(0, 0, ::ProjectZ::Game1::GameManager->CurrentRenderWidth, ::ProjectZ::Game1::GameManager->CurrentRenderHeight), (::Microsoft::Xna::Framework::Color::get_Black() * 0.55f));
        spriteBatch->End();
    }
}

auto ::ProjectZ::InGame::Map::ObjectManager::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    if ((!this->_finishedLoading))
    {
        return;
    }
    spriteBatch->Begin(static_cast<::Microsoft::Xna::Framework::Graphics::SpriteSortMode>(0), static_cast<::Microsoft::Xna::Framework::Graphics::BlendState*>(nullptr), ((::ProjectZ::InGame::Map::MapManager::Camera->Scale >= 1.0f) ? ::Microsoft::Xna::Framework::Graphics::SamplerState::PointClamp : ::Microsoft::Xna::Framework::Graphics::SamplerState::AnisotropicWrap), static_cast<::Microsoft::Xna::Framework::Graphics::DepthStencilState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::RasterizerState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::Effect*>(nullptr), ::System::Nullable<::Microsoft::Xna::Framework::Matrix>((::Microsoft::Xna::Framework::Matrix)(::ProjectZ::InGame::Map::MapManager::Camera->get_TransformMatrix())));
    this->_drawPool->DrawPool(spriteBatch, ::ProjectZ::InGame::Map::ObjectManager::ViewportX, ::ProjectZ::InGame::Map::ObjectManager::ViewportY, ::ProjectZ::InGame::Map::ObjectManager::ViewportW, ::ProjectZ::InGame::Map::ObjectManager::ViewportH, 2, 4);
    spriteBatch->End();
    spriteBatch->Begin(static_cast<::Microsoft::Xna::Framework::Graphics::SpriteSortMode>(0), static_cast<::Microsoft::Xna::Framework::Graphics::BlendState*>(nullptr), ((::ProjectZ::InGame::Map::MapManager::Camera->Scale >= 1.0f) ? ::Microsoft::Xna::Framework::Graphics::SamplerState::PointClamp : ::Microsoft::Xna::Framework::Graphics::SamplerState::AnisotropicWrap), static_cast<::Microsoft::Xna::Framework::Graphics::DepthStencilState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::RasterizerState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::Effect*>(nullptr), ::System::Nullable<::Microsoft::Xna::Framework::Matrix>((::Microsoft::Xna::Framework::Matrix)(::ProjectZ::InGame::Map::MapManager::Camera->get_TransformMatrix())));
    this->_drawPoolB->DrawPool(spriteBatch, ::ProjectZ::InGame::Map::ObjectManager::ViewportX, ::ProjectZ::InGame::Map::ObjectManager::ViewportY, ::ProjectZ::InGame::Map::ObjectManager::ViewportW, ::ProjectZ::InGame::Map::ObjectManager::ViewportH, 2, 4);
    spriteBatch->End();
    if (::ProjectZ::Game1::DebugMode)
    {
        spriteBatch->Begin(static_cast<::Microsoft::Xna::Framework::Graphics::SpriteSortMode>(0), static_cast<::Microsoft::Xna::Framework::Graphics::BlendState*>(nullptr), ((::ProjectZ::InGame::Map::MapManager::Camera->Scale >= 1.0f) ? ::Microsoft::Xna::Framework::Graphics::SamplerState::PointClamp : ::Microsoft::Xna::Framework::Graphics::SamplerState::AnisotropicWrap), static_cast<::Microsoft::Xna::Framework::Graphics::DepthStencilState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::RasterizerState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::Effect*>(nullptr), ::System::Nullable<::Microsoft::Xna::Framework::Matrix>((::Microsoft::Xna::Framework::Matrix)(::ProjectZ::InGame::Map::MapManager::Camera->get_TransformMatrix())));
        if ((::ProjectZ::Game1::DebugBoxMode == 0))
        {
            this->db_gameObjectList->Clear();
            this->_gameObjectPool->GetObjectList(this->db_gameObjectList, ::ProjectZ::InGame::Map::ObjectManager::ViewportX, ::ProjectZ::InGame::Map::ObjectManager::ViewportY, ::ProjectZ::InGame::Map::ObjectManager::ViewportW, ::ProjectZ::InGame::Map::ObjectManager::ViewportH);
            for (::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject : ::System::iter(*(this->db_gameObjectList)))
            {
                if (((static_cast<::System::Object*>(gameObject->EntityPosition) != static_cast<::System::Object*>(nullptr)) && (!(dynamic_cast<::ProjectZ::InGame::GameObjects::Things::ObjLamp*>(gameObject) != nullptr))))
                {
                    ::ProjectZ::Base::RectangleF rectangle = ::ProjectZ::Base::RectangleF((gameObject->EntityPosition->get_X() + static_cast<float>((gameObject->EntitySize).X)), (gameObject->EntityPosition->get_Y() + static_cast<float>((gameObject->EntitySize).Y)), static_cast<float>((gameObject->EntitySize).Width), static_cast<float>((gameObject->EntitySize).Height));
                    this->DrawRectangle(spriteBatch, rectangle, ::Microsoft::Xna::Framework::Color::get_LightBlue());
                }
            }
        }
        if (((::ProjectZ::Game1::DebugBoxMode == 0) || (::ProjectZ::Game1::DebugBoxMode == 2)))
        {
            this->db_damageList->Clear();
            this->_gameObjectPool->GetComponentList(this->db_damageList, ::ProjectZ::InGame::Map::ObjectManager::ViewportX, ::ProjectZ::InGame::Map::ObjectManager::ViewportY, ::ProjectZ::InGame::Map::ObjectManager::ViewportW, ::ProjectZ::InGame::Map::ObjectManager::ViewportH, ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Mask);
            for (::ProjectZ::InGame::GameObjects::Base::GameObject* drawTile : ::System::iter(*(this->db_damageList)))
            {
                ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent* damageComponent = dynamic_cast<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent*>(drawTile->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index));
                this->DrawRectangle(spriteBatch, (damageComponent->CollisionBox->Box).Rectangle(), ::Microsoft::Xna::Framework::Color::get_Green());
            }
        }
        if (((::ProjectZ::Game1::DebugBoxMode == 0) || (::ProjectZ::Game1::DebugBoxMode == 3)))
        {
            this->db_damageList->Clear();
            this->_gameObjectPool->GetComponentList(this->db_damageList, ::ProjectZ::InGame::Map::ObjectManager::ViewportX, ::ProjectZ::InGame::Map::ObjectManager::ViewportY, ::ProjectZ::InGame::Map::ObjectManager::ViewportW, ::ProjectZ::InGame::Map::ObjectManager::ViewportH, ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Mask);
            for (::ProjectZ::InGame::GameObjects::Base::GameObject* drawTile : ::System::iter(*(this->db_damageList)))
            {
                ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* hittableComponent = dynamic_cast<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent*>(drawTile->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index));
                this->DrawRectangle(spriteBatch, (hittableComponent->HittableBox->Box).Rectangle(), ::Microsoft::Xna::Framework::Color::get_Yellow());
            }
        }
        if (((::ProjectZ::Game1::DebugBoxMode == 0) || (::ProjectZ::Game1::DebugBoxMode == 4)))
        {
            this->db_damageList->Clear();
            this->_gameObjectPool->GetComponentList(this->db_damageList, ::ProjectZ::InGame::Map::ObjectManager::ViewportX, ::ProjectZ::InGame::Map::ObjectManager::ViewportY, ::ProjectZ::InGame::Map::ObjectManager::ViewportW, ::ProjectZ::InGame::Map::ObjectManager::ViewportH, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Mask);
            for (::ProjectZ::InGame::GameObjects::Base::GameObject* drawTile : ::System::iter(*(this->db_damageList)))
            {
                ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent* pushableComponent = dynamic_cast<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent*>(drawTile->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index));
                this->DrawRectangle(spriteBatch, (pushableComponent->PushableBox->Box).Rectangle(), ::Microsoft::Xna::Framework::Color::get_Orange());
            }
        }
        if (((::ProjectZ::Game1::DebugBoxMode == 0) || (::ProjectZ::Game1::DebugBoxMode == 1)))
        {
            this->db_bodyList->Clear();
            this->_gameObjectPool->GetComponentList(this->db_bodyList, ::ProjectZ::InGame::Map::ObjectManager::ViewportX, ::ProjectZ::InGame::Map::ObjectManager::ViewportY, ::ProjectZ::InGame::Map::ObjectManager::ViewportW, ::ProjectZ::InGame::Map::ObjectManager::ViewportH, ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Mask);
            for (::ProjectZ::InGame::GameObjects::Base::GameObject* drawTile : ::System::iter(*(this->db_bodyList)))
            {
                ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* body = dynamic_cast<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent*>(drawTile->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index));
                this->DrawRectangle(spriteBatch, (body->BodyBox->Box).Rectangle(), ::Microsoft::Xna::Framework::Color::get_Red());
            }
        }
        if (((::ProjectZ::Game1::DebugBoxMode == 0) || (::ProjectZ::Game1::DebugBoxMode == 5)))
        {
            this->db_damageList->Clear();
            this->_gameObjectPool->GetComponentList(this->db_damageList, ::ProjectZ::InGame::Map::ObjectManager::ViewportX, ::ProjectZ::InGame::Map::ObjectManager::ViewportY, ::ProjectZ::InGame::Map::ObjectManager::ViewportW, ::ProjectZ::InGame::Map::ObjectManager::ViewportH, ::ProjectZ::InGame::GameObjects::Base::Components::InteractComponent::Mask);
            for (::ProjectZ::InGame::GameObjects::Base::GameObject* drawTile : ::System::iter(*(this->db_damageList)))
            {
                ::ProjectZ::InGame::GameObjects::Base::Components::InteractComponent* pushableComponent = dynamic_cast<::ProjectZ::InGame::GameObjects::Base::Components::InteractComponent*>(drawTile->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::InteractComponent::Index));
                this->DrawRectangle(spriteBatch, (pushableComponent->BoxInteractable->Box).Rectangle(), ::Microsoft::Xna::Framework::Color::get_Aqua());
            }
        }
        spriteBatch->End();
    }
    spriteBatch->Begin(static_cast<::Microsoft::Xna::Framework::Graphics::SpriteSortMode>(0), static_cast<::Microsoft::Xna::Framework::Graphics::BlendState*>(nullptr), ::Microsoft::Xna::Framework::Graphics::SamplerState::PointWrap, static_cast<::Microsoft::Xna::Framework::Graphics::DepthStencilState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::RasterizerState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::Effect*>(nullptr), ::System::Nullable<::Microsoft::Xna::Framework::Matrix>((::Microsoft::Xna::Framework::Matrix)(::ProjectZ::InGame::Map::MapManager::Camera->get_TransformMatrix())));
}

auto ::ProjectZ::InGame::Map::ObjectManager::DrawRectangle(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch, ::ProjectZ::Base::RectangleF rectangle, ::Microsoft::Xna::Framework::Color color) -> void {
    spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprWhite, ::Microsoft::Xna::Framework::Vector2((rectangle).X, (rectangle).Y), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(::Microsoft::Xna::Framework::Rectangle(0, 0, static_cast<int32_t>((rectangle).Width), static_cast<int32_t>((rectangle).Height)))), (color * 0.25f));
    float thickness = (1.0f / static_cast<float>(::ProjectZ::Game1::UiScale));
    spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprWhite, ::Microsoft::Xna::Framework::Vector2((rectangle).X, (rectangle).Y), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(::Microsoft::Xna::Framework::Rectangle(0, 0, 1, static_cast<int32_t>(((rectangle).Height * static_cast<float>(::ProjectZ::Game1::UiScale)))))), (color * 0.75f), 0.0f, ::Microsoft::Xna::Framework::Vector2::get_Zero(), thickness, static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0), 0.0f);
    spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprWhite, ::Microsoft::Xna::Framework::Vector2((((rectangle).X + (rectangle).Width) - thickness), (rectangle).Y), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(::Microsoft::Xna::Framework::Rectangle(0, 0, 1, static_cast<int32_t>(((rectangle).Height * static_cast<float>(::ProjectZ::Game1::UiScale)))))), (color * 0.75f), 0.0f, ::Microsoft::Xna::Framework::Vector2::get_Zero(), thickness, static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0), 0.0f);
    spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprWhite, ::Microsoft::Xna::Framework::Vector2((rectangle).X, (rectangle).Y), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(::Microsoft::Xna::Framework::Rectangle(0, 0, static_cast<int32_t>(((rectangle).Width * static_cast<float>(::ProjectZ::Game1::UiScale))), 1))), (color * 0.75f), 0.0f, ::Microsoft::Xna::Framework::Vector2::get_Zero(), thickness, static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0), 0.0f);
    spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprWhite, ::Microsoft::Xna::Framework::Vector2((rectangle).X, (((rectangle).Y + (rectangle).Height) - thickness)), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(::Microsoft::Xna::Framework::Rectangle(0, 0, static_cast<int32_t>(((rectangle).Width * static_cast<float>(::ProjectZ::Game1::UiScale))), 1))), (color * 0.75f), 0.0f, ::Microsoft::Xna::Framework::Vector2::get_Zero(), thickness, static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0), 0.0f);
}

auto ::ProjectZ::InGame::Map::ObjectManager::DrawShadow(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    ::ProjectZ::InGame::Graphics::DrawHelper::StartShadowDrawing();
    this->_drawShadowObjects->Clear();
    this->_gameObjectPool->GetComponentList(this->_drawShadowObjects, static_cast<int32_t>((static_cast<float>((::ProjectZ::InGame::Map::MapManager::Camera->get_X() - (::ProjectZ::Game1::RenderWidth / 2))) / ::ProjectZ::InGame::Map::MapManager::Camera->Scale)), static_cast<int32_t>((static_cast<float>((::ProjectZ::InGame::Map::MapManager::Camera->get_Y() - (::ProjectZ::Game1::RenderHeight / 2))) / ::ProjectZ::InGame::Map::MapManager::Camera->Scale)), static_cast<int32_t>((static_cast<float>(::ProjectZ::Game1::RenderWidth) / ::ProjectZ::InGame::Map::MapManager::Camera->Scale)), static_cast<int32_t>((static_cast<float>(::ProjectZ::Game1::RenderHeight) / ::ProjectZ::InGame::Map::MapManager::Camera->Scale)), ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Mask);
    for (::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject : ::System::iter(*(this->_drawShadowObjects)))
    {
        if ((!gameObject->get_IsActive()))
        {
            continue;
        }
        ::ProjectZ::InGame::GameObjects::Base::Components::Component* __t1{};
        ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent* shadowComponent{};
        if ((!(((shadowComponent = dynamic_cast<::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent*>((__t1 = gameObject->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index)))) != nullptr))))
        {
            continue;
        }
        shadowComponent->Draw->Invoke(spriteBatch);
    }
    ::ProjectZ::InGame::Graphics::DrawHelper::EndShadowDrawing();
}

auto ::ProjectZ::InGame::Map::ObjectManager::DrawLight(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    this->_lightObjectList->Clear();
    this->_gameObjectPool->GetComponentList(this->_lightObjectList, static_cast<int32_t>((static_cast<float>((::ProjectZ::InGame::Map::MapManager::Camera->get_X() - (::ProjectZ::Game1::RenderWidth / 2))) / ::ProjectZ::InGame::Map::MapManager::Camera->Scale)), static_cast<int32_t>((static_cast<float>((::ProjectZ::InGame::Map::MapManager::Camera->get_Y() - (::ProjectZ::Game1::RenderHeight / 2))) / ::ProjectZ::InGame::Map::MapManager::Camera->Scale)), static_cast<int32_t>((static_cast<float>(::ProjectZ::Game1::RenderWidth) / ::ProjectZ::InGame::Map::MapManager::Camera->Scale)), static_cast<int32_t>((static_cast<float>(::ProjectZ::Game1::RenderHeight) / ::ProjectZ::InGame::Map::MapManager::Camera->Scale)), ::ProjectZ::InGame::GameObjects::Base::Components::LightDrawComponent::Mask);
    if (this->_lightObjectList->get_Count() > 1)
    {
        static ::System::Delegate<int32_t(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::ProjectZ::InGame::GameObjects::Base::GameObject*)>* s_lightCmp = nullptr;
        if (!s_lightCmp)
        {
            s_lightCmp = ::System::Delegate<int32_t(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::ProjectZ::InGame::GameObjects::Base::GameObject*)>::New({}, [](::ProjectZ::InGame::GameObjects::Base::GameObject* obj0, ::ProjectZ::InGame::GameObjects::Base::GameObject* obj1) -> int32_t
            {
                ::ProjectZ::InGame::GameObjects::Base::Components::LightDrawComponent* light0 = ::System::cast<::ProjectZ::InGame::GameObjects::Base::Components::LightDrawComponent>(obj0->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::LightDrawComponent::Index));
                ::ProjectZ::InGame::GameObjects::Base::Components::LightDrawComponent* light1 = ::System::cast<::ProjectZ::InGame::GameObjects::Base::Components::LightDrawComponent>(obj1->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::LightDrawComponent::Index));
                if (((static_cast<::System::Object*>(light0) != static_cast<::System::Object*>(nullptr)) && (static_cast<::System::Object*>(light1) != static_cast<::System::Object*>(nullptr))))
                {
                    if ((((light0->Layer == light1->Layer) && (static_cast<::System::Object*>(light0->Owner->EntityPosition) != static_cast<::System::Object*>(nullptr))) && (static_cast<::System::Object*>(light1->Owner->EntityPosition) != static_cast<::System::Object*>(nullptr))))
                    {
                        return (static_cast<int32_t>(light0->Owner->EntityPosition->get_Y()) - static_cast<int32_t>(light1->Owner->EntityPosition->get_Y()));
                    }
                    return (light0->Layer - light1->Layer);
                }
                return 0;
            });
            ::System::gc::pin(s_lightCmp);
        }
        this->_lightObjectList->Sort(s_lightCmp);
    }
    {
        int32_t i = 0;
        for (; (i < this->_lightObjectList->get_Count()); (i++))
        {
            if (this->_lightObjectList->get_Item(i)->get_IsActive())
            {
                { auto __t1 = dynamic_cast<::ProjectZ::InGame::GameObjects::Base::Components::LightDrawComponent*>(this->_lightObjectList->get_Item(i)->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::LightDrawComponent::Index)); if (__t1 != nullptr) { __t1->Draw->Invoke(spriteBatch); } };
            }
        }
    }
}

auto ::ProjectZ::InGame::Map::ObjectManager::DrawBlur(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    this->_drawShadowObjects->Clear();
    this->_gameObjectPool->GetComponentList(this->_drawShadowObjects, static_cast<int32_t>((static_cast<float>((::ProjectZ::InGame::Map::MapManager::Camera->get_X() - (::ProjectZ::Game1::RenderWidth / 2))) / ::ProjectZ::InGame::Map::MapManager::Camera->Scale)), static_cast<int32_t>((static_cast<float>((::ProjectZ::InGame::Map::MapManager::Camera->get_Y() - (::ProjectZ::Game1::RenderHeight / 2))) / ::ProjectZ::InGame::Map::MapManager::Camera->Scale)), static_cast<int32_t>((static_cast<float>(::ProjectZ::Game1::RenderWidth) / ::ProjectZ::InGame::Map::MapManager::Camera->Scale)), static_cast<int32_t>((static_cast<float>(::ProjectZ::Game1::RenderHeight) / ::ProjectZ::InGame::Map::MapManager::Camera->Scale)), ::ProjectZ::InGame::GameObjects::Base::Components::BlurDrawComponent::Mask);
    for (::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject : ::System::iter(*(this->_drawShadowObjects)))
    {
        if (gameObject->get_IsActive())
        {
            { auto __t1 = dynamic_cast<::ProjectZ::InGame::GameObjects::Base::Components::BlurDrawComponent*>(gameObject->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::BlurDrawComponent::Index)); if (__t1 != nullptr) { __t1->Draw->Invoke(spriteBatch); } };
        }
    }
}

auto ::ProjectZ::InGame::Map::ObjectManager::Clear() -> void {
    {
        ::System::Lock __lock2(this->_alwaysAnimateLock);
        {
            this->_alwaysAnimateSet->Clear();
        }
    }
    this->get_AlwaysAnimateObjectsMain()->Clear();
    this->get_AlwaysAnimateObjectsTemp()->Clear();
    this->ObjectList->Clear();
    this->ObjectListB->Clear();
}

auto ::ProjectZ::InGame::Map::ObjectManager::ClearPools() -> void {
    this->_keyChangeListeners->Clear();
    this->_poolSpawnedObjects->Clear();
}

auto ::ProjectZ::InGame::Map::ObjectManager::AddObjectToMap(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, bool isAltObject) -> void {
    if (((static_cast<::System::Object*>(gameObject) == static_cast<::System::Object*>(nullptr)) || gameObject->IsDead))
    {
        return;
    }
    this->_poolSpawnedObjects->Add(gameObject);
    if (((gameObject->ComponentsMask & ::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Mask) == ::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Mask))
    {
        if (isAltObject)
        {
            this->_drawPoolB->AddEntity(gameObject);
        }
        else
        {
            this->_drawPool->AddEntity(gameObject);
        }
    }
    this->_gameObjectPool->AddEntity(gameObject);
    if (((gameObject->ComponentsMask & ::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent::Mask) == ::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent::Mask))
    {
        ::System::Delegate<void()>* listener = dynamic_cast<::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent*>(gameObject->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent::Index))->KeyChangeFunction;
        this->_keyChangeListeners->Add(listener);
    }
}

auto ::ProjectZ::InGame::Map::ObjectManager::RemoveObject(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject) -> void {
    __streamOnRemove(this, gameObject);
    (gameObject->Map = static_cast<::ProjectZ::InGame::Map::Map*>(nullptr));
    this->_poolSpawnedObjects->Remove(gameObject);
    if (((gameObject->ComponentsMask & ::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Mask) == ::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Mask))
    {
        this->_drawPool->RemoveEntity(gameObject);
        this->_drawPoolB->RemoveEntity(gameObject);
    }
    this->_gameObjectPool->RemoveEntity(gameObject);
    if (((gameObject->ComponentsMask & ::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent::Mask) == ::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent::Mask))
    {
        ::System::Delegate<void()>* listener = dynamic_cast<::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent*>(gameObject->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent::Index))->KeyChangeFunction;
        this->_keyChangeListeners->Remove(listener);
    }
}

auto ::ProjectZ::InGame::Map::ObjectManager::ReloadObjects() -> void {
    this->LoadObjects();
}

auto ::ProjectZ::InGame::Map::ObjectManager::TriggerKeyChange() -> void {
    (this->_keyChanged = true);
}

auto ::ProjectZ::InGame::Map::ObjectManager::SpawnObject_GameObject(::ProjectZ::InGame::GameObjects::Base::GameObject* newObject) -> bool {
    if (((static_cast<::System::Object*>(newObject) == static_cast<::System::Object*>(nullptr)) || newObject->IsDead))
    {
        return false;
    }
    this->SpawnObjects->Add(newObject);
    return true;
}

auto ::ProjectZ::InGame::Map::ObjectManager::SpawnObject_s_oA(::System::String* objectId, ::System::Array<::System::Object*>* objectParameter) -> bool {
    if ((::System::String::op_Equality(objectId, static_cast<::System::String*>(nullptr)) || (!::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->ContainsKey(objectId))))
    {
        return false;
    }
    return this->SpawnObject_GameObject(::ProjectZ::InGame::Map::ObjectManager::GetGameObject(this->Owner, objectId, objectParameter));
}

auto ::ProjectZ::InGame::Map::ObjectManager::GetGameObject(::ProjectZ::InGame::Map::Map* owner, ::System::String* objectId, ::System::Array<::System::Object*>* objectParameter) -> ::ProjectZ::InGame::GameObjects::Base::GameObject* {
    if ((!::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectSpawner->ContainsKey(objectId)))
    {
        return static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(nullptr);
    }
    if ((static_cast<::System::Object*>(objectParameter) == static_cast<::System::Object*>(nullptr)))
    {
        (objectParameter = ::ProjectZ::InGame::SaveLoad::MapData::GetParameter(objectId, static_cast<::System::Array<::System::String*>*>(nullptr)));
        (objectParameter->at(1) = ::System::box<int32_t>(0));
        (objectParameter->at(2) = ::System::box<int32_t>(0));
    }
    (objectParameter->at(0) = static_cast<::System::Object*>(owner));
    ::System::Delegate<::ProjectZ::InGame::GameObjects::Base::GameObject*(::System::Array<::System::Object*>*)>* constructor = ::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectSpawner->get_Item(objectId);
    return constructor->Invoke(objectParameter);
}

auto ::ProjectZ::InGame::Map::ObjectManager::GetObjectsOfType_Type(::System::Type* type) -> ::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>* {
    this->_objectTypeList->Clear();
    {
        int32_t i = 0;
        for (; (i < this->_poolSpawnedObjects->get_Count()); (i++))
        {
            if ((this->_poolSpawnedObjects->get_Item(i)->GetType() == type))
            {
                this->_objectTypeList->Add(this->_poolSpawnedObjects->get_Item(i));
            }
        }
    }
    return this->_objectTypeList;
}

auto ::ProjectZ::InGame::Map::ObjectManager::GetObjects(int32_t left, int32_t top, int32_t width, int32_t height) -> ::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>* {
    this->_objectTagAllList->Clear();
    this->_gameObjectPool->GetObjectList(this->_objectTagAllList, left, top, width, height);
    ::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>* outputList = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    for (::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject : ::System::iter(*(this->_objectTagAllList)))
    {
        if ((((((static_cast<::System::Object*>(gameObject->EntityPosition) != static_cast<::System::Object*>(nullptr)) && (static_cast<float>(left) <= (gameObject->EntityPosition->get_X() + static_cast<float>((gameObject->EntitySize).X)))) && (((gameObject->EntityPosition->get_X() + static_cast<float>((gameObject->EntitySize).X)) + static_cast<float>((gameObject->EntitySize).Width)) <= static_cast<float>((left + width)))) && (static_cast<float>(top) <= (gameObject->EntityPosition->get_Y() + static_cast<float>((gameObject->EntitySize).Y)))) && (((gameObject->EntityPosition->get_Y() + static_cast<float>((gameObject->EntitySize).Y)) + static_cast<float>((gameObject->EntitySize).Height)) <= static_cast<float>((top + height)))))
        {
            outputList->Add(gameObject);
        }
    }
    return outputList;
}

auto ::ProjectZ::InGame::Map::ObjectManager::GetObjectsOfType_ListGameObject_Type_i_i_i_i(::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>* outputList, ::System::Type* type, int32_t left, int32_t top, int32_t width, int32_t height) -> void {
    this->_objectTagAllList->Clear();
    this->_gameObjectPool->GetObjectList(this->_objectTagAllList, left, top, width, height);
    for (::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject : ::System::iter(*(this->_objectTagAllList)))
    {
        if ((((((gameObject->GetType() == type) && (static_cast<float>(left) <= ((gameObject->EntityPosition->get_X() + static_cast<float>((gameObject->EntitySize).X)) + static_cast<float>((gameObject->EntitySize).Width)))) && ((gameObject->EntityPosition->get_X() + static_cast<float>((gameObject->EntitySize).X)) <= static_cast<float>((left + width)))) && (static_cast<float>(top) <= ((gameObject->EntityPosition->get_Y() + static_cast<float>((gameObject->EntitySize).Y)) + static_cast<float>((gameObject->EntitySize).Height)))) && ((gameObject->EntityPosition->get_Y() + static_cast<float>((gameObject->EntitySize).Y)) <= static_cast<float>((top + height)))))
        {
            outputList->Add(gameObject);
        }
    }
}

auto ::ProjectZ::InGame::Map::ObjectManager::GetObjectOfType(int32_t left, int32_t top, int32_t width, int32_t height, ::System::Type* type) -> ::ProjectZ::InGame::GameObjects::Base::GameObject* {
    return this->_gameObjectPool->GetObjectOfType(left, top, width, height, type);
}

auto ::ProjectZ::InGame::Map::ObjectManager::GetGameObjectsWithTag(::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>* outputList, ::ProjectZ::InGame::Things::Values_GameObjectTag tag, int32_t left, int32_t top, int32_t width, int32_t height) -> void {
    this->_objectTagAllList->Clear();
    this->_gameObjectPool->GetObjectList(this->_objectTagAllList, left, top, width, height);
    outputList->Clear();
    for (::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject : ::System::iter(*(this->_objectTagAllList)))
    {
        if (((((((gameObject->Tags & tag) != static_cast<::ProjectZ::InGame::Things::Values_GameObjectTag>(0)) && (static_cast<float>(left) <= gameObject->EntityPosition->get_X())) && (gameObject->EntityPosition->get_X() <= static_cast<float>((left + width)))) && (static_cast<float>(top) <= gameObject->EntityPosition->get_Y())) && (gameObject->EntityPosition->get_Y() <= static_cast<float>((top + height)))))
        {
            outputList->Add(gameObject);
        }
    }
}

auto ::ProjectZ::InGame::Map::ObjectManager::GetComponentList(::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>* gameObjectList, int32_t recLeft, int32_t recTop, int32_t recWidth, int32_t recHeight, int32_t componentMask) -> void {
    this->_gameObjectPool->GetComponentList(gameObjectList, recLeft, recTop, recWidth, recHeight, componentMask);
}

auto ::ProjectZ::InGame::Map::ObjectManager::GetCollisionOverlapArea(::ProjectZ::Base::Box box, ::ProjectZ::InGame::Things::Values_CollisionTypes collisionTypes, ::ProjectZ::InGame::Things::Values_CollisionTypes ignoreTypes, int32_t dir, int32_t level) -> float {
    this->_overlapObjects->Clear();
    this->_gameObjectPool->GetComponentList(this->_overlapObjects, static_cast<int32_t>((box).X), static_cast<int32_t>((box).Y), static_cast<int32_t>((box).Width), static_cast<int32_t>((box).Height), ::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Mask);
    ::ProjectZ::Base::RectangleF bodyRec = (box).Rectangle();
    float bodyArea = ((bodyRec).Width * (bodyRec).Height);
    if ((bodyArea <= 0.0f))
    {
        return 0.0f;
    }
    float overlapArea = 0.0f;
    {
        int32_t i = 0;
        for (; (i < this->_overlapObjects->get_Count()); (i++))
        {
            ::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject = this->_overlapObjects->get_Item(i);
            if ((!gameObject->get_IsActive()))
            {
                continue;
            }
            ::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent* collisionObject = dynamic_cast<::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent*>(gameObject->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index));
            if ((((collisionObject->CollisionType & collisionTypes) == static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(0)) || ((collisionObject->CollisionType & ignoreTypes) != static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(0))))
            {
                continue;
            }
            ::ProjectZ::Base::Box collidingBox = ::ProjectZ::Base::Box::Empty;
            if ((!collisionObject->Collision->Invoke(box, dir, level, collidingBox)))
            {
                continue;
            }
            ::ProjectZ::Base::RectangleF intersection = ((collidingBox).Rectangle()).GetIntersection(bodyRec);
            if ((((intersection).Width > 0.0f) && ((intersection).Height > 0.0f)))
            {
                (overlapArea += ((intersection).Width * (intersection).Height));
            }
        }
    }
    return ::System::Math::Min(overlapArea, bodyArea);
}

auto ::ProjectZ::InGame::Map::ObjectManager::Collision_Box_Box_CollisionTypes_CollisionTypes_i_i_BoxR(::ProjectZ::Base::Box box, ::ProjectZ::Base::Box oldBox, ::ProjectZ::InGame::Things::Values_CollisionTypes collisionTypes, ::ProjectZ::InGame::Things::Values_CollisionTypes ignoreTypes, int32_t dir, int32_t level, ::ProjectZ::Base::Box& collidingBox) -> bool {
    this->_collisionObjects->Clear();
    this->_gameObjectPool->GetComponentList(this->_collisionObjects, static_cast<int32_t>((box).X), static_cast<int32_t>((box).Y), static_cast<int32_t>((box).Width), static_cast<int32_t>((box).Height), ::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Mask);
    {
        int32_t i = 0;
        for (; (i < this->_collisionObjects->get_Count()); (i++))
        {
            ::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject = this->_collisionObjects->get_Item(i);
            if ((!gameObject->get_IsActive()))
            {
                continue;
            }
            ::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent* collisionObject = dynamic_cast<::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent*>(gameObject->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index));
            if ((((((collisionObject->CollisionType & collisionTypes) != static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(0)) && ((collisionObject->CollisionType & ignoreTypes) == static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(0))) && collisionObject->Collision->Invoke(box, dir, level, collidingBox)) && (::ProjectZ::Base::Box::op_Equality(oldBox, ::ProjectZ::Base::Box::Empty) || (!collisionObject->Collision->Invoke(oldBox, dir, level, collidingBox)))))
            {
                return true;
            }
        }
    }
    return false;
}

auto ::ProjectZ::InGame::Map::ObjectManager::Collision_Box_Box_CollisionTypes_i_i_BoxR(::ProjectZ::Base::Box box, ::ProjectZ::Base::Box oldBox, ::ProjectZ::InGame::Things::Values_CollisionTypes collisionTypes, int32_t dir, int32_t level, ::ProjectZ::Base::Box& collidingBox) -> bool {
    return this->Collision_Box_Box_CollisionTypes_CollisionTypes_i_i_BoxR(box, oldBox, collisionTypes, ::ProjectZ::InGame::Things::Values_CollisionTypes::None, dir, level, collidingBox);
}

auto ::ProjectZ::InGame::Map::ObjectManager::GetDepth(::ProjectZ::Base::Box box, ::ProjectZ::InGame::Things::Values_CollisionTypes collisionType, float maxDepth) -> float {
    float outDepth = 0.0f;
    ::Microsoft::Xna::Framework::Vector2 center = ::Microsoft::Xna::Framework::Vector2((((box).X + ((box).Width / 2.0f)) / static_cast<float>(::ProjectZ::InGame::Things::Values::TileSize)), (((box).get_Front() - 1.0f) / static_cast<float>(::ProjectZ::InGame::Things::Values::TileSize)));
    if (((((((static_cast<::System::Object*>(this->Owner->HoleMap) != static_cast<::System::Object*>(nullptr)) && (static_cast<::System::Object*>(this->Owner->HoleMap->ArrayTileMap) != static_cast<::System::Object*>(nullptr))) && (0.0f <= (center).X)) && ((center).X < static_cast<float>(this->Owner->HoleMap->ArrayTileMap->GetLength(0)))) && (0.0f <= (center).Y)) && ((center).Y < static_cast<float>(this->Owner->HoleMap->ArrayTileMap->GetLength(1)))))
    {
        ::Microsoft::Xna::Framework::Vector2 distance = (::Microsoft::Xna::Framework::Vector2((static_cast<float>(static_cast<int32_t>((center).X)) + 0.5f), (static_cast<float>(static_cast<int32_t>((center).Y)) + 0.5f)) - center);
        (outDepth = ((this->Owner->HoleMap->ArrayTileMap->at(static_cast<int32_t>((center).X), static_cast<int32_t>((center).Y), 0) < 0) ? 0.0f : (-2.0f * ::System::Math::Clamp((1.0f - ((distance).Length() * 1.5f)), 0.0f, 1.0f))));
    }
    this->_depthObjectList->Clear();
    this->_gameObjectPool->GetComponentList(this->_depthObjectList, static_cast<int32_t>((box).X), static_cast<int32_t>((box).Y), static_cast<int32_t>((box).Width), static_cast<int32_t>((box).Height), ::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Mask);
    float clampDepth = outDepth;
    for (::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject : ::System::iter(*(this->_depthObjectList)))
    {
        if ((!gameObject->get_IsActive()))
        {
            continue;
        }
        float newDepth = outDepth;
        float lowestDepth = this->GetObjectDepth(gameObject, box, collisionType, newDepth);
        if ((lowestDepth < clampDepth))
        {
            (clampDepth = lowestDepth);
        }
        if ((newDepth <= maxDepth))
        {
            (outDepth = newDepth);
        }
    }
    return ::System::MathF::Max(outDepth, clampDepth);
}

auto ::ProjectZ::InGame::Map::ObjectManager::GetObjectDepth(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::ProjectZ::Base::Box box, ::ProjectZ::InGame::Things::Values_CollisionTypes collisionType, float& maxDepth) -> float {
    ::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent* collisionObject = dynamic_cast<::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent*>(gameObject->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index));
    ::ProjectZ::Base::Box collidingBox = ::ProjectZ::Base::Box::Empty;
    if ((((collisionObject->CollisionType & collisionType) != static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(0)) && collisionObject->Collision->Invoke(box, 0, 0, collidingBox)))
    {
        float bottom = ((collidingBox).Z + (collidingBox).Depth);
        if ((bottom < 0.0f))
        {
            ::ProjectZ::Base::RectangleF bodyRec = (box).Rectangle();
            ::ProjectZ::Base::RectangleF intersection = ((collidingBox).Rectangle()).GetIntersection(bodyRec);
            (maxDepth += (bottom * (((intersection).Width * (intersection).Height) / ((bodyRec).Width * (bodyRec).Height))));
            return bottom;
        }
        if ((bottom > maxDepth))
        {
            (maxDepth = bottom);
            return maxDepth;
        }
    }
    return 0.0f;
}

auto ::ProjectZ::InGame::Map::ObjectManager::GetCarryableObjects(::ProjectZ::Base::RectangleF rectangle) -> ::ProjectZ::InGame::GameObjects::Base::GameObject* {
    this->_carriableObjectList->Clear();
    this->_gameObjectPool->GetComponentList(this->_carriableObjectList, static_cast<int32_t>((rectangle).X), static_cast<int32_t>((rectangle).Y), static_cast<int32_t>((rectangle).Width), static_cast<int32_t>((rectangle).Height), ::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent::Mask);
    for (::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject : ::System::iter(*(this->_carriableObjectList)))
    {
        if ((!gameObject->get_IsActive()))
        {
            continue;
        }
        ::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent* component = dynamic_cast<::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent*>(gameObject->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent::Index));
        if ((component->IsActive && (component->Rectangle->Rectangle).Intersects(rectangle)))
        {
            return gameObject;
        }
    }
    return static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(nullptr);
}

auto ::ProjectZ::InGame::Map::ObjectManager::Hit_GameObject_Vector2_Box_HitType_i_b_b(::ProjectZ::InGame::GameObjects::Base::GameObject* originObject, ::Microsoft::Xna::Framework::Vector2 forceOrigin, ::ProjectZ::Base::Box hitBox, ::ProjectZ::InGame::Things::HitType type, int32_t damage, bool doubleDamage, bool multidamage) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    ::Microsoft::Xna::Framework::Vector2 direction{};
    return this->Hit_GameObject_Vector2_Box_HitType_i_b_Vector2R_b(originObject, forceOrigin, hitBox, type, damage, doubleDamage, direction, multidamage);
}

auto ::ProjectZ::InGame::Map::ObjectManager::Hit_GameObject_Vector2_Box_HitType_i_b_Vector2R_b(::ProjectZ::InGame::GameObjects::Base::GameObject* originObject, ::Microsoft::Xna::Framework::Vector2 forceOrigin, ::ProjectZ::Base::Box hitBox, ::ProjectZ::InGame::Things::HitType type, int32_t damage, bool doubleDamage, ::Microsoft::Xna::Framework::Vector2& direction, bool multidamage) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    this->_hittableObjectList->Clear();
    this->_gameObjectPool->GetComponentList(this->_hittableObjectList, static_cast<int32_t>((hitBox).X), static_cast<int32_t>((hitBox).Y), static_cast<int32_t>((hitBox).Width), static_cast<int32_t>((hitBox).Height), ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Mask);
    ::ProjectZ::InGame::Things::Values_HitCollision hitCollision = ::ProjectZ::InGame::Things::Values_HitCollision::None;
    (direction = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    if ((::ProjectZ::InGame::Things::GameSettings::ClassicSword && ((type & ::ProjectZ::InGame::Things::HitType::SwordPoke) != static_cast<::ProjectZ::InGame::Things::HitType>(0))))
    {
        this->ReduceToClosestHittable<::ProjectZ::InGame::GameObjects::Things::ObjBush*>(::System::Delegate<bool(::ProjectZ::InGame::GameObjects::Things::ObjBush*)>::New({}, [=](::ProjectZ::InGame::GameObjects::Things::ObjBush* bush) -> bool
            {
                return (!bush->IsGrass);
            }), hitBox, forceOrigin);
        this->ReduceToClosestHittable<::ProjectZ::InGame::GameObjects::Things::ObjCrystal*>(::System::Delegate<bool(::ProjectZ::InGame::GameObjects::Things::ObjCrystal*)>::New({}, [=](::ProjectZ::InGame::GameObjects::Things::ObjCrystal* crystal) -> bool
            {
                return (!crystal->get_IsHardCrystal());
            }), hitBox, forceOrigin);
    }
    for (::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject : ::System::iter(*(this->_hittableObjectList)))
    {
        if ((!gameObject->get_IsActive()))
        {
            continue;
        }
        if (::System::Object::ReferenceEquals(static_cast<::System::Object*>(gameObject), static_cast<::System::Object*>(originObject)))
        {
            continue;
        }
        ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* bodyComponent = dynamic_cast<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent*>(gameObject->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index));
        ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent* damageFieldComponent = dynamic_cast<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent*>(gameObject->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index));
        ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* hittableComponent = dynamic_cast<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent*>(gameObject->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index));
        if (((!hittableComponent->IsActive) || (!(hittableComponent->HittableBox->Box).Intersects(hitBox))))
        {
            continue;
        }
        if ((((type & ::ProjectZ::InGame::Things::HitType::ClassicSword) != static_cast<::ProjectZ::InGame::Things::HitType>(0)) && (!hittableComponent->RespondClassicSword)))
        {
            continue;
        }
        if ((((type & ::ProjectZ::InGame::Things::HitType::CrystalSmash) != static_cast<::ProjectZ::InGame::Things::HitType>(0)) && (!hittableComponent->RespondCrystalSmash)))
        {
            continue;
        }
        (direction = ((hittableComponent->HittableBox->Box).get_Center() - forceOrigin));
        if ((direction != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
        {
            (direction).Normalize();
        }
        if (((((((type == ::ProjectZ::InGame::Things::HitType::Bow) && hittableComponent->ArrowMultiplier) || ((type == ::ProjectZ::InGame::Things::HitType::Bomb) && hittableComponent->BombMultiplier)) || ((type == ::ProjectZ::InGame::Things::HitType::BombArrow) && hittableComponent->BombMultiplier)) || ((type == ::ProjectZ::InGame::Things::HitType::MagicRod) && hittableComponent->MagicRodMultiplier)) || ((type == ::ProjectZ::InGame::Things::HitType::ThrownObject) && hittableComponent->ThrownMultiplier)))
        {
            (damage = 4);
        }
        if (((type == ::ProjectZ::InGame::Things::HitType::Boomerang) && hittableComponent->BoomerangMultiplier))
        {
            (damage = 24);
        }
        if (::ProjectZ::InGame::Things::GameSettings::ChOneHitKills)
        {
            (damage = 1000);
        }
        (hitCollision |= hittableComponent->Hit->Invoke(originObject, direction, type, damage, doubleDamage));
        if ((((!multidamage) && (hitCollision != ::ProjectZ::InGame::Things::Values_HitCollision::None)) && (hitCollision != ::ProjectZ::InGame::Things::Values_HitCollision::NoneBlocking)))
        {
            return hitCollision;
        }
    }
    return hitCollision;
}

auto ::ProjectZ::InGame::Map::ObjectManager::ApplyImpactOffset(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::Base::Box pushBox, ::ProjectZ::Base::Box pushableBox) -> ::Microsoft::Xna::Framework::Vector2 {
    float nudgeScale = 0.85f;
    bool primaryX = (::System::Math::Abs((direction).X) >= ::System::Math::Abs((direction).Y));
    float offset = float{};
    float halfExtent = float{};
    float primaryMag = float{};
    if (primaryX)
    {
        (offset = (((pushableBox).get_Center()).Y - ((pushBox).get_Center()).Y));
        (halfExtent = (((pushBox).Height + (pushableBox).Height) * 0.5f));
        (primaryMag = ::System::Math::Abs((direction).X));
    }
    else
    {
        (offset = (((pushableBox).get_Center()).X - ((pushBox).get_Center()).X));
        (halfExtent = (((pushBox).Width + (pushableBox).Width) * 0.5f));
        (primaryMag = ::System::Math::Abs((direction).Y));
    }
    float nudge = ((halfExtent > 0.0f) ? ::Microsoft::Xna::Framework::MathHelper::Clamp((offset / halfExtent), -1.0f, 1.0f) : 0.0f);
    (nudge *= (nudgeScale * primaryMag));
    return (primaryX ? ::Microsoft::Xna::Framework::Vector2((direction).X, ((direction).Y + nudge)) : ::Microsoft::Xna::Framework::Vector2(((direction).X + nudge), (direction).Y));
}

auto ::ProjectZ::InGame::Map::ObjectManager::PushObject(::ProjectZ::Base::Box box, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent* {
    this->_pushableObjectList->Clear();
    this->_gameObjectPool->GetComponentList(this->_pushableObjectList, static_cast<int32_t>((box).X), static_cast<int32_t>((box).Y), static_cast<int32_t>((box).Width), static_cast<int32_t>((box).Height), ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Mask);
    ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent* outPushComponent = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent*>(nullptr);
    for (::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject : ::System::iter(*(this->_pushableObjectList)))
    {
        if (((!gameObject->get_IsActive()) || gameObject->ShieldDeflect))
        {
            continue;
        }
        ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent* pushableComponent = dynamic_cast<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent*>(gameObject->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index));
        if (((pushableComponent->IsActive && ((pushableComponent->LastPushTime + static_cast<double>(pushableComponent->CooldownTime)) < ::ProjectZ::Game1::TotalGameTime)) && (box).Intersects(pushableComponent->PushableBox->Box)))
        {
            if (((pushableComponent->InertiaTime > 0) && (type == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Continues)))
            {
                if ((pushableComponent->LastWaitTime >= ::ProjectZ::Game1::TotalGameTimeLast))
                {
                    (pushableComponent->InertiaCounter -= ::ProjectZ::Game1::DeltaTime);
                    if (((pushableComponent->InertiaCounter <= 0.0f) && pushableComponent->Push->Invoke(direction, type)))
                    {
                        (pushableComponent->InertiaCounter = static_cast<float>(pushableComponent->InertiaTime));
                        (pushableComponent->LastPushTime = ::ProjectZ::Game1::TotalGameTime);
                        (pushableComponent->LastPushDirection = direction);
                        (outPushComponent = pushableComponent);
                    }
                }
                else
                {
                    (pushableComponent->InertiaCounter = static_cast<float>(pushableComponent->InertiaTime));
                }
                (pushableComponent->LastWaitTime = ::ProjectZ::Game1::TotalGameTime);
            }
            else
            {
                ::Microsoft::Xna::Framework::Vector2 pushDirection = ((type == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact) ? ::ProjectZ::InGame::Map::ObjectManager::ApplyImpactOffset(direction, box, pushableComponent->PushableBox->Box) : direction);
                if (pushableComponent->Push->Invoke(pushDirection, type))
                {
                    (pushableComponent->LastPushTime = ::ProjectZ::Game1::TotalGameTime);
                    (pushableComponent->LastPushDirection = pushDirection);
                    (outPushComponent = pushableComponent);
                }
            }
        }
    }
    return outPushComponent;
}

auto ::ProjectZ::InGame::Map::ObjectManager::InteractWithObject(::ProjectZ::Base::Box box) -> bool {
    this->_interactableObjectList->Clear();
    this->_gameObjectPool->GetComponentList(this->_interactableObjectList, static_cast<int32_t>((box).X), static_cast<int32_t>((box).Y), static_cast<int32_t>((box).Width), static_cast<int32_t>((box).Height), ::ProjectZ::InGame::GameObjects::Base::Components::InteractComponent::Mask);
    for (::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject : ::System::iter(*(this->_interactableObjectList)))
    {
        if ((!gameObject->get_IsActive()))
        {
            continue;
        }
        if ((gameObject->GetType() == ::System::TypeOf<::ProjectZ::InGame::GameObjects::NPCs::ObjRaccoon>()))
        {
            int32_t index_ = (::ProjectZ::InGame::Things::GameSettings::SwapButtons ? 1 : 0);
            if (((static_cast<::System::Object*>(::ProjectZ::Game1::GameManager->Equipment->at(index_)) != static_cast<::System::Object*>(nullptr)) && ::System::String::op_Equality(::ProjectZ::Game1::GameManager->Equipment->at(index_)->Name, __S(83))))
            {
                return false;
            }
        }
        ::ProjectZ::InGame::GameObjects::Base::Components::InteractComponent* component = dynamic_cast<::ProjectZ::InGame::GameObjects::Base::Components::InteractComponent*>(gameObject->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::InteractComponent::Index));
        if (((component->IsActive && (component->BoxInteractable->Box).Intersects(box)) && component->InteractFunction->Invoke()))
        {
            return true;
        }
    }
    return false;
}


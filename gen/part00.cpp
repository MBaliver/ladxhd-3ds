// Generated. Do not edit.
#include "types_impl.h"
#include <string>
#include <unordered_map>
namespace plat { bool tune(const char*); }
namespace dual { void loadingTick(float progress); void loadingDone(); }   // runtime/load_indicator.cpp
// ---- PhotoOverlay.cs
auto ::ProjectZ::InGame::Overlay::PhotoOverlay::LoadPhotoImages() -> void {
    (this->_spritePhotos = ::System::Array<::ProjectZ::InGame::Graphics::DictAtlasEntry*>::New(12));
    {
        int32_t i = 0;
        for (; (i < 12); (i++))
        {
            (this->_spritePhotos->at(i) = ::ProjectZ::InGame::Graphics::Resources::GetPhotoSprite(::System::String::Concat(__S(19), ::System::ToStr((i + 1)))));
        }
    }
    (this->_spriteNop = ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(20)));
    (this->_spriteOk = ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(21)));
    (this->_spriteCancel = ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(22)));
    (this->_spritePrint = ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(23)));
}

auto ::ProjectZ::InGame::Overlay::PhotoOverlay::Load() -> void {
    this->LoadPhotoImages();
    (this->_spriteBook = ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(24)));
    (this->_spriteCursor = ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(25)));
    (this->_spriteButtonRed = ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(26)));
    (this->_spriteButtonYellow = ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(27)));
    (this->_spriteText_A = ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(28)));
    (this->_spriteText_B = ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(29)));
    (this->_spriteText_X = ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(30)));
    (this->_spriteText_O = ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(31)));
}

auto ::ProjectZ::InGame::Overlay::PhotoOverlay::Reload() -> void {
    this->LoadPhotoImages();
}

auto ::ProjectZ::InGame::Overlay::PhotoOverlay::OnOpen() -> void {
    (this->_isShowingImage = false);
    (this->_transitionCounter = 0.0f);
    (this->_transitionValue = 0.0f);
    (this->_cursorIndex = 0);
    (this->_hideButtons = false);
    (this->_confirmPrint = false);
    {
        int32_t i = 0;
        for (; (i < 12); (i++))
        {
            (this->_unlockState->at(i) = (!::System::String::IsNullOrEmpty(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(::System::String::Concat(__S(19), ::System::ToStr((i + 1)))))));
        }
    }
    ::System::String* altPhoto = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(__S(32));
    bool useAltPhoto = (!::System::String::IsNullOrEmpty(altPhoto));
    (this->_spritePhotos->at(0) = ::ProjectZ::InGame::Graphics::Resources::GetPhotoSprite((useAltPhoto ? __S(32) : __S(33))));
    ::ProjectZ::IPhotoPrintService* printService = ::ProjectZ::Game1::get_PhotoPrintService();
    (this->_canPrint = (printService->get_IsSupported() && (!::System::String::IsNullOrEmpty(printService->get_DefaultPrinter()))));
}

auto ::ProjectZ::InGame::Overlay::PhotoOverlay::Update() -> void {
    int32_t printResult = ::System::Threading::Interlocked::Exchange(this->_printResult, 0);
    if ((printResult != 0))
    {
        (this->_isPrinting = false);
        ::System::String* printSound = ((printResult == 1) ? __S(34) : __S(35));
        ::System::String* printString = ((printResult == 1) ? __S(36) : __S(37));
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(printSound, true, 1.0f, 0.0f, false, 0.0f);
        (this->_printMessage = ::ProjectZ::Game1::LanguageManager->GetString(printString, __S(38), false, false));
        (this->_printMessageCounter = 2500.0f);
    }
    if ((this->_printMessageCounter > 0.0f))
    {
        (this->_printMessageCounter -= ::ProjectZ::Game1::DeltaTime);
        if ((this->_printMessageCounter <= 0.0f))
        {
            (this->_printMessage = static_cast<::System::String*>(nullptr));
        }
    }
    ::Microsoft::Xna::Framework::Point cursorPoint = this->CursorPosition(this->_cursorIndex);
    if ((!this->_isShowingImage))
    {
        if (::ProjectZ::InGame::Controls::ControlHandler::ButtonPressed(::ProjectZ::InGame::Controls::ControlHandler::ConfirmButton, false))
        {
            (this->_cursorPressed = true);
            if ((this->_cursorCounter > 100.0f))
            {
                (this->_cursorCounter = (200.0f - this->_cursorCounter));
            }
            if (this->_unlockState->at(this->_cursorIndex))
            {
                (this->_isShowingImage = true);
                ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(39), true, 1.0f, 0.0f, false, 0.0f);
            }
            else
            {
                ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(35), true, 1.0f, 0.0f, false, 0.0f);
            }
        }
        else
        {
            if (::ProjectZ::InGame::Controls::ControlHandler::ButtonPressed(::ProjectZ::InGame::Controls::CButtons::Left, false))
            {
                ((cursorPoint).X--);
            }
            if (::ProjectZ::InGame::Controls::ControlHandler::ButtonPressed(::ProjectZ::InGame::Controls::CButtons::Right, false))
            {
                ((cursorPoint).X++);
            }
            if (::ProjectZ::InGame::Controls::ControlHandler::ButtonPressed(::ProjectZ::InGame::Controls::CButtons::Up, false))
            {
                ((cursorPoint).Y--);
            }
            if (::ProjectZ::InGame::Controls::ControlHandler::ButtonPressed(::ProjectZ::InGame::Controls::CButtons::Down, false))
            {
                ((cursorPoint).Y++);
            }
            if (((cursorPoint).X < 0))
            {
                ((cursorPoint).X += 4);
            }
            if (((cursorPoint).X > 3))
            {
                ((cursorPoint).X -= 4);
            }
            if (((cursorPoint).Y < 0))
            {
                ((cursorPoint).Y += 3);
            }
            if (((cursorPoint).Y > 2))
            {
                ((cursorPoint).Y -= 3);
            }
        }
        if (::ProjectZ::InGame::Controls::ControlHandler::ButtonPressed(::ProjectZ::InGame::Controls::ControlHandler::CancelButton, false))
        {
            ::ProjectZ::Game1::GameManager->InGameOverlay->CloseOverlay();
        }
    }
    else
    {
        if (this->_confirmPrint)
        {
            if (::ProjectZ::InGame::Controls::ControlHandler::ButtonPressed(::ProjectZ::InGame::Controls::ControlHandler::ConfirmButton, false))
            {
                (this->_confirmPrint = false);
                this->PrintCurrentPhoto();
            }
            else
            {
                if (::ProjectZ::InGame::Controls::ControlHandler::ButtonPressed(::ProjectZ::InGame::Controls::ControlHandler::CancelButton, false))
                {
                    (this->_confirmPrint = false);
                    (this->_printMessage = static_cast<::System::String*>(nullptr));
                    (this->_printMessageCounter = 0.0f);
                    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(39), true, 1.0f, 0.0f, false, 0.0f);
                }
            }
        }
        else
        {
            if (::ProjectZ::InGame::Controls::ControlHandler::ButtonPressed(::ProjectZ::InGame::Controls::ControlHandler::ConfirmButton, false))
            {
                if ((!this->_canPrint))
                {
                    (this->_hideButtons = (!this->_hideButtons));
                    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(34), true, 1.0f, 0.0f, false, 0.0f);
                }
                else
                {
                    if ((!this->_isPrinting))
                    {
                        (this->_confirmPrint = true);
                        (this->_printMessage = ::ProjectZ::Game1::LanguageManager->GetString(__S(40), __S(38), false, false));
                        (this->_printMessageCounter = 3.4028235E+38f);
                        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(34), true, 1.0f, 0.0f, false, 0.0f);
                    }
                }
            }
            if (::ProjectZ::InGame::Controls::ControlHandler::ButtonPressed(::ProjectZ::InGame::Controls::ControlHandler::CancelButton, false))
            {
                (this->_isShowingImage = false);
                (this->_transitionCounter = 125.0f);
                (this->_hideButtons = false);
                ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(39), true, 1.0f, 0.0f, false, 0.0f);
            }
        }
    }
    if ((this->_isShowingImage && (this->_transitionCounter < 125.0f)))
    {
        (this->_transitionCounter += ::ProjectZ::Game1::DeltaTime);
        if ((this->_transitionCounter > 125.0f))
        {
            (this->_transitionCounter = 125.0f);
        }
        (this->_transitionValue = ::System::Math::Clamp((this->_transitionCounter / 125.0f), 0.0f, 1.0f));
    }
    else
    {
        if (((!this->_isShowingImage) && (this->_transitionCounter > 0.0f)))
        {
            (this->_transitionCounter -= ::ProjectZ::Game1::DeltaTime);
            if ((this->_transitionCounter < 0.0f))
            {
                (this->_transitionCounter = 0.0f);
            }
            (this->_transitionValue = (this->_transitionCounter / 125.0f));
            (this->_cursorState = ::System::MathF::Sin(((this->_transitionValue * 3.1415927f) * 0.5f)));
        }
    }
    if (this->_cursorPressed)
    {
        (this->_cursorCounter += ::ProjectZ::Game1::DeltaTime);
        if ((this->_cursorCounter >= 200.0f))
        {
            (this->_cursorCounter = 0.0f);
            (this->_cursorPressed = false);
        }
        (this->_cursorState = ::System::MathF::Sin(((this->_cursorCounter / 200.0f) * 3.1415927f)));
    }
    int32_t cursorIndexNew = this->CursorIndex(cursorPoint);
    if ((this->_cursorIndex != cursorIndexNew))
    {
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(41), true, 1.0f, 0.0f, false, 0.0f);
        (this->_cursorIndex = cursorIndexNew);
    }
}

auto ::ProjectZ::InGame::Overlay::PhotoOverlay::PrintCurrentPhoto() -> void {
    if (this->_isPrinting)
    {
        return;
    }
    ::ProjectZ::IPhotoPrintService* printService = ::ProjectZ::Game1::get_PhotoPrintService();
    ::System::String* printerName = (printService->get_IsSupported() ? printService->get_DefaultPrinter() : static_cast<::System::String*>(nullptr));
    if (::System::String::IsNullOrEmpty(printerName))
    {
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(35), true, 1.0f, 0.0f, false, 0.0f);
        (this->_printMessage = ::ProjectZ::Game1::LanguageManager->GetString(__S(42), __S(38), false, false));
        (this->_printMessageCounter = 2500.0f);
        return;
    }
    ::ProjectZ::InGame::Graphics::DictAtlasEntry* photo = this->_spritePhotos->at(this->_cursorIndex);
    int32_t texelScale = ::ProjectZ::InGame::Graphics::HdTexture::GetScale(photo->Texture);
    ::Microsoft::Xna::Framework::Rectangle source = ::Microsoft::Xna::Framework::Rectangle(((photo->SourceRectangle).X * texelScale), ((photo->SourceRectangle).Y * texelScale), ((photo->SourceRectangle).Width * texelScale), ((photo->SourceRectangle).Height * texelScale));
    ::System::Array<::Microsoft::Xna::Framework::Color>* pixels = ::System::Array<::Microsoft::Xna::Framework::Color>::New(((source).Width * (source).Height));
    photo->Texture->GetData<::Microsoft::Xna::Framework::Color>(0, ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(source)), pixels, 0, pixels->get_Length());
    ::System::Array<uint8_t>* byteArray = ::System::Array<uint8_t>::New((pixels->get_Length() * 4));
    {
        int32_t p = 0;
        for (; (p < pixels->get_Length()); (p++))
        {
            (byteArray->at((p * 4)) = (pixels->at(p)).get_R());
            (byteArray->at(((p * 4) + 1)) = (pixels->at(p)).get_G());
            (byteArray->at(((p * 4) + 2)) = (pixels->at(p)).get_B());
            (byteArray->at(((p * 4) + 3)) = (pixels->at(p)).get_A());
        }
    }
    ::System::String* jobName = ::System::String::Concat(__S(43), ::System::ToStr((this->_cursorIndex + 1)));
    ::ProjectZ::PhotoPrintJob job = ::ProjectZ::PhotoPrintJob(byteArray, (source).Width, (source).Height, jobName, 1, false, 4.0f);
    (this->_isPrinting = true);
    (this->_printMessage = ::ProjectZ::Game1::LanguageManager->GetString(__S(44), __S(38), false, false));
    (this->_printMessageCounter = 3.4028235E+38f);
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(34), true, 1.0f, 0.0f, false, 0.0f);
    printService->Print(printerName, job, ::System::Delegate<void(bool, ::System::String*)>::New({static_cast<::System::Object*>(this)}, [=, this](bool success, ::System::String* error) -> void
        {
            ::System::Threading::Interlocked::Exchange(this->_printResult, (success ? 1 : 2));
            return;
        }));
}

auto ::ProjectZ::InGame::Overlay::PhotoOverlay::CursorPosition(int32_t index_) -> ::Microsoft::Xna::Framework::Point {
    return ::Microsoft::Xna::Framework::Point(((index_ % 2) + ((index_ / 6) * 2)), ((index_ % 6) / 2));
}

auto ::ProjectZ::InGame::Overlay::PhotoOverlay::CursorIndex(::Microsoft::Xna::Framework::Point position) -> int32_t {
    return ((((position).X % 2) + (((position).X / 2) * 6)) + ((position).Y * 2));
}

auto ::ProjectZ::InGame::Overlay::PhotoOverlay::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch, float transparency) -> void {
    std::function<void(bool)> SetGrid;
    std::function<void(::ProjectZ::InGame::Graphics::DictAtlasEntry*, ::Microsoft::Xna::Framework::Vector2, ::Microsoft::Xna::Framework::Color, ::Microsoft::Xna::Framework::Vector2, ::Microsoft::Xna::Framework::Vector2)> DrawSprite;
    int32_t scale = (::ProjectZ::Game1::UiScale + ::ProjectZ::InGame::Things::GameSettings::SeqScaleAmplify);
    bool useGrid = (((::ProjectZ::InGame::Things::GameSettings::PixelSnapping && ::ProjectZ::InGame::Things::GameSettings::PixelGrid) && (scale >= 2)) && (static_cast<::System::Object*>(::ProjectZ::InGame::Graphics::Resources::PixelGrid) != static_cast<::System::Object*>(nullptr)));
    bool gridActive = false;
    SetGrid = [&](bool enabled) -> void
    {
        if (((!useGrid) || (gridActive == enabled)))
        {
            return;
        }
        ::Microsoft::Xna::Framework::Graphics::Effect* pixelGrid = (enabled ? ::ProjectZ::InGame::Graphics::Resources::PixelGrid : static_cast<::Microsoft::Xna::Framework::Graphics::Effect*>(nullptr));
        spriteBatch->End();
        spriteBatch->Begin((enabled ? static_cast<::Microsoft::Xna::Framework::Graphics::SpriteSortMode>(1) : static_cast<::Microsoft::Xna::Framework::Graphics::SpriteSortMode>(0)), static_cast<::Microsoft::Xna::Framework::Graphics::BlendState*>(nullptr), ::Microsoft::Xna::Framework::Graphics::SamplerState::PointClamp, static_cast<::Microsoft::Xna::Framework::Graphics::DepthStencilState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::RasterizerState*>(nullptr), pixelGrid, ::System::Nullable<::Microsoft::Xna::Framework::Matrix>((::Microsoft::Xna::Framework::Matrix)(::ProjectZ::Game1::get_GetMatrix())));
        (gridActive = enabled);
        return;
    };
    DrawSprite = [&](::ProjectZ::InGame::Graphics::DictAtlasEntry* sprite, ::Microsoft::Xna::Framework::Vector2 position, ::Microsoft::Xna::Framework::Color color, ::Microsoft::Xna::Framework::Vector2 drawScale, ::Microsoft::Xna::Framework::Vector2 origin) -> void
    {
        if (gridActive)
        {
            float width = static_cast<float>(::ProjectZ::InGame::Graphics::HdTexture::LogicalWidth(sprite->Texture));
            float height = static_cast<float>(::ProjectZ::InGame::Graphics::HdTexture::LogicalHeight(sprite->Texture));
            { auto __t1 = ::ProjectZ::InGame::Graphics::Resources::PixelGrid->get_Parameters()->get_Item(__S(45)); if (__t1 != nullptr) { __t1->SetValue(::Microsoft::Xna::Framework::Vector2(width, height)); } };
        }
        spriteBatch->Draw(sprite->Texture, position, ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(sprite->SourceRectangle)), color, 0.0f, origin, drawScale, static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0), 0.0f);
        return;
    };
    if (useGrid)
    {
        { auto __t2 = ::ProjectZ::InGame::Graphics::Resources::PixelGrid->get_Parameters()->get_Item(__S(46)); if (__t2 != nullptr) { __t2->SetValue(::ProjectZ::Game1::PixelGridAlpha); } };
        { auto __t3 = ::ProjectZ::InGame::Graphics::Resources::PixelGrid->get_Parameters()->get_Item(__S(47)); if (__t3 != nullptr) { __t3->SetValue(::Microsoft::Xna::Framework::Vector2::get_Zero()); } };
        SetGrid(true);
    }
    ::Microsoft::Xna::Framework::Vector2 bookPosition = ::Microsoft::Xna::Framework::Vector2(static_cast<float>(((::ProjectZ::Game1::WindowWidth / 2) - (((this->_spriteBook->SourceRectangle).Width * scale) / 2))), static_cast<float>(((::ProjectZ::Game1::WindowHeight / 2) - (((this->_spriteBook->SourceRectangle).Height * scale) / 2))));
    int32_t textBoxY = (::ProjectZ::Game1::GameManager->InGameOverlay->TextboxOverlay->DialogBoxTextBox).Y;
    float bookBottom = ((bookPosition).Y + static_cast<float>(((this->_spriteBook->SourceRectangle).Height * scale)));
    if ((bookBottom > static_cast<float>((textBoxY - (6 * scale)))))
    {
        ((bookPosition).Y -= (bookBottom - static_cast<float>((textBoxY - (6 * scale)))));
    }
    (bookPosition = ::Microsoft::Xna::Framework::Vector2(::System::MathF::Round((bookPosition).X), ::System::MathF::Round((bookPosition).Y)));
    DrawSprite(this->_spriteBook, bookPosition, (::Microsoft::Xna::Framework::Color::get_White() * transparency), ::Microsoft::Xna::Framework::Vector2(static_cast<float>(scale)), ::Microsoft::Xna::Framework::Vector2::get_Zero());
    {
        int32_t i = 0;
        for (; (i < 12); (i++))
        {
            ::ProjectZ::InGame::Graphics::DictAtlasEntry* imageSprite = (this->_unlockState->at(i) ? this->_spriteOk : this->_spriteNop);
            int32_t posX = ((27 + ((i % 2) * 32)) + ((i / 6) * 88));
            int32_t posY = (19 + (((i % 6) / 2) * 32));
            ::Microsoft::Xna::Framework::Vector2 vecP = (::Microsoft::Xna::Framework::Vector2(static_cast<float>(posX), static_cast<float>(posY)) * static_cast<float>(scale));
            ::Microsoft::Xna::Framework::Vector2 vecO = (::Microsoft::Xna::Framework::Vector2(static_cast<float>(((imageSprite->SourceRectangle).Width / 2)), 0.0f) * static_cast<float>(scale));
            ::Microsoft::Xna::Framework::Vector2 position = ((bookPosition + vecP) - vecO);
            DrawSprite(imageSprite, position, (::Microsoft::Xna::Framework::Color::get_White() * transparency), ::Microsoft::Xna::Framework::Vector2(static_cast<float>(scale)), ::Microsoft::Xna::Framework::Vector2::get_Zero());
        }
    }
    if ((this->_transitionValue < 1.0f))
    {
        int32_t cursorX = ((12 + ((this->_cursorIndex % 2) * 32)) + ((this->_cursorIndex / 6) * 88));
        int32_t cursorY = (8 + (((this->_cursorIndex % 6) / 2) * 32));
        ::Microsoft::Xna::Framework::Vector2 cursorVecP = (::Microsoft::Xna::Framework::Vector2(static_cast<float>(cursorX), static_cast<float>(cursorY)) * static_cast<float>(scale));
        ::Microsoft::Xna::Framework::Vector2 cursorVecO1 = (::Microsoft::Xna::Framework::Vector2(21.0f, 21.0f) * static_cast<float>(scale));
        ::Microsoft::Xna::Framework::Vector2 cursorVecO2 = ((::Microsoft::Xna::Framework::Vector2(2.0f, 2.0f) * static_cast<float>(scale)) * this->_cursorState);
        ::Microsoft::Xna::Framework::Vector2 cursorPosition = (((bookPosition + cursorVecP) + cursorVecO1) - cursorVecO2);
        ::Microsoft::Xna::Framework::Vector2 cursorFinalPos = ::Microsoft::Xna::Framework::Vector2(::System::MathF::Round((cursorPosition).X), ::System::MathF::Round((cursorPosition).Y));
        DrawSprite(this->_spriteCursor, cursorFinalPos, (::Microsoft::Xna::Framework::Color::get_White() * transparency), ::Microsoft::Xna::Framework::Vector2(static_cast<float>(scale)), ::Microsoft::Xna::Framework::Vector2::get_Zero());
    }
    if ((this->_transitionValue > 0.0f))
    {
        ::ProjectZ::InGame::Graphics::DictAtlasEntry* photo = this->_spritePhotos->at(this->_cursorIndex);
        ::Microsoft::Xna::Framework::Vector2 startPos = (bookPosition + (::Microsoft::Xna::Framework::Vector2(static_cast<float>(((27 + ((this->_cursorIndex % 2) * 32)) + ((this->_cursorIndex / 6) * 88))), static_cast<float>((27 + (((this->_cursorIndex % 6) / 2) * 32)))) * static_cast<float>(scale)));
        ::Microsoft::Xna::Framework::Vector2 target = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((::ProjectZ::Game1::WindowWidth / 2)), static_cast<float>((::ProjectZ::Game1::WindowHeight / 2)));
        (target = (bookPosition + ::Microsoft::Xna::Framework::Vector2((::System::MathF::Round((((target).X - (bookPosition).X) / static_cast<float>(scale))) * static_cast<float>(scale)), (::System::MathF::Round((((target).Y - (bookPosition).Y) / static_cast<float>(scale))) * static_cast<float>(scale)))));
        ::Microsoft::Xna::Framework::Vector2 position = ::Microsoft::Xna::Framework::Vector2::Lerp(startPos, target, this->_transitionValue);
        ::Microsoft::Xna::Framework::Color color = ((::Microsoft::Xna::Framework::Color::get_White() * transparency) * this->_transitionValue);
        ::Microsoft::Xna::Framework::Vector2 origin = ::Microsoft::Xna::Framework::Vector2((static_cast<float>((photo->SourceRectangle).Width) / 2.0f), (static_cast<float>((photo->SourceRectangle).Height) / 2.0f));
        ::Microsoft::Xna::Framework::Vector2 vecscale = ::Microsoft::Xna::Framework::Vector2((static_cast<float>(scale) * (0.1f + (this->_transitionValue * 0.9f))));
        bool zooming = (this->_transitionValue < 1.0f);
        if (zooming)
        {
            SetGrid(false);
        }
        else
        {
            (origin = ::Microsoft::Xna::Framework::Vector2(::System::MathF::Round((origin).X), ::System::MathF::Round((origin).Y)));
        }
        DrawSprite(photo, position, color, vecscale, origin);
        if (zooming)
        {
            SetGrid(true);
        }
        if (((this->_transitionCounter >= 125.0f) && (!this->_hideButtons)))
        {
            ::ProjectZ::InGame::Graphics::DictAtlasEntry* buttonSpriteTop{};
            ::ProjectZ::InGame::Graphics::DictAtlasEntry* buttonSpriteBot{};
            ([&]() { auto __t4 = ([&]() -> ::System::ValueTuple<::ProjectZ::InGame::Graphics::DictAtlasEntry*, ::ProjectZ::InGame::Graphics::DictAtlasEntry*> {  auto __t5 = ::ProjectZ::InGame::Things::GameSettings::Controller; {  if (::System::String::op_Equality(__t5, __S(48))) return ::System::ValueTuple<::ProjectZ::InGame::Graphics::DictAtlasEntry*, ::ProjectZ::InGame::Graphics::DictAtlasEntry*>(::System::ValueTuple<::ProjectZ::InGame::Graphics::DictAtlasEntry*, ::ProjectZ::InGame::Graphics::DictAtlasEntry*>(this->_spriteText_A, this->_spriteText_B)); } {  if (::System::String::op_Equality(__t5, __S(49))) return ::System::ValueTuple<::ProjectZ::InGame::Graphics::DictAtlasEntry*, ::ProjectZ::InGame::Graphics::DictAtlasEntry*>(::System::ValueTuple<::ProjectZ::InGame::Graphics::DictAtlasEntry*, ::ProjectZ::InGame::Graphics::DictAtlasEntry*>(this->_spriteText_A, this->_spriteText_B /* 3DS port (hand edit): same layout as XBox */)); } {  if (::System::String::op_Equality(__t5, __S(50))) return ::System::ValueTuple<::ProjectZ::InGame::Graphics::DictAtlasEntry*, ::ProjectZ::InGame::Graphics::DictAtlasEntry*>(::System::ValueTuple<::ProjectZ::InGame::Graphics::DictAtlasEntry*, ::ProjectZ::InGame::Graphics::DictAtlasEntry*>(this->_spriteText_X, this->_spriteText_O)); } {  if (true) return ::System::ValueTuple<::ProjectZ::InGame::Graphics::DictAtlasEntry*, ::ProjectZ::InGame::Graphics::DictAtlasEntry*>(::System::ValueTuple<::ProjectZ::InGame::Graphics::DictAtlasEntry*, ::ProjectZ::InGame::Graphics::DictAtlasEntry*>(this->_spriteText_A, this->_spriteText_B)); } return ::System::switch_fail<::System::ValueTuple<::ProjectZ::InGame::Graphics::DictAtlasEntry*, ::ProjectZ::InGame::Graphics::DictAtlasEntry*>>(); }()); buttonSpriteTop = __t4.Item1; buttonSpriteBot = __t4.Item2; }());
            int32_t centerX = (::ProjectZ::Game1::WindowWidth / 2);
            int32_t centerY = (::ProjectZ::Game1::WindowHeight / 2);
            ::Microsoft::Xna::Framework::Color white = (::Microsoft::Xna::Framework::Color::get_White() * transparency);
            DrawSprite(this->_spriteButtonRed, ::Microsoft::Xna::Framework::Vector2(static_cast<float>((centerX + (24 * scale))), static_cast<float>((centerY + (32 * scale)))), white, ::Microsoft::Xna::Framework::Vector2(static_cast<float>(scale)), ::Microsoft::Xna::Framework::Vector2::get_Zero());
            DrawSprite(buttonSpriteTop, ::Microsoft::Xna::Framework::Vector2(static_cast<float>((centerX + (29 * scale))), static_cast<float>((centerY + (35 * scale)))), white, ::Microsoft::Xna::Framework::Vector2(static_cast<float>(scale)), ::Microsoft::Xna::Framework::Vector2::get_Zero());
            DrawSprite(this->_spriteButtonYellow, ::Microsoft::Xna::Framework::Vector2(static_cast<float>((centerX + (24 * scale))), static_cast<float>((centerY + (48 * scale)))), white, ::Microsoft::Xna::Framework::Vector2(static_cast<float>(scale)), ::Microsoft::Xna::Framework::Vector2::get_Zero());
            DrawSprite(buttonSpriteBot, ::Microsoft::Xna::Framework::Vector2(static_cast<float>((centerX + (29 * scale))), static_cast<float>((centerY + (51 * scale)))), white, ::Microsoft::Xna::Framework::Vector2(static_cast<float>(scale)), ::Microsoft::Xna::Framework::Vector2::get_Zero());
            DrawSprite(this->_spriteCancel, ::Microsoft::Xna::Framework::Vector2(static_cast<float>((centerX + (41 * scale))), static_cast<float>((centerY + (50 * scale)))), white, ::Microsoft::Xna::Framework::Vector2(static_cast<float>(scale)), ::Microsoft::Xna::Framework::Vector2::get_Zero());
            DrawSprite(this->_spritePrint, ::Microsoft::Xna::Framework::Vector2(static_cast<float>((centerX + (41 * scale))), static_cast<float>((centerY + (34 * scale)))), white, ::Microsoft::Xna::Framework::Vector2(static_cast<float>(scale)), ::Microsoft::Xna::Framework::Vector2::get_Zero());
        }
    }
    SetGrid(false);
    if ((this->_isShowingImage && (!::System::String::IsNullOrEmpty(this->_printMessage))))
    {
        float messageWidth = (::ProjectZ::InGame::Graphics::DrawHelper::MeasureString(this->_printMessage)).X;
        float messageX = (static_cast<float>((::ProjectZ::Game1::WindowWidth / 2)) - (::System::MathF::Round((messageWidth / 2.0f)) * static_cast<float>(scale)));
        int32_t messageY = ((::ProjectZ::Game1::WindowHeight / 2) + (76 * scale));
        ::Microsoft::Xna::Framework::Vector2 messagePos = ::Microsoft::Xna::Framework::Vector2(messageX, static_cast<float>(messageY));
        ::ProjectZ::InGame::Graphics::DrawHelper::DrawString_SpriteBatch_s_Vector2_Color_f_Vector2_f_SpriteEffects_f(spriteBatch, this->_printMessage, messagePos, (this->_textboxFontColor * transparency), 0.0f, ::Microsoft::Xna::Framework::Vector2::get_Zero(), static_cast<float>(scale), static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0), 0.0f);
    }
    if (((!::ProjectZ::Game1::GameManager->InGameOverlay->TextboxOverlay->IsOpen) && (!this->_isShowingImage)))
    {
        int32_t uiScale = ::ProjectZ::Game1::UiScale;
        ::Microsoft::Xna::Framework::Rectangle textboxRef = ::ProjectZ::Game1::GameManager->InGameOverlay->TextboxOverlay->DialogBoxTextBox;
        spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprWhite, textboxRef, (::ProjectZ::InGame::Things::Values::TextboxBackgroundColor * transparency));
        ::System::String* confirmString = ::ProjectZ::Game1::LanguageManager->GetString(__S(51), __S(38), false, false);
        ::System::String* cancelString = ::ProjectZ::Game1::LanguageManager->GetString(__S(52), __S(38), false, false);
        ::System::String* textBoxString = ::System::String::Concat(::System::String::Concat(confirmString, __S(18)), cancelString);
        int32_t textX = ((textboxRef).X + (5 * uiScale));
        int32_t textY = ((textboxRef).Y + (5 * uiScale));
        ::Microsoft::Xna::Framework::Vector2 textPos = ::Microsoft::Xna::Framework::Vector2(static_cast<float>(textX), static_cast<float>(textY));
        ::ProjectZ::InGame::Graphics::DrawHelper::DrawString_SpriteBatch_s_Vector2_Color_f_Vector2_f_SpriteEffects_f(spriteBatch, textBoxString, textPos, (this->_textboxFontColor * transparency), 0.0f, ::Microsoft::Xna::Framework::Vector2::get_Zero(), static_cast<float>(uiScale), static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0), 0.0f);
    }
}

// ---- BossHotHeadFace.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::BossHotHeadFace::__ctor(::ProjectZ::InGame::Map::Map* map, ::Microsoft::Xna::Framework::Vector3 position, ::Microsoft::Xna::Framework::Vector3 velocity, ::System::String* animation) -> ::ProjectZ::InGame::GameObjects::Enemies::BossHotHeadFace* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_Vector3(position));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -16, 16, 16));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(937), false));
    this->_animator->Play_s(animation);
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    (this->_animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2::get_Zero()));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -5, -10, 10, 10, 8); (__t1->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_f_f((position).X, (position).Y))); (__t1->Gravity = -0.075f); (__t1->CollisionTypes = ::ProjectZ::InGame::Things::Values_CollisionTypes::None); (__t1->Velocity = velocity); (__t1->IsGrounded = false); return __t1; }()));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateFlying = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t2 = this; return ::System::Delegate<void()>::Method((intptr_t)421, __t2, [__t2]() -> void { __t2->UpdateFlying(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateSplash = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t3 = this; return ::System::Delegate<void()>::Method((intptr_t)422, __t3, [__t3]() -> void { __t3->UpdateSplash(); }); }()));
    this->_aiComponent->States->Add(__S(885), stateFlying);
    this->_aiComponent->States->Add(__S(953), stateSplash);
    this->_aiComponent->ChangeState(__S(885), false);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent>())->__ctor(this->_sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::BossHotHeadFace::UpdateFlying() -> void {
    if (this->_body->IsGrounded)
    {
        (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
        this->_animator->Play_s(__S(956));
        this->_aiComponent->ChangeState(__S(953), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::BossHotHeadFace::UpdateSplash() -> void {
    if ((!this->_animator->IsPlaying))
    {
        this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    }
}

// ---- BossSlimeEelTail.cs
auto ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEelTail::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEelTail* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(983));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEelTail::__ctor_Map_BossSlimeEelSpawn_Vector2_i_HitTemplate(::ProjectZ::InGame::Map::Map* map, ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEelSpawn* owner, ::Microsoft::Xna::Framework::Vector2 position, int32_t spriteIndex, ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>* onHit) -> ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEelTail* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->_owner = owner);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f((position).X, (position).Y, 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -8, 16, 16));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_s_CPosition_Vector2(::System::String::Concat(__S(991), ::System::ToStr(spriteIndex)), this->EntityPosition, ((spriteIndex == 1) ? ::Microsoft::Xna::Framework::Vector2(-7.0f) : ::Microsoft::Xna::Framework::Vector2(-8.0f))));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageCollider = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, -6.0f, -6.0f, 12.0f, 12.0f, 2.0f);
    ([&]() { auto __t1 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t2 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageFieldComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent* { auto __t3 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageCollider, ::ProjectZ::InGame::Things::HitType::Enemy, 6); (__t3->OnDamagedPlayer = ([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)377, __t4, [__t4]() -> void { __t4->OnDamagedPlayer(); }); }())); return __t3; }()))); this->AddComponent(__t1, __t2); }());
    if ((onHit != static_cast<::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>*>(nullptr)))
    {
        ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableCollider = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, -6.0f, -6.0f, 12.0f, 12.0f, 8.0f);
        this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableCollider, onHit)));
    }
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEelTail::OnDamagedPlayer() -> void {
    (this->_owner->DealtPlayerDamage = true);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEelTail::SetActive(bool state) -> void {
    (this->_damageFieldComponent->IsActive = state);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEelTail::get_Sprite() -> ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* {
    return this->_sprite;
}

// ---- ObjBreakingFloor.cs
auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjBreakingFloor::__ctor(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* spriteId) -> ::ProjectZ::InGame::GameObjects::Dungeon::ObjBreakingFloor* {
    this->break_time = 670.0f;
    this->respawn_time = 15000.0f;
    this->no_sword_interrupt = true;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map_s(map, spriteId);
    ::System::String* modFile = ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::get_PathLAHDMods(), __S(1336));
    ::ProjectZ::InGame::Things::ModFile::Parse(modFile, static_cast<::System::Object*>(this));
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(0, 0, 16, 16));
    (this->CanReset = true);
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1341, __t1, [__t1]() -> void { __t1->Reset_0(); }); }()));
    int32_t margin = 4;
    (this->_collisionBox = ::ProjectZ::Base::Box(static_cast<float>(posX), static_cast<float>((posY + margin)), 0.0f, 16.0f, static_cast<float>((16 - (margin * 2))), 1.0f));
    (this->_objectField = this->Map->GetField_Vector2(::Microsoft::Xna::Framework::Vector2(static_cast<float>((posX + 8)), static_cast<float>((posY + 8)))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t2 = this; return ::System::Delegate<void()>::Method((intptr_t)1342, __t2, [__t2]() -> void { __t2->Update(); }); }()))));
    ([&]() { auto __t3 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index; auto __t4 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_drawComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawSpriteComponent>())->__ctor_s_CPosition_Vector2_i(spriteId, this->EntityPosition, ::Microsoft::Xna::Framework::Vector2::get_Zero(), ::ProjectZ::InGame::Things::Values::LayerBottom))); this->AddComponent(__t3, __t4); }());
    (this->_objHole = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjHole>())->__ctor_Map_i_i_i_i_Rectangle_i_i_i(this->Map, static_cast<int32_t>(this->EntityPosition->get_X()), static_cast<int32_t>(this->EntityPosition->get_Y()), 16, 14, ::Microsoft::Xna::Framework::Rectangle::get_Empty(), 0, 1, 0));
    this->_objHole->set_IsActive(false);
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_objHole));
    this->Activate();
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjBreakingFloor::Reset_0() -> void {
    this->_objHole->set_IsActive(false);
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjBreakingFloor::Update() -> void {
    ::ProjectZ::InGame::GameObjects::ObjLink* Link = ::ProjectZ::InGame::Map::MapManager::ObjLink;
    if ((!this->_isActive))
    {
        if ((::ProjectZ::InGame::Map::Camera::get_ClassicMode() && Link->FieldTransition(this->_objectField)))
        {
            this->Activate();
        }
        if ((!::ProjectZ::InGame::Map::Camera::get_ClassicMode()))
        {
            (this->_respawnCounter -= ::ProjectZ::Game1::DeltaTime);
            if ((this->_respawnCounter <= 0.0f))
            {
                this->Activate();
            }
        }
        return;
    }
    if ((::ProjectZ::InGame::Map::MapManager::ObjLink->get_Body()->BodyBox->Box).Intersects(this->_collisionBox))
    {
        bool idleState = (Link->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle);
        bool pushState = Link->IsPushingState();
        bool stunState = Link->IsStunned();
        if ((((!idleState) && (!pushState)) && (!stunState)))
        {
            return;
        }
        (this->_breakCounter += ::ProjectZ::Game1::DeltaTime);
        if ((Link->IsAttackingState() && (!this->no_sword_interrupt)))
        {
            (this->_breakCounter = 0.0f);
        }
        if ((this->_breakCounter >= this->break_time))
        {
            ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1337), true, 1.0f, 0.0f, false, 0.0f);
            this->Deactivate();
        }
    }
    else
    {
        (this->_breakCounter -= (::ProjectZ::Game1::DeltaTime * 1.5f));
        if ((this->_breakCounter < 0.0f))
        {
            (this->_breakCounter = 0.0f);
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjBreakingFloor::Activate() -> void {
    (this->_isActive = true);
    (this->_breakCounter = 0.0f);
    this->_objHole->set_IsActive(false);
    (this->_drawComponent->IsActive = true);
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjBreakingFloor::Deactivate() -> void {
    (this->_isActive = false);
    (this->_respawnCounter = this->respawn_time);
    this->_objHole->set_IsActive(true);
    (this->_drawComponent->IsActive = false);
}

// ---- ObjDestroyableBarrier.cs
auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDestroyableBarrier::__ctor(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::Microsoft::Xna::Framework::Rectangle sourceRectangle, ::System::String* saveId, int32_t rotation, bool playSound, ::System::String* pushString) -> ::ProjectZ::InGame::GameObjects::Dungeon::ObjDestroyableBarrier* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EditorIconSource = sourceRectangle);
    (this->SprEditorImage = ::ProjectZ::InGame::Graphics::Resources::get_SprObjects());
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f((static_cast<float>(posX) + (static_cast<float>((sourceRectangle).Width) / 2.0f)), (static_cast<float>(posY) + (static_cast<float>((sourceRectangle).Height) / 2.0f)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(((-(sourceRectangle).Width) / 2), ((-(sourceRectangle).Height) / 2), (sourceRectangle).Width, (sourceRectangle).Height));
    if (((!::System::String::IsNullOrEmpty(saveId)) && ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(saveId), __S(73))))
    {
        (this->IsDead = true);
        return this;
    }
    (this->SaveKey = saveId);
    (this->_playSound = playSound);
    (this->_pushString = pushString);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* box = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_f_f_f_f_f_f((this->EntityPosition->get_X() + static_cast<float>((this->EntitySize).X)), (this->EntityPosition->get_Y() + static_cast<float>((this->EntitySize).Y)), 0.0f, static_cast<float>((sourceRectangle).Width), static_cast<float>((sourceRectangle).Height), 16.0f);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_Texture2D_CPosition_Rectangle_Vector2(::ProjectZ::InGame::Graphics::Resources::get_SprObjects(), this->EntityPosition, this->EditorIconSource, ::Microsoft::Xna::Framework::Vector2(0.0f, 0.0f));
    (sprite->Center = ::Microsoft::Xna::Framework::Vector2((static_cast<float>((sourceRectangle).Width) / 2.0f), (static_cast<float>((sourceRectangle).Height) / 2.0f)));
    (sprite->Rotation = ((static_cast<float>(rotation) * 3.1415927f) / 2.0f));
    if ((!::System::String::IsNullOrEmpty(saveId)))
    {
        this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent>())->__ctor_KeyChangeTemplate(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1347, __t1, [__t1]() -> void { __t1->OnKeyChange(); }); }()))));
    }
    if ((!::System::String::IsNullOrEmpty(this->_pushString)))
    {
        this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(box, ([&]() { auto __t2 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)1348, __t2, [__t2](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t2->OnPush(__a0, __a1); }); }()))));
    }
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BoxCollisionComponent>())->__ctor(box, static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(32769))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(box, ([&]() { auto __t3 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)1349, __t3, [__t3](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t3->OnHit(__a0, __a1, __a2, __a3, __a4); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent>())->__ctor(sprite, ::ProjectZ::InGame::Things::Values::LayerBottom)));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDestroyableBarrier::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType pushType) -> bool {
    if (((!::ProjectZ::InGame::Things::GameSettings::NoHelperText) && ::System::String::op_Equality(this->_pushString, __S(1342))))
    {
        ::ProjectZ::Game1::GameManager->StartDialogPath(this->_pushString);
    }
    return false;
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDestroyableBarrier::OnKeyChange() -> void {
    if (::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(this->SaveKey), __S(73)))
    {
        this->SpawnParticleStones();
        this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    }
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDestroyableBarrier::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if ((hitType == ::ProjectZ::InGame::Things::HitType::Bomb))
    {
        this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
        if (this->_playSound)
        {
            ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1343), true, 1.0f, 0.0f, false, 0.0f);
        }
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1157), true, 1.0f, 0.0f, false, 0.0f);
        if ((!::System::String::IsNullOrEmpty(this->SaveKey)))
        {
            ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->SaveKey, __S(73));
        }
        this->SpawnParticleStones();
        return ::ProjectZ::InGame::Things::Values_HitCollision::Blocking;
    }
    return ::ProjectZ::InGame::Things::Values_HitCollision::None;
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDestroyableBarrier::SpawnParticleStones() -> void {
    int32_t rndMin = 15;
    int32_t rndMax = 25;
    ::Microsoft::Xna::Framework::Vector3 vector0 = ((::Microsoft::Xna::Framework::Vector3(-1.0f, -1.0f, 0.0f) * static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(rndMin, rndMax))) / 100.0f);
    ::Microsoft::Xna::Framework::Vector3 vector1 = ((::Microsoft::Xna::Framework::Vector3(-1.0f, 0.0f, 0.0f) * static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(rndMin, rndMax))) / 100.0f);
    ::Microsoft::Xna::Framework::Vector3 vector2 = ((::Microsoft::Xna::Framework::Vector3(1.0f, -1.0f, 0.0f) * static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(rndMin, rndMax))) / 100.0f);
    ::Microsoft::Xna::Framework::Vector3 vector3 = ((::Microsoft::Xna::Framework::Vector3(1.0f, 0.0f, 0.0f) * static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(rndMin, rndMax))) / 100.0f);
    ((vector0).Z = 1.25f);
    ((vector1).Z = 1.25f);
    ((vector2).Z = 1.25f);
    ((vector3).Z = 1.25f);
    ::ProjectZ::InGame::GameObjects::Things::ObjSmallStone* stone0 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSmallStone>())->__ctor(this->Map, (static_cast<int32_t>(this->EntityPosition->get_X()) - 2), (static_cast<int32_t>(this->EntityPosition->get_Y()) - 6), 0, vector0, true, 0);
    ::ProjectZ::InGame::GameObjects::Things::ObjSmallStone* stone1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSmallStone>())->__ctor(this->Map, (static_cast<int32_t>(this->EntityPosition->get_X()) - 2), (static_cast<int32_t>(this->EntityPosition->get_Y()) - 1), 0, vector1, true, 0);
    ::ProjectZ::InGame::GameObjects::Things::ObjSmallStone* stone2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSmallStone>())->__ctor(this->Map, (static_cast<int32_t>(this->EntityPosition->get_X()) + 3), (static_cast<int32_t>(this->EntityPosition->get_Y()) - 6), 0, vector2, false, 0);
    ::ProjectZ::InGame::GameObjects::Things::ObjSmallStone* stone3 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSmallStone>())->__ctor(this->Map, (static_cast<int32_t>(this->EntityPosition->get_X()) + 3), (static_cast<int32_t>(this->EntityPosition->get_Y()) - 1), 0, vector3, false, 0);
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(stone0));
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(stone1));
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(stone2));
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(stone3));
}

// ---- ObjDungeonOneWay.cs
auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonOneWay::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonOneWay* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1360));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonOneWay::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonOneWay* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->_animatorTop = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_s_s_b(map, posX, posY, ::ProjectZ::InGame::Things::Values::LayerBottom, __S(1361), __S(892), false));
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_animatorTop));
    (this->_animatorBottom = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_s_s_b(map, posX, (posY + 16), ::ProjectZ::InGame::Things::Values::LayerBottom, __S(1361), __S(96), false));
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_animatorBottom));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* pushBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_f_f_f_f_f_f(static_cast<float>((posX + 6)), static_cast<float>((posY + 16)), 0.0f, 4.0f, 16.0f, 16.0f);
    ([&]() { auto __t1 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t2 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent* { auto __t4 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(pushBox, ([&]() { auto __t3 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)1378, __t3, [__t3](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t3->OnPush(__a0, __a1); }); }())); (__t4->InertiaTime = 50); return __t4; }())); this->AddComponent(__t1, __t2); }());
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* collisionBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_f_f_f_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f, 16.0f, 32.0f, 16.0f);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BoxCollisionComponent>())->__ctor(collisionBox, ::ProjectZ::InGame::Things::Values_CollisionTypes::Normal)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)1379, __t5, [__t5]() -> void { __t5->Update(); }); }()))));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonOneWay::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    if (((type != ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Continues) || (::ProjectZ::InGame::Map::MapManager::ObjLink->Direction != 1)))
    {
        return false;
    }
    ::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->Set_Vector3(::Microsoft::Xna::Framework::Vector3(this->EntityPosition->get_X(), this->EntityPosition->get_Y(), 0.0f));
    (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Body()->Velocity = ::Microsoft::Xna::Framework::Vector3::get_Zero());
    (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Body()->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Body()->IsGrounded = true);
    this->StartRotation();
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonOneWay::Update() -> void {
    if ((this->_revealTimer > 0.0f))
    {
        ::ProjectZ::InGame::Map::MapManager::ObjLink->FreezePlayer();
        (this->_revealTimer -= ::ProjectZ::Game1::DeltaTime);
        if ((this->_revealTimer <= 0.0f))
        {
            ::ProjectZ::InGame::Map::MapManager::ObjLink->set_IsVisible(true);
        }
    }
    if ((!this->_isRotation))
    {
        return;
    }
    (::ProjectZ::InGame::Map::MapManager::ObjLink->CanWalk = false);
    if ((this->_animatorBottom->Animator->get_CurrentFrameIndex() < 4))
    {
        double frameTime = (static_cast<double>(this->_animatorBottom->Animator->GetAnimationTime_i_i(0, this->_animatorBottom->Animator->get_CurrentFrameIndex())) + this->_animatorBottom->Animator->get_FrameCounter());
        int32_t maxTime = this->_animatorBottom->Animator->GetAnimationTime_i_i(0, 4);
        float state = (static_cast<float>(frameTime) / static_cast<float>(maxTime));
        ::Microsoft::Xna::Framework::Vector2 currentPosition = ::Microsoft::Xna::Framework::Vector2::Lerp(this->_startPosition, this->_endPosition, state);
        ::ProjectZ::InGame::Map::MapManager::ObjLink->SetPosition(currentPosition);
    }
    if ((this->_animatorBottom->Animator->get_CurrentFrameIndex() >= 4))
    {
        (this->_isRotation = false);
        ::ProjectZ::InGame::Map::MapManager::ObjLink->SetPosition(this->_endPosition);
        (::ProjectZ::InGame::Map::MapManager::ObjLink->PositionControlled = false);
        (this->_revealTimer = 400.0f);
    }
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonOneWay::StartRotation() -> void {
    ::ProjectZ::InGame::Map::MapManager::ObjLink->set_IsVisible(false);
    (::ProjectZ::InGame::Map::MapManager::ObjLink->PositionControlled = true);
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1362), true, 1.0f, 0.0f, false, 0.0f);
    (this->_isRotation = true);
    (this->_startPosition = ::Microsoft::Xna::Framework::Vector2(::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->get_X(), ::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->get_Y()));
    (this->_endPosition = ::Microsoft::Xna::Framework::Vector2((this->EntityPosition->get_X() + 8.0f), ((this->EntityPosition->get_Y() - ::ProjectZ::InGame::Map::MapManager::ObjLink->get_Body()->get_OffsetY()) - ::ProjectZ::InGame::Map::MapManager::ObjLink->get_Body()->get_Height())));
    this->_animatorTop->Animator->Play_s(__S(1363));
    this->_animatorBottom->Animator->Play_s(__S(908));
}

// ---- ObjBushExplosion.cs
auto ::ProjectZ::InGame::GameObjects::Effects::ObjBushExplosion::__ctor(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, int32_t offsetX, int32_t offsetY) -> ::ProjectZ::InGame::GameObjects::Effects::ObjBushExplosion* {
    this->light_source = true;
    this->light_red = 255;
    this->light_grn = 255;
    this->light_blu = 200;
    this->light_bright = 0.8f;
    this->light_size = 26;
    this->light_fade = 0.15f;
    this->::ProjectZ::InGame::GameObjects::Effects::ObjAnimator::__ctor_Map_i_i_i_i_i_s_s_b(map, posX, posY, offsetX, offsetY, ::ProjectZ::InGame::Things::Values::LayerTop, __S(1405), __S(196), true);
    ::System::String* modFile = ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::get_PathLAHDMods(), __S(1406));
    ::ProjectZ::InGame::Things::ModFile::Parse(modFile, static_cast<::System::Object*>(this));
    this->ConfigureLight(this->light_source, this->light_red, this->light_grn, this->light_blu, this->light_bright, this->light_size, this->light_fade);
    return this;
}

// ---- EnemyAnglerFry.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyAnglerFry::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyAnglerFry* {
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::AnglerFry;
    this->_dropIndex = 0;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1024));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyAnglerFry::__ctor_Map_BossAnglerFish_i_i_i(::ProjectZ::InGame::Map::Map* map, ::ProjectZ::InGame::GameObjects::Bosses::BossAnglerFish* owner, int32_t posX, int32_t posY, int32_t dir) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyAnglerFry* {
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::AnglerFry;
    this->_dropIndex = 0;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -16, 16, 16));
    (this->CanReset = false);
    ::ProjectZ::InGame::GameObjects::Base::Animator* animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1025), false);
    animator->Play_s(::System::String::Concat(__S(1026), ::System::ToStr(dir)));
    (this->_owner = owner);
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    (this->_sprite->Color = ::Microsoft::Xna::Framework::Color::get_Transparent());
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2(-8.0f, -16.0f));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -8, -16, 16, 16, 8); (__t1->FieldRectangle = owner->get_Body()->FieldRectangle); (__t1->FieldLocked = false); (__t1->CollisionTypes = ::ProjectZ::InGame::Things::Values_CollisionTypes::None); (__t1->DragAir = 0.8f); (__t1->DragWater = 0.8f); (__t1->IgnoresZ = true); (__t1->SplashEffect = false); return __t1; }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown* triggerCount = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(100, ([&]() { auto __t2 = this; return ::System::Delegate<void(double)>::Method((intptr_t)423, __t2, [__t2](double __a0) -> void { __t2->TickSpawn(__a0); }); }()), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->TickSpawn(1.0);
            return;
        }), true);
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateMoving = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t3 = this; return ::System::Delegate<void()>::Method((intptr_t)424, __t3, [__t3]() -> void { __t3->UpdateMoving(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateDespawning = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateDespawning->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(100, ([&]() { auto __t4 = this; return ::System::Delegate<void(double)>::Method((intptr_t)425, __t4, [__t4](double __a0) -> void { __t4->TickDespawn(__a0); }); }()), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->TickDespawn(1.0);
            return;
        }), true)));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>(triggerCount));
    this->_aiComponent->States->Add(__S(709), stateMoving);
    this->_aiComponent->States->Add(__S(1027), stateDespawning);
    (this->_damageState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState* { auto __t5 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, this->_aiComponent, this->_sprite, this->_lives, this->_dropIndex, true, true, 396); (__t5->HitMultiplierX = 6.0f); (__t5->HitMultiplierY = 6.0f); (__t5->SpawnPowerups = false); return __t5; }()));
    this->_aiComponent->ChangeState(__S(709), false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -3.0f, -8.0f, 0.0f, 6.0f, 6.0f, 4.0f, false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -8.0f, -14.0f, 0.0f, 16.0f, 14.0f, 8.0f, false);
    ([&]() { auto __t6 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t7 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent* { auto __t8 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageBox, ::ProjectZ::InGame::Things::HitType::Enemy, 2); (__t8->OnDamagedPlayer = ([&]() { auto __t9 = this; return ::System::Delegate<void()>::Method((intptr_t)426, __t9, [__t9]() -> void { __t9->OnDamagedPlayer(); }); }())); return __t8; }())); this->AddComponent(__t6, __t7); }());
    ([&]() { auto __t10 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t11 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* { auto __t13 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableBox, ([&]() { auto __t12 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)427, __t12, [__t12](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t12->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())); (__t13->BoomerangMultiplier = true); return __t13; }())); this->AddComponent(__t10, __t11); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, this->_sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowCSpriteComponent>())->__ctor(this->_sprite)));
    triggerCount->OnInit();
    ((this->_body->VelocityTarget).X = (static_cast<float>(dir) * 0.5f));
    this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyAnglerFry::OnDamagedPlayer() -> void {
    this->_owner->OnDamagedPlayer();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyAnglerFry::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* originObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if ((this->_damageState->OnHit(originObject, direction, hitType, damage, pieceOfPower) != ::ProjectZ::InGame::Things::Values_HitCollision::None))
    {
        (this->_body->UpdateFieldState = false);
        (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    }
    return ::ProjectZ::InGame::Things::Values_HitCollision::Repelling;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyAnglerFry::TickSpawn(double time_) -> void {
    (this->_sprite->Color = (::Microsoft::Xna::Framework::Color::get_White() * static_cast<float>(((100.0 - time_) / 100.0))));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyAnglerFry::UpdateMoving() -> void {
    if (((this->EntityPosition->get_X() < -8.0f) || (static_cast<float>(((this->Map->get_MapWidth() * 16) + 8)) < this->EntityPosition->get_X())))
    {
        this->_aiComponent->ChangeState(__S(1027), false);
    }
    (this->_swimCounter += ::ProjectZ::Game1::DeltaTime);
    ((this->_body->VelocityTarget).Y = (::System::MathF::Sin((this->_swimCounter / 300.0f)) * 0.25f));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyAnglerFry::TickDespawn(double time_) -> void {
    (this->_sprite->Color = (::Microsoft::Xna::Framework::Color::get_White() * static_cast<float>((time_ / 100.0))));
    if ((time_ <= 0.0))
    {
        this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    }
}

// ---- EnemyCrab.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyCrab::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyCrab* {
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::Crab;
    this->_dropIndex = 4;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1118));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyCrab::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyCrab* {
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::Crab;
    this->_dropIndex = 4;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->ResetPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -16, 16, 16));
    (this->CanReset = true);
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)627, __t1, [__t1]() -> void { __t1->Reset(); }); }()));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1119), false));
    this->_animator->Play_s(__S(232));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition);
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, sprite, ::Microsoft::Xna::Framework::Vector2(-8.0f, -16.0f));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -7, -10, 14, 10, 8); (__t2->MoveCollision = ([&]() { auto __t3 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)628, __t3, [__t3](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t3->OnCollision(__a0); }); }())); (__t2->CollisionTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(1048601)); (__t2->AvoidTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(130)); (__t2->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_i_i(posX, posY))); (__t2->Bounciness = 0.25f); (__t2->Drag = 0.85f); return __t2; }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateWalkingV = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(::System::Delegate<void()>::New({}, [=]() -> void
        {
            return;
        }));
    stateWalkingV->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)629, __t4, [__t4]() -> void { __t4->ToWalking(); }); }()), 250, 750)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateWalkingH = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(::System::Delegate<void()>::New({}, [=]() -> void
        {
            return;
        }));
    stateWalkingH->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)629, __t5, [__t5]() -> void { __t5->ToWalking(); }); }()), 1000, 1500)));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->States->Add(__S(1120), stateWalkingV);
    this->_aiComponent->States->Add(__S(1121), stateWalkingH);
    (this->_damageState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState* { auto __t6 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, this->_aiComponent, sprite, this->_lives, this->_dropIndex, true, true, 396); (__t6->OnBurn = ([&]() { auto __t7 = this; return ::System::Delegate<void()>::Method((intptr_t)630, __t7, [__t7]() -> void { __t7->OnBurn(); }); }())); return __t6; }()));
    this->ToWalking();
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -3.0f, -8.0f, 0.0f, 6.0f, 6.0f, 4.0f, false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -8.0f, -15.0f, 0.0f, 16.0f, 15.0f, 8.0f, false);
    ([&]() { auto __t8 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t9 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_pushComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(this->_body->BodyBox, ([&]() { auto __t10 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)631, __t10, [__t10](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t10->OnPush(__a0, __a1); }); }())))); this->AddComponent(__t8, __t9); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    ([&]() { auto __t11 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t12 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageBox, ::ProjectZ::InGame::Things::HitType::Enemy, 2))); this->AddComponent(__t11, __t12); }());
    ([&]() { auto __t13 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t14 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* { auto __t16 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableBox, ([&]() { auto __t15 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)632, __t15, [__t15](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t15->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())); (__t16->ArrowMultiplier = true); (__t16->BombMultiplier = true); (__t16->BoomerangMultiplier = true); return __t16; }()))); this->AddComponent(__t13, __t14); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowCSpriteComponent>())->__ctor(sprite)));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyCrab::Reset() -> void {
    this->_animator->Continue();
    (this->_damageField->IsActive = true);
    (this->_hitComponent->IsActive = true);
    (this->_pushComponent->IsActive = true);
    this->ToWalking();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyCrab::OnBurn() -> void {
    this->_animator->Pause();
    (this->_damageField->IsActive = false);
    (this->_hitComponent->IsActive = false);
    (this->_pushComponent->IsActive = false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyCrab::ToWalking() -> void {
    (this->_currentDirection = ::ProjectZ::Game1::RandomNumber->Next(0, 4));
    this->_aiComponent->ChangeState(::System::String::Concat(__S(1049), (((this->_currentDirection % 2) == 0) ? __S(1122) : __S(1123))), false);
    float speed = (((this->_currentDirection % 2) == 0) ? 1.0f : 0.33f);
    (this->_body->VelocityTarget = (::ProjectZ::InGame::GameObjects::Base::AnimationHelper::DirectionOffset->at(this->_currentDirection) * speed));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyCrab::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    if ((type == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact))
    {
        (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3(((direction).X * 2.5f), ((direction).Y * 2.5f), (this->_body->Velocity).Z));
    }
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyCrab::OnCollision(::ProjectZ::InGame::Things::Values_BodyCollision direction) -> void {
    if (::System::Obj_HasFlag(direction, ::ProjectZ::InGame::Things::Values_BodyCollision::Horizontal))
    {
        ((this->_body->VelocityTarget).X = ((-(this->_body->VelocityTarget).X) * 0.5f));
    }
    else
    {
        if ((direction == ::ProjectZ::InGame::Things::Values_BodyCollision::Vertical))
        {
            ((this->_body->VelocityTarget).Y = ((-(this->_body->VelocityTarget).Y) * 0.5f));
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyCrab::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    ::ProjectZ::InGame::Things::Values_HitCollision hit = this->_damageState->OnHit(gameObject, direction, hitType, damage, pieceOfPower);
    if ((this->_damageState->CurrentLives <= 0))
    {
        (this->_damageField->IsActive = false);
        (this->_hitComponent->IsActive = false);
        (this->_pushComponent->IsActive = false);
    }
    return hit;
}

// ---- EnemyFloorLayer.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyFloorLayer::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyFloorLayer* {
    this->_deactivatedGameObjects = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->_spawnedTiles = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Enemies::EnemyFloorLayerFloor*>>();
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1148));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyFloorLayer::__ctor_Map_i_i_i_s(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, int32_t count, ::System::String* fullKey) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyFloorLayer* {
    this->_deactivatedGameObjects = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->_spawnedTiles = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Enemies::EnemyFloorLayerFloor*>>();
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 14)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -16, 16, 16));
    (this->CanReset = true);
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)692, __t1, [__t1]() -> void { __t1->Reset(); }); }()));
    (this->_minMoveCount = count);
    (this->_fullKey = fullKey);
    (this->_spawnPosition = this->EntityPosition->get_Position());
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -8, -14, 16, 14, 8); (__t2->IgnoreHoles = true); (__t2->CollisionTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(9)); (__t2->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_i_i(posX, posY))); return __t2; }()));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition);
    ::ProjectZ::InGame::GameObjects::Base::Animator* animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1149), false);
    animator->Play_s(__S(96));
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animatorComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(animator, sprite, ::Microsoft::Xna::Framework::Vector2(0.0f, 2.0f));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateIdle = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t3 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t3->Init = ([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)693, __t4, [__t4]() -> void { __t4->InitIdle(); }); }())); return __t3; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateMove = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)694, __t5, [__t5]() -> void { __t5->UpdateMoving(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateDead = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t7 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)695, __t6, [__t6]() -> void { __t6->UpdateDead(); }); }())); (__t7->Init = ([&]() { auto __t8 = this; return ::System::Delegate<void()>::Method((intptr_t)696, __t8, [__t8]() -> void { __t8->InitDead(); }); }())); return __t7; }());
    this->_aiComponent->States->Add(__S(96), stateIdle);
    this->_aiComponent->States->Add(__S(833), stateMove);
    this->_aiComponent->States->Add(__S(945), stateDead);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animatorComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyCollisionComponent>())->__ctor(this->_body, ::ProjectZ::InGame::Things::Values_CollisionTypes::Enemy)));
    ([&]() { auto __t9 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t10 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent* { auto __t12 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(this->_body->BodyBox, ([&]() { auto __t11 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)697, __t11, [__t11](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t11->OnPush(__a0, __a1); }); }())); (__t12->InertiaTime = 250); return __t12; }())); this->AddComponent(__t9, __t10); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    ([&]() { auto __t13 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index; auto __t14 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowCSpriteComponent* { auto __t15 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowCSpriteComponent>())->__ctor(sprite); (__t15->Height = ::System::Nullable<float>((float)(1.0f))); (__t15->Rotation = ::System::Nullable<float>((float)(0.1f))); return __t15; }())); this->AddComponent(__t13, __t14); }());
    this->_aiComponent->ChangeState(__S(96), false);
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyFloorLayer::Reset() -> void {
    this->Reactivate();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyFloorLayer::InitIdle() -> void {
    this->SetActive(true);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyFloorLayer::InitDead() -> void {
    this->SetActive(false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyFloorLayer::SetActive(bool active) -> void {
    (::System::cast<::ProjectZ::InGame::GameObjects::Base::Components::BodyCollisionComponent>(this->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index))->IsActive = active);
    (::System::cast<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent>(this->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index))->IsActive = active);
    (::System::cast<::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent>(this->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index))->IsActive = active);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyFloorLayer::UpdateDead() -> void {
    if (((!(this->_body->FieldRectangle).Contains_Vector2(::ProjectZ::InGame::Map::MapManager::ObjLink->get_CenterPosition())) && (this->_moveIndex != (this->_minMoveCount + 1))))
    {
        this->Reactivate();
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyFloorLayer::Reactivate() -> void {
    (this->_moveIndex = 0);
    this->EntityPosition->Set_Vector2(this->_spawnPosition);
    this->_aiComponent->ChangeState(__S(96), false);
    (::System::cast<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>(this->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index))->IsActive = true);
    for (::ProjectZ::InGame::GameObjects::Enemies::EnemyFloorLayerFloor* tile : ::System::iter(*(this->_spawnedTiles)))
    {
        tile->SetHoleState(true);
        this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(tile));
        ::ProjectZ::InGame::GameObjects::Effects::ObjAnimator* splashAnimator = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_i_i_s_s_b(this->Map, static_cast<int32_t>(tile->EntityPosition->get_X()), static_cast<int32_t>(tile->EntityPosition->get_Y()), 0, 0, ::ProjectZ::InGame::Things::Values::LayerTop, __S(688), __S(196), true);
        this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(splashAnimator));
    }
    this->_spawnedTiles->Clear();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyFloorLayer::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    if ((type != ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Continues))
    {
        return false;
    }
    this->StartMoving(direction);
    return false;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyFloorLayer::StartMoving(::Microsoft::Xna::Framework::Vector2 direction) -> void {
    this->_aiComponent->ChangeState(__S(833), false);
    (::System::cast<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>(this->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index))->IsActive = false);
    (this->_moveDirection = direction);
    (this->_startPosition = this->EntityPosition->get_Position());
    (this->_endPosition = this->EntityPosition->get_Position());
    this->SetNewPosition(false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyFloorLayer::UpdateMoving() -> void {
    ::ProjectZ::InGame::Map::MapManager::ObjLink->FreezePlayer();
    (this->_soundCounter -= ::ProjectZ::Game1::DeltaTime);
    if ((this->_soundCounter < 0.0f))
    {
        (this->_soundCounter += 55.0f);
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1150), false, 1.0f, 0.0f, false, 0.0f);
    }
    ::Microsoft::Xna::Framework::Vector2 vecDirection = ::ProjectZ::InGame::Controls::ControlHandler::GetMoveVector2();
    if ((vecDirection != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
    {
        int32_t newDirection = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::GetDirection(vecDirection, 3.926991f);
        (this->_moveDirection = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::DirectionOffset->at(newDirection));
    }
    (this->_moveCounter += ::ProjectZ::Game1::DeltaTime);
    float time_ = 533.3334f;
    if ((this->_moveCounter > time_))
    {
        (this->_moveCounter -= time_);
        this->SetNewPosition(true);
    }
    float percentage = (this->_moveCounter / time_);
    ::Microsoft::Xna::Framework::Vector2 newPercentage = ::Microsoft::Xna::Framework::Vector2::Lerp(this->_startPosition, this->_endPosition, percentage);
    this->EntityPosition->Set_Vector2(newPercentage);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyFloorLayer::SetNewPosition(bool spawnFloor) -> void {
    (this->_moveIndex++);
    (this->_startPosition = this->_endPosition);
    (this->_endPosition = (this->_startPosition + (this->_moveDirection * 16.0f)));
    if (spawnFloor)
    {
        ::ProjectZ::InGame::GameObjects::Enemies::EnemyFloorLayerFloor* objFloor = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Enemies::EnemyFloorLayerFloor>())->__ctor(this->Map, (static_cast<int32_t>((this->_startPosition).X) - 8), (static_cast<int32_t>((this->_startPosition).Y) - 14));
        this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(objFloor));
        this->_spawnedTiles->Add(objFloor);
    }
    if ((!this->CheckForHole((static_cast<int32_t>((this->_endPosition).X) - 8), (static_cast<int32_t>((this->_endPosition).Y) - 14))))
    {
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1080), true, 1.0f, 0.0f, false, 0.0f);
        ::ProjectZ::InGame::GameObjects::Effects::ObjAnimator* splashAnimator = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_i_i_s_s_b(this->Map, (static_cast<int32_t>(this->EntityPosition->get_X()) - 8), (static_cast<int32_t>(this->EntityPosition->get_Y()) - 14), 0, 0, ::ProjectZ::InGame::Things::Values::LayerTop, __S(688), __S(196), true);
        this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(splashAnimator));
        if (((this->_moveIndex > this->_minMoveCount) && (!::System::String::IsNullOrEmpty(this->_fullKey))))
        {
            ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_fullKey, __S(73));
        }
        this->_aiComponent->ChangeState(__S(945), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyFloorLayer::CheckForHole(int32_t posX, int32_t posY) -> bool {
    this->_deactivatedGameObjects->Clear();
    this->Map->Objects->GetGameObjectsWithTag(this->_deactivatedGameObjects, static_cast<::ProjectZ::InGame::Things::Values_GameObjectTag>(10), posX, posY, 16, 16);
    {
        int32_t i = 0;
        for (; (i < this->_deactivatedGameObjects->get_Count()); (i++))
        {
            ::ProjectZ::InGame::GameObjects::Base::GameObject* tile = this->_deactivatedGameObjects->get_Item(i);
            if ((((!tile->get_IsActive()) || ((tile->EntityPosition->get_Position()).X != static_cast<float>(posX))) || ((tile->EntityPosition->get_Position()).Y != static_cast<float>(posY))))
            {
                continue;
            }
            if (((tile->Tags & ::ProjectZ::InGame::Things::Values_GameObjectTag::Hole) != static_cast<::ProjectZ::InGame::Things::Values_GameObjectTag>(0)))
            {
                if ((dynamic_cast<::ProjectZ::InGame::GameObjects::Things::ObjHole*>(tile) != nullptr))
                {
                    return true;
                }
            }
            if (((tile->Tags & ::ProjectZ::InGame::Things::Values_GameObjectTag::Trap) != static_cast<::ProjectZ::InGame::Things::Values_GameObjectTag>(0)))
            {
                if ((dynamic_cast<::ProjectZ::InGame::GameObjects::Things::ObjLava*>(tile) != nullptr))
                {
                    return true;
                }
            }
        }
    }
    return false;
}

// ---- EnemyMoblinPigSword.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinPigSword::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinPigSword* {
    this->_attackRange = 50;
    this->_followRange = 65;
    this->_isActive = true;
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::MoblinPigSword;
    this->_dropIndex = 4;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1226));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinPigSword::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinPigSword* {
    this->_attackRange = 50;
    this->_followRange = 65;
    this->_isActive = true;
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::MoblinPigSword;
    this->_dropIndex = 4;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->ResetPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -16, 16, 16));
    (this->CanReset = true);
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)917, __t1, [__t1]() -> void { __t1->Reset(); }); }()));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1224), false));
    this->_animator->Play_s(__S(1131));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2(-8.0f, -16.0f));
    (this->_fieldRectangle = map->GetField_i_i(posX, posY));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -7, -14, 14, 14, 8); (__t2->MoveCollision = ([&]() { auto __t3 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)918, __t3, [__t3](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t3->OnCollision(__a0); }); }())); (__t2->CollisionTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(1048593)); (__t2->AvoidTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(130)); (__t2->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(this->_fieldRectangle)); (__t2->Bounciness = 0.25f); (__t2->AbsorbPercentage = 0.75f); (__t2->Drag = 0.85f); return __t2; }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateIdle = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t4 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t4->Init = ([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)919, __t5, [__t5]() -> void { __t5->InitIdle(); }); }())); return __t4; }());
    stateIdle->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)920, __t6, [__t6]() -> void { __t6->EndIdle(); }); }()), 300, 500)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateWalk = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t7 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t7->Init = ([&]() { auto __t8 = this; return ::System::Delegate<void()>::Method((intptr_t)921, __t8, [__t8]() -> void { __t8->InitWalking(); }); }())); return __t7; }());
    stateWalk->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(96), false);
            return;
        }), 550, 850)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateAttack = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t9 = this; return ::System::Delegate<void()>::Method((intptr_t)922, __t9, [__t9]() -> void { __t9->UpdateAttack(); }); }()));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerUpdate>())->__ctor(([&]() { auto __t10 = this; return ::System::Delegate<void()>::Method((intptr_t)923, __t10, [__t10]() -> void { __t10->UpdateDamageTick(); }); }()))));
    this->_aiComponent->States->Add(__S(96), stateIdle);
    this->_aiComponent->States->Add(__S(1049), stateWalk);
    this->_aiComponent->States->Add(__S(236), stateAttack);
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiFallState>())->__ctor(this->_aiComponent, this->_body, ([&]() { auto __t11 = this; return ::System::Delegate<void()>::Method((intptr_t)924, __t11, [__t11]() -> void { __t11->OnHoleAbsorb(); }); }()), ([&]() { auto __t12 = this; return ::System::Delegate<void()>::Method((intptr_t)925, __t12, [__t12]() -> void { __t12->OnAbsorbDeath(); }); }()), 600);
    (this->_damageState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState* { auto __t13 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, this->_aiComponent, this->_sprite, this->_lives, this->_dropIndex, true, true, 396); (__t13->OnDeath = ([&]() { auto __t14 = this; return ::System::Delegate<void(bool)>::Method((intptr_t)926, __t14, [__t14](bool __a0) -> void { __t14->OnDeath(__a0); }); }())); (__t13->OnBurn = ([&]() { auto __t15 = this; return ::System::Delegate<void()>::Method((intptr_t)927, __t15, [__t15]() -> void { __t15->OnBurn(); }); }())); return __t13; }()));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -3.0f, -8.0f, 0.0f, 6.0f, 6.0f, 4.0f, false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -3.0f, -12.0f, 0.0f, 6.0f, 8.0f, 8.0f, false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* pushableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -7.0f, -11.0f, 0.0f, 14.0f, 11.0f, 4.0f, false);
    (this->_drawComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, this->_sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer));
    ([&]() { auto __t16 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t17 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageBox, ::ProjectZ::InGame::Things::HitType::Enemy, 2))); this->AddComponent(__t16, __t17); }());
    ([&]() { auto __t18 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t19 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* { auto __t21 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableBox, ([&]() { auto __t20 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)928, __t20, [__t20](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t20->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())); (__t21->ArrowMultiplier = true); (__t21->BombMultiplier = true); (__t21->BoomerangMultiplier = true); return __t21; }()))); this->AddComponent(__t18, __t19); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    ([&]() { auto __t22 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t23 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_pushComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(pushableBox, ([&]() { auto __t24 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)929, __t24, [__t24](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t24->OnPush(__a0, __a1); }); }())))); this->AddComponent(__t22, __t23); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent>())->__ctor_DrawTemplate_i_CPosition(([&]() { auto __t25 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)930, __t25, [__t25](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t25->Draw(__a0); }); }()), ::ProjectZ::InGame::Things::Values::LayerPlayer, this->EntityPosition)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowCSpriteComponent>())->__ctor(this->_sprite)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t26 = this; return ::System::Delegate<void()>::Method((intptr_t)931, __t26, [__t26]() -> void { __t26->Update(); }); }()))));
    (this->_sword = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinPigSwordSword>())->__ctor(this->Map, this));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinPigSword::Reset() -> void {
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
    this->_aiComponent->ChangeState(__S(96), false);
    this->_aiComponent->ChangeState(__S(96), false);
    (this->_damageState->CurrentLives = this->_lives);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinPigSword::Update() -> void {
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

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinPigSword::OnBurn() -> void {
    this->_animator->Pause();
    this->_sword->get_Animator()->Pause();
    (this->_sword->get_DamageField()->IsActive = false);
    (this->_sword->get_HitComponent()->IsActive = false);
    (this->_sword->get_PushComponent()->IsActive = false);
    (this->_damageField->IsActive = false);
    (this->_hitComponent->IsActive = false);
    (this->_pushComponent->IsActive = false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinPigSword::Init() -> void {
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_sword));
    (this->_direction = ::ProjectZ::Game1::RandomNumber->Next(0, 4));
    this->_aiComponent->ChangeState(((::ProjectZ::Game1::RandomNumber->Next(0, 2) == 0) ? __S(1049) : __S(96)), false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinPigSword::UpdateDamageTick() -> void {
    (this->_sword->get_Sprite()->SpriteShader = this->_sprite->SpriteShader);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinPigSword::OnDeath(bool pieceOfPower) -> void {
    this->_damageState->BaseOnDeath(pieceOfPower);
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_sword));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinPigSword::InitIdle() -> void {
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    this->_animator->Play_s(::System::String::Concat(__S(1132), ::System::ToStr(this->_direction)));
    this->_sword->get_Animator()->Play_s(::System::String::Concat(__S(1132), ::System::ToStr(this->_direction)));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinPigSword::EndIdle() -> void {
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

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinPigSword::InitWalking() -> void {
    this->ChangeDirection();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinPigSword::ChangeDirection() -> void {
    (this->_animator->SpeedMultiplier = 0.5f);
    (this->_sword->get_Animator()->SpeedMultiplier = 0.5f);
    (this->_direction = ::ProjectZ::Game1::RandomNumber->Next(0, 4));
    this->_animator->Play_s(::System::String::Concat(__S(1044), ::System::ToStr(this->_direction)));
    this->_sword->get_Animator()->Play_s(::System::String::Concat(__S(1044), ::System::ToStr(this->_direction)));
    (this->_body->VelocityTarget = (::ProjectZ::InGame::GameObjects::Base::AnimationHelper::DirectionOffset->at(this->_direction) * 0.5f));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinPigSword::UpdateAttack() -> void {
    ::Microsoft::Xna::Framework::Vector2 playerDirection = ((::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() + (::ProjectZ::InGame::GameObjects::Base::AnimationHelper::DirectionOffset->at(this->_direction) * 3.0f)) - this->EntityPosition->get_Position());
    if (((!(this->_fieldRectangle).Contains(::ProjectZ::InGame::Map::MapManager::ObjLink->get_CenterPosition())) || ((playerDirection).Length() > static_cast<float>(this->_followRange))))
    {
        (this->_attackRange = 50);
        (this->_followRange = 65);
        this->_aiComponent->ChangeState(__S(96), false);
        return;
    }
    if ((playerDirection != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
    {
        (playerDirection).Normalize();
    }
    (this->_body->VelocityTarget = (playerDirection * 0.55f));
    this->UpdateDirection(playerDirection);
    (this->_animator->SpeedMultiplier = 1.0f);
    (this->_sword->get_Animator()->SpeedMultiplier = 1.0f);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinPigSword::UpdateDirection(::Microsoft::Xna::Framework::Vector2 direction) -> void {
    (this->_direction = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::GetDirection(direction, 3.926991f));
    this->_animator->Play_s(::System::String::Concat(__S(1044), ::System::ToStr(this->_direction)));
    this->_sword->get_Animator()->Play_s(::System::String::Concat(__S(1044), ::System::ToStr(this->_direction)));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinPigSword::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    if ((type == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact))
    {
        (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3(((direction).X * 2.5f), ((direction).Y * 2.5f), (this->_body->Velocity).Z));
    }
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinPigSword::OnCollision(::ProjectZ::InGame::Things::Values_BodyCollision direction) -> void {
    if (!::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(1049)))
    {
        return;
    }
    this->_aiComponent->ChangeState(__S(96), false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinPigSword::OnHoleAbsorb() -> void {
    this->_animator->Play_s(::System::String::Concat(__S(1044), ::System::ToStr(this->_direction)));
    this->_sword->get_Animator()->Play_s(::System::String::Concat(__S(1044), ::System::ToStr(this->_direction)));
    (this->_animator->SpeedMultiplier = 3.0f);
    (this->_sword->get_Animator()->SpeedMultiplier = 3.0f);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinPigSword::OnAbsorbDeath() -> void {
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_sword));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinPigSword::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    if ((this->_direction == 1))
    {
        ::System::cast<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent>(this->_sword->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index))->Draw->Invoke(spriteBatch);
    }
    this->_drawComponent->Draw->Invoke(spriteBatch);
    if ((this->_direction != 1))
    {
        ::System::cast<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent>(this->_sword->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index))->Draw->Invoke(spriteBatch);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinPigSword::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    ::ProjectZ::InGame::Things::Values_HitCollision hit = this->_damageState->OnHit(gameObject, direction, hitType, damage, pieceOfPower);
    if ((this->_damageState->CurrentLives <= 0))
    {
        (this->_damageField->IsActive = false);
        (this->_hitComponent->IsActive = false);
        (this->_pushComponent->IsActive = false);
    }
    return hit;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinPigSword::get_Body() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* {
    return this->_body;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinPigSword::get_Direction() -> int32_t {
    return this->_direction;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinPigSword::get_AiState() -> ::System::String* {
    return this->_aiComponent->CurrentStateId;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinPigSword::get_HittableBox() -> ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* {
    return this->_hitComponent->HittableBox;
}

void ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinPigSword::set_HittableBox(::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* value) {
    (this->_hitComponent->HittableBox = value);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinPigSword::get_IsActive() -> bool {
    return this->_isActive;
}

void ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinPigSword::set_IsActive(bool value) {
    (this->_isActive = value);
    this->_sword->set_IsActive(value);
}

// ---- EnemyStalfosGreen.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyStalfosGreen::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyStalfosGreen* {
    this->_walkSpeed = 0.5f;
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::StalfosGreen;
    this->_dropIndex = 4;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1295));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyStalfosGreen::__ctor_Map_i_i_GameObject(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::ProjectZ::InGame::GameObjects::Base::GameObject* owner) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyStalfosGreen* {
    this->_walkSpeed = 0.5f;
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::StalfosGreen;
    this->_dropIndex = 4;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->ResetPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -40, 16, 40));
    (this->CanReset = true);
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1190, __t1, [__t1]() -> void { __t1->Reset(); }); }()));
    (this->_owner = owner);
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1296), false));
    this->_animator->Play_s(__S(232));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition);
    (this->_animatorComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, sprite, ::Microsoft::Xna::Framework::Vector2(-8.0f, -16.0f)));
    (this->_fieldRectangle = map->GetField_i_i(posX, posY));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -6, -10, 11, 10, 8); (__t2->MoveCollision = ([&]() { auto __t3 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)1191, __t3, [__t3](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t3->OnCollision(__a0); }); }())); (__t2->Gravity = -0.075f); (__t2->CollisionTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(1048577)); (__t2->AvoidTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(130)); (__t2->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(this->_fieldRectangle)); return __t2; }()));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateWalking = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)1192, __t4, [__t4]() -> void { __t4->UpdateWalking(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateMoveUp = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)1193, __t5, [__t5]() -> void { __t5->UpdateMoveUp(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateWait = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateWait->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(250, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)1194, __t6, [__t6]() -> void { __t6->ToMoveDown(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateMoveDown = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t7 = this; return ::System::Delegate<void()>::Method((intptr_t)1195, __t7, [__t7]() -> void { __t7->UpdateMoveDown(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateWaitFloor = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateWaitFloor->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(250, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t8 = this; return ::System::Delegate<void()>::Method((intptr_t)1196, __t8, [__t8]() -> void { __t8->ToWalk(); }); }()), true)));
    this->_aiComponent->States->Add(__S(1049), stateWalking);
    this->_aiComponent->States->Add(__S(1067), stateMoveUp);
    this->_aiComponent->States->Add(__S(1018), stateWait);
    this->_aiComponent->States->Add(__S(1068), stateMoveDown);
    this->_aiComponent->States->Add(__S(1297), stateWaitFloor);
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiFallState>())->__ctor(this->_aiComponent, this->_body, static_cast<::System::Delegate<void()>*>(nullptr), static_cast<::System::Delegate<void()>*>(nullptr), 300);
    (this->_damageState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState* { auto __t9 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, this->_aiComponent, sprite, this->_lives, this->_dropIndex, true, true, 396); (__t9->OnBurn = ([&]() { auto __t10 = this; return ::System::Delegate<void()>::Method((intptr_t)1197, __t10, [__t10]() -> void { __t10->OnBurn(); }); }())); return __t9; }()));
    this->_aiComponent->ChangeState(__S(1049), false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -3.0f, -8.0f, 0.0f, 6.0f, 6.0f, 4.0f, false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -7.0f, -15.0f, 2.0f, 13.0f, 15.0f, 8.0f, true);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* pushableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -6.0f, -14.0f, 2.0f, 12.0f, 14.0f, 4.0f, false);
    ([&]() { auto __t11 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t12 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent* { auto __t13 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageBox, ::ProjectZ::InGame::Things::HitType::Enemy, 2); (__t13->OnDamagedPlayer = ([&]() { auto __t14 = this; return ::System::Delegate<void()>::Method((intptr_t)1198, __t14, [__t14]() -> void { __t14->OnDamagedPlayer(); }); }())); return __t13; }()))); this->AddComponent(__t11, __t12); }());
    ([&]() { auto __t15 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t16 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* { auto __t18 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableBox, ([&]() { auto __t17 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)1199, __t17, [__t17](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t17->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())); (__t18->ArrowMultiplier = true); (__t18->BombMultiplier = true); (__t18->BoomerangMultiplier = true); return __t18; }()))); this->AddComponent(__t15, __t16); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_animatorComponent));
    ([&]() { auto __t19 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t20 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_pushComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(pushableBox, ([&]() { auto __t21 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)1200, __t21, [__t21](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t21->OnPush(__a0, __a1); }); }())))); this->AddComponent(__t19, __t20); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    ([&]() { auto __t22 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index; auto __t23 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent* { auto __t24 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent>())->__ctor(this->_body, sprite); (__t24->ShadowWidth = 10); return __t24; }())); this->AddComponent(__t22, __t23); }());
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow>())->__ctor_Map_GameObject_i_s(map, static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(924));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyStalfosGreen::OnDamagedPlayer() -> void {
    ::ProjectZ::InGame::GameObjects::Bosses::BossHardhitBeetle* owner{};
    if (((static_cast<::System::Object*>(this->_owner) != static_cast<::System::Object*>(nullptr)) && (((owner = dynamic_cast<::ProjectZ::InGame::GameObjects::Bosses::BossHardhitBeetle*>(this->_owner)) != nullptr))))
    {
        owner->OnDamagedPlayer();
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyStalfosGreen::Reset() -> void {
    this->_animator->Continue();
    this->_aiComponent->ChangeState(__S(1049), false);
    this->_aiComponent->ChangeState(__S(1049), false);
    (this->_damageState->CurrentLives = ::ProjectZ::InGame::GameObjects::EnemyLives::StalfosGreen);
    (this->_damageField->IsActive = true);
    (this->_hitComponent->IsActive = true);
    (this->_pushComponent->IsActive = true);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyStalfosGreen::OnBurn() -> void {
    (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3::get_Zero());
    this->_animator->Pause();
    (this->_damageField->IsActive = false);
    (this->_hitComponent->IsActive = false);
    (this->_pushComponent->IsActive = false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyStalfosGreen::SetAirPosition(int32_t posZ) -> void {
    this->EntityPosition->SetZ(static_cast<float>(posZ));
    this->_animator->Play_s(__S(1087));
    this->ToMoveDown();
    (this->_walkSpeed = (static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(45, 55)) / 100.0f));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyStalfosGreen::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    if ((type == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact))
    {
        ((this->_body->Velocity).X = ((direction).X * 2.25f));
        ((this->_body->Velocity).Y = ((direction).Y * 2.25f));
    }
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyStalfosGreen::ToWalk() -> void {
    this->_aiComponent->ChangeState(__S(1049), false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyStalfosGreen::UpdateWalking() -> void {
    this->_animator->Play_s(__S(232));
    ::Microsoft::Xna::Framework::Vector2 direction = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - this->EntityPosition->get_Position());
    float distance = (direction).Length();
    if (((this->_fieldRectangle).Contains(::ProjectZ::InGame::Map::MapManager::ObjLink->get_CenterPosition()) && (distance < 56.0f)))
    {
        if (((distance < 24.0f) && (this->_jumpDelay <= 0.0f)))
        {
            this->ToJumping();
        }
        else
        {
            if ((distance < 56.0f))
            {
                (direction).Normalize();
                (this->_body->VelocityTarget = (direction * this->_walkSpeed));
            }
        }
    }
    else
    {
        (this->_changeDirCount -= ::ProjectZ::Game1::DeltaTime);
        if ((this->_changeDirCount <= 0.0f))
        {
            this->ChangeDirection();
        }
    }
    if ((this->_jumpDelay > 0.0f))
    {
        (this->_jumpDelay -= ::ProjectZ::Game1::DeltaTime);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyStalfosGreen::ToJumping() -> void {
    this->_aiComponent->ChangeState(__S(1067), false);
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1115), true, 1.0f, 0.0f, false, 0.0f);
    this->_animator->Play_s(__S(1087));
    ((this->_body->Velocity).Z = 2.0f);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyStalfosGreen::UpdateMoveUp() -> void {
    if (((this->EntityPosition->Z > 26.0f) || ((this->_body->Velocity).Z <= 0.0f)))
    {
        this->ToWait();
        return;
    }
    ::Microsoft::Xna::Framework::Vector2 vecDirection = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - this->EntityPosition->get_Position());
    (vecDirection).Normalize();
    (this->_body->VelocityTarget = ((vecDirection * this->_walkSpeed) * 2.0f));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyStalfosGreen::ToWait() -> void {
    this->_aiComponent->ChangeState(__S(1018), false);
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_body->IgnoresZ = true);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyStalfosGreen::ToMoveDown() -> void {
    this->_aiComponent->ChangeState(__S(1068), false);
    ((this->_body->Velocity).Z = -3.5f);
    (this->_body->IgnoresZ = false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyStalfosGreen::UpdateMoveDown() -> void {
    if (this->_body->IsGrounded)
    {
        this->ToWaitFloor();
    }
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyStalfosGreen::ToWaitFloor() -> void {
    (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3::get_Zero());
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    this->_aiComponent->ChangeState(__S(1297), false);
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(238), true, 1.0f, 0.0f, false, 0.0f);
    ::ProjectZ::InGame::GameObjects::Effects::ObjSwordShotSpark* animation = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjSwordShotSpark>())->__ctor(this->Map, static_cast<int32_t>(this->EntityPosition->get_X()), static_cast<int32_t>(this->EntityPosition->get_Y()), 0, 4);
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(animation));
    (this->_jumpDelay = 50.0f);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyStalfosGreen::OnCollision(::ProjectZ::InGame::Things::Values_BodyCollision collision) -> void {
    if ((((collision & ::ProjectZ::InGame::Things::Values_BodyCollision::Floor) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)) && ::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(1068))))
    {
        this->ToWaitFloor();
    }
    if (!::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(1297)))
    {
        if (((collision & static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(96)) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)))
        {
            this->ChangeDirection();
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyStalfosGreen::ChangeDirection() -> void {
    (this->_changeDirCount = static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(200, 600)));
    (this->_dir = ::ProjectZ::Game1::RandomNumber->Next(0, 4));
    (this->_body->VelocityTarget = (::ProjectZ::InGame::GameObjects::Base::AnimationHelper::DirectionOffset->at(this->_dir) * this->_walkSpeed));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyStalfosGreen::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if ((static_cast<::System::Object*>(this->_owner) != static_cast<::System::Object*>(nullptr)))
    {
        (this->_damageState->SpawnPowerups = false);
    }
    if (((hitType == ::ProjectZ::InGame::Things::HitType::MagicRod) || (hitType == ::ProjectZ::InGame::Things::HitType::MagicPowder)))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::Blocking;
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

// ---- MBossGiantBuzzBlobBuzz.cs
auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossGiantBuzzBlobBuzz::__ctor(::ProjectZ::InGame::Map::Map* map, ::Microsoft::Xna::Framework::Vector2 position, ::Microsoft::Xna::Framework::Vector2 velocity, ::System::String* spriteId, float spriteRotation, ::ProjectZ::Base::RectangleF bossField) -> ::ProjectZ::InGame::GameObjects::MidBoss::MBossGiantBuzzBlobBuzz* {
    this->_liveCounter = 2000.0f;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f((position).X, (position).Y, 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -8, 16, 16));
    (this->_bossField = bossField);
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_s_CPosition_Vector2(spriteId, this->EntityPosition, ::Microsoft::Xna::Framework::Vector2::get_Zero()));
    float objWidth = (static_cast<float>((this->_sprite->SourceRectangle).Width) * this->_sprite->Scale);
    float objHeight = (static_cast<float>((this->_sprite->SourceRectangle).Height) * this->_sprite->Scale);
    (this->_sprite->Center = ::Microsoft::Xna::Framework::Vector2((objWidth / 2.0f), (objHeight / 2.0f)));
    (this->_sprite->Rotation = spriteRotation);
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -5, -5, 10, 10, 8); (__t1->IgnoresZ = true); (__t1->IgnoreHoles = true); (__t1->CollisionTypes = ::ProjectZ::InGame::Things::Values_CollisionTypes::None); return __t1; }()));
    (this->_body->VelocityTarget = velocity);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageCollider = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, -5.0f, -5.0f, 10.0f, 10.0f, 8.0f);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, -5.0f, -5.0f, 10.0f, 10.0f, 8.0f);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageCollider, ::ProjectZ::InGame::Things::HitType::Enemy, 4)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t2 = this; return ::System::Delegate<void()>::Method((intptr_t)1804, __t2, [__t2]() -> void { __t2->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableBox, ([&]() { auto __t3 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)1805, __t3, [__t3](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t3->OnHit(__a0, __a1, __a2, __a3, __a4); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent>())->__ctor(this->_sprite, ::ProjectZ::InGame::Things::Values::LayerTop)));
    this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossGiantBuzzBlobBuzz::Update() -> void {
    (this->_sprite->SpriteShader = ((::System::fmod_(::ProjectZ::Game1::TotalGameTime, 133.33334350585938) < 66.66667175292969) ? ::ProjectZ::InGame::Graphics::Resources::DamageSpriteShader0 : static_cast<::ProjectZ::InGame::Graphics::SpriteShader*>(nullptr)));
    (this->_liveCounter -= ::ProjectZ::Game1::DeltaTime);
    if ((this->_liveCounter < 100.0f))
    {
        (this->_sprite->Color = (::Microsoft::Xna::Framework::Color::get_White() * (this->_liveCounter / 100.0f)));
    }
    if ((this->_liveCounter <= 0.0f))
    {
        this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    }
    if (((!(this->_bossField).Contains_RectangleF((this->_body->BodyBox->Box).Rectangle())) && (!this->outsideField)))
    {
        (this->_liveCounter = 250.0f);
        (this->outsideField = true);
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossGiantBuzzBlobBuzz::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* originObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    return ::ProjectZ::InGame::Things::Values_HitCollision::RepellingParticle;
}

// ---- MBossStoneHinox.cs
auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossStoneHinox::__ctor_0() -> ::ProjectZ::InGame::GameObjects::MidBoss::MBossStoneHinox* {
    this->_walkOffset = ::System::Array<::Microsoft::Xna::Framework::Vector2>::Of({::Microsoft::Xna::Framework::Vector2(-24.0f, 0.0f), ::Microsoft::Xna::Framework::Vector2(24.0f, 0.0f), ::Microsoft::Xna::Framework::Vector2(0.0f, 24.0f)});
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::StoneHinox;
    this->_jumpCount = 0;
    this->HinoxStones = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::MidBoss::MBossStoneHinoxStone*>>();
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(2505));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossStoneHinox::__ctor_Map_i_i_s(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* saveKey) -> ::ProjectZ::InGame::GameObjects::MidBoss::MBossStoneHinox* {
    this->_walkOffset = ::System::Array<::Microsoft::Xna::Framework::Vector2>::Of({::Microsoft::Xna::Framework::Vector2(-24.0f, 0.0f), ::Microsoft::Xna::Framework::Vector2(24.0f, 0.0f), ::Microsoft::Xna::Framework::Vector2(0.0f, 24.0f)});
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::StoneHinox;
    this->_jumpCount = 0;
    this->HinoxStones = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::MidBoss::MBossStoneHinoxStone*>>();
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 16)), static_cast<float>((posY + 32)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-16, -32, 32, 32));
    (this->_saveKey = saveKey);
    if (((!::System::String::IsNullOrEmpty(this->_saveKey)) && ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(this->_saveKey), __S(73))))
    {
        (this->IsDead = true);
        return this;
    }
    (this->_spawnPosition = this->EntityPosition->get_Position());
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(2506), false));
    this->_animator->Play_s(__S(96));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition);
    (this->_animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, sprite, ::Microsoft::Xna::Framework::Vector2::get_Zero()));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -14, -20, 28, 20, 8); (__t1->Gravity = -0.1f); (__t1->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(this->Map->GetField_i_i(posX, posY))); return __t1; }()));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateIdle = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t2 = this; return ::System::Delegate<void()>::Method((intptr_t)1959, __t2, [__t2]() -> void { __t2->UpdateIdle(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateIdleDelay = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t3 = this; return ::System::Delegate<void()>::Method((intptr_t)1960, __t3, [__t3]() -> void { __t3->UpdateIdleDelay(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateWalk = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t5 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)1961, __t4, [__t4]() -> void { __t4->UpdateWalk(); }); }())); (__t5->Init = ([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)1962, __t6, [__t6]() -> void { __t6->InitWalking(); }); }())); return __t5; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateJump = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t8 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t7 = this; return ::System::Delegate<void()>::Method((intptr_t)1963, __t7, [__t7]() -> void { __t7->UpdateJump(); }); }())); (__t8->Init = ([&]() { auto __t9 = this; return ::System::Delegate<void()>::Method((intptr_t)1964, __t9, [__t9]() -> void { __t9->InitJump(); }); }())); return __t8; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateHitFloor = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t10 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t10->Init = ([&]() { auto __t11 = this; return ::System::Delegate<void()>::Method((intptr_t)1965, __t11, [__t11]() -> void { __t11->InitHitFloor(); }); }())); return __t10; }());
    stateHitFloor->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(500, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t12 = this; return ::System::Delegate<void()>::Method((intptr_t)1966, __t12, [__t12]() -> void { __t12->EndHitFloor(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* statePostAttack = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t13 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t13->Init = ([&]() { auto __t14 = this; return ::System::Delegate<void()>::Method((intptr_t)1967, __t14, [__t14]() -> void { __t14->InitPostAttack(); }); }())); return __t13; }());
    statePostAttack->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(400, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t15 = this; return ::System::Delegate<void()>::Method((intptr_t)1968, __t15, [__t15]() -> void { __t15->EndPostAttack(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* statePostHit = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t16 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t16->Init = ([&]() { auto __t17 = this; return ::System::Delegate<void()>::Method((intptr_t)1969, __t17, [__t17]() -> void { __t17->InitPostHit(); }); }())); return __t16; }());
    statePostHit->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(300, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t18 = this; return ::System::Delegate<void()>::Method((intptr_t)1970, __t18, [__t18]() -> void { __t18->EndPostHit(); }); }()), true)));
    this->_aiComponent->States->Add(__S(96), stateIdle);
    this->_aiComponent->States->Add(__S(931), stateIdleDelay);
    this->_aiComponent->States->Add(__S(232), stateWalk);
    this->_aiComponent->States->Add(__S(1087), stateJump);
    this->_aiComponent->States->Add(__S(236), stateHitFloor);
    this->_aiComponent->States->Add(__S(712), statePostAttack);
    this->_aiComponent->States->Add(__S(2507), statePostHit);
    (this->_aiDamageState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState* { auto __t19 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, this->_aiComponent, sprite, this->_lives, 0, false, false, 396); (__t19->HitMultiplierX = 0.0f); (__t19->HitMultiplierY = 0.0f); (__t19->BossHitSound = true); return __t19; }()));
    (this->_aiDamageState->DamageSpriteShader = ::ProjectZ::InGame::Graphics::Resources::DamageSpriteShader1);
    this->_aiDamageState->AddBossDamageState(([&]() { auto __t20 = this; return ::System::Delegate<void()>::Method((intptr_t)1971, __t20, [__t20]() -> void { __t20->OnDeathAnimationEnd(); }); }()));
    this->_aiComponent->ChangeState(__S(96), false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageCollider = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -14.0f, -24.0f, 0.0f, 28.0f, 24.0f, 8.0f, false);
    ([&]() { auto __t21 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t22 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageCollider, ::ProjectZ::InGame::Things::HitType::Enemy, 4))); this->AddComponent(__t21, __t22); }());
    ([&]() { auto __t23 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t24 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_pushComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(this->_body->BodyBox, ([&]() { auto __t25 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)1972, __t25, [__t25](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t25->OnPush(__a0, __a1); }); }())))); this->AddComponent(__t23, __t24); }());
    ([&]() { auto __t26 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t27 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* { auto __t29 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(this->_body->BodyBox, ([&]() { auto __t28 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)1973, __t28, [__t28](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t28->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())); (__t29->IsActive = false); (__t29->ArrowMultiplier = true); (__t29->BombMultiplier = true); (__t29->MagicRodMultiplier = true); return __t29; }()))); this->AddComponent(__t26, __t27); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    ([&]() { auto __t30 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index; auto __t31 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent* { auto __t32 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent>())->__ctor(this->_body, sprite); (__t32->ShadowWidth = 16); (__t32->ShadowHeight = 6); return __t32; }())); this->AddComponent(__t30, __t31); }());
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow>())->__ctor_Map_GameObject_i_s(map, static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(839));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossStoneHinox::UpdateIdle() -> void {
    if ((this->_body->FieldRectangle).Contains_Vector2(::ProjectZ::InGame::Map::MapManager::ObjLink->get_CenterPosition()))
    {
        ::ProjectZ::Game1::GameManager->StartDialogPath(__S(2508));
        this->_aiComponent->ChangeState(__S(931), false);
        (this->_hitComponent->IsActive = true);
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossStoneHinox::UpdateIdleDelay() -> void {
    if ((!::ProjectZ::Game1::GameManager->DialogIsRunning()))
    {
        this->_aiComponent->ChangeState(__S(1087), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossStoneHinox::InitJump() -> void {
    (this->_body->IsGrounded = false);
    ((this->_body->Velocity).Z = 2.0f);
    this->_animator->Pause();
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossStoneHinox::UpdateJump() -> void {
    ::Microsoft::Xna::Framework::Vector2 spawnDirection = (this->_spawnPosition - this->EntityPosition->get_Position());
    if (((spawnDirection).Length() > (0.75f * ::ProjectZ::Game1::TimeMultiplier)))
    {
        (spawnDirection).Normalize();
        (this->_body->VelocityTarget = (0.75f * spawnDirection));
    }
    else
    {
        (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
        this->EntityPosition->Set_Vector2(this->_spawnPosition);
    }
    if (this->_body->IsGrounded)
    {
        (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
        this->EntityPosition->Set_Vector2(this->_spawnPosition);
        this->_aiComponent->ChangeState(__S(236), false);
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1006), true, 1.0f, 0.0f, false, 0.0f);
        if (::ProjectZ::InGame::Things::GameSettings::ScreenShake)
        {
            ::ProjectZ::Game1::GameManager->ShakeScreen(800, 0.0f, 2.0f, 0.0f, 9.5f, 1, 1);
        }
        ::ProjectZ::InGame::Map::MapManager::ObjLink->GroundStun(800);
        this->SpawnStone();
        this->SpawnStone();
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossStoneHinox::InitHitFloor() -> void {
    this->_animationComponent->set_MirroredH((this->_animator->get_CurrentFrameIndex() == 0));
    this->_animator->Play_s(__S(236));
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossStoneHinox::EndHitFloor() -> void {
    this->SpawnStone();
    this->_aiComponent->ChangeState(__S(712), false);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossStoneHinox::SpawnStone() -> void {
    if ((this->_aiDamageState->CurrentLives <= 0))
    {
        return;
    }
    ::Microsoft::Xna::Framework::Vector3 position = ::Microsoft::Xna::Framework::Vector3((((this->_spawnPosition).X + static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(0, 120))) - 60.0f), (((this->_spawnPosition).Y - 8.0f) - static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(0, 8))), 16.0f);
    ::Microsoft::Xna::Framework::Vector3 direction = ::Microsoft::Xna::Framework::Vector3(0.0f, 1.0f, 1.0f);
    int32_t centerX = static_cast<int32_t>((this->_spawnPosition).X);
    ::ProjectZ::InGame::GameObjects::MidBoss::MBossStoneHinoxStone* objStone = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::MidBoss::MBossStoneHinoxStone>())->__ctor(this->Map, this, position, direction, centerX);
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(objStone));
    this->HinoxStones->Add(objStone);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossStoneHinox::DestroyStones() -> void {
    for (::ProjectZ::InGame::GameObjects::MidBoss::MBossStoneHinoxStone* stone : ::System::iter(*(this->HinoxStones->ToArray())))
    {
        stone->DestroyStone();
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossStoneHinox::InitPostAttack() -> void {
    this->_animator->Play_s(__S(2509));
    this->_animator->SetFrame((this->_animationComponent->get_MirroredH() ? 1 : 0));
    this->_animationComponent->set_MirroredH(false);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossStoneHinox::EndPostAttack() -> void {
    if (this->_wasHit)
    {
        (this->_wasHit = false);
        this->_aiComponent->ChangeState(__S(1087), false);
    }
    else
    {
        int32_t newState = ::ProjectZ::Game1::RandomNumber->Next(0, 2);
        ::System::ValueTuple<int32_t, ::System::String*> state = (((newState != 0) && (this->_jumpCount < 2)) ? ::System::ValueTuple<int32_t, ::System::String*>((this->_jumpCount++), __S(1087)) : ::System::ValueTuple<int32_t, ::System::String*>((this->_jumpCount = 0), __S(232)));
        this->_aiComponent->ChangeState((state).Item2, false);
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossStoneHinox::InitPostHit() -> void {
    this->_animator->Pause();
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossStoneHinox::EndPostHit() -> void {
    this->_aiComponent->ChangeState(__S(712), false);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossStoneHinox::InitWalking() -> void {
    int32_t frameIndex = this->_animator->get_CurrentFrameIndex();
    this->_animator->Play_s(__S(96));
    this->_animator->SetFrame(frameIndex);
    (this->_lastWalkFrame = frameIndex);
    if ((this->EntityPosition->get_Position() == this->_spawnPosition))
    {
        int32_t randomDirection = ::ProjectZ::Game1::RandomNumber->Next(0, 3);
        (this->_targetPosition = (this->_spawnPosition + this->_walkOffset->at(randomDirection)));
    }
    else
    {
        (this->_targetPosition = this->_spawnPosition);
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossStoneHinox::UpdateWalk() -> void {
    if ((this->_lastWalkFrame == this->_animator->get_CurrentFrameIndex()))
    {
        return;
    }
    (this->_lastWalkFrame = this->_animator->get_CurrentFrameIndex());
    if ((this->EntityPosition->get_Position() == this->_targetPosition))
    {
        int32_t newState = ::ProjectZ::Game1::RandomNumber->Next(0, 2);
        this->_aiComponent->ChangeState(((newState == 0) ? __S(232) : __S(1087)), false);
    }
    ::Microsoft::Xna::Framework::Vector2 newPosition = this->EntityPosition->get_Position();
    if ((this->EntityPosition->get_X() != (this->_targetPosition).X))
    {
        ((newPosition).X += static_cast<float>((4 * ::System::Math::Sign(((this->_targetPosition).X - this->EntityPosition->get_X())))));
    }
    if ((this->EntityPosition->get_Y() != (this->_targetPosition).Y))
    {
        ((newPosition).Y += static_cast<float>((4 * ::System::Math::Sign(((this->_targetPosition).Y - this->EntityPosition->get_Y())))));
    }
    this->EntityPosition->Set_Vector2(newPosition);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossStoneHinox::OnDeathAnimationEnd() -> void {
    if ((!::System::String::IsNullOrEmpty(this->_saveKey)))
    {
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_saveKey, __S(73));
    }
    ::ProjectZ::Game1::AudioManager->SetMusicFadeTransition(-1, 2, 350.0f);
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(197), true, 1.0f, 0.0f, false, 0.0f);
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonFairy>())->__ctor_Map_i_i_i_s(this->Map, static_cast<int32_t>(this->EntityPosition->get_X()), static_cast<int32_t>(this->EntityPosition->get_Y()), 8, static_cast<::System::String*>(nullptr))));
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossStoneHinox::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    return true;
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossStoneHinox::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if (::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(96)))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    if ((::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(232)) && (this->_aiDamageState->CurrentLives > damage)))
    {
        this->_aiComponent->ChangeState(__S(2507), false);
        this->_animator->Pause();
        (this->_wasHit = true);
    }
    ::ProjectZ::InGame::Things::Values_HitCollision hitCollision = this->_aiDamageState->OnHit(gameObject, direction, hitType, damage, false);
    if ((this->_aiDamageState->CurrentLives <= 0))
    {
        (this->_damageField->IsActive = false);
        (this->_pushComponent->IsActive = false);
        (this->_hitComponent->IsActive = false);
        (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
        this->_animator->Pause();
        this->DestroyStones();
    }
    if ((hitCollision != ::ProjectZ::InGame::Things::Values_HitCollision::None))
    {
        return ((hitCollision | ::ProjectZ::InGame::Things::Values_HitCollision::Repelling) | ::ProjectZ::InGame::Things::Values_HitCollision::Repelling0);
    }
    return hitCollision;
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossStoneHinox::get_Body() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* {
    return this->_body;
}

// ---- ObjHippo.cs
auto ::ProjectZ::InGame::GameObjects::NPCs::ObjHippo::__ctor_0() -> ::ProjectZ::InGame::GameObjects::NPCs::ObjHippo* {
    this->_direction = -1;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(2193));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjHippo::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::NPCs::ObjHippo* {
    this->_direction = -1;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-12, -24, 24, 32));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(2634), ::ProjectZ::InGame::Things::GameSettings::Uncensored));
    this->_animator->Play_s(::System::String::Concat(__S(1132), ::System::ToStr(this->_direction)));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition);
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, sprite, ::Microsoft::Xna::Framework::Vector2::get_Zero());
    ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* body = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -9, -13, 18, 12, 8);
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateStand = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)2125, __t1, [__t1]() -> void { __t1->UpdateStanding(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateEmbarassed = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t2 = this; return ::System::Delegate<void()>::Method((intptr_t)2126, __t2, [__t2]() -> void { __t2->UpdateEmbarassed(); }); }()));
    this->_aiComponent->States->Add(__S(226), stateStand);
    this->_aiComponent->States->Add(__S(2635), stateEmbarassed);
    this->_aiComponent->ChangeState(__S(226), false);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyCollisionComponent>())->__ctor(body, static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(278529))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::InteractComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::InteractComponent>())->__ctor((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, -9.0f, -5.0f, 18.0f, 5.0f, 8.0f), ([&]() { auto __t3 = this; return ::System::Delegate<bool()>::Method((intptr_t)2127, __t3, [__t3]() -> bool { return __t3->Interact(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(body, sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent>())->__ctor(body, sprite)));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjHippo::UpdateStanding() -> void {
    ::ProjectZ::Base::RectangleF box_bashful = ::ProjectZ::Base::RectangleF((this->EntityPosition->get_X() - 16.0f), (this->EntityPosition->get_Y() + 12.0f), 64.0f, 16.0f);
    if ((::ProjectZ::InGame::Map::MapManager::ObjLink->get_BodyRectangle()).Intersects(box_bashful))
    {
        this->_aiComponent->ChangeState(__S(2635), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjHippo::UpdateEmbarassed() -> void {
    ::ProjectZ::Base::RectangleF box_turnAround = ::ProjectZ::Base::RectangleF(((this->EntityPosition->get_X() + static_cast<float>((this->_direction * 14))) - 4.0f), (this->EntityPosition->get_Y() - 14.0f), 8.0f, 18.0f);
    if ((::ProjectZ::InGame::Map::MapManager::ObjLink->get_BodyRectangle()).Intersects(box_turnAround))
    {
        (this->_direction = (-this->_direction));
    }
    this->_animator->Play_s(::System::String::Concat(__S(1041), ::System::ToStr(this->_direction)));
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjHippo::Interact() -> bool {
    ::ProjectZ::Game1::GameManager->StartDialogPath(__S(2636));
    return true;
}

// ---- ObjMarin.cs
auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMarin::__ctor_0() -> ::ProjectZ::InGame::GameObjects::NPCs::ObjMarin* {
    this->_currentState = ::ProjectZ::InGame::GameObjects::NPCs::ObjMarin_States::Idle;
    this->_nextMoveStep = ::System::gc_new<::System::Collections::Generic::Queue<::ProjectZ::InGame::GameObjects::NPCs::ObjMarin_MoveStep>>();
    this->_fountainFallDelay = 250.0f;
    this->_lastDirection = -1;
    this->_cycleTime = 1000;
    this->_reactDialogLines = ::System::Array<bool>::New(5);
    this->_weatherVaneField = ::Microsoft::Xna::Framework::Rectangle(336, 1152, 160, 128);
    this->_weatherVaneHole = false;
    this->_playedOcarina = false;
    this->::ProjectZ::InGame::GameObjects::Base::GameObjectFollower::__ctor_s(__S(316));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMarin::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::NPCs::ObjMarin* {
    this->_currentState = ::ProjectZ::InGame::GameObjects::NPCs::ObjMarin_States::Idle;
    this->_nextMoveStep = ::System::gc_new<::System::Collections::Generic::Queue<::ProjectZ::InGame::GameObjects::NPCs::ObjMarin_MoveStep>>();
    this->_fountainFallDelay = 250.0f;
    this->_lastDirection = -1;
    this->_cycleTime = 1000;
    this->_reactDialogLines = ::System::Array<bool>::New(5);
    this->_weatherVaneField = ::Microsoft::Xna::Framework::Rectangle(336, 1152, 160, 128);
    this->_weatherVaneHole = false;
    this->_playedOcarina = false;
    this->::ProjectZ::InGame::GameObjects::Base::GameObjectFollower::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -16, 16, 16));
    (this->_map = map);
    (this->_spriteNote = ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(1602)));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(315), false));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2::get_Zero());
    if ((static_cast<::System::Object*>(map) != static_cast<::System::Object*>(nullptr)))
    {
        (this->_fieldRectangle = map->GetField_i_i(posX, posY));
    }
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -4, -10, 8, 10, 8); (__t1->MoveCollision = ([&]() { auto __t2 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)2152, __t2, [__t2](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t2->OnCollision(__a0); }); }())); (__t1->IgnoreHoles = true); (__t1->Gravity = -0.15f); return __t1; }()));
    (this->_bodyDrawComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, this->_sprite, 1));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent>())->__ctor_KeyChangeTemplate(([&]() { auto __t3 = this; return ::System::Delegate<void()>::Method((intptr_t)2153, __t3, [__t3]() -> void { __t3->KeyChanged(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyCollisionComponent>())->__ctor(this->_body, static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(278529))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::InteractComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::InteractComponent>())->__ctor(this->_body->BodyBox, ([&]() { auto __t4 = this; return ::System::Delegate<bool()>::Method((intptr_t)2154, __t4, [__t4]() -> bool { return __t4->Interact(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)2155, __t5, [__t5]() -> void { __t5->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent>())->__ctor_DrawTemplate_i_CPosition(([&]() { auto __t6 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)2156, __t6, [__t6](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t6->Draw(__a0); }); }()), ::ProjectZ::InGame::Things::Values::LayerPlayer, this->EntityPosition)));
    ([&]() { auto __t7 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index; auto __t8 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_shadowComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent>())->__ctor(this->_body, this->_sprite))); this->AddComponent(__t7, __t8); }());
    if ((static_cast<::System::Object*>(map) != static_cast<::System::Object*>(nullptr)))
    {
        map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    }
    return this;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMarin::Init() -> void {
    ::ProjectZ::Game1::GameManager->SaveManager->RemoveString(__S(2586));
    (this->_enterDungeonMessage = false);
    (this->EnterDungeonMessage = false);
    (this->_sprite->IsVisible = true);
    if ((::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->Z > 0.0f))
    {
        (this->EntityPosition->Z = ::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->Z);
        ((this->_body->Velocity).Z = 0.5f);
        (this->_body->IsGrounded = false);
        (this->_fountainSequence = true);
        (this->_fountainSeqInit = false);
        (this->_fountainStartZ = this->EntityPosition->Z);
        (this->_fountainDelayCounter = this->_fountainFallDelay);
        (this->_fountainTransition = false);
        (this->_sprite->IsVisible = false);
        (this->_followVelocity = ::Microsoft::Xna::Framework::Vector2::get_Zero());
        (this->_walkDirection = 3);
        this->_animator->Play_s(::System::String::Concat(__S(2680), ::System::ToStr(this->_walkDirection)));
    }
    bool wasHidden = this->_hideRequested;
    if (this->_hideRequested)
    {
        (this->_hideRequested = false);
        this->::ProjectZ::InGame::GameObjects::Base::GameObject::set_IsActive((this->_isVisible = false));
    }
    else
    {
        if (this->_wasHidden)
        {
            this->::ProjectZ::InGame::GameObjects::Base::GameObject::set_IsActive((this->_isVisible = true));
        }
    }
    (this->_wasHidden = wasHidden);
    if (this->_dungeonLeaveSequence)
    {
        this->::ProjectZ::InGame::GameObjects::Base::GameObject::set_IsActive((this->_isVisible = true));
    }
    ::System::String* active = __S(7);
    if (this->get_IsActive())
    {
        this->Activate();
        (active = __S(73));
    }
    ::ProjectZ::Game1::GameManager->SaveManager->SetString(__S(2681), active);
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMarin::SetPosition(::Microsoft::Xna::Framework::Vector2 position) -> void {
    if ((this->_currentState == ::ProjectZ::InGame::GameObjects::NPCs::ObjMarin_States::DungeonReturn))
    {
        return;
    }
    this->EntityPosition->Set_Vector2(position);
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMarin::StartWorldTeleportRise(float durationMs) -> void {
    (this->_worldTeleportRise = true);
    (this->_worldTeleportRiseTime = 0.0f);
    (this->_worldTeleportRiseDuration = durationMs);
    (this->_body->IgnoresZ = true);
    ((this->_body->Velocity).Z = 0.0f);
    (this->EntityPosition->Z = 0.0f);
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMarin::HoldForWorldTeleportFall(float delayMs) -> void {
    (this->_worldTeleportFallHold = true);
    (this->_worldTeleportFallDelay = delayMs);
    (this->_body->IgnoresZ = true);
    ((this->_body->Velocity).Z = 0.0f);
    (this->_walkDirection = 3);
    this->_animator->Play_s(::System::String::Concat(__S(2680), ::System::ToStr(this->_walkDirection)));
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMarin::SetFacingDirection(int32_t direction) -> void {
    (this->_lastDirection = direction);
    (this->_walkDirection = direction);
    this->_animator->Play_s(::System::String::Concat(__S(1132), ::System::ToStr(direction)));
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMarin::LeaveDungeonSequence(::Microsoft::Xna::Framework::Vector2 position, int32_t offsetX, int32_t offsetY) -> void {
    (this->_returnInit = true);
    (this->_returnFinished = false);
    (this->_returnCounter = 0.0f);
    (this->_returnStart = ::Microsoft::Xna::Framework::Vector2((((position).X + 40.0f) + static_cast<float>(offsetX)), (((position).Y + 24.0f) + static_cast<float>(offsetY))));
    (this->_returnEnd = ::Microsoft::Xna::Framework::Vector2(((position).X + 8.0f), ((position).Y + 28.0f)));
    (this->_dungeonLeaveSequence = true);
    ::ProjectZ::Game1::GameManager->SaveManager->SetString(__S(2682), __S(7));
    this->_animator->Play_s(__S(1018));
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMarin::OnAppendMapChange() -> void {
    if (((this->_currentState == ::ProjectZ::InGame::GameObjects::NPCs::ObjMarin_States::FollowPlayer) && (this->_enterDungeonMessage || this->EnterDungeonMessage)))
    {
        (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
        (this->_currentState = ::ProjectZ::InGame::GameObjects::NPCs::ObjMarin_States::Idle);
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(__S(2682), __S(73));
        ::ProjectZ::Game1::GameManager->StartDialogPath(__S(2683));
        (this->_dungeonEnterTime = ::ProjectZ::Game1::TotalGameTime);
        (this->_dungeonEnterLives = ::ProjectZ::Game1::GameManager->CurrentHealth);
        this->_animator->Stop();
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMarin::Activate() -> void {
    ::System::String* marinState = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(__S(442));
    if ((::System::String::op_Equality(marinState, __S(464)) || ::System::String::op_Equality(marinState, __S(2684))))
    {
        if ((static_cast<::System::Object*>(this->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index)) != static_cast<::System::Object*>(nullptr)))
        {
            this->RemoveComponent(::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index);
        }
        ::System::String* marinDungeonState = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(__S(2682));
        if (((!::System::String::IsNullOrEmpty(marinDungeonState)) && ::System::String::op_Equality(marinDungeonState, __S(73))))
        {
            this->set_IsActive((this->_isVisible = false));
            return;
        }
        else
        {
            (this->_isVisible = true);
        }
        if (this->_dungeonLeaveSequence)
        {
            (this->_dungeonLeaveSequence = false);
            (this->_currentState = ::ProjectZ::InGame::GameObjects::NPCs::ObjMarin_States::DungeonReturn);
            return;
        }
        (this->_currentState = ::ProjectZ::InGame::GameObjects::NPCs::ObjMarin_States::FollowPlayer);
        (this->_followVelocity = ::Microsoft::Xna::Framework::Vector2::get_Zero());
        if (((::ProjectZ::InGame::Map::MapManager::ObjLink->NextMapPositionStart).HasValue && (::ProjectZ::InGame::Map::MapManager::ObjLink->NextMapPositionEnd).HasValue))
        {
            ::Microsoft::Xna::Framework::Vector2 direction = ((::ProjectZ::InGame::Map::MapManager::ObjLink->NextMapPositionEnd).get_Value() - (::ProjectZ::InGame::Map::MapManager::ObjLink->NextMapPositionStart).get_Value());
            if ((direction != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
            {
                (this->_walkDirection = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::GetDirection(direction, 3.926991f));
            }
            this->_animator->Play_s(::System::String::Concat(__S(1044), ::System::ToStr(this->_walkDirection)));
        }
    }
    else
    {
        if (::System::String::op_Equality(marinState, __S(466)))
        {
            ::ProjectZ::InGame::GameObjects::NPCs::ObjPersonNew* animal0 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::NPCs::ObjPersonNew>())->__ctor_Map_i_i_s_s_s_s_Rectangle_b_i(this->Map, (static_cast<int32_t>(this->EntityPosition->get_X()) + 8), (static_cast<int32_t>(this->EntityPosition->get_Y()) - 32), static_cast<::System::String*>(nullptr), __S(2685), __S(2587), __S(2686), ::Microsoft::Xna::Framework::Rectangle(0, 0, 12, 12), false, 32);
            ::ProjectZ::InGame::GameObjects::NPCs::ObjPersonNew* animal1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::NPCs::ObjPersonNew>())->__ctor_Map_i_i_s_s_s_s_Rectangle_b_i(this->Map, (static_cast<int32_t>(this->EntityPosition->get_X()) - 8), (static_cast<int32_t>(this->EntityPosition->get_Y()) + 32), static_cast<::System::String*>(nullptr), __S(2685), __S(2587), __S(2687), ::Microsoft::Xna::Framework::Rectangle(0, 0, 12, 12), false, 32);
            ::ProjectZ::InGame::GameObjects::NPCs::ObjPersonNew* animal2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::NPCs::ObjPersonNew>())->__ctor_Map_i_i_s_s_s_s_Rectangle_b_i(this->Map, (static_cast<int32_t>(this->EntityPosition->get_X()) - 40), (static_cast<int32_t>(this->EntityPosition->get_Y()) + 16), static_cast<::System::String*>(nullptr), __S(2685), __S(2587), __S(2687), ::Microsoft::Xna::Framework::Rectangle(0, 0, 12, 12), false, 32);
            ::ProjectZ::InGame::GameObjects::NPCs::ObjPersonNew* animal3 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::NPCs::ObjPersonNew>())->__ctor_Map_i_i_s_s_s_s_Rectangle_b_i(this->Map, (static_cast<int32_t>(this->EntityPosition->get_X()) - 40), (static_cast<int32_t>(this->EntityPosition->get_Y()) - 32), static_cast<::System::String*>(nullptr), __S(2688), __S(2587), __S(2689), ::Microsoft::Xna::Framework::Rectangle(0, 0, 12, 12), false, 32);
            ::ProjectZ::InGame::GameObjects::NPCs::ObjPersonNew* animal4 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::NPCs::ObjPersonNew>())->__ctor_Map_i_i_s_s_s_s_Rectangle_b_i(this->Map, (static_cast<int32_t>(this->EntityPosition->get_X()) + 24), (static_cast<int32_t>(this->EntityPosition->get_Y()) + 16), static_cast<::System::String*>(nullptr), __S(2690), __S(2587), __S(2689), ::Microsoft::Xna::Framework::Rectangle(0, 0, 12, 12), false, 32);
            this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(animal0));
            this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(animal1));
            this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(animal2));
            this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(animal3));
            this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(animal4));
            (this->_currentState = ::ProjectZ::InGame::GameObjects::NPCs::ObjMarin_States::AnimalSinging);
            this->StartSinging();
        }
        else
        {
            if (::System::String::op_Equality(marinState, __S(469)))
            {
                this->::ProjectZ::InGame::GameObjects::Base::GameObject::set_IsActive((this->_isVisible = true));
                (this->_currentState = ::ProjectZ::InGame::GameObjects::NPCs::ObjMarin_States::Jumping);
                this->_animator->Play_s(__S(1249));
                (::System::cast<::ProjectZ::InGame::GameObjects::Base::Components::BodyCollisionComponent>(this->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index))->IsActive = false);
            }
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMarin::Update() -> void {
    if ((this->_currentState == ::ProjectZ::InGame::GameObjects::NPCs::ObjMarin_States::Idle))
    {
        ::Microsoft::Xna::Framework::Vector2 playerDistance = ::Microsoft::Xna::Framework::Vector2((::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->get_X() - this->EntityPosition->get_X()), (::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->get_Y() - (this->EntityPosition->get_Y() - 4.0f)));
        int32_t dir = 3;
        ::System::String* marinState = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s_s(__S(442), __S(7));
        int32_t distance = (::System::String::op_Equality(marinState, __S(7)) ? 128 : 20);
        if (((playerDistance).Length() < static_cast<float>(distance)))
        {
            (dir = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::GetDirection(playerDistance, 3.926991f));
        }
        if ((this->_lastDirection != dir))
        {
            if (((dir == 3) && !::System::String::op_Equality(marinState, __S(464))))
            {
                this->_animator->Play_s(__S(96));
                (this->_animator->SpeedMultiplier = 1.0f);
            }
            else
            {
                if (::System::String::op_Equality(marinState, __S(7)))
                {
                    this->_animator->Play_s(::System::String::Concat(__S(1044), ::System::ToStr(dir)));
                    (this->_animator->SpeedMultiplier = 0.5f);
                }
                else
                {
                    this->_animator->Play_s(::System::String::Concat(__S(1132), ::System::ToStr(dir)));
                    (this->_animator->SpeedMultiplier = 1.0f);
                }
            }
            (this->_lastDirection = dir);
        }
        if (::System::String::op_Equality(marinState, __S(88)))
        {
            if (((!this->_beachMusic) && this->get__playerInField()))
            {
                this->::ProjectZ::InGame::GameObjects::Base::GameObject::set_IsActive((this->_isVisible = true));
                ::ProjectZ::Game1::AudioManager->SetMusic(76, 2, true);
                (this->_beachMusic = true);
            }
            else
            {
                if ((this->_beachMusic && (!this->get__playerInField())))
                {
                    ::ProjectZ::Game1::AudioManager->SetMusic(-1, 2, true);
                    (this->_beachMusic = false);
                }
            }
        }
    }
    else
    {
        if ((this->_currentState == ::ProjectZ::InGame::GameObjects::NPCs::ObjMarin_States::AnimalSinging))
        {
            bool nearPlayer = this->get__playerInField();
            if (((!this->_isSingingWithSound) && nearPlayer))
            {
                (this->_isSingingWithSound = true);
                ::ProjectZ::Game1::AudioManager->SetMusicFadeTransition(46, 2, 350.0f);
            }
            else
            {
                if ((this->_isSingingWithSound && (!nearPlayer)))
                {
                    (this->_isSingingWithSound = false);
                    ::ProjectZ::Game1::AudioManager->SetMusicFadeTransition(-1, 2, 350.0f);
                }
            }
        }
        else
        {
            if ((this->_currentState == ::ProjectZ::InGame::GameObjects::NPCs::ObjMarin_States::Singing))
            {
                if ((!this->get__playerInField()))
                {
                    this->StopSinging();
                    (this->_currentState = ::ProjectZ::InGame::GameObjects::NPCs::ObjMarin_States::Idle);
                }
            }
            else
            {
                if ((this->_currentState == ::ProjectZ::InGame::GameObjects::NPCs::ObjMarin_States::SingingDuo))
                {
                    this->UpdateSingingDuo();
                }
                else
                {
                    if ((this->_currentState == ::ProjectZ::InGame::GameObjects::NPCs::ObjMarin_States::FollowPlayer))
                    {
                        this->UpdateFollowPlayer();
                    }
                    else
                    {
                        if ((this->_currentState == ::ProjectZ::InGame::GameObjects::NPCs::ObjMarin_States::Jumping))
                        {
                            this->UpdateMountainSequence();
                        }
                        else
                        {
                            if ((this->_currentState == ::ProjectZ::InGame::GameObjects::NPCs::ObjMarin_States::DungeonReturn))
                            {
                                this->UpdateReturn();
                            }
                        }
                    }
                }
            }
        }
    }
    this->UpdateMoving();
    this->UpdateFade();
    if ((this->_isSinging || (this->_noteCount < this->_noteEndTime)))
    {
        (this->_noteCount += ::ProjectZ::Game1::DeltaTime);
    }
    else
    {
        (this->_noteCount = this->_noteEndTime);
    }
    if ((((static_cast<::System::Object*>(this->_spriteShadow) == static_cast<::System::Object*>(nullptr)) || (static_cast<::System::Object*>(this->Map) != static_cast<::System::Object*>(this->_map))) && this->get_IsActive()))
    {
        (this->_map = this->Map);
        if ((static_cast<::System::Object*>(this->_spriteShadow) != static_cast<::System::Object*>(nullptr)))
        {
            this->_spriteShadow->Destroy();
        }
        (this->_spriteShadow = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow>())->__ctor_Map_GameObject_i_s(this->Map, static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(924)));
        this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_spriteShadow));
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMarin::UpdateMountainSequence() -> void {
    if (((!this->_blockingFinish) && (::ProjectZ::InGame::Map::MapManager::ObjLink->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Hookshot)))
    {
        if ((::ProjectZ::InGame::Map::MapManager::ObjLink->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Falling))
        {
            (this->_blockingField = ::ProjectZ::Base::RectangleF::Empty);
            (this->_blockingStart = false);
            (this->_blockingVector = ::Microsoft::Xna::Framework::Vector2::get_Zero());
        }
        else
        {
            (this->_blockingField = ::ProjectZ::Base::RectangleF((this->EntityPosition->get_X() + 6.0f), (this->EntityPosition->get_Y() - 15.0f), 18.0f, 50.0f));
            if ((this->_blockingField).Contains_Vector2(::ProjectZ::InGame::Map::MapManager::ObjLink->get_CenterPosition()))
            {
                if (::ProjectZ::InGame::Map::MapManager::ObjLink->IsFlying())
                {
                    ::ProjectZ::InGame::Map::MapManager::ObjLink->ReleaseCarriedObject();
                }
                if ((!this->_blockingStart))
                {
                    (this->_blockingVector = ::Microsoft::Xna::Framework::Vector2(::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->get_X(), ::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->get_Y()));
                }
                (this->_blockingStart = true);
                if ((::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->Z > 0.0f))
                {
                    ::ProjectZ::InGame::Map::MapManager::ObjLink->SetPosition(this->_blockingVector);
                }
            }
        }
    }
    ::Microsoft::Xna::Framework::Vector2 playerPosition = ::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position();
    ::Microsoft::Xna::Framework::Vector2 playerDirection = (this->EntityPosition->get_Position() - playerPosition);
    float distance = (playerDirection).Length();
    if (((distance < 72.0f) && (!this->_helpDialogShown)))
    {
        (this->_helpDialogShown = true);
        ::ProjectZ::Game1::GameManager->StartDialogPath(__S(2691));
    }
    else
    {
        if ((distance > 128.0f))
        {
            (this->_helpDialogShown = false);
        }
    }
    if ((((!this->_isPulled) && (distance < 16.0f)) && ((playerDirection).X > 8.0f)))
    {
        (this->_blockingFinish = true);
        (this->_isPulled = true);
        (this->_pullOffsetY = static_cast<int32_t>((playerDirection).Y));
        this->_animator->Play_s(__S(246));
    }
    if (this->_isPulled)
    {
        this->EntityPosition->Set_Vector2(::Microsoft::Xna::Framework::Vector2(((playerPosition).X + 14.0f), ((playerPosition).Y + static_cast<float>(this->_pullOffsetY))));
        if ((!::ProjectZ::InGame::Map::MapManager::ObjLink->IsUsingHookshot()))
        {
            (this->_blockingFinish = false);
            (this->_isPulled = false);
            (this->_currentState = ::ProjectZ::InGame::GameObjects::NPCs::ObjMarin_States::Saved);
            ::ProjectZ::Game1::GameManager->StartDialogPath(__S(2692));
        }
    }
    if ((::System::String::op_Equality(this->_animator->get_CurrentAnimation()->Id, __S(1087)) && this->_body->IsGrounded))
    {
        this->_animator->Play_s(__S(1249));
    }
    if ((::System::String::op_Equality(this->_animator->get_CurrentAnimation()->Id, __S(1249)) && (!this->_animator->IsPlaying)))
    {
        this->_animator->Play_s(__S(1087));
        ((this->_body->Velocity).Z = 1.25f);
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMarin::UpdateReturn() -> void {
    ::ProjectZ::InGame::Map::MapStates_FieldStates fieldState = ::ProjectZ::InGame::GameObjects::Base::Systems::SystemBody::GetFieldState(this->_body);
    bool inDeepWater = ::System::Obj_HasFlag(fieldState, ::ProjectZ::InGame::Map::MapStates_FieldStates::DeepWater);
    ::ProjectZ::InGame::GameSystems::MapTransitionSystem* transitionSystem = ::System::cast<::ProjectZ::InGame::GameSystems::MapTransitionSystem>(::ProjectZ::Game1::GameManager->GameSystems->get_Item(::System::TypeOf<::ProjectZ::InGame::GameSystems::MapTransitionSystem>()));
    if ((!transitionSystem->IsTransitioningIn()))
    {
        ::ProjectZ::InGame::Map::MapManager::ObjLink->FreezePlayer();
    }
    (this->_returnCounter += ::ProjectZ::Game1::DeltaTime);
    if (this->_returnInit)
    {
        (this->_returnInit = false);
        this->EntityPosition->Set_Vector2(this->_returnStart);
    }
    if (this->_returnFinished)
    {
        (this->_walkDirection = 1);
        if (inDeepWater)
        {
            this->_animator->Play_s(__S(2693));
        }
        else
        {
            this->_animator->Play_s(__S(2694));
        }
        if ((this->_returnCounter > 2500.0f))
        {
            int32_t lowHPValue = ::ProjectZ::InGame::Map::MapManager::ObjLink->GetLowHPValue();
            bool heartsDialog = (::ProjectZ::InGame::Map::MapManager::ObjLink->IsLowHealth && ((this->_dungeonEnterLives >= lowHPValue) || (this->_dungeonEnterLives == 0)));
            int32_t randomDialog = ::ProjectZ::Game1::RandomNumber->Next(0, 64);
            ::System::String* dialogUsed = (heartsDialog ? ((randomDialog < 63) ? __S(73) : __S(88)) : __S(7));
            ::ProjectZ::Game1::GameManager->SaveManager->SetString(__S(2695), dialogUsed);
            bool longTimeDialog = ((this->_dungeonEnterTime + 137000.0) < ::ProjectZ::Game1::TotalGameTime);
            ::ProjectZ::Game1::GameManager->SaveManager->SetString(__S(2696), (longTimeDialog ? __S(73) : __S(7)));
            ::ProjectZ::Game1::GameManager->StartDialogPath(__S(2697));
            (this->_currentState = ::ProjectZ::InGame::GameObjects::NPCs::ObjMarin_States::FollowPlayer);
            if ((!::ProjectZ::InGame::SaveLoad::AchievementManager::IsEarned(49)))
            {
                int32_t shownLine = int32_t{};
                if (::System::String::op_Equality(dialogUsed, __S(73)))
                {
                    (shownLine = 0);
                }
                else
                {
                    if (::System::String::op_Equality(dialogUsed, __S(88)))
                    {
                        (shownLine = 1);
                    }
                    else
                    {
                        if (longTimeDialog)
                        {
                            (shownLine = 2);
                        }
                        else
                        {
                            (shownLine = 3);
                        }
                    }
                }
                int32_t dialogMask = ::ProjectZ::Game1::GameManager->SaveManager->GetInt_s_i(__S(444), 0);
                if (((dialogMask & (1 << shownLine)) == 0))
                {
                    (dialogMask |= (1 << shownLine));
                    if ((dialogMask == 15))
                    {
                        ::ProjectZ::InGame::SaveLoad::AchievementManager::Earn(49, true);
                        ::ProjectZ::Game1::GameManager->SaveManager->RemoveInt(__S(444));
                    }
                    else
                    {
                        ::ProjectZ::Game1::GameManager->SaveManager->SetInt(__S(444), dialogMask);
                    }
                }
            }
        }
        return;
    }
    if ((this->_returnCounter > 1500.0f))
    {
        if (inDeepWater)
        {
            this->_animator->Play_s(__S(2698));
        }
        else
        {
            this->_animator->Play_s(__S(1530));
        }
        ::Microsoft::Xna::Framework::Vector2 newPosition = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::MoveToTarget_Vector2_Vector2_f(this->EntityPosition->get_Position(), this->_returnEnd, (0.75f * ::ProjectZ::Game1::TimeMultiplier));
        this->EntityPosition->Set_Vector2(newPosition);
        if ((newPosition == this->_returnEnd))
        {
            (this->_returnFinished = true);
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMarin::UpdateFade() -> void {
    if ((this->_fadeTime <= 0.0f))
    {
        return;
    }
    (this->_fadeCounter -= ::ProjectZ::Game1::DeltaTime);
    if ((this->_fadeCounter <= 0.0f))
    {
        this->_map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    }
    else
    {
        float percentage = (this->_fadeCounter / this->_fadeTime);
        (this->_sprite->Color = (::Microsoft::Xna::Framework::Color::get_White() * percentage));
        (this->_shadowComponent->Transparency = percentage);
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMarin::UpdateMoving() -> void {
    if ((!this->_isMoving))
    {
        return;
    }
    ::Microsoft::Xna::Framework::Vector2 targetDistance = (this->_targetPosition - this->EntityPosition->get_Position());
    if (((targetDistance).Length() > (this->_moveSpeed * ::ProjectZ::Game1::TimeMultiplier)))
    {
        (targetDistance).Normalize();
        (this->_body->VelocityTarget = (targetDistance * this->_moveSpeed));
        int32_t dir = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::GetDirection(targetDistance, 3.926991f);
        this->_animator->Play_s(::System::String::Concat(__S(1044), ::System::ToStr(dir)));
    }
    else
    {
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
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMarin::DequeueMove() -> void {
    ::ProjectZ::InGame::GameObjects::NPCs::ObjMarin_MoveStep move = this->_nextMoveStep->Dequeue();
    (this->_moveSpeed = (move).MoveSpeed);
    if ((!(move).OffsetMode))
    {
        (this->_targetPosition = (move).Position);
    }
    else
    {
        (this->_targetPosition = (this->EntityPosition->get_Position() + (move).Offset));
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMarin::SetMovingString(bool state) -> void {
    ::ProjectZ::Game1::GameManager->SaveManager->SetString(__S(2699), (state ? __S(73) : __S(7)));
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMarin::UpdateSingingDuo() -> void {
    (this->_duoCounter += ::ProjectZ::Game1::DeltaTime);
    if (((this->_duoIndex == 0) && (this->_duoCounter > 7500.0f)))
    {
        (this->_duoIndex++);
        (this->_isSinging = false);
        this->_animator->Play_s(__S(96));
        ::ProjectZ::InGame::Map::MapManager::ObjLink->StartOcarinaDuo();
    }
    else
    {
        if (((this->_duoIndex == 1) && (this->_duoCounter > 16000.0f)))
        {
            (this->_duoIndex++);
            (this->_isSinging = true);
            this->_animator->Play_s(__S(2700));
        }
        else
        {
            if (((this->_duoIndex == 2) && (this->_duoCounter > 32000.0f)))
            {
                (this->_duoIndex++);
                (this->_isSinging = false);
                this->_animator->Play_s(__S(96));
            }
            else
            {
                if (((this->_duoIndex == 3) && (this->_duoCounter > 33000.0f)))
                {
                    (this->_currentState = ::ProjectZ::InGame::GameObjects::NPCs::ObjMarin_States::PostDuo);
                    ::ProjectZ::InGame::Map::MapManager::ObjLink->StopOcarinaDuo();
                    ::ProjectZ::Game1::GameManager->StartDialogPath(__S(2701));
                    ::ProjectZ::Game1::AudioManager->SetMusic(-1, 2, true);
                    ::ProjectZ::Game1::GameManager->SaveManager->RemoveString(__S(2586));
                }
            }
        }
    }
    if ((this->_duoIndex == 0))
    {
        ::ProjectZ::InGame::Map::MapManager::ObjLink->FreezePlayer();
    }
    (::ProjectZ::Game1::GameManager->InGameOverlay->DisableInventoryToggle = true);
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMarin::OnCollision(::ProjectZ::InGame::Things::Values_BodyCollision collision) -> void {
    if (((collision & ::ProjectZ::InGame::Things::Values_BodyCollision::Vertical) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)))
    {
        ((this->_followVelocity).X += (::System::Math::Abs((this->_followVelocity).Y) * static_cast<float>(::System::MathF::Sign((this->_followVelocity).X))));
        ((this->_followVelocity).Y = 0.0f);
    }
    if (((collision & ::ProjectZ::InGame::Things::Values_BodyCollision::Horizontal) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)))
    {
        ((this->_followVelocity).Y += (::System::Math::Abs((this->_followVelocity).X) * static_cast<float>(::System::MathF::Sign((this->_followVelocity).Y))));
        ((this->_followVelocity).X = 0.0f);
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMarin::UpdateFollowPlayer() -> void {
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
    ::ProjectZ::InGame::Map::MapStates_FieldStates fieldState = ::ProjectZ::InGame::GameObjects::Base::Systems::SystemBody::GetFieldState(this->_body);
    bool inDeepWater = ::System::Obj_HasFlag(fieldState, ::ProjectZ::InGame::Map::MapStates_FieldStates::DeepWater);
    bool transitioningIn = ::System::cast<::ProjectZ::InGame::GameSystems::MapTransitionSystem>(::ProjectZ::Game1::GameManager->GameSystems->get_Item(::System::TypeOf<::ProjectZ::InGame::GameSystems::MapTransitionSystem>()))->IsTransitioningIn();
    if (((!this->_fountainSeqInit) && this->_fountainSequence))
    {
        (this->_fountainSeqInit = true);
        this->EntityPosition->Set_Vector2(::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() - 8.0f)));
        ::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>* objects = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
        this->Map->Objects->GetComponentList(objects, 0, 0, 160, 128, ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Mask);
        {
            int32_t i = 0;
            for (; (i < objects->get_Count()); (i++))
            {
                ::ProjectZ::InGame::GameObjects::Base::GameObject* __t1{};
                ::ProjectZ::InGame::GameObjects::NPCs::ObjPhotoMouse* photoMouse{};
                if ((((photoMouse = dynamic_cast<::ProjectZ::InGame::GameObjects::NPCs::ObjPhotoMouse*>((__t1 = objects->get_Item(i)))) != nullptr)))
                {
                    photoMouse->DisableInteractions();
                    photoMouse->PlayAnimation(__S(2694));
                    break;
                }
            }
        }
    }
    if ((this->_fountainSequence && (this->_fountainDelayCounter > 0.0f)))
    {
        (this->EntityPosition->Z = this->_fountainStartZ);
        ((this->_body->Velocity).Z = 0.0f);
        (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
        if ((transitioningIn || this->_fountainTransition))
        {
            (this->_fountainTransition = true);
            (this->_fountainDelayCounter -= ::ProjectZ::Game1::DeltaTime);
        }
        if ((this->_fountainDelayCounter <= 0.0f))
        {
            ((this->_body->Velocity).Z = -1.5f);
            (this->_sprite->IsVisible = true);
        }
        return;
    }
    if (transitioningIn)
    {
        (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
        return;
    }
    if ((this->_fountainSequence && this->_body->IsGrounded))
    {
        (this->_fountainSequence = false);
        ::Microsoft::Xna::Framework::Vector2 playerDist = (Link->EntityPosition->get_Position() - ::Microsoft::Xna::Framework::Vector2((this->EntityPosition->get_Position()).X, (this->EntityPosition->get_Position()).Y));
        bool fallenOnLink = ((playerDist).Length() < 5.0f);
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(__S(2702), (fallenOnLink ? __S(73) : __S(7)));
        ::ProjectZ::Game1::GameManager->StartDialogPath(__S(2703));
        if (fallenOnLink)
        {
            if (::ProjectZ::InGame::Things::GameSettings::ScreenShake)
            {
                ::ProjectZ::Game1::GameManager->ShakeScreen(450, 0.0f, 2.0f, 0.0f, 5.0f, 1, 1);
            }
            ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1006), true, 1.0f, 0.0f, false, 0.0f);
        }
    }
    if (this->_fountainSequence)
    {
        (this->_followVelocity = ::Microsoft::Xna::Framework::Vector2::get_Zero());
        (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
        this->_animator->Play_s(::System::String::Concat(__S(2680), ::System::ToStr(this->_walkDirection)));
        return;
    }
    if ((((Link->IsJumpingState() && this->_body->IsGrounded) && (!inDeepWater)) && ((Link->RailJumpAmount() > 0.45f) || ((!Link->IsRailJumping()) && ((Link->get_Body()->Velocity).Z < 0.0f)))))
    {
        ((this->_body->Velocity).Z = 2.35f);
        if (Link->IsRailJumping())
        {
            ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1040), true, 1.0f, 0.0f, false, 0.0f);
            (this->_isRailJumping = true);
            (this->_holeAbsorb = false);
            (this->_body->IgnoreHeight = true);
            (this->_body->IgnoresZ = true);
            (this->_body->IsGrounded = false);
            (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
            (this->_railJumpPercentage = 0.0f);
            (this->_railJumpStartPosition = this->EntityPosition->get_Position());
            (this->_railJumpTargetPosition = Link->RailJumpTarget());
            (this->_railJumpSpeed = Link->RailJumpSpeed());
            (this->_railJumpHeight = Link->RailJumpHeight());
            (this->_walkDirection = Link->Direction);
            this->_animator->Play_s(::System::String::Concat(__S(1132), ::System::ToStr(this->_walkDirection)));
        }
        else
        {
            ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1115), true, 1.0f, 0.0f, false, 0.0f);
        }
    }
    if (this->_isRailJumping)
    {
        (this->_railJumpPercentage += (::ProjectZ::Game1::TimeMultiplier * this->_railJumpSpeed));
        float amount = (::System::MathF::Sin((this->_railJumpPercentage * 0.9424779f)) / ::System::MathF::Sin(0.9424779f));
        ::Microsoft::Xna::Framework::Vector2 newPosition = ::Microsoft::Xna::Framework::Vector2::Lerp(this->_railJumpStartPosition, this->_railJumpTargetPosition, amount);
        this->EntityPosition->Set_Vector2(newPosition);
        (this->EntityPosition->Z = (::System::MathF::Sin((this->_railJumpPercentage * 3.1415927f)) * this->_railJumpHeight));
        if ((this->_railJumpPercentage >= 1.0f))
        {
            (this->_isRailJumping = false);
            (this->_body->IgnoreHeight = false);
            (this->_body->IgnoresZ = false);
            ((this->_body->Velocity).Z = -1.0f);
            this->EntityPosition->Set_Vector2(this->_railJumpTargetPosition);
        }
        if (Link->IsHoleAbsorb())
        {
            (this->_holeAbsorb = true);
            (this->_holeAbsorbCounter = 175.0f);
        }
        return;
    }
    if (this->_holeAbsorb)
    {
        (this->_holeAbsorbCounter -= ::ProjectZ::Game1::DeltaTime);
        if ((this->_holeAbsorbCounter >= 0.0f))
        {
            return;
        }
        ::ProjectZ::InGame::GameObjects::Effects::ObjAnimator* fallAnimation = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_s_s_b(this->Map, 0, 0, ::ProjectZ::InGame::Things::Values::LayerBottom, __S(696), __S(96), true);
        fallAnimation->EntityPosition->Set_Vector2(::Microsoft::Xna::Framework::Vector2((((this->_body->Position->get_X() + this->_body->get_OffsetX()) + (this->_body->get_Width() / 2.0f)) - 5.0f), (((this->_body->Position->get_Y() + this->_body->get_OffsetY()) + (this->_body->get_Height() / 2.0f)) - 5.0f)));
        this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(fallAnimation));
        (this->_sprite->IsVisible = false);
        (this->_holeAbsorb = false);
        return;
    }
    if (Link->IsRailJumping())
    {
        return;
    }
    bool landedGround = (this->_body->IsGrounded && (!this->_body->WasGrounded));
    bool enteredWater = ((inDeepWater && (!this->_wasInDeepWater)) && this->_body->IsGrounded);
    if (((landedGround && inDeepWater) || enteredWater))
    {
        ::ProjectZ::InGame::GameObjects::Effects::ObjAnimator* splashAnimator = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_i_i_s_s_b(this->Map, 0, 0, 0, 3, ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(702), __S(96), true);
        splashAnimator->EntityPosition->Set_Vector2(::Microsoft::Xna::Framework::Vector2(((this->_body->Position->get_X() + this->_body->get_OffsetX()) + (this->_body->get_Width() / 2.0f)), ((((this->_body->Position->get_Y() + this->_body->get_OffsetY()) + this->_body->get_Height()) - this->_body->Position->Z) - 6.0f)));
        this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(splashAnimator));
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(692), true, 1.0f, 0.0f, false, 0.0f);
    }
    else
    {
        if (landedGround)
        {
            ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(703), true, 1.0f, 0.0f, false, 0.0f);
        }
    }
    ::Microsoft::Xna::Framework::Vector2 playerDirection = (Link->EntityPosition->get_Position() - this->EntityPosition->get_Position());
    float playerDistance = (::System::Math::Abs((playerDirection).X) + ::System::Math::Abs((playerDirection).Y));
    if ((playerDirection != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
    {
        (playerDirection).Normalize();
    }
    float walkSpeedMult = (playerDistance / 16.0f);
    ::Microsoft::Xna::Framework::Vector2 targetVelocity = ::Microsoft::Xna::Framework::Vector2::get_Zero();
    int32_t collisionCheckDist = 8;
    ::ProjectZ::Base::Box collidingBox = ::ProjectZ::Base::Box::Empty;
    bool collisionH = ::ProjectZ::InGame::GameObjects::Base::Systems::SystemBody::Collision(this->_body, (this->EntityPosition->get_X() + ((playerDirection).X * static_cast<float>(collisionCheckDist))), this->EntityPosition->get_Y(), 0, this->_body->CollisionTypes, false, collidingBox);
    bool collisionV = ::ProjectZ::InGame::GameObjects::Base::Systems::SystemBody::Collision(this->_body, this->EntityPosition->get_X(), (this->EntityPosition->get_Y() + ((playerDirection).Y * static_cast<float>(collisionCheckDist))), 0, this->_body->CollisionTypes, false, collidingBox);
    bool ignoreCollisions = (Link->IsRailJumping() || (playerDistance > 24.0f));
    (this->_body->CollisionTypes = (ignoreCollisions ? ::ProjectZ::InGame::Things::Values_CollisionTypes::None : ::ProjectZ::InGame::Things::Values_CollisionTypes::Normal));
    if ((playerDistance > 16.0f))
    {
        (targetVelocity = (playerDirection * walkSpeedMult));
        if (((!ignoreCollisions) && collisionH))
        {
            ((targetVelocity).Y += ((::System::Math::Abs((targetVelocity).X) * static_cast<float>(::System::MathF::Sign((targetVelocity).Y))) * 0.5f));
            ((targetVelocity).X *= 0.5f);
        }
        else
        {
            if (((!ignoreCollisions) && collisionV))
            {
                ((targetVelocity).X += ((::System::Math::Abs((targetVelocity).Y) * static_cast<float>(::System::MathF::Sign((targetVelocity).X))) * 0.5f));
                ((targetVelocity).Y *= 0.5f);
            }
        }
    }
    (this->_followVelocity = ::Microsoft::Xna::Framework::Vector2::Lerp(this->_followVelocity, targetVelocity, (0.45f * ::ProjectZ::Game1::TimeMultiplier)));
    (this->_body->VelocityTarget = this->_followVelocity);
    if (((this->_followVelocity).Length() > 0.1f))
    {
        (this->_walkDirection = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::GetDirection(this->_followVelocity, 3.926991f));
    }
    if (((Link->IsJumpingState() && (!inDeepWater)) && ((this->_followVelocity).Length() < 0.1f)))
    {
        this->_animator->Play_s(::System::String::Concat(__S(2704), ::System::ToStr(this->_walkDirection)));
    }
    else
    {
        if ((!this->_body->IsGrounded))
        {
            if (((this->_body->Velocity).Z > 0.0f))
            {
                this->_animator->Play_s(::System::String::Concat(__S(2704), ::System::ToStr(this->_walkDirection)));
            }
            else
            {
                this->_animator->Play_s(::System::String::Concat(__S(2680), ::System::ToStr(this->_walkDirection)));
            }
        }
        else
        {
            if (((this->_followVelocity).Length() > 0.1f))
            {
                if (inDeepWater)
                {
                    this->_animator->Play_s(::System::String::Concat(__S(2705), ::System::ToStr(this->_walkDirection)));
                }
                else
                {
                    this->_animator->Play_s(::System::String::Concat(__S(1044), ::System::ToStr(this->_walkDirection)));
                }
                (this->_animator->SpeedMultiplier = walkSpeedMult);
            }
            else
            {
                if (inDeepWater)
                {
                    this->_animator->Play_s(::System::String::Concat(__S(2705), ::System::ToStr(this->_walkDirection)));
                    if ((static_cast<double>((Link->GetSwimVelocity()).Length()) < 0.1))
                    {
                        (this->_animator->IsPlaying = false);
                    }
                }
                else
                {
                    this->_animator->Play_s(::System::String::Concat(__S(1132), ::System::ToStr(this->_walkDirection)));
                }
            }
        }
    }
    (this->_enterDungeonMessage = this->EnterDungeonMessage);
    (this->EnterDungeonMessage = false);
    (this->_wasInDeepWater = inDeepWater);
    if ((!::ProjectZ::InGame::SaveLoad::AchievementManager::IsEarned(48)))
    {
        if ((::ProjectZ::InGame::Map::MapManager::ObjLink->CurrentField == this->_weatherVaneField))
        {
            if (((!this->_weatherVaneHole) && this->Map->FieldHasDugHole(this->_weatherVaneField)))
            {
                (this->_weatherVaneHole = true);
            }
            if ((::ProjectZ::InGame::Map::MapManager::ObjLink->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Ocarina))
            {
                (this->_playedOcarina = true);
            }
            if ((this->_weatherVaneHole && this->_playedOcarina))
            {
                ::ProjectZ::Game1::GameManager->SaveManager->SetString(__S(443), __S(73));
            }
        }
        else
        {
            (this->_weatherVaneHole = false);
            (this->_playedOcarina = false);
            ::ProjectZ::Game1::GameManager->SaveManager->RemoveString(__S(443));
        }
    }
    if ((!::ProjectZ::InGame::SaveLoad::AchievementManager::IsEarned(50)))
    {
        int32_t reactionTotal = 0;
        {
            int32_t i = 0;
            for (; (i < 5); (i++))
            {
                (this->_reactDialogLines->at(i) = ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s_s(::System::String::Concat(__S(445), ::System::Prim<int32_t>::ToString((i + 1))), __S(7)), __S(73)));
                if (this->_reactDialogLines->at(i))
                {
                    (reactionTotal++);
                }
            }
        }
        if ((reactionTotal == 5))
        {
            ::ProjectZ::InGame::SaveLoad::AchievementManager::Earn(50, true);
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMarin::StartSinging() -> void {
    (this->_isSinging = true);
    (this->_noteCount = 0.0f);
    (this->_noteEndTime = 0.0f);
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    this->_animator->Play_s(__S(2700));
    ::ProjectZ::Game1::GameManager->SaveManager->SetString(__S(2586), ::System::String::Concat(::System::String::Concat(::System::ToStr(static_cast<int32_t>(this->EntityPosition->get_X())), __S(2706)), ::System::ToStr(static_cast<int32_t>(this->EntityPosition->get_Y()))));
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMarin::StopSinging() -> void {
    ::ProjectZ::Game1::AudioManager->SetMusicFadeTransition(-1, 2, 350.0f);
    (this->_isSinging = false);
    (this->_isSingingWithSound = false);
    (this->_lastDirection = -1);
    (this->_noteEndTime = (static_cast<float>(static_cast<int32_t>(((this->_noteCount / (static_cast<float>(this->_cycleTime) * 0.5f)) + 2.0f))) * (static_cast<float>(this->_cycleTime) * 0.5f)));
    ::ProjectZ::Game1::GameManager->SaveManager->RemoveString(__S(2586));
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMarin::KeyChanged() -> void {
    if ((!this->get_IsActive()))
    {
        return;
    }
    ::System::String* fadeValue = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(__S(2707));
    if ((!::System::String::IsNullOrEmpty(fadeValue)))
    {
        (this->_fadeTime = static_cast<float>(::System::Prim<int32_t>::Parse(fadeValue)));
        (this->_fadeCounter = this->_fadeTime);
        ::ProjectZ::Game1::GameManager->SaveManager->RemoveString(__S(2707));
    }
    ::System::String* moveValue = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(__S(2708));
    if ((!::System::String::IsNullOrEmpty(moveValue)))
    {
        ::System::Array<::System::String*>* split = moveValue->Split((char16_t)44, static_cast<::System::StringSplitOptions>(0));
        if ((split->get_Length() == 3))
        {
            int32_t offsetX = ::System::Prim<int32_t>::Parse(split->at(0));
            int32_t offsetY = ::System::Prim<int32_t>::Parse(split->at(1));
            (this->_moveSpeed = ::System::Prim<float>::Parse(split->at(2), static_cast<::System::IFormatProvider*>(::System::Globalization::CultureInfo::get_InvariantCulture())));
            this->_nextMoveStep->Enqueue(([&]() -> ::ProjectZ::InGame::GameObjects::NPCs::ObjMarin_MoveStep { auto __t1 = ::ProjectZ::InGame::GameObjects::NPCs::ObjMarin_MoveStep{}; (__t1.MoveSpeed = this->_moveSpeed); (__t1.Offset = ::Microsoft::Xna::Framework::Vector2(static_cast<float>(offsetX), static_cast<float>(offsetY))); (__t1.OffsetMode = true); return __t1; }()));
        }
        if ((split->get_Length() == 4))
        {
            int32_t positionX = ::System::Prim<int32_t>::Parse(split->at(0));
            int32_t positionY = ::System::Prim<int32_t>::Parse(split->at(1));
            (this->_moveSpeed = ::System::Prim<float>::Parse(split->at(2), static_cast<::System::IFormatProvider*>(::System::Globalization::CultureInfo::get_InvariantCulture())));
            this->_nextMoveStep->Enqueue(([&]() -> ::ProjectZ::InGame::GameObjects::NPCs::ObjMarin_MoveStep { auto __t2 = ::ProjectZ::InGame::GameObjects::NPCs::ObjMarin_MoveStep{}; (__t2.MoveSpeed = this->_moveSpeed); (__t2.Position = ::Microsoft::Xna::Framework::Vector2(static_cast<float>(positionX), static_cast<float>(positionY))); return __t2; }()));
        }
        if ((!this->_isMoving))
        {
            (this->_isMoving = true);
            this->DequeueMove();
            this->SetMovingString(true);
            (this->_body->CollisionTypes = ::ProjectZ::InGame::Things::Values_CollisionTypes::None);
        }
        (this->_isMoving = true);
        (this->_currentState = ::ProjectZ::InGame::GameObjects::NPCs::ObjMarin_States::Idle);
        ::ProjectZ::Game1::GameManager->SaveManager->RemoveString(__S(2708));
    }
    ::System::String* value = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(__S(2709));
    if ((!::System::String::op_Equality(value, static_cast<::System::String*>(nullptr)) && ::System::String::op_Equality(value, __S(73))))
    {
        this->StartSinging();
        ::ProjectZ::Game1::AudioManager->SetMusicFadeTransition(46, 2, 350.0f);
        (this->_currentState = ::ProjectZ::InGame::GameObjects::NPCs::ObjMarin_States::Singing);
        ::ProjectZ::Game1::GameManager->SaveManager->RemoveString(__S(2709));
    }
    ::System::String* singFinal = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s_s(__S(2710), __S(7));
    if (::System::String::op_Equality(singFinal, __S(73)))
    {
        this->StartSinging();
        (this->_currentState = ::ProjectZ::InGame::GameObjects::NPCs::ObjMarin_States::SingingFinal);
        ::ProjectZ::Game1::GameManager->SaveManager->RemoveString(__S(2710));
    }
    ::System::String* animalKey = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(__S(2711));
    if ((!::System::String::op_Equality(animalKey, static_cast<::System::String*>(nullptr)) && ::System::String::op_Equality(animalKey, __S(73))))
    {
        this->StartSinging();
        ::ProjectZ::Game1::AudioManager->SetMusicFadeTransition(46, 2, 350.0f);
        (this->_currentState = ::ProjectZ::InGame::GameObjects::NPCs::ObjMarin_States::AnimalSinging);
        ::ProjectZ::Game1::GameManager->SaveManager->RemoveString(__S(2711));
    }
    ::System::String* walrusKey = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(__S(2712));
    if ((!::System::String::op_Equality(walrusKey, static_cast<::System::String*>(nullptr)) && ::System::String::op_Equality(walrusKey, __S(73))))
    {
        this->StopSinging();
        (this->_currentState = ::ProjectZ::InGame::GameObjects::NPCs::ObjMarin_States::Sequence);
        ::ProjectZ::Game1::GameManager->SaveManager->RemoveString(__S(2712));
    }
    ::System::String* animationKey = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(__S(2713));
    if ((!::System::String::IsNullOrEmpty(animationKey)))
    {
        this->_animator->Play_s(animationKey);
        (this->_currentState = ::ProjectZ::InGame::GameObjects::NPCs::ObjMarin_States::Sequence);
        ::ProjectZ::Game1::GameManager->SaveManager->RemoveString(__S(2713));
    }
    ::System::String* stopSingingKey = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(__S(2714));
    if ((!::System::String::op_Equality(stopSingingKey, static_cast<::System::String*>(nullptr)) && ::System::String::op_Equality(stopSingingKey, __S(73))))
    {
        this->StartSinging();
        ::ProjectZ::Game1::AudioManager->SetMusic(46, 2, true);
        (this->_currentState = ::ProjectZ::InGame::GameObjects::NPCs::ObjMarin_States::SingingWalrus);
        ::ProjectZ::Game1::GameManager->SaveManager->RemoveString(__S(2714));
    }
    ::System::String* duoKey = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(__S(2715));
    if ((!::System::String::op_Equality(duoKey, static_cast<::System::String*>(nullptr)) && ::System::String::op_Equality(duoKey, __S(73))))
    {
        (this->_duoIndex = 0);
        (this->_duoCounter = 0.0f);
        this->StartSinging();
        ::ProjectZ::Game1::AudioManager->SetMusic(73, 2, true);
        (this->_currentState = ::ProjectZ::InGame::GameObjects::NPCs::ObjMarin_States::SingingDuo);
        ::ProjectZ::InGame::Map::MapManager::ObjLink->FreezePlayer();
        ::ProjectZ::Game1::GameManager->SaveManager->RemoveString(__S(2715));
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMarin::Interact() -> bool {
    if ((((this->_currentState != ::ProjectZ::InGame::GameObjects::NPCs::ObjMarin_States::Idle) && (this->_currentState != ::ProjectZ::InGame::GameObjects::NPCs::ObjMarin_States::AnimalSinging)) && (this->_currentState != ::ProjectZ::InGame::GameObjects::NPCs::ObjMarin_States::PostDuo)))
    {
        return false;
    }
    if ((this->_currentState == ::ProjectZ::InGame::GameObjects::NPCs::ObjMarin_States::AnimalSinging))
    {
        (this->_isSinging = false);
        this->_animator->Play_s(__S(96));
        ::ProjectZ::Game1::AudioManager->SetMusicFadeTransition(-1, 2, 350.0f);
    }
    ::ProjectZ::Game1::GameManager->StartDialogPath(__S(2175));
    return true;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMarin::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    this->_bodyDrawComponent->Draw->Invoke(spriteBatch);
    ::Microsoft::Xna::Framework::Vector2 leftNotePosition = ::Microsoft::Xna::Framework::Vector2(((this->EntityPosition->get_X() - 8.0f) - (static_cast<float>((this->_spriteNote->SourceRectangle).Width) / 2.0f)), ((this->EntityPosition->get_Y() - 16.0f) - (static_cast<float>((this->_spriteNote->SourceRectangle).Height) / 2.0f)));
    ::Microsoft::Xna::Framework::Vector2 leftNoteDirection = ::Microsoft::Xna::Framework::Vector2(-0.4f, -1.0f);
    this->DrawNote(spriteBatch, leftNotePosition, leftNoteDirection, 0);
    ::Microsoft::Xna::Framework::Vector2 rightNotePosition = ::Microsoft::Xna::Framework::Vector2(((this->EntityPosition->get_X() + 8.0f) - (static_cast<float>((this->_spriteNote->SourceRectangle).Width) / 2.0f)), ((this->EntityPosition->get_Y() - 16.0f) - (static_cast<float>((this->_spriteNote->SourceRectangle).Height) / 2.0f)));
    ::Microsoft::Xna::Framework::Vector2 rightNoteDirection = ::Microsoft::Xna::Framework::Vector2(0.4f, -1.0f);
    this->DrawNote(spriteBatch, rightNotePosition, rightNoteDirection, (this->_cycleTime / 2));
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMarin::DrawNote(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch, ::Microsoft::Xna::Framework::Vector2 position, ::Microsoft::Xna::Framework::Vector2 direction, int32_t timeOffset) -> void {
    if (((this->_noteCount < static_cast<float>(timeOffset)) || ((!this->_isSinging) && (static_cast<float>(((static_cast<int32_t>((((this->_noteCount - static_cast<float>(timeOffset)) / static_cast<float>(this->_cycleTime)) + 1.0f)) * this->_cycleTime) + timeOffset)) > this->_noteEndTime))))
    {
        return;
    }
    float time_ = ::System::fmod_((this->_noteCount + static_cast<float>(timeOffset)), static_cast<float>(this->_cycleTime));
    (position += (((direction * time_) * 0.02f) + ((::Microsoft::Xna::Framework::Vector2((-(direction).X), (direction).Y) * static_cast<float>(::System::Math::Sin((static_cast<double>(time_) * 0.015)))) * 1.25f)));
    float transparency = 1.0f;
    if ((time_ > static_cast<float>((this->_cycleTime - 100))))
    {
        (transparency = ((static_cast<float>(this->_cycleTime) - time_) / 100.0f));
    }
    else
    {
        if ((time_ < 100.0f))
        {
            (transparency = (time_ / 100.0f));
        }
    }
    ::ProjectZ::InGame::Graphics::DrawHelper::DrawNormalized_SpriteBatch_DictAtlasEntry_Vector2_Color(spriteBatch, this->_spriteNote, position, (::Microsoft::Xna::Framework::Color::get_White() * transparency));
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMarin::get__playerInField() -> bool {
    return (this->_fieldRectangle).Contains(::ProjectZ::InGame::Map::MapManager::ObjLink->get_CenterPosition());
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMarin::get_DungeonLeaveSequence() -> bool {
    return this->_dungeonLeaveSequence;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMarin::get_IsVisible() -> bool {
    return this->_isVisible;
}

void ::ProjectZ::InGame::GameObjects::NPCs::ObjMarin::set_IsVisible(bool value) {
    (this->_isVisible = value);
    if ((!value))
    {
        (this->_hideRequested = true);
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMarin::get_IsActive() -> bool {
    return this->::ProjectZ::InGame::GameObjects::Base::GameObject::get_IsActive();
}

void ::ProjectZ::InGame::GameObjects::NPCs::ObjMarin::set_IsActive(bool value) {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::set_IsActive(value);
    if (value)
    {
        this->Activate();
    }
}

// ---- DictAtlasEntry.cs
auto ::ProjectZ::InGame::Graphics::DictAtlasEntry::__ctor(::Microsoft::Xna::Framework::Graphics::Texture2D* texture, ::Microsoft::Xna::Framework::Rectangle sourceRectangle, ::Microsoft::Xna::Framework::Vector2 origin, int32_t texelScale) -> ::ProjectZ::InGame::Graphics::DictAtlasEntry* {
    this->TextureScale = 1;
    this->Scale = 1.0f;
    (this->Texture = texture);
    (this->SourceRectangle = sourceRectangle);
    (this->Origin = origin);
    (this->TexelScale = ((texelScale < 1) ? 1 : texelScale));
    (this->ScaledRectangle = sourceRectangle);
    (this->ScaledOrigin = origin);
    return this;
}

// ---- ItemDrawHelper.cs
auto ::ProjectZ::InGame::Graphics::ItemDrawHelper::Load() -> void {
    ::System::String* modFile = ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::get_PathLAHDMods(), __S(2921));
    ::ProjectZ::InGame::Things::ModFile::ParseStatic(modFile, ::System::TypeOf<::ProjectZ::InGame::Graphics::ItemDrawHelper>());
    ::Microsoft::Xna::Framework::Color redCloak = ::Microsoft::Xna::Framework::Color(::ProjectZ::InGame::Graphics::ItemDrawHelper::tunic_red_r, ::ProjectZ::InGame::Graphics::ItemDrawHelper::tunic_red_g, ::ProjectZ::InGame::Graphics::ItemDrawHelper::tunic_red_b);
    ::Microsoft::Xna::Framework::Color grnCloak = ::Microsoft::Xna::Framework::Color(::ProjectZ::InGame::Graphics::ItemDrawHelper::tunic_grn_r, ::ProjectZ::InGame::Graphics::ItemDrawHelper::tunic_grn_g, ::ProjectZ::InGame::Graphics::ItemDrawHelper::tunic_grn_b);
    ::Microsoft::Xna::Framework::Color bluCloak = ::Microsoft::Xna::Framework::Color(::ProjectZ::InGame::Graphics::ItemDrawHelper::tunic_blu_r, ::ProjectZ::InGame::Graphics::ItemDrawHelper::tunic_blu_g, ::ProjectZ::InGame::Graphics::ItemDrawHelper::tunic_blu_b);
    (::ProjectZ::InGame::Graphics::ItemDrawHelper::CloakColors = ::System::Array<::Microsoft::Xna::Framework::Color>::Of({grnCloak, bluCloak, redCloak}));
    if ((!::ProjectZ::InGame::Graphics::ItemDrawHelper::instrument_color_cycle))
    {
        (::ProjectZ::InGame::Graphics::ItemDrawHelper::_relictColorOne = ::Microsoft::Xna::Framework::Color::get_Transparent());
        (::ProjectZ::InGame::Graphics::ItemDrawHelper::_relictColorTwo = ::Microsoft::Xna::Framework::Color::get_Transparent());
    }
    (::ProjectZ::InGame::Graphics::ItemDrawHelper::SpriteLetter = ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(2922)));
    (::ProjectZ::InGame::Graphics::ItemDrawHelper::SpriteHeart = ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(2923)));
    (::ProjectZ::InGame::Graphics::ItemDrawHelper::SpriteRubee = ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(2924)));
    (::ProjectZ::InGame::Graphics::ItemDrawHelper::SpriteKey = ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(2925)));
    (::ProjectZ::InGame::Graphics::ItemDrawHelper::RecLetters = ::ProjectZ::InGame::Graphics::ItemDrawHelper::SpriteLetter->ScaledRectangle);
    (::ProjectZ::InGame::Graphics::ItemDrawHelper::RecHeart = ::ProjectZ::InGame::Graphics::ItemDrawHelper::SpriteHeart->ScaledRectangle);
    (::ProjectZ::InGame::Graphics::ItemDrawHelper::RecRubee = ::ProjectZ::InGame::Graphics::ItemDrawHelper::SpriteRubee->ScaledRectangle);
    (::ProjectZ::InGame::Graphics::ItemDrawHelper::RecKey = ::ProjectZ::InGame::Graphics::ItemDrawHelper::SpriteKey->ScaledRectangle);
    (::ProjectZ::InGame::Graphics::ItemDrawHelper::RubeeSize = ::Microsoft::Xna::Framework::Point(((((::ProjectZ::InGame::Graphics::ItemDrawHelper::RecLetters).Width + ::ProjectZ::InGame::Graphics::ItemDrawHelper::LetterMargin) * 3) + (::ProjectZ::InGame::Graphics::ItemDrawHelper::RecRubee).Width), (::ProjectZ::InGame::Graphics::ItemDrawHelper::RecRubee).Height));
    (::ProjectZ::InGame::Graphics::ItemDrawHelper::KeySize = ::Microsoft::Xna::Framework::Point(((((::ProjectZ::InGame::Graphics::ItemDrawHelper::RecLetters).Width + ::ProjectZ::InGame::Graphics::ItemDrawHelper::LetterMargin) * 3) + (::ProjectZ::InGame::Graphics::ItemDrawHelper::RecKey).Width), (::ProjectZ::InGame::Graphics::ItemDrawHelper::RecKey).Height));
}

auto ::ProjectZ::InGame::Graphics::ItemDrawHelper::RefreshImagesUI() -> void {
    (::ProjectZ::InGame::Graphics::ItemDrawHelper::SpriteLetter = ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(2922)));
    (::ProjectZ::InGame::Graphics::ItemDrawHelper::SpriteHeart = ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(2923)));
    (::ProjectZ::InGame::Graphics::ItemDrawHelper::SpriteRubee = ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(2924)));
    (::ProjectZ::InGame::Graphics::ItemDrawHelper::SpriteKey = ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(2925)));
}

auto ::ProjectZ::InGame::Graphics::ItemDrawHelper::Init() -> void {
    (::ProjectZ::InGame::Graphics::ItemDrawHelper::_rubyAnimation = false);
    (::ProjectZ::InGame::Graphics::ItemDrawHelper::_heartAnimation = false);
    ::ProjectZ::InGame::Things::GameItemCollected* item = ::ProjectZ::Game1::GameManager->GetItem(__S(77));
    if ((static_cast<::System::Object*>(item) != static_cast<::System::Object*>(nullptr)))
    {
        (::ProjectZ::InGame::Graphics::ItemDrawHelper::_rubyCount = item->Count);
    }
    else
    {
        (::ProjectZ::InGame::Graphics::ItemDrawHelper::_rubyCount = 0);
    }
    (::ProjectZ::InGame::Graphics::ItemDrawHelper::_heartCount = ::ProjectZ::Game1::GameManager->CurrentHealth);
}

auto ::ProjectZ::InGame::Graphics::ItemDrawHelper::Update() -> void {
    if (::ProjectZ::InGame::Graphics::ItemDrawHelper::instrument_color_cycle)
    {
        (::ProjectZ::InGame::Graphics::ItemDrawHelper::_colorCounter += ::ProjectZ::Game1::DeltaTime);
        int32_t upTime = 2666;
        float timeR = ::System::fmod_((::ProjectZ::InGame::Graphics::ItemDrawHelper::_colorCounter - static_cast<float>(upTime)), 8000.0f);
        float timeG = ::System::fmod_(::ProjectZ::InGame::Graphics::ItemDrawHelper::_colorCounter, 8000.0f);
        float timeB = ::System::fmod_((::ProjectZ::InGame::Graphics::ItemDrawHelper::_colorCounter - static_cast<float>((upTime * 2))), 8000.0f);
        float colorR = ::Microsoft::Xna::Framework::MathHelper::Clamp(((::System::MathF::Abs((timeR - static_cast<float>(upTime))) / (static_cast<float>(upTime) / 2.25f)) - 1.0f), 0.0f, 1.0f);
        float colorG = ::Microsoft::Xna::Framework::MathHelper::Clamp(((::System::MathF::Abs((timeG - static_cast<float>(upTime))) / (static_cast<float>(upTime) / 2.25f)) - 1.0f), 0.0f, 1.0f);
        float colorB = ::Microsoft::Xna::Framework::MathHelper::Clamp(((::System::MathF::Abs((timeB - static_cast<float>(upTime))) / (static_cast<float>(upTime) / 2.25f)) - 1.0f), 0.0f, 1.0f);
        (::ProjectZ::InGame::Graphics::ItemDrawHelper::_relictColorOne = ::Microsoft::Xna::Framework::Color(::Microsoft::Xna::Framework::MathHelper::Clamp(static_cast<int32_t>(static_cast<uint8_t>((colorR * 120.0f))), 0, 255), ::Microsoft::Xna::Framework::MathHelper::Clamp(static_cast<int32_t>(static_cast<uint8_t>((colorG * 80.0f))), 0, 255), ::Microsoft::Xna::Framework::MathHelper::Clamp(static_cast<int32_t>(static_cast<uint8_t>((colorB * 140.0f))), 0, 255)));
        (::ProjectZ::InGame::Graphics::ItemDrawHelper::_relictColorTwo = ::Microsoft::Xna::Framework::Color(::Microsoft::Xna::Framework::MathHelper::Clamp(static_cast<int32_t>(static_cast<uint8_t>((colorR * 220.0f))), 0, 255), ::Microsoft::Xna::Framework::MathHelper::Clamp(static_cast<int32_t>(static_cast<uint8_t>((colorG * 180.0f))), 0, 255), ::Microsoft::Xna::Framework::MathHelper::Clamp(static_cast<int32_t>(static_cast<uint8_t>((colorB * 240.0f))), 0, 255)));
    }
    ::ProjectZ::InGame::Graphics::ItemDrawHelper::UpdateRubyAnimation();
    ::ProjectZ::InGame::Graphics::ItemDrawHelper::UpdateHeartAnimation();
}

auto ::ProjectZ::InGame::Graphics::ItemDrawHelper::InstantRupeeCollection(int32_t value) -> void {
    (::ProjectZ::InGame::Graphics::ItemDrawHelper::_rubyCount = value);
    (::ProjectZ::InGame::Graphics::ItemDrawHelper::_rubyEnd = value);
    (::ProjectZ::InGame::Graphics::ItemDrawHelper::_rubyAnimation = false);
}

auto ::ProjectZ::InGame::Graphics::ItemDrawHelper::UpdateRubyAnimation() -> void {
    ::ProjectZ::InGame::Things::GameItemCollected* item = ::ProjectZ::Game1::GameManager->GetItem(__S(77));
    int32_t realCount = 0;
    if ((static_cast<::System::Object*>(item) != static_cast<::System::Object*>(nullptr)))
    {
        (realCount = item->Count);
    }
    if (((!::ProjectZ::Game1::GameManager->InGameOverlay->TextboxOverlay->IsOpen) && (!::ProjectZ::Game1::GameManager->InGameOverlay->MenuIsOpen())))
    {
        if ((!::ProjectZ::InGame::Graphics::ItemDrawHelper::_rubyAnimation))
        {
            if (((::ProjectZ::InGame::Graphics::ItemDrawHelper::_rubyCount + 1) < realCount))
            {
                (::ProjectZ::InGame::Graphics::ItemDrawHelper::_rubyCounter = 0.0f);
                (::ProjectZ::InGame::Graphics::ItemDrawHelper::_rubyAnimation = true);
                (::ProjectZ::InGame::Graphics::ItemDrawHelper::_rubyStart = ::ProjectZ::InGame::Graphics::ItemDrawHelper::_rubyCount);
                (::ProjectZ::InGame::Graphics::ItemDrawHelper::_rubyEnd = realCount);
                (::ProjectZ::InGame::Graphics::ItemDrawHelper::_rubySoundIndex = 0.0f);
                (::ProjectZ::InGame::Graphics::ItemDrawHelper::_rubyCount++);
                (::ProjectZ::InGame::Graphics::ItemDrawHelper::_rubyTime = static_cast<float>((32 * (realCount - ::ProjectZ::InGame::Graphics::ItemDrawHelper::_rubyCount))));
                if ((::ProjectZ::InGame::Graphics::ItemDrawHelper::_rubyTime > 2000.0f))
                {
                    (::ProjectZ::InGame::Graphics::ItemDrawHelper::_rubyTime = 2000.0f);
                }
            }
            else
            {
                if (((::ProjectZ::InGame::Graphics::ItemDrawHelper::_rubyCount - 1) > realCount))
                {
                    (::ProjectZ::InGame::Graphics::ItemDrawHelper::_rubyCounter = 0.0f);
                    (::ProjectZ::InGame::Graphics::ItemDrawHelper::_rubyAnimation = true);
                    (::ProjectZ::InGame::Graphics::ItemDrawHelper::_rubyStart = ::ProjectZ::InGame::Graphics::ItemDrawHelper::_rubyCount);
                    (::ProjectZ::InGame::Graphics::ItemDrawHelper::_rubyEnd = realCount);
                    (::ProjectZ::InGame::Graphics::ItemDrawHelper::_rubySoundIndex = 0.0f);
                    (::ProjectZ::InGame::Graphics::ItemDrawHelper::_rubyCount--);
                    (::ProjectZ::InGame::Graphics::ItemDrawHelper::_rubyTime = static_cast<float>((32 * (::ProjectZ::InGame::Graphics::ItemDrawHelper::_rubyCount - realCount))));
                    if ((::ProjectZ::InGame::Graphics::ItemDrawHelper::_rubyTime > 2000.0f))
                    {
                        (::ProjectZ::InGame::Graphics::ItemDrawHelper::_rubyTime = 2000.0f);
                    }
                }
                else
                {
                    (::ProjectZ::InGame::Graphics::ItemDrawHelper::_rubyCount = realCount);
                }
            }
        }
        if ((::ProjectZ::InGame::Graphics::ItemDrawHelper::_rubyAnimation && (::ProjectZ::InGame::Graphics::ItemDrawHelper::_rubyCount != ::ProjectZ::InGame::Graphics::ItemDrawHelper::_rubyEnd)))
        {
            (::ProjectZ::InGame::Graphics::ItemDrawHelper::_rubyCounter += ::ProjectZ::Game1::DeltaTime);
            if ((::ProjectZ::InGame::Graphics::ItemDrawHelper::_rubyCounter > ::ProjectZ::InGame::Graphics::ItemDrawHelper::_rubyTime))
            {
                (::ProjectZ::InGame::Graphics::ItemDrawHelper::_rubyCounter = ::ProjectZ::InGame::Graphics::ItemDrawHelper::_rubyTime);
            }
            (::ProjectZ::InGame::Graphics::ItemDrawHelper::_rubyCount = static_cast<int32_t>(::Microsoft::Xna::Framework::MathHelper::Lerp(static_cast<float>(::ProjectZ::InGame::Graphics::ItemDrawHelper::_rubyStart), static_cast<float>(::ProjectZ::InGame::Graphics::ItemDrawHelper::_rubyEnd), (::ProjectZ::InGame::Graphics::ItemDrawHelper::_rubyCounter / ::ProjectZ::InGame::Graphics::ItemDrawHelper::_rubyTime))));
            if ((((::ProjectZ::InGame::Graphics::ItemDrawHelper::_rubySoundIndex + 1.0f) * 32.0f) <= ::ProjectZ::InGame::Graphics::ItemDrawHelper::_rubyCounter))
            {
                (::ProjectZ::InGame::Graphics::ItemDrawHelper::_rubySoundIndex++);
                ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(515), true, 1.0f, 0.0f, false, 0.0f);
            }
        }
        else
        {
            (::ProjectZ::InGame::Graphics::ItemDrawHelper::_rubyAnimation = false);
        }
    }
}

auto ::ProjectZ::InGame::Graphics::ItemDrawHelper::EnableHeartAnimationSound() -> void {
    (::ProjectZ::InGame::Graphics::ItemDrawHelper::_heartSounds = true);
}

auto ::ProjectZ::InGame::Graphics::ItemDrawHelper::UpdateHeartAnimation() -> void {
    int32_t realCount = ::ProjectZ::Game1::GameManager->CurrentHealth;
    if (((!::ProjectZ::Game1::GameManager->InGameOverlay->TextboxOverlay->IsOpen) && (!::ProjectZ::Game1::GameManager->InGameOverlay->MenuIsOpen())))
    {
        if ((!::ProjectZ::InGame::Graphics::ItemDrawHelper::_heartAnimation))
        {
            if (((::ProjectZ::InGame::Graphics::ItemDrawHelper::_heartCount + 4) < realCount))
            {
                (::ProjectZ::InGame::Graphics::ItemDrawHelper::_heartCounter = 0.0f);
                (::ProjectZ::InGame::Graphics::ItemDrawHelper::_heartAnimation = true);
                if ((!::ProjectZ::InGame::Graphics::ItemDrawHelper::_heartSounds))
                {
                    (::ProjectZ::InGame::Graphics::ItemDrawHelper::_heartCount += 4);
                }
                else
                {
                    (::ProjectZ::InGame::Graphics::ItemDrawHelper::_heartCounter = 200.0f);
                }
            }
            else
            {
                (::ProjectZ::InGame::Graphics::ItemDrawHelper::_heartCount = realCount);
            }
        }
        if ((::ProjectZ::InGame::Graphics::ItemDrawHelper::_heartAnimation && (::ProjectZ::InGame::Graphics::ItemDrawHelper::_heartCount != realCount)))
        {
            (::ProjectZ::InGame::Graphics::ItemDrawHelper::_heartCounter += ::ProjectZ::Game1::DeltaTime);
            if ((::ProjectZ::InGame::Graphics::ItemDrawHelper::_heartCounter > 200.0f))
            {
                (::ProjectZ::InGame::Graphics::ItemDrawHelper::_heartCounter -= 200.0f);
                (::ProjectZ::InGame::Graphics::ItemDrawHelper::_heartCount += 4);
                if (::ProjectZ::InGame::Graphics::ItemDrawHelper::_heartSounds)
                {
                    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(2349), true, 1.0f, 0.0f, false, 0.0f);
                }
                if ((::ProjectZ::InGame::Graphics::ItemDrawHelper::_heartCount >= realCount))
                {
                    (::ProjectZ::InGame::Graphics::ItemDrawHelper::_heartCount = realCount);
                    (::ProjectZ::InGame::Graphics::ItemDrawHelper::_heartAnimation = false);
                    (::ProjectZ::InGame::Graphics::ItemDrawHelper::_heartSounds = false);
                }
            }
        }
    }
}

auto ::ProjectZ::InGame::Graphics::ItemDrawHelper::DrawLevel(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch, int32_t posX, int32_t posY, int32_t number, int32_t scale, ::Microsoft::Xna::Framework::Color textColor) -> void {
    int32_t letter0 = ((number < 0) ? 0 : ((number / 10) + 1));
    int32_t letter1 = ((number < 0) ? ((-number) + 1) : ((number % 10) + 1));
    spriteBatch->Draw(::ProjectZ::InGame::Graphics::ItemDrawHelper::SpriteLetter->Texture, ::Microsoft::Xna::Framework::Rectangle(posX, posY, ((::ProjectZ::InGame::Graphics::ItemDrawHelper::RecLetters).Width * scale), ((::ProjectZ::InGame::Graphics::ItemDrawHelper::RecLetters).Height * scale)), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(::Microsoft::Xna::Framework::Rectangle(((::ProjectZ::InGame::Graphics::ItemDrawHelper::RecLetters).X + (letter0 * ((::ProjectZ::InGame::Graphics::ItemDrawHelper::RecLetters).Width + static_cast<int32_t>(::ProjectZ::InGame::Graphics::ItemDrawHelper::SpriteLetter->Scale)))), (::ProjectZ::InGame::Graphics::ItemDrawHelper::RecLetters).Y, (::ProjectZ::InGame::Graphics::ItemDrawHelper::RecLetters).Width, (::ProjectZ::InGame::Graphics::ItemDrawHelper::RecLetters).Height))), textColor);
    spriteBatch->Draw(::ProjectZ::InGame::Graphics::ItemDrawHelper::SpriteLetter->Texture, ::Microsoft::Xna::Framework::Rectangle((posX + ((::ProjectZ::InGame::Graphics::ItemDrawHelper::RecLetters).Width * scale)), posY, ((::ProjectZ::InGame::Graphics::ItemDrawHelper::RecLetters).Width * scale), ((::ProjectZ::InGame::Graphics::ItemDrawHelper::RecLetters).Height * scale)), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(::Microsoft::Xna::Framework::Rectangle(((::ProjectZ::InGame::Graphics::ItemDrawHelper::RecLetters).X + (letter1 * ((::ProjectZ::InGame::Graphics::ItemDrawHelper::RecLetters).Width + static_cast<int32_t>(::ProjectZ::InGame::Graphics::ItemDrawHelper::SpriteLetter->Scale)))), (::ProjectZ::InGame::Graphics::ItemDrawHelper::RecLetters).Y, (::ProjectZ::InGame::Graphics::ItemDrawHelper::RecLetters).Width, (::ProjectZ::InGame::Graphics::ItemDrawHelper::RecLetters).Height))), textColor);
}

auto ::ProjectZ::InGame::Graphics::ItemDrawHelper::DrawNumber(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch, int32_t posX, int32_t posY, int32_t number, int32_t length, int32_t scale, ::Microsoft::Xna::Framework::Color textColor) -> void {
    {
        int32_t i = 0;
        for (; (i < length); (i++))
        {
            int32_t letter = (((number / static_cast<int32_t>(::System::Math::Pow(10.0, static_cast<double>(((length - i) - 1))))) % 10) + 1);
            spriteBatch->Draw(::ProjectZ::InGame::Graphics::ItemDrawHelper::SpriteLetter->Texture, ::Microsoft::Xna::Framework::Rectangle((posX + ((((::ProjectZ::InGame::Graphics::ItemDrawHelper::RecLetters).Width + ::ProjectZ::InGame::Graphics::ItemDrawHelper::LetterMargin) * i) * scale)), posY, ((::ProjectZ::InGame::Graphics::ItemDrawHelper::RecLetters).Width * scale), ((::ProjectZ::InGame::Graphics::ItemDrawHelper::RecLetters).Height * scale)), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(::Microsoft::Xna::Framework::Rectangle(((::ProjectZ::InGame::Graphics::ItemDrawHelper::RecLetters).X + (letter * ((::ProjectZ::InGame::Graphics::ItemDrawHelper::RecLetters).Width + static_cast<int32_t>(::ProjectZ::InGame::Graphics::ItemDrawHelper::SpriteLetter->Scale)))), (::ProjectZ::InGame::Graphics::ItemDrawHelper::RecLetters).Y, (::ProjectZ::InGame::Graphics::ItemDrawHelper::RecLetters).Width, (::ProjectZ::InGame::Graphics::ItemDrawHelper::RecLetters).Height))), textColor);
        }
    }
}

auto ::ProjectZ::InGame::Graphics::ItemDrawHelper::DrawItem(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch, ::ProjectZ::InGame::Things::GameItem* item, ::Microsoft::Xna::Framework::Vector2 position, ::Microsoft::Xna::Framework::Color color, int32_t scale, bool mapSprite) -> void {
    if ((static_cast<::System::Object*>(item) == static_cast<::System::Object*>(nullptr)))
    {
        return;
    }
    ::ProjectZ::InGame::Things::GameItem* baseItem = ((item->SourceRectangle).HasValue ? item : ::ProjectZ::Game1::GameManager->ItemManager->get_Item(item->Name));
    ::Microsoft::Xna::Framework::Rectangle sourceRectangle = ::Microsoft::Xna::Framework::Rectangle{};
    ::ProjectZ::InGame::Graphics::DictAtlasEntry* sprite = static_cast<::ProjectZ::InGame::Graphics::DictAtlasEntry*>(nullptr);
    if (((static_cast<::System::Object*>(baseItem->MapSprite) != static_cast<::System::Object*>(nullptr)) && mapSprite))
    {
        (sprite = baseItem->MapSprite);
        (sourceRectangle = baseItem->MapSprite->ScaledRectangle);
    }
    else
    {
        (sprite = baseItem->Sprite);
        (sourceRectangle = baseItem->Sprite->ScaledRectangle);
    }
    if ((::System::String::op_Equality(item->Name, __S(77)) && item->AnimateSprite))
    {
        float frameLength = 166.66667f;
        ((sourceRectangle).X += (static_cast<int32_t>((::System::fmod_(::ProjectZ::Game1::TotalGameTime, static_cast<double>((frameLength * 4.0f))) / static_cast<double>(frameLength))) * ((sourceRectangle).Width + sprite->TextureScale)));
    }
    if ((::ProjectZ::Game1::GameManager->PieceOfPowerIsActive && (((::System::String::op_Equality(item->Name, __S(406)) || ::System::String::op_Equality(item->Name, __S(407))) || ::System::String::op_Equality(item->Name, __S(530))) || ::System::String::op_Equality(item->Name, __S(532)))))
    {
        int32_t offsetY = (item->Name->Contains(__S(2926)) ? 1 : 0);
        if ((::System::fmod_(::ProjectZ::Game1::TotalTime, 266.6666666666667) >= 133.33333333333334))
        {
            ::ProjectZ::InGame::Graphics::DictAtlasEntry* swordSprite = (item->Name->Contains(__S(2926)) ? ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(2927)) : ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(2928)));
            (sourceRectangle = swordSprite->SourceRectangle);
        }
        ::ProjectZ::InGame::Graphics::DrawHelper::DrawNormalized_SpriteBatch_Texture2D_Vector2_Rectangle_Color_f(spriteBatch, sprite->Texture, ::Microsoft::Xna::Framework::Vector2((position).X, ((position).Y - static_cast<float>(offsetY))), sourceRectangle, color, (static_cast<float>(scale) * sprite->Scale));
    }
    else
    {
        if (::System::String::op_Equality(item->Name, __S(391)))
        {
            if ((::System::fmod_(::ProjectZ::Game1::TotalTime, 266.6666666666667) >= 133.33333333333334))
            {
                ((sourceRectangle).X += ((sourceRectangle).Width + sprite->TextureScale));
            }
            ::ProjectZ::InGame::Graphics::DrawHelper::DrawNormalized_SpriteBatch_Texture2D_Vector2_Rectangle_Color_f(spriteBatch, sprite->Texture, ::Microsoft::Xna::Framework::Vector2((position).X, (position).Y), sourceRectangle, color, (static_cast<float>(scale) * sprite->Scale));
        }
        else
        {
            if (::System::String::op_Equality(item->Name, __S(431)))
            {
                float transparency = (static_cast<float>((color).get_A()) / 255.0f);
                ::ProjectZ::InGame::Graphics::DrawHelper::DrawNormalized_SpriteBatch_Texture2D_Vector2_Rectangle_Color_f(spriteBatch, sprite->Texture, ::Microsoft::Xna::Framework::Vector2((position).X, (position).Y), sourceRectangle, (::Microsoft::Xna::Framework::Color(253, 188, 140) * transparency), (static_cast<float>(scale) * sprite->Scale));
                ::ProjectZ::InGame::Graphics::DrawHelper::DrawNormalized_SpriteBatch_Texture2D_Vector2_Rectangle_Color_f(spriteBatch, sprite->Texture, ::Microsoft::Xna::Framework::Vector2((position).X, (position).Y), ::Microsoft::Xna::Framework::Rectangle((sourceRectangle).X, ((sourceRectangle).Y + (sourceRectangle).Height), (sourceRectangle).Width, (sourceRectangle).Height), (::ProjectZ::InGame::Graphics::ItemDrawHelper::CloakColors->at(1) * transparency), (static_cast<float>(scale) * sprite->Scale));
            }
            else
            {
                if (::System::String::op_Equality(item->Name, __S(432)))
                {
                    float transparency = (static_cast<float>((color).get_A()) / 255.0f);
                    ::ProjectZ::InGame::Graphics::DrawHelper::DrawNormalized_SpriteBatch_Texture2D_Vector2_Rectangle_Color_f(spriteBatch, sprite->Texture, ::Microsoft::Xna::Framework::Vector2((position).X, (position).Y), sourceRectangle, (::Microsoft::Xna::Framework::Color(253, 188, 140) * transparency), (static_cast<float>(scale) * sprite->Scale));
                    ::ProjectZ::InGame::Graphics::DrawHelper::DrawNormalized_SpriteBatch_Texture2D_Vector2_Rectangle_Color_f(spriteBatch, sprite->Texture, ::Microsoft::Xna::Framework::Vector2((position).X, (position).Y), ::Microsoft::Xna::Framework::Rectangle((sourceRectangle).X, ((sourceRectangle).Y + (sourceRectangle).Height), (sourceRectangle).Width, (sourceRectangle).Height), (::ProjectZ::InGame::Graphics::ItemDrawHelper::CloakColors->at(2) * transparency), (static_cast<float>(scale) * sprite->Scale));
                }
                else
                {
                    if ((!item->Instrument))
                    {
                        ::ProjectZ::InGame::Graphics::DrawHelper::DrawNormalized_SpriteBatch_Texture2D_Vector2_Rectangle_Color_f(spriteBatch, sprite->Texture, ::Microsoft::Xna::Framework::Vector2((position).X, (position).Y), sourceRectangle, color, (static_cast<float>(scale) * sprite->Scale));
                    }
                    else
                    {
                        float vecX = (::ProjectZ::InGame::Things::GameSettings::PixelSnapping ? ::System::MathF::Round((position).X) : (static_cast<float>(::System::Math::Round(static_cast<double>(((position).X * ::ProjectZ::InGame::Map::MapManager::Camera->Scale)))) / ::ProjectZ::InGame::Map::MapManager::Camera->Scale));
                        float vecY = (::ProjectZ::InGame::Things::GameSettings::PixelSnapping ? ::System::MathF::Round((position).Y) : (static_cast<float>(::System::Math::Round(static_cast<double>(((position).Y * ::ProjectZ::InGame::Map::MapManager::Camera->Scale)))) / ::ProjectZ::InGame::Map::MapManager::Camera->Scale));
                        ::Microsoft::Xna::Framework::Vector2 normalizedPosition = ::Microsoft::Xna::Framework::Vector2(vecX, vecY);
                        ::ProjectZ::InGame::Graphics::ItemDrawHelper::DrawInstrument_SpriteBatch_DictAtlasEntry_Vector2(spriteBatch, sprite, normalizedPosition);
                    }
                }
            }
        }
    }
}

auto ::ProjectZ::InGame::Graphics::ItemDrawHelper::DrawInstrument_SpriteBatch_DictAtlasEntry_Vector2(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch, ::ProjectZ::InGame::Graphics::DictAtlasEntry* sprite, ::Microsoft::Xna::Framework::Vector2 position) -> void {
    ::Microsoft::Xna::Framework::Rectangle rectangle = sprite->ScaledRectangle;
    spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::get_SprItem(), position, ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(::Microsoft::Xna::Framework::Rectangle(((rectangle).X + 0), (rectangle).Y, (rectangle).Width, (rectangle).Height))), ::Microsoft::Xna::Framework::Color::get_White(), 0.0f, ::Microsoft::Xna::Framework::Vector2::get_Zero(), sprite->Scale, static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0), 0.0f);
    spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::get_SprItem(), position, ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(::Microsoft::Xna::Framework::Rectangle(((rectangle).X + (16 * sprite->TextureScale)), (rectangle).Y, (rectangle).Width, (rectangle).Height))), ::ProjectZ::InGame::Graphics::ItemDrawHelper::_relictColorOne, 0.0f, ::Microsoft::Xna::Framework::Vector2::get_Zero(), sprite->Scale, static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0), 0.0f);
    spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::get_SprItem(), position, ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(::Microsoft::Xna::Framework::Rectangle(((rectangle).X + (32 * sprite->TextureScale)), (rectangle).Y, (rectangle).Width, (rectangle).Height))), ::ProjectZ::InGame::Graphics::ItemDrawHelper::_relictColorTwo, 0.0f, ::Microsoft::Xna::Framework::Vector2::get_Zero(), sprite->Scale, static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0), 0.0f);
}

auto ::ProjectZ::InGame::Graphics::ItemDrawHelper::DrawInstrument_SpriteBatch_DictAtlasEntry_Vector2_f(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch, ::ProjectZ::InGame::Graphics::DictAtlasEntry* sprite, ::Microsoft::Xna::Framework::Vector2 position, float uiScale) -> void {
    ::Microsoft::Xna::Framework::Rectangle rectangle = sprite->ScaledRectangle;
    float finalScale = (sprite->Scale * uiScale);
    spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::get_SprItem(), position, ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(::Microsoft::Xna::Framework::Rectangle((rectangle).X, (rectangle).Y, (rectangle).Width, (rectangle).Height))), ::Microsoft::Xna::Framework::Color::get_White(), 0.0f, ::Microsoft::Xna::Framework::Vector2::get_Zero(), finalScale, static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0), 0.0f);
    spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::get_SprItem(), position, ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(::Microsoft::Xna::Framework::Rectangle(((rectangle).X + (16 * sprite->TextureScale)), (rectangle).Y, (rectangle).Width, (rectangle).Height))), ::ProjectZ::InGame::Graphics::ItemDrawHelper::_relictColorOne, 0.0f, ::Microsoft::Xna::Framework::Vector2::get_Zero(), finalScale, static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0), 0.0f);
    spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::get_SprItem(), position, ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(::Microsoft::Xna::Framework::Rectangle(((rectangle).X + (32 * sprite->TextureScale)), (rectangle).Y, (rectangle).Width, (rectangle).Height))), ::ProjectZ::InGame::Graphics::ItemDrawHelper::_relictColorTwo, 0.0f, ::Microsoft::Xna::Framework::Vector2::get_Zero(), finalScale, static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0), 0.0f);
}

auto ::ProjectZ::InGame::Graphics::ItemDrawHelper::DrawRelictBackground(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch, ::Microsoft::Xna::Framework::Vector2 position) -> void {
    spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::get_SprItem(), position, ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(::ProjectZ::InGame::Graphics::ItemDrawHelper::_recRelicts)), ::ProjectZ::InGame::Graphics::ItemDrawHelper::_relictColorOne);
}

auto ::ProjectZ::InGame::Graphics::ItemDrawHelper::DrawItemWithInfo(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch, ::ProjectZ::InGame::Things::GameItemCollected* itemCollected, ::Microsoft::Xna::Framework::Point offset, ::Microsoft::Xna::Framework::Rectangle rectangle, int32_t scale, ::Microsoft::Xna::Framework::Color color, bool forceMapSprite) -> void {
    if ((static_cast<::System::Object*>(itemCollected) == static_cast<::System::Object*>(nullptr)))
    {
        return;
    }
    ::ProjectZ::InGame::Things::GameItem* item = ::ProjectZ::Game1::GameManager->ItemManager->get_Item(itemCollected->Name);
    ::Microsoft::Xna::Framework::Rectangle sourceRectangle = ::Microsoft::Xna::Framework::Rectangle{};
    if ((item->SourceRectangle).HasValue)
    {
        (sourceRectangle = (item->SourceRectangle).get_Value());
    }
    else
    {
        ::ProjectZ::InGame::Things::GameItem* baseItem = ::ProjectZ::Game1::GameManager->ItemManager->get_Item(item->Name);
        (sourceRectangle = (baseItem->SourceRectangle).get_Value());
    }
    int32_t width = (sourceRectangle).Width;
    if ((item->Level > 0))
    {
        (width += ((1 + ((::ProjectZ::InGame::Graphics::ItemDrawHelper::RecLetters).Width * 2)) + ::ProjectZ::InGame::Graphics::ItemDrawHelper::LetterMargin));
    }
    else
    {
        if ((item->MaxCount != 1))
        {
            (width += ((1 + ((::ProjectZ::InGame::Graphics::ItemDrawHelper::RecLetters).Width * item->DrawLength)) + ::ProjectZ::InGame::Graphics::ItemDrawHelper::LetterMargin));
        }
    }
    ::Microsoft::Xna::Framework::Point itemPosition = ::Microsoft::Xna::Framework::Point(((((offset).X + ((rectangle).X * scale)) + (((rectangle).Width * scale) / 2)) - ((width / 2) * scale)), ((((offset).Y + ((rectangle).Y * scale)) + (((rectangle).Height * scale) / 2)) - (((sourceRectangle).Height / 2) * scale)));
    ::Microsoft::Xna::Framework::Point textPosition = ::Microsoft::Xna::Framework::Point(((itemPosition).X + (((sourceRectangle).Width + 1) * scale)), (((itemPosition).Y + ((sourceRectangle).Height * scale)) - ((::ProjectZ::InGame::Graphics::ItemDrawHelper::RecLetters).Height * scale)));
    ::ProjectZ::InGame::Graphics::ItemDrawHelper::DrawItem(spriteBatch, item, ::Microsoft::Xna::Framework::Vector2(static_cast<float>((itemPosition).X), static_cast<float>((itemPosition).Y)), color, scale, forceMapSprite);
    if ((item->Level > 0))
    {
        ::ProjectZ::InGame::Graphics::ItemDrawHelper::DrawLevel(spriteBatch, (textPosition).X, (textPosition).Y, (-item->Level), scale, (::Microsoft::Xna::Framework::Color::get_Black() * (static_cast<float>((color).get_A()) / 255.0f)));
    }
    else
    {
        if ((item->MaxCount != 1))
        {
            ::ProjectZ::InGame::Graphics::ItemDrawHelper::DrawNumber(spriteBatch, (textPosition).X, (textPosition).Y, itemCollected->Count, item->DrawLength, scale, (::Microsoft::Xna::Framework::Color::get_Black() * (static_cast<float>((color).get_A()) / 255.0f)));
        }
    }
}

auto ::ProjectZ::InGame::Graphics::ItemDrawHelper::GetRubeeRectangle(::Microsoft::Xna::Framework::Point position, int32_t scale) -> ::Microsoft::Xna::Framework::Rectangle {
    return ::Microsoft::Xna::Framework::Rectangle(((position).X - (::ProjectZ::InGame::Graphics::ItemDrawHelper::_paddingHud * scale)), ((position).Y - (::ProjectZ::InGame::Graphics::ItemDrawHelper::_paddingHud * scale)), ((((((::ProjectZ::InGame::Graphics::ItemDrawHelper::RecLetters).Width + ::ProjectZ::InGame::Graphics::ItemDrawHelper::LetterMargin) * 3) + (::ProjectZ::InGame::Graphics::ItemDrawHelper::RecRubee).Width) + (::ProjectZ::InGame::Graphics::ItemDrawHelper::_paddingHud * 2)) * scale), (((::ProjectZ::InGame::Graphics::ItemDrawHelper::RecLetters).Height + (::ProjectZ::InGame::Graphics::ItemDrawHelper::_paddingHud * 2)) * scale));
}

auto ::ProjectZ::InGame::Graphics::ItemDrawHelper::DrawRubee(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch, ::Microsoft::Xna::Framework::Point position, int32_t scale, ::Microsoft::Xna::Framework::Color color) -> void {
    ::ProjectZ::InGame::Graphics::ItemDrawHelper::DrawNumber(spriteBatch, (position).X, (position).Y, ::ProjectZ::InGame::Graphics::ItemDrawHelper::_rubyCount, 3, scale, color);
    spriteBatch->Draw(::ProjectZ::InGame::Graphics::ItemDrawHelper::SpriteRubee->Texture, ::Microsoft::Xna::Framework::Rectangle(((position).X + ((((::ProjectZ::InGame::Graphics::ItemDrawHelper::RecLetters).Width + ::ProjectZ::InGame::Graphics::ItemDrawHelper::LetterMargin) * 3) * scale)), ((position).Y - (1 * scale)), (((::ProjectZ::InGame::Graphics::ItemDrawHelper::RecRubee).Width * scale) + 1), ((::ProjectZ::InGame::Graphics::ItemDrawHelper::RecRubee).Height * scale)), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(::ProjectZ::InGame::Graphics::ItemDrawHelper::RecRubee)), (::Microsoft::Xna::Framework::Color::get_White() * (static_cast<float>((color).get_A()) / 255.0f)));
}

auto ::ProjectZ::InGame::Graphics::ItemDrawHelper::GetKeyRectangle(::Microsoft::Xna::Framework::Point position, int32_t scale) -> ::Microsoft::Xna::Framework::Rectangle {
    return ::Microsoft::Xna::Framework::Rectangle(((position).X - (::ProjectZ::InGame::Graphics::ItemDrawHelper::_paddingHud * scale)), ((position).Y - (::ProjectZ::InGame::Graphics::ItemDrawHelper::_paddingHud * scale)), ((((((::ProjectZ::InGame::Graphics::ItemDrawHelper::RecLetters).Width + ::ProjectZ::InGame::Graphics::ItemDrawHelper::LetterMargin) * 3) + (::ProjectZ::InGame::Graphics::ItemDrawHelper::RecKey).Width) + (::ProjectZ::InGame::Graphics::ItemDrawHelper::_paddingHud * 2)) * scale), (((::ProjectZ::InGame::Graphics::ItemDrawHelper::RecLetters).Height + (::ProjectZ::InGame::Graphics::ItemDrawHelper::_paddingHud * 2)) * scale));
}

auto ::ProjectZ::InGame::Graphics::ItemDrawHelper::DrawSmallKeys(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch, ::Microsoft::Xna::Framework::Point position, int32_t scale, ::Microsoft::Xna::Framework::Color color) -> void {
    ::ProjectZ::InGame::Things::GameItemCollected* keyItem = ::ProjectZ::Game1::GameManager->GetItem(__S(102));
    if ((static_cast<::System::Object*>(keyItem) == static_cast<::System::Object*>(nullptr)))
    {
        return;
    }
    spriteBatch->Draw(::ProjectZ::InGame::Graphics::ItemDrawHelper::SpriteKey->Texture, ::Microsoft::Xna::Framework::Rectangle(((position).X + ((((::ProjectZ::InGame::Graphics::ItemDrawHelper::RecLetters).Width + ::ProjectZ::InGame::Graphics::ItemDrawHelper::LetterMargin) * 3) * scale)), ((position).Y - (2 * scale)), ((::ProjectZ::InGame::Graphics::ItemDrawHelper::RecKey).Width * scale), ((::ProjectZ::InGame::Graphics::ItemDrawHelper::RecKey).Height * scale)), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(::ProjectZ::InGame::Graphics::ItemDrawHelper::RecKey)), (::Microsoft::Xna::Framework::Color::get_White() * (static_cast<float>((color).get_A()) / 255.0f)));
    ::ProjectZ::InGame::Graphics::ItemDrawHelper::DrawNumber(spriteBatch, (position).X, (position).Y, keyItem->Count, 3, scale, (::Microsoft::Xna::Framework::Color::get_Black() * (static_cast<float>((color).get_A()) / 255.0f)));
}

auto ::ProjectZ::InGame::Graphics::ItemDrawHelper::GetHeartRectangle(::Microsoft::Xna::Framework::Point position, int32_t scale) -> ::Microsoft::Xna::Framework::Rectangle {
    int32_t width = ::Microsoft::Xna::Framework::MathHelper::Clamp(::ProjectZ::Game1::GameManager->MaxHearts, 0, 7);
    int32_t height = static_cast<int32_t>(::System::Math::Ceiling(static_cast<double>((static_cast<float>(::ProjectZ::Game1::GameManager->MaxHearts) / 7.0f))));
    return ::Microsoft::Xna::Framework::Rectangle(((position).X - (::ProjectZ::InGame::Graphics::ItemDrawHelper::_paddingHud * scale)), ((position).Y - (::ProjectZ::InGame::Graphics::ItemDrawHelper::_paddingHud * scale)), ((((width * (::ProjectZ::InGame::Graphics::ItemDrawHelper::RecHeart).Width) + (width - 1)) + (::ProjectZ::InGame::Graphics::ItemDrawHelper::_paddingHud * 2)) * scale), ((((::ProjectZ::InGame::Graphics::ItemDrawHelper::RecHeart).Height * height) + (::ProjectZ::InGame::Graphics::ItemDrawHelper::_paddingHud * 2)) * scale));
}

auto ::ProjectZ::InGame::Graphics::ItemDrawHelper::DrawHearts(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch, ::Microsoft::Xna::Framework::Point position, int32_t scale, ::Microsoft::Xna::Framework::Color color) -> void {
    {
        int32_t i = 0;
        for (; (i < ::ProjectZ::Game1::GameManager->MaxHearts); (i++))
        {
            int32_t heartValue = (::ProjectZ::InGame::Graphics::ItemDrawHelper::_heartCount - (i * 4));
            int32_t type = 0;
            if ((heartValue <= 0))
            {
                (type = 4);
            }
            else
            {
                if ((heartValue <= 3))
                {
                    (type = (4 - heartValue));
                }
            }
            spriteBatch->Draw(::ProjectZ::InGame::Graphics::ItemDrawHelper::SpriteHeart->Texture, ::Microsoft::Xna::Framework::Rectangle(((position).X + ((((::ProjectZ::InGame::Graphics::ItemDrawHelper::RecHeart).Width + ::ProjectZ::InGame::Graphics::ItemDrawHelper::_heartsDistanceA) * (i % 7)) * scale)), ((position).Y + ((((::ProjectZ::InGame::Graphics::ItemDrawHelper::RecHeart).Width + ::ProjectZ::InGame::Graphics::ItemDrawHelper::_heartsDistanceA) * (i / 7)) * scale)), ((::ProjectZ::InGame::Graphics::ItemDrawHelper::RecHeart).Width * scale), ((::ProjectZ::InGame::Graphics::ItemDrawHelper::RecHeart).Height * scale)), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(::Microsoft::Xna::Framework::Rectangle(((::ProjectZ::InGame::Graphics::ItemDrawHelper::RecHeart).X + (type * ((::ProjectZ::InGame::Graphics::ItemDrawHelper::RecHeart).Width + static_cast<int32_t>((static_cast<float>(::ProjectZ::InGame::Graphics::ItemDrawHelper::_heartsDistanceB) * ::ProjectZ::InGame::Graphics::ItemDrawHelper::SpriteHeart->Scale))))), (::ProjectZ::InGame::Graphics::ItemDrawHelper::RecHeart).Y, (::ProjectZ::InGame::Graphics::ItemDrawHelper::RecHeart).Width, (::ProjectZ::InGame::Graphics::ItemDrawHelper::RecHeart).Height))), color);
        }
    }
}

// ---- ControlMappingPage.cs
auto ::ProjectZ::InGame::Pages::ControlMappingPage::__ctor(int32_t width, int32_t height) -> ::ProjectZ::InGame::Pages::ControlMappingPage* {
    this->_lastControllerIndex = ::ProjectZ::InGame::Controls::ControlHandler::ControllerIndex;
    this->_dummyButton = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceButton>())->__ctor_0();
    this->::ProjectZ::InGame::Interface::InterfacePage::__ctor();
    (this->_rowHeaderColor = this->_dummyButton->Color);
    ::ProjectZ::InGame::Interface::InterfaceListLayout* controlLayout = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t1->Size = ::Microsoft::Xna::Framework::Point(width, (height - 16))); (__t1->Selectable = true); return __t1; }());
    controlLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>((::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceLabel>())->__ctor_SpriteFont_s_Point_Point(::ProjectZ::InGame::Graphics::Resources::GameHeaderFont, __S(3302), ::Microsoft::Xna::Framework::Point((width - 50), static_cast<int32_t>((static_cast<double>(height) * ::ProjectZ::InGame::Things::Values::MenuHeaderSize))), ::Microsoft::Xna::Framework::Point(0, -10))));
    int32_t controllerHeight = static_cast<int32_t>((static_cast<double>(height) * ::ProjectZ::InGame::Things::Values::MenuContentSize));
    int32_t buttonWidth = 65;
    int32_t labelWidth = 117;
    int32_t labelHeight = 10;
    int32_t headerHeight = 12;
    int32_t timerWidth = 25;
    ::ProjectZ::InGame::Interface::InterfaceListLayout* remapHeader = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t2->AutoSize = true); (__t2->Margin = ::Microsoft::Xna::Framework::Point(0, 1)); (__t2->HorizontalMode = true); (__t2->CornerRadius = 0.0f); (__t2->Color = this->_rowHeaderColor); return __t2; }());
    remapHeader->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t3 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t3->Size = ::Microsoft::Xna::Framework::Point(buttonWidth, headerHeight)); return __t3; }())));
    remapHeader->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>((::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceLabel>())->__ctor_s_Point_Point(__S(3303), ::Microsoft::Xna::Framework::Point(labelWidth, headerHeight), ::Microsoft::Xna::Framework::Point(0, 0))));
    remapHeader->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>((::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceLabel>())->__ctor_s_Point_Point(__S(3304), ::Microsoft::Xna::Framework::Point(labelWidth, headerHeight), ::Microsoft::Xna::Framework::Point(0, 0))));
    remapHeader->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>((::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceLabel>())->__ctor_s_Point_Point(__S(0), ::Microsoft::Xna::Framework::Point(timerWidth, headerHeight), ::Microsoft::Xna::Framework::Point(0, 0))));
    controlLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(remapHeader));
    ::ProjectZ::InGame::Interface::InterfaceListLayout* remapButtons = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t4 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t4->AutoSize = true); (__t4->Margin = ::Microsoft::Xna::Framework::Point(2, 0)); (__t4->Selectable = true); return __t4; }());
    (this->_remapButtons = ::System::Array<::ProjectZ::InGame::Interface::InterfaceListLayout*>::New((::System::Enum::GetValues(::System::TypeOf<::ProjectZ::InGame::Controls::CButtons>())->get_Length() - 3)));
    int32_t index_ = 0;
    for (::System::Object* __e_eButton : ::System::iter(*(::System::Enum::GetValues(::System::TypeOf<::ProjectZ::InGame::Controls::CButtons>()))))
    {
        auto eButton = ::System::gc_new<::System::Cell<::ProjectZ::InGame::Controls::CButtons>>(::System::unbox<::ProjectZ::InGame::Controls::CButtons>(__e_eButton));
        {
            if ((((eButton->v == ::ProjectZ::InGame::Controls::CButtons::None) || (eButton->v == ::ProjectZ::InGame::Controls::CButtons::LS)) || (eButton->v == ::ProjectZ::InGame::Controls::CButtons::RS)))
            {
                continue;
            }
            ::System::String* overrideText = __S(0);
            if ((((index_ >= 4) && (index_ <= 13))))
            {
                (overrideText = ::ProjectZ::InGame::Controls::ControlHandler::ControllerLabels->at(::ProjectZ::InGame::Controls::ControlHandler::ControllerIndex, (index_ - 4)));
            }
            (this->_remapButtons->at(index_) = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t5 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t5->Size = ::Microsoft::Xna::Framework::Point(((buttonWidth + (labelWidth * 2)) + timerWidth), labelHeight)); (__t5->HorizontalMode = true); return __t5; }()));
            this->_remapButtons->at(index_)->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>((::ProjectZ::InGame::Pages::ControlMappingPage::_buttonLabels->at(index_) = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceLabel* { auto __t6 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceLabel>())->__ctor_s_Point_Point(::System::String::Concat(__S(3305), ::System::ToStr(eButton->v)), ::Microsoft::Xna::Framework::Point(buttonWidth, labelHeight), ::Microsoft::Xna::Framework::Point::get_Zero()); (__t6->CornerRadius = 0.0f); (__t6->Color = this->_rowHeaderColor); (__t6->OverrideText = overrideText); return __t6; }()))));
            this->_remapButtons->at(index_)->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(([&]() -> ::ProjectZ::InGame::Interface::InterfaceLabel* { auto __t7 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceLabel>())->__ctor_s_Point_Point(__S(38), ::Microsoft::Xna::Framework::Point(labelWidth, labelHeight), ::Microsoft::Xna::Framework::Point(0, 0)); (__t7->Translate = false); return __t7; }())));
            this->_remapButtons->at(index_)->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(([&]() -> ::ProjectZ::InGame::Interface::InterfaceLabel* { auto __t8 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceLabel>())->__ctor_s_Point_Point(__S(38), ::Microsoft::Xna::Framework::Point(labelWidth, labelHeight), ::Microsoft::Xna::Framework::Point(0, 0)); (__t8->Translate = false); return __t8; }())));
            this->_remapButtons->at(index_)->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(([&]() -> ::ProjectZ::InGame::Interface::InterfaceLabel* { auto __t9 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceLabel>())->__ctor_s_Point_Point(__S(38), ::Microsoft::Xna::Framework::Point(timerWidth, labelHeight), ::Microsoft::Xna::Framework::Point(0, 0)); __t9->set_TextAlignment(::ProjectZ::InGame::Interface::InterfaceElement_Gravities::Left); (__t9->Translate = false); return __t9; }())));
            auto capturedIndex = ::System::gc_new<::System::Cell<int32_t>>(index_);
            ::ProjectZ::InGame::Interface::InterfaceButton* remapButton = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceButton* { auto __t10 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceButton>())->__ctor_Point_Point_InterfaceElement_BFunction(::Microsoft::Xna::Framework::Point(((buttonWidth + (labelWidth * 2)) + timerWidth), labelHeight), ::Microsoft::Xna::Framework::Point(0, 0), static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_remapButtons->at(index_)), ::System::Delegate<void(::ProjectZ::InGame::Interface::InterfaceElement*)>::New({static_cast<::System::Object*>(this), eButton, capturedIndex}, [=, this](::ProjectZ::InGame::Interface::InterfaceElement* element) -> void
                {
                    this->StartButtonRemap(eButton->v, capturedIndex->v);
                    return;
                })); (__t10->CornerRadius = 0.0f); (__t10->Color = ::Microsoft::Xna::Framework::Color::get_Transparent()); return __t10; }());
            remapButtons->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(remapButton));
            remapButtons->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t11 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t11->Size = ::Microsoft::Xna::Framework::Point(1, 1)); return __t11; }())));
            (index_++);
        }
    }
    (this->_bottomBar = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t12 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t12->Size = ::Microsoft::Xna::Framework::Point((width - 50), (static_cast<int32_t>((static_cast<double>(height) * ::ProjectZ::InGame::Things::Values::MenuFooterSize)) - 20))); (__t12->HorizontalMode = true); (__t12->Selectable = true); return __t12; }()));
    this->_bottomBar->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>((::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceButton>())->__ctor_Point_Point_s_BFunction(::Microsoft::Xna::Framework::Point(64, 18), ::Microsoft::Xna::Framework::Point(2, 4), __S(3306), ([&]() { auto __t13 = this; return ::System::Delegate<void(::ProjectZ::InGame::Interface::InterfaceElement*)>::Method((intptr_t)2312, __t13, [__t13](::ProjectZ::InGame::Interface::InterfaceElement* __a0) -> void { __t13->SetControlStyle1(__a0); }); }()))));
    this->_bottomBar->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>((::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceButton>())->__ctor_Point_Point_s_BFunction(::Microsoft::Xna::Framework::Point(64, 18), ::Microsoft::Xna::Framework::Point(2, 4), __S(3307), ([&]() { auto __t14 = this; return ::System::Delegate<void(::ProjectZ::InGame::Interface::InterfaceElement*)>::Method((intptr_t)2313, __t14, [__t14](::ProjectZ::InGame::Interface::InterfaceElement* __a0) -> void { __t14->SetControlStyle2(__a0); }); }()))));
    this->_bottomBar->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>((::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceButton>())->__ctor_Point_Point_s_BFunction(::Microsoft::Xna::Framework::Point(64, 18), ::Microsoft::Xna::Framework::Point(2, 4), __S(3197), ::System::Delegate<void(::ProjectZ::InGame::Interface::InterfaceElement*)>::New({}, [=](::ProjectZ::InGame::Interface::InterfaceElement* element) -> void
        {
            ::ProjectZ::Game1::UiPageManager->PopPage(static_cast<::System::Collections::Generic::Dictionary<::System::String*, ::System::Object*>*>(nullptr), ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::RightToLeft, ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::RightToLeft, false);
            return;
        }))));
    controlLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(remapButtons));
    controlLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_bottomBar));
    (this->PageLayout = static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(controlLayout));
    this->UpdateUi();
    return this;
}

auto ::ProjectZ::InGame::Pages::ControlMappingPage::StartButtonRemap(::ProjectZ::InGame::Controls::CButtons eButton, int32_t index_) -> void {
    (this->_updateButton = true);
    (this->_selectedButton = eButton);
    (this->_remapTimer = 5.0);
    (this->_remapTimerLabel = ::System::cast<::ProjectZ::InGame::Interface::InterfaceLabel>(this->_remapButtons->at(index_)->Elements->get_Item(3)));
    ::System::cast<::ProjectZ::InGame::Interface::InterfaceLabel>(this->_remapButtons->at(index_)->Elements->get_Item(1))->SetText(__S(3308));
    ::System::cast<::ProjectZ::InGame::Interface::InterfaceLabel>(this->_remapButtons->at(index_)->Elements->get_Item(2))->SetText(__S(3308));
    this->_remapTimerLabel->SetText(::System::Prim<int32_t>::ToString(static_cast<int32_t>(this->_remapTimer)));
}

auto ::ProjectZ::InGame::Pages::ControlMappingPage::UpdateLabels() -> void {
    {
        int32_t index_ = 0;
        for (; (index_ < ::ProjectZ::InGame::Pages::ControlMappingPage::_buttonLabels->get_Length()); (index_++))
        {
            ::System::String* overrideText = __S(0);
            if ((((index_ >= 4) && (index_ <= 13))))
            {
                (overrideText = ::ProjectZ::InGame::Controls::ControlHandler::ControllerLabels->at(::ProjectZ::InGame::Controls::ControlHandler::ControllerIndex, (index_ - 4)));
            }
            if (!::System::String::op_Equality(overrideText, __S(0)))
            {
                (::ProjectZ::InGame::Pages::ControlMappingPage::_buttonLabels->at(index_)->OverrideText = overrideText);
            }
        }
    }
}

auto ::ProjectZ::InGame::Pages::ControlMappingPage::OnLoad(::System::Collections::Generic::Dictionary<::System::String*, ::System::Object*>* intent) -> void {
    if ((this->_lastControllerIndex != ::ProjectZ::InGame::Controls::ControlHandler::ControllerIndex))
    {
        this->UpdateUi();
        (this->_lastControllerIndex = ::ProjectZ::InGame::Controls::ControlHandler::ControllerIndex);
    }
    this->_bottomBar->Deselect(false);
    this->_bottomBar->Select(::ProjectZ::InGame::Interface::InterfaceElement_Directions::Right, false);
    this->_bottomBar->Deselect(false);
    this->PageLayout->Deselect(false);
    this->PageLayout->Select(::ProjectZ::InGame::Interface::InterfaceElement_Directions::Top, false);
}

auto ::ProjectZ::InGame::Pages::ControlMappingPage::Update(::ProjectZ::InGame::Controls::CButtons pressedButtons, ::Microsoft::Xna::Framework::GameTime* gameTime) -> void {
    if (this->_updateButton)
    {
        (this->_remapTimer -= (gameTime->get_ElapsedGameTime()).get_TotalSeconds());
        this->_remapTimerLabel->SetText(::System::Prim<int32_t>::ToString((static_cast<int32_t>(this->_remapTimer) + 1)));
        ::System::Collections::Generic::List<::Microsoft::Xna::Framework::Input::Keys>* pressedKeys = ::ProjectZ::Base::InputHandler::GetPressedKeys();
        if ((pressedKeys->get_Count() > 0))
        {
            (this->_updateButton = false);
            ::Microsoft::Xna::Framework::Input::Keys currentKey = ::ProjectZ::InGame::Controls::ControlHandler::ButtonDictionary->get_Item(this->_selectedButton)->Keys->at(0);
            if ((pressedKeys->get_Item(0) != currentKey))
            {
                this->UpdateKeyboard(this->_selectedButton, pressedKeys->get_Item(0));
            }
            this->UpdateUi();
        }
        ::System::Collections::Generic::List<::Microsoft::Xna::Framework::Input::Buttons>* pressedGamepadButtons = ::ProjectZ::Base::InputHandler::GetPressedButtons();
        if ((pressedGamepadButtons->get_Count() > 0))
        {
            (this->_updateButton = false);
            ::Microsoft::Xna::Framework::Input::Buttons currentButton = ::ProjectZ::InGame::Controls::ControlHandler::ButtonDictionary->get_Item(this->_selectedButton)->Buttons->at(0);
            if ((pressedGamepadButtons->get_Item(0) != currentButton))
            {
                this->UpdateButton(this->_selectedButton, pressedGamepadButtons->get_Item(0));
            }
            this->UpdateUi();
        }
        if ((this->_remapTimer <= 0.0))
        {
            (this->_updateButton = false);
            this->UpdateUi();
        }
        ::ProjectZ::Base::InputHandler::ResetInputState();
        if (this->_updateButton)
        {
            this->::ProjectZ::InGame::Interface::InterfacePage::Update(pressedButtons, gameTime);
        }
    }
    else
    {
        this->::ProjectZ::InGame::Interface::InterfacePage::Update(pressedButtons, gameTime);
        if (::ProjectZ::InGame::Controls::ControlHandler::ButtonPressed(::ProjectZ::InGame::Controls::ControlHandler::CancelButton, false))
        {
            ::ProjectZ::Game1::UiPageManager->PopPage(static_cast<::System::Collections::Generic::Dictionary<::System::String*, ::System::Object*>*>(nullptr), ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::RightToLeft, ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::RightToLeft, false);
        }
    }
}

auto ::ProjectZ::InGame::Pages::ControlMappingPage::UpdateUi() -> void {
    int32_t buttonNr = 0;
    for (::System::Collections::Generic::KeyValuePair<::ProjectZ::InGame::Controls::CButtons, ::ProjectZ::InGame::Controls::ButtonMapper*> bEntry : ::System::iter(*(::ProjectZ::InGame::Controls::ControlHandler::ButtonDictionary)))
    {
        if ((((bEntry).get_Key() == ::ProjectZ::InGame::Controls::CButtons::LS) || ((bEntry).get_Key() == ::ProjectZ::InGame::Controls::CButtons::RS)))
        {
            continue;
        }
        ::System::String* str = __S(0);
        {
            int32_t j = 0;
            for (; (j < (bEntry).get_Value()->Keys->get_Length()); (j++))
            {
                (str = ::System::String::Concat(str, ::System::ToStr((bEntry).get_Value()->Keys->at(j))));
            }
        }
        ::System::cast<::ProjectZ::InGame::Interface::InterfaceLabel>(this->_remapButtons->at(buttonNr)->Elements->get_Item(1))->SetText(str);
        (str = __S(363));
        {
            int32_t j = 0;
            for (; (j < (bEntry).get_Value()->Buttons->get_Length()); (j++))
            {
                (str = ::System::String::Concat(str, ::ProjectZ::InGame::Controls::ControlHandler::GetButtonName((bEntry).get_Value()->Buttons->at(j))));
            }
        }
        ::System::cast<::ProjectZ::InGame::Interface::InterfaceLabel>(this->_remapButtons->at(buttonNr)->Elements->get_Item(2))->SetText(str);
        ::System::cast<::ProjectZ::InGame::Interface::InterfaceLabel>(this->_remapButtons->at(buttonNr)->Elements->get_Item(3))->SetText(__S(0));
        (buttonNr++);
    }
}

auto ::ProjectZ::InGame::Pages::ControlMappingPage::UpdateKeyboard(::ProjectZ::InGame::Controls::CButtons buttonIndex, ::Microsoft::Xna::Framework::Input::Keys newKey) -> void {
    for (::System::Collections::Generic::KeyValuePair<::ProjectZ::InGame::Controls::CButtons, ::ProjectZ::InGame::Controls::ButtonMapper*> button : ::System::iter(*(::ProjectZ::InGame::Controls::ControlHandler::ButtonDictionary)))
    {
        if ((((button).get_Value()->Keys->at(0) == newKey) && ((button).get_Key() != buttonIndex)))
        {
            ((button).get_Value()->Keys->at(0) = ::ProjectZ::InGame::Controls::ControlHandler::ButtonDictionary->get_Item(this->_selectedButton)->Keys->at(0));
        }
    }
    (::ProjectZ::InGame::Controls::ControlHandler::ButtonDictionary->get_Item(this->_selectedButton)->Keys = ::System::Array<::Microsoft::Xna::Framework::Input::Keys>::Of({newKey}));
}

auto ::ProjectZ::InGame::Pages::ControlMappingPage::UpdateButton(::ProjectZ::InGame::Controls::CButtons buttonIndex, ::Microsoft::Xna::Framework::Input::Buttons newButton) -> void {
    for (::System::Collections::Generic::KeyValuePair<::ProjectZ::InGame::Controls::CButtons, ::ProjectZ::InGame::Controls::ButtonMapper*> button : ::System::iter(*(::ProjectZ::InGame::Controls::ControlHandler::ButtonDictionary)))
    {
        if ((((button).get_Value()->Buttons->at(0) == newButton) && ((button).get_Key() != buttonIndex)))
        {
            ((button).get_Value()->Buttons->at(0) = ::ProjectZ::InGame::Controls::ControlHandler::ButtonDictionary->get_Item(this->_selectedButton)->Buttons->at(0));
        }
    }
    (::ProjectZ::InGame::Controls::ControlHandler::ButtonDictionary->get_Item(this->_selectedButton)->Buttons = ::System::Array<::Microsoft::Xna::Framework::Input::Buttons>::Of({newButton}));
}

auto ::ProjectZ::InGame::Pages::ControlMappingPage::SetControlStyle1(::ProjectZ::InGame::Interface::InterfaceElement* element) -> void {
    ::ProjectZ::InGame::Controls::ControlHandler::SetControlStyle1();
    this->UpdateUi();
    ::ProjectZ::Base::InputHandler::ResetInputState();
}

auto ::ProjectZ::InGame::Pages::ControlMappingPage::SetControlStyle2(::ProjectZ::InGame::Interface::InterfaceElement* element) -> void {
    ::ProjectZ::InGame::Controls::ControlHandler::SetControlStyle2();
    this->UpdateUi();
    ::ProjectZ::Base::InputHandler::ResetInputState();
}

// ---- SaveLoadMap.cs
auto ::ProjectZ::InGame::SaveLoad::SaveLoadMap::LoadMap_Map(::ProjectZ::InGame::Map::Map* map) -> void {
    auto __c_map = ::System::gc_new<::System::Cell<::ProjectZ::InGame::Map::Map*>>(map);
    ::ProjectZ::Game1::UiManager->EnqueueDeferredAction(::System::Delegate<void()>::New({__c_map}, [=]() -> void
        {
            ::ProjectZ::InGame::SaveLoad::SaveLoadMap::LoadMapInternal(__c_map->v);
            return;
        }));
}

auto ::ProjectZ::InGame::SaveLoad::SaveLoadMap::LoadMapInternal(::ProjectZ::InGame::Map::Map* map) -> void {
    ::System::String* defaultPath = (::System::String::IsNullOrEmpty(map->MapFileName) ? static_cast<::System::String*>(nullptr) : ::System::IO::Path::GetDirectoryName(::System::IO::Path::GetFullPath(map->MapFileName)));
    ::System::String* path{};
    if (::ProjectZ::Game1::get_FileDialogService()->TryOpen(__S(201), defaultPath, path))
    {
        ::ProjectZ::InGame::SaveLoad::SaveLoadMap::EditorLoadMap(path, map);
    }
}

auto ::ProjectZ::InGame::SaveLoad::SaveLoadMap::EditorLoadMap(::System::String* filePath, ::ProjectZ::InGame::Map::Map* map) -> void {
    ::System::String* safeFileName = ::System::IO::Path::GetFileName(filePath);
    (map->MapName = safeFileName);
    ::ProjectZ::InGame::SaveLoad::SaveLoadMap::LoadMapFile(filePath, map);
    map->Objects->LoadObjects();
    ::ProjectZ::Game1::GameManager->MapManager->FinishLoadingMap(map);
}

auto ::ProjectZ::InGame::SaveLoad::SaveLoadMap::SaveMapDialog(::ProjectZ::InGame::Map::Map* map) -> void {
    auto __c_map = ::System::gc_new<::System::Cell<::ProjectZ::InGame::Map::Map*>>(map);
    ::ProjectZ::Game1::UiManager->EnqueueDeferredAction(::System::Delegate<void()>::New({__c_map}, [=]() -> void
        {
            ::ProjectZ::InGame::SaveLoad::SaveLoadMap::SaveMapDialogInternal(__c_map->v);
            return;
        }));
}

auto ::ProjectZ::InGame::SaveLoad::SaveLoadMap::SaveMapDialogInternal(::ProjectZ::InGame::Map::Map* map) -> void {
    ::System::String* defaultPath = (::System::String::IsNullOrEmpty(map->MapFileName) ? static_cast<::System::String*>(nullptr) : ::System::IO::Path::GetDirectoryName(::System::IO::Path::GetFullPath(map->MapFileName)));
    ::System::String* path{};
    if (::ProjectZ::Game1::get_FileDialogService()->TrySave(__S(201), defaultPath, path))
    {
        ::ProjectZ::InGame::SaveLoad::SaveLoadMap::SaveMapFile(path, map);
    }
}

auto ::ProjectZ::InGame::SaveLoad::SaveLoadMap::SaveMap(::ProjectZ::InGame::Map::Map* map) -> void {
    ::ProjectZ::InGame::SaveLoad::SaveLoadMap::SaveMapFile(map->MapFileName, map);
}

auto ::ProjectZ::InGame::SaveLoad::SaveLoadMap::UpdateMaps() -> void {
    ::ProjectZ::Game1::UiManager->EnqueueDeferredAction(::System::Delegate<void()>::Method((intptr_t)2317, nullptr, []() -> void { ::ProjectZ::InGame::SaveLoad::SaveLoadMap::UpdateMapsInternal(); }));
}

auto ::ProjectZ::InGame::SaveLoad::SaveLoadMap::UpdateMapsInternal() -> void {
    ::ProjectZ::InGame::Map::Map* newMap = (::System::gc_alloc<::ProjectZ::InGame::Map::Map>())->__ctor();
    for (::System::String* fileName : ::System::iter(*(::ProjectZ::Game1::get_FileDialogService()->OpenMultiple(__S(201)))))
    {
        ::ProjectZ::InGame::SaveLoad::SaveLoadMap::LoadMapFile(fileName, newMap);
        ::ProjectZ::InGame::SaveLoad::SaveLoadMap::SaveMapFile(fileName, newMap);
    }
}

auto ::ProjectZ::InGame::SaveLoad::SaveLoadMap::ImportTilemap() -> void {
    ::ProjectZ::Game1::UiManager->EnqueueDeferredAction(::System::Delegate<void()>::Method((intptr_t)2318, nullptr, []() -> void { ::ProjectZ::InGame::SaveLoad::SaveLoadMap::ImportTilemapInternal(); }));
}

auto ::ProjectZ::InGame::SaveLoad::SaveLoadMap::ImportTilemapInternal() -> void {
    ::System::String* filePath{};
    if ((!::ProjectZ::Game1::get_FileDialogService()->TryOpen(__S(3592), static_cast<::System::String*>(nullptr), filePath)))
    {
        return;
    }
    ::System::IO::StreamReader* reader = ::System::gc_new<::System::IO::StreamReader>(filePath);
    ::System::String* tilesetName = ::System::String::Concat(::System::IO::Path::GetFileName(filePath)->Replace(__S(428), __S(0)), __S(58));
    int32_t mapWidth = ::System::Convert::ToInt32(reader->ReadLine());
    int32_t mapDepth = 3;
    int32_t mapHeight = ::System::Convert::ToInt32(reader->ReadLine());
    (::ProjectZ::Game1::GameManager->MapManager->CurrentMap = ::ProjectZ::InGame::Map::Map::CreateEmptyMap());
    (::ProjectZ::Game1::GameManager->MapManager->CurrentMap->MapFileName = filePath->Replace(__S(428), __S(3593)));
    (::ProjectZ::Game1::GameManager->MapManager->CurrentMap->TileMap->TilesetPath = tilesetName);
    ::ProjectZ::Game1::GameManager->MapManager->CurrentMap->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(::ProjectZ::InGame::Map::MapManager::ObjLink));
    (::ProjectZ::InGame::Map::MapManager::ObjLink->Map = ::ProjectZ::Game1::GameManager->MapManager->CurrentMap);
    (::ProjectZ::Game1::GameManager->MapManager->CurrentMap->TileMap->ArrayTileMap = ::System::Array3<int32_t>::New(mapWidth, mapHeight, mapDepth));
    {
        int32_t y = 0;
        for (; (y < mapHeight); (y++))
        {
            ::System::String* strLine = reader->ReadLine();
            if (::System::String::op_Equality(strLine, static_cast<::System::String*>(nullptr)))
            {
                continue;
            }
            ::System::Array<::System::String*>* strTiles = strLine->Split((char16_t)44, static_cast<::System::StringSplitOptions>(0));
            {
                int32_t x = 0;
                for (; (x < mapWidth); (x++))
                {
                    (::ProjectZ::Game1::GameManager->MapManager->CurrentMap->TileMap->ArrayTileMap->at(x, y, 0) = (::System::String::op_Equality(strTiles->at(x), __S(0)) ? -1 : ::System::Prim<int32_t>::Parse(strTiles->at(x))));
                }
            }
        }
    }
    reader->Close();
    (::ProjectZ::Game1::GameManager->MapManager->CurrentMap->HoleMap->ArrayTileMap = ::System::Array3<int32_t>::New(mapWidth, mapHeight, 1));
    {
        int32_t y = 0;
        for (; (y < mapHeight); (y++))
        {
            {
                int32_t x = 0;
                for (; (x < mapWidth); (x++))
                {
                    (::ProjectZ::Game1::GameManager->MapManager->CurrentMap->HoleMap->ArrayTileMap->at(x, y, 0) = -1);
                }
            }
        }
    }
    ::ProjectZ::Game1::GameManager->MapManager->CurrentMap->TileMap->SetTileset(::ProjectZ::InGame::Graphics::Resources::GetTexture(tilesetName), 16);
    ::ProjectZ::Game1::GameManager->MapManager->CurrentMap->HoleMap->SetTileset(::ProjectZ::InGame::Graphics::Resources::GetTexture(__S(3594)), 16);
    {
        int32_t z = 1;
        for (; (z < mapDepth); (z++))
        {
            {
                int32_t y = 0;
                for (; (y < mapHeight); (y++))
                {
                    {
                        int32_t x = 0;
                        for (; (x < mapWidth); (x++))
                        {
                            (::ProjectZ::Game1::GameManager->MapManager->CurrentMap->TileMap->ArrayTileMap->at(x, y, z) = -1);
                        }
                    }
                }
            }
        }
    }
    (::ProjectZ::Game1::GameManager->MapManager->CurrentMap->DigMap = ::System::Array2<::System::String*>::New(mapWidth, mapHeight));
}

auto ::ProjectZ::InGame::SaveLoad::SaveLoadMap::SaveMapFile(::System::String* savePath, ::ProjectZ::InGame::Map::Map* map) -> void {
    ::System::String* strTempFile = ::System::String::Concat(savePath, __S(3595));
    ::System::String* strOldFile = ::System::String::Concat(savePath, __S(3596));
    ::System::IO::StreamWriter* writer = ::System::gc_new<::System::IO::StreamWriter>(strTempFile);
    writer->WriteLine(__S(464));
    writer->WriteLine(map->MapOffsetX);
    writer->WriteLine(map->MapOffsetY);
    ::ProjectZ::InGame::SaveLoad::SaveLoadMap::SaveTileMap(writer, map->TileMap);
    ::ProjectZ::InGame::SaveLoad::SaveLoadMap::SaveObjects(writer, map->Objects);
    writer->Close();
    if (::System::IO::File::Exists(savePath))
    {
        ::System::IO::File::Move(savePath, strOldFile);
        ::System::IO::File::Move(strTempFile, savePath);
        ::System::IO::File::Delete(strOldFile);
    }
    else
    {
        ::System::IO::File::Move(strTempFile, savePath);
    }
    if ((static_cast<::System::Object*>(map->DigMap) != static_cast<::System::Object*>(nullptr)))
    {
        ::ProjectZ::InGame::SaveLoad::SaveLoadMap::SaveDigMap(savePath, map);
    }
}

auto ::ProjectZ::InGame::SaveLoad::SaveLoadMap::SaveDigMap(::System::String* savePath, ::ProjectZ::InGame::Map::Map* map) -> void {
    (savePath = ::System::String::Concat(savePath, __S(3597)));
    ::System::String* pathTemp = ::System::String::Concat(savePath, __S(3595));
    ::System::String* pathDelete = ::System::String::Concat(savePath, __S(3596));
    ::ProjectZ::InGame::SaveLoad::DataMapSerializer::SaveData(pathTemp, map->DigMap);
    if (::System::IO::File::Exists(savePath))
    {
        ::System::IO::File::Move(savePath, pathDelete);
        ::System::IO::File::Move(pathTemp, savePath);
        ::System::IO::File::Delete(pathDelete);
    }
    else
    {
        ::System::IO::File::Move(pathTemp, savePath);
    }
}

auto ::ProjectZ::InGame::SaveLoad::SaveLoadMap::LoadMap_s_Map(::System::String* mapName, ::ProjectZ::InGame::Map::Map* map) -> void {
    (map->MapName = mapName);
    ::System::String* modFile = ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::get_PathMapMods(), mapName);
    ::System::String* mapFile = (::ProjectZ::InGame::Things::GameFS::Exists(modFile) ? modFile : ::ProjectZ::InGame::Things::GameFS::NormalizePath(::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::PathDataFolder, __S(374), mapName)));
    ::ProjectZ::InGame::SaveLoad::SaveLoadMap::LoadMapFile(mapFile, map);
}

auto ::ProjectZ::InGame::SaveLoad::SaveLoadMap::LoadMapFile(::System::String* fileName, ::ProjectZ::InGame::Map::Map* map) -> void {
    ::System::String* ap = ::ProjectZ::InGame::Things::GameFS::ToAssetPath(fileName);
    ::System::IO::Stream* stream = ::ProjectZ::InGame::Things::GameFS::OpenRead(ap);
    ::System::Finally __dispose_stream([&]{ if (stream) stream->Dispose(); });
    ::System::IO::StreamReader* reader = ::System::gc_new<::System::IO::StreamReader>(stream);
    ::System::Finally __dispose_reader([&]{ if (reader) reader->Dispose(); });
    map->Reset();
    (map->MapFileName = fileName);
    int32_t fileVersion = ::System::Prim<int32_t>::Parse(reader->ReadLine());
    if ((fileVersion > 2))
    {
        (map->MapOffsetX = ::System::Prim<int32_t>::Parse(reader->ReadLine()));
        (map->MapOffsetY = ::System::Prim<int32_t>::Parse(reader->ReadLine()));
    }
    { ::System::gc::PerfScope __p(::System::gc::kPerfTileParse); ::ProjectZ::InGame::SaveLoad::SaveLoadMap::LoadTileMap(reader, map->TileMap); }
    ::ProjectZ::InGame::SaveLoad::SaveLoadMap::CreateEmptyHoleMap(map->HoleMap, map->get_MapWidth(), map->get_MapHeight());
    map->HoleMap->SetTileset(::ProjectZ::InGame::Graphics::Resources::GetTexture(__S(3594)), 16);
    (map->StateMap = ::System::Array2<::ProjectZ::InGame::Map::MapStates_FieldStates>::New(map->get_MapWidth(), map->get_MapHeight()));
    (map->UpdateMap = ::System::Array2<int32_t>::New(map->get_MapWidth(), map->get_MapHeight()));
    { ::System::gc::PerfScope __p(::System::gc::kPerfObjParse); ::ProjectZ::InGame::SaveLoad::SaveLoadMap::LoadObjects(reader, map); }
    ::System::String* digPath = ::System::String::Concat(fileName, __S(3597));
    if (::ProjectZ::InGame::Things::GameFS::Exists(digPath))
    {
        // 3DS port (hand edit) [digcache]: the dig grid is read-only outside the editor and the
        // overworld's took ~100 ms per load. Big grids are parsed once and kept (pinned).
        static std::unordered_map<std::string, ::System::Array2<::System::String*>*> s_digCache;
        const std::string __key = digPath->utf8();
        auto __it = ::ProjectZ::Game1::EditorMode ? s_digCache.end() : s_digCache.find(__key);
        if (__it != s_digCache.end()) (map->DigMap = __it->second);
        else {
            (map->DigMap = ::ProjectZ::InGame::SaveLoad::DataMapSerializer::LoadData(digPath));
            if (!::ProjectZ::Game1::EditorMode && map->DigMap && map->DigMap->GetLength(0) * map->DigMap->GetLength(1) >= 4096) {
                ::System::gc::pin(static_cast<::System::Object*>(map->DigMap));
                s_digCache.emplace(__key, map->DigMap);
            }
        }
    }
    else
    {
        (map->DigMap = ::System::Array2<::System::String*>::New(map->get_MapWidth(), map->get_MapHeight()));
    }
}

auto ::ProjectZ::InGame::SaveLoad::SaveLoadMap::CreateEmptyHoleMap(::ProjectZ::InGame::Map::TileMap* holeMap, int32_t width, int32_t height) -> void {
    (holeMap->ArrayTileMap = ::System::Array3<int32_t>::New(width, height, 1));
    {
        int32_t y = 0;
        for (; (y < height); (y++))
        {
            {
                int32_t x = 0;
                for (; (x < width); (x++))
                {
                    (holeMap->ArrayTileMap->at(x, y, 0) = -1);
                }
            }
        }
    }
}

auto ::ProjectZ::InGame::SaveLoad::SaveLoadMap::SaveObjects(::System::IO::StreamWriter* writer, ::ProjectZ::InGame::Map::ObjectManager* objectManager) -> void {
    writer->WriteLine(::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->get_Count());
    ::System::Collections::Generic::Dictionary<::System::String*, int32_t>* keyToIndexDictionary = ::System::gc_new<::System::Collections::Generic::Dictionary<::System::String*, int32_t>>();
    int32_t counter = 0;
    for (::System::Collections::Generic::KeyValuePair<::System::String*, ::ProjectZ::InGame::GameObjects::GameObjectTemplate*> entry : ::System::iter(*(::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates)))
    {
        writer->WriteLine((entry).get_Key());
        keyToIndexDictionary->Add((entry).get_Key(), counter);
        (counter++);
    }
    ::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::GameObjectItem*>* objectList = ::ProjectZ::Game1::GameManager->MapManager->CurrentMap->Objects->GetMergedObjectLists();
    objectList->Sort();
    writer->WriteLine(objectList->get_Count());
    for (::ProjectZ::InGame::GameObjects::GameObjectItem* gameObject : ::System::iter(*(objectList)))
    {
        if ((!::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->ContainsKey(gameObject->Index)))
        {
            continue;
        }
        ::System::String* strObjectLine = ::ProjectZ::InGame::SaveLoad::MapData::GetObjectString(keyToIndexDictionary->get_Item(gameObject->Index), gameObject->Index, gameObject->Parameter);
        writer->WriteLine(strObjectLine);
    }
}

// [perf-update] Hand-optimised version of the generated loader. The original
// did, per object line: ReadLine + Split (one String per field), two
// Convert.ToInt32 on temporaries, and three dictionary lookups by object name.
// This version tokenises the line in place, parses plain decimal fields
// directly, only materialises a String for fields that are not plain ints,
// and looks the template data up once per object type. Any field that is not
// a plain int goes through the original conversion, and malformed lines take
// the original code path (same exceptions).
namespace {
inline bool fastPlainInt(const char16_t* b, const char16_t* e, int32_t& out) {
    bool neg = false;
    if (b < e && *b == u'-') { neg = true; ++b; }
    size_t n = (size_t)(e - b);
    if (n == 0 || n > 9) return false;
    int32_t v = 0;
    for (; b < e; ++b) { if (*b < u'0' || *b > u'9') return false; v = v * 10 + (int32_t)(*b - u'0'); }
    out = neg ? -v : v;
    return true;
}
struct ObjTypeInfo {
    int state = 0;      // 0 = not looked up, 1 = no template, 2 = has template
    bool alt = false;
    ::System::Array<::System::Object*>* tmplParam = nullptr;
    ::System::Array<::System::Reflection::ParameterInfo*>* ptypes = nullptr;
    std::vector<std::pair<int32_t, ::System::ArrayBase*>> arrays;   // template parameters that are arrays (cloned per object)
};
} // namespace

auto ::ProjectZ::InGame::SaveLoad::SaveLoadMap::LoadObjects(::System::IO::StreamReader* reader, ::ProjectZ::InGame::Map::Map* map) -> void {
    using ::System::String; using ::System::Object; using ::System::Array;
    int32_t objCount = ::System::Convert::ToInt32(reader->ReadLine());
    Array<String*>* objectList = Array<String*>::New(objCount);
    {
        int32_t i = 0;
        for (; (i < objCount); (i++))
        {
            (objectList->at(i) = reader->ReadLine());
        }
    }
    map->Objects->Clear();
    int32_t objectCount = ::System::Convert::ToInt32(reader->ReadLine());
    std::vector<ObjTypeInfo> info((size_t)(objCount > 0 ? objCount : 0));
    std::vector<std::pair<const char16_t*, const char16_t*>> tok;
    ::System::Type* const intType = ::System::TypeOf<int32_t>();
    // [perf-intern] Parameter values repeat thousands of times in a map (positions,
    // sprite names, flags). They are all immutable (bool/int/float/string/Rectangle),
    // so equal values share one instance within this map: ~50k fewer live objects
    // in the overworld. Every cached object is stored right away into a parameter
    // array that the map keeps, so the collector always sees it.
    std::unordered_map<int32_t, Object*> boxedInts;
    std::unordered_map<std::u16string, Object*> convCache;
    auto boxInt = [&](int32_t v) -> Object* {
        auto it = boxedInts.find(v);
        if (it != boxedInts.end()) return it->second;
        Object* b = ::System::box<int32_t>(v);
        boxedInts.emplace(v, b);
        return b;
    };
    auto convert = [&](const char16_t* a, const char16_t* b, ::System::Type* pt) -> Object* {
        std::u16string key(a, b);
        key.push_back(u'\x1f');
        const uintptr_t ptv = reinterpret_cast<uintptr_t>(pt);   // the type, as raw code units (no formatting)
        for (size_t i = 0; i < sizeof ptv; i += 2) key.push_back((char16_t)((ptv >> (i * 8)) & 0xffff));
        auto it = convCache.find(key);
        if (it != convCache.end()) return it->second;
        Object* o = ::ProjectZ::InGame::SaveLoad::MapData::ConvertToObject(String::New(std::u16string(a, b)), pt);
        if (o) convCache.emplace(std::move(key), o);
        return o;
    };
    // The original statement sequence for one line (used for anything unusual).
    auto slowLine = [&](String* line) {
        Array<String*>* objectSplit = line->Split((char16_t)59, static_cast<::System::StringSplitOptions>(0));
        int32_t objectIndex = ::System::Convert::ToInt32(objectSplit->at(0));
        String* strIndex = objectList->at(objectIndex);
        if (::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->ContainsKey(strIndex))
        {
            bool isAltObject = strIndex->Contains(__S(1997));
            ::ProjectZ::InGame::SaveLoad::MapData::AddObject(map, (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectItem>())->__ctor(strIndex, ::ProjectZ::InGame::SaveLoad::MapData::StringToParameter(strIndex, objectSplit)), isAltObject);
        }
    };
    // [objparse] tune word "objparseprof": time per phase of the loop below
    const bool __prof = ::plat::tune("objparseprof");
    int64_t __ph[6] = {0, 0, 0, 0, 0, 0}, __pt = 0;
    auto __mark = [&](int k) { if (__prof) { int64_t n = ::System::gc::nowUs(); __ph[k] += n - __pt; __pt = n; } };
    {
        int32_t i = 0;
        for (; (i < objectCount); (i++))
        {
            if (__prof) __pt = ::System::gc::nowUs();
            if ((i & 15) == 0) ::System::gc::safePoint({objectList, reader, map}); // 3DS: collect parse garbage during the load (every 16 lines: ~30 ms less per overworld load)
            __mark(0);
            if ((i & 63) == 0) ::dual::loadingTick(0.15f * (float)i / (float)objectCount);
            const std::u16string& text = reader->text;
            if (reader->pos >= text.size()) ::System::throwNullReference();   // ReadLine() == null in the original
            // Same line splitting as StreamReader::ReadLine.
            size_t ls = reader->pos, p = ls;
            while (p < text.size() && text[p] != u'\r' && text[p] != u'\n') p++;
            size_t le = p;
            if (p < text.size()) { if (text[p] == u'\r') { p++; if (p < text.size() && text[p] == u'\n') p++; } else p++; }
            reader->pos = p;
            const char16_t* lb = text.data() + ls; const char16_t* lend = text.data() + le;
            tok.clear();
            for (const char16_t* q = lb, *ts = lb;; ++q) { if (q == lend || *q == u';') { tok.emplace_back(ts, q); if (q == lend) break; ts = q + 1; } }
            int32_t objectIndex = 0, v1 = 0, v2 = 0;
            if (tok.size() < 3 || !fastPlainInt(tok[0].first, tok[0].second, objectIndex) || (uint32_t)objectIndex >= (uint32_t)objCount ||
                !fastPlainInt(tok[1].first, tok[1].second, v1) || !fastPlainInt(tok[2].first, tok[2].second, v2) || objectList->data[objectIndex] == nullptr) {
                slowLine(String::New(std::u16string(lb, lend)));
                continue;
            }
            __mark(1);
            String* strIndex = objectList->data[objectIndex];
            ObjTypeInfo& ti = info[(size_t)objectIndex];
            if (ti.state == 0) {
                ::ProjectZ::InGame::GameObjects::GameObjectTemplate* tmpl = nullptr;
                if (::ProjectZ::InGame::GameObjects::GameObjectTemplates::ObjectTemplates->TryGetValue(strIndex, tmpl)) {
                    ti.state = 2;
                    ti.alt = strIndex->Contains(__S(1997));
                    ti.tmplParam = tmpl->Parameter;
                    if (ti.tmplParam) {
                        for (int32_t k = 0; k < ti.tmplParam->get_Length(); k++)
                            if (auto* ab = dynamic_cast<::System::ArrayBase*>(ti.tmplParam->data[k])) ti.arrays.emplace_back(k, ab);
                    }
                } else ti.state = 1;
            }
            if (ti.state != 2) continue;
            // MapData::GetParameterArray
            Array<Object*>* objParameter = ti.tmplParam;
            Array<Object*>* parameterArray;
            if (objParameter == nullptr) parameterArray = Array<Object*>::New(3);
            else {
                // [objparse] the template's array parameters are known per template: no
                // dynamic_cast per parameter per line (~140k of them for the overworld).
                int32_t n = objParameter->get_Length();
                parameterArray = Array<Object*>::New(n + 3);
                for (int32_t k = 0; k < n; k++) parameterArray->data[k + 3] = objParameter->data[k];
                for (const auto& ka : ti.arrays) parameterArray->data[ka.first + 3] = ka.second->Clone();
            }
            __mark(2);
            // MapData::StringToParameter
            (parameterArray->at(1) = boxInt(v1));
            (parameterArray->at(2) = boxInt(v2));
            if (tok.size() > 3) {
                int32_t parCount = ::System::Math::Min((int32_t)tok.size(), parameterArray->get_Length());
                for (int32_t k = 3; k < parCount; k++) {
                    if (tok[k].second > tok[k].first) {
                        if (!ti.ptypes) ti.ptypes = ::ProjectZ::InGame::GameObjects::GameObjectTemplates::GameObjectParameter->get_Item(strIndex);
                        ::System::Type* pt = ti.ptypes->at(k)->get_ParameterType();
                        int32_t iv = 0;
                        if (pt == intType && fastPlainInt(tok[k].first, tok[k].second, iv)) (parameterArray->at(k) = boxInt(iv));
                        else (parameterArray->at(k) = convert(tok[k].first, tok[k].second, pt));
                    }
                }
            }
            __mark(3);
            ::ProjectZ::InGame::SaveLoad::MapData::AddObject(map, (::System::gc_alloc<::ProjectZ::InGame::GameObjects::GameObjectItem>())->__ctor(strIndex, parameterArray), ti.alt);
            __mark(4);
        }
    }
    if (__prof) {
        char l[200]; std::snprintf(l, sizeof l, "[objparse] n=%d safepoint=%d tokenize=%d template+array=%d convert=%d additem=%d ms convCache=%d ints=%d",
            (int)objectCount, (int)(__ph[0] / 1000), (int)(__ph[1] / 1000), (int)(__ph[2] / 1000), (int)(__ph[3] / 1000), (int)(__ph[4] / 1000), (int)convCache.size(), (int)boxedInts.size());
        ::System::gc::memLogLine(l);
    }
}

auto ::ProjectZ::InGame::SaveLoad::SaveLoadMap::SaveTileMap(::System::IO::StreamWriter* writer, ::ProjectZ::InGame::Map::TileMap* tileMap) -> void {
    writer->WriteLine(tileMap->TilesetPath);
    writer->WriteLine(tileMap->ArrayTileMap->GetLength(0));
    writer->WriteLine(tileMap->ArrayTileMap->GetLength(1));
    writer->WriteLine(tileMap->ArrayTileMap->GetLength(2));
    {
        int32_t z = 0;
        for (; (z < tileMap->ArrayTileMap->GetLength(2)); (z++))
        {
            {
                int32_t y = 0;
                for (; (y < tileMap->ArrayTileMap->GetLength(1)); (y++))
                {
                    ::System::String* strLine = __S(0);
                    {
                        int32_t x = 0;
                        for (; (x < tileMap->ArrayTileMap->GetLength(0)); (x++))
                        {
                            if ((tileMap->ArrayTileMap->at(x, y, z) >= 0))
                            {
                                (strLine = ::System::String::Concat(strLine, ::System::ToStr(tileMap->ArrayTileMap->at(x, y, z))));
                            }
                            (strLine = ::System::String::Concat(strLine, __S(2706)));
                        }
                    }
                    writer->WriteLine(strLine);
                }
            }
        }
    }
}

auto ::ProjectZ::InGame::SaveLoad::SaveLoadMap::LoadTileMap(::System::IO::StreamReader* reader, ::ProjectZ::InGame::Map::TileMap* tileMap) -> void {
    ::System::String* textureName = reader->ReadLine();
    int32_t tileSize = 16;
    if (::ProjectZ::InGame::Graphics::Resources::TilesetSizes->ContainsKey(textureName))
    {
        (tileSize = ::ProjectZ::InGame::Graphics::Resources::TilesetSizes->get_Item(textureName));
    }
    (tileMap->TilesetPath = textureName);
    tileMap->SetTileset(::ProjectZ::InGame::Graphics::Resources::GetTexture(textureName), tileSize);
    (tileMap->BlurLayer = true);
    int32_t width = ::System::Convert::ToInt32(reader->ReadLine());
    int32_t height = ::System::Convert::ToInt32(reader->ReadLine());
    int32_t depth = ::System::Convert::ToInt32(reader->ReadLine());
    (tileMap->ArrayTileMap = ::System::Array3<int32_t>::New(width, height, depth));
    {
        int32_t z = 0;
        for (; (z < depth); (z++))
        {
            {
                int32_t y = 0;
                for (; (y < height); (y++))
                {
                    ::System::String* strLine = reader->ReadLine();
                    // [perf-update] Parse the row in place (no Split, no String per
                    // tile); rows with anything but plain ints fall back to the original.
                    bool __fastRow = false;
                    if (strLine != nullptr && width > 0) {
                        const char16_t* q = strLine->s.data(); const char16_t* e = q + strLine->s.size();
                        int32_t x = 0; bool ok = true;
                        while (x < width) {
                            const char16_t* ts = q;
                            while (q < e && *q != u',') ++q;
                            int32_t v = -1;
                            if (q > ts && !fastPlainInt(ts, q, v)) { ok = false; break; }
                            (tileMap->ArrayTileMap->at(x, y, z) = v);
                            x++;
                            if (q == e) break;
                            ++q;
                            if (q == e && x < width) { (tileMap->ArrayTileMap->at(x, y, z) = -1); x++; break; }   // trailing empty field
                        }
                        __fastRow = ok && x == width;
                    }
                    if (!__fastRow) {
                    ::System::Array<::System::String*>* strTiles = ([&]() -> ::System::Array<::System::String*>* { auto __t1 = strLine; return __t1 != nullptr ? (::System::Array<::System::String*>*)__t1->Split((char16_t)44, static_cast<::System::StringSplitOptions>(0)) : static_cast<::System::Array<::System::String*>*>(nullptr); }());
                    {
                        int32_t x = 0;
                        for (; (x < width); (x++))
                        {
                            (tileMap->ArrayTileMap->at(x, y, z) = (::System::String::op_Equality(strTiles->at(x), __S(0)) ? -1 : ::System::Prim<int32_t>::Parse(strTiles->at(x))));
                        }
                    }
                    }
                }
            }
        }
    }
}

auto ::ProjectZ::InGame::SaveLoad::SaveLoadMap::SaveMiniMapDiscovery(::System::String* fileName, ::System::Array2<int32_t>* map) -> void {
    {
        ::System::IO::StreamWriter* writer = ::System::gc_new<::System::IO::StreamWriter>(fileName);
        ::System::Finally __dispose_writer([&]{ if (writer) writer->Dispose(); });
        {
            writer->WriteLine(map->GetLength(0));
            writer->WriteLine(map->GetLength(1));
            {
                int32_t y = 0;
                for (; (y < map->GetLength(1)); (y++))
                {
                    ::System::String* strLine = __S(0);
                    {
                        int32_t x = 0;
                        for (; (x < map->GetLength(0)); (x++))
                        {
                            (strLine = ::System::String::Concat(strLine, ::System::String::Concat(::System::ToStr(map->at(x, y)), __S(2706))));
                        }
                    }
                    writer->WriteLine(strLine);
                }
            }
        }
    }
}

auto ::ProjectZ::InGame::SaveLoad::SaveLoadMap::LoadMiniMap(::System::String* fileName) -> ::ProjectZ::InGame::Things::GameManager_MiniMap* {
    ::System::String* assets = ::ProjectZ::InGame::Things::GameFS::ToAssetPath(fileName);
    if ((!::ProjectZ::InGame::Things::GameFS::Exists(assets)))
    {
        return static_cast<::ProjectZ::InGame::Things::GameManager_MiniMap*>(nullptr);
    }
    ::System::IO::Stream* stream = ::ProjectZ::InGame::Things::GameFS::OpenRead(assets);
    ::System::Finally __dispose_stream([&]{ if (stream) stream->Dispose(); });
    ::System::IO::StreamReader* reader = ::System::gc_new<::System::IO::StreamReader>(stream);
    ::System::Finally __dispose_reader([&]{ if (reader) reader->Dispose(); });
    ::ProjectZ::InGame::Things::GameManager_MiniMap* miniMap = (::System::gc_alloc<::ProjectZ::InGame::Things::GameManager_MiniMap>())->__ctor();
    (miniMap->OffsetX = ::System::Convert::ToInt32(reader->ReadLine()));
    (miniMap->OffsetY = ::System::Convert::ToInt32(reader->ReadLine()));
    int32_t width = ::System::Convert::ToInt32(reader->ReadLine());
    int32_t height = ::System::Convert::ToInt32(reader->ReadLine());
    (miniMap->Tiles = ::System::Array2<::ProjectZ::InGame::Things::GameManager_MiniMapTile>::New(width, height));
    {
        int32_t y = 0;
        for (; (y < height); (y++))
        {
            ::System::String* strLine = reader->ReadLine();
            ::System::Array<::System::String*>* split = strLine->Split((char16_t)44, static_cast<::System::StringSplitOptions>(0));
            {
                int32_t x = 0;
                for (; (x < width); (x++))
                {
                    int32_t tileIndex = ::System::Convert::ToInt32(split->at(x));
                    (miniMap->Tiles->at(x, y) = ([&]() -> ::ProjectZ::InGame::Things::GameManager_MiniMapTile { auto __t1 = ::ProjectZ::InGame::Things::GameManager_MiniMapTile{}; (__t1.TileIndex = tileIndex); return __t1; }()));
                }
            }
        }
    }
    reader->ReadLine();
    {
        int32_t y = 0;
        for (; (y < height); (y++))
        {
            ::System::String* strLine = reader->ReadLine();
            ::System::Array<::System::String*>* split = strLine->Split((char16_t)44, static_cast<::System::StringSplitOptions>(0));
            {
                int32_t x = 0;
                for (; (x < width); (x++))
                {
                    ::System::Array<::System::String*>* hintSplit = split->at(x)->Split(__S(8), static_cast<::System::StringSplitOptions>(0));
                    if ((hintSplit->get_Length() != 2))
                    {
                        continue;
                    }
                    ((miniMap->Tiles->at(x, y)).HintTileIndex = ::System::Convert::ToInt32(hintSplit->at(0)));
                    ((miniMap->Tiles->at(x, y)).HintKey = hintSplit->at(1));
                }
            }
        }
    }
    reader->ReadLine();
    int32_t overrideCount{};
    ::System::Prim<int32_t>::TryParse(reader->ReadLine(), overrideCount);
    if ((overrideCount > 0))
    {
        (miniMap->Overrides = ::System::Array<::ProjectZ::InGame::Things::GameManager_MiniMapOverrides>::New(overrideCount));
        {
            int32_t i = 0;
            for (; (i < overrideCount); (i++))
            {
                ::System::String* strOverride = reader->ReadLine();
                ::System::Array<::System::String*>* split = strOverride->Split((char16_t)44, static_cast<::System::StringSplitOptions>(0));
                if ((split->get_Length() != 4))
                {
                    continue;
                }
                ::System::String* saveKey = split->at(0);
                int32_t posX{};
                ::System::Prim<int32_t>::TryParse(split->at(1), posX);
                int32_t posY{};
                ::System::Prim<int32_t>::TryParse(split->at(2), posY);
                int32_t tileIndex{};
                ::System::Prim<int32_t>::TryParse(split->at(3), tileIndex);
                (miniMap->Overrides->at(i) = ([&]() -> ::ProjectZ::InGame::Things::GameManager_MiniMapOverrides { auto __t2 = ::ProjectZ::InGame::Things::GameManager_MiniMapOverrides{}; (__t2.SaveKey = saveKey); (__t2.PosX = posX); (__t2.PosY = posY); (__t2.TileIndex = tileIndex); return __t2; }()));
            }
        }
    }
    reader->Close();
    return miniMap;
}

